// Functions of game/ai/CachedValues in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/Member40_Object.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "fields/CachedValues.h"
#include "types/CachedValueData.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x140e91cb0  game/ai/CachedValues.cpp:81


// BGSSaveFormBuffer  // src: PDB 1.10.155
struct BGSSaveFormBuffer {
  void* vftable;
  char* pBuffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

// BGSSaveGameBuffer::ExpandBuffer  // src: PDB 1.10.155
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* apBuffer, unsigned int auiRequiredSize);

// CachedValueData::SaveGame  // src: PDB 1.10.155
void CachedValueData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
  float fValue = this->fValue;
  unsigned int newPosition = apSaveGameBuffer->iBufferPosition + 4;
  if (newPosition > apSaveGameBuffer->iBufferSize)
    BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
  *(float*)(apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition) = fValue;
  apSaveGameBuffer->iBufferPosition = newPosition;
  bool bDirty = this->bDirty;
  unsigned int finalPosition = newPosition + 1;
  if (finalPosition > apSaveGameBuffer->iBufferSize)
    BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, finalPosition);
  apSaveGameBuffer->pBuffer[apSaveGameBuffer->iBufferPosition] = (char)bDirty;
  apSaveGameBuffer->iBufferPosition = finalPosition;
}


// @f4 0x140e91d30  game/ai/CachedValues.cpp:89
namespace ns_CachedValueData_LoadGame {
struct SaveStream;

void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* data, uint32_t size, uint32_t count);

struct CachedValueData
{
    uint32_t fValue;
    uint8_t bDirty;

    void CachedValueData_LoadGame(SaveStream* stream);
};

// Writes the count and the flag byte to the stream.
void CachedValueData::CachedValueData_LoadGame(SaveStream* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fValue, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bDirty, 1, 1);
}
}   // namespace ns_CachedValueData_LoadGame

// @f4 0x140e91da0  game/ai/CachedValues.cpp:43
namespace ns_CachedValues_ctor {
struct CachedValues;

struct Member30_Object
{
	char data[0x10];
};

struct Member48_Object
{
	char data[0x10];
};

struct Member58_Object
{
	char data[0x8];
};

struct CachedValues
{
	unsigned int fCachedRadius;
	unsigned int fCachedWidth;
	unsigned int fCachedLength;
	unsigned int fCachedForwardLength;
	unsigned int fCachedDPS;
	unsigned int fCachedEyeLevel;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	Member30_Object pActorValueCache;
	Member40_Object k40;
	Member48_Object pPermanentActorValueCache;
	Member58_Object k58;
};

extern unsigned int ActorValue_iFullCacheIndexCounter;
extern unsigned int ActorValue_iPermanentCacheIndexCounter;
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArray_CachedValueData_BSTArrayHeapAllocator_SetSize(void*, unsigned int);

CachedValues* CachedValues_ctor(CachedValues* apThis)
{
	apThis->fCachedRadius = 0xbf800000;
	apThis->fCachedWidth = 0xbf800000;
	apThis->fCachedLength = 0xbf800000;
	apThis->fCachedForwardLength = 0xbf800000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->fCachedDPS = 0xbf800000;
	apThis->fCachedEyeLevel = 0xbf800000;
	BSTArrayHeapAllocator_ctor(&apThis->pActorValueCache);
	BSTArrayBase_ctor(&apThis->k40);
	BSTArrayHeapAllocator_ctor(&apThis->pPermanentActorValueCache);
	BSTArrayBase_ctor(&apThis->k58);
	BSTArray_CachedValueData_BSTArrayHeapAllocator_SetSize(&apThis->pActorValueCache, ActorValue_iFullCacheIndexCounter);
	BSTArray_CachedValueData_BSTArrayHeapAllocator_SetSize(&apThis->pPermanentActorValueCache, ActorValue_iPermanentCacheIndexCounter);
	return apThis;
}
}   // namespace ns_CachedValues_ctor

// @f4 0x140e91e50  game/ai/CachedValues.cpp:51
namespace ns_CachedValues_dtor {
struct CachedValues;
struct Object2;
struct Object3;

struct CachedValues
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void CachedValues_dtor(CachedValues* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m30;
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    Object3* sub2 = (Object3*)&apArg1->m48;
    if (sub2->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub2);
        sub2->m10 = 0;
        if (sub2->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(sub2);
            sub2->m10 = 0;
        }
    }
    BSTArrayBase_dtor(&sub2->m10);
    BSTArrayHeapAllocator_dtor(sub2);
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
}
}   // namespace ns_CachedValues_dtor

// @f4 0x140e91f50  game/ai/CachedValues.cpp:193
namespace ns_CachedValues_Revert {
class CachedValueData;

extern uint32_t ActorValue_iFullCacheIndexCounter;
extern uint32_t ActorValue_iPermanentCacheIndexCounter;

template <class T, class Allocator>
struct BSTArray {
    Allocator allocator;
    uint32_t size;
    bool SetSize(uint32_t count);
};

struct CachedValues {
    float values[5];
    float lastValue;
    uint64_t pad[3];
    BSTArray<CachedValueData, BSTArrayHeapAllocator> arrays[2];

    // src: PDB 1.10.155 (CachedValues::Revert)
    void Revert();
};

void CachedValues::Revert()
{
    values[0] = -1.0f;
    values[1] = -1.0f;
    values[2] = -1.0f;
    values[3] = -1.0f;
    values[4] = -1.0f;
    pad[2] = 0;
    pad[0] = 0;
    pad[1] = 0;
    lastValue = -1.0f;
    CachedValues* self = this;
    if (self->arrays[0].allocator.data) {
        self->arrays[0].allocator.Deallocate();
        self->arrays[0].size = 0;
    }
    self->arrays[0].SetSize(ActorValue_iFullCacheIndexCounter);
    if (self->arrays[1].allocator.data) {
        self->arrays[1].allocator.Deallocate();
        self->arrays[1].size = 0;
    }
    self->arrays[1].SetSize(ActorValue_iPermanentCacheIndexCounter);
}
}   // namespace ns_CachedValues_Revert

// @f4 0x140e91ff0  game/ai/CachedValues.cpp:150
namespace ns_CachedValues_SaveGame {
struct BGSSaveGameBuffer;
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t requiredSize);

struct BGSSaveGameBuffer {
    void* unknown00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    template<class T>
    void Write(T value) {
        const uint32_t end = size + sizeof(value);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<T*>(data + size) = value;
        size = end;
    }
};

typedef TESForm* (*FormLookup)(uint32_t index);
TESForm* ActorValue_FromFullCacheIndex(uint32_t index);
TESForm* ActorValue_FromPermanentCacheIndex(uint32_t index);

struct IndexedValues {
    BSTArrayHeapAllocator storage;
    BSTArrayBase array;
};
void SaveCachedActorValues_ActorValueInfo_cdecl_unsigned_int(BGSSaveGameBuffer*, const IndexedValues*, FormLookup);

class CachedValues {
public:
    float radius, width, length, forwardLength;
    float damagePerSecond, eyeLevel;
    float walkSpeed, runSpeed, jogSpeed, fastWalkSpeed;
    uint32_t booleanValues, flags;
    IndexedValues actorValueCache, permanentActorValueCache;
    void SaveGame(BGSSaveGameBuffer& buffer) const;
};
static_assert(sizeof(CachedValues) == 0x60, "actor cache layout");

// src: CommonLibF4 Actor::currentProcess, AIProcess::cachedValues and CachedValues.h.
// The two callbacks resolve the actor value associated with each cache entry.
void CachedValues::SaveGame(BGSSaveGameBuffer& apSaveGameBuffer) const
{
    apSaveGameBuffer.Write(flags);
    apSaveGameBuffer.Write(booleanValues);
    apSaveGameBuffer.Write(radius);
    apSaveGameBuffer.Write(width);
    apSaveGameBuffer.Write(length);
    apSaveGameBuffer.Write(forwardLength);
    apSaveGameBuffer.Write(damagePerSecond);
    apSaveGameBuffer.Write(eyeLevel);
    apSaveGameBuffer.Write(walkSpeed);
    apSaveGameBuffer.Write(runSpeed);
    apSaveGameBuffer.Write(jogSpeed);
    apSaveGameBuffer.Write(fastWalkSpeed);
    SaveCachedActorValues_ActorValueInfo_cdecl_unsigned_int(&apSaveGameBuffer, &actorValueCache, ActorValue_FromFullCacheIndex);
    SaveCachedActorValues_ActorValueInfo_cdecl_unsigned_int(&apSaveGameBuffer, &permanentActorValueCache, ActorValue_FromPermanentCacheIndex);
}
}   // namespace ns_CachedValues_SaveGame

// @f4 0x140e92220  game/ai/CachedValues.cpp:172
namespace ns_CachedValues_LoadGame {
struct BGSLoadFormBuffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void LoadCachedActorValues_BGSLoadFormBuffer_BSTArray(void*,bool);};struct Part{void* p0;void*p8;void*p10;};struct CachedValues{unsigned f0;unsigned f4;unsigned f8;unsigned fc;unsigned f10;unsigned f14;unsigned f18;unsigned f1c;unsigned f20;unsigned f24;unsigned f28;unsigned f2c;Part p30,p48;void CachedValues_LoadGame(BGSLoadFormBuffer*);};
void CachedValues::CachedValues_LoadGame(BGSLoadFormBuffer*apLoadGameBuffer){apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f2c,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f28,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f0,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f4,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f8,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fc,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f10,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f14,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f18,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f1c,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f20,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f24,4,4);apLoadGameBuffer->LoadCachedActorValues_BGSLoadFormBuffer_BSTArray(&p30,true);apLoadGameBuffer->LoadCachedActorValues_BGSLoadFormBuffer_BSTArray(&p48,false);}
}   // namespace ns_CachedValues_LoadGame

// @f4 0x140e92380  game/ai/CachedValues.cpp:263
struct CachedValues_SetActorValueDirty_Slot
{
    uint32_t unk00;
    bool     dirty; // 0x04
};

struct CachedValues_SetActorValueDirty_Item
{
    uint8_t unk000[0x17c];
    int32_t slot; // 0x17c
};

// Reasoned: marks the item's slot dirty (slots at 0x30) when it has one.
struct CachedValues_SetActorValueDirty_Table
{
    void CachedValues_SetActorValueDirty(const CachedValues_SetActorValueDirty_Item* item);

    uint8_t        unk00[0x30];
    CachedValues_SetActorValueDirty_Slot* slots; // 0x30
};

void CachedValues_SetActorValueDirty_Table::CachedValues_SetActorValueDirty(const CachedValues_SetActorValueDirty_Item* item)
{
    int32_t slot = item->slot;
    if (slot >= 0)
        slots[(uint32_t)slot].dirty = true;
}

// @f4 0x140e923a0  game/ai/CachedValues.cpp:297
struct CachedValues_IsPermanentActorValueDirty_Slot
{
    uint32_t unk00;
    bool     dirty; // 0x04
};

struct CachedValues_IsPermanentActorValueDirty_Item
{
    uint8_t unk000[0x180];
    int32_t slot; // 0x180
};

// Reasoned: whether the item's slot (slots at 0x48) is dirty (false without a slot).
struct CachedValues_IsPermanentActorValueDirty_Table
{
    bool CachedValues_IsPermanentActorValueDirty(const CachedValues_IsPermanentActorValueDirty_Item* item) const;

    uint8_t             unk00[0x48];
    CachedValues_IsPermanentActorValueDirty_Slot* slots; // 0x48
};

bool CachedValues_IsPermanentActorValueDirty_Table::CachedValues_IsPermanentActorValueDirty(const CachedValues_IsPermanentActorValueDirty_Item* item) const
{
    int32_t slot = item->slot;
    if (slot >= 0)
        return slots[(uint32_t)slot].dirty;
    return false;
}

// @f4 0x140e923c0  game/ai/CachedValues.cpp:305
struct CachedValues_SetPermanentActorValueDirty_Slot
{
    uint32_t unk00;
    bool     dirty; // 0x04
};

struct CachedValues_SetPermanentActorValueDirty_Item
{
    uint8_t unk000[0x180];
    int32_t slot; // 0x180
};

// Reasoned: marks the item's slot dirty (slots at 0x48) when it has one.
struct CachedValues_SetPermanentActorValueDirty_Table
{
    void CachedValues_SetPermanentActorValueDirty(const CachedValues_SetPermanentActorValueDirty_Item* item);

    uint8_t        unk00[0x48];
    CachedValues_SetPermanentActorValueDirty_Slot* slots; // 0x48
};

void CachedValues_SetPermanentActorValueDirty_Table::CachedValues_SetPermanentActorValueDirty(const CachedValues_SetPermanentActorValueDirty_Item* item)
{
    int32_t slot = item->slot;
    if (slot >= 0)
        slots[(uint32_t)slot].dirty = true;
}

// @f4 0x140e923e0  game/ai/CachedValues.cpp:219
// The indexed argument; only the signed index is read.  src: reasoned name
struct LookupArg {
    uint8_t m_pad00[0x17c];
    int32_t m_index17c;  // +0x17c
};

// One eight-byte slot of the value table.  src: reasoned name
struct ValueSlot {
    float m_value0;      // +0x00
    uint32_t m_unused4;  // +0x04
};

// The object holding the value table.  src: reasoned name
struct ValueOwner {
    uint8_t m_pad00[0x30];
    ValueSlot* m_slots30;  // +0x30
};

// src: reasoned name — returns the slot selected by the argument's index, or 0.
float CachedValues_GetCachedActorValue(ValueOwner* self, LookupArg* arg)
{
    int32_t index = arg->m_index17c;
    if (index >= 0)
    {
        uint32_t slot = (uint32_t)index;
        return self->m_slots30[slot].m_value0;
    }

    return 0.0f;
}

// @f4 0x140e92400  game/ai/CachedValues.cpp:230
namespace ns_CachedValues_GetCachedActorValue_float {
// An actor value.  src: modding community (Buffout 4 PDB)
class ActorValueInfo {
public:
    uint8_t pad000[0x17C];
    uint32_t cacheIndex;  // src: reasoned
};

// One cached value and whether it must be worked out again.  src: reasoned
struct CachedValue {
    float value;
    bool dirty;
};

// Actor values kept between frames.  src: modding community (Buffout 4 PDB)
class CachedValues {
public:
    bool GetCachedActorValue(ActorValueInfo& info, float& value);

    uint8_t pad00[0x30];
    CachedValue* values;  // src: reasoned
};

// Gives the cached value; true when it is still good.  src: modding community (Buffout 4 PDB)
bool CachedValues::GetCachedActorValue(ActorValueInfo& arInfo, float& arfValue)
{
    CachedValue& cached = values[arInfo.cacheIndex];
    arfValue = cached.value;
    return !cached.dirty;
}
}   // namespace ns_CachedValues_GetCachedActorValue_float

// @f4 0x140e92430  game/ai/CachedValues.cpp:242
void CachedValues_SetCachedActorValue(char* self, const char* info, float val) {
    int32_t idx = *(const int32_t*)(info + 0x17C);
    if (idx >= 0) {
        *(float*)(*(char* *)&((fields::CachedValues *)self)->pActorValueCache_pBuffer + (uint32_t)idx * 8ULL) = val;
        (*(char* *)&((fields::CachedValues *)self)->pActorValueCache_pBuffer)[(uint32_t)idx * 8ULL + 4] = 0;
    }
}

// @f4 0x140e92460  game/ai/CachedValues.cpp:274
struct CachedValues_GetCachedPermanentActorValue_Slot
{
    float    value;
    uint32_t unk04;
};

struct CachedValues_GetCachedPermanentActorValue_Item
{
    uint8_t unk000[0x180];
    int32_t slot; // 0x180
};

// Reasoned: the value of the item's slot (slots at 0x48), or 0.
struct CachedValues_GetCachedPermanentActorValue_Table
{
    float CachedValues_GetCachedPermanentActorValue(const CachedValues_GetCachedPermanentActorValue_Item* item) const;

    uint8_t             unk00[0x48];
    CachedValues_GetCachedPermanentActorValue_Slot* slots; // 0x48
};

float CachedValues_GetCachedPermanentActorValue_Table::CachedValues_GetCachedPermanentActorValue(const CachedValues_GetCachedPermanentActorValue_Item* item) const
{
    int32_t slot = item->slot;
    if (slot >= 0)
        return slots[(uint32_t)slot].value;
    return 0.0f;
}

// @f4 0x140e92480  game/ai/CachedValues.cpp:285
namespace ns_CachedValues_GetCachedPermanentActorValue_float {
// An actor value.  src: modding community (Buffout 4 PDB)
class ActorValueInfo {
public:
    uint8_t pad000[0x180];
    uint32_t cacheIndex;  // src: reasoned
};

// One cached value and whether it must be worked out again.  src: reasoned
struct CachedValue {
    float value;
    bool dirty;
};

// Actor values kept between frames.  src: modding community (Buffout 4 PDB)
class CachedValues {
public:
    bool GetCachedPermanentActorValue(ActorValueInfo& info, float& value);

    uint8_t pad00[0x48];
    CachedValue* values;  // src: reasoned
};

// Gives the cached value; true when it is still good.  src: modding community (Buffout 4 PDB)
bool CachedValues::GetCachedPermanentActorValue(ActorValueInfo& arInfo, float& arfValue)
{
    CachedValue& cached = values[arInfo.cacheIndex];
    arfValue = cached.value;
    return !cached.dirty;
}
}   // namespace ns_CachedValues_GetCachedPermanentActorValue_float

// @f4 0x140e924b0  game/ai/CachedValues.cpp:316
namespace ns_CachedValues_SetCachedPermanentActorValue {
struct CachedValue
{
  float value;
  uint8_t flag;
};

void CachedValues_SetCachedPermanentActorValue(int64_t self,int64_t arInfo,float afValue)
{
  uint32_t value1;
  CachedValue* slot;
  uint8_t* flag;

  value1 = *(uint32_t *)(arInfo + 0x180);
  if ((int)value1 < 0) return;
  slot = *(CachedValue * *)&((fields::CachedValues *)self)->pPermanentActorValueCache_pBuffer + value1;
  flag = &slot->flag;
  slot->value = afValue;
  *flag = 0;
  return;
}
}   // namespace ns_CachedValues_SetCachedPermanentActorValue

// @f4 0x140e924e0  game/ai/CachedValues.cpp:327
struct CachedValues_ClearCachedActorValues_Struct {
    uint64_t unk00[6];
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
};

extern "C" void CachedValues_ClearCachedActorValues(CachedValues_ClearCachedActorValues_Struct* self)
{
    uint32_t i = 0;
    if (self->unk40 > 0) {
        do {
            uint8_t* p = reinterpret_cast<uint8_t*>(self->unk30);
            p[static_cast<uint64_t>(i) * 8 + 4] = 1;
            ++i;
        } while (i < self->unk40);
    }
    uint32_t j = 0;
    if (self->unk58 > 0) {
        do {
            uint8_t* p = reinterpret_cast<uint8_t*>(self->unk48);
            p[static_cast<uint64_t>(j) * 8 + 4] = 1;
            ++j;
        } while (j < self->unk58);
    }
}

// @f4 0x140e92530  game/ai/CachedValues.cpp:126
namespace ns_LoadCachedActorValues {
class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t formId);
};

class ActorValueInfo : public TESForm {
};


struct CachedValueData {
    float value;
    bool flag;
};

namespace {

// src: PC_PDB_2019 0x140e92530
void LoadCachedActorValues(BGSLoadFormBuffer* apLoadGameBuffer, BSTArray<CachedValueData, BSTArrayHeapAllocator>& arArray, bool abFull) {
    uint32_t uisavedCacheSize = 0;
    apLoadGameBuffer->LoadDataEndian(&uisavedCacheSize, 4, 4);
    for (uint32_t i = 0; i < uisavedCacheSize; ++i) {
        uint32_t formId = 0;
        apLoadGameBuffer->LoadFormID(formId);
        ActorValueInfo* actorValue = dynamic_cast<ActorValueInfo*>(TESForm::GetFormByNumericID(formId));
        CachedValueData data;
        data.value = 0.0f;
        data.flag = true;
        apLoadGameBuffer->LoadDataEndian(&data.value, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&data.flag, 1, 1);
        if (actorValue) {
            uint32_t index = abFull ? *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(actorValue) + 0x17c)
                                    : *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(actorValue) + 0x180);
            if (static_cast<int>(index) >= 0) {
                CachedValueData* slot = &static_cast<CachedValueData*>(arArray.data)[index];
                slot->flag = data.flag;
                slot->value = data.value;
            }
        }
    }
}

}  // namespace
}   // namespace ns_LoadCachedActorValues

// @f4 0x140e92670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CachedValues_lambda_0862fbf3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CachedValues_lambda_0862fbf3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CachedValues_lambda_0862fbf3_operator_call

// @f4 0x140e92700  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CachedValues_lambda_4275883e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CachedValues_lambda_4275883e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CachedValues_lambda_4275883e_operator_call

// @f4 0x140e92720  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool CachedValues_lambda_4275883e_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140e92750  game/ai/CachedValues.cpp:110
namespace ns_SaveCachedActorValues_ActorValueInfo_cdecl_unsigned_int {
// src: PDB 1.10.155 (the function's name and template argument, in the comment above it, and its parameter and
// local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)


// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overloads
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, float 0x1400088c0, bool 0x140006c00; SaveSimpleData<unsigned int>
// 0x140041a70, SaveSimpleData<float> 0x1400086d0, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};


// src: PDB 1.10.155 (base)
class ActorValueInfo : public TESForm
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
};


void SaveCachedActorValues_ActorValueInfo_cdecl_unsigned_int(BGSSaveFormBuffer* apSaveGameBuffer, BSTArray<CachedValueData, BSTArrayHeapAllocator>& arArray,
                   const ActorValueInfo* (&arConvertFn)(unsigned int));

// `anonymous namespace'::SaveCachedActorValues<ActorValueInfo const * __cdecl(unsigned int)> of CachedValues.cpp
// (src: PDB 1.10.155): a function template's instance in that file's anonymous namespace, whose name neither a template
// nor a plain function here can reproduce, so it is written as this one instance under its placeholder name.
// Saves the number of cached values, then for each the actor value its index converts to, the value and whether it is
// out of date. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void SaveCachedActorValues_ActorValueInfo_cdecl_unsigned_int(BGSSaveFormBuffer* apSaveGameBuffer, BSTArray<CachedValueData, BSTArrayHeapAllocator>& arArray,
                   const ActorValueInfo* (&arConvertFn)(unsigned int))
{
    unsigned int uiavCacheSize = arArray.GetSize();
    apSaveGameBuffer->SaveData(&uiavCacheSize, sizeof(uiavCacheSize), 0);
    for (unsigned int i = 0; i < uiavCacheSize; ++i)
    {
        apSaveGameBuffer->SaveFormID(arConvertFn(i), 0);
        const CachedValueData& value = arArray[i];
        apSaveGameBuffer->SaveData(&value.fValue, sizeof(value.fValue), 0);
        apSaveGameBuffer->SaveData(&value.bDirty, sizeof(value.bDirty), 0);
    }
}
}   // namespace ns_SaveCachedActorValues_ActorValueInfo_cdecl_unsigned_int

// @f4 0x140e92830  bscore/BSTArray.inl:43
namespace ns_BSTArray_CachedValueData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CachedValueData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CachedValueData_BSTArrayHeapAllocator_ctor

// @f4 0x140e92860  bscore/BSTArray.inl:155
namespace ns_BSTArray_CachedValueData_BSTArrayHeapAllocator_dtor {
struct CachedValueData;  // CachedValueData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CachedValueData, BSTArrayHeapAllocator>
struct CachedValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CachedValueData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CachedValueDataArray::BSTArray_CachedValueData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CachedValueData_BSTArrayHeapAllocator_dtor

// @f4 0x140e928c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CachedValueData_BSTArrayHeapAllocator_Clear {
struct CachedValueData;  // CachedValueData

// BSTArray<CachedValueData, BSTArrayHeapAllocator>
struct CachedValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CachedValueDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CachedValueData_BSTArrayHeapAllocator_Clear

// @f4 0x140e92980  bscore/BSTArray.inl:380
namespace ns_BSTArray_CachedValueData_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x140e92980
// BSTArray<CachedValueData, BSTArrayHeapAllocator>::SetSize

struct CachedValueData {
    float value;
    bool dirty;
    CachedValueData() : value(0), dirty(true) {}
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, unsigned int auiNewCount, unsigned int auiCopyCount,
                   unsigned int auiGapIndex, unsigned int auiGapSize, unsigned int auiItemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void DestructItems(const unsigned int& auiStart, unsigned int auiCount) {}
    void ConstructDefaultItems(unsigned int start, unsigned int count) {
        T* current = static_cast<T*>(data) + start;
        for (unsigned index = 0; index < count; ++index, ++current)
            new (current) T;
    }
};

template <>
bool BSTArray<CachedValueData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0)
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(CachedValueData));
        else
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(CachedValueData));
        if (bResult)
            ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace ns_BSTArray_CachedValueData_BSTArrayHeapAllocator_SetSize

// @f4 0x142aa9670  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CachedValues {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CachedValues();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CachedValues()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CachedValues);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CachedValues

// @f4 0x142be0060
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CachedValues {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CachedValues()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CachedValues
