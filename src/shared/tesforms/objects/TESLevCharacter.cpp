// Functions of shared/tesforms/objects/TESLevCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "fields/TESLevCharacter.h"

// @f4 0x14031b6a0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESLevCharacter_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14031b6c0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESLevCharacter_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESLevCharacter_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14031b700  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESLevCharacter_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14031b710  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLevCharacter_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLevCharacter_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLevCharacter_lambda_3917b636_operator_call

// @f4 0x14031b760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevCharacter_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLevCharacter_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESLevCharacter_lambda_4b841932_operator_call

// @f4 0x14031b7d0  bsmain/Setting.h:704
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

int TESLevCharacter_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x14031b830  bsmain/Setting.h:728
// TESLevCharacter_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESLevCharacter_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESLevCharacter_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x14031b8a0  shared/tesforms/objects/TESLevCharacter.cpp:46
namespace ns_TESLevCharacter_ctor {
class TESLevCharacter;
// The three vtables the object installs.  src: RTTI
extern "C" char TESLevCharacter_vftable_TESBoundAnimObject[];  // ??_7TESLevCharacter@@6B@
extern "C" char TESLevCharacter_vftable_TESLeveledList[];  // ??_7TESLevCharacter@@6BTESLeveledList@@@
extern "C" char TESLevCharacter_vftable_BGSModelMaterialSwap[];  // ??_7TESLevCharacter@@6BBGSModelMaterialSwap@@@

// The three base initialisers.  src: reasoned name
void TESBoundAnimObject_ctor(void* aSelf);
void TESLeveledList_ctor(void* aBase);
void BGSModelMaterialSwap_ctor(void* aBase);
void TESForm_InitializeData(void* aSelf);
void TESForm_SetInitialized(void* aSelf, bool aFlag);

// Builds a leveled-character form.  src: RTTI
void* TESLevCharacter_ctor(TESLevCharacter* self)
{
    TESBoundAnimObject_ctor(self);
    TESLeveledList_ctor((char*)self + 0x68);
    BGSModelMaterialSwap_ctor((char*)self + 0x98);
    *(void**)self = TESLevCharacter_vftable_TESBoundAnimObject;
    ((fields::TESLevCharacter *)self)->cFormType = 0x2E;
    *(void**)((char*)self + 0x68) = TESLevCharacter_vftable_TESLeveledList;
    *(void**)((char*)self + 0x98) = TESLevCharacter_vftable_BGSModelMaterialSwap;
    TESForm_InitializeData(self);
    TESForm_SetInitialized(self, true);
    return self;
}
}   // namespace ns_TESLevCharacter_ctor

// @f4 0x14031b920  shared/tesforms/objects/TESLevCharacter.cpp:59
namespace ns_TESLevCharacter_dtor {
struct TESLevCharacter
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
	char pad70[0x28];
	void** pVtable98;
};
extern void* TESLevCharacter_vftable_TESBoundAnimObject[];
extern void* TESLevCharacter_vftable_TESLeveledList[];
extern void* TESLevCharacter_vftable_BGSModelMaterialSwap[];
void BGSModelMaterialSwap_dtor(void* apThis);
void TESLeveledList_dtor(void* apThis);
void TESBoundAnimObject_dtor(TESLevCharacter* apThis);

void TESLevCharacter_dtor(TESLevCharacter* apThis)
{
	apThis->pVtable = TESLevCharacter_vftable_TESBoundAnimObject;
	apThis->pVtable68 = TESLevCharacter_vftable_TESLeveledList;
	apThis->pVtable98 = TESLevCharacter_vftable_BGSModelMaterialSwap;
	BGSModelMaterialSwap_dtor(&apThis->pVtable98);
	TESLeveledList_dtor(&apThis->pVtable68);
	TESBoundAnimObject_dtor(apThis);
}
}   // namespace ns_TESLevCharacter_dtor

// @f4 0x14031b980  shared/tesforms/objects/TESLevCharacter.cpp:70
namespace ns_TESLevCharacter_Load {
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


struct EntryData { unsigned short level, reserved; unsigned form; unsigned short count; unsigned char chance,flags; };
struct ListEntry { void* form; void* ownership; };
struct ListData {
    void* entries; uint64_t global; void* conditionState; char conditions[0x13]; unsigned char flags,maxCount;
};
struct LeveledItem : ObjectForm {
    char boundState[0x48]; ListData list;
};
struct TESLevCharacter : LeveledItem, ModelComponent {
    bool TESLevCharacter_Load(TESFile*);
};
extern ListEntry* plastload_TESLevCharacter;
extern __declspec(thread) int32_t etMemContextS;
unsigned char TESFile_GetTESForm(TESFile*);
void TESLeveledList_AllocateNewLeveledListArray(ListData*,unsigned char);
void TESLeveledList_SetChanceNone(ListData*,unsigned char);
void TESLeveledList_SetSpecialGlobal(ListData*,unsigned);
void BGSTypedFormValuePair_Load(void*,TESFile*);
ListEntry* TESLeveledList_AddLeveledObject(ListData*,unsigned short,unsigned short,unsigned char,uint64_t,void*);
void MemoryManager_UpdateInitState(void*,int*);
void* MemoryManager_Allocate(void*,size_t,unsigned,bool);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void* ContainerItemExtra_ctor(void*);
void ContainerItemExtra_Load(void*,TESFile*);
void TESForm_LoadForm(TESLevCharacter*, TESFile*);
void TESForm_SetInitialized(TESLevCharacter*, bool);
int32_t TESFile_GetTESChunk(TESFile*);
bool TESFile_NextChunk(TESFile*);
bool TESFile_GetChunkData_uint(TESFile*, void*, uint32_t);
void TESForm_LoadVMData(TESLevCharacter*, TESFile*);
void TESModel_LoadModelChunk(ModelComponent*, TESFile*);
void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void BGSMod_Template_Items_Load(void*, TESFile*);
void TESForm_LoadSoundTagComponent(TESLevCharacter*, TESFile*);
enum SubrecordType {
    kVMAD = 0x44414d56,
    kMODC = 0x43444f4d,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kMODS = 0x53444f4d,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kLLKC = 0x434b4c4c,
    kLVLD = 0x444c564c,
    kLVLF = 0x464c564c,
    kLVLM = 0x4d4c564c,
    kLVLG = 0x474c564c,
    kLVSG = 0x4753564c,
    kLLCT = 0x54434c4c,
    kLVLO = 0x4f4c564c,
    kCOED = 0x44454f43,
    kCTDA = 0x41445443,
    kLLOF = 0x464f4c4c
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

bool TESLevCharacter::TESLevCharacter_Load(TESFile* apFile) {
    if(TESFile_GetTESForm(apFile)!=46) return false;
    TESForm_LoadForm(this,apFile);
    typedef void (*ReadComponent)(TESLevCharacter*, TESFile*);
    typedef void (*SetEditorID)(TESLevCharacter*, const char*);
    typedef void* (*GetObjectTemplate)(TESLevCharacter*);
    do {
        switch(TESFile_GetTESChunk(apFile)) {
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

        case kLLKC: BGSTypedFormValuePair_Load(&list.conditionState,apFile); break;
        case kLVLD: { unsigned char chance=0; TESFile_GetChunkData_uint(apFile,&chance,1); TESLeveledList_SetChanceNone(&list,chance); break; }
        case kLVLF: TESFile_GetChunkData_uint(apFile,&list.flags,1); break;
        case kLVLM: TESFile_GetChunkData_uint(apFile,&list.maxCount,1); break;
        case kLVLG: { unsigned id=0; TESFile_GetChunkData_uint(apFile,&id,4); list.global=id; break; }
        case kLVSG: { unsigned id=0; TESFile_GetChunkData_uint(apFile,&id,4); TESLeveledList_SetSpecialGlobal(&list,id); break; }
        case kLLCT: case kLVLO: case kCOED: case kCTDA: case kLLOF:
            switch(TESFile_GetTESChunk(apFile)) {
            case kLLCT: { unsigned char count=0; TESFile_GetChunkData_uint(apFile,&count,1); TESLeveledList_AllocateNewLeveledListArray(&list,count); break; }
            case kLVLO: {
                EntryData fileLevObj={};
                TESFile_GetChunkData_uint(apFile,&fileLevObj,sizeof(fileLevObj));
                if(apFile->m_currentform_sFormVersion<69) fileLevObj.chance=0;
                plastload_TESLevCharacter=TESLeveledList_AddLeveledObject(&list,fileLevObj.level,fileLevObj.count,fileLevObj.chance,fileLevObj.form,0);
                break;
            }
            case kCOED:
                if(plastload_TESLevCharacter) {
                    AllocationContext allocation;
                    allocation.Enter(98);
                    if(MemoryManager_Instance_uiinitFence!=2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
                    void* memory=MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,24,0,false);
                    void* ownership=memory ? ContainerItemExtra_ctor(memory) : 0;
                    ContainerItemExtra_Load(ownership,apFile);
                    plastload_TESLevCharacter->ownership=ownership;
                    allocation.Leave();
                }
                break;
            }
            break;
        }
    } while(TESFile_NextChunk(apFile));
    TESForm_SetInitialized(this,false);
    return true;
}
}   // namespace ns_TESLevCharacter_Load

// @f4 0x14031be90  shared/tesforms/objects/TESLevCharacter.cpp:139
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk01();

    long refCount;
};

void TESLevCharacter_Clone3D(void* unusedRdx, void* unusedRcx, RefCountedObject** handle)
{
    RefCountedObject* object = *handle;
    if (object != 0)
    {
        *handle = 0;
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unk01();
    }
}

// @f4 0x14031bec0  shared/tesforms/objects/TESLevCharacter.cpp:151
// Does nothing (an empty override or callback).
void TESLevCharacter_UnClone3D()
{
}

// @f4 0x14031bed0  shared/tesforms/objects/TESLevCharacter.cpp:158
// mov eax, dword ptr [rip -> TESLevCharacter_iLevCharLevelDifferenceMax_uValue_str]. // src: reasoned name

extern "C" { extern int TESLevCharacter_iLevCharLevelDifferenceMax_uValue_str; }

int TESLevCharacter_GetMaxLevelDifference(void)
{
    return TESLevCharacter_iLevCharLevelDifferenceMax_uValue_str;
}

// @f4 0x14031bee0  shared/tesforms/objects/TESLevCharacter.cpp:194
namespace ns_TESLevCharacter_GetCanContainFormsOfType {
// TESLevCharacter virtual slot 11: checks a value close to 0x2d. // src: RTTI (owner in pack.json)

struct TESLevCharacter {
    bool GetLevel(unsigned int value);
};

bool TESLevCharacter::GetLevel(unsigned int aucType)
{
    bool result = false;
    if ((aucType - 0x2d) <= 1)
        result = true;
    return result;
}
}   // namespace ns_TESLevCharacter_GetCanContainFormsOfType

// @f4 0x14031bf00  shared/tesforms/objects/TESLevCharacter.cpp:167
void TESForm_SaveGame(void*, void*);
void TESLeveledList_SaveGame(void*, void*);

void TESLevCharacter_SaveGame(void* apArg1, void* apArg2)
{
    TESForm_SaveGame(apArg1, apArg2);
    TESLeveledList_SaveGame((uint8_t*)apArg1 + 0x68, apArg2);
}

// @f4 0x14031bf40  shared/tesforms/objects/TESLevCharacter.cpp:175
void TESForm_LoadGame(void*, void*);
void TESLeveledList_LoadGame(void*, void*);

void TESLevCharacter_LoadGame(void* apArg1, void* apArg2)
{
    TESForm_LoadGame(apArg1, apArg2);
    TESLeveledList_LoadGame((uint8_t*)apArg1 + 0x68, apArg2);
}

// @f4 0x14031bf80  shared/tesforms/objects/TESLevCharacter.cpp:183
void TESForm_Revert(void*, void*);
void TESLeveledList_Revert(void*, void*);

void TESLevCharacter_Revert(void* apArg1, void* apArg2)
{
    TESForm_Revert(apArg1, apArg2);
    TESLeveledList_Revert((uint8_t*)apArg1 + 0x68, apArg2);
}

// @f4 0x14031bfd0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLevCharacter_lambda_8bd7cb81_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14031c050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESLevCharacter_lambda_7d23d084_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLevCharacter_lambda_7d23d084_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESLevCharacter_lambda_7d23d084_operator_call

// @f4 0x14031c0e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevCharacter_lambda_2be00a2a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESLevCharacter_lambda_2be00a2a_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESLevCharacter_lambda_2be00a2a_operator_call

// @f4 0x14031c100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevCharacter_lambda_2be00a2a_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESLevCharacter_lambda_2be00a2a_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESLevCharacter_lambda_2be00a2a_helper_func_cdecl

// @f4 0x14031c150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevCharacter_lambda_34809c82_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLevCharacter_lambda_34809c82_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESLevCharacter_lambda_34809c82_operator_call

// @f4 0x14031c1a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESLevCharacter_lambda_34809c82_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLevCharacter_lambda_34809c82_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESLevCharacter_lambda_34809c82_helper_func_cdecl

// @f4 0x14031c240  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESLevCharacter_46_ctor {
class TESLevCharacter;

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
ConcreteFormFactory<TESLevCharacter, 46>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(46, this);
}
}   // namespace ns_ConcreteFormFactory_TESLevCharacter_46_ctor

// @f4 0x14031c2b0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESLevCharacter_46_dtor {
class TESLevCharacter;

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
ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(46);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESLevCharacter_46_dtor

// @f4 0x14031c320
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESLevCharacter_46_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevCharacter;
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

ConcreteFormFactory<TESLevCharacter, 46>* ConcreteFormFactory_TESLevCharacter_46_scalar_deleting_dtor(ConcreteFormFactory<TESLevCharacter, 46>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESLevCharacter_46_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031c390
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevCharacter;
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

ConcreteFormFactory<TESLevCharacter, 46>* ConcreteObjectFormFactory_TESLevCharacter_46_14_0_scalar_deleting_dtor(ConcreteFormFactory<TESLevCharacter, 46>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031c400
namespace ns_TESLevCharacter_scalar_deleting_dtor {
struct TESLevCharacter;
struct Object2;

struct TESLevCharacter
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    uint8_t pad70[0x28];
    unsigned char m98; // +0x98
};

struct Object2
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESLevCharacter_vftable_TESBoundAnimObject[];
extern unsigned char TESLevCharacter_vftable_TESLeveledList[];
extern unsigned char TESLevCharacter_vftable_BGSModelMaterialSwap[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSModelMaterialSwap_dtor(Object2*, int);
void* TESLeveledList_dtor(void*);
void* TESBoundAnimObject_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESLevCharacter_scalar_deleting_dtor(TESLevCharacter* apArg1, int apArg2)
{
    apArg1->m0 = TESLevCharacter_vftable_TESBoundAnimObject;
    apArg1->m68 = TESLevCharacter_vftable_TESLeveledList;
    Object2* sub = (Object2*)&apArg1->m98;
    sub->m0 = TESLevCharacter_vftable_BGSModelMaterialSwap;
    BGSModelMaterialSwap_dtor(sub, apArg2);
    TESLeveledList_dtor(&apArg1->m68);
    TESBoundAnimObject_dtor(apArg1);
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
}   // namespace ns_TESLevCharacter_scalar_deleting_dtor

// @f4 0x14031c590  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESLevCharacter_46_Create {
class MemoryManager;
class TESLevCharacter;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESLevCharacter* TESLevCharacter_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESLevCharacter, static_cast<ENUM_FORM_ID>(46)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESLevCharacter* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESLevCharacter* ConcreteFormFactory<TESLevCharacter, static_cast<ENUM_FORM_ID>(46)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xd8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESLevCharacter_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESLevCharacter_46_Create

// @f4 0x14031c5e0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESLevCharacter_46_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevCharacter factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevCharacterFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2e);
}
}   // namespace ns_ConcreteFormFactory_TESLevCharacter_46_GetFormID

// @f4 0x14031c5f0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESLevCharacter_46_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESLevCharacter_46_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESLevCharacter_46_GetFormName

// @f4 0x14031c600  shared/formcomponents/TESForm.h:235
// src: RTTI, virtual slot 6 of the ConcreteObjectFormFactory<VTESLevCharacter> vtable; a no-op stub that always returns zero.
int ConcreteObjectFormFactory_TESLevCharacter_46_14_0_GetObjectCategory()
{
    return 0;
}

// @f4 0x14031c610  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESLevCharacter_46_14_0_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_GetObjectName

// @f4 0x14031c620  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevCharacter factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevCharacterFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0xe);
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevCharacter_46_14_0_GetObjectType

// @f4 0x1429c3e80  shared/tesforms/objects/TESLevCharacter.cpp:41
namespace ns_init_TESLevCharacter_iLevCharLevelDifferenceMax {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESLevCharacter_iLevCharLevelDifferenceMax[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESLevCharacter_iLevCharLevelDifferenceMax();
int atexit_atonexit(void (*callback)());

// src: string iLevCharLevelDifferenceMax; registers the game setting and its exit handler.
int RegisterILevCharLevelDifferenceMax() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESLevCharacter_iLevCharLevelDifferenceMax);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESLevCharacter_iLevCharLevelDifferenceMax);
}
}   // namespace ns_init_TESLevCharacter_iLevCharLevelDifferenceMax

// @f4 0x1429c3ee0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESLevCharacter {
extern float DEG_1_TESLevCharacter;
extern float real_41700000;
extern float DEG_15_TESLevCharacter;

void init_DEG_15_TESLevCharacter()
{
	DEG_15_TESLevCharacter = real_41700000 * DEG_1_TESLevCharacter;
}
}   // namespace ns_init_DEG_15_TESLevCharacter

// @f4 0x1429c3f00  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESLevCharacter {
extern float DEG_TO_RAD_TESLevCharacter;
extern float DEG_1_TESLevCharacter;

void init_DEG_1_TESLevCharacter()
{
    DEG_1_TESLevCharacter = DEG_TO_RAD_TESLevCharacter;
}
}   // namespace ns_init_DEG_1_TESLevCharacter

// @f4 0x1429c3f20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESLevCharacter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESLevCharacter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESLevCharacter, 0);
}

// @f4 0x1429c3f30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLevCharacter {
extern float DEG_15_TESLevCharacter;
extern float fMaxAngleToConsiderForwardC_TESLevCharacter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLevCharacter()
{
    fMaxAngleToConsiderForwardC_TESLevCharacter = DEG_15_TESLevCharacter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLevCharacter

// @f4 0x1429c3f50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESLevCharacter {
extern float DEG_1_TESLevCharacter;
extern float fSmallAngleS_TESLevCharacter;

void init_Movement_Constants_fSmallAngleS_TESLevCharacter()
{
    fSmallAngleS_TESLevCharacter = DEG_1_TESLevCharacter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESLevCharacter

// @f4 0x1429c3f70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESLevCharacter {
extern float DEG_1_TESLevCharacter;
extern float fSmallAngleSpeedS_TESLevCharacter;

void init_Movement_Constants_fSmallAngleSpeedS_TESLevCharacter()
{
    fSmallAngleSpeedS_TESLevCharacter = DEG_1_TESLevCharacter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESLevCharacter

// @f4 0x1429c3f90  shared/tesforms/objects/TESLevCharacter.cpp:38
extern void* sLeveledCharacterFactory;
extern void* ConcreteObjectFormFactory_TESLevCharacter_46_14_0_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLeveledCharacterFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLeveledCharacterFactory()
{
	IFormFactory_RegisterFormFactory(0x2e, &sLeveledCharacterFactory);
	sLeveledCharacterFactory = ConcreteObjectFormFactory_TESLevCharacter_46_14_0_vftable;
	atexit_atonexit(atexit_sLeveledCharacterFactory);
}

// @f4 0x142b64160
namespace ns_atexit_TESLevCharacter_iLevCharLevelDifferenceMax {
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

// src: STRING "iLevCharLevelDifferenceMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESLevCharacter_iLevCharLevelDifferenceMax;

void SettingDestructor_iLevCharLevelDifferenceMax()
{
    TESLevCharacter_iLevCharLevelDifferenceMax = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESLevCharacter_iLevCharLevelDifferenceMax);

    Setting_dtor(&TESLevCharacter_iLevCharLevelDifferenceMax);
}
}   // namespace ns_atexit_TESLevCharacter_iLevCharLevelDifferenceMax
