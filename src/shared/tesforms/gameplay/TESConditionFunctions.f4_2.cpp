// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "AIProcess.h"

// @f4 0x1404d0b50  shared/tesforms/gameplay/TESConditionFunctions.cpp:6765

struct ConsoleLog {
    void PrintLine(const char* fmt, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern struct TESObjectREFR* pPlayer_2;
extern __declspec(thread) bool Script_m_bSystemOutput;

class TESFileArray;
struct TESForm {
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t inGameFlags;
    unsigned char formType;
};
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
    uint32_t referenceState;
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
};
struct Actor : TESObjectREFR {
    char actorState[0x300 - 0x30];
    AIProcess* process;
    char dialogueState[0x37c - 0x308];
    unsigned int targetHandle;
};

struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
};

struct RefPtr {
    TESObjectREFR* p;
    explicit RefPtr(const unsigned int* handle);
    ~RefPtr()
    {
        BSHandleRefObject* reference = p;
        if (p && (_InterlockedDecrement(&reference->refCount) & 0x3ff) == 0)
            reference->DeleteThis();
    }
};

bool AIProcess_GetGreetingFlag(AIProcess* process);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int* handle, RefPtr& out);

RefPtr::RefPtr(const unsigned int* handle) : p(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }

static Actor* CastActor(TESObjectREFR* reference)
{
    const unsigned char actorFormType = 0x41;
    return reference->formType == actorFormType ? static_cast<Actor*>(reference) : 0;
}

class Script
{
public:
    static bool IsGreetingPlayerConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
                                                   float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d0b50
bool Script::IsGreetingPlayerConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    unsigned int handle;
    afReturnValue = 0.0f;
    if (arData.pActionRef && CastActor(arData.pActionRef))
    {
        Actor* actor = CastActor(arData.pActionRef);
        if (actor && actor->process)
        {
            TESObjectREFR* player;
            if (AIProcess_GetGreetingFlag(actor->process) &&
                (player = pPlayer_2, RefPtr(&(handle = actor->targetHandle)).p == player))
                afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsGreeting the player >> %.2f", afReturnValue);
    return true;
}
