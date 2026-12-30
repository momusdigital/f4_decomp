// Functions of shared/tesforms/objects/TESFlora in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TESProduceForm.h"
#include "enums/BSContainer.h"

// @f4 0x1403134f0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESFlora_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140313510  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESFlora_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESFlora_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140313550  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESFlora_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140313560  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESFlora_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFlora_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESFlora_lambda_3917b636_operator_call

// @f4 0x1403135b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFlora_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFlora_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESFlora_lambda_4b841932_operator_call

// @f4 0x140313600  shared/tesforms/objects/TESFlora.cpp:59
namespace ns_TESFlora_ctor {
uint64_t TESObjectACTI_ctor();
uint64_t TESProduceForm_ctor(uint64_t);
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESObjectACTI_InitializeData(uint64_t);

extern unsigned char TESFlora_vftable_TESBoundAnimObject[];
extern unsigned char TESFlora_vftable_TESFullName[];
extern unsigned char TESFlora_vftable_BGSModelMaterialSwap[];
extern unsigned char TESFlora_vftable_BGSDestructibleObjectForm[];
extern unsigned char TESFlora_vftable_BGSOpenCloseForm[];
extern unsigned char TESFlora_vftable_BaseFormComponent[];
extern unsigned char TESFlora_vftable_IKeywordFormBase[];
extern unsigned char TESFlora_vftable_BGSPropertySheet[];
extern unsigned char TESFlora_vftable_BGSForcedLocRefType[];
extern unsigned char TESFlora_vftable_BGSNativeTerminalForm[];
extern unsigned char TESFlora_vftable[];

uint64_t TESFlora_ctor(uint64_t self)
{
    TESObjectACTI_ctor();
    TESProduceForm_ctor(self + 0x148);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESFlora_vftable_TESBoundAnimObject);
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(TESFlora_vftable_TESFullName);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x29;
    *reinterpret_cast<uint64_t*>(self + 0x78) = reinterpret_cast<uintptr_t>(TESFlora_vftable_BGSModelMaterialSwap);
    *reinterpret_cast<uint64_t*>(self + 0xb8) = reinterpret_cast<uintptr_t>(TESFlora_vftable_BGSDestructibleObjectForm);
    *reinterpret_cast<uint64_t*>(self + 0xc8) = reinterpret_cast<uintptr_t>(TESFlora_vftable_BGSOpenCloseForm);
    *reinterpret_cast<uint64_t*>(self + 0xd0) = reinterpret_cast<uintptr_t>(TESFlora_vftable_BaseFormComponent);
    *reinterpret_cast<uint64_t*>(self + 0xd8) = reinterpret_cast<uintptr_t>(TESFlora_vftable_IKeywordFormBase);
    *reinterpret_cast<uint64_t*>(self + 0xf0) = reinterpret_cast<uintptr_t>(TESFlora_vftable_BGSPropertySheet);
    *reinterpret_cast<uint64_t*>(self + 0x100) = reinterpret_cast<uintptr_t>(TESFlora_vftable_BGSForcedLocRefType);
    *reinterpret_cast<uint64_t*>(self + 0x110) = reinterpret_cast<uintptr_t>(TESFlora_vftable_BGSNativeTerminalForm);
    *reinterpret_cast<uint64_t*>(self + 0x148) = reinterpret_cast<uintptr_t>(TESFlora_vftable);
    TESForm_SetInitialized(self, 1);
    TESObjectACTI_InitializeData(self);
    return self;
}
}   // namespace ns_TESFlora_ctor

// @f4 0x1403136e0  shared/tesforms/objects/TESFlora.cpp:67
namespace ns_TESFlora_dtor {
// Reference: FNV teskey.cpp lifecycle ordering; own target RTTI, vtables and disassembly determine this layout.
// TESFlora is an explicit ABI storage view, not a complete polymorphic header. Vtable addresses are named external data bindings.
extern const unsigned char TESFlora_vftable_TESBoundAnimObject[];
extern const unsigned char TESFlora_vftable_TESFullName[];
extern const unsigned char TESFlora_vftable_BGSModelMaterialSwap[];
extern const unsigned char TESFlora_vftable_BGSDestructibleObjectForm[];
extern const unsigned char TESFlora_vftable_BGSOpenCloseForm[];
extern const unsigned char TESFlora_vftable_BaseFormComponent[];
extern const unsigned char TESFlora_vftable_IKeywordFormBase[];
extern const unsigned char TESFlora_vftable_BGSPropertySheet[];
extern const unsigned char TESFlora_vftable_BGSForcedLocRefType[];
extern const unsigned char TESFlora_vftable_BGSNativeTerminalForm[];
extern const unsigned char TESFlora_vftable[];
extern const unsigned char BaseFormComponent_vftable[];
struct TESFlora;void TESObjectACTI_dtor(TESFlora*);
struct TESFlora {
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
unsigned __int64 pTerminal;
unsigned __int64 spEmbeddedNavmesh_pPtr;
unsigned __int64 pSoundLoop;
unsigned __int64 pSoundActivate;
unsigned __int64 pWaterForm;
unsigned __int64 field140;
const void* vtable148;
void TESObjectACTI_ClearData();~TESFlora();};
TESFlora::~TESFlora(){
vtable0=TESFlora_vftable_TESBoundAnimObject;
vtable68=TESFlora_vftable_TESFullName;
vtable78=TESFlora_vftable_BGSModelMaterialSwap;
vtableb8=TESFlora_vftable_BGSDestructibleObjectForm;
vtablec8=TESFlora_vftable_BGSOpenCloseForm;
vtabled0=TESFlora_vftable_BaseFormComponent;
vtabled8=TESFlora_vftable_IKeywordFormBase;
vtablef0=TESFlora_vftable_BGSPropertySheet;
vtable100=TESFlora_vftable_BGSForcedLocRefType;
vtable110=TESFlora_vftable_BGSNativeTerminalForm;
vtable148=TESFlora_vftable;
TESObjectACTI_ClearData();vtable148=BaseFormComponent_vftable;TESObjectACTI_dtor(this);}
}   // namespace ns_TESFlora_dtor

// @f4 0x1403137a0  shared/tesforms/objects/TESFlora.cpp:86
namespace ns_TESFlora_Load {
struct PluginFile;

struct TESFlora
{
    uint64_t unknown00;
    uint64_t SourceFiles_pArray;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unknown68;
    uint64_t strFullName_StringData_pData;
    uint64_t unknown78;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unknowna0;
    uint64_t pSwapForm;
    uint64_t unknownb0;
    uint64_t unknownb8;
    uint64_t pData;
    uint64_t unknownc8;
    uint64_t unknownd0;
    uint64_t unknownd8;
    uint64_t pKeywordsA;
    uint64_t unknowne8;
    uint64_t unknownf0;
    uint64_t pProperties;
    uint64_t unknown100;
    uint64_t pForcedType;
    uint64_t unknown110;
    uint64_t pTerminal;
    uint64_t spEmbeddedNavmesh_pPtr;
    uint64_t pSoundLoop;
    uint64_t pSoundActivate;
    uint64_t pWaterForm;
    uint64_t unknown140;
    uint64_t unknown148;
    uintptr_t harvestSound;
    uintptr_t ingredient;
    uint32_t harvestChances;

    bool Load(PluginFile* file);
};

void TESForm_LoadForm(TESFlora* flora, PluginFile* file);
void TESForm_SetInitialized(TESFlora* flora, bool enabled);
uint32_t TESFile_GetTESChunk(PluginFile* file);
bool TESFile_NextChunk(PluginFile* file);
void TESFile_GetChunkData_uint(PluginFile* file, void* data, uint32_t size);
void TESObjectACTI_LoadActivatorData(TESFlora* flora, PluginFile* file);

enum FloraChunk
{
    HarvestChances = 0x43504650,
    Ingredient = 0x47494650,
    HarvestSound = 0x4d414e53
};

inline uintptr_t ReadFormId(PluginFile* file)
{
    uint32_t formId = 0;
    TESFile_GetChunkData_uint(file, &formId, sizeof(formId));
    return formId;
}

bool TESFlora::Load(PluginFile* apFile)
{
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);
    uint32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk)
    {
        switch (chunk)
        {
        default:
            TESObjectACTI_LoadActivatorData(this, apFile);
            break;
        case HarvestSound:
            harvestSound = ReadFormId(apFile);
            break;
        case Ingredient:
            ingredient = ReadFormId(apFile);
            break;
        case HarvestChances:
            uint32_t tempChances;
            TESFile_GetChunkData_uint(apFile, &tempChances, sizeof(tempChances));
            harvestChances = tempChances;
            break;
        }
        if (!TESFile_NextChunk(apFile))
        {
            break;
        }
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_TESFlora_Load

// @f4 0x1403138a0  shared/tesforms/objects/TESFlora.cpp:73
namespace ns_TESFlora_InitItemImpl {
extern void TESObjectACTI_InitActivatorData(void *flora);
extern void TESForm_SetInitialized(void *form, bool initialized);
inline bool IsFloraInitialized(const void *flora) {
  return (*reinterpret_cast<const uint32_t *>(
              static_cast<const uint8_t *>(flora) + 0x10) >>
          3) &
         1;
}
// src: RTTI for TESFlora, reasoned one-time initialization hook.
void InitializeFloraOnce(void *flora) {
  if (!IsFloraInitialized(flora)) {
    TESObjectACTI_InitActivatorData(flora);
    TESForm_SetInitialized(flora, true);
  }
}
}   // namespace ns_TESFlora_InitItemImpl

// @f4 0x1403138e0  shared/tesforms/objects/TESFlora.cpp:186
namespace ns_TESFlora_Activate {
struct TESFlora;

struct TESFlora
{
    uint8_t pad0[0x148];
    unsigned char m8; // +0x8
};

void TESProduceForm_HandleActivate(void*);

void TESFlora_Activate(TESFlora* apArg1)
{
    TESProduceForm_HandleActivate(&apArg1->m8);
}
}   // namespace ns_TESFlora_Activate

// @f4 0x140313900  shared/tesforms/objects/TESFlora.cpp:195
namespace ns_TESFlora_GetActivateText {
// Engine string with a 16-bit length.
class BSString
{
public:
    char* data;
    uint16_t length;    // 0x08
    uint16_t capacity;  // 0x0a
};

struct Ingredient;

int FormatBSString(BSString* text, const char* format, ...);

// Reference to a placed object; only the form flags are read here.
struct TESObjectREFR
{
    uint8_t headerData[0x10];
    uint32_t iFormFlags;  // 0x10

    bool IsHarvested() const { return (iFormFlags >> 13) & 1; }
};

// Harvestable flora.  src: RTTI (owner class TESFlora)
struct TESFlora
{
    uint8_t headerData[0x158];
    Ingredient* produce;  // 0x158

    bool GetActivateText(TESObjectREFR* reference, BSString& text);
};

extern const char* sHarvest_uValue_str;
extern const char* sSteal_uValue_str;
extern const char str_s_s_2[];

bool TESObjectREFR_IsCrimeToActivate(TESObjectREFR* reference);
const char* TESObjectREFR_GetDisplayFullName(TESObjectREFR* reference);
bool TESObjectACTI_GetActivateText(TESFlora* flora, TESObjectREFR* reference, BSString& text);

// Builds the activation prompt for flora that still has something to harvest.
bool TESFlora::GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString)
{
    if (produce && !apItemActivated->IsHarvested())
    {
        if (TESObjectREFR_IsCrimeToActivate(apItemActivated))
        {
            FormatBSString(&arstrResultString, str_s_s_2, TESObjectREFR_GetDisplayFullName(apItemActivated), sSteal_uValue_str);
            return true;
        }
        if (TESObjectACTI_GetActivateText(this, apItemActivated, arstrResultString) && arstrResultString.length != 0)
            return true;
        const char* verb = TESObjectREFR_IsCrimeToActivate(apItemActivated) ? sSteal_uValue_str : sHarvest_uValue_str;
        FormatBSString(&arstrResultString, str_s_s_2, TESObjectREFR_GetDisplayFullName(apItemActivated), verb);
        return true;
    }
    return false;
}
}   // namespace ns_TESFlora_GetActivateText

// @f4 0x1403139d0  shared/tesforms/objects/TESFlora.cpp:170
struct Source
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

extern float real_40000000;
extern void* pPlayer_2;

void AIProcess_ProcessGreet_DIALOGUE_TYPE(void* object, void* source, uint32_t count, uint32_t flags, void* data, void* context, uint8_t first, uint8_t second, uint8_t third, uint8_t fourth);

uint32_t TESFlora_CalculateDoFavor(void* object, Source* source, uint8_t enabled, uint32_t mode, float value)
{
    if (enabled != 0)
    {
        if (value > real_40000000)
        {
            AIProcess_ProcessGreet_DIALOGUE_TYPE(source->unknown300, source, 4, 0x16, pPlayer_2, nullptr, 0, 0, 1, 0);
            return 3;
        }
    }
    return 0;
}

// @f4 0x140313a60  game/ai/AIProcess.h:1380
namespace ns_TESFlora_lambda_69724dd4_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESFlora_lambda_69724dd4_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESFlora_lambda_69724dd4_operator_call

// @f4 0x140313a90  game/ai/AIProcess.h:1395
namespace ns_TESFlora_lambda_e5be1ad4_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESFlora_lambda_e5be1ad4_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESFlora_lambda_e5be1ad4_operator_call

// @f4 0x140313ab0  shared/tesforms/objects/TESFlora.cpp:41
namespace ns_GetComponentsFLOR {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};

void* GetComponentsTESObjectACTI(Object*, int);

void* GetComponentsFLOR(Object* apForm, int auiType)
{
    if (auiType == 0x44525043)
    {
        if (apForm != 0)
        {
            return &apForm->m148;
        }
        return 0;
    }
    return GetComponentsTESObjectACTI(apForm, auiType);
}
}   // namespace ns_GetComponentsFLOR

// @f4 0x140313af0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFlora_lambda_7e22c62b_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140313b70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESFlora_lambda_f90c4816_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFlora_lambda_f90c4816_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESFlora_lambda_f90c4816_operator_call

// @f4 0x140313c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFlora_lambda_2c39b7c3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESFlora_lambda_2c39b7c3_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESFlora_lambda_2c39b7c3_operator_call

// @f4 0x140313c20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFlora_lambda_2c39b7c3_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESFlora_lambda_2c39b7c3_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESFlora_lambda_2c39b7c3_helper_func_cdecl

// @f4 0x140313c70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFlora_lambda_1f134bb2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFlora_lambda_1f134bb2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESFlora_lambda_1f134bb2_operator_call

// @f4 0x140313cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFlora_lambda_1f134bb2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFlora_lambda_1f134bb2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESFlora_lambda_1f134bb2_helper_func_cdecl

// @f4 0x140313d60  game/ai/AIProcess.h:1441
namespace ns_TESFlora_lambda_209c9c3b_operator_call {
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
}   // namespace ns_TESFlora_lambda_209c9c3b_operator_call

// @f4 0x140313da0  game/ai/AIProcess.h:1453
namespace ns_TESFlora_lambda_2f03bcbb_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESFlora_lambda_2f03bcbb_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESFlora_lambda_2f03bcbb_operator_call

// @f4 0x140313de0  game/ai/AIProcess.h:1441
namespace ns_TESFlora_lambda_8bacbaaf_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESFlora_lambda_8bacbaaf_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESFlora_lambda_8bacbaaf_operator_call

// @f4 0x140313e10  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESFlora_41_ctor {
class TESFlora;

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
ConcreteFormFactory<TESFlora, 41>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(41, this);
}
}   // namespace ns_ConcreteFormFactory_TESFlora_41_ctor

// @f4 0x140313e80  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESFlora_41_dtor {
class TESFlora;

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
ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(41);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESFlora_41_dtor

// @f4 0x140313f50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESFlora_41_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESFlora;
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

ConcreteFormFactory<TESFlora, 41>* ConcreteFormFactory_TESFlora_41_scalar_deleting_dtor(ConcreteFormFactory<TESFlora, 41>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESFlora_41_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140313fc0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESFlora_41_21_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESFlora;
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

ConcreteFormFactory<TESFlora, 41>* ConcreteObjectFormFactory_TESFlora_41_21_3_scalar_deleting_dtor(ConcreteFormFactory<TESFlora, 41>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESFlora_41_21_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140314030
struct MemoryManager;
struct TESFlora;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void TESFlora_dtor(TESFlora* flora);

TESFlora* TESFlora_scalar_deleting_dtor(TESFlora* flora, uint32_t flags)
{
    TESFlora_dtor(flora);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, flora, false);
    }
    return flora;
}

// @f4 0x140314090  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESFlora_41_Create {
class MemoryManager;
class TESFlora;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESFlora* TESFlora_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESFlora, static_cast<ENUM_FORM_ID>(41)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESFlora* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESFlora* ConcreteFormFactory<TESFlora, static_cast<ENUM_FORM_ID>(41)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x168;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESFlora_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESFlora_41_Create

// @f4 0x1403140e0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESFlora_41_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESFlora factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESFloraFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x29);
}
}   // namespace ns_ConcreteFormFactory_TESFlora_41_GetFormID

// @f4 0x1403140f0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESFlora_41_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESFlora_41_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESFlora_41_GetFormName

// @f4 0x140314100  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESFlora_41_21_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESFlora factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESFloraFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_TESFlora_41_21_3_GetObjectCategory

// @f4 0x140314110  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESFlora_41_21_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESFlora_41_21_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESFlora_41_21_3_GetObjectName

// @f4 0x140314120  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESFlora_41_21_3_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESFlora factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_TESFlora_41_21_3_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(21);
}
}   // namespace ns_ConcreteObjectFormFactory_TESFlora_41_21_3_GetObjectType

// @f4 0x140314130  shared/formcomponents/TESProduceForm.h:85

void TESProduceForm::SetHarvestSound(BGSSoundDescriptorForm* value) {
    pHarvestSound = value;
}

// @f4 0x1429c34b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESFlora {
extern float DEG_1_TESFlora;
extern float real_41700000;
extern float DEG_15_TESFlora;

void init_DEG_15_TESFlora()
{
	DEG_15_TESFlora = real_41700000 * DEG_1_TESFlora;
}
}   // namespace ns_init_DEG_15_TESFlora

// @f4 0x1429c34d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESFlora {
extern float DEG_TO_RAD_TESFlora;
extern float DEG_1_TESFlora;

void init_DEG_1_TESFlora()
{
    DEG_1_TESFlora = DEG_TO_RAD_TESFlora;
}
}   // namespace ns_init_DEG_1_TESFlora

// @f4 0x1429c34f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESFlora[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESFlora()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESFlora, 0);
}

// @f4 0x1429c3500  shared/tesforms/objects/TESFlora.cpp:53
extern unsigned char FLORregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsFLOR();

void init_FLORregister()
{
    RegisterComponentAccessFunction_ctor(FLORregister, 0x29, GetComponentsFLOR);
}

// @f4 0x1429c3520  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESFlora {
extern float fHk2BSScaleSC_TESFlora;
extern float fBS2HkScaleSC_TESFlora;

float init_bhkConvert_fBS2HkScaleSC_TESFlora()
{
    fBS2HkScaleSC_TESFlora = 1.0f / fHk2BSScaleSC_TESFlora;
    return 1.0f / fHk2BSScaleSC_TESFlora;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESFlora

// @f4 0x1429c3540  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFlora {
extern float DEG_15_TESFlora;
extern float fMaxAngleToConsiderForwardC_TESFlora;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFlora()
{
    fMaxAngleToConsiderForwardC_TESFlora = DEG_15_TESFlora;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFlora

// @f4 0x1429c3560  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFlora {
extern float DEG_15_TESFlora;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFlora;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFlora()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFlora = DEG_15_TESFlora;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFlora

// @f4 0x1429c3580  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESFlora {
extern float DEG_1_TESFlora;
extern float fSmallAngleS_TESFlora;

void init_Movement_Constants_fSmallAngleS_TESFlora()
{
    fSmallAngleS_TESFlora = DEG_1_TESFlora;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESFlora

// @f4 0x1429c35a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESFlora {
extern float DEG_1_TESFlora;
extern float fSmallAngleSpeedS_TESFlora;

void init_Movement_Constants_fSmallAngleSpeedS_TESFlora()
{
    fSmallAngleSpeedS_TESFlora = DEG_1_TESFlora;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESFlora

// @f4 0x1429c35c0  shared/tesforms/objects/TESFlora.cpp:34
namespace ns_init_sFloraFactory {
extern void* sFloraFactory;
extern void* ConcreteObjectFormFactory_TESFlora_41_21_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sFloraFactory();
int atexit_atonexit(void (*apFunc)());

void init_sFloraFactory()
{
	IFormFactory_RegisterFormFactory(0x29, &sFloraFactory);
	sFloraFactory = ConcreteObjectFormFactory_TESFlora_41_21_3_vftable;
	atexit_atonexit(atexit_sFloraFactory);
}
}   // namespace ns_init_sFloraFactory

// @f4 0x1429c35f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESFlora {
extern "C" float fBS2HkScaleSC_TESFlora;
extern "C" float vBS2HkScaleSC_TESFlora;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESFlora;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESFlora;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESFlora()
{
    float v = fBS2HkScaleSC_TESFlora;
    vBS2HkScaleSC_TESFlora = v;
    vBS2HkScaleSC_m128_f32_1_TESFlora = v;
    vBS2HkScaleSC_m128_f32_2_TESFlora = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESFlora

// @f4 0x1429c3620  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_TESFlora;
extern "C" float vHk2BSScaleSC_TESFlora;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESFlora;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESFlora;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESFlora()
{
    float v = fHk2BSScaleSC_TESFlora;
    vHk2BSScaleSC_TESFlora = v;
    vHk2BSScaleSC_m128_f32_1_TESFlora = v;
    vHk2BSScaleSC_m128_f32_2_TESFlora = v;
}

// @f4 0x142b63d10
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFlora()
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

// @f4 0x142b63db0
namespace ns_atexit_sFloraFactory {
struct FloraFormFactory
{
    const void* const* dispatch;
};

extern FloraFormFactory sFloraFactory;
extern const void* const ConcreteFormFactory_TESFlora_41_vftable[];

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(FloraFormFactory* factory);

void atexit_sFloraFactory()
{
    const uint8_t floraFormType = 0x29;
    sFloraFactory.dispatch = ConcreteFormFactory_TESFlora_41_vftable;
    IFormFactory_UnregisterFormFactory(floraFormType);
    IFormFactory_dtor(&sFloraFactory);
}
}   // namespace ns_atexit_sFloraFactory
