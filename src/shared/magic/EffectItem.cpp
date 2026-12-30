// Functions of shared/magic/EffectItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <cstring>
#include <string.h>
#include <ctype.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSSimpleList.h"
#include <intrin.h>
#include "shared/EffectItemData.h"
#include "shared/ManagedObject.h"
#include "shared/EffectSetting.h"
#include "MemoryManager.h"
#include "types/TESConditionItem.h"
#include "types/ScrapHeap.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "shared/Condition.h"
#include "enums/BSContainer.h"

// @f4 0x14006ca00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EffectItem_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectItem_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EffectItem_lambda_3917b636_operator_call

// @f4 0x14006ca50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectItem_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_EffectItem_lambda_4b841932_operator_call

// @f4 0x14006cac0  bsmain/Setting.h:704
namespace ns_EffectItem_lambda_b4f61d57_operator_call {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Add() = 0;
    virtual void Remove() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateFirstObjectStatus(ObjectStatusAccumulator* context, const void* key, const void* apSetting)
{
    (void)key;
    if (apSetting)
        *context->result &= context->processor->ProcessFirst(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_EffectItem_lambda_b4f61d57_operator_call

// @f4 0x14006cb20  bsmain/Setting.h:728
namespace ns_EffectItem_lambda_8070c6ed_operator_call {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Add() = 0;
    virtual void Remove() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateSecondObjectStatus(ObjectStatusAccumulator* context, const void* key, const void* apSetting)
{
    (void)key;
    if (apSetting)
        *context->result &= context->processor->ProcessSecond(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_EffectItem_lambda_8070c6ed_operator_call

// @f4 0x14006cb60  shared/magic/EffectItem.cpp:232
namespace ns_EffectItemData_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct EffectItemData {
    float fMagnitude;
    uint32_t iArea;
    uint32_t iDuration;
};

struct BGSSaveGameBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void EffectItemData_SaveGame(EffectItemData* src, BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t idx = apSaveGameBuffer->iBufferPosition + 4;
    float f = src->fMagnitude;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    uint32_t u082 = src->iDuration;
    idx += 4;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u082;
    apSaveGameBuffer->iBufferPosition = idx;

    uint32_t u042 = src->iArea;
    idx += 4;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u042;
    apSaveGameBuffer->iBufferPosition = idx;
}
}   // namespace ns_EffectItemData_SaveGame

// @f4 0x14006cc10  shared/magic/EffectItem.cpp:241
namespace ns_EffectItemData_LoadGame {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* field, uint32_t size, uint32_t elementSize);

// src: reasoned name; serializes three 32-bit fields in first, third, second order.
void SerializeThreeFields(uint32_t* fields, void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fields[0], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fields[2], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fields[1], 4, 4);
}
}   // namespace ns_EffectItemData_LoadGame

// @f4 0x14006cc70  shared/magic/EffectItem.cpp:113
namespace ns_EffectItem_ctor {
struct BlendDefinition;
struct BlendController;

struct EffectItem
{
    float blend;
    int32_t firstIndex;
    int32_t secondIndex;
    BlendDefinition* definition;
    float cachedWeight;
    BlendController* controller;
};

void TESCondition_ctor(BlendController** controller);
void EffectItem_RecalculateRawCost(EffectItem* state);
void EffectItem_Copy(EffectItem* state, const EffectItem* source);

EffectItem* EffectItem_ctor(EffectItem* state, const EffectItem* apEffect)
{
    state->blend = 0.0f;
    state->firstIndex = 0;
    state->secondIndex = 0;
    state->definition = 0;
    state->cachedWeight = 0.0f;
    TESCondition_ctor(&state->controller);

    state->definition = apEffect->definition;
    EffectItem_RecalculateRawCost(state);

    state->firstIndex = 0;
    state->secondIndex = 0;
    state->blend = 0.0f;
    EffectItem_RecalculateRawCost(state);

    EffectItem_Copy(state, apEffect);
    return state;
}
}   // namespace ns_EffectItem_ctor

// @f4 0x14006cce0  shared/magic/EffectItem.cpp:83
namespace ns_EffectItem_ctor_EffectSetting {
extern "C" {
void TESCondition_ctor(void* state);
void EffectItem_RecalculateRawCost(void* object);
}

// src: reasoned name
void* InitializeStateWithParameters(void* object, void* apEffectSetting, float afMagnitude,
                                    uint32_t aiDuration, uint32_t aiArea)
{
    uint8_t* state = static_cast<uint8_t*>(object);
    *reinterpret_cast<uint64_t*>(state) = 0;
    *reinterpret_cast<uint32_t*>(state + 0x08) = 0;
    *reinterpret_cast<void**>(state + 0x10) = 0;
    *reinterpret_cast<uint32_t*>(state + 0x18) = 0;
    TESCondition_ctor(state + 0x20);

    *reinterpret_cast<void**>(state + 0x10) = apEffectSetting;
    EffectItem_RecalculateRawCost(object);

    *reinterpret_cast<float*>(state) = afMagnitude;
    *reinterpret_cast<uint32_t*>(state + 0x04) = aiArea;
    *reinterpret_cast<uint32_t*>(state + 0x08) = aiDuration;
    EffectItem_RecalculateRawCost(object);
    return object;
}
}   // namespace ns_EffectItem_ctor_EffectSetting

// @f4 0x14006cd60  shared/magic/EffectItem.cpp:123

class TESCondition {
    TESConditionItem* head;

public:
    TESCondition();
};

struct EffectItem {
    struct Data {
        float magnitude;
        int area;
        int duration;
    };

    Data effectData;
    EffectSetting* baseEffect;
    float cost;
    TESCondition conditions;

    EffectItem();
};

// src: PC_PDB_2019 0x14006cd60
EffectItem::EffectItem()
    : effectData(), baseEffect(nullptr), cost(0.0f), conditions()
{
    std::memset(&effectData, 0, sizeof(effectData));
}

// @f4 0x14006cda0  shared/magic/EffectItem.cpp:129
namespace ns_EffectItem_dtor {
struct ObjectBufferRange {
    void* data;
    uint32_t size;
};
struct OwnedObjectNodes {
    void* head;
};
struct DualBufferContext {
    ObjectBufferRange primary;
    ObjectBufferRange secondary;
    OwnedObjectNodes nodes;
};

extern void TESCondition_ClearAllConditionItems(OwnedObjectNodes* nodes);
extern void TESCondition_dtor(OwnedObjectNodes* nodes);

// src: reasoned name; clears the owned nodes before destroying their list storage.
void DestroyDualBufferContext(DualBufferContext* context)
{
    OwnedObjectNodes* nodes = &context->nodes;
    TESCondition_ClearAllConditionItems(nodes);
    TESCondition_dtor(nodes);
}
}   // namespace ns_EffectItem_dtor

// @f4 0x14006cdd0  shared/magic/EffectItem.cpp:266
namespace ns_EffectItem_Load {
struct TESFile
{
    uint16_t FormatVersion() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + versionOffset);
    }
};

struct EffectSetting;
struct EffectItemData
{
    float fMagnitude;
    uint32_t iArea;
    uint32_t iDuration;
};

struct LegacyEffectParameters
{
    int32_t magnitude;
    uint32_t area;
    uint32_t duration;
};

struct EffectItem
{
    EffectItemData parameters;
    EffectSetting* setting;
    float cost;
    Condition* conditions;

    bool Load(TESFile* file);
};

uint32_t TESFile_GetTESChunk(TESFile* file);
bool TESFile_GetChunkData_uint(TESFile* file, void* data, uint32_t size);
void TESCondition_Load(Condition** conditions, TESFile* file);
void EffectItem_RecalculateRawCost(EffectItem* effect);

bool EffectItem::Load(TESFile* apFile)
{
    const uint32_t tag = TESFile_GetTESChunk(apFile);
    switch (tag)
    {
    case 0x54494645: // EFIT
    {
        parameters.fMagnitude = 0.0f;
        parameters.iArea = 0;
        parameters.iDuration = 0;
        if (apFile->FormatVersion() < 22)
        {
            LegacyEffectParameters odata = {};
            TESFile_GetChunkData_uint(apFile, &odata, sizeof(odata));
            parameters.iArea = odata.area;
            parameters.fMagnitude = static_cast<float>(odata.magnitude);
            parameters.iDuration = odata.duration;
            EffectItem_RecalculateRawCost(this);
            return true;
        }
        TESFile_GetChunkData_uint(apFile, &parameters, sizeof(parameters));
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    case 0x41445443: // CTDA
        TESCondition_Load(&conditions, apFile);
        return true;
    default:
        return false;
    }
}
}   // namespace ns_EffectItem_Load

// @f4 0x14006cfc0  shared/magic/EffectItem.cpp:137
extern "C" void TESCondition_InitItem(void* a, void* b);

struct B {
    char pad[0x10];
    unsigned int flags;
};

void EffectItem_InitItem(char* self, B* apForm)
{
    unsigned int f = apForm->flags;
    unsigned char bit = (unsigned char)(f >> 3);
    if (bit & 1)
        return;
    char* p = self + 0x20;
    if (p)
        TESCondition_InitItem(p, apForm);
}

// @f4 0x14006d0a0  shared/magic/EffectItem.cpp:206
namespace ns_EffectItem_SaveGame {
struct SavedReference;
struct BGSSaveGameBuffer;

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t size);

// Growable byte buffer the record is written into.
struct BGSSaveGameBuffer
{
    void* vtable;
    uint8_t* Buffer;      // 0x08
    uint32_t iBufferSize;  // 0x10
    uint32_t iBufferPosition;  // 0x14

    void WriteFloat(float value)
    {
        uint32_t end = iBufferPosition + 4;
        if (end > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<float*>(Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
};

// Record saved as its reference, its base data and one float.
struct EffectItem
{
    void* vtable;
    uint8_t baseData[0x8];
    SavedReference* pEffectSetting;  // 0x10
    float fRawCost;                // 0x18
    void SaveGame(BGSSaveGameBuffer* buffer);
};

void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* buffer, SavedReference* reference, int flags);
void EffectItemData_SaveGame(EffectItem* record, BGSSaveGameBuffer* buffer);

// Writes the record: its reference, the shared part, then its value.
void EffectItem::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pEffectSetting, 0);
    EffectItemData_SaveGame(this, apSaveGameBuffer);
    apSaveGameBuffer->WriteFloat(fRawCost);
}
}   // namespace ns_EffectItem_SaveGame

// @f4 0x14006d110  shared/magic/EffectItem.cpp:219
namespace ns_EffectItem_LoadGame {

struct Reader;

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct EffectItem
{
    uint32_t data_fMagnitude;
    uint32_t data_iArea;
    uint32_t data_iDuration;
    uint32_t unk0c;
    EffectSetting* pEffectSetting;
    uint32_t fRawCost;
    void LoadGame(Reader* reader);
};

void EffectItem::LoadGame(Reader* apLoadGameBuffer)
{
    pEffectSetting = dynamic_cast<EffectSetting*>(ReadForm(apLoadGameBuffer));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, this, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data_iDuration, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data_iArea, 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fRawCost, 4, 4);
}
}   // namespace ns_EffectItem_LoadGame

// @f4 0x14006d1d0  shared/magic/EffectItem.cpp:336
namespace ns_EffectItem_GetMagnitude {
struct EffectSetting {
    char pad[0x70];
    unsigned int data_iFlags;
};

struct EffectItem {
    float data_fMagnitude;
    char pad0[0xc];
    EffectSetting* pEffectSetting;
    float GetMagnitude();
};

float EffectItem::GetMagnitude()
{
    unsigned int bits = pEffectSetting->data_iFlags;
    unsigned char bit = (unsigned char)(bits >> 10);
    if (bit & 1)
        return 0.0f;
    return data_fMagnitude;
}
}   // namespace ns_EffectItem_GetMagnitude

// @f4 0x14006d1f0  shared/magic/EffectItem.cpp:346
namespace ns_EffectItem_SetMagnitude {
class EffectSetting {
public:
    bool HasNoMagnitude() const
    {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x70);
        return (flags >> 10) & 1;
    }
};
class EffectItem {
public:
    bool SetMagnitude(float magnitude);
    bool SetArea(int32_t area);
    bool SetDuration(int32_t duration);
    EffectItemData data;
    EffectSetting* baseEffect;
};
extern void EffectItem_RecalculateRawCost(EffectItem* effect);

// src: reasoned name; updates the effect parameter when the base effect permits it.
bool EffectItem::SetMagnitude(float afMagnitude)
{
    if (!baseEffect->HasNoMagnitude() && afMagnitude >= 0.0f) {
        data.magnitude = afMagnitude;
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    return false;
}
}   // namespace ns_EffectItem_SetMagnitude

// @f4 0x14006d230  shared/magic/EffectItem.cpp:364
namespace ns_EffectItem_GetArea {
struct EffectSetting {
    char pad[0x70];
    unsigned int data_iFlags;
};

struct EffectItem {
    char pad0[4];
    int data_iArea;
    char pad1[8];
    EffectSetting* pEffectSetting;
    int GetArea();
};

int EffectItem::GetArea()
{
    unsigned int bits = pEffectSetting->data_iFlags;
    unsigned char bit = (unsigned char)(bits >> 11);
    if (bit & 1)
        return 0;
    return data_iArea;
}
}   // namespace ns_EffectItem_GetArea

// @f4 0x14006d250  shared/magic/EffectItem.cpp:375
namespace ns_EffectItem_SetArea {
class EffectSetting {
public:
    bool HasNoArea() const
    {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x70);
        return (flags >> 11) & 1;
    }
};
class EffectItem {
public:
    bool SetMagnitude(float magnitude);
    bool SetArea(int32_t area);
    bool SetDuration(int32_t duration);
    EffectItemData data;
    EffectSetting* baseEffect;
};
extern void EffectItem_RecalculateRawCost(EffectItem* effect);

// src: reasoned name; updates the effect parameter when the base effect permits it.
bool EffectItem::SetArea(int32_t aiArea)
{
    if (!baseEffect->HasNoArea() && aiArea >= 0) {
        data.area = aiArea;
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    return false;
}
}   // namespace ns_EffectItem_SetArea

// @f4 0x14006d290  shared/magic/EffectItem.cpp:393
namespace ns_EffectItem_GetDuration {
struct EffectSetting {
    char pad[0x70];
    unsigned int data_iFlags;
};

struct EffectItem {
    char pad0[8];
    int data_iDuration;
    char pad1[4];
    EffectSetting* pEffectSetting;
    int GetDuration();
};

int EffectItem::GetDuration()
{
    unsigned int bits = pEffectSetting->data_iFlags;
    unsigned char bit = (unsigned char)(bits >> 9);
    if (bit & 1)
        return 0;
    return data_iDuration;
}
}   // namespace ns_EffectItem_GetDuration

// @f4 0x14006d2b0  shared/magic/EffectItem.cpp:403
namespace ns_EffectItem_SetDuration {
class EffectSetting {
public:
    bool HasNoDuration() const
    {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x70);
        return (flags >> 9) & 1;
    }
};
class EffectItem {
public:
    bool SetMagnitude(float magnitude);
    bool SetArea(int32_t area);
    bool SetDuration(int32_t duration);
    EffectItemData data;
    EffectSetting* baseEffect;
};
extern void EffectItem_RecalculateRawCost(EffectItem* effect);

// src: reasoned name; updates the effect parameter when the base effect permits it.
bool EffectItem::SetDuration(int32_t aiDuration)
{
    if (!baseEffect->HasNoDuration() && aiDuration >= 0) {
        data.duration = aiDuration;
        EffectItem_RecalculateRawCost(this);
        return true;
    }
    return false;
}
}   // namespace ns_EffectItem_SetDuration

// @f4 0x14006d2f0  shared/magic/EffectItem.cpp:448
namespace ns_EffectItem_IsHostile {
class EffectSetting;
class Effect {
public:
    uint32_t GetHostileFlag() const;
    bool MatchesReferenceEffectSetting() const;
    const void* GetBaseEffectNameStorage() const;
    EffectItemData data;
    EffectSetting* baseEffect;
};

// src: reasoned name; returns the hostile bit from the base effect flags.
uint32_t Effect::GetHostileFlag() const
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(baseEffect) + 0x70);
    return flags & 1;
}
}   // namespace ns_EffectItem_IsHostile

// @f4 0x14006d310  shared/magic/EffectItem.cpp:455
namespace ns_EffectItem_IsUsageMonitorEffect {
class EffectSetting;
class Effect {
public:
    uint32_t GetHostileFlag() const;
    bool MatchesReferenceEffectSetting() const;
    const void* GetBaseEffectNameStorage() const;
    EffectItemData data;
    EffectSetting* baseEffect;
};

extern EffectSetting* EffectSettingCollection_GetUsageMonitorEffectSetting();

// src: reasoned name; compares the stored base effect with the shared reference effect.
bool Effect::MatchesReferenceEffectSetting() const
{
    EffectSetting* effect = baseEffect;
    return effect == EffectSettingCollection_GetUsageMonitorEffectSetting();
}
}   // namespace ns_EffectItem_IsUsageMonitorEffect

// @f4 0x14006d340  shared/magic/EffectItem.cpp:439
namespace ns_EffectItem_GetEffectName {
class EffectSetting;
class Effect {
public:
    uint32_t GetHostileFlag() const;
    bool MatchesReferenceEffectSetting() const;
    const void* GetBaseEffectNameStorage() const;
    EffectItemData data;
    EffectSetting* baseEffect;
};

// src: reasoned name; returns the address of the base effect's embedded name storage.
const void* Effect::GetBaseEffectNameStorage() const
{
    return reinterpret_cast<const uint8_t*>(baseEffect) + 0x28;
}
}   // namespace ns_EffectItem_GetEffectName

// @f4 0x14006d350  shared/magic/EffectItem.cpp:422
extern "C" uint32_t EffectArchetypes_GetAssociatedFormType(uint32_t type);

// src: reasoned name
void* GetLightBaseForm(const void* reference)
{
    const uint8_t* data =
        *reinterpret_cast<const uint8_t* const*>(
            static_cast<const uint8_t*>(reference) + 0x10);

    if (EffectArchetypes_GetAssociatedFormType(*reinterpret_cast<const uint32_t*>(data + 0xd0)) == 0x16) {
        const uint8_t* form =
            *reinterpret_cast<const uint8_t* const*>(data + 0x78);
        if (form && form[0x1a] == 0x16) {
            const uint8_t* currentData =
                *reinterpret_cast<const uint8_t* const*>(
                    static_cast<const uint8_t*>(reference) + 0x10);
            return *reinterpret_cast<void* const*>(currentData + 0x78);
        }
    }

    return 0;
}

// @f4 0x14006d3b0  shared/magic/EffectItem.cpp:193
extern "C" {
float ActorValueOwner_GetClampedActorValue(void* values, void* source);
float MagicFormulas_AdjustMagicSpellCost(void* values, float amount, int32_t index);
}

// src: reasoned name; adjusts the amount for a type-2 source and clamps it to zero.
float GetAdjustedNonnegativeAmount(const void* context, void* target)
{
    const uint8_t* contextBytes = static_cast<const uint8_t*>(context);
    const uint8_t* owner = *reinterpret_cast<const uint8_t* const*>(contextBytes + 0x10);
    uint8_t* source = *reinterpret_cast<uint8_t* const*>(owner + 0x80);
    float amount = *reinterpret_cast<const float*>(contextBytes + 0x18);

    if (target && source && *reinterpret_cast<const uint32_t*>(source + 0x170) == 2) {
        const float index = ActorValueOwner_GetClampedActorValue(static_cast<uint8_t*>(target) + 0x58, source);
        amount = MagicFormulas_AdjustMagicSpellCost(static_cast<uint8_t*>(target) + 0x58, amount, static_cast<int32_t>(index));
    }

    return amount > 0.0f ? amount : 0.0f;
}

// @f4 0x14006d420  shared/magic/EffectItem.cpp:464
namespace ns_EffectItem_SetConditions {
extern "C" {
void TESCondition_ctor(void** handle);
void TESCondition_dtor(void** handle);
void TESCondition_Copy(void* member, void* handle, uint32_t flags);
}

// src: reasoned name
void SetMemberHandle(void* self, void* handle)
{
    if (handle) {
        TESCondition_Copy(static_cast<char*>(self) + 0x20, handle, 0);
    } else {
        void* defaultHandle;
        TESCondition_ctor(&defaultHandle);
        TESCondition_Copy(static_cast<char*>(self) + 0x20, &defaultHandle, 0);
        TESCondition_dtor(&defaultHandle);
    }
}
}   // namespace ns_EffectItem_SetConditions

// @f4 0x14006d480  shared/magic/EffectItem.cpp:555
namespace ns_EffectItem_GetDescription {
struct LocalizedString;
struct FormatArgument;
struct FormatVariable;

struct GameString
{
    char* text;
    uint16_t length;
    uint16_t capacity;
};

struct MessageData
{
    void* vtable;
    uint32_t formFlags;
    uint32_t formId;
    uint8_t formType;
    uint8_t formVersion;
    uint16_t formState;
    void* owner;
    uint8_t messageFields[0x178];
    LocalizedString* description;
};

struct Message
{
    void* vtable;
    void* form;
    MessageData* data;
};

struct MessageFormatContext
{
    void* scratch;
    uint32_t scratchCount;
    Message* message;
    const FormatArgument* arguments;
    const FormatVariable* variables;
    float firstValue;
    float secondValue;

    MessageFormatContext(Message* source, const FormatArgument* args, const FormatVariable* vars,
                         float first, float second)
        : scratch(0), scratchCount(0), message(source), arguments(args), variables(vars),
          firstValue(first), secondValue(second)
    {
    }
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

const char* BGSLocalizedString_QString(LocalizedString** description);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(GameString* result, const char* text, size_t length);
void ReplaceTagsWithText_EffectItemReplaceTagsFunc(GameString* result, MessageFormatContext* context);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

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

void EffectItem_GetDescription(Message* message, GameString* arBuffer, const FormatArgument* apBeginTagFormat,
                   const FormatVariable* apEndTagFormat, float aCalcedMagnitude, float aCalcedDuration)
{

    AllocationContextScope scope;
    scope.Enter(0x5c);
    MessageFormatContext func(message, apBeginTagFormat, apEndTagFormat, aCalcedMagnitude, aCalcedDuration);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arBuffer, BGSLocalizedString_QString(&message->data->description), 0);
    ReplaceTagsWithText_EffectItemReplaceTagsFunc(arBuffer, &func);
    if (void* scratch = func.scratch)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, scratch, false);
    }
    scope.Leave();
}
}   // namespace ns_EffectItem_GetDescription

// @f4 0x14006d570  shared/magic/EffectItem.cpp:156
namespace ns_EffectItem_RecalculateRawCost {
struct EffectSetting {
    char pad00[0x70];
    uint32_t data_iFlags;             // 0x70
    float data_fBaseCost;                // 0x74
    char pad78[0xf0 - 0x78];
    int data_eCastingType;                  // 0xf0
    int data_eDelivery;                  // 0xf4

    bool Bit(int n) const { return (data_iFlags >> n) & 1; }
    static int GetModeA(const EffectSetting* p) { return p ? p->data_eCastingType : 3; }
    static int GetModeB(const EffectSetting* p) { return p ? p->data_eDelivery : 5; }
};

struct EffectItem {
    float data_fMagnitude;                    // 0x00
    int data_iArea;                      // 0x04
    int data_iDuration;                      // 0x08
    char pad0c[4];
    EffectSetting* pEffectSetting;   // 0x10
    float fRawCost;               // 0x18

    void EffectItem_RecalculateRawCost();
    int ModeA() const { EffectSetting* s = pEffectSetting; return s ? s->data_eCastingType : 3; }
    int ModeB() const { EffectSetting* s = pEffectSetting; return s ? s->data_eDelivery : 5; }
};

float MagicFormulas_GetMagicEffectCost(float value, int y, int z, float x, bool modeB, bool modeA);

void EffectItem::EffectItem_RecalculateRawCost()
{
    int a = ModeA();
    EffectSetting* p = pEffectSetting;
    int b = ModeB();
    float fx = p->Bit(10) ? 0.0f : data_fMagnitude;
    int fz = p->Bit(9) ? 0 : data_iDuration;
    int fy = p->Bit(11) ? 0 : data_iArea;
    fRawCost = MagicFormulas_GetMagicEffectCost(p->data_fBaseCost, fy, fz, fx, b == 2, a == 2);
}
}   // namespace ns_EffectItem_RecalculateRawCost

// @f4 0x14006d610  shared/magic/EffectItem.cpp:93
namespace ns_EffectItem_Initialize {
struct EffectSetting;

struct EffectItem
{
    float data_fMagnitude;
    uint32_t data_iArea;
    uint32_t data_iDuration;
    EffectSetting* pEffectSetting;
    float fRawCost;

    void EffectItem_RecalculateRawCost();
    void EffectItem_Initialize(EffectSetting* effect, float newMagnitude,
                       int newDuration, int newArea);
};

void EffectItem::EffectItem_Initialize(EffectSetting* apEffectSetting, float afMagnitude,
                                 int aiDuration, int aiArea)
{
    pEffectSetting = apEffectSetting;
    EffectItem_RecalculateRawCost();
    data_fMagnitude = afMagnitude;
    data_iArea = aiArea;
    data_iDuration = aiDuration;
    EffectItem_RecalculateRawCost();
}
}   // namespace ns_EffectItem_Initialize

// @f4 0x14006d670  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectItem_lambda_916c2b9f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14006d6f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EffectItem_lambda_3e75b246_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectItem_lambda_3e75b246_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EffectItem_lambda_3e75b246_operator_call

// @f4 0x14006d770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EffectItem_lambda_20116068_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectItem_lambda_20116068_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EffectItem_lambda_20116068_operator_call

// @f4 0x14006d800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectItem_lambda_832ad1c3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool EffectItem_lambda_832ad1c3_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EffectItem_lambda_832ad1c3_operator_call

// @f4 0x14006d820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectItem_lambda_832ad1c3_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool EffectItem_lambda_832ad1c3_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EffectItem_lambda_832ad1c3_helper_func_cdecl

// @f4 0x14006d850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectItem_lambda_79e4706a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_79e4706a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_EffectItem_lambda_79e4706a_operator_call

// @f4 0x14006d8a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectItem_lambda_79e4706a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_79e4706a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_EffectItem_lambda_79e4706a_helper_func_cdecl

// @f4 0x14006d920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectItem_lambda_04fde7f1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_04fde7f1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_EffectItem_lambda_04fde7f1_operator_call

// @f4 0x14006d970  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectItem_lambda_04fde7f1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14006d9f0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_EffectSetting {

struct BGSLoadGameBuffer
{
    bool BGSLoadGameBuffer_LoadFormID(uint32_t* value) throw();
    bool LoadFormID(EffectSetting** result);
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId) throw();

bool BGSLoadGameBuffer::LoadFormID(EffectSetting** result)
{
    uint32_t formId = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(&formId);
    *result = dynamic_cast<EffectSetting*>(TESForm_GetFormByNumericID(formId));
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_EffectSetting

// @f4 0x14006da50  shared/misc/GlobalFunc.h:166
namespace ns_ReplaceTagsWithText_EffectItemReplaceTagsFunc {
// ReplaceTagsWithText<EffectItemReplaceTagsFunc> (src: PDB 1.10.155, function name): copies the text into a scrap
// buffer, then rebuilds it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member
// capitalizes the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as
// it is. The functor is a class in an anonymous namespace of the game's source, so the target keeps its placeholder.
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=)
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      EffectItemReplaceTagsFunc and its operator(), the parameter names)


extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};


template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class EffectItemReplaceTagsFunc
{
public:
    // EffectItemReplaceTagsFunc::operator() (src: PDB 1.10.155), local to the game's EffectItem.cpp
    const char* EffectItemReplaceTagsFunc_operator_call(const char* apTag, const char* apMember, const char* apLabel);
};

void ReplaceTagsWithText_EffectItemReplaceTagsFunc(BSString& aInOutText, EffectItemReplaceTagsFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc.EffectItemReplaceTagsFunc_operator_call(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace ns_ReplaceTagsWithText_EffectItemReplaceTagsFunc

// @f4 0x14006dda0  bsmain/Setting.h:992
extern "C" {
    extern void* SettingT_GameSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_GameSettingCollection_InitCollection();
}

struct Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" Coll* SettingT_GameSettingCollection_pCollection;

struct Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    Setting(void* a2, void* a3);
};

Setting::Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(SettingT_GameSettingCollection_vftable)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(this);
    etMemContextS = saved;
}

// @f4 0x14006de70  bscore/bsstring.h:670
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_dtor {
struct Object
{
    void* resource;
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, void* resource, void* context);

void BSStringT_char_1_DynamicMemoryManagementPol_dtor(Object* object)
{
    void* resource = object->resource;
    if (resource != NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, resource, NULL);
        object->resource = NULL;
    }
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_dtor

// @f4 0x14006dee0
namespace ns_EffectItemReplaceTagsFunc_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Pointer to a block on the game heap.
struct EffectItemReplaceTagsFunc
{
    void* cBuffer_pString;

    void EffectItemReplaceTagsFunc_dtor();
};

// Frees the block, if any, and clears the pointer.
void EffectItemReplaceTagsFunc::EffectItemReplaceTagsFunc_dtor()
{
    void* memory = cBuffer_pString;
    if (memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
        cBuffer_pString = 0;
    }
}
}   // namespace ns_EffectItemReplaceTagsFunc_dtor

// @f4 0x14006e150  bscore/bsstring.h:869
extern "C" {
bool __fastcall BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* str, size_t minSize);
}

struct LocalBSStringT {
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    LocalBSStringT& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x14006e150
LocalBSStringT& LocalBSStringT::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_char_1_DynamicMemoryManagementPol_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_char_1_DynamicMemoryManagementPol_Set(this, apStr, 0);
        }
    }
    return *this;
}

// @f4 0x14006e420  bscore/bsstring.h:514
// A string with its length cached in 16 bits; 0xFFFF means it must be measured.
struct CachedString {
    const char* text;
    uint16_t length;
};

// The length of the string.
size_t BSStringT_char_1_DynamicMemoryManagementPol_QLength(CachedString* string)
{
    if (string->length == 0xFFFF)
        return (uint32_t)strlen(string->text);
    return string->length;
}

// @f4 0x14006e450  shared/magic/EffectSetting.h:459
namespace ns_EffectSetting_QMagicItemDescription {
struct EffectSetting;

struct EffectSetting
{
    uint8_t pad0[0x198];
    unsigned char m8; // +0x8
    void QMagicItemDescription();
};

void BGSLocalizedString_QString(void*);

void EffectSetting::QMagicItemDescription()
{
    BGSLocalizedString_QString(&m8);
}
}   // namespace ns_EffectSetting_QMagicItemDescription

// @f4 0x14006e460  shared/magic/EffectSetting.h:270
namespace ns_EffectSetting_QPrimaryAV {
class ActorValueInfo;
struct EffectSetting {
    uint8_t pad0[0xd8];
    ActorValueInfo* data_pPrimaryAV;
    const ActorValueInfo* QPrimaryAV();
};

const ActorValueInfo* EffectSetting::QPrimaryAV()
{
    return data_pPrimaryAV;
}
}   // namespace ns_EffectSetting_QPrimaryAV

// @f4 0x14006e470  shared/magic/EffectItem.h:181
namespace ns_EffectItem_QRawCost {
// EffectItem_QRawCost: float getter at offset 0x18.
// src: reasoned â€” movss getter shape.
class EffectSetting;
struct EffectItem {
    void* f00;
    void* f08;
    EffectSetting* pEffectSetting;
    float fRawCost;
    float QRawCost();
};
float EffectItem::QRawCost() { return fRawCost; }
}   // namespace ns_EffectItem_QRawCost

// @f4 0x14006e480  shared/ai/ActorValue.h:423
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    unsigned int unk170;
};

unsigned int ActorValueInfo_QType(C* self)
{
    return self->unk170;
}

// @f4 0x14006e490  bscore/bsstring.h:813
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_SPrintF {
class BSString;
int BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF(BSString* output, const char* format, va_list args);

// src: the callee formats the argument list and assigns the result to the output string.
int FormatBSString(BSString* output, const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    int length = BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF(output, apFormat, args);
    va_end(args);
    return length;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_SPrintF

// @f4 0x14006e520  bscore/bsstring.h:779
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* output, const char* text, bool flag);

// src: reasoned name
int PrintFormattedV(void* output, char* apFormat, va_list aList)
{
    char pstring[0x1000];

    if (strlen(apFormat) > sizeof(pstring))
        apFormat[sizeof(pstring) - 1] = '\0';

    int result = vsprintf_s(pstring, sizeof(pstring), apFormat, aList);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(output, pstring, false);
    return result;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF

// @f4 0x14006e5a0  bscore/newoverloads.inl:44
namespace ns_ourMemset {
extern "C" void* memset(void*, int, size_t);
void* ourMemset(void* apDest, int aiValue, size_t aCount) { void* q = memset(apDest, aiValue, aCount); return apDest; }
}   // namespace ns_ourMemset

// @f4 0x1429a3910  bscore/bscoremath.h:47
namespace ns_init_DEG_15_EffectItem {
extern float DEG_1_EffectItem;
extern float DEG_15_EffectItem;

// Derives one global setting from another at startup.
void init_DEG_15_EffectItem()
{
    DEG_15_EffectItem = DEG_1_EffectItem * 15.0f;
}
}   // namespace ns_init_DEG_15_EffectItem

// @f4 0x1429a3930  bscore/bscoremath.h:44
namespace ns_init_DEG_1_EffectItem {
extern float DEG_TO_RAD_EffectItem;
extern float DEG_1_EffectItem;

void init_DEG_1_EffectItem()
{
    DEG_1_EffectItem = DEG_TO_RAD_EffectItem;
}
}   // namespace ns_init_DEG_1_EffectItem

// @f4 0x1429a3950  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_EffectItem {
extern unsigned char EmptyIdentifierSC_EffectItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_EffectItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_EffectItem, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_EffectItem

// @f4 0x1429a3960  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_EffectItem {
extern float fHk2BSScaleSC_EffectItem;
extern float fBS2HkScaleSC_EffectItem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_EffectItem()
{
    fBS2HkScaleSC_EffectItem = 1.0f / fHk2BSScaleSC_EffectItem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_EffectItem

// @f4 0x1429a3980  bspathfinding/MovementDefines.h:247
extern float DEG_15_EffectItem;
extern float fMaxAngleToConsiderForwardC_EffectItem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_EffectItem()
{
    fMaxAngleToConsiderForwardC_EffectItem = DEG_15_EffectItem;
}

// @f4 0x1429a39a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_EffectItem {
extern float DEG_1_EffectItem;
extern float fSmallAngleS_EffectItem;

void init_Movement_Constants_fSmallAngleS_EffectItem()
{
    fSmallAngleS_EffectItem = DEG_1_EffectItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_EffectItem

// @f4 0x1429a39c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EffectItem {
extern float DEG_1_EffectItem;
extern float fSmallAngleSpeedS_EffectItem;

void init_Movement_Constants_fSmallAngleSpeedS_EffectItem()
{
    fSmallAngleSpeedS_EffectItem = DEG_1_EffectItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EffectItem

// @f4 0x1429a40a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_EffectItem {
extern float fBS2HkScaleSC_EffectItem;
extern float vBS2HkScaleSC_EffectItem;
extern float vBS2HkScaleSC_m128_f32_1_EffectItem;
extern float vBS2HkScaleSC_m128_f32_2_EffectItem;

void init_bhkConvert_vBS2HkScaleSC_EffectItem()
{
    const float defaultComponent = fBS2HkScaleSC_EffectItem;
    vBS2HkScaleSC_EffectItem = defaultComponent;
    vBS2HkScaleSC_m128_f32_1_EffectItem = defaultComponent;
    vBS2HkScaleSC_m128_f32_2_EffectItem = defaultComponent;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_EffectItem

// @f4 0x1429a40d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_EffectItem {
extern "C" float fHk2BSScaleSC_EffectItem;
extern "C" float vHk2BSScaleSC_EffectItem;
extern "C" float vHk2BSScaleSC_m128_f32_1_EffectItem;
extern "C" float vHk2BSScaleSC_m128_f32_2_EffectItem;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_EffectItem()
{
    float v = fHk2BSScaleSC_EffectItem;
    vHk2BSScaleSC_EffectItem = v;
    vHk2BSScaleSC_m128_f32_1_EffectItem = v;
    vHk2BSScaleSC_m128_f32_2_EffectItem = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_EffectItem

// @f4 0x142b52b70
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
