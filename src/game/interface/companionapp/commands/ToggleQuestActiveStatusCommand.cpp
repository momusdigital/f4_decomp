// Functions of game/interface/companionapp/commands/ToggleQuestActiveStatusCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "types/BGSBaseAlias.h"
#include "types/ToggleQuestActiveStatusCommand.h"
#include "enums/QUEST_TYPE.h"

// @f4 0x1409fb690  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t ToggleQuestActiveStatusCommand_lambda_81e2778a_operator_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::ToggleQuestActiveStatusCommand_lambda_81e2778a_operator_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}

// @f4 0x1409fb6c0  shared/tesforms/character/BGSBaseAlias.h:166

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t ToggleQuestActiveStatusCommand_lambda_81e2778a_helper_func_cdecl(BGSBaseAlias* object)
{
    if (object) {
        object->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1409fb6f0  game/interface/companionapp/commands/ToggleQuestActiveStatusCommand.cpp:33
namespace ns_ToggleQuestActiveStatusCommand_ctor {
struct ToggleQuestActiveStatusCommand
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int eQuestType;
};
extern void* ToggleQuestActiveStatusCommand_vftable[];
void PipboyCommand_ctor(ToggleQuestActiveStatusCommand* apThis);

ToggleQuestActiveStatusCommand* ToggleQuestActiveStatusCommand_ctor(ToggleQuestActiveStatusCommand* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = ToggleQuestActiveStatusCommand_vftable;
	apThis->u28 = 0;
	apThis->eQuestType = QTYPE_NONE;
	return apThis;
}
}   // namespace ns_ToggleQuestActiveStatusCommand_ctor

// @f4 0x1409fb720  game/interface/companionapp/commands/ToggleQuestActiveStatusCommand.cpp:39


unsigned __int64 Json_Value_operator_index_uint_jsoncpp(unsigned __int64, unsigned int);
unsigned int Json_Value_asUInt(unsigned __int64);

void ToggleQuestActiveStatusCommand_Init(ToggleQuestActiveStatusCommand* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 jsoncpp = Json_Value_operator_index_uint_jsoncpp(auiArg1, 0);
	unsigned __int64 v0 = jsoncpp;
	unsigned int asUInt = Json_Value_asUInt(v0);
	apThis->uiQuestId = (unsigned int)asUInt;
	unsigned __int64 v1 = asUInt;
	unsigned __int64 jsoncpp2 = Json_Value_operator_index_uint_jsoncpp(auiArg1, 1);
	unsigned __int64 v2 = jsoncpp2;
	unsigned int asUInt2 = Json_Value_asUInt(v2);
	apThis->uiInstanceId = (unsigned int)asUInt2;
	unsigned __int64 v3 = asUInt2;
	unsigned __int64 jsoncpp3 = Json_Value_operator_index_uint_jsoncpp(auiArg1, 2);
	unsigned __int64 v4 = jsoncpp3;
	unsigned int asUInt3 = Json_Value_asUInt(v4);
	unsigned __int64 v5 = asUInt3;
	apThis->eQuestType = (unsigned int)v5;
}

// @f4 0x1409fb790  game/interface/companionapp/commands/ToggleQuestActiveStatusCommand.cpp:49
namespace ns_ToggleQuestActiveStatusCommand_DoValidate {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

class TESQuest
{
public:
	uint8_t unk00[0xf4];
	uint16_t flags;  // 0xF4

	bool IsEnabled() const { return (flags & 1) != 0; }
	bool IsCompleted() const { return (flags >> 1) & 1; }
	bool IsFailed() const { return (flags >> 6) & 1; }
};

TESQuest* PipboyQuestData_GetQuestFromInfo(uint32_t formID);

class PipboyCommandResult
{
public:
	PipboyCommandResult* PipboyCommandResult_ctor(uint32_t id, bool success, bool unk0D);
};

class ToggleQuestActiveStatusCommand
{
public:
	virtual ~ToggleQuestActiveStatusCommand();

	uint32_t id;       // 0x08
	uint8_t unk0C[0x1c];
	uint32_t questID;  // 0x28
	uint32_t uiInstanceId;
	int32_t valueType;  // 0x30

	PipboyCommandResult* DoValidate();
};

// Builds the result of toggling a quest's active status: the command succeeds when no quest is
// given with value type 6, or when the quest is enabled and neither completed nor failed.
PipboyCommandResult* ToggleQuestActiveStatusCommand::DoValidate()
{
	bool success;
	uint32_t formID = questID;
	if (formID == 0 && valueType == 6) {
		success = true;
	} else {
		success = false;
		TESQuest* quest = PipboyQuestData_GetQuestFromInfo(formID);
		if (quest) {
			if (quest->IsEnabled() && !quest->IsCompleted() && !quest->IsFailed())
				success = true;
			else
				success = false;
		}
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
	if (memory)
		return static_cast<PipboyCommandResult*>(memory)->PipboyCommandResult_ctor(id, success, false);
	return 0;
}
}   // namespace ns_ToggleQuestActiveStatusCommand_DoValidate

// @f4 0x1409fb850  game/interface/companionapp/commands/ToggleQuestActiveStatusCommand.cpp:68
namespace ns_ToggleQuestActiveStatusCommand_DoExecute {


extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void QuestMenuUtils_ToggleQuestActiveStatus(unsigned int, unsigned int, unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void ToggleQuestActiveStatusCommand_DoExecute(ToggleQuestActiveStatusCommand* apThis)
{
	QuestMenuUtils_ToggleQuestActiveStatus(apThis->uiQuestId, apThis->uiInstanceId, apThis->eQuestType);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
	if (r2)
	{
	PipboyCommandResult_ctor(r2, apThis->uiId, 1, 0);
	return;
	}
}
}   // namespace ns_ToggleQuestActiveStatusCommand_DoExecute

// @f4 0x1409fb8d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ToggleQuestActiveStatusCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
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
