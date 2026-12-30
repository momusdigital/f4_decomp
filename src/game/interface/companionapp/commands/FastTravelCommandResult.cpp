// Functions of game/interface/companionapp/commands/FastTravelCommandResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "fields/FastTravelCommandResult.h"

// @f4 0x1409f8da0  game/interface/companionapp/commands/FastTravelCommandResult.cpp:39
namespace ns_FastTravelCommandResult_Serialize {
extern uint8_t str_empty[];
extern uint8_t FastTravelCommandResult_FastTravelAllowedKeySC[];
extern uint8_t FastTravelCommandResult_FailureMessageKeySC[];
void PipboyCommandResult_Serialize();
uint64_t BSFixedStringCS_QString(uint64_t);
uint64_t Json_Value_ctor_bool(uint64_t, uint8_t);
uint64_t Json_Value_operator_index_char_jsoncpp(uint64_t, uint64_t);
void Json_Value_operator_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_char_jsoncpp_2(uint64_t, uint64_t);

void FastTravelCommandResult_Serialize(int64_t self,uint64_t serializedResult)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t *value3;
  uint8_t value4 [48];

  PipboyCommandResult_Serialize();
  value1 = BSFixedStringCS_QString((uint64_t)(reinterpret_cast<uintptr_t>(FastTravelCommandResult_FastTravelAllowedKeySC)));
  value2 = Json_Value_ctor_bool((uint64_t)(value4),(uint8_t)(*(uint8_t *)&((fields::FastTravelCommandResult *)self)->bFastTravelAllowed));
  value1 = Json_Value_operator_index_char_jsoncpp((uint64_t)(serializedResult),(uint64_t)(value1));
  Json_Value_operator_assign((uint64_t)(value1),(uint64_t)(value2));
  if (*(char *)&((fields::FastTravelCommandResult *)self)->bFastTravelAllowed == '\0') {
    value3 = str_empty;
    if (*(uint8_t * *)&((fields::FastTravelCommandResult *)self)->FailureMessage_pString != (uint8_t *)0x0) {
      value3 = *(uint8_t * *)&((fields::FastTravelCommandResult *)self)->FailureMessage_pString;
    }
    value1 = BSFixedStringCS_QString((uint64_t)(reinterpret_cast<uintptr_t>(FastTravelCommandResult_FailureMessageKeySC)));
    value2 = Json_Value_ctor_char_jsoncpp_2((uint64_t)(value4),(uint64_t)(value3));
    value1 = Json_Value_operator_index_char_jsoncpp((uint64_t)(serializedResult),(uint64_t)(value1));
    Json_Value_operator_assign((uint64_t)(value1),(uint64_t)(value2));
  }
  return;
}
}   // namespace ns_FastTravelCommandResult_Serialize

// @f4 0x1409f8e60
namespace ns_FastTravelCommandResult_dtor {
struct FastTravelCommandResult;

struct FastTravelCommandResult
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 FailureMessage_pString;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PipboyCommandResult_vftable[];
void MemoryManager_UpdateInitState(void*, void*);

void FastTravelCommandResult_dtor(FastTravelCommandResult* apThis)
{
	unsigned __int64 u182 = apThis->FailureMessage_pString;
	if (u182)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u182, false);
	apThis->FailureMessage_pString = 0;
	apThis->pVtable = PipboyCommandResult_vftable;
	return;
	}
	apThis->pVtable = PipboyCommandResult_vftable;
}
}   // namespace ns_FastTravelCommandResult_dtor

// @f4 0x1409f8ef0
namespace ns_FastTravelCommandResult_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FastTravelCommandResult_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FastTravelCommandResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FastTravelCommandResult_dtor(apArg1, apArg2);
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
}   // namespace ns_FastTravelCommandResult_scalar_deleting_dtor

// @f4 0x1409f8f50
namespace ns_PipboyCommandResult_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (PipboyCommandResult, vtable slot 0 is its scalar deleting destructor)
class PipboyCommandResult
{
public:
	virtual ~PipboyCommandResult() {}

	void* PipboyCommandResult_scalar_deleting_dtor(unsigned int flags);
};

void* PipboyCommandResult::PipboyCommandResult_scalar_deleting_dtor(unsigned int flags)
{
	this->PipboyCommandResult::~PipboyCommandResult();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PipboyCommandResult_scalar_deleting_dtor

// @f4 0x142a76120  game/interface/companionapp/commands/FastTravelCommandResult.cpp:25
namespace ns_init_FastTravelCommandResult_FailureMessageKeySC {
class BSFixedString;

extern BSFixedString FastTravelCommandResult_FailureMessageKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FastTravelCommandResult_FailureMessageKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_FastTravelCommandResult_FailureMessageKeySC()
{
    BSFixedStringCS_ctor_char(&FastTravelCommandResult_FailureMessageKeySC, "message");
    atexit_atonexit(atexit_FastTravelCommandResult_FailureMessageKeySC);
}
}   // namespace ns_init_FastTravelCommandResult_FailureMessageKeySC

// @f4 0x142a76150  game/interface/companionapp/commands/FastTravelCommandResult.cpp:24
class BSFixedString;

extern BSFixedString FastTravelCommandResult_FastTravelAllowedKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FastTravelCommandResult_FastTravelAllowedKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_FastTravelCommandResult_FastTravelAllowedKeySC()
{
    BSFixedStringCS_ctor_char(&FastTravelCommandResult_FastTravelAllowedKeySC, "allowed");
    atexit_atonexit(atexit_FastTravelCommandResult_FastTravelAllowedKeySC);
}

// @f4 0x142bc73a0
namespace ns_atexit_FastTravelCommandResult_FailureMessageKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FastTravelCommandResult_FailureMessageKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_FastTravelCommandResult_FailureMessageKeySC() { BSFixedStringCS_dtor(&FastTravelCommandResult_FailureMessageKeySC); }
}   // namespace ns_atexit_FastTravelCommandResult_FailureMessageKeySC

// @f4 0x142bc73b0
namespace ns_atexit_FastTravelCommandResult_FastTravelAllowedKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FastTravelCommandResult_FastTravelAllowedKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_FastTravelCommandResult_FastTravelAllowedKeySC() { BSFixedStringCS_dtor(&FastTravelCommandResult_FastTravelAllowedKeySC); }
}   // namespace ns_atexit_FastTravelCommandResult_FastTravelAllowedKeySC
