// Functions of game/savegame/buffers/BGSSaveFormBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/BSStringT.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/TESWaterForm.h"
#include "types/TBO_InstanceData.h"

// @f4 0x140d09300  game/savegame/buffers/BGSSaveFormBuffer.cpp:19
namespace ns_BGSSaveFormBuffer_ctor {
class TESObjectCELL;

class BGSSaveGameBuffer {
    char* buffer;
    uint32_t capacity;
    uint32_t size;

public:
    BGSSaveGameBuffer();
    virtual ~BGSSaveGameBuffer();
    virtual TESObjectREFR* GetReference();
    virtual TESForm* GetForm();
    virtual TESObjectCELL* GetCell();
};

#pragma pack(push, 1)
struct BGSNumericIDIndex {
    uint8_t bytes[3];

    BGSNumericIDIndex()
    {
        bytes[0] = 0;
        bytes[1] = 0;
        bytes[2] = 0;
    }
};

struct BGSSaveLoadFormInfo {
    uint8_t typeAndSize;
    uint8_t version;
};

struct BGSSaveLoadFormHeader {
    BGSNumericIDIndex formID;
    struct {
        uint32_t changeFlags;
        BGSSaveLoadFormInfo formInfo;
    } changeData;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
    BGSSaveLoadFormHeader header;
    TESObjectREFR* reference;

public:
    BGSSaveFormBuffer();
    virtual TESObjectREFR* GetReference();
    virtual TESForm* GetForm();
    virtual TESObjectCELL* GetCell();
};

// src: PC_PDB_2019 0x140d09300
BGSSaveFormBuffer::BGSSaveFormBuffer()
{
    std::memset(&header.changeData, 0, sizeof(header.changeData));
    reference = nullptr;
}
}   // namespace ns_BGSSaveFormBuffer_ctor

// @f4 0x140d09560  game/savegame/buffers/BGSSaveFormBuffer.cpp:94
namespace ns_BGSSaveFormBuffer_GetReference {
// The saved form as a reference: the buffer's form, asked whether it is a reference (none: null).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;
class BGSSaveFormBuffer;
class BGSVoiceType;
template <class Key, class Value> class BSTHashMap;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}




// src: RTTI (BGSSaveFormBuffer); its vtable has four slots (f4decomp symbol map), 01 named by its offset
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
};

TESObjectREFR* BGSSaveFormBuffer::GetReference()
{
    TESForm* form = GetForm();
    return form ? form->IsReference() : NULL;
}
}   // namespace ns_BGSSaveFormBuffer_GetReference

// @f4 0x140d09590  game/savegame/buffers/BGSSaveFormBuffer.cpp:101
namespace ns_BGSSaveFormBuffer_GetActor {
// The saved form as an actor: the buffer's reference when it is an actor (ACHR), otherwise null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char GetForm[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: RTTI (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
};

// src: RTTI (BGSSaveFormBuffer); its vtable has four slots (f4decomp symbol map), 01 named by its offset
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();   // the saved form as a reference
    virtual Actor* GetActor();
};

Actor* BGSSaveFormBuffer::GetActor()
{
    TESObjectREFR* reference = GetReference();
    if (reference)
        return reference->formType == 0x41 ? static_cast<Actor*>(reference) : NULL;
    return NULL;
}
}   // namespace ns_BGSSaveFormBuffer_GetActor

// @f4 0x140d095c0  game/savegame/buffers/BGSSaveFormBuffer.cpp:87
uint64_t GetSizeTypeForSize(uint32_t);
uint64_t GetSizeTypeSize(uint32_t);

uint64_t BGSSaveFormBuffer_GetOverhead(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x14);
    const uint64_t callResult1 = GetSizeTypeForSize(value1);
    const uint64_t callResult2 = GetSizeTypeSize(static_cast<uint32_t>(callResult1));
    return (static_cast<uint64_t>((static_cast<uint32_t>(callResult2) + static_cast<uint32_t>(callResult2))) + 9);
}

// @f4 0x140d09600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveFormBuffer_lambda_27f9a86c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveFormBuffer_lambda_27f9a86c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveFormBuffer_lambda_27f9a86c_operator_call

// @f4 0x140d09680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveFormBuffer_lambda_b4e33fd6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveFormBuffer_lambda_b4e33fd6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveFormBuffer_lambda_b4e33fd6_operator_call

// @f4 0x140d09710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveFormBuffer_lambda_549648c1_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSSaveFormBuffer_lambda_549648c1_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSSaveFormBuffer_lambda_549648c1_operator_call

// @f4 0x140d09760  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveFormBuffer_lambda_549648c1_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140d097e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveFormBuffer_lambda_8eea840d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveFormBuffer_lambda_8eea840d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveFormBuffer_lambda_8eea840d_operator_call

// @f4 0x140d09800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveFormBuffer_lambda_8eea840d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveFormBuffer_lambda_8eea840d_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveFormBuffer_lambda_8eea840d_helper_func_cdecl

// @f4 0x140d09830
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSaveGameBuffer_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveFormBuffer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSaveGameBuffer_dtor(apArg1, apArg2);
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

// @f4 0x140d09890  game/savegame/buffers/BGSSaveFormBuffer.h:47
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BGSSaveFormBuffer_GetForm(UnkObject* self) {
    return self->unk28;
}

// @f4 0x140d098a0  game/savegame/BGSSaveLoadStructs.h:63
struct Flags
{
    unsigned char lower : 6;
    unsigned char upper : 2;
};

// src: reasoned - assigns the upper two bits while preserving the lower six.
void SetUpperTwoBits(Flags* flags, unsigned char value)
{
    flags->upper = value;
}

// @f4 0x142a9dc80  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveFormBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveFormBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveFormBuffer);
}

// @f4 0x142a9dc90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveFormBuffer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveFormBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveFormBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveFormBuffer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveFormBuffer

// @f4 0x142a9dca0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSaveFormBuffer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveFormBuffer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSaveFormBuffer, 0);
}

// @f4 0x142bd8b00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveFormBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveFormBuffer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveFormBuffer

// @f4 0x142bd8b10
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveFormBuffer()
{
}
