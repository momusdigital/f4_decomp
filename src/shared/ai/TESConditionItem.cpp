// Functions of shared/ai/TESConditionItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "SCRIPT_PARAMETER.h"
#include "fields/TESConditionItem.h"
#include "types/FORM.h"
#include "types/SCRIPT_FUNCTION.h"
#include "enums/BSContainer.h"

// @f4 0x14072bac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESConditionItem_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESConditionItem_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESConditionItem_lambda_3917b636_operator_call

// @f4 0x14072bb10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionItem_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionItem_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESConditionItem_lambda_4b841932_operator_call

// @f4 0x14072bb60  shared/ai/TESConditionItem.cpp:143
namespace ns_FUNCTION_DATA_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* ptr, int flags) throw();

struct BSFixedString
{
    ~BSFixedString() throw();
};

struct TESParameters
{
    static unsigned int GetParamCount(const struct FUNCTION_DATA& data) throw();
    static bool GetParamIsString(const struct FUNCTION_DATA& data, unsigned int index) throw();
};

struct FUNCTION_DATA
{
    uint16_t iFunction;
    char pad02[6];
    void* pParam[2];

    ~FUNCTION_DATA() throw();
};

// src: PC_PDB_2019 0x14072bb60
FUNCTION_DATA::~FUNCTION_DATA() throw()
{
    unsigned int count = TESParameters::GetParamCount(*this);
    if (count > 2)
        count = 2;
    unsigned int index = 0;
    if (count != 0) {
        void** param = pParam;
        do {
            if (*param && TESParameters::GetParamIsString(*this, index)) {
                BSFixedString* value = (BSFixedString*)*param;
                if (value) {
                    value->~BSFixedString();
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, value, 0);
                }
                *param = nullptr;
            }
            ++index;
            ++param;
        } while (index < count);
    }
}
}   // namespace ns_FUNCTION_DATA_dtor

// @f4 0x14072bc20  shared/ai/TESConditionItem.cpp:160
namespace ns_CONDITION_ITEM_DATA_Copy {
struct Arg1;
struct CONDITION_ITEM_DATA;

struct FUNCTION_DATA
{
	char data[0x18];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	FUNCTION_DATA k10;
	unsigned char u28;
	unsigned char u29;
};

struct Member10_Object
{
	char data[0x18];
};

struct CONDITION_ITEM_DATA
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned char u28;
	unsigned char u29;
    void Copy(Arg1* apArg1);
};

void TESParameters_Copy(void*, void*);

void CONDITION_ITEM_DATA::Copy(Arg1* arCopyFrom)
{
	u0 = arCopyFrom->u0;
	u8 = arCopyFrom->u8;
	uc = arCopyFrom->uc;
	TESParameters_Copy(&arCopyFrom->k10, &k10);
	u28 = (unsigned char)arCopyFrom->u28;
	unsigned char u292 = arCopyFrom->u29;
	u29 = (unsigned char)u292;
}
}   // namespace ns_CONDITION_ITEM_DATA_Copy

// @f4 0x14072bc70  shared/ai/TESConditionItem.cpp:174
namespace ns_CONDITION_ITEM_DATA_Compare {
struct FUNCTION_DATA
{
    uint32_t function;
    void* argument1;
    void* argument2;
};

class TESGlobal;
struct CONDITION_ITEM_DATA
{
    union { TESGlobal* pGlobal; float fValue; };
    uint32_t hRunOnRef;
    uint32_t uiDataID;
    FUNCTION_DATA FunctionData;
    char iFlags;
    uint8_t eObject;

    bool Compare(const CONDITION_ITEM_DATA& arCompare) const;
};

class TESParameters { public: static bool Compare(const FUNCTION_DATA&, const FUNCTION_DATA&); };

// src: PC_PDB_2019 0x14072bc70
bool CONDITION_ITEM_DATA::Compare(const CONDITION_ITEM_DATA& arCompare) const
{
    bool different = false;
    if (iFlags != arCompare.iFlags ||
        pGlobal != arCompare.pGlobal ||
        eObject != arCompare.eObject ||
        hRunOnRef != arCompare.hRunOnRef ||
        uiDataID != arCompare.uiDataID ||
        TESParameters::Compare(arCompare.FunctionData, FunctionData))
    {
        different = true;
    }
    return different;
}
}   // namespace ns_CONDITION_ITEM_DATA_Compare

// @f4 0x14072bcd0  shared/ai/TESConditionItem.cpp:191
namespace ns_CONDITION_ITEM_DATA_GetLinkedKeyword {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

// src: reasoned name
struct BGSKeyword
{
    uint8_t m_auGap00[0x1a];
    uint8_t cFormType;  // 0x1a
};

// src: reasoned name
struct CONDITION_ITEM_DATA
{
    uint8_t  m_auGap00[0xc];
    uint32_t m_uField0c;  // 0x0c
    uint8_t  m_auGap10[0x19];
    uint8_t  m_byte29;    // 0x29
    BGSKeyword* GetLinkedKeyword();
};

// src: reasoned name
BGSKeyword* CONDITION_ITEM_DATA::GetLinkedKeyword()
{
    BGSKeyword* result = NULL;
    if (m_byte29 == 4)
    {
        BGSKeyword* candidate = (BGSKeyword*)TESForm_GetFormByNumericID(m_uField0c);
        if (candidate && candidate->cFormType == 4)
            result = candidate;
    }
    return result;
}
}   // namespace ns_CONDITION_ITEM_DATA_GetLinkedKeyword

// @f4 0x14072bd10  shared/ai/TESConditionItem.cpp:206
void TESConditionItem_SetDefaultDataForFunction(uint64_t, uint64_t, uint64_t);

uint64_t * TESConditionItem_ctor(uint64_t *self)

{
  *self = 0;
  self[1] = 0;
  *(uint32_t *)(self + 2) = 0;
  ((fields::TESConditionItem *)self)->Data_uiDataID = 0xffffffff;
  *(uint16_t *)(self + 3) = 0;
  self[4] = 0;
  self[5] = 0;
  *(uint16_t *)(self + 6) = 0;
  TESConditionItem_SetDefaultDataForFunction((uint64_t)(self),(uint64_t)(0x1048),(uint64_t)(0));
  return self;
}

// @f4 0x14072bd60  shared/ai/TESConditionItem.cpp:212
namespace ns_TESConditionItem_dtor {
struct TESConditionItem;

struct TESConditionItem
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUNCTION_DATA_dtor(void*);

void TESConditionItem_dtor(TESConditionItem* apArg1)
{
    FUNCTION_DATA_dtor(&apArg1->m18);
}
}   // namespace ns_TESConditionItem_dtor

// @f4 0x14072bd70  shared/ai/TESConditionItem.cpp:1170
namespace ns_TESConditionItem_Load {

// The chunk ids this function reads.  src: chunk names in the plugin format
enum CHUNK_ID {
    CHUNK_CTDA = 0x41445443,
    CHUNK_CIS1 = 0x31534943,
    CHUNK_CIS2 = 0x32534943
};

// src: PC_PDB_2019 (field names and offsets)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    char pad000[0x29c];
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};



// The condition function table (indexed by function id).
extern SCRIPT_FUNCTION scriptFunctions_2[];

class ActorValueInfo {
public:
    char pad00[0x14];
    uint32_t formID;
};

class ActorValue {
public:
    static const ActorValueInfo* RemapActorValueIndex(int aiIndex);
};

// src: modding community
struct FUNCTION_DATA {
    uint16_t function;
    void* pParam[2];
};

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

class TESParameters {
public:
    static bool GetParamIsString(const FUNCTION_DATA& arData, uint32_t auiIndex);
    static void SetParameter(FUNCTION_DATA& arData, uint32_t auiIndex, void* apValue);
};

// The CTDA chunk as stored in the file.  src: reasoned name
struct CONDITION_ITEM_SAVE_DATA {
    // src: reasoned name
    struct FunctionData {
        FunctionData() : function(0) { param[0] = 0; param[1] = 0; }
        uint16_t function;
        uint32_t param[2];
    };
    // src: reasoned name
    struct RefHandle {
        RefHandle() : handle(0) {}
        uint32_t handle;
    };

    uint8_t condFlags;
    float fComparisonValue;
    FunctionData functionData;
    uint8_t object;
    RefHandle runOnRef;
    uint32_t dataID;
};

class TESConditionItem {
public:
    void Load(TESFile* apFile);

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019 0x14072bd70
void TESConditionItem::Load(TESFile* apFile)
{
    if (!apFile) return;
    if (apFile->GetTESChunk() != CHUNK_CTDA) return;

    CONDITION_ITEM_SAVE_DATA saveData;
    apFile->GetChunkData(&saveData, sizeof(saveData));
    Data.functionData.function = saveData.functionData.function;
    Data.functionData.pParam[0] = (void*)(uintptr_t)saveData.functionData.param[0];
    Data.functionData.pParam[1] = (void*)(uintptr_t)saveData.functionData.param[1];
    Data.object = saveData.object;
    Data.fComparisonValue = saveData.fComparisonValue;
    Data.condFlags = saveData.condFlags;
    Data.runOnRef = saveData.runOnRef.handle;
    Data.dataID = saveData.dataID;

    if (apFile->m_currentform.sFormVersion < 0x4e) {
        const SCRIPT_PARAMETER* pParams = scriptFunctions_2[Data.functionData.function].pParameters;
        if (pParams && pParams[0].eParamType == 5) {
            const ActorValueInfo* pInfo = ActorValue::RemapActorValueIndex((int)(uintptr_t)Data.functionData.pParam[0]);
            Data.functionData.pParam[0] = (void*)(uintptr_t)(pInfo ? pInfo->formID : 0);
        }
    }

    if (TESParameters::GetParamIsString(Data.functionData, 0)) {
        Data.functionData.pParam[0] = 0;
        if (apFile->NextChunk() && apFile->GetTESChunk() == CHUNK_CIS1 && apFile->m_actualChunkSize) {
            char pstring[0x104];
            apFile->GetChunkData(pstring, sizeof(pstring));
            TESParameters::SetParameter(Data.functionData, 0, pstring);
        }
    }
    if (TESParameters::GetParamIsString(Data.functionData, 1)) {
        Data.functionData.pParam[1] = 0;
        if (apFile->NextChunk() && apFile->GetTESChunk() == CHUNK_CIS2 && apFile->m_actualChunkSize > 1) {
            char pstring[0x104];
            apFile->GetChunkData(pstring, sizeof(pstring));
            TESParameters::SetParameter(Data.functionData, 1, pstring);
        }
    }
}
}   // namespace ns_TESConditionItem_Load

// @f4 0x14072bf40  shared/ai/TESConditionItem.cpp:1241
namespace ns_TESConditionItem_InitItem {
class BF40Loader;

// A reference handle.
struct BF40Handle {
    uint32_t value;   // 00

    BF40Handle() {}
    explicit BF40Handle(uint32_t value) : value(value) {}
    BF40Handle(const BF40Handle& other) : value(other.value) {}

    BF40Handle& operator=(const BF40Handle& other)
    {
        value = other.value;
        return *this;
    }
};

// A form as this fixup reads it: its type at +0x1A; slot 51 (vtable offset 0x198) gives its reference.
class TESGlobal {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk50();
    virtual void* GetReference();  // 51

    char unk08[0x12];        // 08
    uint8_t cFormType;        // 1A
};

// The data fixed up after loading.
struct TESConditionItem {
    char unk00[0x08];        // 00
    TESGlobal* form;          // 08 (a form id until fixed up)
    BF40Handle target;       // 10 (a form id, then a handle)
    uint32_t extraID;        // 14
    char unk18[0x18];        // 18
    int8_t flags;            // 30 (bit 1, bit 2: has a form, bit 3)
    uint8_t kind;            // 31
    void InitItem(BF40Loader* loader);
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the invalid handle

void TESParameters_InitItem(BF40Loader* loader, void* part, uint32_t mode);   // fixes up the part at +0x18
void* TESForm_GetFile(BF40Loader* loader, int32_t unk);                 // the loader's id map
void TESForm_AddCompileIndex(uint32_t* formID, void* map);                      // remaps a form id
TESGlobal* TESForm_GetFormByNumericID(uint32_t formID);                             // looks a form up
// A reference handle.
struct T93F0Handle {
    uint32_t value;   // 00
};

T93F0Handle* TESObjectREFR_GetHandle(void* reference, T93F0Handle* handle);                 // a reference's handle

inline bool BF40Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (fixes up loaded data; the real name is not known yet).
// After loading: fixes up the part at +0x18, turns the target id into a handle (invalid when it does not name a
// reference), remaps the extra id for kind 4 and resolves the form id (kept only for type 0x0B forms).
void TESConditionItem::InitItem(BF40Loader* apOwner)
{
    uint32_t mode = 0;
    if (BF40Bit(flags, 1)) {
        mode = 1;
    } else if (BF40Bit(flags, 3)) {
        mode = 2;
    }
    TESParameters_InitItem(apOwner, unk18, mode);
    uint32_t itempint = target.value;
    if (itempint) {
        TESForm_AddCompileIndex(&itempint, TESForm_GetFile(apOwner, -1));
        TESGlobal* form = TESForm_GetFormByNumericID(itempint);
        void* reference;
        BF40Handle found;
        const BF40Handle handle = form && (reference = form->GetReference()) != NULL
                                      ? *reinterpret_cast<BF40Handle*>(
                                            TESObjectREFR_GetHandle(reference, reinterpret_cast<T93F0Handle*>(&found)))
                                      : BF40Handle(BSUntypedPointerHandle_21_5_hNull);
        target = handle;
    }
    if (kind == 4 && extraID - 1 <= 0xFFFFFFFD) {
        TESForm_AddCompileIndex(&extraID, TESForm_GetFile(apOwner, -1));
    }
    if (BF40Bit(flags, 2) && this->form) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(this->form));
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(apOwner, -1));
        TESGlobal* form = TESForm_GetFormByNumericID(formID);
        this->form = form && form->cFormType == 0x0B ? form : NULL;
    }
}
}   // namespace ns_TESConditionItem_InitItem

// @f4 0x14072c080  shared/ai/TESConditionItem.cpp:440
namespace ns_TESConditionItem_Copy {
extern "C" void TESParameters_Copy(const void* source, void* dest);

// A copyable record with a small payload and a sub-object in the middle.
// src: reasoned name
struct TESConditionItem
{
    uint8_t m_auGap00[8];        // 0x00
    void* m_pField08;            // 0x08
    uint32_t m_uiField10;        // 0x10
    uint32_t m_uiField14;        // 0x14
    uint8_t m_auField18[0x18];   // 0x18
    uint8_t m_ucField30;         // 0x30
    uint8_t m_ucField31;         // 0x31
};

// src: reasoned name — copies the payload and then the sub-object at 0x18.
void CopyRecord(TESConditionItem* self, const TESConditionItem* apCopy)
{
    self->m_pField08 = apCopy->m_pField08;
    self->m_uiField10 = apCopy->m_uiField10;
    self->m_uiField14 = apCopy->m_uiField14;
    TESParameters_Copy(apCopy->m_auField18, self->m_auField18);
    self->m_ucField30 = apCopy->m_ucField30;
    self->m_ucField31 = apCopy->m_ucField31;
}
}   // namespace ns_TESConditionItem_Copy

// @f4 0x14072c0d0  shared/ai/TESConditionItem.cpp:480
namespace ns_TESConditionItem_Compare {
struct Arg1;
struct TESConditionItem;

struct FUNCTION_DATA
{
	char data[0x18];
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	FUNCTION_DATA k18;
	unsigned char u30;
	unsigned char u31;
};

struct Member18_Object
{
	char data[0x18];
};

struct TESConditionItem
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	Member18_Object k18;
	unsigned char u30;
	unsigned char u31;
    unsigned char Compare(Arg1* apArg1);
};

unsigned char TESParameters_Compare(void*, void*, Arg1*);

unsigned char TESConditionItem::Compare(Arg1* apCompare)
{
	if (apCompare)
	{
	if (u30 == (unsigned char)apCompare->u30)
	{
	if (u8 == apCompare->u8)
	{
	if (u31 == (unsigned char)apCompare->u31)
	{
	if (u10 == apCompare->u10)
	{
	if (u14 == apCompare->u14)
	{
	unsigned char compare = TESParameters_Compare(&apCompare->k18, &k18, apCompare);
	if (!(unsigned char)compare)
	{
	return (unsigned char)compare;
	}
	}
	}
	}
	}
	}
	}
	return 1;
}
}   // namespace ns_TESConditionItem_Compare

// @f4 0x14072c140  shared/ai/TESConditionItem.cpp:225
namespace ns_TESConditionItem_SetDefaultDataForFunction {
enum ScriptFunction {
    FunctionBase = 0x1000,
    LastFunction = 0x1331,
    FUNCTION_GET_DISTANCE = 0x1001,
    FUNCTION_GET_STAGE = 0x103a,
    FUNCTION_GET_STAGE_DONE = 0x103b,
    FUNCTION_IS_RAINING = 0x103e,
    FUNCTION_GET_IS_CREATURE = 0x1040,
    FUNCTION_GET_IN_CELL = 0x1043,
    FUNCTION_GET_IS_CLASS = 0x1044,
    FUNCTION_GET_IS_RACE = 0x1045,
    FUNCTION_GET_IS_SEX = 0x1046,
    FUNCTION_GET_IN_FACTION = 0x1047,
    FUNCTION_GET_IS_ID = 0x1048,
    FUNCTION_GET_ALERT = 0x105b,
    FUNCTION_IS_TORCH_OUT = 0x1066,
    FUNCTION_IS_SHIELD_OUT = 0x1067,
    FUNCTION_IS_FACING_UP = 0x106a,
    FUNCTION_GET_KNOCKED_STATE = 0x106b,
    FUNCTION_IS_WAITING = 0x106f,
    FUNCTION_IS_IDLE_PLAYING = 0x1070,
    FUNCTION_GET_IS_USED_ITEM_TYPE = 0x10f7,
    FUNCTION_GET_SCENE_ACTIVE = 0x10f8,
    FUNCTION_IS_WEAPON_OUT = 0x1107,
    FUNCTION_GET_IN_WORLDSPACE = 0x1136,
    FUNCTION_IS_FURN_ENTRYTYPE = 0x11b7,
    FUNCTION_IS_SCENE_ACTION_COMPLETE = 0x1226,
    FUNCTION_IS_FURN_EXITTYPE = 0x127d,
};

struct FunctionData {
    unsigned short function;
    void* parameters[2];
};
struct ConditionItemData {
    union { void* global; float value; };
    unsigned runOnRef, dataID;
    FunctionData functionData;
    signed char flags;
    unsigned char object;

    bool UsesGlobal() const { return ((unsigned(flags) >> 2) & 1) != 0; }
    void SetComparison(unsigned mode, float number) {
        flags = static_cast<signed char>((flags & 31) | (mode << 5));
        if (!UsesGlobal()) value = number;
    }
};
class TESConditionItem {
public:
    TESConditionItem* next;
    ConditionItemData data;
    void SetFunction(int command);
};

// src: reasoned from the script command range and condition-item layout
void TESConditionItem::SetFunction(int aiFunc) {
    int index = aiFunc;
    if (aiFunc >= FunctionBase && aiFunc <= LastFunction)
        index = aiFunc - FunctionBase;
    else if (aiFunc >= 0 && aiFunc <= LastFunction - FunctionBase)
        aiFunc += FunctionBase;
    if (index < 0 || index > LastFunction - FunctionBase) return;
    memset(&data.functionData, 0, sizeof(data.functionData));
    data.functionData.function = static_cast<unsigned short>(index);
    switch (aiFunc) {
    case FUNCTION_GET_DISTANCE:
        data.SetComparison(4, 100.0f);
        break;
    case FUNCTION_GET_KNOCKED_STATE:
        data.SetComparison(1, 0.0f);
        break;
    case FUNCTION_GET_IS_USED_ITEM_TYPE:
        data.functionData.parameters[0] = reinterpret_cast<void*>(43);
        data.SetComparison(0, 1.0f);
        break;
    case FUNCTION_IS_FURN_ENTRYTYPE:
    case FUNCTION_IS_FURN_EXITTYPE:
        data.functionData.parameters[0] = reinterpret_cast<void*>(1);
        data.SetComparison(0, 1.0f);
        break;
    case FUNCTION_GET_STAGE:
    case FUNCTION_GET_STAGE_DONE:
    case FUNCTION_IS_RAINING:
    case FUNCTION_GET_IS_CREATURE:
    case FUNCTION_GET_IN_CELL:
    case FUNCTION_GET_IS_CLASS:
    case FUNCTION_GET_IS_RACE:
    case FUNCTION_GET_IS_SEX:
    case FUNCTION_GET_IN_FACTION:
    case FUNCTION_GET_IS_ID:
    case FUNCTION_GET_ALERT:
    case FUNCTION_IS_TORCH_OUT:
    case FUNCTION_IS_SHIELD_OUT:
    case FUNCTION_IS_FACING_UP:
    case FUNCTION_IS_WAITING:
    case FUNCTION_IS_IDLE_PLAYING:
    case FUNCTION_GET_SCENE_ACTIVE:
    case FUNCTION_IS_WEAPON_OUT:
    case FUNCTION_GET_IN_WORLDSPACE:
    case FUNCTION_IS_SCENE_ACTION_COMPLETE:
        data.SetComparison(0, 1.0f);
        break;
    }
}
}   // namespace ns_TESConditionItem_SetDefaultDataForFunction

// @f4 0x14072c360  shared/ai/TESConditionItem.cpp:331
namespace ns_TESConditionItem_SetHasAliasParams {
struct TESConditionItem
{
    char pad000[0x20];
    void* volatile m_p20;  // 0x20
    void* volatile m_p28;  // 0x28
    char Data_iFlags;            // 0x30
    void SetHasAliasParams(bool abVal);
};

void TESConditionItem::SetHasAliasParams(bool abVal)
{
    int flags = Data_iFlags;
    unsigned char bit = (unsigned char)(((unsigned int)flags >> 1) & 1);
    if (abVal == bit)
        return;

    if (abVal)
    {
        flags |= 2;
        Data_iFlags = (char)flags;
        m_p20 = NULL;
        m_p28 = NULL;
        return;
    }

    flags &= ~2;
    Data_iFlags = (char)flags;
    m_p20 = NULL;
    m_p28 = NULL;
}
}   // namespace ns_TESConditionItem_SetHasAliasParams

// @f4 0x14072c3b0  shared/ai/TESConditionItem.cpp:347
namespace ns_TESConditionItem_SetHasPackDataParams {
// The owner.  src: reasoned name
struct TESConditionItem
{
    char pad000[0x20];
    void* volatile m_p20;  // 0x20
    void* volatile m_p28;  // 0x28
    char m_b30;   // 0x30
    void SetHasPackDataParams(bool abVal);
};

// Sets or clears the third state bit and resets the two pointers.
// src: reasoned name
void TESConditionItem::SetHasPackDataParams(bool abVal)
{
    int flags = m_b30;
    unsigned char bit = (unsigned char)(((unsigned int)flags >> 3) & 1);
    if (abVal == bit)
        return;

    if (abVal)
    {
        flags |= 8;
        m_b30 = (char)flags;
        m_p20 = NULL;
        m_p28 = NULL;
        return;
    }

    flags &= ~8;
    m_b30 = (char)flags;
    m_p20 = NULL;
    m_p28 = NULL;
}
}   // namespace ns_TESConditionItem_SetHasPackDataParams

// @f4 0x14072c400  shared/ai/TESConditionItem.cpp:363
namespace ns_TESConditionItem_SetValueIsGlobal {
struct TESConditionItem
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x20];
    uint8_t flags;
    void SetValueIsGlobal(bool value);
};

void TESConditionItem::SetValueIsGlobal(bool abIsGlobal)
{
    int8_t flags = this->flags;
    uint8_t bit = (static_cast<uint32_t>(flags) >> 2) & 1;
    if (abIsGlobal != bit)
    {
        if (abIsGlobal != 0)
        {
            flags |= 4;
        }
        else
        {
            flags &= ~4;
        }
        unknown008 = nullptr;
        this->flags = flags;
    }
}
}   // namespace ns_TESConditionItem_SetValueIsGlobal

// @f4 0x14072c440  shared/ai/TESConditionItem.cpp:378
// src: PC_PDB_2019 0x14072c440
struct CONDITION_ITEM_DATA { float comparisonValue; uint8_t pad04[0x2C]; };
class TESConditionItem { public: TESConditionItem* pNext; CONDITION_ITEM_DATA Data; float GetComparisonValue() const; };

float TESConditionItem::GetComparisonValue() const {
    int f = *(signed char*)((char*)this + 0x30);
    unsigned int x = (unsigned int)f >> 2;
    if ((unsigned char)x & 1) {
        const float* value = *(const float**)&Data;
        if (value) return value[12];
        return 0.0f;
    }
    return Data.comparisonValue;
}

// @f4 0x14072c470  shared/ai/TESConditionItem.cpp:395
uint64_t TESConditionItem_GetComparisonValueGlobal(uint64_t self)
{
    const int8_t value1 = *reinterpret_cast<const int8_t*>(self + 0x30);
    if (!((static_cast<uint8_t>((static_cast<uint32_t>(static_cast<int32_t>(value1)) >> 2)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        return value2;
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x14072c490  shared/ai/TESConditionItem.cpp:407
// Reasoned: stores the value at 0x08 unless bit 2 of the signed flag byte at 0x30 is set.
struct TESConditionItem_SetComparisonValueFloat_Object
{
    void TESConditionItem_SetComparisonValueFloat(float value);
    bool IsBit2() const { return (((uint32_t)flags >> 2) & 1) ? true : false; }

    uint64_t unk00;
    float    value; // 0x08
    uint8_t  unk0C[0x24];
    char     flags; // 0x30
};

void TESConditionItem_SetComparisonValueFloat_Object::TESConditionItem_SetComparisonValueFloat(float v)
{
    if (!IsBit2())
        value = v;
}

// @f4 0x14072c4b0  shared/ai/TESConditionItem.cpp:415
// Reasoned: stores the object at 0x08 only while bit 2 of the signed flag byte at 0x30 is set.
struct TESConditionItem_SetComparisonValueGlobal_Object
{
    void TESConditionItem_SetComparisonValueGlobal(void* value);
    bool IsBit2() const { return (((uint32_t)flags >> 2) & 1) ? true : false; }

    uint64_t unk00;
    void*    object; // 0x08
    uint8_t  unk10[0x20];
    char     flags;  // 0x30
};

void TESConditionItem_SetComparisonValueGlobal_Object::TESConditionItem_SetComparisonValueGlobal(void* value)
{
    if (IsBit2())
        object = value;
}

// @f4 0x14072c4d0  shared/ai/TESConditionItem.cpp:423
extern "C" void TESConditionItem_SetComparisonCondition(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0x30;

    uint32_t val = 0;
    uint32_t check = edx;
    if (check > 5)
    {
        check = val;
    }

    uint8_t mask = static_cast<uint8_t>(check & 0x1F);
    uint8_t shifted = static_cast<uint8_t>(mask << 5);

    *target = (*target & 0x1F) | shifted;
}

// @f4 0x14072c4f0  shared/ai/TESConditionItem.cpp:489
struct Localm78;

struct Localm78
{
	char pad00[0x70];
};

void ConditionCheckParams_ctor_TESForm(void*, unsigned __int64, unsigned __int64, unsigned int);
void TESConditionItem_IsTrue_ConditionCheckParams(unsigned __int64, void*);

void TESConditionItem_IsTrue_TESObjectREFR(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm78 kLocalm78;
	ConditionCheckParams_ctor_TESForm(&kLocalm78, auiArg1, auiArg2, 0);
	TESConditionItem_IsTrue_ConditionCheckParams(auiArg0, &kLocalm78);
}

// @f4 0x14072ce00  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESConditionItem_lambda_2ec5af14_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14072ce30  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESConditionItem_lambda_2ec5af14_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14072ce70  game/ai/AIProcess.h:1380
namespace ns_TESConditionItem_lambda_c9095acc_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESConditionItem_lambda_c9095acc_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionItem_lambda_c9095acc_operator_call

// @f4 0x14072cea0  game/ai/AIProcess.h:1395
namespace ns_TESConditionItem_lambda_c4c1d934_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESConditionItem_lambda_c4c1d934_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionItem_lambda_c4c1d934_operator_call

// @f4 0x14072ced0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESConditionItem_lambda_1b9564d4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESConditionItem_lambda_1b9564d4_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESConditionItem_lambda_1b9564d4_operator_call

// @f4 0x14072cf50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESConditionItem_lambda_65324b1f_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESConditionItem_lambda_65324b1f_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESConditionItem_lambda_65324b1f_operator_call

// @f4 0x14072d020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionItem_lambda_8b188edb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionItem_lambda_8b188edb_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESConditionItem_lambda_8b188edb_operator_call

// @f4 0x14072d070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionItem_lambda_8b188edb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionItem_lambda_8b188edb_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESConditionItem_lambda_8b188edb_helper_func_cdecl

// @f4 0x14072d0f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionItem_lambda_52c90465_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESConditionItem_lambda_52c90465_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESConditionItem_lambda_52c90465_operator_call

// @f4 0x14072d110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionItem_lambda_52c90465_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESConditionItem_lambda_52c90465_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESConditionItem_lambda_52c90465_helper_func_cdecl

// @f4 0x14072d180  game/ai/AIProcess.h:1441
namespace ns_TESConditionItem_lambda_7332c77c_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESConditionItem_lambda_7332c77c_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionItem_lambda_7332c77c_operator_call

// @f4 0x14072d1c0  game/ai/AIProcess.h:1453
namespace ns_TESConditionItem_lambda_299c1fb6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESConditionItem_lambda_299c1fb6_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionItem_lambda_299c1fb6_operator_call

// @f4 0x14072d200  game/ai/AIProcess.h:1441
namespace ns_TESConditionItem_lambda_f445f7cf_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESConditionItem_lambda_f445f7cf_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionItem_lambda_f445f7cf_operator_call

// @f4 0x142a63830  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem

// @f4 0x142a63860  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionItem()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a63870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem

// @f4 0x142a63880  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem);
}

// @f4 0x142a63890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem

// @f4 0x142a638a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem

// @f4 0x142a638b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem

// @f4 0x142a638c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem

// @f4 0x142a638d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESConditionItem {
extern float DEG_1_TESConditionItem;
extern float DEG_15_TESConditionItem;

// Derives one global setting from another at startup.
void init_DEG_15_TESConditionItem()
{
    DEG_15_TESConditionItem = DEG_1_TESConditionItem * 15.0f;
}
}   // namespace ns_init_DEG_15_TESConditionItem

// @f4 0x142a638f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESConditionItem {
extern float DEG_TO_RAD_TESConditionItem;
extern float DEG_1_TESConditionItem;

void init_DEG_1_TESConditionItem()
{
    DEG_1_TESConditionItem = DEG_TO_RAD_TESConditionItem;
}
}   // namespace ns_init_DEG_1_TESConditionItem

// @f4 0x142a63910  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESConditionItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESConditionItem, 0);
}

// @f4 0x142a63920  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_TESConditionItem;
extern float fBS2HkScaleSC_TESConditionItem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESConditionItem()
{
    fBS2HkScaleSC_TESConditionItem = 1.0f / fHk2BSScaleSC_TESConditionItem;
}

// @f4 0x142a63940  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionItem {
extern float DEG_15_TESConditionItem;
extern float fMaxAngleToConsiderForwardC_TESConditionItem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionItem()
{
    fMaxAngleToConsiderForwardC_TESConditionItem = DEG_15_TESConditionItem;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionItem

// @f4 0x142a63960  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem {
extern float DEG_15_TESConditionItem;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem = DEG_15_TESConditionItem;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem

// @f4 0x142a63980  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionItem {
extern float DEG_1_TESConditionItem;
extern float fSmallAngleS_TESConditionItem;

void init_Movement_Constants_fSmallAngleS_TESConditionItem()
{
    fSmallAngleS_TESConditionItem = DEG_1_TESConditionItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionItem

// @f4 0x142a639a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESConditionItem {
extern float DEG_1_TESConditionItem;
extern float fSmallAngleSpeedS_TESConditionItem;

void init_Movement_Constants_fSmallAngleSpeedS_TESConditionItem()
{
    fSmallAngleSpeedS_TESConditionItem = DEG_1_TESConditionItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESConditionItem

// @f4 0x142a639c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionItem {
extern float fBS2HkScaleSC_TESConditionItem;
extern float vBS2HkScaleSC_TESConditionItem;
extern float vBS2HkScaleSC_m128_f32_1_TESConditionItem;
extern float vBS2HkScaleSC_m128_f32_2_TESConditionItem;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_TESConditionItem()
{
    vBS2HkScaleSC_TESConditionItem = fBS2HkScaleSC_TESConditionItem;
    vBS2HkScaleSC_m128_f32_1_TESConditionItem = fBS2HkScaleSC_TESConditionItem;
    vBS2HkScaleSC_m128_f32_2_TESConditionItem = fBS2HkScaleSC_TESConditionItem;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionItem

// @f4 0x142a639f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionItem {
extern float fHk2BSScaleSC_TESConditionItem;
extern float vHk2BSScaleSC_TESConditionItem;
extern float vHk2BSScaleSC_m128_f32_1_TESConditionItem;
extern float vHk2BSScaleSC_m128_f32_2_TESConditionItem;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_TESConditionItem()
{
    vHk2BSScaleSC_TESConditionItem = fHk2BSScaleSC_TESConditionItem;
    vHk2BSScaleSC_m128_f32_1_TESConditionItem = fHk2BSScaleSC_TESConditionItem;
    vHk2BSScaleSC_m128_f32_2_TESConditionItem = fHk2BSScaleSC_TESConditionItem;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionItem

// @f4 0x142bbcff0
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

// @f4 0x142bbd050
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem()
{
}

// @f4 0x142bbd060
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem

// @f4 0x142bbd070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem

// @f4 0x142bbd080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem

// @f4 0x142bbd090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem

// @f4 0x142bbd0a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem
