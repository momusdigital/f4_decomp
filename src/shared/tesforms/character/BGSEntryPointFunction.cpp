// Functions of shared/tesforms/character/BGSEntryPointFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/Member18_Object.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "TESForm.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSPerk.h"
#include "types/BGSEntryPointFunction.h"

// @f4 0x140561350  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEntryPointFunction_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSEntryPointFunction_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSEntryPointFunction_lambda_3917b636_operator_call

// @f4 0x1405613a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPointFunction_lambda_4b841932_operator_call {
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

bool BGSEntryPointFunction_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSEntryPointFunction_lambda_4b841932_operator_call

// @f4 0x1405613f0  shared/tesforms/character/BGSEntryPointFunction.cpp:124
// Dispatches to the handler registered for the given index in a table of 24-byte entries, when there is one.
// src: reasoned name unknown; kept as the placeholder.

typedef void (*Handler)(void* target, uint32_t value, bool flag, void* first, void* second);

struct HandlerEntry {
    Handler handler;
    void* unk08;
    void* unk10;
};

extern HandlerEntry BGSEntryPointFunction_EntryPointFunctions_0_pFunction[];

void BGSEntryPointFunction_ExecuteFunction(int32_t index, void* target, uint32_t value, bool flag, void* first, void* second)
{
    Handler handler = BGSEntryPointFunction_EntryPointFunctions_0_pFunction[index].handler;
    if (handler)
        handler(target, value, flag, first, second);
}

// @f4 0x140561450  shared/tesforms/character/BGSEntryPointFunction.cpp:167
namespace ns_BGSEntryPointFunction_CheckFunctionArguments {
class TESObjectREFR;
struct InputArgument;

class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    virtual uint32_t Category() const;
};

extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount[];

bool BGSEntryPointFunction_CheckFunctionArguments(int32_t aeExpectedFunctionType, uint8_t acExpectedFunctionData, TESObjectREFR* apPerkOwner, int32_t aeFunctionType,
                   uint8_t acArgumentCount, InputArgument* const* apFunctionArgument, const BGSEntryPointFunctionData* apData)
{
    if (aeExpectedFunctionType != aeFunctionType)
        return false;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount[aeExpectedFunctionType] != acArgumentCount)
        return false;

    for (uint32_t index = 0; index < acArgumentCount; ++index) {
        if (!*apFunctionArgument)
            return false;
        ++apFunctionArgument;
    }

    if (apData && apData->Category() != acExpectedFunctionData)
        return false;
    return true;
}
}   // namespace ns_BGSEntryPointFunction_CheckFunctionArguments

// @f4 0x1405614c0  shared/tesforms/character/BGSEntryPointFunction.cpp:203
namespace ns_BGSEntryPointFunction_SetValueFunction {
class TESObjectREFR;
class ArgumentHandler {
public:
    virtual void Unk00();
    virtual int32_t GetType();

    uint8_t unk08[0x10];
    uint32_t value;
};

extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
void SendPerkEntryRun(ArgumentHandler* handler, void* unused, void* vm);

// Native callback: stores the handler's value into the first argument when all arguments are present.
void BGSEntryPointFunction_SetValueFunction(TESObjectREFR* apPerkOwner, uint32_t aeFunctionType, uint8_t acArgumentCount, void** apFunctionArgument, ArgumentHandler* apData) {
    if (aeFunctionType) {
        return;
    }
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != acArgumentCount) {
        return;
    }
    for (uint32_t i = 0; i < acArgumentCount; ++i) {
        if (!apFunctionArgument[i]) {
            return;
        }
    }
    if (apData && apData->GetType() != 1) {
        return;
    }
    *static_cast<uint32_t*>(apFunctionArgument[0]) = apData->value;
    SendPerkEntryRun(apData, 0, apPerkOwner);
}
}   // namespace ns_BGSEntryPointFunction_SetValueFunction

// @f4 0x140561550  shared/tesforms/character/BGSEntryPointFunction.cpp:221
namespace ns_BGSEntryPointFunction_AddValueFunction {
class TESObjectREFR;
extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

struct Obj
{
    virtual void v0();
    virtual int GetState();
    char pad[0x10];
    float amount;
};

void SendPerkEntryRun(Obj* obj, uint32_t a, void* b);

void BGSEntryPointFunction_AddValueFunction(TESObjectREFR* apPerkOwner, uint32_t aeFunctionType, uint8_t acArgumentCount, float** apFunctionArgument, Obj* apData)
{
    if (aeFunctionType != BGSEntryPointFunction::VALUE_FUNCTION)
        return;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i)
    {
        if (!apFunctionArgument[i])
            return;
    }
    if (apData && apData->GetState() != 1)
        return;
    **apFunctionArgument += apData->amount;
    SendPerkEntryRun(apData, 0, apPerkOwner);
}
}   // namespace ns_BGSEntryPointFunction_AddValueFunction

// @f4 0x1405615f0  shared/tesforms/character/BGSEntryPointFunction.cpp:239
namespace ns_BGSEntryPointFunction_MultiplyValueFunction {
class TESObjectREFR;
extern "C" uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
extern "C" void SendPerkEntryRun(void* self, uint32_t a, void* b);

struct Cls {
    uint8_t unk00[0x18];
    float unk18;
};

extern "C" void BGSEntryPointFunction_MultiplyValueFunction(TESObjectREFR* apPerkOwner, uint32_t aeFunctionType, uint8_t acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != BGSEntryPointFunction::VALUE_FUNCTION) {
        return;
    }
    uint32_t r8d = acArgumentCount;
    void** r9 = apFunctionArgument;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != r8d) {
        return;
    }
    if (r8d != 0) {
        void** rax = r9;
        uint32_t edx = aeFunctionType;
        do {
            if (*rax == nullptr) {
                return;
            }
            ++edx;
            ++rax;
        } while (edx < r8d);
    }
    Cls* rbx = static_cast<Cls*>(apData);
    if (rbx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rbx);
        int r = reinterpret_cast<int(*)(void*)>(vtbl[1])(rbx);
        if (r != 1) {
            return;
        }
    }
    float* rax2 = *reinterpret_cast<float**>(r9);
    float xmm0 = rbx->unk18;
    xmm0 = xmm0 * *rax2;
    *rax2 = xmm0;
    SendPerkEntryRun(rbx, 0, apPerkOwner);
}
}   // namespace ns_BGSEntryPointFunction_MultiplyValueFunction

// @f4 0x140561690  shared/tesforms/character/BGSEntryPointFunction.cpp:257
namespace ns_BGSEntryPointFunction_AddRangeToValueFunction {
class TESObjectREFR;
extern int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

float BSRandom_Float(float left, float right);
void SendPerkEntryRun(void* object, int unused, void* context);

struct SourceObject {
    virtual void unk00();
    virtual int GetType();
    uint64_t pParent;
    uint64_t unk10;
    float unk18;
    float unk1c;
};

void BGSEntryPointFunction_AddRangeToValueFunction(TESObjectREFR* apPerkOwner, int aeFunctionType, uint8_t acArgumentCount, float** apFunctionArgument, SourceObject* apData)
{
    if (aeFunctionType)
        return;

    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != acArgumentCount)
        return;

    for (uint32_t index = 0; index < acArgumentCount; ++index) {
        if (apFunctionArgument[index] == 0)
            return;
    }

    if (apData != 0) {
        if (apData->GetType() != 2)
            return;
    }

    float* target = apFunctionArgument[0];
    float sum = BSRandom_Float(apData->unk18, apData->unk1c) + *target;
    *target = sum;
    SendPerkEntryRun(apData, 0, apPerkOwner);
}
}   // namespace ns_BGSEntryPointFunction_AddRangeToValueFunction

// @f4 0x140561730  shared/tesforms/character/BGSEntryPointFunction.cpp:276
namespace ns_BGSEntryPointFunction_AddActorValueMultFunction {
extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

struct TargetObj;
struct ActorValueInfo;

class ActorValueOwner
{
public:
    virtual void v0();
    virtual float GetValue(const ActorValueInfo* akInfo) const;
};

class TESObjectREFR
{
public:
    virtual void v0();
    char pad8[0x10];
    char pad18[2];
    uint8_t formType;       // 0x1a
    char pad1b[0x3d];
    ActorValueOwner actorValueOwner;   // 0x58
};

struct Holder
{
    virtual void v0();
    virtual int GetType();
    char pad[0x10];
    ActorValueInfo* pActorValue;    // 0x18
    float fMult;                    // 0x20
    void Run(TargetObj* a, TargetObj* b);
};

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE { kNone = 0 };
    static void AddActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561730
void BGSEntryPointFunction::AddActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != ::BGSEntryPointFunction::VALUE_FUNCTION)
        return;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i)
    {
        if (!apFunctionArgument[i])
            return;
    }
    Holder* h = (Holder*)apData;
    if (h && h->GetType() != 8)
        return;
    float* pValue = (float*)apFunctionArgument[0];
    TESObjectREFR* actor = 0;
    if (apPerkOwner && apPerkOwner->formType == 0x41)
        actor = apPerkOwner;
    float mult = h->fMult;
    ActorValueInfo* av = h->pActorValue;
    if (actor && av)
    {
        *pValue += actor->actorValueOwner.GetValue(av) * mult;
        h->Run(0, (TargetObj*)apPerkOwner);
    }
}
}   // namespace ns_BGSEntryPointFunction_AddActorValueMultFunction

// @f4 0x140561820  shared/tesforms/character/BGSEntryPointFunction.cpp:351
extern "C" {
    extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
    void SendPerkEntryRun(void* refObj, void* firstRef, void* secondRef);
}

// Stand-in interfaces: the second virtual slot is the one the engine calls here.
struct IScaleQuery {
    virtual float slot0() { return 0.0f; }
    virtual float slot1(void* guard) { return 0.0f; }
};

struct IStateQuery {
    virtual int slot0() = 0;
    virtual int slot1() = 0;
};

// Object reached through rcx: a flag byte and a nested interface at +0x58.
struct SourceObj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t kind1A;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    IScaleQuery scalePart;
};

// Object passed as the fifth (stack) argument: vtable, guard pointer, scale.
struct ContextObj : IStateQuery {
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t unk16;
    void* guard18;
    float scale20;
};

// src: staging f4blk_o2 / engine call structure
void BGSEntryPointFunction_SetToActorValueMultFunction(SourceObj* source, uint32_t skip, uint8_t countByte, void** slots, ContextObj* context)
{
    if (skip != 0)
        return;

    const uint32_t count = countByte;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != count)
        return;

    uint32_t i = 0;
    if (count != 0)
    {
        void** cursor = slots;
        do
        {
            if (*cursor == nullptr)
                return;
            ++i;
            ++cursor;
        } while (i < count);
    }

    if (context != nullptr && context->slot1() != 8)
        return;

    void* first = *slots;

    SourceObj* matched = nullptr;
    if (source != nullptr && source->kind1A == 0x41)
        matched = source;

    const float scale = context->scale20;
    void* guard = context->guard18;

    if (matched != nullptr && guard != nullptr)
    {
        const float value = matched->scalePart.slot1(guard) * scale;
        *static_cast<float*>(first) = value;
        SendPerkEntryRun(context, nullptr, source);
    }
}

// @f4 0x140561910  shared/tesforms/character/BGSEntryPointFunction.cpp:301
namespace ns_BGSEntryPointFunction_MultiplyActorValueMultFunction {
extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

class ActorValueInfo;



class BSTEventSinkA
{
public:
    virtual ~BSTEventSinkA();
};

class BSTEventSinkB
{
public:
    virtual ~BSTEventSinkB();
};

class BSTEventSinkC
{
public:
    virtual ~BSTEventSinkC();
};



class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(ActorValueInfo* apInfo);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkA, public BSTEventSinkB,
    public BSTEventSinkC, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    virtual ~TESObjectREFR();
};

class BGSPerkEntry
{
public:
    virtual ~BGSPerkEntry();
    virtual uint32_t GetType();   // guess

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    ActorValueInfo* pActorValueInfo;   // guess
    float fMultiplier;                 // guess
};

// `anonymous namespace'::SendPerkEntryRun
void SendPerkEntryRun(BGSPerkEntry* apEntry, TESObjectREFR* apTarget, TESObjectREFR* apOwner);

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE
    {
        ENTRY_POINT_FUNCTION_TYPE_INVALID = 0
    };

protected:
    static void MultiplyActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561910
void BGSEntryPointFunction::MultiplyActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != ENTRY_POINT_FUNCTION_TYPE_INVALID)
        return;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i)
    {
        if (!apFunctionArgument[i])
            return;
    }

    BGSPerkEntry* pEntry = static_cast<BGSPerkEntry*>(apData);
    if (pEntry && pEntry->GetType() != 8)
        return;

    float* pfValue = static_cast<float*>(apFunctionArgument[0]);
    TESObjectREFR* pActor = 0;
    if (apPerkOwner && apPerkOwner->cFormType == 0x41)
        pActor = apPerkOwner;

    float fMultiplier = pEntry->fMultiplier;
    ActorValueInfo* pInfo = pEntry->pActorValueInfo;
    if (pActor && pInfo)
    {
        *pfValue = pActor->GetValue(pInfo) * fMultiplier * *pfValue;
        SendPerkEntryRun(pEntry, 0, apPerkOwner);
    }
}
}   // namespace ns_BGSEntryPointFunction_MultiplyActorValueMultFunction

// @f4 0x140561a00  shared/tesforms/character/BGSEntryPointFunction.cpp:326
namespace ns_BGSEntryPointFunction_MultiplyOnePlusActorValueMultFunction {
struct TargetObj;
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual void Slot0();
    virtual float GetValue(const ActorValueInfo* av) const;
};

class TESObjectREFR
{
public:
    char pad00[0x1a];
    unsigned char formType;                 // 0x1a
    char pad1b[0x58 - 0x1b];
    ActorValueOwner avOwner;                // 0x58
};

struct Holder
{
    virtual void Slot0();
    virtual int GetType();
    char pad08[0x10];
    const ActorValueInfo* pActorValue;      // 0x18
    float fMult;                            // 0x20
    void Run(TargetObj* a, TargetObj* b);
};

extern int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE { TYPE_0 };
    static void MultiplyOnePlusActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561a00
void BGSEntryPointFunction::MultiplyOnePlusActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != ::BGSEntryPointFunction::VALUE_FUNCTION)
        return;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != acArgumentCount)
        return;
    for (unsigned int i = 0; i < acArgumentCount; i++)
    {
        if (!apFunctionArgument[i])
            return;
    }
    Holder* holder = (Holder*)apData;
    if (holder && holder->GetType() != 8)
        return;
    float* pValue = (float*)apFunctionArgument[0];
    TESObjectREFR* actor = 0;
    if (apPerkOwner && apPerkOwner->formType == 0x41)
        actor = apPerkOwner;
    float mult = holder->fMult;
    const ActorValueInfo* av = holder->pActorValue;
    if (actor && av)
    {
        float value = actor->avOwner.GetValue(av);
        *pValue = (value * mult + 1.0f) * *pValue;
        holder->Run(0, (TargetObj*)apPerkOwner);
    }
}
}   // namespace ns_BGSEntryPointFunction_MultiplyOnePlusActorValueMultFunction

// @f4 0x140561b00  shared/tesforms/character/BGSEntryPointFunction.cpp:376
namespace ns_BGSEntryPointFunction_AbsoluteValueFunction {
class TESObjectREFR;
extern "C" int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
extern "C" __m128 xmm_7fffffff7fffffff7fffffff7fffffff;

extern "C" void BGSEntryPointFunction_AbsoluteValueFunction(TESObjectREFR* apPerkOwner, int aeFunctionType, uint8_t acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != BGSEntryPointFunction::VALUE_FUNCTION) {
        return;
    }
    uint32_t n = acArgumentCount;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != static_cast<int>(n)) {
        return;
    }
    uint32_t i = 0;
    if (acArgumentCount != 0) {
        void** p = apFunctionArgument;
        do {
            if (*p == nullptr) {
                return;
            }
            ++i;
            ++p;
        } while (i < n);
    }
    if (apData != nullptr) {
        void** vt = *static_cast<void***>(apData);
        typedef int (*Fn)(void*);
        if (reinterpret_cast<Fn>(vt[1])(apData) != 0) {
            return;
        }
    }
    float* f = static_cast<float*>(apFunctionArgument[0]);
    __m128 v = _mm_load_ss(f);
    v = _mm_and_ps(v, xmm_7fffffff7fffffff7fffffff7fffffff);
    _mm_store_ss(f, v);
}
}   // namespace ns_BGSEntryPointFunction_AbsoluteValueFunction

// @f4 0x140561b70  shared/tesforms/character/BGSEntryPointFunction.cpp:390
namespace ns_BGSEntryPointFunction_NegativeAbsoluteValueFunction {
extern "C" int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount;
extern "C" __m128 xmm_7fffffff7fffffff7fffffff7fffffff;
extern "C" __m128 xmm_80000000800000008000000080000000;

extern "C" void BGSEntryPointFunction_NegativeAbsoluteValueFunction(int apPerkOwner, int aeFunctionType, uint8_t acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != BGSEntryPointFunction::VALUE_FUNCTION) {
        return;
    }
    uint32_t edx = acArgumentCount;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount != (int)edx) {
        return;
    }
    uint32_t ecx = 0;
    if (acArgumentCount != 0) {
        void** rax = apFunctionArgument;
        do {
            if (*rax == nullptr) {
                return;
            }
            ++ecx;
            ++rax;
        } while (ecx < edx);
    }
    if (apData != nullptr) {
        void** vtable = *static_cast<void***>(apData);
        int result = reinterpret_cast<int(__fastcall*)(void*)>(vtable[1])(apData);
        if (result != 0) {
            return;
        }
    }
    float* rax = static_cast<float*>(*apFunctionArgument);
    __m128 xmm0 = _mm_load_ss(rax);
    xmm0 = _mm_and_ps(xmm0, xmm_7fffffff7fffffff7fffffff7fffffff);
    xmm0 = _mm_xor_ps(xmm0, xmm_80000000800000008000000080000000);
    _mm_store_ss(rax, xmm0);
}
}   // namespace ns_BGSEntryPointFunction_NegativeAbsoluteValueFunction

// @f4 0x140561db0  shared/tesforms/character/BGSEntryPointFunction.cpp:491
namespace ns_BGSEntryPointFunction_AddActivateChoiceFunction {
class TESObjectREFR;
class MagicItem;
class TESBoundObject;
class BGSEntryPointFunctionDataActivateChoice;

class BGSEntryPointFunction {
public:
    enum ENTRY_POINT_FUNCTION_TYPE { };
protected:
    static void AddActivateChoiceFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

class BGSEntryPointFunctionDataActivateChoice {
public:
    virtual void UnknownVirtual00();
    virtual int GetType();
    BGSPerk* pUnknown08;
    uint16_t usUnknown10;
    uint16_t usUnknown12;
    uint32_t uiUnknown14;
    uint64_t uiUnknown18;
    MagicItem* pSpell;
    uint16_t usFlags; // meaning unknown (bit 0 and bit 1 tested below)
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem);
};

extern uint32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount_2;
class TESObjectREFR {
public:
    void QuickRelease(MagicItem* apSpell, TESObjectREFR* apTarget, TESBoundObject* apObject);
};

extern TESObjectREFR* pPlayer_2;

void SendPerkEntryRun(BGSEntryPointFunctionDataActivateChoice* apData, TESObjectREFR* apTarget, TESObjectREFR* apOwner);

// src: PC_PDB_2019 0x140561db0
void BGSEntryPointFunction::AddActivateChoiceFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != ::BGSEntryPointFunction::ACTIVATE_FUNCTION || BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount_2 != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i) {
        if (!apFunctionArgument[i])
            return;
    }
    BGSEntryPointFunctionDataActivateChoice* pData = (BGSEntryPointFunctionDataActivateChoice*)apData;
    if (pData && pData->GetType() != 4)
        return;
    BSTArray<BGSEntryPointFunctionDataActivateChoice*, BSTSmallArrayHeapAllocator<32> >* pArray = (BSTArray<BGSEntryPointFunctionDataActivateChoice*, BSTSmallArrayHeapAllocator<32> >*)apFunctionArgument[0];
    TESObjectREFR* pTarget = (TESObjectREFR*)apFunctionArgument[1];
    float* pResult = (float*)apFunctionArgument[2];
    BGSEntryPointFunctionDataActivateChoice* pfunctionData = pData;
    if (!pArray || !pData)
        return;
    if (pData->usFlags & 1) {
        SendPerkEntryRun(pData, pTarget, apPerkOwner);
        if (pData->pSpell && pTarget)
            pPlayer_2->QuickRelease(pData->pSpell, pTarget, 0);
    } else {
        pArray->Add(pfunctionData);
    }
    bool bSetResult = (pData->usFlags & 2) != 0;
    if (bSetResult && pResult)
        *pResult = 1.0f;
}
}   // namespace ns_BGSEntryPointFunction_AddActivateChoiceFunction

// @f4 0x140561eb0  shared/tesforms/character/BGSEntryPointFunction.cpp:435
namespace ns_BGSEntryPointFunction_SelectSpellFunction {
class TESObjectREFR;
extern "C" int BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount_4;

struct Cls {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void BGSEntryPointFunction_SelectSpellFunction(TESObjectREFR* apPerkOwner, int aeFunctionType, uint8_t acArgumentCount, void** apFunctionArgument, Cls* apData)
{
    if (aeFunctionType != BGSEntryPointFunction::SELECT_SPELL_FUNCTION) {
        return;
    }
    uint32_t edx = acArgumentCount;
    if (BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount_4 != static_cast<int>(edx)) {
        return;
    }
    uint32_t ecx = 0;
    if (acArgumentCount != 0) {
        void** rax = apFunctionArgument;
        do {
            if (*rax == nullptr) {
                return;
            }
            ++ecx;
            ++rax;
        } while (ecx < edx);
    }
    if (apData != nullptr) {
        int r = reinterpret_cast<int(*)(Cls*)>((*reinterpret_cast<void***>(apData))[1])(apData);
        if (r != 5) {
            return;
        }
    }
    *static_cast<void**>(*apFunctionArgument) = apData->unk18;
}
}   // namespace ns_BGSEntryPointFunction_SelectSpellFunction

// @f4 0x140561ff0  shared/tesforms/character/BGSEntryPointFunction.cpp:475
namespace detail {
template <class CharT, bool CaseSensitive>
class BSFixedString;
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);

struct MessageTarget;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(MessageTarget* target, const char* text, uint32_t flags);

extern int32_t BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount_6;

// A script-visible object carrying a name.
class NamedSource {
public:
    virtual void Unk00();
    virtual int32_t GetKind();

    uint64_t unk08;
    uint64_t unk10;
    detail::BSFixedString<char, true>* nameStart;
};

inline const detail::BSFixedString<char, true>& Name(NamedSource* source) {
    return *reinterpret_cast<const detail::BSFixedString<char, true>*>(reinterpret_cast<char*>(source) + 0x18);
}

// Shows source's name on the first argument for kind-6 events whose arguments are all present.
void BGSEntryPointFunction_SetTextFunction(void* handler, int32_t kind, uint8_t argCount, MessageTarget** args, NamedSource* source) {
    if (kind == 6 && BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount_6 == argCount) {
        for (uint32_t i = 0; i < argCount; ++i) {
            if (!args[i]) {
                return;
            }
        }
        if (!source || source->GetKind() == 7) {
            MessageTarget* target = args[0];
            BSStringT_char_1_DynamicMemoryManagementPol_Set(target, GetTextAfterLocalizationId(Name(source)), 0);
        }
    }
}

// @f4 0x140562070  shared/tesforms/character/BGSEntryPointFunction.cpp:564
namespace ns_BGSEntryPointFunctionData_Load {
class TESFile;
uint32_t TESFile_GetTESChunk(void* stream);
void TESFile_GetChunkData_uint(void* stream, void* buf, uint32_t size);

struct BGSEntryPointFunctionData
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool Load(void* stream);

    char pad[8];
    uint16_t data;

    bool BGSEntryPointFunctionData_Load(TESFile* stream);
};

bool BGSEntryPointFunctionData::BGSEntryPointFunctionData_Load(TESFile* apFile)
{
    bool result = true;
    if (TESFile_GetTESChunk(apFile) != 0x42465045)
        result = Load(apFile);
    else
        TESFile_GetChunkData_uint(apFile, &data, 2);
    return result;
}
}   // namespace ns_BGSEntryPointFunctionData_Load

// @f4 0x1405620d0  shared/tesforms/character/BGSEntryPointFunction.cpp:586
namespace ns_BGSEntryPointFunctionData_ApplyOnAdd {
// src: RTTI .?AVBGSEntryPointFunctionData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionData {
public:
    virtual void BGSEntryPointFunctionData_InitItem();  // vtable slot 2
    virtual void ApplyOnAdd();  // vtable slot 3
};

// Does nothing in this class.
void BGSEntryPointFunctionData::ApplyOnAdd()
{
}
}   // namespace ns_BGSEntryPointFunctionData_ApplyOnAdd

// @f4 0x1405620e0  shared/tesforms/character/BGSEntryPointFunction.cpp:591
namespace ns_BGSEntryPointFunctionData_GetID {
struct BGSEntryPointFunctionData {
    uint64_t unk00;
    uint64_t pParent;
    uint16_t unk10;
    unsigned int GetID();
};

unsigned int BGSEntryPointFunctionData::GetID() {
    return unk10;
}
}   // namespace ns_BGSEntryPointFunctionData_GetID

// @f4 0x1405620f0  shared/tesforms/character/BGSEntryPointFunction.cpp:598
namespace ns_BGSEntryPointFunctionData_SetParentPerk {
class BGSPerk;
struct BGSEntryPointFunctionData {
    uint64_t unk00;
    void* pParent;
    void SetParentPerk(BGSPerk* value);
};

void BGSEntryPointFunctionData::SetParentPerk(BGSPerk* apParent) {
    pParent = apParent;
}
}   // namespace ns_BGSEntryPointFunctionData_SetParentPerk

// @f4 0x140562100  shared/tesforms/character/BGSEntryPointFunction.cpp:605
namespace ns_BGSEntryPointFunctionData_GetParentPerk {
class BGSPerk;
struct BGSEntryPointFunctionData {
    uint64_t unk00;
    void* unk08;
    void* GetParentPerk();
};

void* BGSEntryPointFunctionData::GetParentPerk() {
    return unk08;
}
}   // namespace ns_BGSEntryPointFunctionData_GetParentPerk

// @f4 0x140562110  shared/tesforms/character/BGSEntryPointFunction.cpp:542
namespace ns_BGSEntryPointFunctionData_CreateFunctionDataOfType {
class BGSPerk;
struct TESLevItem;
struct SpellItem;
struct ActorValueInfo;
void *AllocateDefaultAlignedBytes(size_t size);
struct BGSEntryPointFunctionData {
  void *owner;
  unsigned short entry;
  BGSEntryPointFunctionData(void *source, unsigned short index)
      : owner(source), entry(index) {}
  virtual ~BGSEntryPointFunctionData();
  static void *operator new(size_t bytes) {
    return AllocateDefaultAlignedBytes(bytes);
  }
};
struct BGSEntryPointFunctionDataOneValue : BGSEntryPointFunctionData {
  float value;
  virtual ~BGSEntryPointFunctionDataOneValue();
  BGSEntryPointFunctionDataOneValue(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), value(0) {}
};
struct BGSEntryPointFunctionDataTwoValue : BGSEntryPointFunctionData {
  float first, second;
  virtual ~BGSEntryPointFunctionDataTwoValue();
  BGSEntryPointFunctionDataTwoValue(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), first(0), second(0) {}
};
struct BGSEntryPointFunctionDataLeveledList : BGSEntryPointFunctionData {
  TESLevItem *list;
  virtual ~BGSEntryPointFunctionDataLeveledList();
  BGSEntryPointFunctionDataLeveledList(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), list(0) {}
};
struct BGSEntryPointFunctionDataActivateChoice : BGSEntryPointFunctionData {
  void *label;
  void *activation;
  unsigned short flags;
  virtual ~BGSEntryPointFunctionDataActivateChoice();
};
struct BGSEntryPointFunctionDataSpellItem : BGSEntryPointFunctionData {
  SpellItem *spell;
  virtual ~BGSEntryPointFunctionDataSpellItem();
  BGSEntryPointFunctionDataSpellItem(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), spell(0) {}
};
struct BGSEntryPointFunctionDataBooleanGraphVariable
    : BGSEntryPointFunctionData {
  const char *variable;
  unsigned value;
  virtual ~BGSEntryPointFunctionDataBooleanGraphVariable();
  BGSEntryPointFunctionDataBooleanGraphVariable(void *owner,
                                                unsigned short index)
      : BGSEntryPointFunctionData(owner, index), variable(0), value(0) {}
};
struct BGSEntryPointFunctionDataText : BGSEntryPointFunctionData {
  const char *text;
  virtual ~BGSEntryPointFunctionDataText();
};
struct BGSEntryPointFunctionDataAVAndValue : BGSEntryPointFunctionData {
  ActorValueInfo *actorValue;
  float value;
  virtual ~BGSEntryPointFunctionDataAVAndValue();
  BGSEntryPointFunctionDataAVAndValue(void *owner, unsigned short index)
      : BGSEntryPointFunctionData(owner, index), actorValue(0), value(0) {}
};
extern BGSEntryPointFunctionDataActivateChoice *
BGSEntryPointFunctionDataActivateChoice_ctor(BGSEntryPointFunctionDataActivateChoice *, void *,
              unsigned short);
extern BGSEntryPointFunctionDataText *
BGSEntryPointFunctionDataText_ctor(BGSEntryPointFunctionDataText *, void *, unsigned short);

BGSEntryPointFunctionData *BGSEntryPointFunctionData_CreateFunctionDataOfType(int aeFunctionDataType, BGSPerk* apParent,
                                         unsigned short ausID) {
  switch (aeFunctionDataType) {
  case 1:
    return new BGSEntryPointFunctionDataOneValue(apParent, ausID);
  case 2:
    return new BGSEntryPointFunctionDataTwoValue(apParent, ausID);
  case 3:
    return new BGSEntryPointFunctionDataLeveledList(apParent, ausID);
  case 4: {
    BGSEntryPointFunctionDataActivateChoice *data =
        static_cast<BGSEntryPointFunctionDataActivateChoice *>(
            AllocateDefaultAlignedBytes(
                sizeof(BGSEntryPointFunctionDataActivateChoice)));
    return data ? BGSEntryPointFunctionDataActivateChoice_ctor(data, apParent, ausID) : 0;
  }
  case 5:
    return new BGSEntryPointFunctionDataSpellItem(apParent, ausID);
  case 6:
    return new BGSEntryPointFunctionDataBooleanGraphVariable(apParent, ausID);
  case 7: {
    BGSEntryPointFunctionDataText *data =
        static_cast<BGSEntryPointFunctionDataText *>(
            AllocateDefaultAlignedBytes(sizeof(BGSEntryPointFunctionDataText)));
    return data ? BGSEntryPointFunctionDataText_ctor(data, apParent, ausID) : 0;
  }
  case 8:
    return new BGSEntryPointFunctionDataAVAndValue(apParent, ausID);
  }
  return 0;
}
}   // namespace ns_BGSEntryPointFunctionData_CreateFunctionDataOfType

// @f4 0x140562380  shared/tesforms/character/BGSEntryPointFunction.cpp:630
namespace ns_BGSEntryPointFunctionDataOneValue_LoadImpl {
struct TESFile
{
    char unk000[0x2B8];
    uint32_t m_actualChunkSize;
};

struct BGSEntryPointFunctionDataOneValue
{
    char unk00[0x18];
    uint32_t fValue;
};

bool TESFile_GetChunkData_uint(TESFile* source, void* destination, uint32_t size);

bool BGSEntryPointFunctionDataOneValue_LoadImpl(BGSEntryPointFunctionDataOneValue* target, TESFile* apFile)
{
    bool matched = apFile->m_actualChunkSize == 4;
    if (matched)
        TESFile_GetChunkData_uint(apFile, &target->fValue, 4);
    return matched;
}
}   // namespace ns_BGSEntryPointFunctionDataOneValue_LoadImpl

// @f4 0x1405623c0  shared/tesforms/character/BGSEntryPointFunction.cpp:675
namespace ns_BGSEntryPointFunctionDataTwoValue_CheckConvert {
class BGSPerk;

class ActorValueInfo {
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

class ActorValue {
public:
    static const ActorValueInfo* RemapActorValueIndex(int index);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


class BGSEntryPointFunctionData {
public:
    BGSEntryPointFunctionData() : pParent(nullptr), ID(0) {}
    BGSEntryPointFunctionData(BGSPerk* parent, unsigned short id) : pParent(parent), ID(id) {}
    virtual ~BGSEntryPointFunctionData() {}
    virtual void GetType();
    virtual void InitItem();
    virtual void ApplyOnAdd();
    virtual BGSEntryPointFunctionData* CheckConvert(unsigned char aucFunction) const;

    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    BGSPerk* pParent;
    unsigned short ID;
};

class BGSEntryPointFunctionDataAVAndValue : public BGSEntryPointFunctionData {
public:
    BGSEntryPointFunctionDataAVAndValue(const BGSEntryPointFunctionData& other)
        : BGSEntryPointFunctionData(other.pParent, other.ID), pActorValue(nullptr), fValue(0.0f) {}

    const ActorValueInfo* pActorValue;
    float fValue;
};

class BGSEntryPointFunctionDataTwoValue : public BGSEntryPointFunctionData {
public:
    virtual BGSEntryPointFunctionData* CheckConvert(unsigned char aucFunction) const;

    float fValue1;
    float fValue2;
};

// src: PC_PDB_2019 0x1405623c0
BGSEntryPointFunctionData* BGSEntryPointFunctionDataTwoValue::CheckConvert(unsigned char aucFunction) const {
    BGSEntryPointFunctionDataAVAndValue* converted = nullptr;
    if (aucFunction == 5 || aucFunction == 12 || aucFunction == 13 || aucFunction == 14) {
        converted = new BGSEntryPointFunctionDataAVAndValue(*this);
        converted->fValue = fValue2;
        const ActorValueInfo* av = ActorValue::RemapActorValueIndex(static_cast<int>(fValue1));
        uint32_t formID = av ? av->formID : 0;
        converted->pActorValue = reinterpret_cast<const ActorValueInfo*>(static_cast<uintptr_t>(formID));
    }
    return converted;
}
}   // namespace ns_BGSEntryPointFunctionDataTwoValue_CheckConvert

// @f4 0x140562490  shared/tesforms/character/BGSEntryPointFunction.cpp:655
namespace ns_BGSEntryPointFunctionDataTwoValue_LoadImpl {
extern "C" bool TESFile_GetChunkData_uint(void* source, void* destination, uint32_t size);

struct TESFile {
    uint8_t unk00[0x2b8];
    uint32_t m_actualChunkSize;
};

struct BGSEntryPointFunctionDataTwoValue {
    uint8_t unk00[0x18];
    float x;
    float y;
};

struct PointPair {
    float x;
    float y;
};

bool BGSEntryPointFunctionDataTwoValue_LoadImpl(BGSEntryPointFunctionDataTwoValue* output, TESFile* node)
{
    bool matches = node->m_actualChunkSize == 8;
    if (matches) {
        PointPair point;
        TESFile_GetChunkData_uint(node, &point, 8);
        output->x = point.x;
        output->y = point.y;
    }
    return matches;
}
}   // namespace ns_BGSEntryPointFunctionDataTwoValue_LoadImpl

// @f4 0x1405624f0  shared/tesforms/character/BGSEntryPointFunction.cpp:706
namespace ns_BGSEntryPointFunctionDataAVAndValue_InitItem {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char ActorValueInfo_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void BGSEntryPointFunctionDataAVAndValue_InitItem(uint64_t self, uint64_t apOwner)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x18);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(apOwner == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(apOwner) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(ActorValueInfo_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(self + 0x18) = callResult881;
        }
    }
}
}   // namespace ns_BGSEntryPointFunctionDataAVAndValue_InitItem

// @f4 0x140562560  shared/tesforms/character/BGSEntryPointFunction.cpp:718
namespace ns_BGSEntryPointFunctionDataAVAndValue_LoadImpl {
class TESFile;
extern "C" void TESFile_GetChunkData_uint(void* self, void* out, uint32_t count);

struct BGSEntryPointFunctionDataAVAndValue {
    uint8_t unk00[0x18];
    uint64_t unk18;
    float unk20;
};

extern "C" bool BGSEntryPointFunctionDataAVAndValue_LoadImpl(BGSEntryPointFunctionDataAVAndValue* self, void* other)
{
    bool bl = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(other) + 0x2b8) == 8;
    if (bl) {
        struct { uint32_t a; float b; } out;
        TESFile_GetChunkData_uint(other, &out, 8);
        self->unk18 = static_cast<uint64_t>(out.a);
        self->unk20 = out.b;
    }
    return bl;
}
}   // namespace ns_BGSEntryPointFunctionDataAVAndValue_LoadImpl

// @f4 0x1405625c0  shared/tesforms/character/BGSEntryPointFunction.cpp:765
namespace ns_BGSEntryPointFunctionDataLeveledList_InitItem {
class TESFile;

// The engine form the reference is resolved against. Only GetFile, the static compile-index
// fixup and the vtable slot at +0x1c8 are used; the placeholders above it only advance the table.
struct TESForm
{
    virtual void vt000();
    virtual void vt008();
    virtual void vt010();
    virtual void vt018();
    virtual void vt020();
    virtual void vt028();
    virtual void vt030();
    virtual void vt038();
    virtual void vt040();
    virtual void vt048();
    virtual void vt050();
    virtual void vt058();
    virtual void vt060();
    virtual void vt068();
    virtual void vt070();
    virtual void vt078();
    virtual void vt080();
    virtual void vt088();
    virtual void vt090();
    virtual void vt098();
    virtual void vt0a0();
    virtual void vt0a8();
    virtual void vt0b0();
    virtual void vt0b8();
    virtual void vt0c0();
    virtual void vt0c8();
    virtual void vt0d0();
    virtual void vt0d8();
    virtual void vt0e0();
    virtual void vt0e8();
    virtual void vt0f0();
    virtual void vt0f8();
    virtual void vt100();
    virtual void vt108();
    virtual void vt110();
    virtual void vt118();
    virtual void vt120();
    virtual void vt128();
    virtual void vt130();
    virtual void vt138();
    virtual void vt140();
    virtual void vt148();
    virtual void vt150();
    virtual void vt158();
    virtual void vt160();
    virtual void vt168();
    virtual void vt170();
    virtual void vt178();
    virtual void vt180();
    virtual void vt188();
    virtual void vt190();
    virtual void vt198();
    virtual void vt1a0();
    virtual void vt1a8();
    virtual void vt1b0();
    virtual void vt1b8();
    virtual void vt1c0();
    virtual void vt1c8();

    TESFile* GetFile(int a_index);
    static void AddCompileIndex(unsigned int& a_id, TESFile* a_file);
};

// The slot holds a compiled-form id until it is resolved, and the object afterwards.
union CompiledRef
{
    void* item;
    unsigned int id;
};

struct BGSEntryPointFunctionDataLeveledList
{
    char unk00[0x18];
    CompiledRef ref;
};

// The game's own type descriptors: TESForm (the source type) and TESLevItem (the target).
extern "C" const unsigned char TESForm_RTTI_Type_Descriptor[];
extern "C" const unsigned char TESLevItem_RTTI_Type_Descriptor[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int a_id);

// Resolves the holder's compiled reference; if it does not resolve, the form fixes it up.
void BGSEntryPointFunctionDataLeveledList_InitItem(BGSEntryPointFunctionDataLeveledList* a_self, TESForm* apOwner)
{
    if (a_self->ref.item != nullptr) {
        unsigned int id = a_self->ref.id;
        TESFile* file = apOwner->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        a_self->ref.item = RTDynamicCast(TESForm_GetFormByNumericID(id), 0,
                                               TESForm_RTTI_Type_Descriptor,
                                               TESLevItem_RTTI_Type_Descriptor, 0);
        if (a_self->ref.item == nullptr) {
            apOwner->vt1c8();
        }
    }
}
}   // namespace ns_BGSEntryPointFunctionDataLeveledList_InitItem

// @f4 0x140562650  shared/tesforms/character/BGSEntryPointFunction.cpp:748
namespace ns_BGSEntryPointFunctionDataLeveledList_LoadImpl {
struct Object {
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint8_t unknown020[0x298];
    uint32_t unknown2b8;
};

void TESFile_GetChunkData_uint(Object* object, uint32_t* value, uint32_t count);

uint8_t BGSEntryPointFunctionDataLeveledList_LoadImpl(Object* object, Object* source)
{
    bool equal = (source->unknown2b8 == 4);
    uint8_t result = equal;
    if (equal)
    {
        uint32_t value = 0;
        TESFile_GetChunkData_uint(source, &value, 4);
        object->unknown018 = value;
    }
    return result;
}
}   // namespace ns_BGSEntryPointFunctionDataLeveledList_LoadImpl

// @f4 0x1405626b0  shared/tesforms/character/BGSEntryPointFunction.cpp:819
namespace ns_BGSEntryPointFunctionDataSpellItem_InitItem {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char SpellItem_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void BGSEntryPointFunctionDataSpellItem_InitItem(uint64_t self, uint64_t apOwner)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x18);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(apOwner == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(apOwner) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(SpellItem_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(self + 0x18) = callResult881;
        }
    }
}
}   // namespace ns_BGSEntryPointFunctionDataSpellItem_InitItem

// @f4 0x140562720  shared/tesforms/character/BGSEntryPointFunction.cpp:802
namespace ns_BGSEntryPointFunctionDataSpellItem_LoadImpl {
struct Object {
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint8_t unknown020[0x298];
    uint32_t unknown2b8;
};

void TESFile_GetChunkData_uint(Object* object, uint32_t* value, uint32_t count);

uint8_t BGSEntryPointFunctionDataSpellItem_LoadImpl(Object* object, Object* source)
{
    bool equal = (source->unknown2b8 == 4);
    uint8_t result = equal;
    if (equal)
    {
        uint32_t value = 0;
        TESFile_GetChunkData_uint(source, &value, 4);
        object->unknown018 = value;
    }
    return result;
}
}   // namespace ns_BGSEntryPointFunctionDataSpellItem_LoadImpl

// @f4 0x140562780  shared/tesforms/character/BGSEntryPointFunction.cpp:862
namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_ApplyOnAdd {
// src: modding community (NiRefObject: reference count at 0x08)
struct BSAnimationGraphManager
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct LocalNiPointer
{
    LocalNiPointer() : object(NULL) {}

    // Drops the reference (written out by hand at the end of the scope).
    void Release()
    {
        BSAnimationGraphManager* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
        {
            released->DeleteThis(1);
        }
    }

    BSAnimationGraphManager* object;
};

struct Actor;

// The arguments handed to the handler.
struct Arguments
{
    Actor* actor; // 0x00
    uint32_t         value; // 0x08
};

void BSAnimationGraphManager_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor(BSAnimationGraphManager* object, const Arguments* arguments) throw();

struct IAnimationGraphManagerHolder
{
    virtual void unk00(); virtual void NotifyAnimationGraphImpl(); virtual void EventSuccessfullyProcessed(); virtual void ModifyInitialAnimationStateImpl();
    virtual bool Find(LocalNiPointer* result) throw(); // slot 4
};

struct Actor
{
    uint8_t          unk00[0x1A];
    uint8_t          formType; // 0x1A
    uint8_t          unk1B[0x2D];
    IAnimationGraphManagerHolder lookup;   // 0x48
};

struct Data
{
    uint8_t unk00[0x10];
    uint8_t value; // 0x10
};

struct BGSEntryPointFunctionDataBooleanGraphVariable
{
    void BGSEntryPointFunctionDataBooleanGraphVariable_ApplyOnAdd(Actor* reference, const Data* data);
};

// For an actor with data: finds its object and hands it the actor and the value.
void BGSEntryPointFunctionDataBooleanGraphVariable::BGSEntryPointFunctionDataBooleanGraphVariable_ApplyOnAdd(Actor* reference, const Data* apPerkEntry)
{
    if (reference)
    {
        Actor* actor = reference->formType == 0x41 ? reference : NULL;
        if (actor && apPerkEntry)
        {
            Arguments visitor;
            visitor.actor = actor;
            visitor.value = apPerkEntry->value;
            LocalNiPointer found;
            if (actor->lookup.Find(&found))
            {
                BSAnimationGraphManager_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor(found.object, &visitor);
            }
            found.Release();
        }
    }
}
}   // namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_ApplyOnAdd

// @f4 0x1405628a0  shared/tesforms/character/BGSEntryPointFunction.cpp:1001
// The thread-local form type.  src: reasoned name (TLS offset 0x9c0)
extern "C" __declspec(thread) int etMemContextS;

// The entry-point text builder.  src: traced callee
extern "C" void BGSLocalizedString_LoadChunk(void* p, void* a2);

// The entry-point function data.  src: RTTI (BGSEntryPointFunctionDataText)
struct EntryPointData {
    uint8_t m_pad000[0x18];
};

// Builds the text with the thread-local form type overridden.  src: reasoned name
bool BGSEntryPointFunctionDataText_LoadImpl(EntryPointData* self, void* apFile)
{
    int saved = etMemContextS;
    etMemContextS = 0x62;
    BGSLocalizedString_LoadChunk((char*)self + 0x18, apFile);
    etMemContextS = saved;
    return true;
}

// @f4 0x1405628f0  shared/tesforms/character/BGSEntryPointFunction.cpp:987
namespace ns_BGSEntryPointFunctionDataActivateChoice_InitItem {
// src: RTTI (BGSEntryPointFunctionDataActivateChoice, virtual slot 2) and the shared symbol map.
class TESFile;
class TESForm;
class SpellItem;

class TESForm {
public:
    virtual void unkVirtual();
    TESFile* GetFile(int fileIndex);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
};

class SpellItem : public TESForm {
public:
    virtual void unkVirtual();
};

TESForm* TESForm_GetFormByNumericID(int formID);

class BGSEntryPointFunctionDataActivateChoice {
public:
    void ResolveSpellItem(TESForm* owner);

    uint64_t unk00;
    uint64_t pParent;
    uint64_t unk10;
    uint64_t ActivateChoiceLabel_StringData_pData;
    union {
        unsigned int formID;
        SpellItem* spellItem;
    } form;
};

void BGSEntryPointFunctionDataActivateChoice::ResolveSpellItem(TESForm* apOwner)
{
    unsigned int itempInt = this->form.formID;
    if (itempInt == 0 || apOwner == NULL)
        return;
    TESFile* file = apOwner->GetFile(-1);
    TESForm::AddCompileIndex(itempInt, file);
    TESForm* resolved = TESForm_GetFormByNumericID(itempInt);
    this->form.spellItem = dynamic_cast<SpellItem*>(resolved);
}
}   // namespace ns_BGSEntryPointFunctionDataActivateChoice_InitItem

// @f4 0x140562990  shared/tesforms/character/BGSEntryPointFunction.cpp:921
namespace ns_BGSEntryPointFunctionDataActivateChoice_LoadImpl {
class BSFile;
class SpellItem;
class TESObjectCELL;
class TESBitArrayFile;

// src: PC_PDB_2019 (CHUNK_ID: subrecord codes as the four bytes read from the file)
enum CHUNK_ID
{
    CHUNK_EPF2 = '2FPE',
    CHUNK_EPF3 = '3FPE',
    CHUNK_EPFD = 'DFPE'
};

// src: PC_PDB_2019 (FORM: the header of the record being read)
struct FORM
{
    unsigned int form;            // 00
    unsigned int length;          // 04
    unsigned int flags;           // 08
    unsigned int formID;          // 0c
    unsigned int versionControl;  // 10
    unsigned short formVersion;   // 14
    unsigned short vcVersion;     // 16
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, TESFile*>, the scatter table's fields)
struct TESFileMap
{
    unsigned int uiPad00;      // 00
    unsigned int uiPad04;      // 04
    unsigned int uiSize;       // 08
    unsigned int uiFree;       // 0c
    unsigned int uiFreeOffset; // 10
    unsigned int uiPad14;      // 14
    void* pEOL;                // 18
    void* pAllocator;          // 20
    void* pEntries;            // 28
};

// src: PC_PDB_2019 (TESFile, the members up to the current chunk)
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);

    int m_lastError;                          // 000
    TESFile* pThreadSafeParent;               // 008
    TESFileMap ThreadSafeFileMap;             // 010
    void* spPageCache;                        // 040
    BSFile* m_pLockedFile;                    // 048
    BSFile* m_pFile;                          // 050
    TESBitArrayFile* pFormUserDataBitArray;   // 058
    TESBitArrayFile* pFormVersionBitArray;    // 060
    TESBitArrayFile* pFormIDBitArray;         // 068
    char m_Filename[260];                     // 070
    char m_Path[260];                         // 174
    char* m_pBuffer;                          // 278
    unsigned int m_uiBufferAllocSize;         // 280
    unsigned int m_firstCellOffset;           // 284
    unsigned int m_currCellOffset;            // 288
    TESObjectCELL* m_pCurrCell;               // 290
    unsigned int m_currRefOffset;             // 298
    FORM m_currentform;                       // 29c
    CHUNK_ID m_currentchunkID;                // 2b4
    unsigned int m_actualChunkSize;           // 2b8
};

// src: PC_PDB_2019 (BGSLocalizedString)
class BGSLocalizedString
{
public:
    void LoadChunk(TESFile& arFile);

    void* pData;
};

// src: PC_PDB_2019 (BGSEntryPointFunctionData; the ID is the one CreateFunctionDataOfType takes, name reasoned)
class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();

    BGSPerk* pPerk;          // 08
    unsigned short usID;     // 10
};

// src: PC_PDB_2019 (BGSEntryPointFunctionDataActivateChoice)
class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData
{
public:
    virtual bool LoadImpl(TESFile* apFile);

    BGSLocalizedString ActivateChoiceLabel;   // 18
    SpellItem* pSpell;                        // 20 (the form ID until the form is resolved)
    unsigned short usFlags;                   // 28
};

// src: PC_PDB_2019 0x140562990 (Shared/TESForms/Character/BGSEntryPointFunction.cpp)
// Reads the label (EPF2), flags (EPF3, whose layout changed with the form version) and spell (EPFD) subrecords.
bool BGSEntryPointFunctionDataActivateChoice::LoadImpl(TESFile* apFile)
{
    bool bResult = true;
    switch (apFile->GetTESChunk())
    {
    case CHUNK_EPF2:
        ActivateChoiceLabel.LoadChunk(*apFile);
        break;

    case CHUNK_EPF3:
        if (apFile->m_currentform.formVersion < 35)
        {
            apFile->GetChunkData(&usFlags, sizeof(usFlags));
            usID = 0xffff;
        }
        else if (apFile->m_currentform.formVersion < 127)
        {
            bResult = apFile->m_actualChunkSize == 4;
            if (bResult)
            {
                struct
                {
                    unsigned short usFlags;
                    unsigned short usID;
                } saveData;
                apFile->GetChunkData(&saveData, apFile->m_actualChunkSize);
                usFlags = saveData.usFlags;
                usID = saveData.usID;
            }
        }
        else
        {
            bResult = apFile->m_actualChunkSize == 2;
            if (bResult)
                apFile->GetChunkData(&usFlags, sizeof(usFlags));
        }
        break;

    case CHUNK_EPFD:
        bResult = apFile->m_actualChunkSize == 4;
        if (bResult)
        {
            unsigned int spellID = 0;
            apFile->GetChunkData(&spellID, sizeof(spellID));
            pSpell = (SpellItem*)(unsigned __int64)spellID;
        }
        break;
    }
    return bResult;
}
}   // namespace ns_BGSEntryPointFunctionDataActivateChoice_LoadImpl

// @f4 0x140562b00  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSEntryPointFunction_lambda_ba46875e_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x140562b30  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSEntryPointFunction_lambda_ba46875e_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140562b90  shared/tesforms/character/BGSEntryPointFunction.cpp:108
namespace ns_SendPerkEntryRun {
struct NiRefObject {
    virtual void Slot0() throw();
    virtual void ReleaseThis() throw();

    long m_uiRefCount;
};

struct TESObjectREFR {
    uint64_t a;
    uint64_t SourceFiles;
    uint64_t c;
    uint64_t d;
    NiRefObject refBase;
};

struct SmartPtr {
    TESObjectREFR* ptr;

    SmartPtr(TESObjectREFR* p) throw() : ptr(p) {
        if (p) {
            _InterlockedIncrement(&p->refBase.m_uiRefCount);
        }
    }

    ~SmartPtr() throw() {
        if (ptr) {
            NiRefObject* base = &ptr->refBase;
            if (((_InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                base->ReleaseThis();
            }
        }
    }
};

struct Owner {
    uint64_t a;
    uint64_t b;
    uint32_t c;
    uint32_t id;
};

class Holder {
public:
    void Run(TESObjectREFR* a, TESObjectREFR* b);

    uint64_t a;
    Owner* owner;
    uint16_t index;
};

extern "C" void TESObjectREFR_Events_SendPerkEntryRun(uint32_t id, uint16_t index, const SmartPtr& a, const SmartPtr& b);

void Holder::Run(TESObjectREFR* apTarget, TESObjectREFR* apPerkOwner)
{
    uint16_t idx = index;
    Owner* o = owner;
    if (idx != 0xffff && o) {
        TESObjectREFR_Events_SendPerkEntryRun(o->id, idx, apTarget, apPerkOwner);
    }
}
}   // namespace ns_SendPerkEntryRun

// @f4 0x140562c60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEntryPointFunction_lambda_5f4105ed_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSEntryPointFunction_lambda_5f4105ed_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSEntryPointFunction_lambda_5f4105ed_operator_call

// @f4 0x140562ce0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEntryPointFunction_lambda_31e227a4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSEntryPointFunction_lambda_31e227a4_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSEntryPointFunction_lambda_31e227a4_operator_call

// @f4 0x140562d60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEntryPointFunction_lambda_6ff00726_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSEntryPointFunction_lambda_6ff00726_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSEntryPointFunction_lambda_6ff00726_operator_call

// @f4 0x140562df0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSEntryPointFunction_lambda_751befac_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140562e10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPointFunction_lambda_751befac_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSEntryPointFunction_lambda_751befac_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSEntryPointFunction_lambda_751befac_helper_func_cdecl

// @f4 0x140562e40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPointFunction_lambda_515b1ebe_operator_call {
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

bool BGSEntryPointFunction_lambda_515b1ebe_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSEntryPointFunction_lambda_515b1ebe_operator_call

// @f4 0x140562e90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPointFunction_lambda_515b1ebe_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEntryPointFunction_lambda_515b1ebe_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSEntryPointFunction_lambda_515b1ebe_helper_func_cdecl

// @f4 0x140562f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPointFunction_lambda_bff78e62_operator_call {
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

bool BGSEntryPointFunction_lambda_bff78e62_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSEntryPointFunction_lambda_bff78e62_operator_call

// @f4 0x140562f60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPointFunction_lambda_bff78e62_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEntryPointFunction_lambda_bff78e62_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSEntryPointFunction_lambda_bff78e62_helper_func_cdecl

// @f4 0x1405630f0  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_ApplyOnAddAnimationGraphVisitor

// @f4 0x1405631a0  shared/tesforms/character/BGSEntryPointFunction.h:473
namespace ns_BGSEntryPointFunctionDataActivateChoice_ctor {
// BGSLocalizedString::BGSLocalizedString  // src: PDB 1.10.155
void BGSLocalizedString_ctor(void* string);
// BGSLocalizedString::SetString  // src: PDB 1.10.155
void BGSLocalizedString_SetString(void* string, const char* value);

// `vftable' of BGSEntryPointFunctionDataActivateChoice  // src: PDB 1.10.155
extern const unsigned char BGSEntryPointFunctionDataActivateChoice_vftable[];

struct SpellItem;  // src: PDB 1.10.155


// BGSEntryPointFunctionDataActivateChoice : BGSEntryPointFunctionData  // src: PDB 1.10.155
struct BGSEntryPointFunctionDataActivateChoice
{
    const void* vftable;                        // 0x00
    BGSPerk* pParent;                           // 0x08
    unsigned short ID;                          // 0x10
    BGSLocalizedString ActivateChoiceLabel;     // 0x18
    SpellItem* pSpell;                          // 0x20
    unsigned short usFlags;                     // 0x28
};

// BGSEntryPointFunctionDataActivateChoice::BGSEntryPointFunctionDataActivateChoice  // src: PDB 1.10.155
BGSEntryPointFunctionDataActivateChoice* BGSEntryPointFunctionDataActivateChoice_ctor(
    BGSEntryPointFunctionDataActivateChoice* self,
    BGSPerk* apParent,
    unsigned short ausID)
{
    self->pParent = apParent;
    self->ID = ausID;
    self->vftable = BGSEntryPointFunctionDataActivateChoice_vftable;
    BGSLocalizedString_ctor(&self->ActivateChoiceLabel);
    self->pSpell = nullptr;
    self->usFlags = 0;
    BGSLocalizedString_SetString(&self->ActivateChoiceLabel, nullptr);
    return self;
}
}   // namespace ns_BGSEntryPointFunctionDataActivateChoice_ctor

// @f4 0x140563270  shared/tesforms/character/BGSEntryPointFunction.h:438
namespace ns_BGSEntryPointFunctionDataText_ctor {
struct BGSEntryPointFunctionDataText;

struct BGSEntryPointFunctionDataText
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	char pad12[0x6];
	Member18_Object k18;
};

extern void* BGSEntryPointFunctionDataText_vftable[];
void BGSLocalizedString_ctor(void*);

BGSEntryPointFunctionDataText* BGSEntryPointFunctionDataText_ctor(BGSEntryPointFunctionDataText* apThis, unsigned __int64 apParent, unsigned short ausID)
{
	apThis->u8 = apParent;
	apThis->u10 = (unsigned short)ausID;
	apThis->pVtable = BGSEntryPointFunctionDataText_vftable;
	BGSLocalizedString_ctor(&apThis->k18);
	return apThis;
}
}   // namespace ns_BGSEntryPointFunctionDataText_ctor

// @f4 0x1405632e0  shared/tesforms/character/BGSEntryPointFunction.h:474
namespace ns_BGSEntryPointFunctionDataActivateChoice_dtor {
struct BGSLocalizedString
{
	char data[0x8];
};

struct BGSEntryPointFunctionDataActivateChoice
{
	void** pVtable;
	char pad08[0x10];
	BGSLocalizedString ActivateChoiceLabel;
};
extern void* BGSEntryPointFunctionDataActivateChoice_vftable[];
void BSFixedStringCS_dtor(void* apThis);
extern void* BGSEntryPointFunctionData_vftable[];

void BGSEntryPointFunctionDataActivateChoice_dtor(BGSEntryPointFunctionDataActivateChoice* apThis)
{
	apThis->pVtable = BGSEntryPointFunctionDataActivateChoice_vftable;
	BSFixedStringCS_dtor(&apThis->ActivateChoiceLabel);
	apThis->pVtable = BGSEntryPointFunctionData_vftable;
}
}   // namespace ns_BGSEntryPointFunctionDataActivateChoice_dtor

// @f4 0x140563310
namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_dtor {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);

// The vtable restored when the object is torn down.  src: reasoned name
extern "C" char BGSEntryPointFunctionData_vftable[];

// An object owning one pointer that is released during teardown.
// src: reasoned name
struct BGSEntryPointFunctionDataBooleanGraphVariable {
    void*   vtable;    // +0x00
    uint8_t pad08[0x10];
    void*   cVariable_pString;   // +0x18
};

// Releases the owned pointer and restores the vtable.
// src: reasoned name
void BGSEntryPointFunctionDataBooleanGraphVariable_dtor(BGSEntryPointFunctionDataBooleanGraphVariable* self)
{
    void* owned = self->cVariable_pString;
    if (owned != NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(owned, false);
        self->cVariable_pString = NULL;
    }

    self->vtable = BGSEntryPointFunctionData_vftable;
}
}   // namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_dtor

// @f4 0x1405633c0
namespace ns_BGSEntryPointFunctionDataText_dtor {
struct BGSLocalizedString
{
	char data[0x8];
};

struct BGSEntryPointFunctionDataText
{
	void** pVtable;
	char pad08[0x10];
	BGSLocalizedString cText;
};
void BSFixedStringCS_dtor(void* apThis);
extern void* BGSEntryPointFunctionData_vftable[];

void BGSEntryPointFunctionDataText_dtor(BGSEntryPointFunctionDataText* apThis)
{
	BSFixedStringCS_dtor(&apThis->cText);
	apThis->pVtable = BGSEntryPointFunctionData_vftable;
}
}   // namespace ns_BGSEntryPointFunctionDataText_dtor

// @f4 0x140563400  shared/tesforms/character/BGSEntryPointFunction.cpp:844
uint64_t BGSEntryPoint_HandleEntryPoint(uint32_t, uint64_t, uint64_t);

uint32_t ApplyOnAddAnimationGraphVisitor_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BGSEntryPoint_HandleEntryPoint(value3, value2, value1);
    return 1;
}

// @f4 0x140563430
namespace ns_BGSEntryPointFunctionData_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSEntryPointFunctionData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionData_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSEntryPointFunctionData_vftable;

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
}   // namespace ns_BGSEntryPointFunctionData_scalar_deleting_dtor

// @f4 0x140563480
namespace ns_BGSEntryPointFunctionDataAVAndValue_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSEntryPointFunctionData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataAVAndValue_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSEntryPointFunctionData_vftable;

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
}   // namespace ns_BGSEntryPointFunctionDataAVAndValue_scalar_deleting_dtor

// @f4 0x1405634d0
namespace ns_BGSEntryPointFunctionDataActivateChoice_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct BGSEntryPointFunctionDataActivateChoice
{
	void** pVtable;
	char pad08[0x10];
	BGSLocalizedString k18;
};
extern void* BGSEntryPointFunctionDataActivateChoice_vftable[];
void BSFixedStringCS_dtor(void* apThis);
extern void* BGSEntryPointFunctionData_vftable[];

BGSEntryPointFunctionDataActivateChoice* BGSEntryPointFunctionDataActivateChoice_scalar_deleting_dtor(BGSEntryPointFunctionDataActivateChoice* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BGSEntryPointFunctionDataActivateChoice_vftable;
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = BGSEntryPointFunctionData_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSEntryPointFunctionDataActivateChoice_scalar_deleting_dtor

// @f4 0x140563540
namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSEntryPointFunctionDataBooleanGraphVariable_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSEntryPointFunctionDataBooleanGraphVariable_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSEntryPointFunctionDataBooleanGraphVariable_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_scalar_deleting_dtor

// @f4 0x1405635a0
namespace ns_BGSEntryPointFunctionDataLeveledList_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSEntryPointFunctionData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataLeveledList_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSEntryPointFunctionData_vftable;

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
}   // namespace ns_BGSEntryPointFunctionDataLeveledList_scalar_deleting_dtor

// @f4 0x1405635f0
namespace ns_BGSEntryPointFunctionDataOneValue_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSEntryPointFunctionData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataOneValue_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSEntryPointFunctionData_vftable;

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
}   // namespace ns_BGSEntryPointFunctionDataOneValue_scalar_deleting_dtor

// @f4 0x140563640
namespace ns_BGSEntryPointFunctionDataSpellItem_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSEntryPointFunctionData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataSpellItem_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSEntryPointFunctionData_vftable;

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
}   // namespace ns_BGSEntryPointFunctionDataSpellItem_scalar_deleting_dtor

// @f4 0x140563690
namespace ns_BGSEntryPointFunctionDataText_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct BGSLocalizedString
{
	char data[0x8];
};

struct BGSEntryPointFunctionDataText
{
	void** pVtable;
	char pad08[0x10];
	BGSLocalizedString k18;
};
void BSFixedStringCS_dtor(void* apThis);
extern void* BGSEntryPointFunctionData_vftable[];

BGSEntryPointFunctionDataText* BGSEntryPointFunctionDataText_scalar_deleting_dtor(BGSEntryPointFunctionDataText* apThis, unsigned int auiFlags)
{
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = BGSEntryPointFunctionData_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSEntryPointFunctionDataText_scalar_deleting_dtor

// @f4 0x140563700
namespace ns_BGSEntryPointFunctionDataTwoValue_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSEntryPointFunctionData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSEntryPointFunctionDataTwoValue_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSEntryPointFunctionData_vftable;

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
}   // namespace ns_BGSEntryPointFunctionDataTwoValue_scalar_deleting_dtor

// @f4 0x140563750  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSEntryPointFunctionDataActivateChoice {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSEntryPointFunctionDataActivateChoice(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSEntryPointFunctionDataActivateChoice

// @f4 0x1405637d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSEntryPointFunctionDataActivateChoice {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct PointerArray : public BSTSmallArrayHeapAllocator<0x20>
{
    BSTArrayBase base;          // 0x28

    uint32_t BSTArray_AddUninitialized_BGSEntryPointFunctionDataActivateChoice();
};

uint32_t PointerArray::BSTArray_AddUninitialized_BGSEntryPointFunctionDataActivateChoice()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSEntryPointFunctionDataActivateChoice

// @f4 0x140563810  shared/tesforms/character/BGSEntryPointFunction.h:179
namespace ns_BGSEntryPointFunctionData_CheckConvert {
class BGSEntryPointFunctionData;

int BGSEntryPointFunctionData_CheckConvert(const BGSEntryPointFunctionData*)
{
    return 0;
}
}   // namespace ns_BGSEntryPointFunctionData_CheckConvert

// @f4 0x140563820  shared/tesforms/character/BGSPerk.h:308
struct BGSEntryPointPerkEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t Data_cEntryPoint;
    unsigned int GetEntryPoint();
};

unsigned int BGSEntryPointPerkEntry::GetEntryPoint() {
    return Data_cEntryPoint;
}

// @f4 0x140563830  shared/tesforms/character/BGSEntryPointFunction.h:339
namespace ns_BGSEntryPointFunctionDataLeveledList_GetLeveledList {
class TESLevItem;
struct BGSEntryPointFunctionDataLeveledList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    void* GetLeveledList();
};

void* BGSEntryPointFunctionDataLeveledList::GetLeveledList() {
    return unk18;
}
}   // namespace ns_BGSEntryPointFunctionDataLeveledList_GetLeveledList

// @f4 0x140563840  shared/tesforms/character/BGSEntryPointFunction.h:487
namespace ns_BGSEntryPointFunctionDataActivateChoice_GetReplaceDefault {
struct BGSEntryPointFunctionDataActivateChoice;

struct BGSEntryPointFunctionDataActivateChoice
{
	char pad00[0x28];
	unsigned short u28;
    unsigned int GetReplaceDefault();
};

unsigned int BGSEntryPointFunctionDataActivateChoice::GetReplaceDefault()
{

	return (u28 >> 1) & 1;
}
}   // namespace ns_BGSEntryPointFunctionDataActivateChoice_GetReplaceDefault

// @f4 0x140563850  shared/tesforms/character/BGSEntryPointFunction.h:484
namespace ns_BGSEntryPointFunctionDataActivateChoice_GetRunImmediately {
struct BGSEntryPointFunctionDataActivateChoice
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned short flags;
    unsigned int GetRunImmediately() const;
};
unsigned int BGSEntryPointFunctionDataActivateChoice::GetRunImmediately() const
{
    return flags & 0x1u;
}
}   // namespace ns_BGSEntryPointFunctionDataActivateChoice_GetRunImmediately

// @f4 0x140563860  shared/tesforms/character/BGSEntryPointFunction.h:294
// src: RTTI .?AVBGSEntryPointFunctionDataAVAndValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataAVAndValue {
public:
    virtual uint32_t GetType();  // vtable slot 1
};

// Returns the constant 8 for this class.
uint32_t BGSEntryPointFunctionDataAVAndValue::GetType()
{
    return 8;
}

// @f4 0x140563870  shared/tesforms/character/BGSEntryPointFunction.h:476
// src: RTTI .?AVBGSEntryPointFunctionDataActivateChoice@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataActivateChoice {
public:
    virtual uint32_t GetType();  // vtable slot 1
};

// Returns the constant 4 for this class.
uint32_t BGSEntryPointFunctionDataActivateChoice::GetType()
{
    return 4;
}

// @f4 0x140563880  shared/tesforms/character/BGSEntryPointFunction.h:408
namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_GetType {
// src: RTTI .?AVBGSEntryPointFunctionDataBooleanGraphVariable@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataBooleanGraphVariable {
public:
    virtual uint32_t GetType();  // vtable slot 1
};

// Returns the constant 6 for this class.
uint32_t BGSEntryPointFunctionDataBooleanGraphVariable::GetType()
{
    return 6;
}
}   // namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_GetType

// @f4 0x140563890  shared/tesforms/character/BGSEntryPointFunction.h:335
// src: RTTI .?AVBGSEntryPointFunctionDataLeveledList@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataLeveledList {
public:
    virtual uint32_t GetType();  // vtable slot 1
};

// Returns the constant 3 for this class.
uint32_t BGSEntryPointFunctionDataLeveledList::GetType()
{
    return 3;
}

// @f4 0x1405638a0  shared/tesforms/character/BGSEntryPointFunction.h:226
namespace ns_BGSEntryPointFunctionDataOneValue_GetType {
// src: RTTI .?AVBGSEntryPointFunctionDataOneValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataOneValue {
public:
    virtual uint32_t GetType();  // vtable slot 1
};

// Returns the constant 1 for this class.
uint32_t BGSEntryPointFunctionDataOneValue::GetType()
{
    return 1;
}
}   // namespace ns_BGSEntryPointFunctionDataOneValue_GetType

// @f4 0x1405638b0  shared/tesforms/character/BGSEntryPointFunction.h:372
// src: RTTI .?AVBGSEntryPointFunctionDataSpellItem@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataSpellItem {
public:
    virtual uint32_t GetType();  // vtable slot 1
};

// Returns the constant 5 for this class.
uint32_t BGSEntryPointFunctionDataSpellItem::GetType()
{
    return 5;
}

// @f4 0x1405638c0  shared/tesforms/character/BGSEntryPointFunction.h:440
// src: RTTI .?AVBGSEntryPointFunctionDataText@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataText {
public:
    virtual uint32_t GetType();  // vtable slot 1
};

// Returns the constant 7 for this class.
uint32_t BGSEntryPointFunctionDataText::GetType()
{
    return 7;
}

// @f4 0x1405638d0  shared/tesforms/character/BGSEntryPointFunction.h:258
// src: RTTI .?AVBGSEntryPointFunctionDataTwoValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataTwoValue {
public:
    virtual uint32_t GetType();  // vtable slot 1
};

// Returns the constant 2 for this class.
uint32_t BGSEntryPointFunctionDataTwoValue::GetType()
{
    return 2;
}

// @f4 0x1405638e0  shared/tesforms/character/BGSEntryPointFunction.h:262
float BGSEntryPointFunctionDataTwoValue_GetValue1(float* param)
{
	return param[6];
}

// @f4 0x1405638f0  shared/tesforms/character/BGSEntryPointFunction.h:263
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    unsigned char pad18;
    unsigned char pad19;
    unsigned char pad1a;
    unsigned char pad1b;
    float unk1c;
};

float BGSEntryPointFunctionDataTwoValue_GetValue2(C* self)
{
    return self->unk1c;
}

// @f4 0x140563900  shared/tesforms/character/BGSEntryPointFunction.h:228
namespace ns_BGSEntryPointFunctionDataOneValue_GetValue {
// Reads the float stored at offset 0x18 and returns it.
struct BGSEntryPointFunctionDataOneValue
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    float fValue;
    float GetValue();
};

static_assert(offsetof(BGSEntryPointFunctionDataOneValue, fValue) == 0x18, "");

float BGSEntryPointFunctionDataOneValue::GetValue()
{
    return fValue;
}
}   // namespace ns_BGSEntryPointFunctionDataOneValue_GetValue

// @f4 0x140563910  shared/tesforms/character/BGSEntryPointFunction.h:168
// src: RTTI .?AVBGSEntryPointFunctionData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionData {
public:
    virtual void InitItem();  // vtable slot 2
    virtual void BGSEntryPointFunctionData_ApplyOnAdd();  // vtable slot 3
};

// Does nothing in this class.
void BGSEntryPointFunctionData::InitItem()
{
}

// @f4 0x140563920  shared/tesforms/character/BGSEntryPointFunction.h:296
namespace ns_BGSEntryPointFunctionDataAVAndValue_QActorValue {
class ActorValueInfo;
struct BGSEntryPointFunctionDataAVAndValue {
    uint64_t unk00;
    uint64_t pParent;
    uint64_t unk10;
    ActorValueInfo* pActorValue;
    const ActorValueInfo* QActorValue();
};

const ActorValueInfo* BGSEntryPointFunctionDataAVAndValue::QActorValue() {
    return pActorValue;
}
}   // namespace ns_BGSEntryPointFunctionDataAVAndValue_QActorValue

// @f4 0x140563930  shared/tesforms/character/BGSEntryPointFunction.h:490
namespace ns_BGSEntryPointFunctionDataActivateChoice_QSpell {
class SpellItem;
struct BGSEntryPointFunctionDataActivateChoice {
    uint64_t unk00;
    uint64_t pParent;
    uint64_t unk10;
    uint64_t ActivateChoiceLabel;
    SpellItem* pSpell;
    SpellItem* QSpell();
};

SpellItem* BGSEntryPointFunctionDataActivateChoice::QSpell() {
    return pSpell;
}
}   // namespace ns_BGSEntryPointFunctionDataActivateChoice_QSpell

// @f4 0x140563940  shared/tesforms/character/BGSEntryPointFunction.h:376
namespace ns_BGSEntryPointFunctionDataSpellItem_QSpell {
class SpellItem;
struct BGSEntryPointFunctionDataSpellItem {
    uint64_t unk00;
    uint64_t pParent;
    uint64_t unk10;
    SpellItem* pSpell;
    SpellItem* QSpell();
};

SpellItem* BGSEntryPointFunctionDataSpellItem::QSpell() {
    return pSpell;
}
}   // namespace ns_BGSEntryPointFunctionDataSpellItem_QSpell

// @f4 0x140563950  shared/tesforms/character/BGSEntryPointFunction.h:442
namespace ns_BGSEntryPointFunctionDataText_QText {
struct BGSEntryPointFunctionDataText;

struct BGSEntryPointFunctionDataText
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void QText();
};

void BGSLocalizedString_QString(void*);

void BGSEntryPointFunctionDataText::QText()
{
    BGSLocalizedString_QString(&m18);
}
}   // namespace ns_BGSEntryPointFunctionDataText_QText

// @f4 0x140563960  shared/tesforms/character/BGSEntryPointFunction.h:297
// Unknown class; BGSEntryPointFunctionDataAVAndValue_QValue returns the float stored at offset 0x20.  src: placeholder
struct Unk
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   unk10;
    int   unk14;
    int   unk18;
    int   unk1C;
    float unk20;
};

float BGSEntryPointFunctionDataAVAndValue_QValue(Unk* object)
{
    return object->unk20;
}

// @f4 0x140563970  shared/tesforms/character/BGSEntryPointFunction.h:412
namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_QVariable {
struct BGSEntryPointFunctionDataBooleanGraphVariable {
    uint64_t unk00;
    uint64_t pParent;
    uint64_t unk10;
    uint8_t unk18;
    void* QVariable();
};

void* BGSEntryPointFunctionDataBooleanGraphVariable::QVariable() {
    return &unk18;
}
}   // namespace ns_BGSEntryPointFunctionDataBooleanGraphVariable_QVariable

// @f4 0x140563980  shared/tesforms/character/BGSEntryPointFunction.h:299
namespace ns_BGSEntryPointFunctionDataAVAndValue_SetActorValue {
class ActorValueInfo;
struct BGSEntryPointFunctionDataAVAndValue {
    uint64_t unk00;
    uint64_t pParent;
    uint64_t unk10;
    void* pActorValue;
    void SetActorValue(ActorValueInfo* value);
};

void BGSEntryPointFunctionDataAVAndValue::SetActorValue(ActorValueInfo* apValue) {
    pActorValue = apValue;
}
}   // namespace ns_BGSEntryPointFunctionDataAVAndValue_SetActorValue

// @f4 0x140563990  shared/tesforms/character/BGSEntryPointFunction.h:300
namespace ns_BGSEntryPointFunctionDataAVAndValue_SetValue {
// Object touched by this setter; only the field at offset 0x20 is known.
class BGSPerk;
class ActorValueInfo;
struct BGSEntryPointFunctionDataAVAndValue {
    void* unk00;
    BGSPerk* pParent;
    void* unk10;
    ActorValueInfo* pActorValue;
    float fValue;
    void SetValue(float value);
};

static_assert(offsetof(BGSEntryPointFunctionDataAVAndValue, fValue) == 0x20, "field offset");

// Stores the float argument into the object's field at offset 0x20.
void BGSEntryPointFunctionDataAVAndValue::SetValue(float afValue)
{
    fValue = afValue;
}
}   // namespace ns_BGSEntryPointFunctionDataAVAndValue_SetValue

// @f4 0x1429d3900  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEntryPointFunction();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEntryPointFunction() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEntryPointFunction);
}

// @f4 0x1429d3930  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSEntryPointFunction()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d3940  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEntryPointFunction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEntryPointFunction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEntryPointFunction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEntryPointFunction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEntryPointFunction

// @f4 0x1429d3950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEntryPointFunction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEntryPointFunction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEntryPointFunction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEntryPointFunction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEntryPointFunction

// @f4 0x1429d3960  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEntryPointFunction {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEntryPointFunction();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEntryPointFunction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEntryPointFunction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEntryPointFunction

// @f4 0x1429d3970  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSEntryPointFunction {
extern float DEG_1_BGSEntryPointFunction;
extern float real_41700000;
extern float DEG_15_BGSEntryPointFunction;

void init_DEG_15_BGSEntryPointFunction()
{
	DEG_15_BGSEntryPointFunction = real_41700000 * DEG_1_BGSEntryPointFunction;
}
}   // namespace ns_init_DEG_15_BGSEntryPointFunction

// @f4 0x1429d3990  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSEntryPointFunction {
extern float DEG_TO_RAD_BGSEntryPointFunction;
extern float DEG_1_BGSEntryPointFunction;

void init_DEG_1_BGSEntryPointFunction()
{
    DEG_1_BGSEntryPointFunction = DEG_TO_RAD_BGSEntryPointFunction;
}
}   // namespace ns_init_DEG_1_BGSEntryPointFunction

// @f4 0x1429d39b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSEntryPointFunction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSEntryPointFunction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSEntryPointFunction, 0);
}

// @f4 0x1429d39c0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSEntryPointFunction;
extern float fBS2HkScaleSC_BGSEntryPointFunction;

void init_bhkConvert_fBS2HkScaleSC_BGSEntryPointFunction()
{
    fBS2HkScaleSC_BGSEntryPointFunction = 1.0f / fHk2BSScaleSC_BGSEntryPointFunction;
}

// @f4 0x1429d39e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSEntryPointFunction {
extern float DEG_15_BGSEntryPointFunction;
extern float fMaxAngleToConsiderForwardC_BGSEntryPointFunction;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSEntryPointFunction()
{
    fMaxAngleToConsiderForwardC_BGSEntryPointFunction = DEG_15_BGSEntryPointFunction;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSEntryPointFunction

// @f4 0x1429d3a00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSEntryPointFunction {
extern float DEG_1_BGSEntryPointFunction;
extern float fSmallAngleS_BGSEntryPointFunction;

void init_Movement_Constants_fSmallAngleS_BGSEntryPointFunction()
{
    fSmallAngleS_BGSEntryPointFunction = DEG_1_BGSEntryPointFunction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSEntryPointFunction

// @f4 0x1429d3a20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSEntryPointFunction {
extern float DEG_1_BGSEntryPointFunction;
extern float fSmallAngleSpeedS_BGSEntryPointFunction;

void init_Movement_Constants_fSmallAngleSpeedS_BGSEntryPointFunction()
{
    fSmallAngleSpeedS_BGSEntryPointFunction = DEG_1_BGSEntryPointFunction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSEntryPointFunction

// @f4 0x1429d3a40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSEntryPointFunction {
extern float fBS2HkScaleSC_BGSEntryPointFunction;
extern float vBS2HkScaleSC_BGSEntryPointFunction;
extern float vBS2HkScaleSC_m128_f32_1_BGSEntryPointFunction;
extern float vBS2HkScaleSC_m128_f32_2_BGSEntryPointFunction;

void init_bhkConvert_vBS2HkScaleSC_BGSEntryPointFunction()
{
	vBS2HkScaleSC_BGSEntryPointFunction = fBS2HkScaleSC_BGSEntryPointFunction;
	vBS2HkScaleSC_m128_f32_1_BGSEntryPointFunction = fBS2HkScaleSC_BGSEntryPointFunction;
	vBS2HkScaleSC_m128_f32_2_BGSEntryPointFunction = fBS2HkScaleSC_BGSEntryPointFunction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSEntryPointFunction

// @f4 0x1429d3a70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSEntryPointFunction {
extern float fHk2BSScaleSC_BGSEntryPointFunction;
extern float vHk2BSScaleSC_BGSEntryPointFunction;
extern float vHk2BSScaleSC_m128_f32_1_BGSEntryPointFunction;
extern float vHk2BSScaleSC_m128_f32_2_BGSEntryPointFunction;

void init_bhkConvert_vHk2BSScaleSC_BGSEntryPointFunction()
{
	vHk2BSScaleSC_BGSEntryPointFunction = fHk2BSScaleSC_BGSEntryPointFunction;
	vHk2BSScaleSC_m128_f32_1_BGSEntryPointFunction = fHk2BSScaleSC_BGSEntryPointFunction;
	vHk2BSScaleSC_m128_f32_2_BGSEntryPointFunction = fHk2BSScaleSC_BGSEntryPointFunction;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSEntryPointFunction

// @f4 0x142b6d240
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEntryPointFunction {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEntryPointFunction()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEntryPointFunction

// @f4 0x142b6d2a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEntryPointFunction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEntryPointFunction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEntryPointFunction

// @f4 0x142b6d2b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEntryPointFunction()
{
}

// @f4 0x142b6d2c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEntryPointFunction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEntryPointFunction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEntryPointFunction
