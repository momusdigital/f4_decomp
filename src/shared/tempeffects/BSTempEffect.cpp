// Functions of shared/tempeffects/BSTempEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>
#include "shared/Member28_Object.h"
#include "shared/Writer.h"
#include "types/TESObjectCELL.h"
#include "types/NiRTTI.h"
#include "types/BSTempEffect.h"
#include "enums/TEMP_EFFECT_TYPE.h"

// @f4 0x14072e410  shared/tempeffects/BSTempEffect.cpp:55
namespace ns_ITempEffectFactory_GetFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t bTempEffectFactoriesInitialized;
extern "C" uint64_t pTempEffectFactoriesA[12];

extern "C" void* ITempEffectFactory_GetFactory(uint8_t aucType)
{
    if (bTempEffectFactoriesInitialized == 0) {
        memset_2(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    if (aucType < 0xC) {
        return reinterpret_cast<void*>(pTempEffectFactoriesA[aucType]);
    }
    return nullptr;
}
}   // namespace ns_ITempEffectFactory_GetFactory

// @f4 0x14072e470  shared/tempeffects/BSTempEffect.cpp:70
namespace ns_ITempEffectFactory_RegisterFactory {
class ITempEffectFactory;
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t bTempEffectFactoriesInitialized;
extern "C" void* pTempEffectFactoriesA;

extern "C" void ITempEffectFactory_RegisterFactory(uint8_t aucType, ITempEffectFactory* apFactory)
{
    if (bTempEffectFactoriesInitialized == 0) {
        memset_2(&pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    if (aucType < 0xC) {
        reinterpret_cast<void**>(&pTempEffectFactoriesA)[aucType] = apFactory;
    }
}
}   // namespace ns_ITempEffectFactory_RegisterFactory

// @f4 0x14072e4d0  shared/tempeffects/BSTempEffect.cpp:80
namespace ns_ITempEffectFactory_UnregisterFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t bTempEffectFactoriesInitialized;
extern "C" uint8_t pTempEffectFactoriesA;

extern "C" void ITempEffectFactory_UnregisterFactory(uint8_t aucType)
{
    if (bTempEffectFactoriesInitialized == 0) {
        memset_2(&pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    if (aucType < 0xC) {
        *reinterpret_cast<uint64_t*>(&pTempEffectFactoriesA + aucType * 8) = 0;
    }
}
}   // namespace ns_ITempEffectFactory_UnregisterFactory

// @f4 0x14072e530  shared/tempeffects/BSTempEffect.cpp:105
namespace ns_BSTempEffect_ctor {
struct BSTempEffect
{
	void** pVtable;
	char pad08[0x8];
	unsigned int fLifetime;
	char pad14[0x4];
	unsigned __int64 pCell;
	unsigned int fAge;
	unsigned char bInitialized;
	char pad25[0x3];
	unsigned int uiEffectID;
};
extern void* BSTempEffect_vftable[];
void NiObject_ctor(BSTempEffect* apThis);

BSTempEffect* BSTempEffect_ctor(BSTempEffect* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = BSTempEffect_vftable;
	apThis->fLifetime = 0;
	apThis->pCell = 0;
	apThis->fAge = 0;
	apThis->bInitialized = 0;
	apThis->uiEffectID = 0;
	return apThis;
}
}   // namespace ns_BSTempEffect_ctor

// @f4 0x14072e570  shared/tempeffects/BSTempEffect.cpp:115
namespace ns_BSTempEffect_ctor_TESObjectCELL {
struct BSTempEffect;

struct BSTempEffect
{
	void** pVtable;
	char pad08[0x8];
	float fLifetime;
	char pad14[0x4];
	unsigned __int64 pCell;
	unsigned int fAge;
	unsigned char bInitialized;
	char pad25[0x3];
	unsigned int uiEffectID;
};

extern unsigned int BSTempEffect_uiNextID;
extern void* BSTempEffect_vftable[];
void NiObject_ctor();

BSTempEffect* BSTempEffect_ctor_TESObjectCELL(BSTempEffect* apThis, unsigned __int64 apCell, float afLifetime)
{
	NiObject_ctor();
	apThis->pCell = apCell;
	apThis->fLifetime = afLifetime;
	apThis->fAge = 0;
	apThis->bInitialized = 0;
	apThis->pVtable = BSTempEffect_vftable;
	apThis->uiEffectID = BSTempEffect_uiNextID;
	BSTempEffect_uiNextID = (BSTempEffect_uiNextID + 1) == 0xffffffff ? 1 : (BSTempEffect_uiNextID + 1);
	return apThis;
}
}   // namespace ns_BSTempEffect_ctor_TESObjectCELL

// @f4 0x14072e5f0  shared/tempeffects/BSTempEffect.cpp:125
namespace ns_BSTempEffect_dtor {
// src: RTTI
struct NiRefObject {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

extern uint32_t NiRefObject_ms_uiObjects;
extern void* NiRefObject_vftable;

void BSTempEffect_dtor(NiRefObject* object)
{
    object->unk18 = 0;
    object->unk10 = 0;
    object->unk20 = 0;
    object->unk24 = 0;
    object->vtable = &NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSTempEffect_dtor

// @f4 0x14072e620  shared/tempeffects/BSTempEffect.cpp:136
namespace ns_BSTempEffect_Update {
// Ages the effect by the elapsed time; whether it is still within its lifetime.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiObject)
// src: RTTI (BSTempEffect); the fields are named in our own words
class BSTempEffect : public NiObject
{
public:
    bool Update(float elapsed);

    float lifetime;   // 010
    unsigned char unknown014[0xC];
    float age;        // 020
};

bool BSTempEffect::Update(float afTimeDelta)
{
    age += afTimeDelta;
    return !(age > lifetime);
}
}   // namespace ns_BSTempEffect_Update

// @f4 0x14072e640  shared/tempeffects/BSTempEffect.cpp:210
namespace ns_BSTempEffect_Get3D {
class BSTempEffect;

int BSTempEffect_Get3D(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_Get3D

// @f4 0x14072e650  shared/tempeffects/BSTempEffect.cpp:161
namespace ns_BSTempEffect_SaveGame {
struct BSTempEffect
{
    uint64_t unk00;
    uint64_t unk08;
    float    fLifetime;
    uint64_t pCell;
    float    fAge;
    uint8_t  bInitialized;
    uint32_t uiEffectID;
};

void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

static inline void WriterFloat(Writer* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

static inline void WriterByte(Writer* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

static inline void WriterUInt32(Writer* writer, uint32_t value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(uint32_t*)&writer->data[writer->used] = value;
    writer->used = end;
}

void BSTempEffect_SaveGame(BSTempEffect* location, Writer* apSaveGameBuffer)
{
    WriterFloat(apSaveGameBuffer, location->fLifetime);
    WriterFloat(apSaveGameBuffer, location->fAge);
    WriterByte(apSaveGameBuffer, location->bInitialized);
    WriterUInt32(apSaveGameBuffer, location->uiEffectID);
}
}   // namespace ns_BSTempEffect_SaveGame

// @f4 0x14072e730  shared/tempeffects/BSTempEffect.cpp:173
namespace ns_BSTempEffect_LoadGame {
struct BSTempEffect;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct BSTempEffect
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BSTempEffect_LoadGame(BSTempEffect* apThis, unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k20, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k24, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k28, 4, 4);
}
}   // namespace ns_BSTempEffect_LoadGame

// @f4 0x14072e7b0  shared/tempeffects/BSTempEffect.cpp:183
// Does nothing (an empty override or callback).
void BSTempEffect_FinishLoadGame()
{
}

// @f4 0x14072e7c0  shared/tempeffects/BSTempEffect.cpp:146
namespace ns_BSTempEffect_CreateEffectForLoadGame {
class ITempEffectFactory {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Create() = 0;
};
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

extern uint8_t bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];

uint64_t BSTempEffect_CreateEffectForLoadGame(uint32_t aeType)
{
    const uint8_t value101 = bTempEffectFactoriesInitialized;
    if (!(value101 != 0)) {
        memset_2(reinterpret_cast<uintptr_t>(pTempEffectFactoriesA), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x60));
        bTempEffectFactoriesInitialized = 1;
    }
    if (!(static_cast<uint8_t>(aeType) >= 12)) {
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(pTempEffectFactoriesA) + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(aeType))) * 8));
        if (!(value571 == 0)) {
            const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value571);
            return reinterpret_cast<ITempEffectFactory*>(value571)->Create();
        } else {
            return static_cast<uint64_t>(0);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace ns_BSTempEffect_CreateEffectForLoadGame

// @f4 0x14072e830  shared/tempeffects/BSTempEffect.cpp:189
namespace ns_BSTempEffect_IsInterfaceEffect {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool BSTempEffect_IsInterfaceEffect(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace ns_BSTempEffect_IsInterfaceEffect

// @f4 0x14072e840  shared/tempeffects/BSTempEffect.cpp:201
namespace ns_BSTempEffect_GetStackable {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool BSTempEffect_GetStackable(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace ns_BSTempEffect_GetStackable

// @f4 0x14072e850  shared/tempeffects/BSTempEffect.cpp:206
namespace ns_BSTempEffect_GetStackableMatch {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool BSTempEffect_GetStackableMatch(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace ns_BSTempEffect_GetStackableMatch

// @f4 0x14072e860  shared/tempeffects/BSTempEffect.cpp:196
// Does nothing (an empty override or callback).
void BSTempEffect_Push()
{
}

// @f4 0x14072e870  shared/tempeffects/BSTempEffect.cpp:197
// Does nothing (an empty override or callback).
void BSTempEffect_Pop()
{
}

// @f4 0x14072e880  shared/tempeffects/BSTempEffect.cpp:217


void BSTempEffect::HandleDeferredDelete()
{
	pCell = 0;
	HandleDeferredDeleteImpl();
}

// @f4 0x14072e8a0  bsresource/BSResourceEntryDB.h:971
void* BSTempEffect_lambda_36026d71_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14072e8b0  bsresource/BSResourceEntryDB.h:971
void BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB(void*);

void BSTempEffect_lambda_36026d71_operator_call(void* apArg1)
{
    BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB(*(void**)apArg1);
}

// @f4 0x14072e8c0  bsresource/BSResourceEntryDB.h:971
void* BSTempEffect_lambda_d22cca8f_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14072e8d0  bsresource/BSResourceEntryDB.h:971
void BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility(void*);

void BSTempEffect_lambda_d22cca8f_operator_call(void* apArg1)
{
    BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility(*(void**)apArg1);
}

// @f4 0x14072e8e0  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char ConcreteTempEffectFactory_BSTempEffect_1_vftable[];
extern unsigned char bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern void* pTempEffectFactoriesA_1;
void memset_2(void*, int, int);

void* ConcreteTempEffectFactory_BSTempEffect_1_ctor(Object* __restrict apArg1)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffect_1_vftable;
    if (!bTempEffectFactoriesInitialized)
    {
        memset_2(pTempEffectFactoriesA, 0, 0x60 + 0);
        bTempEffectFactoriesInitialized = 1;
        pTempEffectFactoriesA_1 = apArg1;
        return apArg1;
    }
    pTempEffectFactoriesA_1 = apArg1;
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_ctor

// @f4 0x14072e940  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_ctor {
extern "C" void* ConcreteTempEffectFactory_BSTempEffect_4_vftable;
extern "C" void memset_2(void* dst, int value, size_t size);
extern "C" char bTempEffectFactoriesInitialized;
extern "C" char pTempEffectFactoriesA;
extern "C" void* pTempEffectFactoriesA_4;

struct ConcreteTempEffectFactory {
    void* vtable;
};

extern "C" ConcreteTempEffectFactory* ConcreteTempEffectFactory_BSTempEffect_4_ctor(ConcreteTempEffectFactory* self)
{
    if (bTempEffectFactoriesInitialized == 0) {
        self->vtable = &ConcreteTempEffectFactory_BSTempEffect_4_vftable;
        memset_2(&pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
        pTempEffectFactoriesA_4 = self;
    } else {
        self->vtable = &ConcreteTempEffectFactory_BSTempEffect_4_vftable;
        pTempEffectFactoriesA_4 = self;
    }
    return self;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_ctor

// @f4 0x14072e9a0  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char ConcreteTempEffectFactory_BSTempEffect_5_vftable[];
extern unsigned char bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern void* pTempEffectFactoriesA_5;
void memset_2(void*, int, int);

void* ConcreteTempEffectFactory_BSTempEffect_5_ctor(Object* __restrict apArg1)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffect_5_vftable;
    if (!bTempEffectFactoriesInitialized)
    {
        memset_2(pTempEffectFactoriesA, 0, 0x60 + 0);
        bTempEffectFactoriesInitialized = 1;
        pTempEffectFactoriesA_5 = apArg1;
        return apArg1;
    }
    pTempEffectFactoriesA_5 = apArg1;
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_ctor

// @f4 0x14072ea00  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char ConcreteTempEffectFactory_BSTempEffect_7_vftable[];
extern unsigned char bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern void* pTempEffectFactoriesA_7;
void memset_2(void*, int, int);

void* ConcreteTempEffectFactory_BSTempEffect_7_ctor(Object* __restrict apArg1)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffect_7_vftable;
    if (!bTempEffectFactoriesInitialized)
    {
        memset_2(pTempEffectFactoriesA, 0, 0x60 + 0);
        bTempEffectFactoriesInitialized = 1;
        pTempEffectFactoriesA_7 = apArg1;
        return apArg1;
    }
    pTempEffectFactoriesA_7 = apArg1;
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_ctor

// @f4 0x14072ea60  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_dtor {
extern unsigned char bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern unsigned char pTempEffectFactoriesA_1[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffect_1_vftable[];
extern unsigned char ITempEffectFactory_vftable[];
void* memset(void*, int, size_t);

void ConcreteTempEffectFactory_BSTempEffect_1_dtor(void* __restrict apArg1)
{
    void* __restrict lValue = ConcreteTempEffectFactory_BSTempEffect_1_vftable;
    *(void**)apArg1 = lValue;
    if (bTempEffectFactoriesInitialized == 0)
    {
        memset(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    lValue = ITempEffectFactory_vftable;
    *(void**)pTempEffectFactoriesA_1 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_dtor

// @f4 0x14072eab0  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_dtor {
// The vtable installed first, from the inlined construction of the concrete
// factory.  src: RTTI (??_7?$ConcreteTempEffectFactory@VBSTempEffect@@$03@@6B@)
extern char ConcreteTempEffectFactory_BSTempEffect_4_vftable[];
// The interface vtable installed last.  src: RTTI (??_7ITempEffectFactory@@6B@)
extern char ITempEffectFactory_vftable[];

// The one-time initialisation guard, the zeroed static block it protects and
// the singleton slot cleared on every construction.  src: data references
extern char bTempEffectFactoriesInitialized;
extern char pTempEffectFactoriesA[0x60];
extern void* pTempEffectFactoriesA_4;

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void ConcreteTempEffectFactory_BSTempEffect_4_dtor(void** self)
{
    if (bTempEffectFactoriesInitialized == 0 ? (*self = ConcreteTempEffectFactory_BSTempEffect_4_vftable, true) : (*self = ConcreteTempEffectFactory_BSTempEffect_4_vftable, false)) {
        memset(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_4 = 0;
    *self = ITempEffectFactory_vftable;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_dtor

// @f4 0x14072eb00  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_dtor {
extern unsigned char bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern unsigned char pTempEffectFactoriesA_5[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffect_5_vftable[];
extern unsigned char ITempEffectFactory_vftable[];
void* memset(void*, int, size_t);

void ConcreteTempEffectFactory_BSTempEffect_5_dtor(void* __restrict apArg1)
{
    void* __restrict lValue = ConcreteTempEffectFactory_BSTempEffect_5_vftable;
    *(void**)apArg1 = lValue;
    if (bTempEffectFactoriesInitialized == 0)
    {
        memset(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    lValue = ITempEffectFactory_vftable;
    *(void**)pTempEffectFactoriesA_5 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_dtor

// @f4 0x14072eb50  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_dtor {
extern unsigned char bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern unsigned char pTempEffectFactoriesA_7[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffect_7_vftable[];
extern unsigned char ITempEffectFactory_vftable[];
void* memset(void*, int, size_t);

void ConcreteTempEffectFactory_BSTempEffect_7_dtor(void* __restrict apArg1)
{
    void* __restrict lValue = ConcreteTempEffectFactory_BSTempEffect_7_vftable;
    *(void**)apArg1 = lValue;
    if (bTempEffectFactoriesInitialized == 0)
    {
        memset(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    lValue = ITempEffectFactory_vftable;
    *(void**)pTempEffectFactoriesA_7 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_dtor

// @f4 0x14072eba0
namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern uint8_t ConcreteTempEffectFactory_BSTempEffect_1_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern void* pTempEffectFactoriesA_1;
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* memset_2(void*, int, int);

Object* ConcreteTempEffectFactory_BSTempEffect_1_scalar_deleting_dtor(Object* __restrict apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffect_1_vftable;
    if (!bTempEffectFactoriesInitialized)
    {
        memset_2(pTempEffectFactoriesA, 0, 0 + 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_1 = 0;
    apArg1->m0 = ITempEffectFactory_vftable;
    if ((apArg2 & 0x1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_scalar_deleting_dtor

// @f4 0x14072ec40
namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_scalar_deleting_dtor {
// The vtable installed before the guarded static setup, from the inlined
// construction of the concrete temporary-effect factory.  src: RTTI
extern char ConcreteTempEffectFactory_BSTempEffect_4_vftable[];
// The interface vtable installed last.  src: RTTI
extern char ITempEffectFactory_vftable[];

// The one-time initialisation guard and the zeroed static block it protects.  src: data references
extern char bTempEffectFactoriesInitialized;
extern char pTempEffectFactoriesA[0x60];
// The singleton slot cleared on every construction.  src: data references
extern void* pTempEffectFactoriesA_4;

// Registration state and the manager it registers with.  src: data references
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// Manager helpers.  src: call sites
void MemoryManager_UpdateInitState(void* manager, void* state);
void MemoryManager_Deallocate(void* manager, void* factory, void* reserved);

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void* ConcreteTempEffectFactory_BSTempEffect_5_scalar_deleting_dtor(void** self, uint32_t registerFactory)
{
    if (bTempEffectFactoriesInitialized == 0 ? (*self = ConcreteTempEffectFactory_BSTempEffect_4_vftable, true) : (*self = ConcreteTempEffectFactory_BSTempEffect_4_vftable, false)) {
        memset(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_4 = 0;
    *self = ITempEffectFactory_vftable;
    if (registerFactory & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_scalar_deleting_dtor

// @f4 0x14072ece0
namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_scalar_deleting_dtor {
// The vtable installed before the guarded static setup, from the inlined
// construction of the concrete temporary-effect factory.  src: RTTI
extern char ConcreteTempEffectFactory_BSTempEffect_5_vftable[];
// The interface vtable installed last.  src: RTTI
extern char ITempEffectFactory_vftable[];

// The one-time initialisation guard and the zeroed static block it protects.  src: data references
extern char bTempEffectFactoriesInitialized;
extern char pTempEffectFactoriesA[0x60];
// The singleton slot cleared on every construction.  src: data references
extern void* pTempEffectFactoriesA_5;

// Registration state and the manager it registers with.  src: data references
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// Manager helpers.  src: call sites
void MemoryManager_UpdateInitState(void* manager, void* state);
void MemoryManager_Deallocate(void* manager, void* factory, void* reserved);

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void* ConcreteTempEffectFactory_BSTempEffect_5_scalar_deleting_dtor(void** self, uint32_t registerFactory)
{
    if (bTempEffectFactoriesInitialized == 0 ? (*self = ConcreteTempEffectFactory_BSTempEffect_5_vftable, true) : (*self = ConcreteTempEffectFactory_BSTempEffect_5_vftable, false)) {
        memset(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_5 = 0;
    *self = ITempEffectFactory_vftable;
    if (registerFactory & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_scalar_deleting_dtor

// @f4 0x14072ed80
namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_scalar_deleting_dtor {
extern uint8_t bTempEffectFactoriesInitialized;
extern uint8_t pTempEffectFactoriesA[0x60];
extern void* pTempEffectFactoriesA_7;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern const void* const ConcreteTempEffectFactory_BSTempEffect_7_vftable[];
extern const void* const ITempEffectFactory_vftable[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void memset_2(void* dest, uint32_t value, size_t count);

struct EffectFactory {
    const void* const* vtable;
};

EffectFactory* ConcreteTempEffectFactory_BSTempEffect_7_scalar_deleting_dtor(EffectFactory* __restrict object, uint32_t flags)
{
    object->vtable = ConcreteTempEffectFactory_BSTempEffect_7_vftable;

    if (bTempEffectFactoriesInitialized == 0) {
        memset_2(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }

    pTempEffectFactoriesA_7 = 0;
    object->vtable = ITempEffectFactory_vftable;

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_scalar_deleting_dtor

// @f4 0x14072ee20
namespace ns_BSTempEffect_scalar_deleting_dtor {
struct BSTempEffect;

struct BSTempEffect
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int fLifetime; // +0x10
    uint8_t pad14[0x4];
    TESObjectCELL* pCell; // +0x18
    int fAge; // +0x20
    unsigned char bInitialized; // +0x24
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffect_scalar_deleting_dtor(BSTempEffect* apArg1, unsigned char apArg2)
{
    apArg1->pCell = 0;
    apArg1->fLifetime = 0;
    apArg1->fAge = 0;
    apArg1->bInitialized = 0;
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_BSTempEffect_scalar_deleting_dtor

// @f4 0x14072ee90  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_Create {
// The temporary effect's virtual table.
extern const void* const BSTempEffect_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct BSTempEffect
{
    const void* const* vtable; // 0x00
    uint64_t unk08;
    int fLifetime;                 // 0x10
    uint32_t unk14;
    TESObjectCELL* pCell;               // 0x18
    int fAge;                 // 0x20
    bool bInitialized;                // 0x24
    uint8_t unk25;             // 0x25
    uint16_t unk26;            // 0x26
    int uiEffectID;                 // 0x28
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void NiObject_ctor(BSTempEffect* effect);

BSTempEffect* ConcreteTempEffectFactory_BSTempEffect_1_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSTempEffect* effect = (BSTempEffect*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, 0);
    if (effect)
    {
        NiObject_ctor(effect);
        effect->vtable = BSTempEffect_vftable;
        effect->fLifetime = 0;
        effect->pCell = 0;
        effect->fAge = 0;
        effect->bInitialized = false;
        effect->uiEffectID = 0;

        return effect;
    }

    return 0;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_1_Create

// @f4 0x14072ef10  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_Create {
struct BSTempEffect;

struct BSTempEffect
{
	void** pVtable;
	char pad08[0x8];
	unsigned int fLifetime;
	char pad14[0x4];
	unsigned __int64 pCell;
	unsigned int fAge;
	unsigned char bInitialized;
	char pad25[0x3];
	unsigned int uiEffectID;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSTempEffect_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiObject_ctor(BSTempEffect*);

BSTempEffect* ConcreteTempEffectFactory_BSTempEffect_4_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	BSTempEffect* r1 = static_cast<BSTempEffect*>(MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false));
	if (r1)
	{
	NiObject_ctor(r1);
	r1->pVtable = BSTempEffect_vftable;
	r1->fLifetime = 0;
	r1->pCell = 0;
	r1->fAge = 0;
	r1->bInitialized = 0;
	r1->uiEffectID = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_4_Create

// @f4 0x14072ef90  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_Create {
struct BSTempEffect;

struct BSTempEffect
{
	void** pVtable;
	char pad08[0x8];
	unsigned int fLifetime;
	char pad14[0x4];
	unsigned __int64 pCell;
	unsigned int fAge;
	unsigned char bInitialized;
	char pad25[0x3];
	unsigned int uiEffectID;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSTempEffect_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void NiObject_ctor(BSTempEffect*);

BSTempEffect* ConcreteTempEffectFactory_BSTempEffect_5_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	BSTempEffect* r1 = static_cast<BSTempEffect*>(MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false));
	if (r1)
	{
	NiObject_ctor(r1);
	r1->pVtable = BSTempEffect_vftable;
	r1->fLifetime = 0;
	r1->pCell = 0;
	r1->fAge = 0;
	r1->bInitialized = 0;
	r1->uiEffectID = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_5_Create

// @f4 0x14072f010  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_Create {
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* BSTempEffect_vftable[];

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void NiObject_ctor(void* object);

// A temporary effect: an NiObject followed by its own state.
struct BSTempEffect
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t unk0C;
    uint32_t fLifetime;
    TESObjectCELL* pCell;
    uint32_t fAge;
    bool bInitialized;
    uint32_t uiEffectID;
};

BSTempEffect* ConcreteTempEffectFactory_BSTempEffect_7_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTempEffect* effect = static_cast<BSTempEffect*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSTempEffect), 0, false));
    if (effect)
    {
        NiObject_ctor(effect);
        effect->vtable = BSTempEffect_vftable;
        effect->fLifetime = 0;
        effect->pCell = 0;
        effect->fAge = 0;
        effect->bInitialized = false;
        effect->uiEffectID = 0;
        return effect;
    }
    return 0;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffect_7_Create

// @f4 0x14072f090  shared/tempeffects/BSTempEffect.h:121
extern const NiRTTI BSTempEffect_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffect::GetRTTI() const
{
    return &BSTempEffect_ms_RTTI;
}

// @f4 0x14072f0a0  shared/tempeffects/BSTempEffect.h:167
namespace ns_BSTempEffect_GetType {
// src: RTTI .?AVBSTempEffect@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffect {
public:
    virtual uint32_t GetType();  // vtable slot 47
};

// Returns the constant 7 for this class.
uint32_t BSTempEffect::GetType()
{
    return TEMP_EFFECT_DEFAULT;
}
}   // namespace ns_BSTempEffect_GetType

// @f4 0x14072f0b0  shared/tempeffects/BSTempEffect.cpp:41
namespace ns_InitializeFactories_BSTempEffect {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

extern uint8_t bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];

void InitializeFactories_BSTempEffect()
{
    const uint8_t value1 = bTempEffectFactoriesInitialized;
    if (value1 != 0) {
        return;
    }
    memset_2(reinterpret_cast<uintptr_t>(pTempEffectFactoriesA), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x60));
    bTempEffectFactoriesInitialized = 1;
    return;
}
}   // namespace ns_InitializeFactories_BSTempEffect

// @f4 0x142a63bc0  shared/tempeffects/BSTempEffect.cpp:30
namespace ns_init_BSTempEffect_ms_RTTI {
extern unsigned char BSTempEffect_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, int);

void init_BSTempEffect_ms_RTTI()
{
    NiRTTI_ctor(BSTempEffect_ms_RTTI, "BSTempEffect", 0);
}
}   // namespace ns_init_BSTempEffect_ms_RTTI

// @f4 0x142a63be0  shared/tempeffects/BSTempEffect.cpp:90
namespace ns_init_sDebrisTempEffectFactory {
struct TempEffectRegistry
{
    char state[96];
};
struct TempEffectFactory;

extern bool bTempEffectFactoriesInitialized;
extern TempEffectRegistry pTempEffectFactoriesA;
extern TempEffectFactory* pTempEffectFactoriesA_5;
extern TempEffectFactory sDebrisTempEffectFactory;

void* memset_2(void* destination, int value, size_t size);
void atexit_sDebrisTempEffectFactory();
int atexit_atonexit(void (*cleanup)());

void init_sDebrisTempEffectFactory()
{
    if (!bTempEffectFactoriesInitialized)
    {
        memset_2(&pTempEffectFactoriesA, 0, sizeof(pTempEffectFactoriesA));
        bTempEffectFactoriesInitialized = true;
    }
    pTempEffectFactoriesA_5 = &sDebrisTempEffectFactory;
    atexit_atonexit(atexit_sDebrisTempEffectFactory);
}
}   // namespace ns_init_sDebrisTempEffectFactory

// @f4 0x142a63c30  shared/tempeffects/BSTempEffect.cpp:87
namespace ns_init_sDefaultTempEffectFactory {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint8_t bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern unsigned char sDefaultTempEffectFactory[];
extern unsigned char* pTempEffectFactoriesA_7;

void atexit_sDefaultTempEffectFactory();
void atexit_atonexit(void (*destructor)());

void init_sDefaultTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized == 0)
    {
        memset(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_7 = sDefaultTempEffectFactory;
    atexit_atonexit(atexit_sDefaultTempEffectFactory);
}
}   // namespace ns_init_sDefaultTempEffectFactory

// @f4 0x142a63c80  shared/tempeffects/BSTempEffect.cpp:89
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint8_t bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern unsigned char sParticleTempEffectFactory[];
extern unsigned char* pTempEffectFactoriesA_4;

void atexit_sParticleTempEffectFactory();
void atexit_atonexit(void (*destructor)());

void init_sParticleTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized == 0)
    {
        memset(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_4 = sParticleTempEffectFactory;
    atexit_atonexit(atexit_sParticleTempEffectFactory);
}

// @f4 0x142a63cd0  shared/tempeffects/BSTempEffect.cpp:88
namespace ns_init_sWeaponBloodTempEffectFactory {
// Dynamic initializer for sWeaponBloodTempEffectFactory // src: PDB 1.10.155

extern unsigned char bTempEffectFactoriesInitialized;  // bTempEffectFactoriesInitialized
extern unsigned char pTempEffectFactoriesA[];  // pTempEffectFactoriesA
extern __int64 sWeaponBloodTempEffectFactory[];  // factory pointer array
extern __int64 pTempEffectFactoriesA_1;  // sWeaponBloodTempEffectFactory

void memset_2(__int64 dst, int src, int len);  // memset_0
__int64 atexit_atonexit(__int64 func);  // atexit
void atexit_sWeaponBloodTempEffectFactory(void);  // dynamic atexit destructor for sWeaponBloodTempEffectFactory // src: PDB 1.10.155

__int64 init_sWeaponBloodTempEffectFactory(void)
{
    if (!bTempEffectFactoriesInitialized)
    {
        memset_2((__int64)pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_1 = (__int64)sWeaponBloodTempEffectFactory;
    return atexit_atonexit((__int64)atexit_sWeaponBloodTempEffectFactory);
}
}   // namespace ns_init_sWeaponBloodTempEffectFactory

// @f4 0x142bbd180
namespace ns_atexit_sDebrisTempEffectFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" uint8_t bTempEffectFactoriesInitialized;
extern "C" uint8_t pTempEffectFactoriesA[0x60];
extern "C" uint64_t pTempEffectFactoriesA_5;
extern "C" uint64_t sDebrisTempEffectFactory;
extern "C" uint8_t ITempEffectFactory_vftable[];

extern "C" void atexit_sDebrisTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized == 0) {
        memset_2(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_5 = 0;
    sDebrisTempEffectFactory = reinterpret_cast<uint64_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_atexit_sDebrisTempEffectFactory

// @f4 0x142bbd1d0
namespace ns_atexit_sDefaultTempEffectFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" uint8_t bTempEffectFactoriesInitialized;
extern "C" uint8_t pTempEffectFactoriesA[0x60];
extern "C" uint64_t pTempEffectFactoriesA_7;
extern "C" uint64_t sDefaultTempEffectFactory;
extern "C" uint8_t ITempEffectFactory_vftable[];

extern "C" void atexit_sDefaultTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized == 0) {
        memset_2(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_7 = 0;
    sDefaultTempEffectFactory = reinterpret_cast<uint64_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_atexit_sDefaultTempEffectFactory

// @f4 0x142bbd220
namespace ns_atexit_sParticleTempEffectFactory {
extern const unsigned char ITempEffectFactory_vftable[];
extern unsigned __int64 sParticleTempEffectFactory;
extern unsigned char bTempEffectFactoriesInitialized;
extern unsigned char pTempEffectFactoriesA[];
extern unsigned __int64 pTempEffectFactoriesA_4;
void memset_2(__int64, int, int);

// dynamic atexit destructor for sParticleTempEffectFactory // src: PDB 1.10.155
const void* atexit_sParticleTempEffectFactory()
{
    if (!bTempEffectFactoriesInitialized)
    {
        memset_2((__int64)pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_4 = 0;
    sParticleTempEffectFactory = (unsigned __int64)ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sParticleTempEffectFactory

// @f4 0x142bbd270
namespace ns_atexit_sWeaponBloodTempEffectFactory {
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" uint8_t bTempEffectFactoriesInitialized;
extern "C" uint8_t pTempEffectFactoriesA[0x60];
extern "C" uint64_t pTempEffectFactoriesA_1;
extern "C" uint64_t sWeaponBloodTempEffectFactory;
extern "C" uint8_t ITempEffectFactory_vftable[];

extern "C" void atexit_sWeaponBloodTempEffectFactory()
{
    if (bTempEffectFactoriesInitialized == 0) {
        memset_2(pTempEffectFactoriesA, 0, 0x60);
        bTempEffectFactoriesInitialized = 1;
    }
    pTempEffectFactoriesA_1 = 0;
    sWeaponBloodTempEffectFactory = reinterpret_cast<uint64_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_atexit_sWeaponBloodTempEffectFactory
