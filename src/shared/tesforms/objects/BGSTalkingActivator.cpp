// Functions of shared/tesforms/objects/BGSTalkingActivator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include <new>
#include "shared/BGSMovableStatic.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "enums/BSContainer.h"

// @f4 0x140305d60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTalkingActivator_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTalkingActivator_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSTalkingActivator_lambda_3917b636_operator_call

// @f4 0x140305db0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTalkingActivator_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTalkingActivator_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTalkingActivator_lambda_4b841932_operator_call

// @f4 0x140305e00  shared/tesforms/objects/BGSTalkingActivator.cpp:62
namespace ns_BGSTalkingActivator_ctor {
extern const void* BGSTalkingActivator_vftable_TESBoundAnimObject;
extern const void* BGSTalkingActivator_vftable_TESFullName;
extern const void* BGSTalkingActivator_vftable_BGSModelMaterialSwap;
extern const void* BGSTalkingActivator_vftable_BGSDestructibleObjectForm;
extern const void* BGSTalkingActivator_vftable_BGSOpenCloseForm;
extern const void* BGSTalkingActivator_vftable_BaseFormComponent;
extern const void* BGSTalkingActivator_vftable_IKeywordFormBase;
extern const void* BGSTalkingActivator_vftable_BGSPropertySheet;
extern const void* BGSTalkingActivator_vftable_BGSForcedLocRefType;
extern const void* BGSTalkingActivator_vftable_BGSNativeTerminalForm;

class BGSMaterialSwap;
class DestructibleObjectData;
class BGSTerminal;
class NavMesh;
class BGSSoundDescriptorForm;
class TESWaterForm;
class BGSVoiceType;
struct BGSTalkingActivator
{
    const void* const* formVtable;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint64_t objectData;
    uint64_t bounds;
    uint64_t modelData;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t keywords;
    uint64_t keywordCount;
    uint64_t properties;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    const void* const* nameVtable;
    const char* strFullName;
    const void* const* modelVtable;
    const char* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    uint32_t modelFlags;
    uint32_t modelTextureCount;
    BGSMaterialSwap* pSwapForm;
    void* modelSwapData;
    const void* const* destructionVtable;
    DestructibleObjectData* pData;
    const void* const* openCloseVtable;
    const void* const* keywordVtable;
    const void* const* propertyVtable;
    void* pKeywordsA;
    uint32_t uiNumKeywords;
    const void* const* soundVtable;
    void* pProperties;
    const void* const* activationVtable;
    const char* pForcedType;
    const void* const* interactionVtable;
    BGSTerminal* pTerminal;
    NavMesh* spEmbeddedNavmesh;
    BGSSoundDescriptorForm* pSoundLoop;
    BGSSoundDescriptorForm* pSoundActivate;
    TESWaterForm* pWaterForm;
    uint64_t activationFlags;
    uint64_t pTempRef;
    BGSVoiceType* pVoiceType;
};

void TESObjectACTI_ctor(BGSTalkingActivator* activator);
void TESObjectACTI_InitializeData(BGSTalkingActivator* activator);

BGSTalkingActivator* BGSTalkingActivator_ctor(BGSTalkingActivator* activator)
{
    TESObjectACTI_ctor(activator);
    activator->formVtable = &BGSTalkingActivator_vftable_TESBoundAnimObject;
    activator->nameVtable = &BGSTalkingActivator_vftable_TESFullName;
    activator->cFormType = 0x1c;
    activator->modelVtable = &BGSTalkingActivator_vftable_BGSModelMaterialSwap;
    activator->pVoiceType = 0;
    activator->destructionVtable = &BGSTalkingActivator_vftable_BGSDestructibleObjectForm;
    activator->openCloseVtable = &BGSTalkingActivator_vftable_BGSOpenCloseForm;
    activator->keywordVtable = &BGSTalkingActivator_vftable_BaseFormComponent;
    activator->propertyVtable = &BGSTalkingActivator_vftable_IKeywordFormBase;
    activator->soundVtable = &BGSTalkingActivator_vftable_BGSPropertySheet;
    activator->activationVtable = &BGSTalkingActivator_vftable_BGSForcedLocRefType;
    activator->interactionVtable = &BGSTalkingActivator_vftable_BGSNativeTerminalForm;
    TESObjectACTI_InitializeData(activator);
    return activator;
}
}   // namespace ns_BGSTalkingActivator_ctor

// @f4 0x140305ec0  shared/tesforms/objects/BGSTalkingActivator.cpp:69
namespace ns_BGSTalkingActivator_dtor {
// Reference: saved FNV teskey.cpp destructor ordering; ABI storage-view approach from own task0988.
// src: original RTTI vtable groups identify BGSTalkingActivator and component offsets.
extern const unsigned char BGSTalkingActivator_vftable_TESBoundAnimObject[];
extern const unsigned char BGSTalkingActivator_vftable_TESFullName[];
extern const unsigned char BGSTalkingActivator_vftable_BGSModelMaterialSwap[];
extern const unsigned char BGSTalkingActivator_vftable_BGSDestructibleObjectForm[];
extern const unsigned char BGSTalkingActivator_vftable_BGSOpenCloseForm[];
extern const unsigned char BGSTalkingActivator_vftable_BaseFormComponent[];
extern const unsigned char BGSTalkingActivator_vftable_IKeywordFormBase[];
extern const unsigned char BGSTalkingActivator_vftable_BGSPropertySheet[];
extern const unsigned char BGSTalkingActivator_vftable_BGSForcedLocRefType[];
extern const unsigned char BGSTalkingActivator_vftable_BGSNativeTerminalForm[];
struct BGSTalkingActivator;void TESObjectACTI_dtor(BGSTalkingActivator*);
struct BGSTalkingActivator {
const void* vtable0;
unsigned __int64 SourceFiles_pArray;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 ObjectTemplate_ItemA_pBuffer;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 PreviewTransform_pTransform;
unsigned __int64 SoundTagComponent;
const void* vtable68;
unsigned __int64 strFullName_StringData_pData;
const void* vtable78;
unsigned __int64 cModel_pData;
unsigned __int64 pTexturesA;
unsigned __int64 pMaterialsA;
unsigned __int64 pAddonsA;
unsigned __int64 fielda0;
unsigned __int64 pSwapForm;
unsigned __int64 fieldb0;
const void* vtableb8;
unsigned __int64 pData;
const void* vtablec8;
const void* vtabled0;
const void* vtabled8;
unsigned __int64 pKeywordsA;
unsigned __int64 fielde8;
const void* vtablef0;
unsigned __int64 pProperties;
const void* vtable100;
unsigned __int64 pForcedType;
const void* vtable110;
void TESObjectACTI_ClearData();~BGSTalkingActivator();};
BGSTalkingActivator::~BGSTalkingActivator(){
vtable0=BGSTalkingActivator_vftable_TESBoundAnimObject;
vtable68=BGSTalkingActivator_vftable_TESFullName;
vtable78=BGSTalkingActivator_vftable_BGSModelMaterialSwap;
vtableb8=BGSTalkingActivator_vftable_BGSDestructibleObjectForm;
vtablec8=BGSTalkingActivator_vftable_BGSOpenCloseForm;
vtabled0=BGSTalkingActivator_vftable_BaseFormComponent;
vtabled8=BGSTalkingActivator_vftable_IKeywordFormBase;
vtablef0=BGSTalkingActivator_vftable_BGSPropertySheet;
vtable100=BGSTalkingActivator_vftable_BGSForcedLocRefType;
vtable110=BGSTalkingActivator_vftable_BGSNativeTerminalForm;
TESObjectACTI_ClearData();TESObjectACTI_dtor(this);}
}   // namespace ns_BGSTalkingActivator_dtor

// @f4 0x140305f70  shared/tesforms/objects/BGSTalkingActivator.cpp:75
// BGSTalkingActivator virtual slot 7: clears a field then delegates. // src: RTTI (owner in pack.json)

extern "C" {
    void TESObjectACTI_InitializeData(void*);
}

void BGSTalkingActivator_Clear(void* self)
{
    *(void**)((char*)self + 0x150) = 0;
    TESObjectACTI_InitializeData(self);
}

// @f4 0x140305f90  shared/tesforms/objects/BGSTalkingActivator.cpp:115
namespace ns_BGSTalkingActivator_Load {
class TESFile;
class BGSVoiceType;

// src: RTTI BGSTalkingActivator
struct BGSTalkingActivator {
    uint8_t activatorData[0x150];
    BGSVoiceType* voiceType;   // holds the form id until the form is resolved
};

void TESForm_LoadForm(BGSTalkingActivator* form, TESFile* file);    // base class Load
void TESForm_SetInitialized(BGSTalkingActivator* form, int flags);
uint32_t TESFile_GetTESChunk(TESFile* file);                           // current chunk id
bool TESFile_NextChunk(TESFile* file);                               // advances to the next chunk
void TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);  // reads the chunk data
void TESObjectACTI_LoadActivatorData(BGSTalkingActivator* form, TESFile* file);    // activator chunk handler

// src: RTTI (BGSTalkingActivator vtable slot 9, TESForm::Load)
bool BGSTalkingActivator_Load(BGSTalkingActivator* form, TESFile* apFile)
{
    TESForm_LoadForm(form, apFile);
    TESForm_SetInitialized(form, 0);
    for (uint32_t chunk = TESFile_GetTESChunk(apFile); chunk != 0; chunk = TESFile_GetTESChunk(apFile)) {
        switch (chunk) {
        case 0x4D414E56: {   // 'VNAM'
            uint32_t itempint = 0;
            TESFile_GetChunkData_uint(apFile, &itempint, 4);
            form->voiceType = (BGSVoiceType*)(uintptr_t)itempint;
            break;
        }
        default:
            TESObjectACTI_LoadActivatorData(form, apFile);
            break;
        }
        if (!TESFile_NextChunk(apFile)) {
            break;
        }
    }
    return true;
}
}   // namespace ns_BGSTalkingActivator_Load

// @f4 0x140306040  shared/tesforms/objects/BGSTalkingActivator.cpp:84
// Engine helpers.  src: reasoned name
extern "C" void TESObjectACTI_InitActivatorData(void* self);
extern "C" void* TESForm_GetFormByNumericID(uint32_t formID);
extern "C" void TESForm_SetInitialized(void* self, bool set);
// CRT __RTDynamicCast.  src: CRT
extern "C" void* RTDynamicCast(void* object, int vfDelta, void* srcType,
                               void* targetType, int isReference);

// RTTI type descriptors.  src: RTTI
extern "C" char TESForm_RTTI_Type_Descriptor[];
extern "C" char BGSVoiceType_RTTI_Type_Descriptor[];

class TESFile;
struct BGSVoiceType;

// Form being post-loaded.  src: RTTI
struct TESForm {
    char pad000[0x10];
    uint32_t iFormFlags;       // +0x10
    char pad014[0x134];
    uint64_t field148;      // +0x148
    union {
        uint32_t id;            // +0x150
        BGSVoiceType* voiceType;
    } field150;

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

// Post-load: converts the stored voice type handle.  src: reasoned name
void BGSTalkingActivator_InitItemImpl(TESForm* self)
{
    uint32_t flags = self->iFormFlags;
    uint8_t bit = (uint8_t)(flags >> 3) & 1;
    if (bit != 0)
        return;

    TESObjectACTI_InitActivatorData(self);

    uint32_t formID = self->field150.id;
    self->field148 = 0;
    if (formID != 0) {
        TESFile* file = self->GetFile(-1);
        TESForm::AddCompileIndex(formID, file);

        TESForm* form = (TESForm*)TESForm_GetFormByNumericID(formID);
        self->field150.voiceType = (BGSVoiceType*)RTDynamicCast(
            form, 0, TESForm_RTTI_Type_Descriptor, BGSVoiceType_RTTI_Type_Descriptor, 0);
    }

    TESForm_SetInitialized(self, true);
}

// @f4 0x140306340  shared/tesforms/objects/BGSTalkingActivator.cpp:196
// src: reasoned — assigns an optional form of type 65 and updates its change
// flag.
void SetOptionalForm65(void *object, void *form) {
  if (form) {
    void *typedForm = *(static_cast<uint8_t *>(form) + 0x1A) == 65 ? form : 0;
    if (!typedForm)
      return;
  }
  *reinterpret_cast<void **>(static_cast<uint8_t *>(object) + 0x148) = form;
  typedef void (*ChangeFlags)(void *, uint32_t);
  ChangeFlags *methods = *static_cast<ChangeFlags **>(object);
  if (form)
    methods[13](object, 0x800000);
  else
    methods[14](object, 0x800000);
}

// @f4 0x140306380  shared/tesforms/objects/BGSTalkingActivator.cpp:209
namespace ns_BGSTalkingActivator_GetTempRef {
class Actor;
class TESObjectREFR;
struct BGSTalkingActivator {
    char m_pad_0x0[0x148];
    TESObjectREFR* pTempRef;
    void* GetTempRef();
};

void* BGSTalkingActivator::GetTempRef() { return pTempRef; }
}   // namespace ns_BGSTalkingActivator_GetTempRef

// @f4 0x140306390  shared/tesforms/objects/BGSTalkingActivator.cpp:217
uint64_t TESObjectACTI_SaveGame();
uint64_t BGSSaveGameBuffer_SaveFormID_TESForm(uint64_t, uint64_t, uint32_t);

void BGSTalkingActivator_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    TESObjectACTI_SaveGame();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x1b);
    if ((static_cast<uint8_t>((value2 >> 0x17)) & 1) == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x148);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, value3, 0);
    return;
}

// @f4 0x1403063e0  shared/tesforms/objects/BGSTalkingActivator.cpp:227
namespace ns_BGSTalkingActivator_LoadGame {
uint64_t TESObjectACTI_LoadGame();
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void BGSTalkingActivator_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    uint32_t outputValue1;
    TESObjectACTI_LoadGame();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apLoadGameBuffer + 0x40);
    if ((static_cast<uint8_t>((value2 >> 0x17)) & 1) == 0) {
        return;
    }
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value5);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESObjectREFR_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(self + 0x148) = callResult4;
    return;
}
}   // namespace ns_BGSTalkingActivator_LoadGame

// @f4 0x140306460  shared/tesforms/objects/BGSTalkingActivator.cpp:237
namespace ns_BGSTalkingActivator_Revert {
extern "C" void TESForm_Revert(void* self);

struct BGSTalkingActivator {
    uint8_t unk000[0x148];
    uint64_t pTempRef;
};

struct BGSLoadFormBuffer {
    uint8_t unk00[0x44];
    uint32_t iOldChangeFlags;
};

extern "C" void BGSTalkingActivator_Revert(BGSTalkingActivator* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm_Revert(self);
    uint32_t v = apLoadGameBuffer->iOldChangeFlags;
    v = v >> 0x17;
    if ((uint8_t)v & 1) {
        self->pTempRef = 0;
    }
}
}   // namespace ns_BGSTalkingActivator_Revert

// @f4 0x1403064a0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSTalkingActivator_lambda_f1fb2522_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1403064d0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSTalkingActivator_lambda_f1fb2522_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140306510  game/ai/AIProcess.h:1380
namespace ns_BGSTalkingActivator_lambda_d2c7115f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSTalkingActivator_lambda_d2c7115f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTalkingActivator_lambda_d2c7115f_operator_call

// @f4 0x140306540  game/ai/AIProcess.h:1395
namespace ns_BGSTalkingActivator_lambda_7e6eeaeb_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSTalkingActivator_lambda_7e6eeaeb_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTalkingActivator_lambda_7e6eeaeb_operator_call

// @f4 0x140306570  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTalkingActivator_lambda_7f3217cc_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1403065f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTalkingActivator_lambda_d0f9c740_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTalkingActivator_lambda_d0f9c740_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSTalkingActivator_lambda_d0f9c740_operator_call

// @f4 0x140306680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTalkingActivator_lambda_8d73318d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSTalkingActivator_lambda_8d73318d_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTalkingActivator_lambda_8d73318d_operator_call

// @f4 0x1403066a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTalkingActivator_lambda_8d73318d_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTalkingActivator_lambda_8d73318d_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTalkingActivator_lambda_8d73318d_helper_func_cdecl

// @f4 0x1403066f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTalkingActivator_lambda_23243045_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTalkingActivator_lambda_23243045_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTalkingActivator_lambda_23243045_operator_call

// @f4 0x140306740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTalkingActivator_lambda_23243045_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTalkingActivator_lambda_23243045_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTalkingActivator_lambda_23243045_helper_func_cdecl

// @f4 0x1403067e0  game/ai/AIProcess.h:1441
namespace ns_BGSTalkingActivator_lambda_4adb17b1_operator_call {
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
}   // namespace ns_BGSTalkingActivator_lambda_4adb17b1_operator_call

// @f4 0x140306820  game/ai/AIProcess.h:1453
namespace ns_BGSTalkingActivator_lambda_ce6a7617_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSTalkingActivator_lambda_ce6a7617_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTalkingActivator_lambda_ce6a7617_operator_call

// @f4 0x140306860  game/ai/AIProcess.h:1441
namespace ns_BGSTalkingActivator_lambda_a16b0356_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSTalkingActivator_lambda_a16b0356_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTalkingActivator_lambda_a16b0356_operator_call

// @f4 0x140306890  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_ctor {
class BGSTalkingActivator;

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
ConcreteFormFactory<BGSTalkingActivator, 28>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(28, this);
}
}   // namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_ctor

// @f4 0x140306900  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_dtor {
class BGSTalkingActivator;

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
ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(28);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_dtor

// @f4 0x1403069d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTalkingActivator;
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

ConcreteFormFactory<BGSTalkingActivator, 28>* ConcreteFormFactory_BGSTalkingActivator_28_scalar_deleting_dtor(ConcreteFormFactory<BGSTalkingActivator, 28>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140306a40
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSTalkingActivator {
// Deleting destructor of the BGSTalkingActivator object factory: unregisters the factory for form type 0x1C, runs the
// base factory cleanup and frees the factory when asked to.

class BGSTalkingActivator;  // src: RTTI

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t a_formType) throw();

class IFormFactory  // src: RTTI
{
public:
	IFormFactory(const char* a_name) :
		name(a_name)
	{
	}

	virtual void* Create();

	void IFormFactory_dtor() throw();

	const char* name;  // 08
};

template <class T, int FORM_TYPE>
class ConcreteFormFactory : public IFormFactory  // src: RTTI
{
public:
	ConcreteFormFactory(const char* a_name);

	virtual ~ConcreteFormFactory()
	{
		IFormFactory_UnregisterFormFactory((uint8_t)FORM_TYPE);
		IFormFactory_dtor();
	}

	virtual void* Create();
};

template <class T, int FORM_TYPE, int UNK1, int UNK2>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>  // src: RTTI
{
public:
	ConcreteObjectFormFactory(const char* a_name) :
		ConcreteFormFactory<T, FORM_TYPE>(a_name)
	{
	}

	static void operator delete(void* a_memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, false);
	}

	virtual void* Create();
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template ConcreteObjectFormFactory<BGSTalkingActivator, 0x1C, 0x21, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSTalkingActivator

// @f4 0x140306ab0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSTalkingActivator_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTalkingActivator_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSTalkingActivator_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140306b20  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_Create {
class MemoryManager;
class BGSTalkingActivator;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSTalkingActivator* BGSTalkingActivator_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTalkingActivator, static_cast<ENUM_FORM_ID>(28)> {
public:
    virtual BGSTalkingActivator* Create();
};

// src: RTTI identifies the form factory specialization.
BGSTalkingActivator* ConcreteFormFactory<BGSTalkingActivator, static_cast<ENUM_FORM_ID>(28)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x158;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSTalkingActivator_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_Create

// @f4 0x140306b70  shared/tesforms/objects/BGSTalkingActivator.h:43
namespace ns_BGSTalkingActivator_GetDangerous {
class BGSTalkingActivator;

bool BGSTalkingActivator_GetDangerous(const BGSTalkingActivator*)
{
    return false;
}
}   // namespace ns_BGSTalkingActivator_GetDangerous

// @f4 0x140306b80  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTalkingActivator factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTalkingActivatorFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1c);
}
}   // namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_GetFormID

// @f4 0x140306b90  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSTalkingActivator_28_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSTalkingActivator_28_GetFormName

// @f4 0x140306ba0  shared/tesforms/objects/TESObjectACTI.h:233
// Tells whether sandboxing ignores the activator: activator flag bit 1.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
// src: RTTI (TESObjectACTI)
class TESObjectACTI
{
public:
    bool GetIgnoredBySandbox() const;

    unsigned char unknown000[0x140];
    uint16_t flags;
};

bool TESObjectACTI::GetIgnoredBySandbox() const
{
    return ((flags >> 1) & 1) != 0;
}

// @f4 0x140306bb0  shared/formcomponents/TESForm.h:235
// Virtual slot 6 of the talking activator object form factory; returns zero.
int ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_GetObjectCategory()
{
	return 0;
}

// @f4 0x140306bc0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_GetObjectName

// @f4 0x140306bd0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSTalkingActivator factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSTalkingActivatorFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x21);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_GetObjectType

// @f4 0x140306be0  shared/tesforms/objects/BGSTalkingActivator.h:49
void *BGSTalkingActivator_GetObjectVoiceType(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x150);
}

// @f4 0x140306bf0  shared/tesforms/character/TESTopic.h:267
class TESQuest;
struct TESTopic {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t pOwnerBranch;
    TESQuest* pOwnerQuest;
    TESQuest* GetOwnerQuest();
};

TESQuest* TESTopic::GetOwnerQuest() {
    return pOwnerQuest;
}

// @f4 0x140306c00  shared/tesforms/objects/TESObjectACTI.h:164
namespace ns_TESObjectACTI_GetPlayable {
class BGSTalkingActivator;

bool TESObjectACTI_GetPlayable(const BGSTalkingActivator*)
{
    return true;
}
}   // namespace ns_TESObjectACTI_GetPlayable

// @f4 0x140306c10  shared/tesforms/objects/BGSTalkingActivator.h:45
class BGSTalkingActivator;

bool BGSTalkingActivator_GetReflectedByAutoWater(const BGSTalkingActivator*)
{
    return false;
}

// @f4 0x140306c20  shared/tesforms/objects/TESObjectACTI.h:152
uintptr_t TESObjectACTI_GetWaterType(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}

// @f4 0x140306c30  shared/formcomponents/BGSOpenCloseForm.h:75
// Does nothing (an empty override or callback).
void BGSOpenCloseForm_HandleCloseFinish()
{
}

// @f4 0x140306c40  shared/formcomponents/BGSOpenCloseForm.h:73
// Does nothing (an empty override or callback).
void BGSOpenCloseForm_HandleCloseStart()
{
}

// @f4 0x140306c50  shared/formcomponents/BGSOpenCloseForm.h:74
// Does nothing (an empty override or callback).
void BGSOpenCloseForm_HandleOpenFinish()
{
}

// @f4 0x140306c60  shared/formcomponents/BGSOpenCloseForm.h:72
// Does nothing (an empty override or callback).
void BGSOpenCloseForm_HandleOpenStart()
{
}

// @f4 0x140306c70  shared/tesforms/objects/TESObject.h:412
namespace ns_TESBoundAnimObject_IsBoundAnimObject {
class BGSTalkingActivator;

bool TESBoundAnimObject_IsBoundAnimObject(const BGSTalkingActivator*)
{
    return true;
}
}   // namespace ns_TESBoundAnimObject_IsBoundAnimObject

// @f4 0x140306c80  shared/tesforms/objects/TESObjectACTI.h:163
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESObjectACTI_IsHeadingMarker(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x140306c90  shared/tesforms/objects/TESObjectACTI.h:165
uint8_t TESObjectACTI_IsHeadtrackMarker(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}

// @f4 0x140306ca0  shared/tesforms/objects/BGSTalkingActivator.h:48
namespace ns_BGSTalkingActivator_SetObjectVoiceType {
class BGSVoiceType;

class BGSTalkingActivator
{
public:
    void SetObjectVoiceType(BGSVoiceType* voiceType);
};

void BGSTalkingActivator::SetObjectVoiceType(BGSVoiceType* apVoiceType)
{
    // The voice type follows the inherited activator data.
    BGSVoiceType*& objectVoiceType =
        *reinterpret_cast<BGSVoiceType**>(reinterpret_cast<char*>(this) + 0x150);
    objectVoiceType = apVoiceType;
}
}   // namespace ns_BGSTalkingActivator_SetObjectVoiceType

// @f4 0x140306cb0  game/dialogue/MenuTopic.h:137
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[86];
    bool value;
};

// Stores the incoming value into the object's field.
void MenuTopicManager_SetReady3rdPersonCamera(Owner* p, bool value) { p->value = value; }

// @f4 0x140306cc0  game/ai/PlayerCharacter.h:1315
extern "C" void PlayerCharacter_SetSayingHello(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0xe00;

    uint8_t bit_check = static_cast<uint8_t>(edx & 1);
    uint8_t shifted_bit = static_cast<uint8_t>(bit_check << 6);

    *target = (*target & 0xbf) | shifted_bit;
}

// @f4 0x140306ce0  shared/tesforms/objects/BGSTalkingActivator.h:47
namespace ns_BGSTalkingActivator_SetVoiceType {
class BGSVoiceType;

class BGSTalkingActivator
{
public:
    void SetVoiceType(BGSVoiceType* voiceType);
};

void BGSTalkingActivator::SetVoiceType(BGSVoiceType* apVoiceType)
{
    // The voice type follows the inherited activator data.
    BGSVoiceType*& objectVoiceType =
        *reinterpret_cast<BGSVoiceType**>(reinterpret_cast<char*>(this) + 0x150);
    objectVoiceType = apVoiceType;
}
}   // namespace ns_BGSTalkingActivator_SetVoiceType

// @f4 0x1429c28e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTalkingActivator {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTalkingActivator();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTalkingActivator() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTalkingActivator);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTalkingActivator

// @f4 0x1429c2910  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSTalkingActivator(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429c2920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTalkingActivator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTalkingActivator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTalkingActivator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTalkingActivator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTalkingActivator

// @f4 0x1429c2930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTalkingActivator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTalkingActivator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTalkingActivator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTalkingActivator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTalkingActivator

// @f4 0x1429c2940  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTalkingActivator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTalkingActivator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTalkingActivator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTalkingActivator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTalkingActivator

// @f4 0x1429c2950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTalkingActivator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTalkingActivator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTalkingActivator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTalkingActivator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTalkingActivator

// @f4 0x1429c2960  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSTalkingActivator {
extern float DEG_1_BGSTalkingActivator;
extern float real_41700000;
extern float DEG_15_BGSTalkingActivator;

void init_DEG_15_BGSTalkingActivator()
{
	DEG_15_BGSTalkingActivator = real_41700000 * DEG_1_BGSTalkingActivator;
}
}   // namespace ns_init_DEG_15_BGSTalkingActivator

// @f4 0x1429c2980  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSTalkingActivator;
extern float DEG_1_BGSTalkingActivator;

void init_DEG_1_BGSTalkingActivator()
{
    DEG_1_BGSTalkingActivator = DEG_TO_RAD_BGSTalkingActivator;
}

// @f4 0x1429c29a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTalkingActivator[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTalkingActivator()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTalkingActivator, 0);
}

// @f4 0x1429c29b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTalkingActivator {
extern float fHk2BSScaleSC_BGSTalkingActivator;
extern float fBS2HkScaleSC_BGSTalkingActivator;

float init_bhkConvert_fBS2HkScaleSC_BGSTalkingActivator()
{
    fBS2HkScaleSC_BGSTalkingActivator = 1.0f / fHk2BSScaleSC_BGSTalkingActivator;
    return 1.0f / fHk2BSScaleSC_BGSTalkingActivator;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTalkingActivator

// @f4 0x1429c29d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTalkingActivator {
extern float DEG_15_BGSTalkingActivator;
extern float fMaxAngleToConsiderForwardC_BGSTalkingActivator;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTalkingActivator()
{
    fMaxAngleToConsiderForwardC_BGSTalkingActivator = DEG_15_BGSTalkingActivator;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTalkingActivator

// @f4 0x1429c29f0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTalkingActivator {
extern float DEG_15_BGSTalkingActivator;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTalkingActivator;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTalkingActivator()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTalkingActivator = DEG_15_BGSTalkingActivator;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTalkingActivator

// @f4 0x1429c2a10  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTalkingActivator {
extern float DEG_1_BGSTalkingActivator;
extern float fSmallAngleS_BGSTalkingActivator;

void init_Movement_Constants_fSmallAngleS_BGSTalkingActivator()
{
    fSmallAngleS_BGSTalkingActivator = DEG_1_BGSTalkingActivator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTalkingActivator

// @f4 0x1429c2a30  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTalkingActivator {
extern float DEG_1_BGSTalkingActivator;
extern float fSmallAngleSpeedS_BGSTalkingActivator;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTalkingActivator()
{
    fSmallAngleSpeedS_BGSTalkingActivator = DEG_1_BGSTalkingActivator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTalkingActivator

// @f4 0x1429c2a50  shared/tesforms/objects/BGSTalkingActivator.cpp:57
namespace ns_init_sTalkingActivatorFactory {
extern const unsigned char ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_vftable[]; // src: PDB 1.10.155 (ConcreteObjectFormFactory<BGSTalkingActivator,28,33,0>::vftable)
extern unsigned __int64 sTalkingActivatorFactory; // src: PDB 1.10.155 (sTalkingActivatorFactory)

void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory); // src: PDB 1.10.155 (IFormFactory::RegisterFormFactory)
__int64 atexit_atonexit(__int64 func); // src: PDB 1.10.155 (atexit)
void atexit_sTalkingActivatorFactory(void); // src: PDB 1.10.155 (dynamic atexit destructor for sTalkingActivatorFactory)

// src: PDB 1.10.155 (anonymous namespace dynamic initializer for sTalkingActivatorFactory)
__int64 init_sTalkingActivatorFactory()
{
    IFormFactory_RegisterFormFactory(0x1Cu, &sTalkingActivatorFactory);
    sTalkingActivatorFactory = (unsigned __int64)ConcreteObjectFormFactory_BGSTalkingActivator_28_33_0_vftable;
    return atexit_atonexit((__int64)atexit_sTalkingActivatorFactory);
}
}   // namespace ns_init_sTalkingActivatorFactory

// @f4 0x1429c2a80  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_BGSTalkingActivator;
extern "C" float vBS2HkScaleSC_BGSTalkingActivator;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSTalkingActivator;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSTalkingActivator;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSTalkingActivator()
{
    float v = fBS2HkScaleSC_BGSTalkingActivator;
    vBS2HkScaleSC_BGSTalkingActivator = v;
    vBS2HkScaleSC_m128_f32_1_BGSTalkingActivator = v;
    vBS2HkScaleSC_m128_f32_2_BGSTalkingActivator = v;
}

// @f4 0x1429c2ab0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTalkingActivator {
extern "C" float fHk2BSScaleSC_BGSTalkingActivator;
extern "C" float vHk2BSScaleSC_BGSTalkingActivator;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSTalkingActivator;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSTalkingActivator;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSTalkingActivator()
{
    float v = fHk2BSScaleSC_BGSTalkingActivator;
    vHk2BSScaleSC_BGSTalkingActivator = v;
    vHk2BSScaleSC_m128_f32_1_BGSTalkingActivator = v;
    vHk2BSScaleSC_m128_f32_2_BGSTalkingActivator = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTalkingActivator

// @f4 0x142b63730
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b63790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTalkingActivator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTalkingActivator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTalkingActivator

// @f4 0x142b637a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTalkingActivator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTalkingActivator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTalkingActivator

// @f4 0x142b637b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTalkingActivator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTalkingActivator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTalkingActivator

// @f4 0x142b637c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTalkingActivator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTalkingActivator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTalkingActivator
