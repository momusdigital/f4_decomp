// Functions of shared/tesforms/objects/TESObjectDOOR in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include "ENUM_FORM_ID.h"
#include "BSTArray_inst.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/BSTArrayIterator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PolymorphicObject.h"
#include "shared/RegisteredObject.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "shared/HandleOwner.h"
#include "NiObjectNET.h"
#include "shared/Visitor.h"
#include "fields/ProcessLists.h"
#include "types/DoorTeleportData.h"
#include "types/BGSDialogueBranch.h"
#include "types/TESObjectCELL.h"
#include "types/TESObject.h"
#include "types/NiCamera.h"
#include "types/BGSPreviewTransform.h"
#include "types/TESFullName.h"
#include "types/ExtraDataList.h"
#include "types/BSGeometry.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x14033ac40  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESObjectDOOR_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14033ac60  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESObjectDOOR_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESObjectDOOR_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14033aca0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObjectDOOR_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14033acb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectDOOR_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectDOOR_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectDOOR_lambda_3917b636_operator_call

// @f4 0x14033ad00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectDOOR_lambda_4b841932_operator_call {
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

bool TESObjectDOOR_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectDOOR_lambda_4b841932_operator_call

// @f4 0x14033ad70  bsmain/Setting.h:704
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

int TESObjectDOOR_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x14033add0  bsmain/Setting.h:728
namespace ns_TESObjectDOOR_lambda_8070c6ed_operator_call {
struct Item;

// Item test; slot 4 reports whether an item passes.
class ItemCheck
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual bool Passes(Item* item);
};

// Visitor that folds an item check over every item into one result.
struct AllItemsPassVisitor
{
    bool* result;      // 0x00
    ItemCheck* check;  // 0x08

    int TESObjectDOOR_lambda_8070c6ed_operator_call(void* unused, Item* item);
};

// Clears the result when an item fails; always continues the visit.
int AllItemsPassVisitor::TESObjectDOOR_lambda_8070c6ed_operator_call(void* unused, Item* apSetting)
{
    if (apSetting)
    {
        *result &= check->Passes(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_8070c6ed_operator_call

// @f4 0x14033ae10  shared/tesforms/objects/TESObjectDOOR.cpp:160
namespace ns_DoorLockpick_RegisterSink {
struct Object;
struct Owner;
Owner* DoorLockpick_QEventSource(Object* object);
void BSTEventSource_DoorLockpick_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DoorLockpick_RegisterSink(Object* apSink)
{
    BSTEventSource_DoorLockpick_Event_RegisterSink(DoorLockpick_QEventSource(apSink), apSink);
}
}   // namespace ns_DoorLockpick_RegisterSink

// @f4 0x14033ae40  shared/tesforms/objects/TESObjectDOOR.cpp:165
namespace ns_DoorLockpick_UnregisterSink {
struct Object;
struct Owner;
Owner* DoorLockpick_QEventSource(Object* object);
void BSTEventSource_DoorLockpick_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DoorLockpick_UnregisterSink(Object* apSink)
{
    BSTEventSource_DoorLockpick_Event_UnregisterSink(DoorLockpick_QEventSource(apSink), apSink);
}
}   // namespace ns_DoorLockpick_UnregisterSink

// @f4 0x14033ae70  shared/tesforms/objects/TESObjectDOOR.cpp:183
namespace ns_TESObjectDOOR_ctor {
uint64_t TESBoundAnimObject_ctor();
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t BGSModelMaterialSwap_ctor(uint64_t);
uint64_t BGSDestructibleObjectForm_ctor(uint64_t);
uint64_t BGSKeywordForm_ctor(uint64_t);
uint64_t BGSNativeTerminalForm_ctor(uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char TESFullName_vftable[];
extern unsigned char BGSOpenCloseForm_vftable[];
extern unsigned char TESObjectDOOR_vftable_TESBoundAnimObject[];
extern unsigned char TESObjectDOOR_vftable_TESFullName[];
extern unsigned char TESObjectDOOR_vftable_BGSModelMaterialSwap[];
extern unsigned char TESObjectDOOR_vftable_BGSDestructibleObjectForm[];
extern unsigned char TESObjectDOOR_vftable_BGSOpenCloseForm[];
extern unsigned char TESObjectDOOR_vftable_BaseFormComponent[];
extern unsigned char TESObjectDOOR_vftable_IKeywordFormBase[];
extern unsigned char TESObjectDOOR_vftable_BGSNativeTerminalForm[];

uint64_t TESObjectDOOR_ctor(uint64_t self)
{
    TESBoundAnimObject_ctor();
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(TESFullName_vftable);
    BGSLocalizedString_ctor(self + 0x70);
    BGSModelMaterialSwap_ctor(self + 0x78);
    BGSDestructibleObjectForm_ctor(self + 0xb8);
    *reinterpret_cast<uint64_t*>(self + 0xc8) = reinterpret_cast<uintptr_t>(BGSOpenCloseForm_vftable);
    BGSKeywordForm_ctor(self + 0xd0);
    BGSNativeTerminalForm_ctor(self + 0xf0);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_TESBoundAnimObject);
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_TESFullName);
    *reinterpret_cast<uint64_t*>(self + 0x78) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_BGSModelMaterialSwap);
    *reinterpret_cast<uint64_t*>(self + 0xb8) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_BGSDestructibleObjectForm);
    *reinterpret_cast<uint64_t*>(self + 0xc8) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_BGSOpenCloseForm);
    *reinterpret_cast<uint64_t*>(self + 0xd0) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_BaseFormComponent);
    *reinterpret_cast<uint64_t*>(self + 0xd8) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_IKeywordFormBase);
    *reinterpret_cast<uint64_t*>(self + 0xf0) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_BGSNativeTerminalForm);
    BGSLocalizedString_ctor(self + 0x108);
    BGSLocalizedString_ctor(self + 0x110);
    BSTArrayHeapAllocator_ctor(self + 0x138);
    BSTArrayBase_ctor(self + 0x148);
    *reinterpret_cast<uint64_t*>(self + 0x118) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x120) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x128) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint8_t*>(self + 0x130) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x20;
    return self;
}
}   // namespace ns_TESObjectDOOR_ctor

// @f4 0x14033afc0  shared/tesforms/objects/TESObjectDOOR.cpp:192
namespace ns_TESObjectDOOR_dtor {
extern uint8_t BaseFormComponent_vftable[];
extern uint8_t BGSOpenCloseForm_vftable[];
extern uint8_t TESObjectDOOR_vftable_TESBoundAnimObject[];
extern uint8_t TESObjectDOOR_vftable_TESFullName[];
extern uint8_t TESObjectDOOR_vftable_BGSModelMaterialSwap[];
extern uint8_t TESObjectDOOR_vftable_BGSDestructibleObjectForm[];
extern uint8_t TESObjectDOOR_vftable_BGSOpenCloseForm[];
extern uint8_t TESObjectDOOR_vftable_BaseFormComponent[];
extern uint8_t TESObjectDOOR_vftable_IKeywordFormBase[];
extern uint8_t TESObjectDOOR_vftable_BGSNativeTerminalForm[];
extern void BGSModelMaterialSwap_dtor(uint64_t);
extern void BGSDestructibleObjectForm_dtor(uint64_t);
extern void BGSKeywordForm_dtor(uint64_t);
extern void TESBoundAnimObject_dtor(uint64_t);
extern void TESObjectDOOR_ClearData(void);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSFixedStringCS_dtor(uint64_t);

void TESObjectDOOR_dtor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_TESBoundAnimObject);
  self[0xd] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_TESFullName);
  self[0xf] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_BGSModelMaterialSwap);
  self[0x17] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_BGSDestructibleObjectForm);
  self[0x19] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_BGSOpenCloseForm);
  self[0x1a] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_BaseFormComponent);
  self[0x1b] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_IKeywordFormBase);
  self[0x1e] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_BGSNativeTerminalForm);
  TESObjectDOOR_ClearData();
  if (self[0x27] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0x27));
    *(uint32_t *)(self + 0x29) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x29));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 0x27));
  BSFixedStringCS_dtor((uint64_t)(self + 0x22));
  BSFixedStringCS_dtor((uint64_t)(self + 0x21));
  self[0x1e] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  BGSKeywordForm_dtor((uint64_t)(self + 0x1a));
  self[0x19] = reinterpret_cast<uint64_t>(BGSOpenCloseForm_vftable);
  BGSDestructibleObjectForm_dtor((uint64_t)(self + 0x17));
  BGSModelMaterialSwap_dtor((uint64_t)(self + 0xf));
  BSFixedStringCS_dtor((uint64_t)(self + 0xe));
  self[0xd] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  TESBoundAnimObject_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_TESObjectDOOR_dtor

// @f4 0x14033b110  shared/tesforms/objects/TESObjectDOOR.cpp:199
namespace ns_TESObjectDOOR_InitializeData {
// Sets a door form's data to its defaults: no sounds, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;

// src: RTTI (TESObjectDOOR)
class TESObjectDOOR
{
public:
    void InitializeData();

    unsigned char unknown000[0x118];
    BGSSoundDescriptorForm* openSound;
    BGSSoundDescriptorForm* closeSound;
    BGSSoundDescriptorForm* loopSound;
    int8_t flags;
};

void TESObjectDOOR::InitializeData()
{
    openSound = 0;
    closeSound = 0;
    loopSound = 0;
    flags = 0;
}
}   // namespace ns_TESObjectDOOR_InitializeData

// @f4 0x14033b250  shared/tesforms/objects/TESObjectDOOR.cpp:312
namespace ns_TESObjectDOOR_Load {
extern void* BSTArrayBase_IAllocatorFunctor_vftable[];

class BSFile;
class TESObjectCELL;
struct TESFile
{
    int32_t m_lastError;
    TESFile* pThreadSafeParent;
    unsigned char threadFileMap[0x30];
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char filename[260];
    char directory[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    uint32_t m_currentform_form;
    uint32_t m_currentform_length;
    uint32_t m_currentform_flags;
    uint32_t m_currentform_iFormID;
    uint32_t m_currentform_iVersionControl;
    uint16_t m_currentform_sFormVersion;
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

struct ScratchChunk
{
    void* data;
};

struct FullNameComponent
{
    void** dispatch;
    const char* name;
};

struct DescriptionComponent
{
    void** dispatch;
    uint64_t descriptionOffset;
    uint64_t descriptionLength;
};

struct ModelComponent
{
    void** dispatch;
    const char* modelPath;
    void* textures;
    void* materials;
    void* alternateTextures;
    uint64_t materialSwap;
    uint64_t colorRemapIndex;
    float colorRemapScale;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct BoundDoor : ObjectForm { char boundData[0x48]; };
struct Destructible { void** dispatch; void* data; void* flags; };
struct DestinationArray : BSTArrayHeapAllocator, BSTArrayBase
{

};

struct TESObjectDOOR : BoundDoor, FullNameComponent, ModelComponent, Destructible
{
    char keywordData[0x28];
    uint64_t pTerminal;
    uint64_t openingState;
    const char* AltOpenText;
    const char* AltCloseText;
    uint64_t openSound, closeSound, loopSound;
    unsigned char flags;
    DestinationArray RandomTeleports;
    bool TESObjectDOOR_Load(TESFile*);
};
extern __declspec(thread) int32_t etMemContextS;
unsigned char TESFile_GetTESForm(TESFile*);
void BGSLocalizedString_LoadChunk(void*,TESFile*);
void BGSKeywordForm_Load(void*,TESFile*);
void BGSDestructibleObjectForm_LoadChunk(Destructible*,TESFile*);
void TESForm_LoadForm(TESObjectDOOR*, TESFile*);
void TESForm_SetInitialized(TESObjectDOOR*, bool);
int32_t TESFile_GetTESChunk(TESFile*);
bool TESFile_NextChunk(TESFile*);
bool TESFile_GetChunkData_uint(TESFile*, void*, uint32_t);
void TESForm_LoadVMData(TESObjectDOOR*, TESFile*);
void TESModel_LoadModelChunk(ModelComponent*, TESFile*);
void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void TESFullName_LoadFullNameChunk(FullNameComponent*, TESFile*);
void BGSMod_Template_Items_Load(void*, TESFile*);
void TESForm_LoadSoundTagComponent(TESObjectDOOR*, TESFile*);
enum SubrecordType
{
    kMODC = 0x43444f4d,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODS = 0x53444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kDAMC = 0x434d4144,
    kVMAD = 0x44414d56,
    kEDID = 0x44494445,
    kOBND = 0x444e424f,
    kDSTD = 0x44545344,
    kOBTE = 0x4554424f,
    kFULL = 0x4c4c5546,
    kOBML = 0x4c4d424f,
    kANAM = 0x4d414e41,
    kBNAM = 0x4d414e42,
    kCNAM = 0x4d414e43,
    kFNAM = 0x4d414e46,
    kONAM = 0x4d414e4f,
    kSNAM = 0x4d414e53,
    kTNAM = 0x4d414e54,
    kNTRM = 0x4d52544e,
    kPTRN = 0x4e525450,
    kOBLT = 0x544c424f,
    kSTCP = 0x50435453,
    kDEST = 0x54534544,
    kKSIZ = 0x5a49534b
};
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool TESObjectDOOR::TESObjectDOOR_Load(TESFile* apFile)
{
    AllocationContext allocation;
    allocation.Enter(98);
    if (TESFile_GetTESForm(apFile) != 32) {
        allocation.Leave();
        return false;
    }
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);

    int32_t chunk = TESFile_GetTESChunk(apFile);

    typedef void (*ReadComponent)(TESObjectDOOR*, TESFile*);
    typedef void (*SetEditorID)(TESObjectDOOR*, const char*);
    typedef void* (*GetObjectTemplate)(TESObjectDOOR*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            TESForm_LoadVMData(this, apFile);
            break;
        case kMODC: {
            float fval = 0.0f;
            TESFile_GetChunkData_uint(apFile, &fval, sizeof(fval));
            static_cast<ModelComponent*>(this)->colorRemapScale = fval;
            break;
        }
        case kMODD:
        case kMODL:
        case kMODT:
        case kMOSD:
            TESModel_LoadModelChunk(this, apFile);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, apFile);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk buffer;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->m_actualChunkSize, 8);
            char* name = static_cast<char*>(buffer.data);
            TESFile_GetChunkData_uint(apFile, name, apFile->m_actualChunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
            context.Leave();
            break;
        }
        case kFULL:
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                BGSMod_Template_Items_Load(objectTemplate, apFile);
            break;
        }
        case kMODS: {
            uint32_t materialSwapID = 0;
            TESFile_GetChunkData_uint(apFile, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, apFile);
            break;

        case kANAM: {
            uint32_t id = 0;
            TESFile_GetChunkData_uint(apFile, &id, sizeof(id));
            closeSound = id;
            break;
        }
        case kBNAM: {
            uint32_t id = 0;
            TESFile_GetChunkData_uint(apFile, &id, sizeof(id));
            loopSound = id;
            break;
        }
        case kSNAM: {
            uint32_t id = 0;
            TESFile_GetChunkData_uint(apFile, &id, sizeof(id));
            openSound = id;
            break;
        }
        case kNTRM: {
            uint32_t id = 0;
            TESFile_GetChunkData_uint(apFile, &id, sizeof(id));
            pTerminal = id;
            break;
        }

        case kTNAM: {
            uint32_t id = 0;
            TESFile_GetChunkData_uint(apFile, &id, sizeof(id));
            uint64_t destination = id;
            DestinationArray& array = RandomTeleports;
            uint32_t slot;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
                slot = array.AddUninitialized(allocator, array.capacity, sizeof(destination));
                // Target temporary allocator teardown resets its base dispatch.
                *reinterpret_cast<void***>(&allocator)=BSTArrayBase_IAllocatorFunctor_vftable;
            }
            new (static_cast<uint64_t*>(array.data) + slot) uint64_t(destination);
            break;
        }
        case kFNAM:
            TESFile_GetChunkData_uint(apFile, &flags, sizeof(flags));
            break;
        case kONAM:
            BGSLocalizedString_LoadChunk(&AltOpenText, apFile);
            break;
        case kCNAM:
            BGSLocalizedString_LoadChunk(&AltCloseText, apFile);
            break;
        case kDAMC:
        case kDSTD:
        case kDEST:
            BGSDestructibleObjectForm_LoadChunk(this, apFile);
            break;
        case kKSIZ:
            BGSKeywordForm_Load(keywordData, apFile);
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }

    allocation.Leave();
    return true;
}
}   // namespace ns_TESObjectDOOR_Load

// @f4 0x14033c9b0  shared/tesforms/objects/TESObjectDOOR.cpp:1230
namespace ns_TESObjectDOOR_GetActivateText {

struct BSString {
    uint64_t unk00;
};

struct TESObjectDOOR {
    uint8_t unk00[0x108];
    BSFixedString name1;
    BSFixedString name2;
    uint8_t unk118[0x18];
    uint8_t cFlags;
};

struct TESObjectREFR {
    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;
};

struct DoorTeleport {
    uint64_t unk00;
};

struct TESKey {
    uint8_t unk00[0x14];
    uint32_t iFormID;
    uint8_t unk18[0x58];
    BSFixedString localized;
};

struct REFR_LOCK {
    uint64_t unk00;
    TESKey* pKey;
    uint8_t cFlags;
};

struct ExtraLock {
    uint8_t unk00[0x18];
    REFR_LOCK* lock;
};


struct BGSLocalizedString {
    uint64_t StringData;
};


struct LockLevelEntry {
    uint64_t unk00;
    const char* label;
};

extern const char* sOpen_uValue_str;
extern const char* sClose_uValue_str;
extern const char* sUnlock_uValue_str;
extern Actor* pPlayer_2;
extern LockLevelEntry* pLockLevelNames[];
extern const char str_s_s_3;
extern const char str_s_s_s_2;
extern const char str_s_s_2;

bool TESObjectREFR_GetInaccessible(const TESObjectREFR* refr);
bool BGSLocalizedString_QEmpty(const BSFixedString* str);
const char* BGSLocalizedString_QString(const BSFixedString* str);
DoorTeleport* TESObjectREFR_GetTeleport(const TESObjectREFR* refr);
ExtraLock* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(TESObjectREFR* refr);
REFR_LOCK* TESObjectREFR_GetLock(const TESObjectREFR* refr);
bool TESObjectDOOR_CanActorIgnoreLock(TESObjectREFR* refr, Actor* actor, bool first, bool second);
int REFR_LOCK_GetLockLevel(const REFR_LOCK* lock, const TESObjectREFR* refr);
char const* const* ExtraDataList_GetTeleportName(void* form);
void BSFixedStringCS_ctor_2(BGSLocalizedString* name, char const* const* strings);
uint32_t BGSLocalizedString_QLength(const BGSLocalizedString* name);
const BGSLocalizedString& DoorTeleportData_GetTeleportCellMapName(const DoorTeleport* teleport);
void BSFixedStringCS_operator_assign(BGSLocalizedString* name, const BGSLocalizedString& source);
bool REFR_LOCK_IsInaccessible(int level);
bool TESObjectREFR_HasObjectId(Actor* actor, uint32_t flag, bool check);
void BSFixedStringCS_dtor(BGSLocalizedString* name);
uint32_t BGSOpenCloseForm_GetOpenState(TESObjectREFR* refr);
const char* TESObjectREFR_GetDisplayFullName(TESObjectREFR* refr);
int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString* out, const char* format, ...);

bool TESObjectDOOR_GetActivateText(TESObjectDOOR* door, TESObjectREFR* apItemActivated, BSString* arstrResultString)
{
    if (!TESObjectREFR_GetInaccessible(apItemActivated)) {
        const char* name1 = BGSLocalizedString_QEmpty(&door->name1)
            ? sOpen_uValue_str
            : BGSLocalizedString_QString(&door->name1);
        const char* name2 = BGSLocalizedString_QEmpty(&door->name2)
            ? sClose_uValue_str
            : BGSLocalizedString_QString(&door->name2);

        DoorTeleport* teleport = TESObjectREFR_GetTeleport(apItemActivated);
        ExtraLock* extraLock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(apItemActivated);
        REFR_LOCK* lock;
        if (extraLock) {
            extraLock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(apItemActivated);
            lock = extraLock->lock;
        } else {
            lock = TESObjectREFR_GetLock(apItemActivated);
        }

        bool showLock = lock != 0 && (lock->cFlags & 1) != 0
            && !TESObjectDOOR_CanActorIgnoreLock(apItemActivated, pPlayer_2, true, true);
        int lockLevel = lock ? REFR_LOCK_GetLockLevel(lock, apItemActivated) : 9;

        if (teleport) {
            if ((door->cFlags & 0x40) == 0) {
                BGSLocalizedString teleName;
                BSFixedStringCS_ctor_2(&teleName, ExtraDataList_GetTeleportName(apItemActivated->spExtraList));
                if (BGSLocalizedString_QLength(&teleName) == 0)
                    BSFixedStringCS_operator_assign(&teleName, DoorTeleportData_GetTeleportCellMapName(teleport));

                if (showLock) {
                    if (REFR_LOCK_IsInaccessible(lockLevel)) {
                        const char* label = pLockLevelNames[lockLevel]->label;
                        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arstrResultString, &str_s_s_3,
                            BGSLocalizedString_QString((const BSFixedString *)(&teleName)), label);
                    } else {
                        const char* lockText;
                        if (lock->pKey && TESObjectREFR_HasObjectId(pPlayer_2, lock->pKey->iFormID, true))
                            lockText = BGSLocalizedString_QString(&lock->pKey->localized);
                        else
                            lockText = pLockLevelNames[lockLevel]->label;
                        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arstrResultString, &str_s_s_s_2,
                            BGSLocalizedString_QString((const BSFixedString *)(&teleName)), sUnlock_uValue_str, lockText);
                    }
                } else {
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arstrResultString, &str_s_s_2,
                        BGSLocalizedString_QString((const BSFixedString *)(&teleName)), name1);
                }
                BSFixedStringCS_dtor(&teleName);
            }
        } else {
            uint32_t kind = BGSOpenCloseForm_GetOpenState(apItemActivated);
            if (showLock) {
                if (REFR_LOCK_IsInaccessible(lockLevel)) {
                    const char* label = pLockLevelNames[lockLevel]->label;
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arstrResultString, &str_s_s_3, TESObjectREFR_GetDisplayFullName(apItemActivated), label);
                } else {
                    const char* lockText;
                    if (lock->pKey && TESObjectREFR_HasObjectId(pPlayer_2, lock->pKey->iFormID, true))
                        lockText = BGSLocalizedString_QString(&lock->pKey->localized);
                    else
                        lockText = pLockLevelNames[lockLevel]->label;
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arstrResultString, &str_s_s_s_2, TESObjectREFR_GetDisplayFullName(apItemActivated), sUnlock_uValue_str, lockText);
                }
            } else {
                uint32_t adjustedKind = kind - 1;
                if (adjustedKind > 1) {
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arstrResultString, &str_s_s_2, TESObjectREFR_GetDisplayFullName(apItemActivated), name1);
                } else {
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(arstrResultString, &str_s_s_2, TESObjectREFR_GetDisplayFullName(apItemActivated), name2);
                }
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectDOOR_GetActivateText

// @f4 0x14033cd30  shared/tesforms/objects/TESObjectDOOR.cpp:1460
#pragma push_macro("ConstructEventSource")
#pragma push_macro("NotifyQuickContainer")
namespace ns_TESObjectDOOR_HandlePlayerTeleport {
class TESObjectREFR;
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class TESObjectDOOR;
class TESWorldSpace {
public:
  bool CantTravelFrom() const;
};
class TESObjectCELL : public TESForm {
public:
  char cellData[0x20];
  unsigned short sCellFlags;
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
};
class DoorTeleportData {
public:
  TESObjectCELL *pTransitionCell;
  unsigned hLinkedDoor;
  NiPoint3 position, rotation;
  unsigned char cFlags;
  TESObjectCELL *GetTeleportCell();
  TESWorldSpace *GetTeleportWorldSpace();
  const NiPoint3 &GetTeleportPosition();
  const NiPoint3 &GetTeleportRotation();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0x88];
  TESObjectCELL *parentCell;
  char transform[0x20];
  TESForm *objectReference;
  bool GetInterior() const;
  TESWorldSpace *GetWorldspace();
  DoorTeleportData *GetTeleport() const;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = rEntry.spPointer.m_pObject;
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

extern const NiPoint3 NiPoint3_ZERO;
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
struct PLAYER_TARGET_LOC {
  TESWorldSpace *pWorld;
  TESObjectCELL *pInterior;
  DoorTeleportData *pTransitionTel;
  NiPoint3 Location, Angle;
  TESObjectREFR *pWalkThroughDoor;
  void (*pfnArrivalFunc)(__int64);
  __int64 iArrivalFuncData;
  ObjectRefHandle hFurnitureRef, hFastTravelMarker;
  float fFastTravelDist;
  bool bResetWeather, bAllowAutoSave, bPreventLoadMenu, bSkyTransition,
      bIsValid;
  PLAYER_TARGET_LOC() { Reset(); }
  void Reset() {
    pWorld = 0;
    pInterior = 0;
    pTransitionTel = 0;
    pWalkThroughDoor = 0;
    pfnArrivalFunc = 0;
    iArrivalFuncData = 0;
    Location = NiPoint3_ZERO;
    Angle = NiPoint3_ZERO;
    hFurnitureRef.iBits = BSUntypedPointerHandle_21_5_hNull;
    hFastTravelMarker.iBits = BSUntypedPointerHandle_21_5_hNull;
    fFastTravelDist = 0;
    bResetWeather = false;
    bAllowAutoSave = true;
    bSkyTransition = false;
    bIsValid = false;
    bPreventLoadMenu = false;
  }
};
class AIProcess {
public:
  void SetDoorActivated(ObjectRefHandle, bool);
};
class PlayerCharacter : public TESObjectREFR {
public:
  char actorData[0x218];
  AIProcess *currentProcess;
  char playerData[0xaf4];
  unsigned char bInsideMemoryHUDMode : 1, bXPSyncedWithHUDNotification : 1,
      bTravelUseDoor : 1, bTransporting : 1;
  void HaveFollowersRecheckPackages();
  void RequestPositionPlayer(const PLAYER_TARGET_LOC &);
};
struct ClearQuickContainerEvent {
  bool clear;
};
struct GlobalEvent {
  char singletonBase[16];
  char source;
};
extern GlobalEvent *BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent, BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent;
extern GlobalEvent *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
#define ConstructEventSource BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor
extern GlobalEvent *ConstructEventSource(GlobalEvent *, void *);
#define NotifyQuickContainer BSTEventSource_ClearQuickContainerEvent_Notify
extern void NotifyQuickContainer(void *, const ClearQuickContainerEvent &);
struct WorldState {
  char cellState[0x217];
  bool enteringInterior;
};
extern WorldState *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern bool bStaticWasInInterior;
extern PlayerCharacter *pPlayer_2;
extern __declspec(thread) unsigned etMemContextS;

struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned next) : previous(etMemContextS) {
    etMemContextS = next;
  }
  ~AutoMemContext() { etMemContextS = previous; }
};
class TESObjectDOOR : public TESForm {
public:
  void HandlePlayerTeleport(ObjectRefHandle) throw();
  static void DoorTeleportPlayerArrivalCallback(__int64);
};

// src: PC_PDB_2019 0x14033cd30
void TESObjectDOOR::HandlePlayerTeleport(
    ObjectRefHandle ahActivatedDoor) throw() {
  AutoMemContext context(102);
  NiPointer<TESObjectREFR> resolved;
  RefrHandles::GetSmartPointer(ahActivatedDoor, resolved);
  TESObjectREFR *spdoorref = resolved.m_pObject;
  if (spdoorref) {
    if (spdoorref->objectReference == this) {
      if (!pPlayer_2->GetInterior() &&
          !pPlayer_2->GetWorldspace()->CantTravelFrom())
        pPlayer_2->currentProcess->SetDoorActivated(ahActivatedDoor, false);
      pPlayer_2->bTransporting = true;
      pPlayer_2->HaveFollowersRecheckPackages();
      ClearQuickContainerEvent event = {};
      if (!BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent)
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent =
            ConstructEventSource(&BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->source);
      NotifyQuickContainer(&BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent->source, event);
      DoorTeleportData *teleport = spdoorref->GetTeleport();
      if (teleport) {
        TESObjectCELL *interior = teleport->GetTeleportCell();
        TESWorldSpace *world = teleport->GetTeleportWorldSpace();
        PLAYER_TARGET_LOC loc;
        loc.bIsValid = true;
        loc.Location = teleport->GetTeleportPosition();
        loc.Angle = teleport->GetTeleportRotation();
        loc.bResetWeather = false;
        loc.pfnArrivalFunc = DoorTeleportPlayerArrivalCallback;
        loc.iArrivalFuncData = reinterpret_cast<__int64>(spdoorref);
        if (interior && interior->IsInterior()) {
          loc.pInterior = interior;
          BSTSingletonSDMBase_pinstanceS_ProcessLists->enteringInterior = true;
        } else
          loc.pWorld = world;
        unsigned char flags = teleport->cFlags;
        bool prevent = (flags & 2) != 0, sky = (flags & 4) != 0;
        loc.bSkyTransition = sky;
        loc.bPreventLoadMenu = prevent;
        loc.bAllowAutoSave = prevent ^ true;
        pPlayer_2->RequestPositionPlayer(loc);
        bStaticWasInInterior = pPlayer_2->parentCell &&
                        pPlayer_2->parentCell->IsInterior();
      }
      pPlayer_2->bTransporting = false;
    }
  }
}
}   // namespace ns_TESObjectDOOR_HandlePlayerTeleport
#pragma pop_macro("ConstructEventSource")
#pragma pop_macro("NotifyQuickContainer")

// @f4 0x14033d010  shared/tesforms/objects/TESObjectDOOR.cpp:530
namespace ns_TESObjectDOOR_CalculateDoFavor {
class Actor;
class TESBoundObject;
class ActorValueInfo;
enum LOCK_LEVEL : int { KeyRequired = 4 };
enum PACKAGE_OBJECT_TYPE : int { AnyPackageObject };
enum COMMAND_REFUSAL_TYPE : int { CommandAccepted, RefuseTeleport, CannotUseDoor, RefuseCrime };
struct REFR_LOCK;
class TESObjectREFR {
public:
    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    bool IsAnOwner(const Actor*, bool, bool) const;
};
struct REFR_LOCK {
    unsigned char cBaseLevel;
    TESBoundObject* pKey;
    unsigned char cFlags;
    LOCK_LEVEL GetLockLevel(TESObjectREFR*) const;
    int GetLevel(TESObjectREFR*) const;
};
enum DIALOGUE_TYPE { CommandDialogue = 4 };
enum DIALOGUE_SUBTYPE { RefuseAction = 20, RefuseOwned = 22 };
class AIProcess {
public:
    bool ProcessGreet(Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
    void SetPCapLineFired(bool);
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};
class ActorValue {
public:
    char beforeLockpicking[0x138];
    ActorValueInfo* pLOCKPICKING;
};
struct RACE_DATA {
    char attributes[0x20];
    unsigned iFlags;
    bool GetFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
class TESRace {
public:
    char raceForm[0x180];
    RACE_DATA Data;
};
class Actor {
public:
    char referenceBases[0x58];
    ActorValueOwner values;
    char processState[0x300 - 0x60];
    AIProcess* pCurrentProcess;
    char actorData[0x418 - 0x308];
    TESRace* pRace;
    bool HasObjects(TESBoundObject*, PACKAGE_OBJECT_TYPE, int, unsigned, PACKAGE_OBJECT_TYPE&) const;
};
extern const float real_40000000;
extern TESObjectREFR* pPlayer_2;
extern TESBoundObject* pLockpick;

class TESObjectDOOR {
public:
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apItemActivated,
                                                   float afMoralityMult) const;
};

// src: PC_PDB_2019 0x14033d010
COMMAND_REFUSAL_TYPE TESObjectDOOR::CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apItemActivated,
                                                       float afMoralityMult) const {
    COMMAND_REFUSAL_TYPE eUseItem = CommandAccepted;
    DoorTeleportData* teleport = apItemActivated->GetTeleport();
    REFR_LOCK* lock = apItemActivated->GetLock();
    if (apActor->pRace->Data.GetFlag(20)) {
        eUseItem = CannotUseDoor;
    } else if (lock && (lock->cFlags & 1)) {
        if (abOwned && afMoralityMult > real_40000000) {
            apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseOwned, pPlayer_2, 0, false, false, true, false);
            eUseItem = RefuseCrime;
            goto done;
        }
        PACKAGE_OBJECT_TYPE matchId = AnyPackageObject;
        if (!lock->pKey || apActor->HasObjects(lock->pKey, AnyPackageObject, 1, 0, matchId) ||
            lock->GetLockLevel(apItemActivated) != KeyRequired) {
            if (apItemActivated->IsAnOwner(apActor, true, true))
                goto done;
            if (apActor->HasObjects(pLockpick, AnyPackageObject, 1, 0, matchId)) {
                const ActorValueInfo& lockpicking = *BSTSingletonImplicit<ActorValue>::QInstance().pLOCKPICKING;
                float skill = apActor->values.GetActorValue(lockpicking);
                if (skill >= lock->GetLevel(apItemActivated))
                    goto done;
            }
        }
        eUseItem = CannotUseDoor;
        apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, pPlayer_2, 0, false, false, true, false);
        apActor->pCurrentProcess->SetPCapLineFired(false);
    } else if (teleport) {
        eUseItem = RefuseTeleport;
        apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, pPlayer_2, 0, false, false, true, false);
        apActor->pCurrentProcess->SetPCapLineFired(false);
    }
done:
    return eUseItem;
}
}   // namespace ns_TESObjectDOOR_CalculateDoFavor

// @f4 0x14033d280  shared/tesforms/objects/TESObjectDOOR.cpp:1319
namespace ns_TESObjectDOOR_HandleOpenStart {
class TESObjectREFR;
struct Object;
struct TESBoundObject;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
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
	virtual void V50();
	virtual void V51();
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
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual unsigned __int64 V140();
	char pad08[0xc];
	unsigned int iFormID;
	char pad18[0xc8];
	TESBoundObject* data_pObjectReference;
};

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
};

struct TESBoundObject
{
	char pad00[0x10];
	unsigned int iFormFlags;
};

extern unsigned __int64 pPlayer_2;
unsigned __int64 TESObjectREFR_GetTeleport(TESObjectREFR*);
unsigned char PlayerCharacter_IsSleepingorResting(unsigned __int64);
void TESObjectREFR_PlayOneShotSoundAtRef(TESObjectREFR*, unsigned __int64);
unsigned __int64 BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(unsigned int, unsigned char);

void TESObjectDOOR_HandleOpenStart(Object* apThis, TESObjectREFR* apItemActivated, void*, bool abSnap)
{
	if (apItemActivated)
	{
	unsigned __int64 teleport = TESObjectREFR_GetTeleport(apItemActivated);
	unsigned __int64 v2;
	v2 = teleport;
	if (!teleport)
	{
	if (!(unsigned char)((unsigned char)abSnap))
	{
	if (apThis->u50)
	{
	unsigned char sleepingorResting = PlayerCharacter_IsSleepingorResting(pPlayer_2);
	if (!(unsigned char)sleepingorResting)
	{
	TESObjectREFR_PlayOneShotSoundAtRef(apItemActivated, apThis->u50);
	}
	}
	}
	unsigned __int64 r3 = apItemActivated->V140();
	unsigned __int64 v1;
	v1 = r3;
	if (r3)
	{
	unsigned __int64 v0;
	v0 = (unsigned __int64)apItemActivated->data_pObjectReference;
	if (!((unsigned char)(apItemActivated->data_pObjectReference->iFormFlags >> 4) & 1))
	{
	unsigned __int64 setDoorIDOpen = BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(apItemActivated->iFormID, 1);
	v0 = setDoorIDOpen;
	}
	v1 = v0;
	}
	v2 = v1;
	}
	}
}
}   // namespace ns_TESObjectDOOR_HandleOpenStart

// @f4 0x14033d4a0  shared/tesforms/objects/TESObjectDOOR.cpp:1341
namespace ns_TESObjectDOOR_HandleCloseStart {
class TESObjectREFR;
extern "C" void* TESObjectREFR_GetTeleport(void* self);
extern "C" bool PlayerCharacter_IsSleepingorResting(void* self);
extern "C" void TESObjectREFR_PlayOneShotSoundAtRef(void* self, void* arg);
extern "C" void* pPlayer_2;

class BGSTransform;
struct TESObjectDOOR {
    uint8_t unk00[0x58];
    BGSTransform* PreviewTransform_pTransform;
};

extern "C" void TESObjectDOOR_HandleCloseStart(TESObjectDOOR* self, TESObjectREFR* apItemActivated, uint8_t flag, bool abSnap)
{
    if (abSnap != 0) {
        return;
    }
    if (self->PreviewTransform_pTransform != nullptr && apItemActivated != nullptr) {
        if (TESObjectREFR_GetTeleport(apItemActivated) == nullptr) {
            if (!PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
                TESObjectREFR_PlayOneShotSoundAtRef(apItemActivated, self->PreviewTransform_pTransform);
            }
        }
    }
}
}   // namespace ns_TESObjectDOOR_HandleCloseStart

// @f4 0x14033dee0  shared/tesforms/objects/TESObjectDOOR.cpp:1621
namespace ns_TESObjectDOOR_CanActorIgnoreLock {
struct TESObjectREFR;
struct Actor;
typedef std::aligned_storage<0x40, 8>::type InteractionContext;

void DoorLock_ctor_TESObjectREFR(InteractionContext* context, TESObjectREFR* object);
bool TESObjectDOOR_CanActorIgnoreLock_DoorLock(InteractionContext* context, Actor* actor, TESObjectREFR* object,
                   bool allowInteraction, bool notify);

struct TESObjectREFR {
    bool TESObjectDOOR_CanActorIgnoreLock(Actor* actor, bool allowInteraction, bool notify);
};

bool TESObjectREFR::TESObjectDOOR_CanActorIgnoreLock(Actor* apActor, bool abactivate, bool abmovement)
{
    InteractionContext theLock;
    DoorLock_ctor_TESObjectREFR(&theLock, this);
    return TESObjectDOOR_CanActorIgnoreLock_DoorLock(&theLock, apActor, this, abactivate, abmovement);
}
}   // namespace ns_TESObjectDOOR_CanActorIgnoreLock

// @f4 0x14033df70  shared/tesforms/objects/TESObjectDOOR.cpp:1645
namespace ns_TESObjectDOOR_CanActorOpenDoor {
class Actor;
class TESObjectREFR;
extern "C" void DoorLock_ctor_TESObjectREFR(void* self, void* src);
extern "C" void DoorLock_CanActorUnlockDoorLock_Actor(void* self, void* a, void* b, void* c);

extern "C" void TESObjectDOOR_CanActorOpenDoor(TESObjectREFR* apDoorRef, Actor* apActor, void* abOutMustPick)
{
    uint8_t theLock[0x40];
    DoorLock_ctor_TESObjectREFR(theLock, apDoorRef);
    DoorLock_CanActorUnlockDoorLock_Actor(theLock, apActor, apDoorRef, abOutMustPick);
}
}   // namespace ns_TESObjectDOOR_CanActorOpenDoor

// @f4 0x14033ecb0  shared/tesforms/objects/TESObjectDOOR.cpp:844
namespace ns_TESObjectDOOR_RequestTransitionCell {
extern uint32_t ExtraDataList_IncTransCellCount(void *data);
extern void TES_PreloadInterior(void *manager, void *object);
extern void *tes_2;
// src: reasoned — sends objects without a data count to the current manager.
void DispatchObjectWithoutData(void *arCell) {
  void *data =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(arCell) + 0x48);
  if (!ExtraDataList_IncTransCellCount(data))
    TES_PreloadInterior(tes_2, arCell);
}
}   // namespace ns_TESObjectDOOR_RequestTransitionCell

// @f4 0x14033ecf0  shared/tesforms/objects/TESObjectDOOR.cpp:853
namespace ns_TESObjectDOOR_ReleaseTransitionCell {
// TESObjectDOOR_ReleaseTransitionCell: unless the object's handle is already in use or the global flags have bit 1
// set, hands the object to the second manager.


int ExtraDataList_DecTransCellCount(HandleOwner* a_owner);

struct GlobalState
{
    unsigned char pad000[0x360];
    unsigned int flags;
};

extern GlobalState* pSaveLoadGame;

struct TESObjectCELL;

struct ObjectProcessor
{
    void TES_RemoveCellFromInteriorBuffer(TESObjectCELL* a_object);
};

extern ObjectProcessor* tes_2;

struct TESObjectCELL
{
    void TESObjectDOOR_ReleaseTransitionCell();

    unsigned char pad00[0x48];
    HandleOwner* spExtraList;
};

void TESObjectCELL::TESObjectDOOR_ReleaseTransitionCell()
{
    if (ExtraDataList_DecTransCellCount(spExtraList) == 0 && !(static_cast<unsigned char>(pSaveLoadGame->flags >> 1) & 1)) {
        tes_2->TES_RemoveCellFromInteriorBuffer(this);
    }
}
}   // namespace ns_TESObjectDOOR_ReleaseTransitionCell

// @f4 0x14033ef30  shared/tesforms/objects/TESObjectDOOR.cpp:1909
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt148Positive(const uint32_t* fields) {
    return fields[82] > 0;
}

// @f4 0x14033ef50  shared/tesforms/objects/TESObjectDOOR.cpp:1916
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESObjectDOOR_RandomlyTeleportsTo {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The form types used here (values from the game's code; the names are reasoned: ENUM_FORM_ID.h has no enumerators yet).
const ENUM_FORM_ID FORM_TYPE_CELL = CELL_ID;
const ENUM_FORM_ID FORM_TYPE_WORLDSPACE = WRLD_ID;

// Only the cell flags are modelled (bit 0: interior; the offset is from the game's code, the names are reasoned).
class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char          unk20[0x20];
    unsigned char cCellFlags;   // 0x40
};

class TESObjectDOOR : public TESForm
{
public:
    bool RandomlyTeleportsTo(TESForm* apSpace);

    char                                      unk020[0x118];
    BSTArray<TESForm*, BSTArrayHeapAllocator> RandomTeleports;   // 0x138 (layout from the 2019 PC symbols)
};

// Index of the first item equal to the given one, or -1 (the array's inline search).
template <class T, class A>
inline unsigned int FindIndexOf(BSTArray<T, A>& arArray, const T& arItem)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<T*>(arArray.QBuffer())[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

// The form's type as the game's enum (an inline accessor; its name is reasoned, the map has no copy of it).
inline ENUM_FORM_ID GetFormType(const TESForm* apForm)
{
    return static_cast<ENUM_FORM_ID>(apForm->cFormType);
}

// src: PC_PDB_2019 0x14033ef50
bool TESObjectDOOR::RandomlyTeleportsTo(TESForm* apSpace)
{
    bool bResult = false;
    if (apSpace)
    {
        switch (ns_TESObjectDOOR_RandomlyTeleportsTo::GetFormType(apSpace))
        {
        case 0x3F:   // FORM_TYPE_CELL
            if (!static_cast<TESObjectCELL*>(apSpace)->IsInterior())
                break;
        case 0x4A:   // FORM_TYPE_WORLDSPACE
            bResult = FindIndexOf(RandomTeleports, apSpace) != 0xFFFFFFFF;
            break;
        }
    }
    return bResult;
}
}   // namespace ns_TESObjectDOOR_RandomlyTeleportsTo
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14033efc0  shared/tesforms/objects/TESObjectDOOR.cpp:1930
namespace ns_TESObjectDOOR_AddRandomTeleport {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
};

class TESForm
{
public:
    char pad00[0x10];
    char pad10[0xa];
    unsigned char cFormType;        // 0x1a
    char pad1b[0x25];
    unsigned short sCellFlags;      // 0x40 (TESObjectCELL)
};

struct TESFormArray
{
    TESForm** data;
    uint32_t capacity;
    uint32_t size;
};

// AddUnique<TESForm*, BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x1400a3b90
uint32_t AddUnique_TESForm_BSTArrayHeapAllocator(TESFormArray& array, TESForm* const& item) throw();

class TESObjectDOOR
{
public:
    void AddRandomTeleport(TESForm* apSpace);

    char pad00[0x138];
    TESFormArray RandomTeleports;     // 0x138
};

// src: PC_PDB_2019 0x14033efc0
void TESObjectDOOR::AddRandomTeleport(TESForm* apSpace)
{
    ScopedMemoryContext scope(0x62);
    if (apSpace)
    {
        int type = apSpace->cFormType;
        switch (type)
        {
        case 0x3f:
            if (!(apSpace->sCellFlags & 1))
                break;
        case 0x4a:
            AddUnique_TESForm_BSTArrayHeapAllocator(RandomTeleports, apSpace);
            break;
        }
    }
}
}   // namespace ns_TESObjectDOOR_AddRandomTeleport

// @f4 0x14033f100  shared/tesforms/objects/TESObjectDOOR.cpp:1955
namespace ns_TESObjectDOOR_ClearRandomTeleportList {
struct FormHeader;
struct DoorTemplateItem;
struct PreviewTransform;
struct MaterialSwap;
struct DestructibleData;
struct Keyword;
struct Terminal;
struct SoundDescriptor;

struct TeleportStorage
{
    FormHeader** destinations;
    uint32_t capacity;
};

struct RandomTeleports
{
    TeleportStorage storage;
    uint32_t count;

    void Clear();
};

struct FormHeader
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};

struct BoundedDoor
{
    FormHeader form;
    int16_t boundsMin[3];
    int16_t boundsMax[3];
    const void* templateVtable;
    DoorTemplateItem* templateItems;
    uint32_t templateCapacity;
    uint32_t templateCount;
    const char* templateName;
    const void* previewVtable;
    PreviewTransform* previewTransform;
    const void* soundTagVtable;
};

struct DoorModel
{
    const void* vtable;
    const char* path;
    void* textureResources;
    void* materialResources;
    uint32_t* addons;
    uint8_t textureCount;
    uint8_t srgbTextureCount;
    uint8_t addonCount;
    uint8_t materialCount;
    uint8_t flags;
    MaterialSwap* materialSwap;
    float colorRemap;
};

struct MagicCasterForm {};
struct MagicTargetForm {};

struct TESObjectDOOR
{
    BoundedDoor base;
    const void* nameVtable;
    const char* strFullName;
    DoorModel model;
    const void* destructibleVtable;
    DestructibleData* pData;
    const void* openCloseVtable;
    const void* keywordComponentVtable;
    const void* keywordInterfaceVtable;
    Keyword** pKeywordsA;
    uint32_t uiNumKeywords;
    const void* terminalVtable;
    Terminal* pTerminal;
    MagicCasterForm magicCaster;
    MagicTargetForm magicTarget;
    const char* AltOpenText;
    const char* AltCloseText;
    SoundDescriptor* pOpenSound;
    SoundDescriptor* pCloseSound;
    SoundDescriptor* pLoopSound;
    uint8_t cFlags;
    RandomTeleports randomTeleports;
    void ClearRandomTeleportList();
};

void BSTArrayHeapAllocator_Deallocate(TeleportStorage* storage);
extern __declspec(thread) int32_t etMemContextS;

inline void RandomTeleports::Clear()
{
    if (storage.destinations)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void TESObjectDOOR::ClearRandomTeleportList()
{
    AllocationContextScope scope;
    scope.Enter(0x62);
    randomTeleports.Clear();
    scope.Leave();
}
}   // namespace ns_TESObjectDOOR_ClearRandomTeleportList

// @f4 0x14033f3d0  shared/tesforms/objects/TESObjectDOOR.cpp:2079
namespace ns_TESObjectDOOR_LinkRandomTeleportDoors {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A operator+(const NiPoint3A &rhs) const {
    return _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x));
  }
};
template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &rhs) : value(rhs.value) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class DoorTeleportData {
public:
  TESObjectCELL* state;
  RefHandle linkedDoor;
  void SetTeleportPosition(const NiPoint3 &);
  void SetTeleportRotation(const NiPoint3 &);
};
class TESObjectDOOR {
  char doorState[0x130];
  unsigned char cFlags;

public:
  static void LinkRandomTeleportDoors(TESObjectREFR *, TESObjectREFR *);
};
class TESObjectREFR {
public:
  char refState[0xc0];
  NiPoint3A angle, location;
  TESObjectDOOR *objectReference;
  DoorTeleportData *GetTeleport() const;
  DoorTeleportData *AddTeleport();
  RefHandle GetHandle();
  NiPoint3 GetDeltaForAngle(float);
};
extern TESObjectREFR *TESObjectREFR_GetRandomTeleportMarker(TESObjectREFR *);
extern float fAutoDoorActivateDistance_uValue_str, fRandomDoorDistance_uValue_str, DEG_TO_RAD_TESObjectDOOR;

// src: PC_PDB_2019 0x14033f3d0
void TESObjectDOOR::LinkRandomTeleportDoors(TESObjectREFR *apDoor1,
                                            TESObjectREFR *apDoor2) {
  if (!apDoor1 || !apDoor2 || apDoor1 == apDoor2)
    return;
  TESObjectDOOR *base1 = apDoor1->objectReference,
                *base2 = apDoor2->objectReference;
  if (!base1 || !base2 || apDoor1->GetTeleport() || apDoor2->GetTeleport())
    return;
  DoorTeleportData *first = apDoor1->AddTeleport(),
                   *second = apDoor2->AddTeleport();
  if (!first || !second)
    return;
  float distance = fRandomDoorDistance_uValue_str;
  float automatic = fAutoDoorActivateDistance_uValue_str + 100.0f;
  if (distance > automatic)
    automatic = distance;
  float turn = DEG_TO_RAD_TESObjectDOOR * 180.0f;

  first->linkedDoor = apDoor2->GetHandle();
  if (TESObjectREFR *marker = TESObjectREFR_GetRandomTeleportMarker(apDoor2)) {
    first->SetTeleportPosition(marker->location);
    first->SetTeleportRotation(marker->angle);
  } else {
    NiPoint3 delta = apDoor2->GetDeltaForAngle(turn);
    if (base2->cFlags & 2)
      delta *= automatic;
    else
      delta *= distance;
    first->SetTeleportPosition(apDoor2->location + NiPoint3A(delta));
    first->SetTeleportRotation(NiPoint3(0, 0, apDoor2->angle.z + turn));
  }

  second->linkedDoor = apDoor1->GetHandle();
  if (TESObjectREFR *marker = TESObjectREFR_GetRandomTeleportMarker(apDoor1)) {
    second->SetTeleportPosition(marker->location);
    second->SetTeleportRotation(marker->angle);
  } else {
    NiPoint3 delta = apDoor1->GetDeltaForAngle(turn);
    if (base1->cFlags & 2)
      delta *= automatic;
    else
      delta *= distance;
    second->SetTeleportPosition(apDoor1->location + NiPoint3A(delta));
    second->SetTeleportRotation(NiPoint3(0, 0, apDoor1->angle.z + turn));
  }
}
}   // namespace ns_TESObjectDOOR_LinkRandomTeleportDoors

// @f4 0x14033f6d0  shared/tesforms/objects/TESObjectDOOR.cpp:2142
namespace ns_TESObjectDOOR_BreakTeleportLink {
class TESObjectREFR;
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* TESObjectREFR_RemoveTeleport(void*);
Object* TESObjectREFR_GetTeleport(void*);

void TESObjectDOOR_BreakTeleportLink(TESObjectREFR* apDoor)
{
    void* splinkDoor;
    int tmp2;
    if (apDoor != 0)
    {
        Object* result = TESObjectREFR_GetTeleport(apDoor);
        if (result != 0)
        {
            int value2 = result->m8;
            splinkDoor = 0;
            tmp2 = value2;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&tmp2, &splinkDoor);
            Object2* value6 = (Object2*)splinkDoor;
            if (splinkDoor != 0)
            {
                void* value4 = splinkDoor;
                TESObjectREFR_RemoveTeleport(splinkDoor);
                value6 = (Object2*)value4;
            }
            TESObjectREFR_RemoveTeleport(apDoor);
            if (value6 != 0)
            {
                NiRefObject* sub = (NiRefObject*)&value6->m20;
                long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
                if (((result5 - 1) & 0x3ff) == 0)
                {
                    sub->DeleteThis();
                }
            }
        }
    }
}
}   // namespace ns_TESObjectDOOR_BreakTeleportLink

// @f4 0x14033f770  game/ai/AIProcess.h:1380
namespace ns_TESObjectDOOR_lambda_4635e7ac_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectDOOR_lambda_4635e7ac_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_4635e7ac_operator_call

// @f4 0x14033f7a0  game/ai/AIProcess.h:1395
namespace ns_TESObjectDOOR_lambda_30743647_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectDOOR_lambda_30743647_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_30743647_operator_call

// @f4 0x14033f7c0  shared/tesforms/objects/TESObjectDOOR.cpp:136
namespace ns_GetComponentsDOOR {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
};


void* GetComponentsDOOR(Object* apForm, int auiType)
{
    if (auiType == 0x52544e43 && apForm != 0)
    {
        return &apForm->mf0;
    }
    return 0;
}
}   // namespace ns_GetComponentsDOOR

// @f4 0x14033f7e0  shared/tesforms/objects/TESObjectDOOR.cpp:153
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_DoorLockpick_QEventSource {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_TESObjectDOOR;
extern uint32_t S20_TESObjectDOOR;
extern void atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* DoorLockpick_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S20_TESObjectDOOR & initialized) == 0) {
        S20_TESObjectDOOR |= initialized;
        evtSource_TESObjectDOOR.Initialize();
        atexit_atonexit(&atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_TESObjectDOOR;
}
}   // namespace ns_DoorLockpick_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14033f880  shared/tesforms/objects/TESObjectDOOR.cpp:170
namespace ns_DoorLockpick_NotifyOfLockpick {
uint64_t DoorLockpick_QEventSource();
void BSTEventSource_DoorLockpick_Event_Notify(uint64_t object, uint64_t* values);

void DoorLockpick_NotifyOfLockpick(uint64_t apLockpicker, uint64_t apDoor)
{
    uint64_t values[2] = { apLockpicker, apDoor };
    uint64_t object = DoorLockpick_QEventSource();
    BSTEventSource_DoorLockpick_Event_Notify(object, values);
}
}   // namespace ns_DoorLockpick_NotifyOfLockpick

// @f4 0x14033f8b0  shared/tesforms/objects/TESObjectDOOR.cpp:218
namespace ns_HasKeyframedDoorLayer {
class NiAVObject;
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_1c064025(void* self, void** out);

extern "C" uint8_t HasKeyframedDoorLayer(NiAVObject* self)
{
    uint8_t result = 0;
    if (self != nullptr) {
        void* ptr = &result;
        BSVisit_TraverseScenegraphNPCollision_lambda_1c064025(self, &ptr);
        return result;
    }
    return 0;
}
}   // namespace ns_HasKeyframedDoorLayer

// @f4 0x14033f900  shared/tesforms/objects/TESObjectDOOR.cpp:224
namespace ns_TESObjectDOOR_lambda_1c064025_operator_call {
struct hknpBodyId  // src: symbol registry
{
	uint32_t serialAndIndex;
};

class CFilter  // src: symbol registry
{
public:
	int32_t GetCollisionLayer() const { return filter & 0x7F; }

	uint32_t filter;
};

class hknpBody  // src: symbol registry
{
public:
	uint8_t  unk00[0x40];
	uint32_t flags;  // 40
};

class bhkNPCollisionObject  // src: RTTI
{
public:
	hknpBodyId GetBodyId() const;
	CFilter GetCollisionFilterInfo() const;
	const hknpBody* GetBody() const;
};

struct BipedLayerCheck
{
	int operator()(bhkNPCollisionObject* a_object);

	bool* result;  // 00
};

int BipedLayerCheck::operator()(bhkNPCollisionObject* a_object)
{
	if (a_object && a_object->GetBodyId().serialAndIndex != 0x7FFFFFFF) {
		CFilter filter = a_object->GetCollisionFilterInfo();
		int32_t layer;
		*result = (a_object->GetBody()->flags & 4) && ((unsigned)((layer = filter.GetCollisionLayer()) - 2) <= 1);
	}
	return *result != false ? 1 : 0;
}
}   // namespace ns_TESObjectDOOR_lambda_1c064025_operator_call

// @f4 0x14033f9b0  shared/tesforms/objects/TESObjectDOOR.cpp:255
namespace ns_TESObjectDOOR_lambda_2be1e6d6_operator_call {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);

uint32_t TESObjectDOOR_lambda_2be1e6d6_operator_call(uint64_t self, uint64_t pform, uint64_t abRemove)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(pform);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint32_t*>(value1) = value2;
    if (!(value2 == 0)) {
        if (!(value3 == 0)) {
            const uint64_t callResult1 = TESForm_GetFile(value3, (static_cast<uint32_t>(pform) | 0xffffffffu));
            TESForm_AddCompileIndex(value1, callResult1);
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value1);
            const uint64_t callResult3 = TESForm_GetFormByNumericID(value7);
            *reinterpret_cast<uint64_t*>(pform) = callResult3;
            if (!(callResult3 != 0)) {
                *reinterpret_cast<uint8_t*>(abRemove) = static_cast<uint8_t>(1);
                return BSContainer::Continue;
            }
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_2be1e6d6_operator_call

// @f4 0x14033fa30  shared/tesforms/objects/TESObjectDOOR.cpp:579
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_FindTransitionCellDeltaTransform {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// Each call passes the reference in RCX. Its shared class lacks these member declarations.
extern DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR* self);
extern NiMatrix3& TESObjectREFR_GetOrientation(const TESObjectREFR* self, NiMatrix3& arRot);
extern float TESObjectREFR_GetScale(const TESObjectREFR* self);

namespace {
static inline __m128 TransformRow(const __m128& row, const __m128& xAxis,
                                  const __m128& yAxis, const __m128& zAxis) {
    const __m128& x = _mm_shuffle_ps(row, row, 0);
    const __m128& y = _mm_shuffle_ps(row, row, 85);
    const __m128& z = _mm_shuffle_ps(row, row, 170);
    const __m128 xy = _mm_add_ps(_mm_mul_ps(x, xAxis), _mm_mul_ps(y, yAxis));
    return _mm_add_ps(xy, _mm_mul_ps(z, zAxis));
}

static inline NiMatrix3 Multiply(const NiMatrix3& lhs, const NiMatrix3& rhs) {
    NiMatrix3 result;
    const __m128 first = _mm_load_ps(lhs.m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(lhs.m_pEntry[1].m_pt);
    const __m128 xAxis = _mm_load_ps(rhs.m_pEntry[0].m_pt);
    const __m128 yAxis = _mm_load_ps(rhs.m_pEntry[1].m_pt);
    const __m128 zAxis = _mm_load_ps(rhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt, TransformRow(first, xAxis, yAxis, zAxis));
    _mm_store_ps(result.m_pEntry[1].m_pt, TransformRow(second, xAxis, yAxis, zAxis));
    const __m128 third = _mm_load_ps(lhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[2].m_pt, TransformRow(third, xAxis, yAxis, zAxis));
    return result;
}

// src: PC_PDB_2019 0x14033fa30
TESObjectREFR* FindTransitionCellDeltaTransform(NiTransform& arOutDelta,
                                                const TESObjectREFR& arLinkedDoor) {
    DoorTeleportData* teleport = TESObjectREFR_GetTeleport(&arLinkedDoor);
    TESObjectCELL* cell = teleport ? teleport->pTransitionCell : 0;
    TESObjectREFR* door = 0;
    if (cell) {
        TESObject* object = reinterpret_cast<TESObject*>(arLinkedDoor.data.pObjectReference);
        door = cell->GetFirstRefr(object, true);
        if (door) {
            arOutDelta.m_Translate = arLinkedDoor.data.Location - door->data.Location;
            NiMatrix3 rot, rotinv, rotparent;
            TESObjectREFR_GetOrientation(door, rot);
            rot.Inverse(rotinv);
            TESObjectREFR_GetOrientation(&arLinkedDoor, rotparent);
            arOutDelta.m_Rotate = Multiply(rotparent, rotinv);
            arOutDelta.m_fScale = TESObjectREFR_GetScale(&arLinkedDoor) * (1.0f / TESObjectREFR_GetScale(door));
        }
    }
    return door;
}
}
}   // namespace ns_FindTransitionCellDeltaTransform
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x14033fc50  shared/tesforms/objects/TESObjectDOOR.cpp:609
namespace ns_ShouldRefMoveWithTransCell {


class TESForm
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual NiObjectNET* Get3D();

    char pad08[0x1a - 8];
    uint8_t formType;           // 0x1a
    char pad1b[0xe0 - 0x1b];
    TESForm* pBaseForm;         // 0xe0
};

typedef TESForm TESObjectREFR;

class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID aeType);
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    bool IsFlagSet() const { return (iFlags >> 6) & 1; }

    char pad00[0x18];
    uint32_t iFlags;            // 0x18
};

namespace {

// src: PC_PDB_2019 0x14033fc50
bool ShouldRefMoveWithTransCell(TESObjectREFR& arRef)
{
    TESObjectREFR* actor = arRef.formType == 0x41 ? &arRef : 0;
    bool isActor = actor != 0;
    if (isActor)
        return isActor;
    TESForm* base = arRef.pBaseForm;
    if (!TESContainer::ContainerCanHoldType((ENUM_FORM_ID)base->formType) || arRef.pBaseForm->formType == 0x22) {
        if (!arRef.Get3D())
            return false;
        BSXFlags* xflags = BSXFlags::Find(arRef.Get3D());
        if (!xflags || !xflags->IsFlagSet())
            return false;
    }
    return true;
}

}
}   // namespace ns_ShouldRefMoveWithTransCell

// @f4 0x14033fce0  shared/tesforms/objects/TESObjectDOOR.cpp:633
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MoveRefToLinkedCell {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESWorldSpace;
extern const float real_3f800000;

static inline void SetRow(NiPoint4& dst, float x, float y, float z, float w)
{
    dst.v.x = x;
    dst.v.y = y;
    dst.v.z = z;
    dst.v.w = w;
}
static inline void CopyRow(NiPoint4& dst, const NiPoint4& src)
{
    SetRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}

struct PackedRow
{
    __m128 lanes;
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

class NiUpdateData
{
  public:
    float fTime;
    NiCamera* pCamera;
    unsigned int uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

// TESObjectREFR and Actor virtual slots used here; the shared headers omit the virtual table past TESForm.
struct RefMethods
{
    void* slots0to131[132];
    bool (*DetachHavok)(TESObjectREFR*, NiAVObject*); // slot 0x84 (+0x420)
    void* slots133to139[7];
    NiAVObject* (*Get3D)(const TESObjectREFR*); // slot 0x8c (+0x460)
    void* slots141to201[61];
    void (*SetPosition)(Actor*, const NiPoint3&, bool); // slot 0xca (+0x650), Actor
};
static inline const RefMethods& Methods(const TESObjectREFR* apRef)
{
    return **reinterpret_cast<const RefMethods* const*>(apRef);
}

extern void TESObjectREFR_GetTransform(const TESObjectREFR* self,
                          NiTransform& arOutTransform);        // TESObjectREFR::GetTransform
extern void Actor_SetRotation(Actor* self, const NiPoint3& arRot); // Actor::SetRotation
extern bool Actor_ShouldBeRagdolled(const Actor* self);                  // Actor::ShouldBeRagdolled
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR* self,
                          const NiPoint3& arPoint); // TESObjectREFR::SetLocationOnReference
extern void TESObjectREFR_SetAngleOnReference(TESObjectREFR* self, const NiPoint3& arPoint); // TESObjectREFR::SetAngleOnReference
extern NiMatrix3& TESObjectREFR_GetOrientation(const TESObjectREFR* self, NiMatrix3& arRot); // TESObjectREFR::GetOrientation
extern void bhkNPCollisionObject_ResetSim(NiAVObject* apObject, bool);             // bhkNPCollisionObject::ResetSim
extern void NiAVObject_Update(NiAVObject* self, NiUpdateData& arData); // NiAVObject::Update
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR* self);    // TESObjectREFR::GetWorldSpace
extern void TESObjectREFR_MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apInterior,
                          TESWorldSpace* apWorld); // TESObjectREFR::MoveRefToNewSpace
// TESObjectREFR::GetParentCell, the engine's inline accessor (the shared header carries no methods)
static inline TESObjectCELL* GetParentCell(const TESObjectREFR& arRef)
{
    return arRef.pParentCell;
}
static inline void StoreRotation(NiMatrix3& rot, const NiPoint4 (&product)[3])
{
    _mm_store_ps(rot.m_pEntry[2].m_pt, _mm_load_ps(product[2].m_pt));
    _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_load_ps(product[1].m_pt));
    _mm_store_ps(rot.m_pEntry[0].m_pt, _mm_load_ps(product[0].m_pt));
}
// src: PC_PDB_2019 0x14033fce0
void MoveRefToLinkedCell(const NiMatrix3& arDeltaRot, TESObjectREFR& arHereDoor, TESObjectREFR& arThereDoor,
                         TESObjectREFR& arMoveRef)
{
    NiTransform reftrans;
    reftrans.m_fScale = real_3f800000;
    TESObjectREFR_GetTransform(&arMoveRef, reftrans);
    // Only the first three lanes contribute to the rotated displacement.
    NiPoint4 delta;
    delta.v.x = reftrans.m_Translate.x - arHereDoor.data.Location.x;
    delta.v.y = reftrans.m_Translate.y - arHereDoor.data.Location.y;
    delta.v.z = reftrans.m_Translate.z - arHereDoor.data.Location.z;
    PackedRow basisY = _mm_load_ps(arDeltaRot.m_pEntry[1].m_pt);
    PackedRow basisX = _mm_load_ps(arDeltaRot.m_pEntry[0].m_pt);
    PackedRow basisZ = _mm_load_ps(arDeltaRot.m_pEntry[2].m_pt);
    PackedRow row = _mm_load_ps(delta.m_pt);
    PackedRow rowWeightX = row.splat<0>();
    PackedRow rowWeightY = row.splat<1>();
    PackedRow rowWeightZ = row.splat<2>();
    NiPoint4 offset;
    _mm_store_ps(offset.m_pt, (basisY * rowWeightY + basisX * rowWeightX + basisZ * rowWeightZ).lanes);
    NiPoint3A translated = _mm_add_ps(_mm_load_ps(&arThereDoor.data.Location.x), _mm_load_ps(offset.m_pt));
    NiPoint3 newpos = translated;
    NiPoint4 product[3];

    PackedRow input0 = _mm_load_ps(reftrans.m_Rotate.m_pEntry[0].m_pt);
    PackedRow y0 = input0.splat<1>() * basisY;
    __m128 result0 = (y0 + input0.splat<0>() * basisX + input0.splat<2>() * basisZ).lanes;
    _mm_store_ps(product[0].m_pt, result0);
    PackedRow input1 = _mm_load_ps(reftrans.m_Rotate.m_pEntry[1].m_pt);
    PackedRow y1 = input1.splat<1>() * basisY;
    __m128 result1 = (y1 + input1.splat<0>() * basisX + input1.splat<2>() * basisZ).lanes;
    _mm_store_ps(product[1].m_pt, result1);
    PackedRow input2 = _mm_load_ps(reftrans.m_Rotate.m_pEntry[2].m_pt);
    NiPoint4 weightX;
    _mm_store_ps(weightX.m_pt, input2.splat<0>().lanes);
    PackedRow partX = PackedRow(_mm_load_ps(weightX.m_pt)) * basisX;
    PackedRow partY = input2.splat<1>() * basisY;
    __m128 result2 = _mm_add_ps(_mm_add_ps(partY.lanes, partX.lanes), (input2.splat<2>() * basisZ).lanes);
    _mm_store_ps(product[2].m_pt, result2);
    NiMatrix3 rot;
    StoreRotation(rot, product);
    NiPoint3 newrot;
    rot.ToEulerAnglesXYZ(newrot.x, newrot.y, newrot.z);

    NiAVObject* p3D = Methods(&arMoveRef).Get3D(&arMoveRef);
    bool b3D = p3D != 0;
    Actor* pActor = arMoveRef.cFormType == 0x41 ? static_cast<Actor*>(&arMoveRef) : 0; // 0x41: FORM_TYPE_ACHR
    bool bUpdate3D = true;
    if (pActor)
    {
        Methods(pActor).SetPosition(pActor, newpos, true);
        Actor_SetRotation(pActor, newrot);
        Methods(pActor).DetachHavok(pActor, 0);
        bUpdate3D = Actor_ShouldBeRagdolled(pActor);
    }
    else
    {
        TESObjectREFR_SetLocationOnReference(&arMoveRef, newpos);
        TESObjectREFR_SetAngleOnReference(&arMoveRef, newrot);
    }
    if (bUpdate3D && b3D)
    {
        p3D->m_kLocal.m_Translate = newpos;
        const NiMatrix3& orientation = TESObjectREFR_GetOrientation(&arMoveRef, rot);
        for (int i = 0; i < 3; ++i)
            CopyRow(p3D->m_kLocal.m_Rotate.m_pEntry[i], orientation.m_pEntry[i]);
        bhkNPCollisionObject_ResetSim(p3D, true);
        NiUpdateData update;
        NiAVObject_Update(p3D, update);
    }
    TESObjectREFR_MoveRefToNewSpace(&arMoveRef, GetParentCell(arThereDoor), TESObjectREFR_GetWorldSpace(&arThereDoor));
}
}   // namespace ns_MoveRefToLinkedCell
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14033fff0  shared/tesforms/objects/TESObjectDOOR.cpp:678
namespace ns_DetachTransitionCell {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// src: PDB 1.10.155 (DetachTransitionCell)

class TESObject {};


class DoorTeleportData {
public:
    void Copy(DoorTeleportData* source);
    TESObjectCELL* GetCell() const { return cell; }

    TESObjectCELL* cell;
};


// the real callee, called by address (free form: same registers as the member call)
TESObject* TESObjectCELL_GetFirstRefr_TESObject(TESObjectCELL* self, TESObject* filter, bool skipDisabled);

class TESObjectREFR : public TESObject {
public:
    DoorTeleportData* GetTeleport() const;
    DoorTeleportData* AddTeleport();

    uint8_t reserved[0xe0];
    TESObject* filter;
};

class BGSOpenCloseForm {
public:
    static bool SetOpenState(TESObjectREFR* refr, bool open, bool playAnim);
};

namespace {

void DetachTransitionCell(TESObjectREFR* arLinkedDoor)
{
    DoorTeleportData* teleport = arLinkedDoor->GetTeleport();
    TESObjectCELL* cell = teleport ? teleport->GetCell() : nullptr;
    if (!cell)
        return;

    TESObject* first = TESObjectCELL_GetFirstRefr_TESObject(cell, arLinkedDoor->filter, true);
    if (!first)
        return;

    TESObjectREFR* other = static_cast<TESObjectREFR*>(first);
    DoorTeleportData* target = other->AddTeleport();
    target->Copy(teleport);
    BGSOpenCloseForm::SetOpenState(other, false, true);
}

}  // namespace
}   // namespace ns_DetachTransitionCell

// @f4 0x1403400a0  shared/tesforms/objects/TESObjectDOOR.cpp:771
namespace ns_TESObjectDOOR_lambda_967a3103_operator_call {
extern unsigned __int64 TESObjectREFR_pPlayerRefr;

extern "C" bool ShouldRefMoveWithTransCell(void* ref);
extern "C" void MoveRefToLinkedCell(void* a1, void* a2, void* a3, void* a4);
extern "C" void* NiObject_Clone(void* obj);
extern "C" unsigned int BSVisit_TraverseScenegraphGeometries_lambda_fe9cd563(void* a1, void* a2);
extern "C" void NiAVObject_Update(void* a1, void* a2);
extern "C" bool bhkWorld_AddObjects(void* world, void* obj, bool a3, bool a4, unsigned int a5, bool a6, void* a7);

struct RefVTable
{
    char pad0[8];
    void (*DeleteThis)(void* self);
    char pad1[0x460 - 0x10];
    void* (*Get3D)(void* self);
};
struct RefObj
{
    RefVTable* vtbl;
    long refCount;
};
struct CallbackVTable
{
    char pad[0x1d0];
    void (*callback)(void* self, void* obj, bool flag);
};
struct CallbackObj
{
    CallbackVTable* vtbl;
};
struct Capture
{
    void* field0;
    void** field8;
    void* field10;
    char* field18;
    CallbackObj** field20;
    void* field28;
    void** field30;
};

// <lambda_967a31034e3e0bb2cabbe4becbf0a191>::operator()  // src: PC_PDB_2019 0x1403400a0
int TESObjectDOOR_lambda_967a3103_operator_call(Capture* cap, RefObj* ref)
{
    if ((unsigned __int64)ref == TESObjectREFR_pPlayerRefr)
        return BSContainer::Continue;
    if (ShouldRefMoveWithTransCell(ref))
    {
        MoveRefToLinkedCell(cap->field0, *cap->field8, cap->field10, ref);
        return BSContainer::Continue;
    }
    if (*cap->field18 == 0 || ref == *cap->field8)
        return BSContainer::Continue;
    if (ref->vtbl->Get3D(ref) == nullptr)
        return BSContainer::Continue;
    void* model = ref->vtbl->Get3D(ref);
    ref = (RefObj*)NiObject_Clone(model);
    if (ref != nullptr)
        _InterlockedIncrement(&ref->refCount);
    CallbackObj* cb = *cap->field20;
    cb->vtbl->callback(cb, ref, true);
    struct EmptyFunctor { char unused; } functor = {};
    BSVisit_TraverseScenegraphGeometries_lambda_fe9cd563(*cap->field20, &functor);
    NiAVObject_Update(ref, cap->field28);
    void* world = *cap->field30;
    bhkWorld_AddObjects(world, ref, true, true, 0, true, nullptr);
    if (ref != nullptr && _InterlockedDecrement(&ref->refCount) == 0)
        ref->vtbl->DeleteThis(ref);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_967a3103_operator_call

// @f4 0x1403402d0  shared/tesforms/objects/TESObjectDOOR.cpp:788
namespace ns_TESObjectDOOR_lambda_fe9cd563_operator_call {
struct BSGeometry
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(int value);
};

int TESObjectDOOR_lambda_fe9cd563_operator_call(void* context, BSGeometry* apGeom)
{
    if (apGeom != NULL)
    {
        apGeom->UpdateWorldData(0);
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_fe9cd563_operator_call

// @f4 0x140340300  shared/tesforms/objects/TESObjectDOOR.cpp:788

int TESObjectDOOR_lambda_fe9cd563_helper_func_cdecl(BSGeometry* object)
{
    if (object != 0)
        object->UpdateWorldData(0);
    return 0;
}

// @f4 0x140340340  shared/tesforms/objects/TESObjectDOOR.cpp:818
namespace ns_TESObjectDOOR_lambda_701ccec3_operator_call {
struct BSGeometry
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(int value);
};

int TESObjectDOOR_lambda_701ccec3_operator_call(void* context, BSGeometry* apGeom)
{
    if (apGeom != NULL)
    {
        apGeom->UpdateWorldData(0);
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_701ccec3_operator_call

// @f4 0x140340370  shared/tesforms/objects/TESObjectDOOR.cpp:818

int TESObjectDOOR_lambda_701ccec3_helper_func_cdecl(BSGeometry* object)
{
    if (object != 0)
        object->UpdateWorldData(0);
    return 0;
}

// @f4 0x1403403d0  shared/tesforms/objects/TESObjectDOOR.cpp:1432
namespace ns_TESObjectDOOR_lambda_789b5c97_operator_call {
extern "C" bool ShouldRefMoveWithTransCell(void* self);
extern "C" bool TESObjectDOOR_IsRefInTransitionCell(void* self, void* a);
extern "C" void MoveRefToLinkedCell(void* a, void* b, void* c, void* d);
extern "C" void* TESObjectREFR_pPlayerRefr;

struct Cls {
    void** unk00;
    void* unk08;
    void** unk10;
};

extern "C" int TESObjectDOOR_lambda_789b5c97_operator_call(Cls* self, void* apRef)
{
    if (apRef != nullptr && apRef != TESObjectREFR_pPlayerRefr) {
        if (ShouldRefMoveWithTransCell(apRef)) {
            if (TESObjectDOOR_IsRefInTransitionCell(apRef, *self->unk00)) {
                MoveRefToLinkedCell(self->unk08, *self->unk00, *self->unk10, apRef);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_789b5c97_operator_call

// @f4 0x140340450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectDOOR_lambda_7f308c0e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectDOOR_lambda_7f308c0e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectDOOR_lambda_7f308c0e_operator_call

// @f4 0x1403404d0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectDOOR_lambda_aba1be4e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140340550  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectDOOR_lambda_a79332e9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectDOOR_lambda_a79332e9_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectDOOR_lambda_a79332e9_operator_call

// @f4 0x1403405e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectDOOR_lambda_f470645c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectDOOR_lambda_f470645c_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectDOOR_lambda_f470645c_operator_call

// @f4 0x140340600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectDOOR_lambda_f470645c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectDOOR_lambda_f470645c_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectDOOR_lambda_f470645c_helper_func_cdecl

// @f4 0x140340690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectDOOR_lambda_52fcf17a_operator_call {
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

bool TESObjectDOOR_lambda_52fcf17a_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectDOOR_lambda_52fcf17a_operator_call

// @f4 0x1403406e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectDOOR_lambda_52fcf17a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectDOOR_lambda_52fcf17a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectDOOR_lambda_52fcf17a_helper_func_cdecl

// @f4 0x140340780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectDOOR_lambda_763898af_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(DispatchSink* sink, Record* record);

bool TESObjectDOOR_lambda_763898af_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_ModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectDOOR_lambda_763898af_operator_call

// @f4 0x1403407d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectDOOR_lambda_763898af_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectDOOR_lambda_763898af_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectDOOR_lambda_763898af_helper_func_cdecl

// @f4 0x140340870  game/ai/AIProcess.h:1441
namespace ns_TESObjectDOOR_lambda_fb76ba1d_operator_call {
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
}   // namespace ns_TESObjectDOOR_lambda_fb76ba1d_operator_call

// @f4 0x1403408b0  game/ai/AIProcess.h:1453
namespace ns_TESObjectDOOR_lambda_4c9845c0_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESObjectDOOR_lambda_4c9845c0_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_4c9845c0_operator_call

// @f4 0x1403408d0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_TESObjectDOOR_lambda_8cce1953_operator_call {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* TESObjectDOOR_lambda_8cce1953_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_TESObjectDOOR_lambda_8cce1953_operator_call

// @f4 0x140340930  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_TESObjectDOOR_lambda_8cce1953_helper_func_cdecl {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* TESObjectDOOR_lambda_8cce1953_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_TESObjectDOOR_lambda_8cce1953_helper_func_cdecl

// @f4 0x1403409c0  game/ai/AIProcess.h:1441
namespace ns_TESObjectDOOR_lambda_f36e3ac5_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESObjectDOOR_lambda_f36e3ac5_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectDOOR_lambda_f36e3ac5_operator_call

// @f4 0x1403409f0  bscore/BSTArray.h:614
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ConditionalRemove_lambda_2be1e6d6 {
extern "C" void* TESForm_GetFile(void* obj, int32_t idx);
extern "C" void TESForm_AddCompileIndex(uint32_t* outId, void* res);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

union Elem { uint32_t id; void* ptr; };
struct Ctx { void* obj; uint32_t* outId; };

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    Elem* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx* ctx, bool fastRemove);
};

struct EndIter {
    Elem* ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Resolves stored handle entries and removes entries that fail to resolve.
// src: PC_PDB_2019 0x1403409f0
void Array::ForEachRemovable(Ctx* aFunctor, bool abRemoveFast) {
    Elem* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        uint32_t val = it->id;
        uint32_t* outId = aFunctor->outId;
        void* obj = aFunctor->obj;
        *outId = val;
        bool removeItem = false;
        if (val != 0 && obj != 0) {
            void* tmp = TESForm_GetFile(obj, -1);
            TESForm_AddCompileIndex(outId, tmp);
            void* resolved = TESForm_GetFormByNumericID(*outId);
            it->ptr = resolved;
            if (!resolved) {
                removeItem = true;
            }
        }
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ConditionalRemove_lambda_2be1e6d6

// @f4 0x140340c30  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_AutoLoadDoorRolloverEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140340c80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_AutoLoadDoorRolloverEvent {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_AutoLoadDoorRolloverEvent(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& arArray, BSTEventSinkAutoLoadDoorRolloverEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x140340cd0  bscore/bstarrayalg.h:197
namespace ns_Find_ClearQuickContainerEvent_ArrayEqualFunctor {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent>*, BSTEventSink<ClearQuickContainerEvent>*>: tells whether two items are the same.
struct BSTEventSinkClearQuickContainerEventEqualFunctor {
    bool operator()(const BSTEventSinkClearQuickContainerEvent* a, const BSTEventSinkClearQuickContainerEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_ClearQuickContainerEvent_ArrayEqualFunctor(BSTEventSinkClearQuickContainerEventPtrArray& arArray, BSTEventSinkClearQuickContainerEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkClearQuickContainerEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkClearQuickContainerEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ClearQuickContainerEvent_ArrayEqualFunctor

// @f4 0x140340d20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ClearQuickContainerEvent {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_ClearQuickContainerEvent(BSTEventSinkClearQuickContainerEventPtrArray& arArray, BSTEventSinkClearQuickContainerEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkClearQuickContainerEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ClearQuickContainerEvent

// @f4 0x140340d70  bscore/bstarrayalg.h:197
namespace ns_Find_DoorLockpick_Event_ArrayEqualFunctor {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event>*, BSTEventSink<DoorLockpick::Event>*>: tells whether two items are the same.
struct BSTEventSinkDoorLockpick_EventEqualFunctor {
    bool operator()(const BSTEventSinkDoorLockpick_Event* a, const BSTEventSinkDoorLockpick_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_DoorLockpick_Event_ArrayEqualFunctor(BSTEventSinkDoorLockpick_EventPtrArray& arArray, BSTEventSinkDoorLockpick_Event*& arValue, uint32_t aiStartIndex, BSTEventSinkDoorLockpick_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDoorLockpick_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DoorLockpick_Event_ArrayEqualFunctor

// @f4 0x140340dc0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DoorLockpick_Event {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_DoorLockpick_Event(BSTEventSinkDoorLockpick_EventPtrArray& arArray, BSTEventSinkDoorLockpick_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDoorLockpick_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DoorLockpick_Event

// @f4 0x140340e10  bscore/BSTArray.h:700
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_3b9fe944 {
class RefObject
{
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

struct RefPtr
{
    RefObject* object;

    RefPtr(const RefPtr& other)
    {
        RefObject* incoming = other.object;
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        object = incoming;
    }
    ~RefPtr()
    {
        RefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->Destroy(1);
    }
};

struct RefVisitor
{
    int TESObjectDOOR_lambda_3b9fe944_operator_call(RefPtr item);
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RefPtr* begin()
    {
        RefPtr* first = 0;
        if (size)
            first = static_cast<RefPtr*>(data);
        return first;
    }
    RefPtr* end()
    {
        RefPtr* last = 0;
        if (size)
            last = static_cast<RefPtr*>(data) + size;
        return last;
    }

    int BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_3b9fe944(RefVisitor& visitor);
};

int RefArray::BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_3b9fe944(RefVisitor& functor)
{
    int result = 1;
    RefPtr* it = begin();
    RefPtr* const& current = it;
    for (RefPtr* last = end(); it != last; ++it)
    {
        result = functor.TESObjectDOOR_lambda_3b9fe944_operator_call(*current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_3b9fe944

// @f4 0x140340fb0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_967a3103 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct LockedItemVisitor;

uint32_t TESObjectDOOR_lambda_967a3103_operator_call(LockedItemVisitor* visitor, void* item) throw();  // visits one item

struct LockedItemArrayOwner {
    char pad00[0x70];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;

    void* GetItem(int index) const { return static_cast<void**>(allocator.data)[index]; }
    uint32_t VisitItemsReverse(LockedItemVisitor* visitor);
};

// src: reasoned name (visits the items from last to first under the lock until the visitor stops)
uint32_t LockedItemArrayOwner::VisitItemsReverse(LockedItemVisitor* aFunc)
{
    BSAutoLock guard(&lock);
    uint32_t result = 1;
    for (int i = base.size - 1; i >= 0 && result == 1; --i) {
        result = TESObjectDOOR_lambda_967a3103_operator_call(aFunc, GetItem(i));
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_967a3103

// @f4 0x140341110  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_8cce1953 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_8cce1953(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_8cce1953(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_8cce1953

// @f4 0x140341250  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_AutoLoadDoorRolloverEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
void* BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_AutoLoadDoorRolloverEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent = BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_AutoLoadDoorRolloverEvent

// @f4 0x140341280  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_ClearQuickContainerEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;
void* BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_ClearQuickContainerEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent = BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ClearQuickContainerEvent

// @f4 0x1403412b0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_AutoLoadDoorRolloverEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
void* BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_AutoLoadDoorRolloverEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent = BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_AutoLoadDoorRolloverEvent

// @f4 0x1403412e0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_ClearQuickContainerEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;
void* BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_ClearQuickContainerEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent = BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ClearQuickContainerEvent

// @f4 0x140341310  bscore/bstarrayalg.h:305
namespace ns_IsInArray_AutoLoadDoorRolloverEvent_ArrayEqualFunctor {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTEventSink<AutoLoadDoorRolloverEvent>*>: tells whether two items are the same.
struct BSTEventSinkAutoLoadDoorRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkAutoLoadDoorRolloverEvent* a, const BSTEventSinkAutoLoadDoorRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_AutoLoadDoorRolloverEvent_ArrayEqualFunctor(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& arArray, BSTEventSinkAutoLoadDoorRolloverEvent*& arValue, BSTEventSinkAutoLoadDoorRolloverEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_AutoLoadDoorRolloverEvent_ArrayEqualFunctor

// @f4 0x140341370  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_AutoLoadDoorRolloverEvent {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_AutoLoadDoorRolloverEvent(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& arArray, BSTEventSinkAutoLoadDoorRolloverEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x1403413d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ClearQuickContainerEvent_ArrayEqualFunctor {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent>*, BSTEventSink<ClearQuickContainerEvent>*>: tells whether two items are the same.
struct BSTEventSinkClearQuickContainerEventEqualFunctor {
    bool operator()(const BSTEventSinkClearQuickContainerEvent* a, const BSTEventSinkClearQuickContainerEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_ClearQuickContainerEvent_ArrayEqualFunctor(BSTEventSinkClearQuickContainerEventPtrArray& arArray, BSTEventSinkClearQuickContainerEvent*& arValue, BSTEventSinkClearQuickContainerEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkClearQuickContainerEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ClearQuickContainerEvent_ArrayEqualFunctor

// @f4 0x140341430  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ClearQuickContainerEvent {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_ClearQuickContainerEvent(BSTEventSinkClearQuickContainerEventPtrArray& arArray, BSTEventSinkClearQuickContainerEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkClearQuickContainerEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ClearQuickContainerEvent

// @f4 0x140341490  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DoorLockpick_Event_ArrayEqualFunctor {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event>*, BSTEventSink<DoorLockpick::Event>*>: tells whether two items are the same.
struct BSTEventSinkDoorLockpick_EventEqualFunctor {
    bool operator()(const BSTEventSinkDoorLockpick_Event* a, const BSTEventSinkDoorLockpick_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_DoorLockpick_Event_ArrayEqualFunctor(BSTEventSinkDoorLockpick_EventPtrArray& arArray, BSTEventSinkDoorLockpick_Event*& arValue, BSTEventSinkDoorLockpick_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDoorLockpick_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DoorLockpick_Event_ArrayEqualFunctor

// @f4 0x1403414f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DoorLockpick_Event {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_DoorLockpick_Event(BSTEventSinkDoorLockpick_EventPtrArray& arArray, BSTEventSinkDoorLockpick_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDoorLockpick_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_DoorLockpick_Event

// @f4 0x140341550  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_AutoLoadDoorRolloverEvent {
struct Cache
{
    char pad00[0x10];
    char member[1];             // 0x10
};

extern Cache* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent;

Cache* BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(void* storage, void* source);
void BSTEventSource_AutoLoadDoorRolloverEvent_Notify(void* member, void* arg);

void BSTGlobalEvent_Notify_AutoLoadDoorRolloverEvent(void* arEvent)
{
    Cache* cache = BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
    if (!cache)
    {
        cache = BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_AutoLoadDoorRolloverEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent = cache;
    }
    BSTEventSource_AutoLoadDoorRolloverEvent_Notify(cache->member, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_AutoLoadDoorRolloverEvent

// @f4 0x1403415a0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ClearQuickContainerEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent[];
Manager* BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(void* storage, void* source);
void BSTEventSource_ClearQuickContainerEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ClearQuickContainerEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent = manager;
    }
    BSTEventSource_ClearQuickContainerEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ClearQuickContainerEvent

// @f4 0x1403415f0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_701ccec3 {
// addr: 0x1403415f0
// src: public symbol PC_PDB_2019 0x1403415f0

struct NiNode;

struct NiAVObject {
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};


struct NiNode : NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t childCount;
};

enum BSVisitControl {
    VisitContinue = 0,
    VisitStop = 1
};


BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_701ccec3(NiAVObject* apAVObject, const Visitor& visitor)
{
    BSVisitControl result = VisitContinue;
    if (apAVObject) {
        BSGeometry* geom = apAVObject->IsGeometry();
        if (geom) {
            geom->UpdateWorldData(false);
            result = VisitContinue;
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childCount;
                for (uint32_t i = 0; i < count; ++i) {
                    if (result == VisitStop) {
                        break;
                    }
                    NiAVObject** children = node->children;
                    NiAVObject* child = children[i];
                    result = BSVisit_TraverseScenegraphGeometries_lambda_701ccec3(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_701ccec3

// @f4 0x1403416b0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_fe9cd563 {
struct NiNode;
struct BSGeometry {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void VisitAction(uint32_t arg);
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {

    uint32_t operator()(BSGeometry* g) const {
        g->VisitAction(0);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1403416b0
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeometry* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_fe9cd563

// @f4 0x140341770  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1c064025 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESObjectDOOR_lambda_1c064025_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_1c064025(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = TESObjectDOOR_lambda_1c064025_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_1c064025(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1c064025

// @f4 0x140341850  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_AutoLoadDoorRolloverEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_AutoLoadDoorRolloverEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x140341870  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ClearQuickContainerEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ClearQuickContainerEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ClearQuickContainerEvent

// @f4 0x140341890  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140341950  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_AutoLoadDoorRolloverEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1403419c0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_ClearQuickContainerEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ClearQuickContainerEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_ClearQuickContainerEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140341a30  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_DoorLockpick_Event_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_DoorLockpick_Event_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140341aa0  bscore/BSTOptional.h:155
namespace ns_BSTOptional_AutoLoadDoorRolloverData_ctor_TESObjectDOOR {
extern "C" {
    void BSFixedStringCS_ctor_2(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* BSTOptional_AutoLoadDoorRolloverData_ctor_TESObjectDOOR(TargetObject* self, uint32_t* arValue) {
    ((uint8_t*)self)[0x10] = 0;

    uint32_t val = *arValue;
    self->unk_field_0 = val;

    BSFixedStringCS_ctor_2((uint8_t*)self + 8, (uint8_t*)arValue + 8);

    ((uint8_t*)self)[0x10] = 1;

    return self;
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_ctor_TESObjectDOOR

// @f4 0x140341bc0  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_AutoLoadDoorRolloverData_ctor {
extern "C" {
    void BSFixedStringCS_ctor_2(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* BSTValueEvent_AutoLoadDoorRolloverData_ctor(TargetObject* self, uint32_t* arEventValue) {
    ((uint8_t*)self)[0x10] = 0;

    uint32_t val = *arEventValue;
    self->unk_field_0 = val;

    BSFixedStringCS_ctor_2((uint8_t*)self + 8, (uint8_t*)arEventValue + 8);

    ((uint8_t*)self)[0x10] = 1;

    return self;
}
}   // namespace ns_BSTValueEvent_AutoLoadDoorRolloverData_ctor

// @f4 0x140341c00  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_ctor {
class TESObjectDOOR;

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
ConcreteFormFactory<TESObjectDOOR, 32>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(32, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_ctor

// @f4 0x140341df0
namespace ns_AutoLoadDoorRolloverData_ctor_TESObjectDOOR {
void BSFixedStringCS_ctor_2(void* apThis, void* apOther);

char* AutoLoadDoorRolloverData_ctor_TESObjectDOOR(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	BSFixedStringCS_ctor_2(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace ns_AutoLoadDoorRolloverData_ctor_TESObjectDOOR

// @f4 0x140341e20  game/interface/hud/HUDEvents.h:334
namespace ns_AutoLoadDoorRolloverData_ctor_BSPointerHandle {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct AutoLoadDoorRolloverData
{
    int hAutoLoadDoor;
    int unk04;
};

void BSFixedStringCS_ctor_2(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
AutoLoadDoorRolloverData* AutoLoadDoorRolloverData_ctor_BSPointerHandle(AutoLoadDoorRolloverData* self, const int* ahAutoLoadDoor, void* arDoorRolloverText)
{
    self->hAutoLoadDoor = *ahAutoLoadDoor;
    BSFixedStringCS_ctor_2((unsigned char*)self + 8, arDoorRolloverText);
    return self;
}
}   // namespace ns_AutoLoadDoorRolloverData_ctor_BSPointerHandle

// @f4 0x140341e50  game/interface/hud/HUDEvents.h:344
namespace ns_AutoLoadDoorRolloverEvent_ctor {
extern "C" {
    void BSFixedStringCS_ctor_2(void* param1, void* param2);
}

struct AutoLoadDoorRolloverEvent {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

AutoLoadDoorRolloverEvent* AutoLoadDoorRolloverEvent_ctor(AutoLoadDoorRolloverEvent* self, uint32_t* arValue) {
    ((uint8_t*)self)[0x10] = 0;

    uint32_t val = *arValue;
    self->unk_field_0 = val;

    BSFixedStringCS_ctor_2((uint8_t*)self + 8, (uint8_t*)arValue + 8);

    ((uint8_t*)self)[0x10] = 1;

    return self;
}
}   // namespace ns_AutoLoadDoorRolloverEvent_ctor

// @f4 0x140341f70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_AutoLoadDoorRolloverEvent {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_AutoLoadDoorRolloverEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::BSTArray_dtor_BSTEventSink_AutoLoadDoorRolloverEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x140341fb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ClearQuickContainerEvent {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ClearQuickContainerEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkClearQuickContainerEventPtrArray::BSTArray_dtor_ClearQuickContainerEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ClearQuickContainerEvent

// @f4 0x140341ff0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDoorLockpick_EventPtrArray::BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_dtor

// @f4 0x1403420b0
namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_dtor {
struct AutoLoadDoorRolloverEventSink;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct AutoLoadDoorRolloverEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<AutoLoadDoorRolloverEvent>
struct AutoLoadDoorRolloverEventSource {
    BSSpinLock lock;
    AutoLoadDoorRolloverEventSinkPtrArray sinks;
    AutoLoadDoorRolloverEventSinkPtrArray pendingRegisters;
    AutoLoadDoorRolloverEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_AutoLoadDoorRolloverEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AutoLoadDoorRolloverEventSource::BSTEventSource_AutoLoadDoorRolloverEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_dtor

// @f4 0x140342150
namespace ns_BSTEventSource_ClearQuickContainerEvent_dtor {
struct ClearQuickContainerEventSink;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct ClearQuickContainerEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<ClearQuickContainerEvent>
struct ClearQuickContainerEventSource {
    BSSpinLock lock;
    ClearQuickContainerEventSinkPtrArray sinks;
    ClearQuickContainerEventSinkPtrArray pendingRegisters;
    ClearQuickContainerEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_ClearQuickContainerEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void ClearQuickContainerEventSource::BSTEventSource_ClearQuickContainerEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_ClearQuickContainerEvent_dtor

// @f4 0x1403421f0
namespace ns_BSTEventSource_DoorLockpick_Event_dtor {
struct DoorLockpick_EventSink;  // BSTEventSink<DoorLockpick::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct DoorLockpick_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<DoorLockpick::Event>
struct DoorLockpick_EventSource {
    BSSpinLock lock;
    DoorLockpick_EventSinkPtrArray sinks;
    DoorLockpick_EventSinkPtrArray pendingRegisters;
    DoorLockpick_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_DoorLockpick_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void DoorLockpick_EventSource::BSTEventSource_DoorLockpick_Event_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_dtor

// @f4 0x140342290  bscore/BSTOptional.h:178
namespace ns_BSTOptional_AutoLoadDoorRolloverData_dtor {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void BSTOptional_AutoLoadDoorRolloverData_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_dtor

// @f4 0x140342320
namespace ns_BSTValueEvent_AutoLoadDoorRolloverData_dtor {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void BSTValueEvent_AutoLoadDoorRolloverData_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTValueEvent_AutoLoadDoorRolloverData_dtor

// @f4 0x140342350  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_dtor {
class TESObjectDOOR;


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
ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(32);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_dtor

// @f4 0x1403423b0
namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_dtor {
void BSTEventSource_AutoLoadDoorRolloverEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;

void BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_AutoLoadDoorRolloverEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_dtor

// @f4 0x1403423e0
void BSTEventSource_ClearQuickContainerEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;

void BSTGlobalEvent_EventSource_ClearQuickContainerEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_ClearQuickContainerEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent = nullptr;
}

// @f4 0x140342430
namespace ns_AutoLoadDoorRolloverEvent_dtor {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct AutoLoadDoorRolloverEvent {
    uint64_t OptionalValue_AlignedBuffer__Val;
    uint64_t unk_field_08;
    uint8_t OptionalValue_hasValue;
};

void AutoLoadDoorRolloverEvent_dtor(AutoLoadDoorRolloverEvent* self) {
    if (self->OptionalValue_hasValue != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->OptionalValue_hasValue = 0;
    }
}
}   // namespace ns_AutoLoadDoorRolloverEvent_dtor

// @f4 0x1403425bc
namespace ns_TESObjectDOOR_vector_deleting_dtor {
struct TESObjectDOORPrimaryBase {
    virtual ~TESObjectDOORPrimaryBase();
    char pad[0x60];
};

struct TESObjectDOORSecondaryBase {
    virtual ~TESObjectDOORSecondaryBase();
};

class TESObjectDOOR : public TESObjectDOORPrimaryBase, public TESObjectDOORSecondaryBase {
public:
    // src: RTTI 0x1403425bc
    virtual ~TESObjectDOOR();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectDOOR>();
}   // namespace ns_TESObjectDOOR_vector_deleting_dtor

// @f4 0x1403425c8
namespace ns_TESObjectDOOR_vector_deleting_dtor_2 {

class BGSSoundTagComponent : public BaseFormComponent
{
public:
    TESForm* soundTag;
};

namespace BGSMod { namespace Template { class Item; }}

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();

    struct Bound
    {
        short x, y, z;
    };

    Bound boundMin;
    Bound boundMax;
    BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator> objectTemplates;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTagComponent;
};


class TESModelTextureSwap : public BaseFormComponent
{
public:
    virtual ~TESModelTextureSwap();
};

// src: reasoned, the components preceding the model in TESObjectDOOR
class DoorForm : public TESBoundObject
{
public:
    TESFullName name;
};

static_assert(sizeof(DoorForm) == 0x78, "Door model offset");

// src: RTTI, TESObjectDOOR model component destructor
class TESObjectDOOR : public DoorForm, public TESModelTextureSwap
{
public:
    virtual ~TESObjectDOOR();
};

TESObjectDOOR::~TESObjectDOOR()
{
}
}   // namespace ns_TESObjectDOOR_vector_deleting_dtor_2

// @f4 0x140342610
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectDOOR;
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

ConcreteFormFactory<TESObjectDOOR, 32>* ConcreteFormFactory_TESObjectDOOR_32_scalar_deleting_dtor(ConcreteFormFactory<TESObjectDOOR, 32>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140342680
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectDOOR;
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

ConcreteFormFactory<TESObjectDOOR, 32>* ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_scalar_deleting_dtor(ConcreteFormFactory<TESObjectDOOR, 32>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403426f0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_AutoLoadDoorRolloverEvent {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_AutoLoadDoorRolloverEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfAutoLoadDoorRolloverEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfAutoLoadDoorRolloverEvent(void* object, uint32_t flags) {
    BSTEventSource_AutoLoadDoorRolloverEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_AutoLoadDoorRolloverEvent

// @f4 0x140342760
namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ClearQuickContainerEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfClearQuickContainerEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfClearQuickContainerEvent(void* object, uint32_t flags) {
    BSTEventSource_ClearQuickContainerEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_scalar_deleting_dtor

// @f4 0x1403427d0
namespace ns_AutoDoorFadeCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IFadeDoneCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoDoorFadeCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IFadeDoneCallback_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoDoorFadeCallback_scalar_deleting_dtor

// @f4 0x140342820
namespace ns_AutoLoadDoorRolloverData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* AutoLoadDoorRolloverData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AutoLoadDoorRolloverData_scalar_deleting_dtor

// @f4 0x140342880
namespace ns_IFadeDoneCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IFadeDoneCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IFadeDoneCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IFadeDoneCallback_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IFadeDoneCallback_scalar_deleting_dtor

// @f4 0x1403428d0
namespace ns_NormalDoorFadeCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IFadeDoneCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* NormalDoorFadeCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IFadeDoneCallback_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_NormalDoorFadeCallback_scalar_deleting_dtor

// @f4 0x140342920
namespace ns_TESObjectDOOR_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectDOOR_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectDOOR_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectDOOR_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectDOOR_scalar_deleting_dtor

// @f4 0x140342980  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_AutoLoadDoorRolloverEvent {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_AutoLoadDoorRolloverEvent(BSTEventSinkAutoLoadDoorRolloverEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAutoLoadDoorRolloverEventPtrArray::BSTArray_Add_BSTEventSink_AutoLoadDoorRolloverEvent(BSTEventSinkAutoLoadDoorRolloverEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(data)[index]) BSTEventSinkAutoLoadDoorRolloverEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x1403429e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ClearQuickContainerEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_ClearQuickContainerEvent_BSTArrayHeapAllocator_Add(BSTEventSinkClearQuickContainerEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkClearQuickContainerEventPtrArray::BSTArray_BSTEventSink_ClearQuickContainerEvent_BSTArrayHeapAllocator_Add(BSTEventSinkClearQuickContainerEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkClearQuickContainerEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkClearQuickContainerEvent**>(data)[index]) BSTEventSinkClearQuickContainerEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ClearQuickContainerEvent_BSTArrayHeapAllocator_Add

// @f4 0x140342a40  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Add(BSTEventSinkDoorLockpick_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkDoorLockpick_EventPtrArray::BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Add(BSTEventSinkDoorLockpick_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkDoorLockpick_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkDoorLockpick_Event**>(data)[index]) BSTEventSinkDoorLockpick_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Add

// @f4 0x140342aa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_AutoLoadDoorRolloverEvent {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAutoLoadDoorRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x140342ae0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ClearQuickContainerEvent {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkClearQuickContainerEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkClearQuickContainerEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ClearQuickContainerEvent

// @f4 0x140342b20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DoorLockpick {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDoorLockpick_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDoorLockpick_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_DoorLockpick

// @f4 0x140342b60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_AutoLoadDoorRolloverEvent {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x140342b90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ClearQuickContainerEvent {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkClearQuickContainerEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ClearQuickContainerEvent

// @f4 0x140342bc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDoorLockpick_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140342bf0  bscore/BSTOptional.h:187
namespace ns_BSTOptional_AutoLoadDoorRolloverData_ClearValue {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void BSTOptional_AutoLoadDoorRolloverData_ClearValue(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_ClearValue

// @f4 0x140342c60  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_Create {
class MemoryManager;
class TESObjectDOOR;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectDOOR* TESObjectDOOR_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectDOOR, static_cast<ENUM_FORM_ID>(32)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectDOOR* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectDOOR* ConcreteFormFactory<TESObjectDOOR, static_cast<ENUM_FORM_ID>(32)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x150;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectDOOR_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_Create

// @f4 0x140342cf0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DoorLockpick {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_DoorLockpick()
{
}
}   // namespace ns_BSTArray_DestructItems_DoorLockpick

// @f4 0x140342d00  bscore/BSTOptional.h:368
namespace ns_BSTOptional_AutoLoadDoorRolloverData_DestructValue {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned char u10;
};
void BSFixedStringCS_dtor(void* apThis);

void BSTOptional_AutoLoadDoorRolloverData_DestructValue(Object* apThis)
{
	BSFixedStringCS_dtor(&apThis->k8);
	apThis->u10 = 0;
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_DestructValue

// @f4 0x140342d30  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectDOORFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x20);
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_GetFormID

// @f4 0x140342d40  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectDOOR_32_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_GetFormName

// @f4 0x140342d50  bscore/BSTArray.inl:865
int64_t BSTArray_TESForm_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x140342d60  shared/extradata/TeleportData.h:69
namespace ns_DoorTeleportData_GetInstant {
struct DoorTeleportData
{
	char pad00[0x24];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool GetInstant() const;
};

bool DoorTeleportData::GetInstant() const
{
	return ucField;
}
}   // namespace ns_DoorTeleportData_GetInstant

// @f4 0x140342d70  shared/formcomponents/TESForm.h:523
// src: reasoned - flag bit 4 of the word at +0x10.
struct FlaggedObject
{
	bool TESForm_GetNonOccluder() const;

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t flags;  // 10
};

bool FlaggedObject::TESForm_GetNonOccluder() const
{
	return (flags >> 4) & 1 ? true : false;
}

// @f4 0x140342d80  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectDOORFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectCategory

// @f4 0x140342d90  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectName

// @f4 0x140342da0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectDOORFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectType

// @f4 0x140342db0  shared/extradata/TeleportData.h:75
namespace ns_DoorTeleportData_GetRelativePosition {
struct DoorTeleportData
{
	char pad00[0x24];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
    bool GetRelativePosition() const;
};

bool DoorTeleportData::GetRelativePosition() const
{
	return ucField;
}
}   // namespace ns_DoorTeleportData_GetRelativePosition

// @f4 0x140342dc0  game/ai/ProcessLists.h:150
// movzx eax, byte ptr [rcx + 0x217]. // src: reasoned name

unsigned char ProcessLists_GetUpdateInPlayerCell(void* self, void* a2)
{
    return *(unsigned char *)&((fields::ProcessLists *)self)->bUpdateActorsInPlayerCell;
}

// @f4 0x140342dd0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_AutoLoadDoorRolloverEvent {
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent_global->~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_AutoLoadDoorRolloverEvent

// @f4 0x140342e00  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_ClearQuickContainerEvent {
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearQuickContainerEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
};

extern BSTGlobalEvent_EventSourceClearQuickContainerEvent* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceClearQuickContainerEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearQuickContainerEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent_global) {
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent_global->~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ClearQuickContainerEvent

// @f4 0x140342e30  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_AutoLoadDoorRolloverEvent {
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>
struct BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent_global->~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_AutoLoadDoorRolloverEvent

// @f4 0x140342e60  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ClearQuickContainerEvent {
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearQuickContainerEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
};

extern BSTGlobalEvent_EventSourceClearQuickContainerEvent* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>
struct BSTGlobalEvent_EventSourceClearQuickContainerEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearQuickContainerEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent_global) {
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent_global->~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ClearQuickContainerEvent

// @f4 0x140342e90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_AutoLoadDoorRolloverEvent {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x140342ec0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ClearQuickContainerEvent {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkClearQuickContainerEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkClearQuickContainerEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ClearQuickContainerEvent

// @f4 0x140342ef0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDoorLockpick_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkDoorLockpick_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140342f20  bscore/bstevent.h:207
namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AutoLoadDoorRolloverEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AutoLoadDoorRolloverEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_Notify

// @f4 0x140343220  bscore/bstevent.h:207
namespace ns_BSTEventSource_ClearQuickContainerEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ClearQuickContainerEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ClearQuickContainerEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ClearQuickContainerEvent_Notify

// @f4 0x140343520  bscore/bstevent.h:207
namespace ns_BSTEventSource_DoorLockpick_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DoorLockpick_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DoorLockpick_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_Notify

// @f4 0x140343950  shared/tesforms/objects/TESObjectDOOR.cpp:1303
extern void TESObjectDOOR_HandlePlayerTeleport(void *object, const uint32_t *handle);
// src: RTTI for NormalDoorFadeCallback, reasoned forwarding of the stored
// handle.
void InvokeDoorFadeCallback(const void *callback) {
  const uint8_t *data = static_cast<const uint8_t *>(callback);
  void *object = *reinterpret_cast<void *const *>(data + 0x10);
  if (object) {
    uint32_t handle = *reinterpret_cast<const uint32_t *>(data + 0x18);
    TESObjectDOOR_HandlePlayerTeleport(object, &handle);
  }
}

// @f4 0x140343980  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct AutoLoadDoorRolloverEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ProcessEvent

// @f4 0x1403439c0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ClearQuickContainerEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ClearQuickContainerEvent >* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ClearQuickContainerEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent) {
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ProcessEvent

// @f4 0x140343b10  shared/ai/ActorValue.h:230
// ActorValue_QLOCKPICKING: the pointer at +0x138 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    void*    value;  // 138
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLOCKPICKING()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}

// @f4 0x140343b60  bscore/bstevent.h:131
namespace ns_BSTEventSource_DoorLockpick_Event_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_DoorLockpick_Event_RegisterSink(EntryQueue* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_RegisterSink

// @f4 0x140343d10  bscore/BSTArray.inl:1076
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESForm_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESForm_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140343db0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_AutoLoadDoorRolloverEvent {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BSTEventSink_AutoLoadDoorRolloverEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::BSTArray_RemoveFast_BSTEventSink_AutoLoadDoorRolloverEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x140343e10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ClearQuickContainerEvent {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_ClearQuickContainerEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkClearQuickContainerEventPtrArray::BSTArray_RemoveFast_ClearQuickContainerEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkClearQuickContainerEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ClearQuickContainerEvent

// @f4 0x140343e70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_DoorLockpick {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_DoorLockpick(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkDoorLockpick_EventPtrArray::BSTArray_RemoveFast_DoorLockpick(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkDoorLockpick_Event*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_DoorLockpick

// @f4 0x140343ed0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140343f60  game/ai/PlayerCharacter.h:870
namespace ns_PlayerCharacter_SetForceActivateRef {
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct PlayerCharacter {
    uint8_t unk00[0xa58];
    uint32_t hForceActivateRef;
};


extern "C" void PlayerCharacter_SetForceActivateRef(PlayerCharacter* self, TESObjectREFR* apRef)
{
    uint32_t value;
    if (apRef != nullptr && (apRef->m_uiRefCount & 0x3ff) == 0) {
        value = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value);
    }
    self->hForceActivateRef = value;
}
}   // namespace ns_PlayerCharacter_SetForceActivateRef

// @f4 0x140344000  bscore/bstevent.h:166
namespace ns_BSTEventSource_DoorLockpick_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_DoorLockpick(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_DoorLockpick_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_DoorLockpick(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_UnregisterSink

// @f4 0x1429c5d40  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR);
}

// @f4 0x1429c5d70  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectDOOR(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429c5d80  bscore/bstsingleton.h:138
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

// @f4 0x1429c5dd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectDOOR {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectDOOR;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectDOOR(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectDOOR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectDOOR

// @f4 0x1429c5de0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectDOOR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectDOOR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectDOOR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectDOOR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectDOOR

// @f4 0x1429c5df0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectDOOR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectDOOR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectDOOR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectDOOR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectDOOR

// @f4 0x1429c5e00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectDOOR {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectDOOR;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectDOOR(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectDOOR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectDOOR

// @f4 0x1429c5e10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectDOOR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectDOOR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectDOOR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectDOOR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectDOOR

// @f4 0x1429c5e20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectDOOR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectDOOR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectDOOR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectDOOR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectDOOR

// @f4 0x1429c5e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectDOOR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectDOOR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectDOOR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectDOOR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectDOOR

// @f4 0x1429c5e40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectDOOR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectDOOR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectDOOR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectDOOR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectDOOR

// @f4 0x1429c5e50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESObjectDOOR {
extern float DEG_1_TESObjectDOOR;
extern float real_41700000;
extern float DEG_15_TESObjectDOOR;

void init_DEG_15_TESObjectDOOR()
{
	DEG_15_TESObjectDOOR = real_41700000 * DEG_1_TESObjectDOOR;
}
}   // namespace ns_init_DEG_15_TESObjectDOOR

// @f4 0x1429c5e70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESObjectDOOR {
extern float DEG_TO_RAD_TESObjectDOOR;
extern float DEG_1_TESObjectDOOR;

void init_DEG_1_TESObjectDOOR()
{
    DEG_1_TESObjectDOOR = DEG_TO_RAD_TESObjectDOOR;
}
}   // namespace ns_init_DEG_1_TESObjectDOOR

// @f4 0x1429c5e90  shared/tesforms/objects/TESObjectDOOR.cpp:146
namespace ns_init_DOORregister {
extern unsigned char DOORregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsDOOR();

void init_DOORregister()
{
    RegisterComponentAccessFunction_ctor(DOORregister, 0x20, GetComponentsDOOR);
}
}   // namespace ns_init_DOORregister

// @f4 0x1429c5eb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectDOOR[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectDOOR()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectDOOR, 0);
}

// @f4 0x1429c5ec0  shared/tesforms/objects/TESObjectDOOR.cpp:106
namespace ns_init_KeywordNoPackageLockUnlockDO_SC {
struct Setting;
extern Setting KeywordNoPackageLockUnlockDO_SC;
extern const char str_Keyword_goes_on_the_door_base_object_tha[];

void BGSDefaultObject_ctor(Setting* setting, const char* name, uint8_t kind, const char* description);
void atexit_KeywordNoPackageLockUnlockDO_SC();
void atexit_atonexit(void (*cleanup)());

void init_KeywordNoPackageLockUnlockDO_SC()
{
    BGSDefaultObject_ctor(&KeywordNoPackageLockUnlockDO_SC, "KeywordNoPackageLockUnlock_DO", 4, str_Keyword_goes_on_the_door_base_object_tha);
    atexit_atonexit(atexit_KeywordNoPackageLockUnlockDO_SC);
}
}   // namespace ns_init_KeywordNoPackageLockUnlockDO_SC

// @f4 0x1429c5f00  shared/tesforms/objects/TESObjectDOOR.cpp:103
struct Setting;
struct Default;

extern Setting TransitionCellBoundObject;
extern Default str_The_reference_to_this_in_a_transition_ce;

void BGSDefaultObject_ctor(Setting* object, const char* name, uint8_t formType, Default* defaults);
void atexit_TransitionCellBoundObject();                   // exit-time clean-up for this initialiser
int  atexit_atonexit(void (*function)()); // atexit

// Start-up initialiser for the "TransitionCellBoundObject_DO" default object.
void init_TransitionCellBoundObject()
{
    BGSDefaultObject_ctor(&TransitionCellBoundObject, "TransitionCellBoundObject_DO", 0x1B, &str_The_reference_to_this_in_a_transition_ce);
    atexit_atonexit(atexit_TransitionCellBoundObject);
}

// @f4 0x1429c5f40  shared/tesforms/objects/TESObjectDOOR.cpp:104
namespace ns_init_TransitionCellEnterEffect {
extern unsigned char TransitionCellEnterEffect[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_TransitionCellEnterEffect();

void init_TransitionCellEnterEffect()
{
    BGSDefaultObject_ctor(TransitionCellEnterEffect, "TransitionCellEnterEffect_DO", 0x5d, "This image space effect is played on entering an transition cell.");
    atexit_atonexit(atexit_TransitionCellEnterEffect);
}
}   // namespace ns_init_TransitionCellEnterEffect

// @f4 0x1429c5f80  shared/tesforms/objects/TESObjectDOOR.cpp:105
namespace ns_init_TransitionCellExitEffect {
extern unsigned char TransitionCellExitEffect[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_TransitionCellExitEffect();

void init_TransitionCellExitEffect()
{
    BGSDefaultObject_ctor(TransitionCellExitEffect, "TransitionCellExitEffect_DO", 0x5d, "This image space effect is played on exiting an transition cell.");
    atexit_atonexit(atexit_TransitionCellExitEffect);
}
}   // namespace ns_init_TransitionCellExitEffect

// @f4 0x1429c6110  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectDOOR {
extern float fHk2BSScaleSC_TESObjectDOOR;
extern float fBS2HkScaleSC_TESObjectDOOR;

float init_bhkConvert_fBS2HkScaleSC_TESObjectDOOR()
{
    fBS2HkScaleSC_TESObjectDOOR = 1.0f / fHk2BSScaleSC_TESObjectDOOR;
    return 1.0f / fHk2BSScaleSC_TESObjectDOOR;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectDOOR

// @f4 0x1429c6130  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectDOOR {
extern float DEG_15_TESObjectDOOR;
extern float fMaxAngleToConsiderForwardC_TESObjectDOOR;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectDOOR()
{
    fMaxAngleToConsiderForwardC_TESObjectDOOR = DEG_15_TESObjectDOOR;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectDOOR

// @f4 0x1429c6150  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR {
extern float DEG_15_TESObjectDOOR;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR = DEG_15_TESObjectDOOR;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR

// @f4 0x1429c61e0  shared/tesforms/objects/TESObjectDOOR.cpp:100
namespace ns_init_fNormalDoorFadeWait {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fNormalDoorFadeWait;
void DestroyINISetting_fNormalDoorFadeWait_General();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fNormalDoorFadeWait:General"
void InitINISetting_fNormalDoorFadeWait_General()
{
    INISettingCollection::Register(&fNormalDoorFadeWait, 0.01f);
    atexit_atonexit(DestroyINISetting_fNormalDoorFadeWait_General);
}
}   // namespace ns_init_fNormalDoorFadeWait

// @f4 0x1429c62c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectDOOR {
extern float DEG_1_TESObjectDOOR;
extern float fSmallAngleS_TESObjectDOOR;

void init_Movement_Constants_fSmallAngleS_TESObjectDOOR()
{
    fSmallAngleS_TESObjectDOOR = DEG_1_TESObjectDOOR;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectDOOR

// @f4 0x1429c62e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectDOOR {
extern float DEG_1_TESObjectDOOR;
extern float fSmallAngleSpeedS_TESObjectDOOR;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectDOOR()
{
    fSmallAngleSpeedS_TESObjectDOOR = DEG_1_TESObjectDOOR;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectDOOR

// @f4 0x1429c6300  shared/tesforms/objects/TESObjectDOOR.cpp:129
namespace ns_init_sDoorFactory {
extern void* sDoorFactory;
extern void* ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sDoorFactory();
int atexit_atonexit(void (*apFunc)());

void init_sDoorFactory()
{
	IFormFactory_RegisterFormFactory(0x20, &sDoorFactory);
	sDoorFactory = ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_vftable;
	atexit_atonexit(atexit_sDoorFactory);
}
}   // namespace ns_init_sDoorFactory

// @f4 0x1429c6390  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectDOOR {
extern "C" float fBS2HkScaleSC_TESObjectDOOR;
extern "C" float vBS2HkScaleSC_TESObjectDOOR;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectDOOR;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectDOOR;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectDOOR()
{
    float v = fBS2HkScaleSC_TESObjectDOOR;
    vBS2HkScaleSC_TESObjectDOOR = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectDOOR = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectDOOR = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectDOOR

// @f4 0x1429c63c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectDOOR {
extern "C" float fHk2BSScaleSC_TESObjectDOOR;
extern "C" float vHk2BSScaleSC_TESObjectDOOR;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectDOOR;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectDOOR;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectDOOR()
{
    float v = fHk2BSScaleSC_TESObjectDOOR;
    vHk2BSScaleSC_TESObjectDOOR = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectDOOR = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectDOOR = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectDOOR

// @f4 0x142b65150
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

// @f4 0x142b651b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectDOOR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectDOOR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectDOOR

// @f4 0x142b651c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectDOOR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectDOOR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectDOOR

// @f4 0x142b651d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectDOOR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectDOOR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectDOOR

// @f4 0x142b651e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectDOOR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectDOOR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_TESObjectDOOR

// @f4 0x142b651f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectDOOR()
{
}

// @f4 0x142b65200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectDOOR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectDOOR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_TESObjectDOOR

// @f4 0x142b65210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectDOOR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectDOOR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectDOOR

// @f4 0x142b65220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectDOOR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectDOOR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectDOOR

// @f4 0x142b65230
namespace ns_atexit_KeywordNoPackageLockUnlockDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordNoPackageLockUnlockDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordNoPackageLockUnlockDO_SC() { BGSDefaultObject_dtor(&KeywordNoPackageLockUnlockDO_SC); }
}   // namespace ns_atexit_KeywordNoPackageLockUnlockDO_SC

// @f4 0x142b65240
namespace ns_atexit_TransitionCellBoundObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransitionCellBoundObject;
void BGSDefaultObject_dtor(void *object);

void atexit_TransitionCellBoundObject() { BGSDefaultObject_dtor(&TransitionCellBoundObject); }
}   // namespace ns_atexit_TransitionCellBoundObject

// @f4 0x142b65250
namespace ns_atexit_TransitionCellEnterEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransitionCellEnterEffect;
void BGSDefaultObject_dtor(void *object);

void atexit_TransitionCellEnterEffect() { BGSDefaultObject_dtor(&TransitionCellEnterEffect); }
}   // namespace ns_atexit_TransitionCellEnterEffect

// @f4 0x142b65260
namespace ns_atexit_TransitionCellExitEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransitionCellExitEffect;
void BGSDefaultObject_dtor(void *object);

void atexit_TransitionCellExitEffect() { BGSDefaultObject_dtor(&TransitionCellExitEffect); }
}   // namespace ns_atexit_TransitionCellExitEffect

// @f4 0x142b65270
namespace ns_atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_DoorLockpick(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_TESObjectDOOR;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_TESObjectDOOR;
extern ElementArray evtSource_pSinksA_pBuffer_TESObjectDOOR;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_DoorLockpick(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_TESObjectDOOR);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_TESObjectDOOR);
    DestroyArray(&evtSource_pSinksA_pBuffer_TESObjectDOOR);
}
}   // namespace ns_atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource

// @f4 0x142b65460
namespace ns_atexit_fNormalDoorFadeWait {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fNormalDoorFadeWait:General".
extern SettingT<INISettingCollection> fNormalDoorFadeWait;

// Exit-time destructor of the INI setting "fNormalDoorFadeWait:General".  src: STRING "fNormalDoorFadeWait:General" (the setting's key)
void DestroyINISetting_fNormalDoorFadeWait_General()
{
    fNormalDoorFadeWait.~SettingT();
}
}   // namespace ns_atexit_fNormalDoorFadeWait
