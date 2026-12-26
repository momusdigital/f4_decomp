// src/f4staging/f4blk_141380000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x141387170
namespace f4m_141387170 {
extern unsigned __int64 DAT_1458d3308;

// src: PDB 1.10.155  GameScript::ReadFormIDFromSave
extern bool FUN_1413594c0(void* apStorage, unsigned int* apFormID);

// src: PDB 1.10.155  TESForm::GetFormByNumericID
struct TESForm {
    unsigned char pad[0x1a];
    unsigned char cFormType;
};
extern TESForm* FUN_140152c90(unsigned int aFormID);

// src: PDB 1.10.155  BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle {
    unsigned int iBits;
};

// src: PDB 1.10.155  Actor::GetActorHandle
extern BSPointerHandle* FUN_140d89690(void* apActor, BSPointerHandle* apResult);

// src: PDB 1.10.155  BSScript::IVirtualMachine: vtable at 0, refcount at 8
struct IVirtualMachine {
    volatile long refCount;
    virtual ~IVirtualMachine() {} // src: PDB 1.10.155  dtr_IVirtualMachine, slot 0
};

// src: PDB 1.10.155  GameVM singleton instance holder
struct GameVMHolder {
    unsigned char pad[0xb0];
    IVirtualMachine* pVM;
};

// src: PDB 1.10.155  GameScript::ResurrectFunctor
struct ResurrectFunctor {
    void* m_vftable;
    volatile long refCount;
    unsigned int uiStackID;
    BSPointerHandle hTargetActor;
    unsigned int pad;
    IVirtualMachine* pVM;

    bool __fastcall FUN_141387170(void* aStorage, unsigned int, bool* arDataValid);
};

// src: PDB 1.10.155  GameScript::`anonymous namespace'::ResurrectFunctor::LoadImpl
bool __fastcall ResurrectFunctor::FUN_141387170(void* aStorage, unsigned int, bool* arDataValid)
{
    unsigned int formID = 0;
    bool readOK = FUN_1413594c0(aStorage, &formID);

    if (readOK && formID != 0)
    {
        TESForm* form = FUN_140152c90(formID);
        bool isActor;
        if (form != nullptr && form->cFormType == 65)
        {
            isActor = true;
            BSPointerHandle handle;
            this->hTargetActor.iBits = FUN_140d89690(form, &handle)->iBits;
        }
        else
        {
            isActor = false;
        }
        *arDataValid = (*arDataValid && isActor);
    }

    IVirtualMachine* oldVM = this->pVM;
    IVirtualMachine* newVM = ((GameVMHolder*)DAT_1458d3308)->pVM;
    if (newVM != oldVM)
    {
        if (newVM != nullptr)
            _InterlockedIncrement(&newVM->refCount);
        this->pVM = newVM;
        if (oldVM != nullptr && _InterlockedDecrement(&oldVM->refCount) == 0)
            delete oldVM;
    }
    return readOK;
}
}   // namespace f4m_141387170

// @f4 0x141387250
namespace f4m_141387250 {
// Reports a failed perk addition, either through a formatted warning or through
// the script error channel.  src: string "Attempted to add invalid perk to the actor".

extern "C" {
extern void* DAT_1459d6fd0;
extern const char* DAT_14372fff8;
extern char DAT_142d8dce0;

void FUN_140da6200(void* actor, void* perk, int unused);
void FUN_1400431d0(char* buffer, size_t size, const char* format, const char* value);
void FUN_140ae1e90(char* buffer, int mode, bool first, bool second);
void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a140(void* object);
}

struct PerkName {
    void** vtable;
};

struct Perk {
    char reserved[0x20];
    PerkName name;
};

struct ErrorImpl {
    void* vtable;
    const char* text;
};

struct ErrorStorage {
    char reserved[0x10];
};

struct ErrorReporter {
    void** vtable;
};

void FUN_141387250(ErrorReporter* reporter, int code, void* actor, Perk* perk, bool warn)
{
    if (perk) {
        FUN_140da6200(actor, perk, 0);
        if (warn && actor == DAT_1459d6fd0) {
            void** vtable = perk->name.vtable;
            const char* format = DAT_14372fff8;
            char buffer[0x400];
            const char* value = ((const char* (*)(PerkName*))vtable[8])(&perk->name);
            FUN_1400431d0(buffer, sizeof(buffer), format, value);
            bool enabled = true;
            FUN_140ae1e90(buffer, 0, enabled, enabled);
        }
    } else {
        ErrorImpl error;
        FUN_14270a120(&error);
        error.vtable = &DAT_142d8dce0;
        error.text = "Attempted to add invalid perk to the actor";
        ErrorStorage storage;
        FUN_141b41ca0(&storage);
        void** vtable = reporter->vtable;
        ((void (*)(ErrorReporter*, ErrorImpl*, int, int))vtable[0x1e0 / 8])(reporter, &error, code, 2);
        FUN_141b41e60(&storage);
        FUN_14270a140(&error);
    }
}
}   // namespace f4m_141387250

// @f4 0x1413874a0
namespace f4m_1413874a0 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
};

extern uint32_t DAT_1438cce04;
extern void* DAT_145ac64f0;

void FUN_1400229c0(Object* object, const Source* source);
bool FUN_140d5c1d0(void* global, Object* object, void* context);

bool FUN_1413874a0(void* parent, void* category, const Source* source, void* context)
{
    Object object;
    if (source && (source->unknown028 & 0x3ff) == 0) {
        object.unknown000 = DAT_1438cce04;
    } else {
        FUN_1400229c0(&object, source);
    }
    FUN_140d5c1d0(DAT_145ac64f0, &object, context);
    return true;
}
}   // namespace f4m_1413874a0

// @f4 0x141387500
namespace f4m_141387500 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
};

extern uint32_t DAT_1438cce04;
extern void* DAT_145ac64f0;

void FUN_1400229c0(Object* object, const Source* source);
bool FUN_140d5c2a0(void* global, Object* object, void* context);

bool FUN_141387500(void* parent, void* category, const Source* source, void* context)
{
    Object object;
    if (source && (source->unknown028 & 0x3ff) == 0) {
        object.unknown000 = DAT_1438cce04;
    } else {
        FUN_1400229c0(&object, source);
    }
    FUN_140d5c2a0(DAT_145ac64f0, &object, context);
    return true;
}
}   // namespace f4m_141387500

// @f4 0x141387560
namespace f4m_141387560 {
struct EffectSetting;

// The magic-target part of an actor (at +0x110).
struct MagicTarget {
    bool FUN_140c6bd20(EffectSetting* effect);
};

struct Actor;

// A cached string handle (one pointer).
struct CachedString {
    const char* data;
};

// BSScript::Internal::CachedErrorMessageImpl<const char*>, built and torn down by hand.
struct CachedErrorMessage {
    const void* const* vtable;
    const char* text;
    CachedString message;
};

void FUN_14270a120(CachedErrorMessage* error);
void FUN_14270a140(CachedErrorMessage* error);
void FUN_141b41ca0(CachedString* text);
void FUN_141b41e60(CachedString* text);

extern const void* DAT_142d8dce0[];

enum ErrorSeverity {
    kSeverityInfo,
    kSeverityWarning,
    kSeverityError,
    kSeverityFatal
};

class VirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void PostError(const CachedErrorMessage* error, uint32_t stackId, ErrorSeverity severity);
};

// Papyrus Actor.HasMagicEffect: reports a script error when the effect is missing.
bool FUN_141387560(VirtualMachine* vm, uint32_t stackId, Actor* actor, EffectSetting* effect) {
    bool result = false;
    if (effect)
        result = reinterpret_cast<MagicTarget*>(reinterpret_cast<uint8_t*>(actor) + 0x110)->FUN_140c6bd20(effect);
    else {
        CachedErrorMessage error;
        FUN_14270a120(&error);
        error.vtable = DAT_142d8dce0;
        error.text = "HasMagicEffect called with invalid Magic Effect";
        FUN_141b41ca0(&error.message);
        vm->PostError(&error, stackId, kSeverityError);
        FUN_141b41e60(&error.message);
        FUN_14270a140(&error);
    }
    return result;
}
}   // namespace f4m_141387560

// @f4 0x141387be0
namespace f4m_141387be0 {
void FUN_140d7e890(void*, void*, void*);
void FUN_140d7eb20(void*, unsigned char);

void FUN_141387be0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d7e890(apArg3, apArg2, apArg3);
    FUN_140d7eb20(apArg3, 1);
}
}   // namespace f4m_141387be0

// @f4 0x141387c10
namespace f4m_141387c10 {
// Stand-in for the script VM; passed through to the error helper only.
struct VirtualMachine;
struct Actor;
struct BGSKeyword;

uint16_t FUN_140568ff0(BGSKeyword* keyword, uint32_t formType);
bool FUN_140ca5d20(Actor* object, BGSKeyword* keyword);
void FUN_141359110(BGSKeyword* keyword, const char* message, VirtualMachine* virtualMachine, uint32_t stackId, int32_t severity);

// Papyrus native: changes the actor's animation archetype to the given keyword's archetype. A keyword that is not a
// valid archetype is reported to the script VM and the call returns false.
bool FUN_141387c10(VirtualMachine* virtualMachine, uint32_t stackId, Actor* object, BGSKeyword* keyword)
{
    if (keyword != 0) {
        if (FUN_140568ff0(keyword, 7) == 0xffff) {
            FUN_141359110(keyword, "Is not a valid anim archetype", virtualMachine, stackId, 2);
            return false;
        }
    }
    return FUN_140ca5d20(object, keyword);
}
}   // namespace f4m_141387c10

// @f4 0x141387ca0
namespace f4m_141387ca0 {
struct Object_141387ca0;
struct Target_141387ca0;
struct Arg_141387ca0;

uint16_t FUN_140568ff0(Arg_141387ca0* arg, int type);
void FUN_141359110(Arg_141387ca0* arg, const char* message, Object_141387ca0* script, uint32_t stackId, uint32_t severity);
bool FUN_140ca5ed0(Target_141387ca0* target, Arg_141387ca0* arg);

bool FUN_141387ca0(Object_141387ca0* script, uint32_t stackId, Target_141387ca0* target, Arg_141387ca0* arg)
{
    if (arg != 0)
    {
        if (FUN_140568ff0(arg, 0xd) == 0xffff)
        {
            FUN_141359110(arg, "Is not a valid anim flavor", script, stackId, 2);
            return false;
        }
    }
    return FUN_140ca5ed0(target, arg);
}
}   // namespace f4m_141387ca0

// @f4 0x141387d30
namespace f4m_141387d30 {
struct BGSHeadPart;
struct TESNPC;
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142d8dce0[];
void* FUN_1405b5560(void*, void*, bool);
void* FUN_1405b9b30(void*, void*);
void* FUN_140d8a1f0(void*, bool, uint32_t, bool, uint32_t);
void* FUN_140da4320(void*);
void* FUN_140e74920(void*, int);
void* FUN_141b41ca0(void*);
void* FUN_141b41e60(void*);
void* FUN_14270a120(void*);
void* FUN_14270a140(void*);

void FUN_141387d30(Object* apVM, int auiStackID, Actor* apSelf, BGSHeadPart* arg1, bool arg2, bool arg3)
{
    StackObj30 errorMsg;
    unsigned char errorText[16];
    if (arg1 != 0)
    {
        TESNPC* npc = (TESNPC*)FUN_140da4320(apSelf);
        if (arg2)
            FUN_1405b5560(npc, arg1, arg3);
        else
            FUN_1405b9b30(npc, arg1);

        AIProcess* process = apSelf->pCurrentProcess;
        if (process != 0)
            FUN_140e74920(process, 4);

        FUN_140d8a1f0(apSelf, 0, 0, 1, 0);
    }
    else
    {
        FUN_14270a120(&errorMsg);
        errorMsg.m0 = DAT_142d8dce0;
        errorMsg.m8 = "Cannot ChangeHeadPart with a None item";
        FUN_141b41ca0(errorText);
        apVM->vf60(&errorMsg, auiStackID, 2);
        FUN_141b41e60(errorText);
        FUN_14270a140(&errorMsg);
    }
}
}   // namespace f4m_141387d30

// @f4 0x141387e30
namespace f4m_141387e30 {
uint64_t FUN_140e447f0(uint64_t);
uint64_t FUN_140e447d0(uint64_t, uint32_t);
uint64_t FUN_140d7f980(uint64_t, uint32_t, uint32_t);
uint64_t FUN_140f094e0(uint64_t, uint64_t, uint8_t);

extern uint64_t DAT_1458cee98;

void FUN_141387e30(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3 + 0x300);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = FUN_140e447f0(value1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return;
    }
    FUN_140e447d0(value1, 0);
    FUN_140d7f980(arg3, 0, 0);
    const uint64_t value5 = DAT_1458cee98;
    FUN_140f094e0(value5, arg3, 1);
    return;
}
}   // namespace f4m_141387e30

// @f4 0x141387e90
namespace f4m_141387e90 {
struct Arg2;

struct Arg2
{
	char pad00[0x300];
	unsigned __int64 u300;
};

extern char DAT_142d93ff0[];
unsigned __int64 FUN_140e703c0(unsigned __int64, Arg2*);
void FUN_140db94f0(Arg2*);
void FUN_141359110(Arg2*, void*, unsigned __int64, unsigned int, unsigned int);

void FUN_141387e90(unsigned __int64 auiArg0, unsigned int auiArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apArg2->u300;
	if (v0)
	{
	unsigned __int64 r0 = FUN_140e703c0(v0, apArg2);
	if (r0)
	{
	FUN_140db94f0(apArg2);
	return;
	}
	}
	FUN_141359110(apArg2, DAT_142d93ff0, auiArg0, (unsigned int)auiArg1, 2);
}
}   // namespace f4m_141387e90

// @f4 0x141387f10
namespace f4m_141387f10 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140db5fd0(void*, void*, void*);

void FUN_141387f10(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140db5fd0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141387f10

// @f4 0x141387f20
namespace f4m_141387f20 {
struct Obj {
    uint8_t unknown0[0x100];
    void* f100;
    uint8_t unknown108[0x1f8];
    void* f300;
};
extern int DAT_1438cce04;
void FUN_14008a960(void* a, int* v);
void FUN_140e45500(void* a, Obj* b);
void FUN_140dafed0(Obj* a);
void FUN_140e46320(void* a, int* v);
// Processes the object's secondary target under the global mode value.
void FUN_141387f20(void* a, void* b, Obj* c)
{
    int v = DAT_1438cce04;
    FUN_14008a960(c->f100, &v);
    if (c->f300) {
        FUN_140e45500(c->f300, c);
        FUN_140dafed0(c);
        v = DAT_1438cce04;
        FUN_140e46320(c->f300, &v);
    }
}
}   // namespace f4m_141387f20

// @f4 0x141387f90
namespace f4m_141387f90 {
extern "C" bool FUN_141b42120(const char* apString, const BSFixedString& arString);

class Actor;
class BGSBodyPart;

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    kLimb_Count = 26
};

enum CAUSE_OF_DEATH
{
    kCause_None = -1
};
}

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

struct BGSObjectInstance
{
    void* pObject;
    void* pInstanceData;
};

class HitData
{
public:
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, float afDamage);

    unsigned int& Flags() { return *(unsigned int*)((char*)this + 0xc4); }
    int& Limb() { return *(int*)((char*)this + 0xd0); }
    const BGSObjectInstance& Weapon() const { return *(const BGSObjectInstance*)((const char*)this + 0x58); }

    char cData[0xe0];
};

class Actor
{
public:
    void* GetCurrentProcess() const { return *(void* const*)((const char*)this + 0x300); }
};

extern "C" BGSBodyPartData* FUN_140d6fdc0(const Actor* apActor);
extern "C" BGSBodyPart* FUN_14055f600(const BGSBodyPartData* apData, BGSBodyPartDefs::LIMB_ENUM aeLimb);
extern "C" void FUN_140d9da90(Actor* apActor, const HitData& arHitData, const BGSObjectInstance& arWeapon, BGSBodyPartDefs::CAUSE_OF_DEATH aeCause, bool abExplode, bool abForce, bool abBlood);

class TESForm;

extern const char* DAT_1437118c0[];
extern const char* DAT_143711990;
extern "C" void FUN_140fbde20(HitData* aData);
extern "C" void FUN_140fbdef0(HitData* aData);
extern "C" void FUN_140fbed90(HitData* aData, Actor* apAggressor, Actor* apTarget, float afDamage);

extern "C" int FUN_1400431d0(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace BSScript
{
class IVirtualMachine;

namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
}
}

namespace GameScript
{
extern "C" void FUN_141359110(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x141387f90
void mem_Actor_Dismember(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, const BSFixedString& arg1, bool arg2, bool arg3, bool arg4)
{
    if (apSelf->GetCurrentProcess())
    {
        int iLimb;
        for (iLimb = 0; iLimb < BGSBodyPartDefs::kLimb_Count; ++iLimb)
        {
            if (FUN_141b42120(DAT_1437118c0[iLimb], arg1))
            {
                BGSBodyPartData* pBodyParts = FUN_140d6fdc0(apSelf);
                if (pBodyParts && FUN_14055f600(pBodyParts, (BGSBodyPartDefs::LIMB_ENUM)iLimb))
                {
                    HitData hitData;
                    FUN_140fbde20(&hitData);
                    FUN_140fbed90(&hitData, 0, 0, 0.0f);
                    hitData.Flags() |= 0x20;
                    hitData.Limb() = iLimb;
                    if (arg2)
                        hitData.Flags() |= 0x80;
                    else if (arg3)
                        hitData.Flags() |= 0x40;
                    FUN_140d9da90(apSelf, hitData, hitData.Weapon(), BGSBodyPartDefs::kCause_None, arg4, arg3, arg2);
                    FUN_140fbdef0(&hitData);
                }
                break;
            }
        }
        if (iLimb == BGSBodyPartDefs::kLimb_Count)
        {
            char smessageBuffer[256];
            FUN_1400431d0(smessageBuffer, sizeof(smessageBuffer), "Cannot find limb '%s' to be dismembered.", arg1.QString());
            FUN_141359110(reinterpret_cast<TESForm*>(apSelf), smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
        }
    }
    else
    {
        FUN_141359110(reinterpret_cast<TESForm*>(apSelf), "Cannot dismember a disabled actor.", apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
    }
}
}
}   // namespace f4m_141387f90
