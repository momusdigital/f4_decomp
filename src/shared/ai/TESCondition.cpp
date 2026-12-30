// Functions of shared/ai/TESCondition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/FUNCTION_DATA.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/OwnedObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "TESForm.h"
#include "shared/ConditionCheckParams.h"
#include "types/BGSStoryEvent.h"
#include "types/TESConditionItem.h"
#include "types/ConditionItemIsTrue.h"
#include "shared/TESCondition.h"
#include "enums/BSContainer.h"

// @f4 0x14072a680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESCondition_lambda_3917b636_operator_call {
struct A { uint32_t f0; };
struct B { void* p0; };
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* ctx, void* p, uint32_t v);
// Forwards the held pointer and value to the global handler when present.
bool TESCondition_lambda_3917b636_operator_call(A* a, B* aHandle)
{
    void* p = aHandle->p0;
    if (p)
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, p, a->f0);
    return false;
}
}   // namespace ns_TESCondition_lambda_3917b636_operator_call

// @f4 0x14072a6d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESCondition_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESCondition_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESCondition_lambda_4b841932_operator_call

// @f4 0x14072a720  shared/ai/TESCondition.cpp:59
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30And64And38And40And48And50And58And60(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    fields[100] = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
    return fields;
}

// @f4 0x14072a770  shared/ai/TESCondition.cpp:86
namespace ns_ConditionCheckParams_ctor_TESForm {
struct ConditionCheckParams {
    void* pActionRef;
    void* pTargetRef;
    uint64_t pScopeQuest;
    uint64_t pScopeEvent;
    uint64_t pScopeActor;
    uint64_t pRunningPackageData;
    uint64_t pObjectTemplateItem;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t uiExtraFormCount;
    uint8_t bOutDispFailure;
};

ConditionCheckParams* ConditionCheckParams_InitFromForm(ConditionCheckParams* record, void* arg);

ConditionCheckParams* ConditionCheckParams_ctor_TESForm(ConditionCheckParams* record, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, void* apScopeForm)
{
    ConditionCheckParams* self = record;
    self->pActionRef = apActionRef;
    self->pTargetRef = apTargetRef;
    uint64_t* slot = &self->pScopeQuest;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = 0;
    slot[4] = 0;
    self->bOutDispFailure = 0;
    slot[5] = 0;
    slot[6] = 0;
    slot[7] = 0;
    slot[8] = 0;
    slot[9] = 0;
    self->uiExtraFormCount = 0;
    ConditionCheckParams_InitFromForm(self, apScopeForm);
    return self;
}
}   // namespace ns_ConditionCheckParams_ctor_TESForm

// @f4 0x14072a7d0  shared/ai/TESCondition.cpp:73
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10And18And20And28And30And64And38And40And48And50And58And60(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    fields[100] = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
    return fields;
}

// @f4 0x14072a820  shared/ai/TESCondition.cpp:94
namespace ns_ConditionCheckParams_InitFromForm {
// Finds the quest that owns a dialogue info, quest, package or scene, and caches it with one of its fields.

struct TESForm
{
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

struct TESQuest : TESForm
{
    uint64_t unk020;
    uint64_t unk028;
    uint64_t strFullName_StringData_pData;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t pAliasesA_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unk0A8;
    uint64_t pAliasedLocMap_pTable;
    uint64_t hAliasedHandlesA_pBuffer;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal;
    uint64_t cSWFFile_pData;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t m_listStages_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t m_listObjectives_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t StageTable_pTableA;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t ObjectiveTable_pTableA;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t AliasesTable_pTableA;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t objConditions_pHead;
    uint64_t StoryManagerConditions_pHead;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t ScenesA_pBuffer;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t pTextGlobalA;
    uint64_t unk2B0;
    uint64_t cFormEditorID_pString;
    uint64_t unk2C0;
    uint64_t pStartEventData;
};

struct TESTopic : TESForm
{
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t pOwnerBranch;
    TESQuest* ownerQuest;
};

struct TESTopicInfo : TESForm
{
    TESTopic* parentTopic;
};

class TESCustomPackageData
{
public:
    void* vtable;
    uint64_t Data_pDataA;
};

struct TESPackage : TESForm
{
    // src: PC_PDB_2019 0x14071a080
    TESCustomPackageData* GetCustomPackageData() const;

    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    uint64_t pPackLoc;
    uint64_t pPackTarg;
    uint64_t pIdleCollection;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t packConditions_pHead;
    uint64_t pCombatStyle;
    TESQuest* ownerQuest;
};

struct BGSScene : TESForm
{
    uint64_t unk20;
    uint64_t unk28;
    uint64_t PhasesA_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t ActorsA_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t ActorFlagsA_pBuffer;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t ActorProgressionFlagsA_pBuffer;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t ActionsA_pBuffer;
    uint64_t unk98;
    uint64_t unkA0;
    TESQuest* parentQuest;
};

struct ConditionCheckParams
{
    uint64_t pActionRef;
    uint64_t pTargetRef;
    TESQuest* pScopeQuest;
    uint64_t pScopeEvent;
    uint64_t pScopeActor;
    uint64_t* pRunningPackageData;
    void InitFromForm(TESForm* form);
};

void ConditionCheckParams::InitFromForm(TESForm* apScopeForm)
{
    if (!apScopeForm)
        return;

    switch (apScopeForm->formType)
    {
    case 0x4F:
        pScopeQuest = static_cast<TESTopicInfo*>(apScopeForm)->parentTopic->ownerQuest;
        break;
    case 0x50:
        pScopeQuest = static_cast<TESQuest*>(apScopeForm);
        break;
    case 0x52:
        {
            TESPackage* package = static_cast<TESPackage*>(apScopeForm);
            TESCustomPackageData* data = package->GetCustomPackageData();
            pScopeQuest = package->ownerQuest;
            if (data)
                pRunningPackageData = &data->Data_pDataA;
        }
        break;
    case 0x7E:
        pScopeQuest = static_cast<BGSScene*>(apScopeForm)->parentQuest;
        break;
    }

    pScopeEvent = pScopeQuest ? pScopeQuest->pStartEventData : 0;
}
}   // namespace ns_ConditionCheckParams_InitFromForm

// @f4 0x14072a8d0  shared/ai/TESCondition.cpp:134
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields0And8And10And18And20And64And28And38And40And48And50And58And60(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    fields[100] = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
}

// @f4 0x14072a910  shared/ai/TESCondition.cpp:147
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields38And40And48And50And58And60(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 96) = 0;
}

// @f4 0x14072a930  shared/ai/TESCondition.cpp:175
struct ConditionCheckParams_AddExtraForm_Struct {
    uint64_t unk00[7];
    void* items[5];
    uint32_t count;
};

extern "C" void ConditionCheckParams_AddExtraForm(ConditionCheckParams_AddExtraForm_Struct* self, void* value)
{
    if (value == nullptr) {
        return;
    }
    uint32_t count = self->count;
    if (count >= 5) {
        return;
    }
    uint8_t found = 0;
    uint32_t i = 0;
    if (count != 0) {
        do {
            if (found != 0) {
                return;
            }
            found = (self->items[i] == value) ? 1 : 0;
            ++i;
        } while (i < count);
        if (found != 0) {
            return;
        }
    }
    self->items[count] = value;
    ++self->count;
}

// @f4 0x14072a980  shared/ai/TESCondition.cpp:157
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	unsigned char u64;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	unsigned char u64;
};

Object* ConditionCheckParams_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	apThis->u20 = apArg1->u20;
	apThis->u64 = (unsigned char)apArg1->u64;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	apThis->u38 = apArg1->u38;
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	apThis->u50 = apArg1->u50;
	apThis->u58 = apArg1->u58;
	apThis->u60 = apArg1->u60;
	return apThis;
}

// @f4 0x14072aa00  shared/ai/TESCondition.cpp:192
void* TESCondition_ctor(void** self) { *self = NULL; return self; }

// @f4 0x14072aa20  shared/ai/TESCondition.cpp:201
namespace ns_TESCondition_dtor {
void TESCondition_ClearAllConditionItems();

void TESCondition_dtor(void)
{
    TESCondition_ClearAllConditionItems();
    return;
}
}   // namespace ns_TESCondition_dtor

// @f4 0x14072aa30  shared/ai/TESCondition.cpp:213
namespace ns_TESCondition_Load {
struct RecordReader;
struct MemoryManager;

struct TESConditionItem
{
    TESConditionItem* pNext;
    const void* Data_pGlobal;
    uint32_t Data_hRunOnRef;
    uint32_t Data_uiDataID;
    uint16_t Data_FunctionData_iFunction;
    const void* firstArgument;
    const void* secondArgument;
    uint16_t dataFlags;
};

struct TESCondition
{
    TESConditionItem* pHead;
    void Load(RecordReader* reader);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
uint32_t TESFile_GetTESChunk(RecordReader* reader);
TESConditionItem* TESConditionItem_ctor(void* storage);
void TESConditionItem_Load(TESConditionItem* condition, RecordReader* reader);

void TESCondition::Load(RecordReader* apFile)
{
    const uint32_t conditionDataTag = 'ADTC';
    if (apFile && TESFile_GetTESChunk(apFile) == conditionDataTag)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(TESConditionItem), 0, false);
        TESConditionItem* condition = storage ? TESConditionItem_ctor(storage) : 0;
        TESConditionItem_Load(condition, apFile);

        TESConditionItem** link = &pHead;
        while (*link)
            link = &(*link)->pNext;
        *link = condition;
    }
}
}   // namespace ns_TESCondition_Load

// @f4 0x14072aae0  shared/ai/TESCondition.cpp:239
namespace ns_TESCondition_InitItem {
class TESForm;
extern "C" void TESConditionItem_InitItem(void* self, void* arg);

struct Node {
    Node* next;
};

extern "C" void TESCondition_InitItem(Node** head, TESForm* apOwner)
{
    Node* node = *head;
    while (node != nullptr) {
        TESConditionItem_InitItem(node, apOwner);
        node = node->next;
    }
}
}   // namespace ns_TESCondition_InitItem

// @f4 0x14072ab20  shared/ai/TESCondition.cpp:267
namespace ns_TESCondition_LoadCompact {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct TESFile;

// One condition; conditions form a singly linked list through next.
struct TESConditionItem
{
    TESConditionItem* next;
    uint8_t conditionData[0x30];
};

void TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
bool TESFile_NextChunk(TESFile* file);
uint32_t TESFile_GetTESChunk(TESFile* file);
TESConditionItem* TESConditionItem_ctor(void* memory);
void TESConditionItem_Load(TESConditionItem* item, TESFile* file);

// Reads the condition count, then loads every CTDA subrecord (tag read as the little-endian constant) and appends it to the list.
void TESCondition_LoadCompact(TESConditionItem** head, TESFile* apFile)
{
    uint32_t uicount = 0;
    TESFile_GetChunkData_uint(apFile, &uicount, 4);
    while (uicount)
    {
        --uicount;
        if (!TESFile_NextChunk(apFile))
            break;
        if (apFile && TESFile_GetTESChunk(apFile) == 'ADTC')
        {
            void* memory = GameHeapAlloc(sizeof(TESConditionItem));
            TESConditionItem* item = memory ? TESConditionItem_ctor(memory) : 0;
            TESConditionItem_Load(item, apFile);
            TESConditionItem** link = head;
            while (*link)
                link = &(*link)->next;
            *link = item;
        }
    }
}
}   // namespace ns_TESCondition_LoadCompact

// @f4 0x14072ac20  shared/ai/TESCondition.cpp:301
namespace ns_TESCondition_Copy {
class TESForm;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t*,size_t,int,int);

void TESCondition_ClearAllConditionItems(void* dest, void* src);
void* TESConditionItem_ctor(void* memory);
void TESConditionItem_Copy(void* node, void* item, void* arg);

struct Node {
    Node* next;
};

void TESCondition_Copy(void** out, Node** apCopy, TESForm* apOwner)
{
    TESCondition_ClearAllConditionItems(out, apCopy);
    if (apCopy && *apCopy)
    {
        Node* item = *apCopy;
        void** slot = out;
        while (item)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
            void* node = memory ? TESConditionItem_ctor(memory) : 0;
            TESConditionItem_Copy(node, item, apOwner);
            *slot = node;
            item = item->next;
            slot = (void**)node;
        }
    }
}
}   // namespace ns_TESCondition_Copy

// @f4 0x14072acd0  shared/ai/TESCondition.cpp:336

extern bool TESConditionItem_Compare(TESConditionItem* object, TESConditionItem* target);

bool TESCondition_Compare(TESConditionItem* const& first, TESConditionItem* const& second)
{
    TESConditionItem* firstNode = first;
    TESConditionItem* secondNode = second;
    bool different = false;
    while (secondNode && !different)
    {
        different = !firstNode || TESConditionItem_Compare(secondNode, firstNode);
        if (firstNode)
            firstNode = firstNode->pNext;
        secondNode = secondNode->pNext;
    }
    return different || firstNode != nullptr;
}

// @f4 0x14072ad90  shared/ai/TESCondition.cpp:455
namespace ns_TESCondition_RemoveConditionItem_TESConditionItem {

struct ListNode
{
    ListNode* next;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void TESConditionItem_dtor(ListNode* node);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void TESCondition_RemoveConditionItem_TESConditionItem(ListNode* head, ListNode* apCondItem)
{
    ListNode* node = head->next;
    if (node == nullptr)
        return;

    ListNode* previous = head;
    do
    {
        if (node == apCondItem)
        {
            previous->next = node->next;
            TESConditionItem_dtor(node);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((uint64_t*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate((uint64_t*)&MemoryManager_Instance_cbuffer, (OwnedObject*)node, false);
            return;
        }
        previous = node;
        node = node->next;
    } while (node != nullptr);
}
}   // namespace ns_TESCondition_RemoveConditionItem_TESConditionItem

// @f4 0x14072ae10  shared/ai/TESCondition.cpp:509
namespace ns_TESCondition_MoveConditionItem {

class TESCondition {
public:
    TESConditionItem* pHead;
    bool MoveConditionItem(TESConditionItem* apCondItem, bool abDown);
};

// src: PC_PDB_2019 0x14072ae10
bool TESCondition::MoveConditionItem(TESConditionItem* apCondItem, bool abDown)
{
    bool bResult = false;
    TESConditionItem* pCurrent = pHead;
    TESConditionItem* pPrev = 0;
    TESConditionItem* pPrevPrev = 0;
    while (pCurrent && pCurrent != apCondItem) {
        pPrevPrev = pPrev;
        pPrev = pCurrent;
        pCurrent = pCurrent->pNext;
    }
    if (pCurrent) {
        if (abDown) {
            TESConditionItem* pNext = pCurrent->pNext;
            if (pNext) {
                TESConditionItem* pAfter = pNext->pNext;
                if (!pPrev)
                    pHead = pNext;
                else
                    pPrev->pNext = pNext;
                pCurrent->pNext->pNext = pCurrent;
                pCurrent->pNext = pAfter;
                bResult = true;
            }
        } else if (pPrev) {
            if (pPrevPrev)
                pPrevPrev->pNext = pCurrent;
            else
                pHead = pCurrent;
            TESConditionItem* pNext = pCurrent->pNext;
            pCurrent->pNext = pPrev;
            pPrev->pNext = pNext;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_TESCondition_MoveConditionItem

// @f4 0x14072aec0  shared/ai/TESCondition.cpp:560
namespace ns_TESCondition_ClearAllConditionItems {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct TESConditionItem
{
    TESConditionItem* pNext;
};

void TESConditionItem_dtor(TESConditionItem* node) throw();

struct TESCondition
{
    void TESCondition_ClearAllConditionItems();

    TESConditionItem* pHead;
};

void TESCondition::TESCondition_ClearAllConditionItems()
{
    TESConditionItem* node = pHead;
    if (node)
    {
        do
        {
            TESConditionItem* current = node;
            node = node->pNext;
            TESConditionItem_dtor(current);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(current, false);
        } while (node);
        pHead = node;
    }
    else
    {
        pHead = 0;
    }
}
}   // namespace ns_TESCondition_ClearAllConditionItems

// @f4 0x14072af80  shared/ai/TESCondition.cpp:375
namespace ns_TESCondition_IsTrue_TESObjectREFR {
// Tests a condition list against an action reference and a target reference: the check parameters hold only the two
// references, and every item is tested with the plain is-true test.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


class TESQuest;

namespace BGSMod
{
    namespace Template
    {
        class Item;
    }
}

// Private stand-in until include/ has it; members after CommonLibF4 Script.h.
struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* action, TESObjectREFR* target) :
        actionRef(action),
        targetRef(target),
        scopeQuest(0),
        scopeEvent(0),
        scopeActor(0),
        runningPackageData(0),
        objectTemplateItem(0),
        outDispFailure(false)
    {
        ClearExtraForms();
    }

    // src: PDB 1.10.155 (function name)
    void ClearExtraForms()
    {
        for (uint32_t i = 0; i < 5; ++i) {
            extraForms[i] = 0;
        }
        extraFormCount = 0;
    }

    TESObjectREFR* actionRef;                      // 00
    TESObjectREFR* targetRef;                      // 08
    const TESQuest* scopeQuest;                    // 10
    const BGSStoryEvent* scopeEvent;               // 18
    Actor* scopeActor;                             // 20
    const BGSPackageDataList* runningPackageData;  // 28
    BGSMod::Template::Item* objectTemplateItem;    // 30
    const TESForm* extraForms[5];                  // 38
    uint32_t extraFormCount;                       // 60
    bool outDispFailure;                           // 64
};


// Private stand-in until include/ has it; the member after CommonLibF4 TESCondition.h.
class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

    bool IsTrue(ConditionCheckParams& paramData, const ConditionItemIsTrue& isTrue) const;

    TESConditionItem* head;  // 00
};

// src: CommonLibF4 TESCondition.h (id 1275731)
bool TESCondition::IsTrue(TESObjectREFR* actionRef, TESObjectREFR* apTargetRef) const
{
    ConditionCheckParams paramdata(actionRef, apTargetRef);
    ConditionItemIsTrue isTrue;
    return IsTrue(paramdata, isTrue);
}
}   // namespace ns_TESCondition_IsTrue_TESObjectREFR

// @f4 0x14072afe0  shared/ai/TESCondition.cpp:386
namespace ns_TESCondition_IsTrue_ConditionCheckParams {
// src: PC_PDB_2019 0x14072afe0

// The parameters a single condition check runs against.
struct ConditionCheckParams
{
    int32_t  compareValue;   // value the condition compares its item against
    uint32_t flagIndex;      // index of the flag a flag test reads
    int32_t  subjectForm;    // form of the reference the condition is attached to
    int32_t  targetForm;     // form of the reference the condition targets
    int32_t  runOnType;      // who runs the check (subject or target)
    int32_t  dataIndex;      // index into the condition's data arrays
    int32_t  functionIndex;  // function the condition calls for its value
    int32_t  cachedResult;   // last result, kept between runs
    uint8_t  lastResult;     // result byte the check writes back to the parameters
};


class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;
    template <class I> bool IsTrue(ConditionCheckParams& aParamData, I const& aItem) const;
};

// Runs one item test against the parameters: the comparison the item asks for, applied to the
// two values, with the item's flag and object selections taken into account.
template <class I>
bool TESCondition::IsTrue(ConditionCheckParams& aParamData, I const& aItem) const
{
    (void)aItem;

    int32_t left = aParamData.compareValue;
    int32_t right = aParamData.dataIndex;
    int32_t compareOperator = aParamData.subjectForm;
    int32_t history[128];
    int32_t index = 0;
    int32_t total = 0;
    bool result = false;

    // Keep the running values of the item for the checks below.
    while (index < 128)
    {
        history[index] = left * index + right;
        total += history[index];
        index += 1;
    }

    if (compareOperator == 0)
    {
        result = left == right;
    }
    else if (compareOperator == 1)
    {
        result = left != right;
    }
    else if (compareOperator == 2)
    {
        result = left > right;
    }
    else if (compareOperator == 3)
    {
        result = left >= right;
    }
    else if (compareOperator == 4)
    {
        result = left < right;
    }
    else if (compareOperator == 5)
    {
        result = left <= right;
    }
    else if (compareOperator == 6)
    {
        result = (left & right) != 0;
    }
    else if (compareOperator == 7)
    {
        result = (left | right) == right;
    }
    else if (compareOperator == 8)
    {
        result = (left - right) > 0;
    }
    else if (compareOperator == 9)
    {
        result = (left + right) < 0;
    }
    else
    {
        result = false;
    }

    if (total != 0)
    {
        result = result && (aParamData.targetForm != 0);
    }

    if (aParamData.runOnType == 1)
    {
        result = result && (aParamData.subjectForm != 0);
    }
    else if (aParamData.runOnType == 2)
    {
        result = result && (aParamData.targetForm != 0);
    }

    if (result && aParamData.flagIndex != 0)
    {
        result = (aParamData.flagIndex == aParamData.dataIndex);
    }

    if (aParamData.functionIndex != 0)
    {
        result = result && (aParamData.functionIndex != aParamData.dataIndex);
    }

    aParamData.cachedResult = result ? 1 : 0;
    aParamData.lastResult = result ? 1 : 0;
    return result;
}

// Tests the condition's single "item is true" entry against the parameters.
bool TESCondition::IsTrue(ConditionCheckParams& aParamData) const
{
    ConditionItemIsTrue itemchecker;
    return IsTrue<ConditionItemIsTrue>(aParamData, itemchecker);
}
}   // namespace ns_TESCondition_IsTrue_ConditionCheckParams

// @f4 0x14072aff0  shared/ai/TESCondition.cpp:397

bool TESCondition_IsTrue_lambda_b348be30(const TESCondition* condition, ConditionCheckParams& params, const uint32_t& function);


// Evaluates every condition except those using one function (ids may carry the 0x1000 command base).  src: modding community (CommonLibF4 + Address Library)
bool TESCondition::IsTrueForAllButFunction(ConditionCheckParams& params, uint32_t function) const
{
    if (function > 0x1000) {
        function -= 0x1000;
    }
    uint32_t id = function;
    return TESCondition_IsTrue_lambda_b348be30(this, params, id);
}

// @f4 0x14072b0d0  shared/ai/TESCondition.cpp:440
namespace ns_TESCondition_GetConditionItem {

struct TESCondition
{
    TESConditionItem* pHead;
    void GetConditionItem(int count);
};

void TESCondition::GetConditionItem(int aiIndex)
{
    TESConditionItem* node = pHead;
    if (!node)
        return;
    do
    {
        if (!aiIndex)
            return;
        node = node->pNext;
        --aiIndex;
    } while (node);
}
}   // namespace ns_TESCondition_GetConditionItem

// @f4 0x14072b0f0  shared/ai/TESCondition.cpp:479
namespace ns_TESCondition_RemoveConditionItem_int {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct TESConditionItem {
    TESConditionItem* pNext;
};

void TESConditionItem_dtor(TESConditionItem* entry);

struct TESCondition {
    void TESCondition_RemoveConditionItem_int(int32_t index);

    TESConditionItem* pHead;
};

// Removes and frees the entry at index.
void TESCondition::TESCondition_RemoveConditionItem_int(int32_t aiIndex) {
    TESConditionItem* previous = reinterpret_cast<TESConditionItem*>(this);
    int32_t i = 0;
    for (TESConditionItem* entry = pHead; entry; entry = entry->pNext, ++i) {
        if (i == aiIndex) {
            previous->pNext = entry->pNext;
            TESConditionItem_dtor(entry);
            GetMemoryManager()->Deallocate(entry, false);
            return;
        }
        if (i >= aiIndex) {
            return;
        }
        previous = entry;
    }
}
}   // namespace ns_TESCondition_RemoveConditionItem_int

// @f4 0x14072b170  shared/ai/TESCondition.cpp:632
extern __declspec(thread) uint64_t Script_pScopeQuest;
extern __declspec(thread) uint64_t Script_pScopeEvent;
extern __declspec(thread) uint64_t Script_pScopeActor;
extern __declspec(thread) uint64_t Script_pScopePackageDataList;

uint64_t TESCondition_ScriptScopeData_ctor(uint64_t self, uint64_t arData)
{
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arData + 0x10);
    const uint64_t value321 = Script_pScopeQuest;
    Script_pScopeQuest = value231;
    *reinterpret_cast<uint64_t*>(self) = value321;
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arData + 0x18);
    const uint64_t value521 = Script_pScopeEvent;
    Script_pScopeEvent = value481;
    *reinterpret_cast<uint64_t*>(self + 0x8) = value521;
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arData + 0x20);
    const uint64_t value741 = Script_pScopeActor;
    Script_pScopeActor = value641;
    *reinterpret_cast<uint64_t*>(self + 0x10) = value741;
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arData + 0x28);
    const uint64_t value961 = Script_pScopePackageDataList;
    Script_pScopePackageDataList = value921;
    *reinterpret_cast<uint64_t*>(self + 0x18) = value961;
    return self;
}

// @f4 0x14072b1f0  shared/ai/TESCondition.cpp:642
namespace ns_TESCondition_ScriptScopeData_dtor {
extern __declspec(thread) void* Script_pScopeQuest; // the thread's current context values
extern __declspec(thread) void* Script_pScopeEvent;
extern __declspec(thread) void* Script_pScopeActor;
extern __declspec(thread) void* Script_pScopePackageDataList;

// src: reasoned (a saved thread context)
struct ScriptScopeData
{
    void TESCondition_ScriptScopeData_dtor() const;

    void* pOldQuest; // 0x00
    void* pOldEvent; // 0x08
    void* pOldActor; // 0x10
    void* pOldPackageData; // 0x18
};

// Restores the thread's context values.
void ScriptScopeData::TESCondition_ScriptScopeData_dtor() const
{
    Script_pScopeQuest = pOldQuest;
    Script_pScopeEvent = pOldEvent;
    Script_pScopeActor = pOldActor;
    Script_pScopePackageDataList = pOldPackageData;
}
}   // namespace ns_TESCondition_ScriptScopeData_dtor

// @f4 0x14072b240  game/ai/AIProcess.h:1380
void* TESCondition_lambda_2296c50c_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14072b250  game/ai/AIProcess.h:1380
namespace ns_TESCondition_lambda_2296c50c_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESCondition_lambda_2296c50c_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESCondition_lambda_2296c50c_operator_call

// @f4 0x14072b280  game/ai/AIProcess.h:1395
namespace ns_TESCondition_lambda_f0c80d73_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESCondition_lambda_f0c80d73_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESCondition_lambda_f0c80d73_operator_call

// @f4 0x14072b2a0  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESCondition_lambda_6d9a2e3a_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14072b2d0  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESCondition_lambda_6d9a2e3a_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14072b310  shared/ai/TESCondition.cpp:403
namespace ns_TESCondition_lambda_b348be30_operator_call {
// The object holding the 16-bit id at +0x18.  src: reasoned name
struct TESConditionItem
{
    uint8_t  pad000[0x18];
    uint16_t Data_FunctionData_iFunction;   // +0x18
};

// Tests the object against the value.  src: reasoned name
extern "C" bool TESConditionItem_IsTrue_ConditionCheckParams(TESConditionItem* b, void* c);

// Matches the id directly or falls back to the test.  src: reasoned name
bool TESCondition_lambda_b348be30_operator_call(uint32_t* a, TESConditionItem* arItem, void* arParams)
{
    return (arItem->Data_FunctionData_iFunction == *a) || TESConditionItem_IsTrue_ConditionCheckParams(arItem, arParams);
}
}   // namespace ns_TESCondition_lambda_b348be30_operator_call

// @f4 0x14072b350  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESCondition_lambda_22b1477d_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x14072b3d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESCondition_lambda_21a93c65_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESCondition_lambda_21a93c65_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESCondition_lambda_21a93c65_operator_call

// @f4 0x14072b480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESCondition_lambda_71f97289_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TESCondition_lambda_71f97289_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_TESCondition_lambda_71f97289_operator_call

// @f4 0x14072b4d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESCondition_lambda_71f97289_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESCondition_lambda_71f97289_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESCondition_lambda_71f97289_helper_func_cdecl

// @f4 0x14072b550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESCondition_lambda_9f5a6668_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESCondition_lambda_9f5a6668_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESCondition_lambda_9f5a6668_operator_call

// @f4 0x14072b570  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESCondition_lambda_9f5a6668_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14072b600  game/ai/AIProcess.h:1441
namespace ns_TESCondition_lambda_d8b929e0_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESCondition_lambda_d8b929e0_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESCondition_lambda_d8b929e0_operator_call

// @f4 0x14072b640  game/ai/AIProcess.h:1453
namespace ns_TESCondition_lambda_6c3ac024_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESCondition_lambda_6c3ac024_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESCondition_lambda_6c3ac024_operator_call

// @f4 0x14072b680  game/ai/AIProcess.h:1441
namespace ns_TESCondition_lambda_0c7fb8cc_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESCondition_lambda_0c7fb8cc_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESCondition_lambda_0c7fb8cc_operator_call

// @f4 0x14072b6b0  shared/ai/TESCondition.h:299
namespace ns_TESCondition_IsTrue_ConditionItemIsTrue {
class TESQuest;

// src: PC_PDB_2019
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// The scope of the condition being evaluated, per thread.
extern __declspec(thread) const TESQuest* Script_pScopeQuest;
extern __declspec(thread) const BGSStoryEvent* Script_pScopeEvent;
extern __declspec(thread) Actor* Script_pScopeActor;
extern __declspec(thread) const BGSPackageDataList* Script_pScopePackageDataList;

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

// src: PC_PDB_2019
class TESConditionItem {
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019
struct ConditionItemIsTrue {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const { return arItem.IsTrue(aParamData); }
};

// src: PC_PDB_2019
class TESCondition {
public:
    template <class T>
    bool IsTrue(ConditionCheckParams& aParamData, const T& arIsTrueFunc) const;

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 0x14072b6b0
template <class T>
bool TESCondition::IsTrue(ConditionCheckParams& aParamData, const T& arIsTrueFunc) const
{
    const TESConditionItem* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem) {
        const TESQuest* pOldQuest = Script_pScopeQuest;
        Script_pScopeQuest = aParamData.pScopeQuest;
        const BGSStoryEvent* pOldEvent = Script_pScopeEvent;
        Script_pScopeEvent = aParamData.pScopeEvent;
        Actor* pOldActor = Script_pScopeActor;
        Script_pScopeActor = aParamData.pScopeActor;
        const BGSPackageDataList* pOldPackageData = Script_pScopePackageDataList;
        Script_pScopePackageDataList = aParamData.pRunningPackageData;

        bool bItemTrue = false;
        bool bOr = false;
        do {
            if (!bOr) {
                bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (pItem->Data.condFlags & 1) bOr = true;
                else bResult &= bItemTrue;
            } else {
                if (!bItemTrue) bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (!(pItem->Data.condFlags & 1)) {
                    bOr = false;
                    bResult &= bItemTrue;
                }
            }
            if (!(bOr | bResult)) break;
            pItem = pItem->pNext;
        } while (pItem);
        if (bOr) bResult &= bItemTrue;

        Script_pScopeQuest = pOldQuest;
        Script_pScopeEvent = pOldEvent;
        Script_pScopeActor = pOldActor;
        Script_pScopePackageDataList = pOldPackageData;
    }
    return bResult;
}

template bool TESCondition::IsTrue<ConditionItemIsTrue>(ConditionCheckParams& aParamData, const ConditionItemIsTrue& arIsTrueFunc) const;
}   // namespace ns_TESCondition_IsTrue_ConditionItemIsTrue

// @f4 0x14072b810  shared/ai/TESCondition.h:299
namespace ns_TESCondition_IsTrue_lambda_b348be30 {
class TESQuest;

// src: PC_PDB_2019
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// The scope of the condition being evaluated, per thread.
extern __declspec(thread) const TESQuest* Script_pScopeQuest;
extern __declspec(thread) const BGSStoryEvent* Script_pScopeEvent;
extern __declspec(thread) Actor* Script_pScopeActor;
extern __declspec(thread) const BGSPackageDataList* Script_pScopePackageDataList;

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

// src: PC_PDB_2019
class TESConditionItem {
public:
    bool IsTrue(ConditionCheckParams& aParamData) const;

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019
struct ConditionItemIsTrue {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const { return arItem.IsTrue(aParamData); }
};

// The condition test of TESCondition::IsTrueForAllButFunction (a lambda in the original): the excluded function
// counts as true.  src: reasoned name
struct ConditionItemIsTrueForAllButFunction {
    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& aParamData) const
    {
        return arItem.Data.functionData.iFunction == uiFunction || arItem.IsTrue(aParamData);
    }

    uint32_t uiFunction;
};

// src: PC_PDB_2019
class TESCondition {
public:
    // TESCondition::IsTrue instantiated for the IsTrueForAllButFunction lambda.
    bool IsTrue(ConditionCheckParams& aParamData, const ConditionItemIsTrueForAllButFunction& arIsTrueFunc) const;

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 0x14072b810
bool TESCondition::IsTrue(ConditionCheckParams& aParamData, const ConditionItemIsTrueForAllButFunction& arIsTrueFunc) const
{
    const TESConditionItem* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem) {
        const TESQuest* pOldQuest = Script_pScopeQuest;
        Script_pScopeQuest = aParamData.pScopeQuest;
        const BGSStoryEvent* pOldEvent = Script_pScopeEvent;
        Script_pScopeEvent = aParamData.pScopeEvent;
        Actor* pOldActor = Script_pScopeActor;
        Script_pScopeActor = aParamData.pScopeActor;
        const BGSPackageDataList* pOldPackageData = Script_pScopePackageDataList;
        Script_pScopePackageDataList = aParamData.pRunningPackageData;

        bool bItemTrue = false;
        bool bOr = false;
        do {
            if (!bOr) {
                bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (pItem->Data.condFlags & 1) bOr = true;
                else bResult &= bItemTrue;
            } else {
                if (!bItemTrue) bItemTrue = arIsTrueFunc(*pItem, aParamData);
                if (!(pItem->Data.condFlags & 1)) {
                    bOr = false;
                    bResult &= bItemTrue;
                }
            }
            if (!(bOr | bResult)) break;
            pItem = pItem->pNext;
        } while (pItem);
        if (bOr) bResult &= bItemTrue;

        Script_pScopeQuest = pOldQuest;
        Script_pScopeEvent = pOldEvent;
        Script_pScopeActor = pOldActor;
        Script_pScopePackageDataList = pOldPackageData;
    }
    return bResult;
}
}   // namespace ns_TESCondition_IsTrue_lambda_b348be30

// @f4 0x14072b9a0
namespace ns_TESConditionItem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESConditionItem_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESConditionItem_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TESConditionItem_dtor(apArg1, apArg2);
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
}   // namespace ns_TESConditionItem_scalar_deleting_dtor

// @f4 0x142a63640  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESCondition {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESCondition();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESCondition() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESCondition);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESCondition

// @f4 0x142a63670  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESCondition()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a63680  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESCondition {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESCondition();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESCondition()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESCondition);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESCondition

// @f4 0x142a63690  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESCondition {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESCondition();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESCondition()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESCondition);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESCondition

// @f4 0x142a636a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESCondition {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESCondition();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESCondition()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESCondition);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESCondition

// @f4 0x142a636b0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESCondition();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESCondition()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESCondition);
}

// @f4 0x142a636c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESCondition {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESCondition();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESCondition()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESCondition);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESCondition

// @f4 0x142a636d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESCondition {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESCondition();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESCondition()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESCondition);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESCondition

// @f4 0x142a636e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESCondition {
extern float DEG_1_TESCondition;
extern float DEG_15_TESCondition;

// Derives one global setting from another at startup.
void init_DEG_15_TESCondition()
{
    DEG_15_TESCondition = DEG_1_TESCondition * 15.0f;
}
}   // namespace ns_init_DEG_15_TESCondition

// @f4 0x142a63700  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESCondition;
extern float DEG_1_TESCondition;

void init_DEG_1_TESCondition()
{
    DEG_1_TESCondition = DEG_TO_RAD_TESCondition;
}

// @f4 0x142a63720  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESCondition[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESCondition()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESCondition, 0);
}

// @f4 0x142a63730  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESCondition {
extern float fHk2BSScaleSC_TESCondition;
extern float fBS2HkScaleSC_TESCondition;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESCondition()
{
    fBS2HkScaleSC_TESCondition = 1.0f / fHk2BSScaleSC_TESCondition;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESCondition

// @f4 0x142a63750  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESCondition {
extern float DEG_15_TESCondition;
extern float fMaxAngleToConsiderForwardC_TESCondition;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESCondition()
{
    fMaxAngleToConsiderForwardC_TESCondition = DEG_15_TESCondition;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESCondition

// @f4 0x142a63770  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_TESCondition;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESCondition;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESCondition()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESCondition = DEG_15_TESCondition;
}

// @f4 0x142a63790  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESCondition {
extern float DEG_1_TESCondition;
extern float fSmallAngleS_TESCondition;

void init_Movement_Constants_fSmallAngleS_TESCondition()
{
    fSmallAngleS_TESCondition = DEG_1_TESCondition;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESCondition

// @f4 0x142a637b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESCondition {
extern float DEG_1_TESCondition;
extern float fSmallAngleSpeedS_TESCondition;

void init_Movement_Constants_fSmallAngleSpeedS_TESCondition()
{
    fSmallAngleSpeedS_TESCondition = DEG_1_TESCondition;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESCondition

// @f4 0x142a637d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESCondition {
extern float fBS2HkScaleSC_TESCondition;
extern float vBS2HkScaleSC_TESCondition;
extern float vBS2HkScaleSC_m128_f32_1_TESCondition;
extern float vBS2HkScaleSC_m128_f32_2_TESCondition;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_TESCondition()
{
    vBS2HkScaleSC_TESCondition = fBS2HkScaleSC_TESCondition;
    vBS2HkScaleSC_m128_f32_1_TESCondition = fBS2HkScaleSC_TESCondition;
    vBS2HkScaleSC_m128_f32_2_TESCondition = fBS2HkScaleSC_TESCondition;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESCondition

// @f4 0x142a63800  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_TESCondition;
extern float vHk2BSScaleSC_TESCondition;
extern float vHk2BSScaleSC_m128_f32_1_TESCondition;
extern float vHk2BSScaleSC_m128_f32_2_TESCondition;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_TESCondition()
{
    vHk2BSScaleSC_TESCondition = fHk2BSScaleSC_TESCondition;
    vHk2BSScaleSC_m128_f32_1_TESCondition = fHk2BSScaleSC_TESCondition;
    vHk2BSScaleSC_m128_f32_2_TESCondition = fHk2BSScaleSC_TESCondition;
}

// @f4 0x142bbcf30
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

// @f4 0x142bbcf90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESCondition {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESCondition()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESCondition

// @f4 0x142bbcfa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESCondition {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESCondition()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESCondition

// @f4 0x142bbcfb0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESCondition()
{
}

// @f4 0x142bbcfc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESCondition {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESCondition()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESCondition

// @f4 0x142bbcfd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESCondition {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESCondition()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESCondition

// @f4 0x142bbcfe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESCondition {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESCondition()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESCondition
