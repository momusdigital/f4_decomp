// Functions of shared/tesforms/gameplay/BGSStandardSoundDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include "BSSpinLock.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PolymorphicObject.h"
#include "MemoryManager.h"
#include "fields/BGSStandardSoundDef.h"
#include "enums/BSCRC32.h"

// @f4 0x1404c19a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStandardSoundDef_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSStandardSoundDef_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSStandardSoundDef_lambda_3917b636_operator_call

// @f4 0x1404c19f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStandardSoundDef_lambda_4b841932_operator_call {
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

bool BGSStandardSoundDef_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSStandardSoundDef_lambda_4b841932_operator_call

// @f4 0x1404c1ac0  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:95
namespace ns_BGSStandardSoundDef_dtor {
struct BGSStandardSoundDef;

class TESCondition;
struct BGSStandardSoundDef
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* FileA_pBuffer; // +0x18
    uint8_t pad20[0x8];
    int FileA_iSize; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x8];
    TESCondition* pConditions; // +0x40
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSISoundDescriptor_BSIPlaybackCharacteristics_vftable[];
extern unsigned char BGSStandardSoundDef_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSoundDescriptor_dtor(BGSStandardSoundDef*);
void* TESCondition_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void BGSStandardSoundDef_dtor(BGSStandardSoundDef* apArg1)
{
    void* value = apArg1->pConditions;
    apArg1->m0 = BGSStandardSoundDef_vftable;
    if (0 != value)
    {
        TESCondition_dtor(value);
        if (2 != MemoryManager_Instance_uiinitFence)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    apArg1->pConditions = 0;
    apArg1->m30 = BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;
    if ((&apArg1->FileA_pBuffer)[0])
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->FileA_pBuffer);
        apArg1->FileA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->FileA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->FileA_pBuffer);
    BGSSoundDescriptor_dtor(apArg1);
}
}   // namespace ns_BGSStandardSoundDef_dtor

// @f4 0x1404c1b70  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:104
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t BGSSoundOutput_RTTI_Type_Descriptor[];
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern uint64_t TESForm_GetFile(uint64_t, uint32_t);
extern void TESForm_AddCompileIndex(uint64_t, uint64_t);
extern void BGSSoundDescriptor_InitItem(void);
extern void TESCondition_InitItem(uint64_t, uint64_t);

void BGSStandardSoundDef_InitItem(int64_t self,int64_t apOwner)
{
  uint64_t value1;
  int buffer8 [2];

  BGSSoundDescriptor_InitItem();
  buffer8[0] = 0;
  if (((*(int64_t *)&((fields::BGSStandardSoundDef *)self)->pOutputModel != 0) &&
      (buffer8[0] = *(int *)(self + 0x48), buffer8[0] != 0)) && (apOwner != 0)) {
    value1 = TESForm_GetFile((uint64_t)(apOwner), (uint32_t)(0xffffffff));
    TESForm_AddCompileIndex((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = TESForm_GetFormByNumericID((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(BGSSoundOutput_RTTI_Type_Descriptor), (int)(0));
    *(uint64_t *)&((fields::BGSStandardSoundDef *)self)->pOutputModel = value1;
  }
  if (*(int64_t *)&((fields::BGSStandardSoundDef *)self)->pConditions != 0) {
    TESCondition_InitItem((uint64_t)(*(int64_t *)&((fields::BGSStandardSoundDef *)self)->pConditions), (uint64_t)(apOwner));
  }
  return;
}

// @f4 0x1404c1f00  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:75
namespace ns_BGSStandardSoundDef_GetTypeS {
extern int uiStandardSoundDefKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSStandardSoundDef_GetTypeS()
{
    if (uiStandardSoundDefKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiStandardSoundDefKey, "BGSStandardSoundDef", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiStandardSoundDefKey;
}
}   // namespace ns_BGSStandardSoundDef_GetTypeS

// @f4 0x1404c1f40  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:305
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyShift {
struct SoundPlaybackCharacteristics {
    uint64_t unk00;
    uint8_t Data_cFrequencyShift;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyShift(SoundPlaybackCharacteristics* self) {
    return self->Data_cFrequencyShift;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyShift

// @f4 0x1404c1f50  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:306
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyVariance {
struct SoundPlaybackCharacteristics {
    uint64_t unk00;
    uint8_t Data_cFrequencyShift;
    uint8_t Data_cFrequencyVariance;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyVariance(SoundPlaybackCharacteristics* self) {
    return self->Data_cFrequencyVariance;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyVariance

// @f4 0x1404c1f60  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:307
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetPriority {
struct SoundPlaybackCharacteristics {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t Data_ucPriority;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetPriority(SoundPlaybackCharacteristics* self) {
    return self->Data_ucPriority;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetPriority

// @f4 0x1404c1f70  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:308
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuationVariancedB {
struct SoundPlaybackCharacteristics {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t Data_ucPriority;
    uint8_t Data_ucdBStaticAttenuationVariance;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuationVariancedB(SoundPlaybackCharacteristics* self) {
    return self->Data_ucdBStaticAttenuationVariance;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuationVariancedB

// @f4 0x1404c1f80  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:309
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuation {
struct SoundPlaybackCharacteristics {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t Data_usmBStaticAttenuation;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuation(SoundPlaybackCharacteristics* self) {
    return self->Data_usmBStaticAttenuation;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuation

// @f4 0x1404c1f90  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:318
namespace ns_BGSStandardSoundDef_DoGetMaxAudibleDistance {
extern float real_7f7fffff;

struct DynamicAttenuationCharacteristics
{
    virtual void unknown000();
    virtual float GetMaxDistance();
};

struct BGSSoundOutput
{
    uint8_t unknown000[0x28];
    DynamicAttenuationCharacteristics* pAttenuation;
    uint8_t unknown030[0x10];
    uint8_t unknown040;
};

struct BGSStandardSoundDef
{
    uint8_t unknown000[0x48];
    BGSSoundOutput* pOutputModel;
};

float BGSStandardSoundDef_DoGetMaxAudibleDistance(const BGSStandardSoundDef* outer)
{
    BGSSoundOutput* inner = outer->pOutputModel;
    float result = real_7f7fffff;
    if (inner != NULL && (inner->unknown040 & 1) != 0)
    {
        DynamicAttenuationCharacteristics* object = inner->pAttenuation;
        if (object != NULL)
            result = object->GetMaxDistance();
    }
    return result;
}
}   // namespace ns_BGSStandardSoundDef_DoGetMaxAudibleDistance

// @f4 0x1404c1fc0  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:327
namespace ns_BGSStandardSoundDef_DoGetIsLoop {
struct BGSStandardSoundDef {
    uint64_t unk00;
    uint64_t pCategory;
    uint64_t unk10;
    uint64_t FileA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pConditions;
    uint64_t pOutputModel;
    uint32_t uiFlags;
};

bool BGSStandardSoundDef_DoGetIsLoop(const BGSStandardSoundDef* state) {
    return (state->uiFlags & 0x3800) != 0;
}
}   // namespace ns_BGSStandardSoundDef_DoGetIsLoop

// @f4 0x1404c1fe0  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:286
extern int uiStandardSoundDefKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSStandardSoundDef_DoGetType()
{
    if (uiStandardSoundDefKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiStandardSoundDefKey, "BGSStandardSoundDef", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiStandardSoundDefKey;
}

// @f4 0x1404c2020  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:294
namespace ns_BGSStandardSoundDef_DoAudibilityTest {
struct BSISoundOutputModel {
    virtual void v0();
    virtual void DoGetUsesHRTF();
    virtual void DoGetHasSpeakerBias();
    virtual void DoGetSpeakerBias();
    virtual void DoGetAttenuatesWithDistance();
    virtual void DoGetUseDoppler();
    virtual void DoGetUseSoSDelay();
    virtual bool DoGetAudibility();
};

struct BGSSoundOutput {
    char pad[0x20];
    BSISoundOutputModel sub;
};

extern void* pPlayer_2;
bool TESCondition_IsTrue_TESObjectREFR(void* self, void* a, void* b);

class TESCondition;
class BGSStandardSoundDef {
public:
    virtual void v0();
    virtual void DoResolve();
    virtual void DoMultiResolve();
    virtual bool DoAudibilityTest();
    char pad[0x40 - 8];
    TESCondition* ref40;
    BGSSoundOutput* ref48;
};

bool BGSStandardSoundDef::DoAudibilityTest()
{
    if (ref48 && ref48->sub.DoGetAudibility()) {
        if (ref40 && !TESCondition_IsTrue_TESObjectREFR(ref40, pPlayer_2, pPlayer_2))
            return false;
        return true;
    }
    return false;
}
}   // namespace ns_BGSStandardSoundDef_DoAudibilityTest

// @f4 0x1404c23f0  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:277
// The argument reset.  src: traced callee
extern "C" void BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_SetSize(void* a1, int a2);

// The sound argument.  src: reasoned name
struct SoundArg {
    uint8_t m_pad000[8];
    void* m_pField8;   // +0x08
};

// The sound definition's virtual table; slot 1 starts the sound.  src: reasoned name
struct SoundDefVTable {
    void* m_pad000;
    bool (*m_pMethod1)(void* self, void* a2, float a3, void* a4);   // +0x08
};

// The sound definition.  src: RTTI (BGSStandardSoundDef)
struct SoundDef {
    SoundDefVTable* m_pVTable;   // +0x00
};

// Resets the argument and starts the sound.  src: reasoned name
bool BGSStandardSoundDef_DoMultiResolve(SoundDef* self, SoundArg* arg, void* apData)
{
    BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_SetSize(arg, 1);

    void* field8 = arg->m_pField8;
    return self->m_pVTable->m_pMethod1(self, field8, 0.0f, apData);
}

// @f4 0x1404c2440  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:300
namespace ns_BGSStandardSoundDef_DoGetMultiResolves {
class BGSStandardSoundDef;

bool BGSStandardSoundDef_DoGetMultiResolves(const BGSStandardSoundDef*)
{
    return false;
}
}   // namespace ns_BGSStandardSoundDef_DoGetMultiResolves

// @f4 0x1404c2450  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:42
extern unsigned __int64 pPlayer_2;
unsigned char TESCondition_IsTrue_TESObjectREFR(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned char TestConditions(unsigned __int64 auiArg0)
{
	if (auiArg0)
	{
	unsigned char tESObjectREFR = TESCondition_IsTrue_TESObjectREFR(auiArg0, pPlayer_2, pPlayer_2);
	if (!(unsigned char)tESObjectREFR)
	{
	return (unsigned char)tESObjectREFR;
	}
	}
	return 1;
}

// @f4 0x1404c2500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStandardSoundDef_lambda_3489ad1b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSStandardSoundDef_lambda_3489ad1b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSStandardSoundDef_lambda_3489ad1b_operator_call

// @f4 0x1404c2580  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSStandardSoundDef_lambda_a2b94432_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1404c2610  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStandardSoundDef_lambda_1d9efc76_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSStandardSoundDef_lambda_1d9efc76_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStandardSoundDef_lambda_1d9efc76_operator_call

// @f4 0x1404c2630  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSStandardSoundDef_lambda_1d9efc76_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1404c2680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStandardSoundDef_lambda_38ec23ed_operator_call {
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

bool BGSStandardSoundDef_lambda_38ec23ed_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSStandardSoundDef_lambda_38ec23ed_operator_call

// @f4 0x1404c26d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStandardSoundDef_lambda_38ec23ed_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStandardSoundDef_lambda_38ec23ed_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSStandardSoundDef_lambda_38ec23ed_helper_func_cdecl

// @f4 0x1404c2760  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSStandardSoundDef {
struct SoundCreatorMethods;
struct SoundCreator
{
    const SoundCreatorMethods* methods;
};

struct FactoryTable
{
    void* storage;
};

struct FactoryRegistry
{
    uint64_t registrationState;
    FactoryTable soundFactories;
};

extern const SoundCreatorMethods AutoRegisterFactory_vftable_BGSStandardSoundDef; // Base factory methods.
extern const SoundCreatorMethods AutoRegisterCreator_vftable_BGSStandardSoundDef; // Standard sound creator methods.

FactoryRegistry* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(FactoryTable* factories, const uint32_t* key, SoundCreator* const* creator);

SoundCreator* AutoRegisterCreator_ctor_BGSStandardSoundDef(SoundCreator* creator, const uint32_t& arIdentifier)
{
    creator->methods = &AutoRegisterFactory_vftable_BGSStandardSoundDef;
    SoundCreator* factory = creator;
    FactoryRegistry* registry = BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(&registry->soundFactories, &arIdentifier, &factory);
    creator->methods = &AutoRegisterCreator_vftable_BGSStandardSoundDef;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSStandardSoundDef

// @f4 0x1404c27b0  bssystem/bstfactory.h:205
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
extern const void* const AutoRegisterFactory_vftable_BGSStandardSoundDef;

void* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// (constructor): registers the creator under its key with the BGSSoundDescriptor factory manager.
const void** AutoRegisterFactory_BGSStandardSoundDef(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSStandardSoundDef;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSSoundDescriptor()) + 8, key, &self);
    return creator;
}

// @f4 0x1404c28e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSStandardSoundDef {
class BGSSoundDescriptor;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator interface for a record type.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterCreator_scalar_deleting_dtor_BGSStandardSoundDef(IBSTCreator<BGSSoundDescriptor>* creator, uint8_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(creator);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSStandardSoundDef

// @f4 0x1404c2930
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSStandardSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BGSSoundDescriptor>* StandardSoundDefCreator_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSStandardSoundDef

// @f4 0x1404c2980
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSStandardSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BGSSoundDescriptor>* BSTDerivedCreator_BGSStandardSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSStandardSoundDef

// @f4 0x1404c29d0
namespace ns_BGSStandardSoundDef_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class BGSStandardSoundDef
{
public:
    BGSStandardSoundDef* BGSStandardSoundDef_scalar_deleting_dtor(uint32_t flags);
};

void BGSStandardSoundDef_dtor(BGSStandardSoundDef* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BGSStandardSoundDef* BGSStandardSoundDef::BGSStandardSoundDef_scalar_deleting_dtor(uint32_t flags)
{
    BGSStandardSoundDef_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BGSStandardSoundDef_scalar_deleting_dtor

// @f4 0x1404c2a30
namespace ns_BSISoundDescriptor_BSIPlaybackCharacteristics_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSISoundDescriptor_BSIPlaybackCharacteristics_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;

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
}   // namespace ns_BSISoundDescriptor_BSIPlaybackCharacteristics_scalar_deleting_dtor

// @f4 0x1404c2a80
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSStandardSoundDef_SoundPlaybackCharacteristics_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;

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

// @f4 0x1404c2ad0  bscore/BSTArray.inl:602
// vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// An entry of a resource identifier list: file, extension and directory indices.
// BSResource::ID  src: PDB 1.10.155
namespace BSResource {
    struct ID {
        unsigned int uiFile;   // +0x00
        unsigned int uiExt;    // +0x04
        unsigned int uiDir;    // +0x08
    };
}

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>  src: PDB 1.10.155
struct IDArray : BSTArrayHeapAllocator {
    BSTArrayBase base;  // size and the shared add logic
};

// The allocator callback value BSTArrayBase::AddUninitialized works through; it points
// back at the array whose element block it grows.  src: PDB 1.10.155
struct IDArrayFunctor {
    const void* vftable;
    IDArray* allocator;
};

// Appends one entry at the end of the array and returns its index.
// BSTArray<BSResource::ID, BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_BSResource_ID_BSTArrayHeapAllocator_Add(IDArray* array, BSResource::ID* amValue)
{
    unsigned int iAllocSize = array->capacity;

    IDArrayFunctor arFunctor;
    arFunctor.allocator = array;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

    uint32_t result = array->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), iAllocSize,
        sizeof(BSResource::ID));

    BSResource::ID* entry = static_cast<BSResource::ID*>(array->data) + result;
    if (entry != nullptr) {
        entry->uiFile = amValue->uiFile;
        entry->uiExt = amValue->uiExt;
        entry->uiDir = amValue->uiDir;
    }
    return result;
}

// @f4 0x1404c2b40  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSStandardSoundDef {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* Data() {
        return (capacityFlags & 0x80000000) ? &storage : storage.heap;
    }

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[Size];
    } storage;
};

class TESForm;

struct FormSmallArray : BSTSmallArrayHeapAllocator<0x18>, BSTArrayBase {
    uint32_t BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSStandardSoundDef(TESForm* const& form);
};

// Appends form; returns its index.
uint32_t FormSmallArray::BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSStandardSoundDef(TESForm* const& amValue) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    uint32_t index = AddUninitialized(functor, capacityFlags & 0x7fffffff, sizeof(TESForm*));
    new (&static_cast<TESForm**>(Data())[index]) TESForm*(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSStandardSoundDef

// @f4 0x1404c2bb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Create {
class MemoryManager;
class BGSStandardSoundDef;
class BGSSoundDescriptor;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSStandardSoundDef* BGSStandardSoundDef_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSStandardSoundDef* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSStandardSoundDef* BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x58;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSStandardSoundDef_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Create

// @f4 0x1404c2c00  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Destroy {
class BGSStandardSoundDef
{
public:
    virtual ~BGSStandardSoundDef();
};

class BGSStandardSoundDefCreator
{
public:
    void BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Destroy(BGSStandardSoundDef* item);
};

void BGSStandardSoundDefCreator::BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Destroy(BGSStandardSoundDef* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Destroy

// @f4 0x1404c2c20  bsaudio/BSISoundOutputModel.h:66
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void BSISoundOutputModel_GetAudibility(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s7();
    return;
}

// @f4 0x1404c2c30  shared/tesforms/gameplay/BGSSoundOutput.h:242
namespace ns_BGSSoundOutput_GetMaxAudibleDistance {
struct DynamicAttenuationCharacteristics
{
    virtual void unknown000();
    virtual float GetMaxDistance();
};

struct BGSSoundOutput
{
    uint8_t unknown000[0x28];
    DynamicAttenuationCharacteristics* pAttenuation;
    float GetMaxAudibleDistance();
};

extern float real_7f7fffff;

float BGSSoundOutput::GetMaxAudibleDistance()
{
    DynamicAttenuationCharacteristics* child = pAttenuation;
    if (child != 0)
        return child->GetMaxDistance();
    return real_7f7fffff;
}
}   // namespace ns_BGSSoundOutput_GetMaxAudibleDistance

// @f4 0x1404c2c50  shared/tesforms/gameplay/BGSStandardSoundDef.h:78
namespace ns_BGSStandardSoundDef_IsLoop {
struct BGSStandardSoundDef {
    uint64_t unk00;
    uint64_t pCategory;
    uint64_t unk10;
    uint64_t FileA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pConditions;
    uint64_t pOutputModel;
    uint32_t uiFlags;
    bool IsLoop() const;
};

bool BGSStandardSoundDef::IsLoop() const {
    return (uiFlags & 0x3800) != 0;
}
}   // namespace ns_BGSStandardSoundDef_IsLoop

// @f4 0x1404c2c60  shared/tesforms/gameplay/BGSStandardSoundDef.h:224
namespace ns_BGSStandardSoundDef_QBigRumbleSend {
struct BGSStandardSoundDef {
    uint8_t pad0[0x50];
    uint32_t uiFlags;
    uint32_t QBigRumbleSend();
};

uint32_t BGSStandardSoundDef::QBigRumbleSend()
{
    uint8_t high = (uint8_t)(uiFlags >> 28);
    return high & 0xf;
}
}   // namespace ns_BGSStandardSoundDef_QBigRumbleSend

// @f4 0x1404c2c70  shared/tesforms/gameplay/BGSSoundDescriptor.h:105
namespace ns_BGSSoundDescriptor_QCategory {
class BGSSoundCategory;
struct BGSSoundDescriptor {
    uint64_t unk00;
    BGSSoundCategory* pCategory;
    const BGSSoundCategory* QCategory();
};

const BGSSoundCategory* BGSSoundDescriptor::QCategory() {
    return pCategory;
}
}   // namespace ns_BGSSoundDescriptor_QCategory

// @f4 0x1404c2c80  shared/tesforms/gameplay/BGSStandardSoundDef.h:72
namespace ns_BGSStandardSoundDef_QFlags {
struct BGSStandardSoundDef
{
    uint8_t unk00[0x50];
    uint32_t uiFlags; // 0x50
    uint32_t QFlags() const;
};

// Returns the 32-bit field at offset 0x50.
uint32_t BGSStandardSoundDef::QFlags() const
{
    return uiFlags;
}
}   // namespace ns_BGSStandardSoundDef_QFlags

// @f4 0x1404c2c90  shared/tesforms/gameplay/BGSStandardSoundDef.h:51
namespace ns_BGSStandardSoundDef_QOutputModel {
class BGSSoundOutput;
struct BGSStandardSoundDef {
    uint64_t unk00;
    uint64_t pCategory;
    uint64_t unk10;
    uint64_t FileA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pConditions;
    BGSSoundOutput* pOutputModel;
    const BGSSoundOutput* QOutputModel();
};

const BGSSoundOutput* BGSStandardSoundDef::QOutputModel() {
    return pOutputModel;
}
}   // namespace ns_BGSStandardSoundDef_QOutputModel

// @f4 0x1404c2ca0  shared/tesforms/gameplay/BGSStandardSoundDef.h:226
namespace ns_BGSStandardSoundDef_QSidechainSend {
struct BGSStandardSoundDef {
    uint64_t unk00;
    uint64_t pCategory;
    uint64_t unk10;
    uint64_t FileA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pConditions;
    uint64_t pOutputModel;
    uint16_t unk50;
    uint8_t unk52;
    unsigned int QSidechainSend();
};

unsigned int BGSStandardSoundDef::QSidechainSend() {
    return unk52;
}
}   // namespace ns_BGSStandardSoundDef_QSidechainSend

// @f4 0x1404c2cb0  shared/tesforms/gameplay/BGSStandardSoundDef.h:225
namespace ns_BGSStandardSoundDef_QSmallRumbleSend {
struct BGSStandardSoundDef
{
    unsigned __int64 unk00;
    unsigned __int64 pCategory;
    unsigned __int64 unk10;
    unsigned __int64 FileA_pBuffer;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 pConditions;
    unsigned __int64 pOutputModel;
    unsigned short unk50;
    unsigned char unk52;
    unsigned char flags;
    unsigned int QSmallRumbleSend() const;
};

unsigned int BGSStandardSoundDef::QSmallRumbleSend() const
{
    return flags & 0x0fu;
}
}   // namespace ns_BGSStandardSoundDef_QSmallRumbleSend

// @f4 0x1429d0940  bscore/bscoremath.h:47
extern float DEG_1_BGSStandardSoundDef;
extern float real_41700000;
extern float DEG_15_BGSStandardSoundDef;

void init_DEG_15_BGSStandardSoundDef()
{
	DEG_15_BGSStandardSoundDef = real_41700000 * DEG_1_BGSStandardSoundDef;
}

// @f4 0x1429d0960  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSStandardSoundDef {
extern float DEG_TO_RAD_BGSStandardSoundDef;
extern float DEG_1_BGSStandardSoundDef;

void init_DEG_1_BGSStandardSoundDef()
{
    DEG_1_BGSStandardSoundDef = DEG_TO_RAD_BGSStandardSoundDef;
}
}   // namespace ns_init_DEG_1_BGSStandardSoundDef

// @f4 0x1429d0980  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSStandardSoundDef[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStandardSoundDef()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSStandardSoundDef, 0);
}

// @f4 0x1429d0990  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStandardSoundDef {
extern float fHk2BSScaleSC_BGSStandardSoundDef;
extern float fBS2HkScaleSC_BGSStandardSoundDef;

float init_bhkConvert_fBS2HkScaleSC_BGSStandardSoundDef()
{
    fBS2HkScaleSC_BGSStandardSoundDef = 1.0f / fHk2BSScaleSC_BGSStandardSoundDef;
    return 1.0f / fHk2BSScaleSC_BGSStandardSoundDef;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStandardSoundDef

// @f4 0x1429d09b0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSStandardSoundDef;
extern float fMaxAngleToConsiderForwardC_BGSStandardSoundDef;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStandardSoundDef()
{
    fMaxAngleToConsiderForwardC_BGSStandardSoundDef = DEG_15_BGSStandardSoundDef;
}

// @f4 0x1429d09d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSStandardSoundDef {
extern float DEG_1_BGSStandardSoundDef;
extern float fSmallAngleS_BGSStandardSoundDef;

void init_Movement_Constants_fSmallAngleS_BGSStandardSoundDef()
{
    fSmallAngleS_BGSStandardSoundDef = DEG_1_BGSStandardSoundDef;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSStandardSoundDef

// @f4 0x1429d09f0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSStandardSoundDef;
extern float fSmallAngleSpeedS_BGSStandardSoundDef;

void init_Movement_Constants_fSmallAngleSpeedS_BGSStandardSoundDef()
{
    fSmallAngleSpeedS_BGSStandardSoundDef = DEG_1_BGSStandardSoundDef;
}

// @f4 0x1429d0a10  shared/tesforms/gameplay/BGSStandardSoundDef.cpp:35
namespace ns_init_registerBGSSoundDescriptorStandard {
extern uint32_t uiStandardSoundDefKey;
extern void* registerBGSSoundDescriptorStandard;
extern char AutoRegisterFactory_vftable_BGSStandardSoundDef;
extern char AutoRegisterCreator_vftable_BGSStandardSoundDef;
extern char atexit_registerBGSSoundDescriptorStandard;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_BGSSoundDescriptor(Registry* registry);
int atexit_atonexit(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSSoundDescriptorStandard() {
    if (uiStandardSoundDefKey == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiStandardSoundDefKey, "BGSStandardSoundDef", BSCRC32::FORCE_CASE_NONE, 0);
    }
    {
        uint8_t result;
        uint32_t id = uiStandardSoundDefKey;
        registerBGSSoundDescriptorStandard = &AutoRegisterFactory_vftable_BGSStandardSoundDef;
        void* factory = &registerBGSSoundDescriptorStandard;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSSoundDescriptor()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_BGSSoundDescriptor(registry);
        }
    }
    registerBGSSoundDescriptorStandard = &AutoRegisterCreator_vftable_BGSStandardSoundDef;
    return atexit_atonexit(&atexit_registerBGSSoundDescriptorStandard);
}
}   // namespace ns_init_registerBGSSoundDescriptorStandard

// @f4 0x1429d0b10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStandardSoundDef {
extern "C" float fBS2HkScaleSC_BGSStandardSoundDef;
extern "C" float vBS2HkScaleSC_BGSStandardSoundDef;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSStandardSoundDef;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSStandardSoundDef;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSStandardSoundDef()
{
    float v = fBS2HkScaleSC_BGSStandardSoundDef;
    vBS2HkScaleSC_BGSStandardSoundDef = v;
    vBS2HkScaleSC_m128_f32_1_BGSStandardSoundDef = v;
    vBS2HkScaleSC_m128_f32_2_BGSStandardSoundDef = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStandardSoundDef

// @f4 0x1429d0b40  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_BGSStandardSoundDef;
extern "C" float vHk2BSScaleSC_BGSStandardSoundDef;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSStandardSoundDef;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSStandardSoundDef;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSStandardSoundDef()
{
    float v = fHk2BSScaleSC_BGSStandardSoundDef;
    vHk2BSScaleSC_BGSStandardSoundDef = v;
    vHk2BSScaleSC_m128_f32_1_BGSStandardSoundDef = v;
    vHk2BSScaleSC_m128_f32_2_BGSStandardSoundDef = v;
}

// @f4 0x142b6bff0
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

// @f4 0x142b6c080
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BGSSoundDescriptor_vftable;
extern void* registerBGSSoundDescriptorStandard;

void atexit_registerBGSSoundDescriptorStandard()
{
    registerBGSSoundDescriptorStandard = &IBSTCreator_BGSSoundDescriptor_vftable;
}
