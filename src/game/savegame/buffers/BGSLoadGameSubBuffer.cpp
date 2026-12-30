// Functions of game/savegame/buffers/BGSLoadGameSubBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/Vector3.h"
#include "TESForm.h"
#include "fields/TESForm.h"
#include "types/ExtraDataList.h"
#include "types/BGSLoadGameSubBuffer.h"
#include "types/BGSSaveLoadQueuedSubBufferMap.h"
#include "enums/BSContainer.h"
#include "enums/QUEUED_SUB_BUFFER_TYPE.h"

// @f4 0x140d071c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLoadGameSubBuffer_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSLoadGameSubBuffer_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_3917b636_operator_call

// @f4 0x140d07210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLoadGameSubBuffer_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSLoadGameSubBuffer_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_4b841932_operator_call

// @f4 0x140d07260  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:24
namespace ns_BGSLoadGameSubBuffer_ctor {
extern "C" {
void BGSLoadGameSubBuffer_CopyBuffer(void* self);
}

// BGSLoadGameSubBuffer_ctor: clear the head pointer and initialize the object.
void* BGSLoadGameSubBuffer_ctor(void* self)
{
    *(void**)self = nullptr;
    BGSLoadGameSubBuffer_CopyBuffer(self);
    return self;
}
}   // namespace ns_BGSLoadGameSubBuffer_ctor

// @f4 0x140d07290  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:32
namespace ns_BGSLoadGameSubBuffer_LoadAnimation {
extern "C" void BGSLoadGameBuffer_ctor(void* self);
extern "C" void BGSLoadFormData_ctor(void* self);
extern "C" void BGSLoadGameSubBuffer_CreateLoadFormData(void* self, void* buf, void* arg);
extern "C" void TESObjectREFR_LoadAnimation(void* self, void* buf);
extern "C" void SaveGameWarning_char(const char* fmt, const char* name, uint32_t id);
extern "C" void BGSLoadGameBuffer_dtor(void* self);
extern "C" uint8_t BGSLoadFormBuffer_vftable[];
extern "C" const char str_Form_s_08X_with_queued_havok_data_is_not[];

struct BGSLoadFormBuffer {
    void* vtable;
    uint8_t unk08[0x48];
};


extern "C" void BGSLoadGameSubBuffer_LoadAnimation(BGSLoadGameSubBuffer* self, TESForm* apForm)
{
    BGSLoadFormBuffer lfb;
    BGSLoadGameBuffer_ctor(&lfb);
    BGSLoadFormData_ctor(reinterpret_cast<uint8_t*>(&lfb) + 0x28);
    lfb.vtable = BGSLoadFormBuffer_vftable;
    BGSLoadGameSubBuffer_CreateLoadFormData(self, &lfb, apForm);
    void* r = apForm->IsReference();
    if (r != nullptr) {
        TESObjectREFR_LoadAnimation(r, &lfb);
    } else {
        uint32_t id = apForm->iFormID;
        const char* name = apForm->GetFormEditorID();
        SaveGameWarning_char(str_Form_s_08X_with_queued_havok_data_is_not, name, id);
    }
    BGSLoadGameBuffer_dtor(&lfb);
}
}   // namespace ns_BGSLoadGameSubBuffer_LoadAnimation

// @f4 0x140d07420  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:79
namespace ns_BGSLoadGameSubBuffer_LoadHavokData {
extern uint8_t BGSLoadFormBuffer_vftable;
extern const char str_Form_s_08X_with_queued_havok_data_is_not;

struct LOADED_REF_DATA
{
    uint8_t unk00[0x20];
    uint8_t flag;
};

struct ExtraList;

struct TESObjectREFR
{
    uint8_t unk00[0xf0];
    LOADED_REF_DATA* pLoadedData;
    uint8_t unkf8[8];
    ExtraList* spExtraList;
};

struct TESForm;

struct FormVTable
{
    void* unk00[51];
    TESObjectREFR* (*unk198)(TESForm* form);
    void* unk1a0[6];
    const char* (*unk1d0)(TESForm* form);
};

struct TESForm
{
    FormVTable* vptr;
    uint8_t unk08[0xc];
    uint32_t iFormID;
};

struct BGSLoadGameSubBuffer
{
    uint64_t Buffer;
    void LoadHavokData(TESForm* apForm);
};

struct FormData
{
    uint8_t unk00[0x28];
};

struct BGSLoadFormBuffer
{
    void* vptr;
    uint8_t unk08[0x20];
    FormData data;
};

extern "C" {
void BGSLoadGameBuffer_ctor(void* obj);
void BGSLoadFormData_ctor(void* obj);
void BGSLoadGameBuffer_dtor(void* obj);
void BGSLoadGameSubBuffer_CreateLoadFormData(BGSLoadGameSubBuffer* self, BGSLoadFormBuffer* lfb, TESForm* apForm);
void TESObjectREFR_LoadHavokData(TESObjectREFR* ref, BGSLoadFormBuffer* lfb);
void ExtraDataList_SetSavedHavokData(ExtraList* extraData, const BGSLoadGameSubBuffer* buffer);
void SaveGameWarning_char(const char* format, ...);
}

static inline bool FlagsEnabled(LOADED_REF_DATA* flags)
{
    if (!flags)
        return false;
    uint8_t mask = flags->flag & 1;
    return mask != 0;
}

// src: PC_PDB_2019 0x140d07420
void BGSLoadGameSubBuffer::LoadHavokData(TESForm* apForm)
{
    BGSLoadFormBuffer lfb;
    BGSLoadGameBuffer_ctor(&lfb);
    BGSLoadFormData_ctor(&lfb.data);
    lfb.vptr = &BGSLoadFormBuffer_vftable;

    BGSLoadGameSubBuffer_CreateLoadFormData(this, &lfb, apForm);

    TESObjectREFR* ref = apForm->vptr->unk198(apForm);
    if (ref)
    {
        if (FlagsEnabled(ref->pLoadedData))
            TESObjectREFR_LoadHavokData(ref, &lfb);
        else
            ExtraDataList_SetSavedHavokData(ref->spExtraList, this);
    }
    else
    {
        uint32_t formId = apForm->iFormID;
        const char* name = apForm->vptr->unk1d0(apForm);
        SaveGameWarning_char(&str_Form_s_08X_with_queued_havok_data_is_not, name, formId);
    }

    BGSLoadGameBuffer_dtor(&lfb);
}
}   // namespace ns_BGSLoadGameSubBuffer_LoadHavokData

// @f4 0x140d074f0  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:129
namespace ns_BGSLoadGameSubBuffer_SaveAnimation {
// src: RTTI (vtable ??_7BGSSaveGameBuffer@@6B@)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    char state[0x20];
    void* form;
};

struct Target { };

struct TESForm
{
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual Target* GetTarget();
    virtual void w52();
    virtual void w53();
    virtual void w54();
    virtual void w55();
    virtual void w56();
    virtual void w57();
    virtual const char* GetName();
    char pad[0x14 - 8];
    uint32_t iFormID;
    char pad18[2];
    uint8_t cFormType;
};

struct BGSLoadGameSubBuffer
{
    void BGSLoadGameSubBuffer_SaveAnimation(TESForm* form);
};

void BGSSaveFormBuffer_ctor(void* buffer);
void BGSSaveFormBuffer_SetHeader(void* buffer, uint32_t id, uint32_t mask, uint32_t flag, bool extra);
void TESObjectREFR_SaveAnimation(void* target, void* buffer);
void BGSLoadGameSubBuffer_CopyBuffer(void* self, void* buffer);
bool BGSSaveLoadManager_GetMinorVersion(void* mgr);
void SaveGameWarning_char(void* log, const char* name, uint32_t id);
extern void* pSaveLoadManager;
extern char str_Form_s_08X_passed_to_BGSLoadGameSubBuffe;

void BGSLoadGameSubBuffer::BGSLoadGameSubBuffer_SaveAnimation(TESForm* apForm)
{
    Target* target = apForm->GetTarget();
    if (target)
    {
        char saveFormBuffer[0x30];
        BGSSaveGameBuffer* buffer = (BGSSaveGameBuffer*)saveFormBuffer;
        BGSSaveFormBuffer_ctor(buffer);
        uint8_t flag = apForm->cFormType;
        uint32_t id = apForm->iFormID;
        bool extra = BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager);
        BGSSaveFormBuffer_SetHeader(buffer, id, 0x10000000, flag, extra);
        buffer->form = apForm;
        TESObjectREFR_SaveAnimation(target, buffer);
        BGSLoadGameSubBuffer_CopyBuffer(this, buffer);
        buffer->BGSSaveGameBuffer::~BGSSaveGameBuffer();
    }
    else
    {
        uint32_t id = apForm->iFormID;
        SaveGameWarning_char(&str_Form_s_08X_passed_to_BGSLoadGameSubBuffe, apForm->GetName(), id);
    }
}
}   // namespace ns_BGSLoadGameSubBuffer_SaveAnimation

// @f4 0x140d075d0  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:148
namespace ns_BGSLoadGameSubBuffer_SaveHavokData {
typedef __int64 (*Callback)(__int64);
extern unsigned char str_Form_s_08X_passed_to_BGSLoadGameSubBuffe_2[];
extern unsigned char pSaveLoadManager[];
void TESObjectREFR_SaveHavokData(__int64, __int64);
void SaveGameWarning_char(__int64, __int64, int);
unsigned char BGSSaveLoadManager_GetMinorVersion(__int64);
void BGSLoadGameSubBuffer_CopyBuffer(__int64, __int64);
void BGSSaveFormBuffer_ctor(__int64);
void BGSSaveFormBuffer_SetHeader(__int64, int, int, int, unsigned char);
void BGSSaveGameBuffer_dtor(__int64);

void BGSLoadGameSubBuffer_SaveHavokData(__int64 value, __int64 apForm)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
    } saveFormBuffer;
    __int64 value3;
    unsigned int value4;
    unsigned int value5;
    __int64 value6;
    __int64 ptr;
    unsigned int value7;
    __int64 value2 = ((Callback)*(__int64*)((char*)*(__int64*)apForm + 0x198))(apForm);
    if (value2 != 0) {
        BGSSaveFormBuffer_ctor((__int64)&saveFormBuffer);
        value3 = *(__int64*)pSaveLoadManager;
        value4 = ((fields::TESForm *)apForm)->cFormType;
        value5 = *(int *)&((fields::TESForm *)apForm)->iFormID;
        BGSSaveFormBuffer_SetHeader((__int64)&saveFormBuffer, value5, 4, value4, BGSSaveLoadManager_GetMinorVersion(value3));
        value6 = (__int64)&saveFormBuffer;
        saveFormBuffer.sixth = apForm;
        TESObjectREFR_SaveHavokData(value2, value6);
        BGSLoadGameSubBuffer_CopyBuffer(value, (__int64)&saveFormBuffer);
        BGSSaveGameBuffer_dtor((__int64)&saveFormBuffer);
    } else {
        ptr = *(__int64*)apForm;
        value7 = *(int *)&((fields::TESForm *)apForm)->iFormID;
        SaveGameWarning_char((__int64)str_Form_s_08X_passed_to_BGSLoadGameSubBuffe_2, ((Callback)*(__int64*)(ptr + 0x1d0))(apForm), value7);
    }
}
}   // namespace ns_BGSLoadGameSubBuffer_SaveHavokData

// @f4 0x140d076b0  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:334
namespace ns_BGSLoadGameSubBuffer_SaveGame {
struct BGSSaveGameBuffer {
    void* vtable;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

uint32_t LoadVariableSizedValueFromBuffer(const char* data, uint32_t* outLength);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* buffer, uint32_t length);
void BGSSaveGameBuffer_SaveDataToBuffer(BGSSaveGameBuffer* buffer, const char* data, uint32_t length, uint32_t position, uint8_t flag);

void BGSLoadGameSubBuffer_SaveGame(BGSSaveGameBuffer** source, BGSSaveGameBuffer* apSaveGameBuffer)
{
    const char* data = (const char*)*source;
    uint32_t length = 0;
    const char* payload = data + 1;
    uint32_t consumed = LoadVariableSizedValueFromBuffer(payload, &length);
    uint8_t tag = (uint8_t)data[0];
    payload += consumed;

    uint32_t newPosition = apSaveGameBuffer->iBufferPosition + 1;
    if (newPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = tag;
    apSaveGameBuffer->iBufferPosition = newPosition;

    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, length);

    uint32_t position = apSaveGameBuffer->iBufferPosition;
    uint32_t len = length;
    BGSSaveGameBuffer_SaveDataToBuffer(apSaveGameBuffer, payload, len, position, 1);
}
}   // namespace ns_BGSLoadGameSubBuffer_SaveGame

// @f4 0x140d07750  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:350
namespace ns_BGSLoadGameSubBuffer_LoadGame {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);
extern "C" uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* self);
extern "C" int GetVariableSizedValueSize(uint32_t value);
extern "C" void BGSSaveLoadBuffer_AllocateBuffer(void* self, uint32_t count);
extern "C" void SaveVariableSizedValueToBuffer(void* dst, uint32_t value);
extern "C" void* memcpy_2(void* dst, const void* src, size_t count);

struct BGSLoadGameBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer_pBuffer;
    uint8_t unk10[0x14];
    uint32_t iBufferPosition;
};

extern "C" void BGSLoadGameSubBuffer_LoadGame(void** out, BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint8_t header;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &header, 1, 1);
    uint32_t len = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (len != 0) {
        uint32_t sz = static_cast<uint32_t>(GetVariableSizedValueSize(len));
        BGSSaveLoadBuffer_AllocateBuffer(out, len + 1 + sz);
        uint8_t* dst = static_cast<uint8_t*>(*out);
        *dst = header;
        ++dst;
        SaveVariableSizedValueToBuffer(dst, len);
        memcpy_2(dst + sz, apLoadGameBuffer->Buffer_pBuffer + apLoadGameBuffer->iBufferPosition, len);
        apLoadGameBuffer->iBufferPosition += len;
    }
}
}   // namespace ns_BGSLoadGameSubBuffer_LoadGame

// @f4 0x140d07960  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:165
namespace ns_BGSLoadGameSubBuffer_CopyBuffer {
extern __declspec(thread) uint32_t etMemContextS;

int GetPackedUIntSize(unsigned int value);

struct BGSLoadGameSubBuffer {
    uint8_t* Buffer;
};

struct BGSSaveFormBuffer {
    void* unk00;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void* unk18;
    uint8_t Header_cVersion;
};

struct ContextSave {
    explicit ContextSave(uint32_t value) : old(etMemContextS) { etMemContextS = value; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

void BGSSaveLoadBuffer_AllocateBuffer(BGSLoadGameSubBuffer* buffer, uint32_t size);
void SaveVariableSizedValueToBuffer(uint8_t* dest, uint32_t value);

void BGSLoadGameSubBuffer_CopyBuffer(BGSLoadGameSubBuffer* buffer, BGSSaveFormBuffer* apSaveGameBuffer) {
    ContextSave context(0x58);
    uint32_t size = apSaveGameBuffer->iBufferPosition;
    if (size) {
        uint32_t packed = GetPackedUIntSize(size);
        BGSSaveLoadBuffer_AllocateBuffer(buffer, size + 1 + packed);
        uint8_t* p = buffer->Buffer;
        *p = apSaveGameBuffer->Header_cVersion;
        ++p;
        SaveVariableSizedValueToBuffer(p, size);
        memcpy(p + packed, apSaveGameBuffer->Buffer, size);
    }
    context.Restore();
}
}   // namespace ns_BGSLoadGameSubBuffer_CopyBuffer

// @f4 0x140d07a10  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:211
namespace ns_BGSSaveLoadQueuedSubBufferMap_ctor {
// src: PC_PDB_2019 0x140d07a10 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer[];

struct BSTHashMap_TESForm_BGSLoadGameSubBuffer_BSTDefau_85e4
{
    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
    uint8_t pad30[0xc];
    uint32_t unk3C;   // 3C
    uint32_t unk40;   // 40
    uint32_t unk44;   // 44
    void* unk48;   // 48
    uint8_t pad50[0x8];
    uint64_t unk58;   // 58
    uint8_t pad60[0xc];
    uint32_t unk6C;   // 6C
    uint32_t unk70;   // 70
    uint32_t unk74;   // 74
    void* unk78;   // 78
    uint8_t pad80[0x8];
    uint64_t unk88;   // 88
};

class BGSSaveLoadQueuedSubBufferMap
{
public:
    BGSSaveLoadQueuedSubBufferMap();

    BSTHashMap_TESForm_BGSLoadGameSubBuffer_BSTDefau_85e4 QueuedSubBuffers;   // 00 BSTHashMap<TESForm *,BGSLoadGameSubBuffer,BSTDefaultScatterTable>[144B]
};

BGSSaveLoadQueuedSubBufferMap::BGSSaveLoadQueuedSubBufferMap()
{
    QueuedSubBuffers.unk0C = 0;
    QueuedSubBuffers.unk10 = 0;
    QueuedSubBuffers.unk14 = 0;
    QueuedSubBuffers.unk18 = BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;
    QueuedSubBuffers.unk28 = 0;
    QueuedSubBuffers.unk3C = 0;
    QueuedSubBuffers.unk40 = 0;
    (&QueuedSubBuffers.unk44)[0] = 0;
    QueuedSubBuffers.unk48 = BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;
    QueuedSubBuffers.unk58 = 0;
    QueuedSubBuffers.unk6C = 0;
    QueuedSubBuffers.unk70 = 0;
    QueuedSubBuffers.unk74 = 0;
    (&QueuedSubBuffers.unk78)[0] = BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;
    QueuedSubBuffers.unk88 = 0;
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_ctor

// @f4 0x140d07a60  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:215
namespace ns_BGSSaveLoadQueuedSubBufferMap_dtor {
class MemoryManager;
void BGSSaveLoadQueuedSubBufferMap_dtor(uint8_t *self);
class MemoryManager {
    friend void BGSSaveLoadQueuedSubBufferMap_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTScatterTableBase_dtor_BGSLoadGameSubBuffer(uint8_t *);

void BGSSaveLoadQueuedSubBufferMap_dtor(uint8_t *self)
{
    struct { uint8_t *v; } w_v1;
    uint8_t *v2;
    int64_t v3;
    int v4;
    int64_t *v5;

    v2 = self + 0x14;
    v3 = 3;
    do {
        if (*(int64_t *)(v2 + 0x14) != 0) {
            v4 = *(int *)(v2 + -8);
            if (v4 != 0) {
                v5 = (int64_t *)(*(int64_t *)(v2 + 0x14) + 0x10);
                do {
                    v4 = v4 + -1;
                    if (*v5 != 0) {
                        w_v1.v = (uint8_t *)v5[-1];
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                        }
                        ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(w_v1.v), false);
                        *v5 = 0;
                    }
                    v5 = v5 + 3;
                } while (v4 != 0);
            }
        }
        else {
            *(uint32_t *)(v2 + -8) = 0;
        }
        *(uint32_t *)(v2 + -4) = *(uint32_t *)(v2 + -8);
        *(uint32_t *)v2 = *(uint32_t *)(v2 + -8);
        v3 = v3 + -1;
        v2 = v2 + 0x30;
    } while (v3 != 0);
    v4 = 2;
    v2 = self + 0x98;
    do {
        v2 = v2 + -0x30;
        BSTScatterTableBase_dtor_BGSLoadGameSubBuffer (v2);
        v4 = v4 + -1;
    } while (v4 >= 0);
    return;
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_dtor

// @f4 0x140d07cf0  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:241


void BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(void*, int);

void BGSSaveLoadQueuedSubBufferMap::LoadAllQueuedSubBuffers()
{
    BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(this, QUEUED_SUB_BUFFER_ANIMATION);
    BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(this, QUEUED_SUB_BUFFER_CHAR_CONTROLLER);
    BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(this, QUEUED_SUB_BUFFER_HAVOK_DATA);
}


// @f4 0x140d07d30  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:251
namespace ns_BGSSaveLoadQueuedSubBufferMap_ClearQueuedSubBuffer {

namespace BSCRC32 {
void GenerateCRC(unsigned int&, unsigned long long, unsigned int);

inline unsigned int HashForm(TESForm* form) {
    unsigned int hash;
    GenerateCRC(hash, reinterpret_cast<unsigned long long>(form), 0);
    return hash;
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

class BGSLoadGameSubBuffer {
public:
    char* buffer;
};

struct QueuedSubBufferEntry {
    TESForm* form;
    BGSLoadGameSubBuffer subBuffer;
    QueuedSubBufferEntry* next;
};

struct QueuedSubBufferTable {
    void Remove(QueuedSubBufferEntry* entry, QueuedSubBufferEntry* previous, BGSLoadGameSubBuffer& buffer) {
        QueuedSubBufferEntry* next = entry->next;
        buffer = entry->subBuffer;
        if (next == end) {
            if (previous)
                previous->next = end;
            entry->next = nullptr;
        } else {
            entry->next = nullptr;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = nullptr;
        }
        ++freeCount;
    }

    unsigned long long reservedBase;
    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    QueuedSubBufferEntry* end;
    unsigned long long reservedAllocator;
    QueuedSubBufferEntry* entries;
};

class BGSSaveLoadQueuedSubBufferMap {
public:
    void ClearQueuedSubBuffer(TESForm* apForm);

private:
    QueuedSubBufferTable queuedSubBuffers[3];
};

// src: PC_PDB_2019 0x140d07d30
void BGSSaveLoadQueuedSubBufferMap::ClearQueuedSubBuffer(TESForm* apForm) {
    for (size_t index = 0; index < sizeof(queuedSubBuffers) / sizeof(queuedSubBuffers[0]); ++index) {
        QueuedSubBufferTable& table = queuedSubBuffers[index];
        const unsigned int hash = BSCRC32::HashForm(apForm);
        QueuedSubBufferEntry* entries = table.entries;
        if (!entries)
            continue;

        QueuedSubBufferEntry* entry = entries + ((table.capacity - 1) & hash);
        if (!entry->next)
            continue;

        QueuedSubBufferEntry* previous = nullptr;
        do {
            if (entry->form == apForm) {
                BGSLoadGameSubBuffer buffer;
                table.Remove(entry, previous, buffer);
                MemoryManager::GetSingleton().Deallocate(buffer.buffer, false);
                break;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != table.end);
    }
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_ClearQueuedSubBuffer

// @f4 0x140d07e50  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:326
namespace ns_BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers {
struct PendingEntry {
    void* first;
    void* second;
    void* pending;
};

struct PendingBucket {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;
    uint32_t flushed;
    uint32_t total;
    uint64_t unk18;
    uint64_t unk20;
    PendingEntry* entries;
};

struct BGSSaveLoadQueuedSubBufferMap {
    PendingBucket buckets[1];
    void LoadQueuedSubBuffers(int32_t bucket);
};

void QueuedSubBufferLoadFunctor_operator_call(int32_t* bucket, void* first, void* second);

// Flushes every pending entry in the bucket and resets its counters to the entry count.
void BGSSaveLoadQueuedSubBufferMap::LoadQueuedSubBuffers(int32_t bucket) {
    int32_t key = bucket;
    PendingBucket* slot = &buckets[bucket];
    PendingEntry* entry = slot->entries;
    if (entry) {
        for (uint32_t remaining = slot->count; remaining != 0;) {
            --remaining;
            if (entry->pending) {
                QueuedSubBufferLoadFunctor_operator_call(&key, entry->first, entry->second);
                entry->pending = 0;
            }
            ++entry;
        }
    } else {
        slot->count = 0;
    }
    slot->flushed = slot->count;
    slot->total = slot->count;
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers

// @f4 0x140d07ef0  game/ai/AIProcess.h:1380
namespace ns_BGSLoadGameSubBuffer_lambda_d1e87784_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSLoadGameSubBuffer_lambda_d1e87784_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_d1e87784_operator_call

// @f4 0x140d07f20  game/ai/AIProcess.h:1395
namespace ns_BGSLoadGameSubBuffer_lambda_117e0635_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void *object);

int BGSLoadGameSubBuffer_lambda_117e0635_operator_call(void *object) {
  BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*reinterpret_cast<void **>(object));
  return BSContainer::Continue;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_117e0635_operator_call

// @f4 0x140d07f50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLoadGameSubBuffer_lambda_6440b08e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSLoadGameSubBuffer_lambda_6440b08e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_6440b08e_operator_call

// @f4 0x140d07fd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLoadGameSubBuffer_lambda_190d833f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSLoadGameSubBuffer_lambda_190d833f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_190d833f_operator_call

// @f4 0x140d08080  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSLoadGameSubBuffer_lambda_73db1553_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140d080a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLoadGameSubBuffer_lambda_73db1553_helper_func_cdecl {
extern "C" {
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* global, void* self);
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
}

// BGSLoadGameSubBuffer_lambda_73db1553_helper_func_cdecl: forward this object to the global dispatcher.
bool BGSLoadGameSubBuffer_lambda_73db1553_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_73db1553_helper_func_cdecl

// @f4 0x140d080f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLoadGameSubBuffer_lambda_2c846b4e_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSLoadGameSubBuffer_lambda_2c846b4e_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSLoadGameSubBuffer_lambda_2c846b4e_operator_call

// @f4 0x140d08140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLoadGameSubBuffer_lambda_2c846b4e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSLoadGameSubBuffer_lambda_2c846b4e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSLoadGameSubBuffer_lambda_2c846b4e_helper_func_cdecl

// @f4 0x140d081c0  game/ai/AIProcess.h:1441
namespace ns_BGSLoadGameSubBuffer_lambda_0eb4a25b_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSLoadGameSubBuffer_lambda_0eb4a25b_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_0eb4a25b_operator_call

// @f4 0x140d08200  game/ai/AIProcess.h:1453
namespace ns_BGSLoadGameSubBuffer_lambda_94773b21_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apObject);

int BGSLoadGameSubBuffer_lambda_94773b21_operator_call(void*** apppObject)
{
	BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**apppObject);
	return BSContainer::Continue;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_94773b21_operator_call

// @f4 0x140d08240  game/ai/AIProcess.h:1441
namespace ns_BGSLoadGameSubBuffer_lambda_6dcb0e41_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BGSLoadGameSubBuffer_lambda_6dcb0e41_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_6dcb0e41_operator_call

// @f4 0x140d082b0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer {

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer

// @f4 0x140d08390  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESForm_BGSLoadGameSubBuffer {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESForm_BGSLoadGameSubBuffer(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESForm_BGSLoadGameSubBuffer

// @f4 0x140d08450  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_QueuedSubBufferClearFunctor {
extern char MemoryManager_Instance_cbuffer[];          // storage of the MemoryManager singleton
extern unsigned int MemoryManager_Instance_uiinitFence;    // its init state (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void __cdecl operator delete[](void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

class BGSLoadGameSubBuffer
{
public:
    char* pBuffer; // name is a guess
};

namespace
{
    struct QueuedSubBufferClearFunctor
    {
        void operator()(TESForm* const&, BGSLoadGameSubBuffer value) const
        {
            operator delete[](value.pBuffer);
        }
    };
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* memory) const
    {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    typename Traits::entry_type* pTerminator;  // +10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;      // +20

    template <class Functor> void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x140d08450
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    typedef typename Traits::entry_type Entry;
    Entry* entry = pTable;
    if (entry)
    {
        for (unsigned remaining = this->uiSize; remaining--; ++entry)
        {
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
                entry->~Entry();
            }
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
        this->uiSize = 0;
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

typedef BSTScatterTableEntry<TESForm*, BGSLoadGameSubBuffer, BSTScatterTableDefaultKVStorage> QueuedEntry;
typedef BSTScatterTableTraits<TESForm*, BGSLoadGameSubBuffer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESForm*>, BSTScatterTableHeapAllocator<QueuedEntry>, 8> QueuedTraits;
template void BSTScatterTableBase<QueuedTraits>::KillTable<QueuedSubBufferClearFunctor>(QueuedSubBufferClearFunctor&, bool);
}   // namespace ns_BSTScatterTableBase_KillTable_QueuedSubBufferClearFunctor

// @f4 0x140d08540  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_QueuedSubBufferLoadFunctor {
// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner;

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void QueuedSubBufferLoadFunctor_operator_call(EntryOwner* owner, void* key, uint64_t value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_QueuedSubBufferLoadFunctor(HashMap* map, EntryOwner* aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    QueuedSubBufferLoadFunctor_operator_call(aFunctor, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            entry = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_QueuedSubBufferLoadFunctor

// @f4 0x140d08600  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor

// @f4 0x140d08770  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableKernel

// @f4 0x140d08970  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSLoadGameSubBuffer {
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

void BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSLoadGameSubBuffer(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSLoadGameSubBuffer

// @f4 0x140d08a80  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:204
namespace ns_QueuedSubBufferClearFunctor_operator_call {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int32_t       MemoryManager_Instance_uiinitFence;  // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state); // initialise once

// A size or count passed by value (unused here).
struct Count
{
    size_t value;
};

struct Allocator
{
    void QueuedSubBufferClearFunctor_operator_call(Count count, void* block); // free
};

void Allocator::QueuedSubBufferClearFunctor_operator_call(Count count, void* aBuffer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(aBuffer, false);
}
}   // namespace ns_QueuedSubBufferClearFunctor_operator_call

// @f4 0x140d08ac0  game/savegame/buffers/BGSLoadGameSubBuffer.cpp:270
namespace ns_QueuedSubBufferLoadFunctor_operator_call {
struct BGSLoadGameSubBuffer
{
    char* pBuffer; // src: PDB 1.10.155
};

struct TESForm
{
    char pad0[0x1a];
    unsigned char cFormType; // +0x1a  // src: PDB 1.10.155
};

struct TESObjectREFR : TESForm
{
    char pad1[0xe5];
    ExtraDataList* spExtraList; // +0x100  // src: PDB 1.10.155
};

typedef TESObjectREFR* (__fastcall *IsReferenceFn)(TESForm* self);

extern "C" void ExtraDataList_SetSavedAnimation(void* extraList, BGSLoadGameSubBuffer* buffer);
extern "C" void ExtraDataList_SetSavedHavokData(void* extraList, BGSLoadGameSubBuffer* buffer);
extern "C" void BGSLoadGameSubBuffer_DeleteBuffer(BGSLoadGameSubBuffer* buffer);
extern "C" void* TESObjectREFR_Get3D(TESObjectREFR* self);
extern "C" void BGSLoadGameSubBuffer_LoadAnimation(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void BGSLoadGameSubBuffer_LoadCharController(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void BGSLoadGameSubBuffer_LoadHavokData(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void MemoryManager_Deallocate(void* buffer, void* ptr, bool freeMem);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

namespace
{
struct QueuedSubBufferLoadFunctor
{
    int eType; // +0  // src: PC_PDB_2019 0x140d08ac0
    void operator()(TESForm* apForm, BGSLoadGameSubBuffer aBuffer) const; // src: PC_PDB_2019 0x140d08ac0
};
}

void QueuedSubBufferLoadFunctor::operator()(TESForm* apForm, BGSLoadGameSubBuffer aBuffer) const
{
    TESObjectREFR* reference = ((IsReferenceFn*)*(void**)apForm)[0x198 / 8](apForm);
    if (reference == nullptr)
        goto loadBuffer;

    bool has3D = TESObjectREFR_Get3D(reference) != nullptr;
    void* form65 = (reference->cFormType == 65) ? reference : nullptr;
    if (has3D)
        goto loadBuffer;

    switch (eType)
    {
    case 0: // QUEUED_SUB_BUFFER_ANIMATION
        if (form65 != nullptr)
            BGSLoadGameSubBuffer_DeleteBuffer(&aBuffer);
        else
            ExtraDataList_SetSavedAnimation(reference->spExtraList, &aBuffer);
        return;
    case 1: // QUEUED_SUB_BUFFER_CHAR_CONTROLLER
    {
        char* pBuffer = aBuffer.pBuffer;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pBuffer, false);
        return;
    }
    case 2: // QUEUED_SUB_BUFFER_HAVOK_DATA
        ExtraDataList_SetSavedHavokData(reference->spExtraList, &aBuffer);
        return;
    default:
        return;
    }

loadBuffer:
    switch (eType)
    {
    case 0:
        BGSLoadGameSubBuffer_LoadAnimation(&aBuffer, apForm);
        return;
    case 1:
        BGSLoadGameSubBuffer_LoadCharController(&aBuffer, apForm);
        return;
    case 2:
        BGSLoadGameSubBuffer_LoadHavokData(&aBuffer, apForm);
        return;
    default:
        return;
    }
}
}   // namespace ns_QueuedSubBufferLoadFunctor_operator_call

// @f4 0x140d08c30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadGameSubBuffer {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadGameSubBuffer(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadGameSubBuffer

// @f4 0x140d08c90  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLoadGameSubBuffer {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSLoadGameSubBuffer(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLoadGameSubBuffer

// @f4 0x140d08d00  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSLoadGameSubBuffer(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x140d08d50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer

// @f4 0x140d08e00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer

// @f4 0x140d08e10  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QKey(void* value)
{
    return value;
}

// @f4 0x140d08e20  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BGSLoadGameSubBuffer(void* value)
{
    return value;
}

// @f4 0x140d08e30  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSLoadGameSubBuffer {
extern char BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSLoadGameSubBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSLoadGameSubBuffer() const
{
    return &BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSLoadGameSubBuffer

// @f4 0x140d08e40  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QValue

// @f4 0x140d08e50  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSLoadGameSubBuffer {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSLoadGameSubBuffer(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSLoadGameSubBuffer

// @f4 0x140d08e60  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer

// @f4 0x140d08f70  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer {
// BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer

// @f4 0x140d08fd0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BGSLoadGameSubBuffer {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BGSLoadGameSubBuffer(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSLoadGameSubBuffer

// @f4 0x140d09000  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer {
// BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer

// @f4 0x140d09060  game/savegame/buffers/BGSSaveGameBuffer.h:121
namespace ns_BGSSaveGameBuffer_SaveDataToBuffer_BGSLoadGameSubBuffer {
void BGSSaveGameBuffer_SaveDataToBuffer(char*, void*, void*, uint32_t, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveGameBuffer_SaveDataToBuffer_BGSLoadGameSubBuffer(char* self, void* apData, void* aiSize, bool abDirectSave)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x14));
    BGSSaveGameBuffer_SaveDataToBuffer(self, apData, aiSize, value1, abDirectSave);
}
}   // namespace ns_BGSSaveGameBuffer_SaveDataToBuffer_BGSLoadGameSubBuffer

// @f4 0x140d09090  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator

// @f4 0x140d091e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator

// @f4 0x142a9dab0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer

// @f4 0x142a9dae0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLoadGameSubBuffer {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLoadGameSubBuffer()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLoadGameSubBuffer

// @f4 0x142a9daf0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer);
}

// @f4 0x142a9db00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer

// @f4 0x142a9db10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer

// @f4 0x142a9db20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer

// @f4 0x142a9db30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSLoadGameSubBuffer {
extern float DEG_1_BGSLoadGameSubBuffer;
extern float real_41700000;
extern float DEG_15_BGSLoadGameSubBuffer;

void init_DEG_15_BGSLoadGameSubBuffer()
{
	DEG_15_BGSLoadGameSubBuffer = real_41700000 * DEG_1_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_DEG_15_BGSLoadGameSubBuffer

// @f4 0x142a9db50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSLoadGameSubBuffer {
extern float DEG_TO_RAD_BGSLoadGameSubBuffer;
extern float DEG_1_BGSLoadGameSubBuffer;

void init_DEG_1_BGSLoadGameSubBuffer()
{
    DEG_1_BGSLoadGameSubBuffer = DEG_TO_RAD_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_DEG_1_BGSLoadGameSubBuffer

// @f4 0x142a9db70  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLoadGameSubBuffer {
extern unsigned char EmptyIdentifierSC_BGSLoadGameSubBuffer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSLoadGameSubBuffer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSLoadGameSubBuffer, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLoadGameSubBuffer

// @f4 0x142a9db80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLoadGameSubBuffer {
extern float fHk2BSScaleSC_BGSLoadGameSubBuffer;
extern float fBS2HkScaleSC_BGSLoadGameSubBuffer;

float init_bhkConvert_fBS2HkScaleSC_BGSLoadGameSubBuffer()
{
    fBS2HkScaleSC_BGSLoadGameSubBuffer = 1.0f / fHk2BSScaleSC_BGSLoadGameSubBuffer;
    return 1.0f / fHk2BSScaleSC_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLoadGameSubBuffer

// @f4 0x142a9dba0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSLoadGameSubBuffer;
extern float fMaxAngleToConsiderForwardC_BGSLoadGameSubBuffer;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLoadGameSubBuffer()
{
    fMaxAngleToConsiderForwardC_BGSLoadGameSubBuffer = DEG_15_BGSLoadGameSubBuffer;
}

// @f4 0x142a9dbc0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer {
extern float DEG_15_BGSLoadGameSubBuffer;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer = DEG_15_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer

// @f4 0x142a9dbe0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSLoadGameSubBuffer {
extern float DEG_1_BGSLoadGameSubBuffer;
extern float fSmallAngleS_BGSLoadGameSubBuffer;

void init_Movement_Constants_fSmallAngleS_BGSLoadGameSubBuffer()
{
    fSmallAngleS_BGSLoadGameSubBuffer = DEG_1_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSLoadGameSubBuffer

// @f4 0x142a9dc00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSLoadGameSubBuffer {
extern float DEG_1_BGSLoadGameSubBuffer;
extern float fSmallAngleSpeedS_BGSLoadGameSubBuffer;

void init_Movement_Constants_fSmallAngleSpeedS_BGSLoadGameSubBuffer()
{
    fSmallAngleSpeedS_BGSLoadGameSubBuffer = DEG_1_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSLoadGameSubBuffer

// @f4 0x142a9dc20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLoadGameSubBuffer {
extern float fBS2HkScaleSC_BGSLoadGameSubBuffer;
extern float vBS2HkScaleSC_BGSLoadGameSubBuffer;
extern float vBS2HkScaleSC_m128_f32_1_BGSLoadGameSubBuffer;
extern float vBS2HkScaleSC_m128_f32_2_BGSLoadGameSubBuffer;

void init_bhkConvert_vBS2HkScaleSC_BGSLoadGameSubBuffer()
{
	vBS2HkScaleSC_BGSLoadGameSubBuffer = fBS2HkScaleSC_BGSLoadGameSubBuffer;
	vBS2HkScaleSC_m128_f32_1_BGSLoadGameSubBuffer = fBS2HkScaleSC_BGSLoadGameSubBuffer;
	vBS2HkScaleSC_m128_f32_2_BGSLoadGameSubBuffer = fBS2HkScaleSC_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLoadGameSubBuffer

// @f4 0x142a9dc50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLoadGameSubBuffer {
extern float fHk2BSScaleSC_BGSLoadGameSubBuffer;
extern Vector3 vHk2BSScaleSC_BGSLoadGameSubBuffer;

void init_bhkConvert_vHk2BSScaleSC_BGSLoadGameSubBuffer()
{
    const float value = fHk2BSScaleSC_BGSLoadGameSubBuffer;
    vHk2BSScaleSC_BGSLoadGameSubBuffer.x = value;
    vHk2BSScaleSC_BGSLoadGameSubBuffer.y = value;
    vHk2BSScaleSC_BGSLoadGameSubBuffer.z = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLoadGameSubBuffer

// @f4 0x142bd8a60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer

// @f4 0x142bd8ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer

// @f4 0x142bd8ad0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer()
{
}

// @f4 0x142bd8ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer

// @f4 0x142bd8af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer
