// src/f4staging/f4blk_1413c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "NiPointer.h"

// @f4 0x1413c10a0
namespace f4m_1413c10a0 {
extern unsigned __int64 DAT_1458cf080;
unsigned __int64 FUN_141b41fe0(unsigned __int64);
unsigned __int64 FUN_140115390(unsigned __int64, unsigned __int64);
unsigned char FUN_140130540(unsigned __int64);
void FUN_140131fa0(unsigned __int64, void*);
unsigned int FUN_140152c90(unsigned int);

unsigned int FUN_1413c10a0(void*, void*, void*, unsigned int auiArg3, unsigned __int64 auiArg4)
{
	unsigned __int64 r0 = FUN_141b41fe0(auiArg4);
	unsigned __int64 r1 = FUN_140115390(DAT_1458cf080, r0);
	if (r1)
	{
	unsigned char r2 = FUN_140130540(r1);
	if ((unsigned char)r2)
	{
	FUN_140131fa0(r1, &auiArg3);
	unsigned int r4 = FUN_140152c90(auiArg3);
	return (unsigned int)r4;
	}
	}
	return 0;
}
}   // namespace f4m_1413c10a0

// @f4 0x1413c1110
namespace f4m_1413c1110 {
namespace BSScript {
class IVirtualMachine;
}

const char* FUN_141b41fe0(const BSFixedString* self);
void FUN_1413c6fc0(const char* name, int kind, const char* typeName, BSScript::IVirtualMachine* apVM,
                   unsigned int auiStackID, float* out);

// src: PC_PDB_2019 0x1413c1110
float FUN_1413c1110(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
{
    float fretVal = 0.0f;
    FUN_1413c6fc0(FUN_141b41fe0(&arg1), 5, "float", apVM, auiStackID, &fretVal);
    return fretVal;
}
}   // namespace f4m_1413c1110

// @f4 0x1413c1170
namespace f4m_1413c1170 {
namespace BSScript {
class IVirtualMachine;
}

extern void* FUN_141b41fe0(BSFixedString const& s);
extern int FUN_1413c6e60(void* name, int type, void* dflt, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, int* outVal);
extern char DAT_142c4c124;

// src: PC_PDB_2019 0x1413c1170
int st_Game_GetGameSettingInt(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, BSFixedString const& arg1)
{
    int iretVal = 0;
    FUN_1413c6e60(FUN_141b41fe0(arg1), 3, &DAT_142c4c124, apVM, auiStackID, &iretVal);
    return iretVal;
}
}   // namespace f4m_1413c1170

// @f4 0x1413c11d0
namespace f4m_1413c11d0 {
struct VirtualMachine;

struct BSFixedString {
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& rhs);
    const char* data;
};

const char* FUN_141b41fe0(BSFixedString* text);
void FUN_1413c7120(const char* text, int32_t typeCode, const char* typeName, VirtualMachine* virtualMachine, uint32_t stackId, const char** value);

// Papyrus global native: returns the value of the named game setting as a string, or an empty string.
BSFixedString FUN_1413c11d0(VirtualMachine* virtualMachine, uint32_t stackId, void* staticTag, BSFixedString* asGameSetting)
{
    const char* value = "";
    FUN_1413c7120(FUN_141b41fe0(asGameSetting), 6, "string", virtualMachine, stackId, &value);
    return BSFixedString(value);
}
}   // namespace f4m_1413c11d0

// @f4 0x1413c1250
namespace f4m_1413c1250 {
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* DAT_145aa4388;

void* FUN_1413c1250()
{
    return DAT_145aa4388;
}
}   // namespace f4m_1413c1250

// @f4 0x1413c14e0
namespace f4m_1413c14e0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

struct RefCounterBase {
    virtual void Slot00() {}
    virtual void Destroy() {}
    uint32_t refCount;
};

struct ReferencedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounterBase counter;
};

struct SmartPtr {
    ReferencedObject* object;
    SmartPtr() : object(nullptr) {}
};

struct PlayerCharacterStandIn {
    char field_0000[0xb5c];
    uint32_t grabbedRefHandle;
};

extern PlayerCharacterStandIn* __restrict DAT_145aa4388;

bool FUN_14000ac90(const uint32_t* handle, SmartPtr& target);

struct VirtualMachine;

// Papyrus native: returns the reference the player is holding, with its count restored.
ReferencedObject* FUN_1413c14e0(VirtualMachine* virtualMachine, unsigned int stackId, void* self)
{
    unsigned int handle = DAT_145aa4388->grabbedRefHandle;
    SmartPtr target;
    FUN_14000ac90(&handle, target);
    if (nullptr != target.object) {
        RefCounterBase* counter;
        counter = &target.object->counter;
        uint32_t newRefCount = static_cast<uint64_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&counter->refCount), -1)) - 1;
        if ((newRefCount & 0x3ff) == 0) {
            counter->Destroy();
        }
    }
    return target.object;
}
}   // namespace f4m_1413c14e0

// @f4 0x1413c1550
namespace f4m_1413c1550 {
struct Actor;
struct PlayerCharacter;

// The 32-bit handle bits returned by the mount query.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// Smart pointer wrapper: the resolved object pointer is the first field.  // src: reasoned
struct LastRiddenMountPtr
{
    Actor* spObject;
};

// Refcounted subobject embedded in Actor; slot 1 releases it.  // src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

extern "C" {
extern PlayerCharacter* DAT_145aa4388;  // the player  // src: PDB 1.10.155
void FUN_140023870(ActorHandle* handle, LastRiddenMountPtr* result);  // GetSmartPointer
}

// PlayerCharacter vtable: the mount query sits at slot 285 (0x8e8).  // src: reasoned
struct PlayerCharacter
{
    virtual void vtblSlot000() = 0;
    virtual void vtblSlot001() = 0;
    virtual void vtblSlot002() = 0;
    virtual void vtblSlot003() = 0;
    virtual void vtblSlot004() = 0;
    virtual void vtblSlot005() = 0;
    virtual void vtblSlot006() = 0;
    virtual void vtblSlot007() = 0;
    virtual void vtblSlot008() = 0;
    virtual void vtblSlot009() = 0;
    virtual void vtblSlot010() = 0;
    virtual void vtblSlot011() = 0;
    virtual void vtblSlot012() = 0;
    virtual void vtblSlot013() = 0;
    virtual void vtblSlot014() = 0;
    virtual void vtblSlot015() = 0;
    virtual void vtblSlot016() = 0;
    virtual void vtblSlot017() = 0;
    virtual void vtblSlot018() = 0;
    virtual void vtblSlot019() = 0;
    virtual void vtblSlot020() = 0;
    virtual void vtblSlot021() = 0;
    virtual void vtblSlot022() = 0;
    virtual void vtblSlot023() = 0;
    virtual void vtblSlot024() = 0;
    virtual void vtblSlot025() = 0;
    virtual void vtblSlot026() = 0;
    virtual void vtblSlot027() = 0;
    virtual void vtblSlot028() = 0;
    virtual void vtblSlot029() = 0;
    virtual void vtblSlot030() = 0;
    virtual void vtblSlot031() = 0;
    virtual void vtblSlot032() = 0;
    virtual void vtblSlot033() = 0;
    virtual void vtblSlot034() = 0;
    virtual void vtblSlot035() = 0;
    virtual void vtblSlot036() = 0;
    virtual void vtblSlot037() = 0;
    virtual void vtblSlot038() = 0;
    virtual void vtblSlot039() = 0;
    virtual void vtblSlot040() = 0;
    virtual void vtblSlot041() = 0;
    virtual void vtblSlot042() = 0;
    virtual void vtblSlot043() = 0;
    virtual void vtblSlot044() = 0;
    virtual void vtblSlot045() = 0;
    virtual void vtblSlot046() = 0;
    virtual void vtblSlot047() = 0;
    virtual void vtblSlot048() = 0;
    virtual void vtblSlot049() = 0;
    virtual void vtblSlot050() = 0;
    virtual void vtblSlot051() = 0;
    virtual void vtblSlot052() = 0;
    virtual void vtblSlot053() = 0;
    virtual void vtblSlot054() = 0;
    virtual void vtblSlot055() = 0;
    virtual void vtblSlot056() = 0;
    virtual void vtblSlot057() = 0;
    virtual void vtblSlot058() = 0;
    virtual void vtblSlot059() = 0;
    virtual void vtblSlot060() = 0;
    virtual void vtblSlot061() = 0;
    virtual void vtblSlot062() = 0;
    virtual void vtblSlot063() = 0;
    virtual void vtblSlot064() = 0;
    virtual void vtblSlot065() = 0;
    virtual void vtblSlot066() = 0;
    virtual void vtblSlot067() = 0;
    virtual void vtblSlot068() = 0;
    virtual void vtblSlot069() = 0;
    virtual void vtblSlot070() = 0;
    virtual void vtblSlot071() = 0;
    virtual void vtblSlot072() = 0;
    virtual void vtblSlot073() = 0;
    virtual void vtblSlot074() = 0;
    virtual void vtblSlot075() = 0;
    virtual void vtblSlot076() = 0;
    virtual void vtblSlot077() = 0;
    virtual void vtblSlot078() = 0;
    virtual void vtblSlot079() = 0;
    virtual void vtblSlot080() = 0;
    virtual void vtblSlot081() = 0;
    virtual void vtblSlot082() = 0;
    virtual void vtblSlot083() = 0;
    virtual void vtblSlot084() = 0;
    virtual void vtblSlot085() = 0;
    virtual void vtblSlot086() = 0;
    virtual void vtblSlot087() = 0;
    virtual void vtblSlot088() = 0;
    virtual void vtblSlot089() = 0;
    virtual void vtblSlot090() = 0;
    virtual void vtblSlot091() = 0;
    virtual void vtblSlot092() = 0;
    virtual void vtblSlot093() = 0;
    virtual void vtblSlot094() = 0;
    virtual void vtblSlot095() = 0;
    virtual void vtblSlot096() = 0;
    virtual void vtblSlot097() = 0;
    virtual void vtblSlot098() = 0;
    virtual void vtblSlot099() = 0;
    virtual void vtblSlot100() = 0;
    virtual void vtblSlot101() = 0;
    virtual void vtblSlot102() = 0;
    virtual void vtblSlot103() = 0;
    virtual void vtblSlot104() = 0;
    virtual void vtblSlot105() = 0;
    virtual void vtblSlot106() = 0;
    virtual void vtblSlot107() = 0;
    virtual void vtblSlot108() = 0;
    virtual void vtblSlot109() = 0;
    virtual void vtblSlot110() = 0;
    virtual void vtblSlot111() = 0;
    virtual void vtblSlot112() = 0;
    virtual void vtblSlot113() = 0;
    virtual void vtblSlot114() = 0;
    virtual void vtblSlot115() = 0;
    virtual void vtblSlot116() = 0;
    virtual void vtblSlot117() = 0;
    virtual void vtblSlot118() = 0;
    virtual void vtblSlot119() = 0;
    virtual void vtblSlot120() = 0;
    virtual void vtblSlot121() = 0;
    virtual void vtblSlot122() = 0;
    virtual void vtblSlot123() = 0;
    virtual void vtblSlot124() = 0;
    virtual void vtblSlot125() = 0;
    virtual void vtblSlot126() = 0;
    virtual void vtblSlot127() = 0;
    virtual void vtblSlot128() = 0;
    virtual void vtblSlot129() = 0;
    virtual void vtblSlot130() = 0;
    virtual void vtblSlot131() = 0;
    virtual void vtblSlot132() = 0;
    virtual void vtblSlot133() = 0;
    virtual void vtblSlot134() = 0;
    virtual void vtblSlot135() = 0;
    virtual void vtblSlot136() = 0;
    virtual void vtblSlot137() = 0;
    virtual void vtblSlot138() = 0;
    virtual void vtblSlot139() = 0;
    virtual void vtblSlot140() = 0;
    virtual void vtblSlot141() = 0;
    virtual void vtblSlot142() = 0;
    virtual void vtblSlot143() = 0;
    virtual void vtblSlot144() = 0;
    virtual void vtblSlot145() = 0;
    virtual void vtblSlot146() = 0;
    virtual void vtblSlot147() = 0;
    virtual void vtblSlot148() = 0;
    virtual void vtblSlot149() = 0;
    virtual void vtblSlot150() = 0;
    virtual void vtblSlot151() = 0;
    virtual void vtblSlot152() = 0;
    virtual void vtblSlot153() = 0;
    virtual void vtblSlot154() = 0;
    virtual void vtblSlot155() = 0;
    virtual void vtblSlot156() = 0;
    virtual void vtblSlot157() = 0;
    virtual void vtblSlot158() = 0;
    virtual void vtblSlot159() = 0;
    virtual void vtblSlot160() = 0;
    virtual void vtblSlot161() = 0;
    virtual void vtblSlot162() = 0;
    virtual void vtblSlot163() = 0;
    virtual void vtblSlot164() = 0;
    virtual void vtblSlot165() = 0;
    virtual void vtblSlot166() = 0;
    virtual void vtblSlot167() = 0;
    virtual void vtblSlot168() = 0;
    virtual void vtblSlot169() = 0;
    virtual void vtblSlot170() = 0;
    virtual void vtblSlot171() = 0;
    virtual void vtblSlot172() = 0;
    virtual void vtblSlot173() = 0;
    virtual void vtblSlot174() = 0;
    virtual void vtblSlot175() = 0;
    virtual void vtblSlot176() = 0;
    virtual void vtblSlot177() = 0;
    virtual void vtblSlot178() = 0;
    virtual void vtblSlot179() = 0;
    virtual void vtblSlot180() = 0;
    virtual void vtblSlot181() = 0;
    virtual void vtblSlot182() = 0;
    virtual void vtblSlot183() = 0;
    virtual void vtblSlot184() = 0;
    virtual void vtblSlot185() = 0;
    virtual void vtblSlot186() = 0;
    virtual void vtblSlot187() = 0;
    virtual void vtblSlot188() = 0;
    virtual void vtblSlot189() = 0;
    virtual void vtblSlot190() = 0;
    virtual void vtblSlot191() = 0;
    virtual void vtblSlot192() = 0;
    virtual void vtblSlot193() = 0;
    virtual void vtblSlot194() = 0;
    virtual void vtblSlot195() = 0;
    virtual void vtblSlot196() = 0;
    virtual void vtblSlot197() = 0;
    virtual void vtblSlot198() = 0;
    virtual void vtblSlot199() = 0;
    virtual void vtblSlot200() = 0;
    virtual void vtblSlot201() = 0;
    virtual void vtblSlot202() = 0;
    virtual void vtblSlot203() = 0;
    virtual void vtblSlot204() = 0;
    virtual void vtblSlot205() = 0;
    virtual void vtblSlot206() = 0;
    virtual void vtblSlot207() = 0;
    virtual void vtblSlot208() = 0;
    virtual void vtblSlot209() = 0;
    virtual void vtblSlot210() = 0;
    virtual void vtblSlot211() = 0;
    virtual void vtblSlot212() = 0;
    virtual void vtblSlot213() = 0;
    virtual void vtblSlot214() = 0;
    virtual void vtblSlot215() = 0;
    virtual void vtblSlot216() = 0;
    virtual void vtblSlot217() = 0;
    virtual void vtblSlot218() = 0;
    virtual void vtblSlot219() = 0;
    virtual void vtblSlot220() = 0;
    virtual void vtblSlot221() = 0;
    virtual void vtblSlot222() = 0;
    virtual void vtblSlot223() = 0;
    virtual void vtblSlot224() = 0;
    virtual void vtblSlot225() = 0;
    virtual void vtblSlot226() = 0;
    virtual void vtblSlot227() = 0;
    virtual void vtblSlot228() = 0;
    virtual void vtblSlot229() = 0;
    virtual void vtblSlot230() = 0;
    virtual void vtblSlot231() = 0;
    virtual void vtblSlot232() = 0;
    virtual void vtblSlot233() = 0;
    virtual void vtblSlot234() = 0;
    virtual void vtblSlot235() = 0;
    virtual void vtblSlot236() = 0;
    virtual void vtblSlot237() = 0;
    virtual void vtblSlot238() = 0;
    virtual void vtblSlot239() = 0;
    virtual void vtblSlot240() = 0;
    virtual void vtblSlot241() = 0;
    virtual void vtblSlot242() = 0;
    virtual void vtblSlot243() = 0;
    virtual void vtblSlot244() = 0;
    virtual void vtblSlot245() = 0;
    virtual void vtblSlot246() = 0;
    virtual void vtblSlot247() = 0;
    virtual void vtblSlot248() = 0;
    virtual void vtblSlot249() = 0;
    virtual void vtblSlot250() = 0;
    virtual void vtblSlot251() = 0;
    virtual void vtblSlot252() = 0;
    virtual void vtblSlot253() = 0;
    virtual void vtblSlot254() = 0;
    virtual void vtblSlot255() = 0;
    virtual void vtblSlot256() = 0;
    virtual void vtblSlot257() = 0;
    virtual void vtblSlot258() = 0;
    virtual void vtblSlot259() = 0;
    virtual void vtblSlot260() = 0;
    virtual void vtblSlot261() = 0;
    virtual void vtblSlot262() = 0;
    virtual void vtblSlot263() = 0;
    virtual void vtblSlot264() = 0;
    virtual void vtblSlot265() = 0;
    virtual void vtblSlot266() = 0;
    virtual void vtblSlot267() = 0;
    virtual void vtblSlot268() = 0;
    virtual void vtblSlot269() = 0;
    virtual void vtblSlot270() = 0;
    virtual void vtblSlot271() = 0;
    virtual void vtblSlot272() = 0;
    virtual void vtblSlot273() = 0;
    virtual void vtblSlot274() = 0;
    virtual void vtblSlot275() = 0;
    virtual void vtblSlot276() = 0;
    virtual void vtblSlot277() = 0;
    virtual void vtblSlot278() = 0;
    virtual void vtblSlot279() = 0;
    virtual void vtblSlot280() = 0;
    virtual void vtblSlot281() = 0;
    virtual void vtblSlot282() = 0;
    virtual void vtblSlot283() = 0;
    virtual void vtblSlot284() = 0;
    virtual ActorHandle* QLastRiddenMount(char& aOut, void* aFormal) = 0;  // src: PDB 1.10.155
};

Actor* FUN_1413c1550(void* apVM, unsigned int auiStackID, void* aFormal)
{
    char mountQueryResult;
    ActorHandle* handle = DAT_145aa4388->QLastRiddenMount(mountQueryResult, aFormal);

    LastRiddenMountPtr spmount;
    spmount.spObject = nullptr;
    FUN_140023870(handle, &spmount);

    Actor* result = spmount.spObject;
    if (result != nullptr)
    {
        RefCountedObject* ref = &result->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
        result = spmount.spObject;
    }
    return result;
}
}   // namespace f4m_1413c1550

// @f4 0x1413c15c0
namespace f4m_1413c15c0 {
extern int64_t DAT_145aa4388;
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

float FUN_1413c15c0(void)
{
    int64_t v1;
    uint64_t UVar2;
    float v3;

    v1 = DAT_145aa4388;
    if ((*(uint8_t *)(DAT_145aa4388 + 0xe02) & 0x20) == 0) {
        UVar2 = GetTickCount64();
        *(int64_t *)(v1 + 0xc10) = *(int64_t *)(v1 + 0xc10) + (UVar2 - *(int64_t *)(v1 + 0xc08));
        if ((*(uint8_t *)(v1 + 0xe02) & 0x20) == 0) {
            UVar2 = GetTickCount64();
            *(uint64_t *)(v1 + 0xc08) = UVar2;
        }
    }
    v3 = (float)*(int64_t *)(v1 + 0xc10);
    if (*(int64_t *)(v1 + 0xc10) < 0) {
        v3 = v3 + 1.8446744e+19f;
    }
    return v3 * 0.001f * 0.016666668f * 0.016666668f;
}
}   // namespace f4m_1413c15c0

// @f4 0x1413c1640
namespace f4m_1413c1640 {
float FUN_140664b30(int index);

int64_t FUN_1413c1640(int32_t unk0, int32_t unk1, int32_t unk2, int32_t index)
{
    if (index != 0)
        return (int64_t)FUN_140664b30(index);
    return 0;
}
}   // namespace f4m_1413c1640

// @f4 0x1413c1670
namespace f4m_1413c1670 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct ActorValueForm {
    unsigned char field_00[0x170];
    int formType;
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);
void FUN_141359110(ActorValueForm* form, const char* message, VirtualMachine* vm, unsigned int stackId, int severity);
void FUN_140ea18a0(void* player, ActorValueForm* skill, int count);
extern void* DAT_145aa4388;
extern char DAT_142d8dce0;

// Papyrus native: increments a skill on the player by aiCount.
void FUN_1413c1670(VirtualMachine* vm, unsigned int stackId, void* unused, ActorValueForm* skill, int aiCount)
{
    if (skill == 0) {
        CachedErrorMessageImpl errorMessage;
        FUN_14270a120(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = "Cannot increment a None skill";
        FUN_141b41ca0(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        FUN_141b41e60(&errorMessage.name);
        FUN_14270a140(&errorMessage);
        return;
    }
    if (skill->formType != 2) {
        return FUN_141359110(skill, "is not a skill", vm, stackId, 2);
    }
    return FUN_140ea18a0(DAT_145aa4388, skill, aiCount);
}
}   // namespace f4m_1413c1670

// @f4 0x1413c1750
namespace f4m_1413c1750 {
// src: PC_PDB_2019 0x1413c1750

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* a_string) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();
    bool operator==(const BSFixedString& a_rhs) const { return data == a_rhs.data; }

    void* data;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

}  // namespace Internal

namespace ErrorLogger {
enum Severity {
    kInfo,
    kWarning,
    kError,
    kFatal
};
}  // namespace ErrorLogger

class IVirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void ReportError(const ICachedErrorMessage& message, unsigned int stackId, ErrorLogger::Severity severity);
};

}  // namespace BSScript

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

namespace MiscStatManager {
bool QueryStat(const BSFixedString& a_name, int& a_value);
int ModVal(const BSFixedString& a_name, int a_amount, bool a_flag);
}

namespace GameScript {
namespace {
void st_Game_IncrementStat(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1, int arg2) throw()
{
    bool denied = arg1 == BSFixedString("Game Difficulty") || arg1 == BSFixedString("Survival Denied");
    if (denied) {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Nope.");
        apVM->ReportError(error, auiStackID, BSScript::ErrorLogger::kError);
    }
    int iunused;
    if (!MiscStatManager::QueryStat(arg1, iunused)) {
        char smessageBuffer[256];
        FormatTextBuffer(smessageBuffer, 0x100, "Misc stat \"%s\" is not a stat.", arg1.QString());
        BSScript::Internal::CachedErrorMessageImpl<char*> error(smessageBuffer);
        apVM->ReportError(error, auiStackID, BSScript::ErrorLogger::kError);
    } else {
        MiscStatManager::ModVal(arg1, arg2, true);
    }
}
}
}
}   // namespace f4m_1413c1750

// @f4 0x1413c1900
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1900 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1900()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(2);
}
}   // namespace f4m_1413c1900
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1920
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1920 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1920()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(0x10);
}
}   // namespace f4m_1413c1920
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1940
namespace f4m_1413c1940 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* DAT_1459da218;
void FUN_140f42a90(void*);

void FUN_1413c1940()
{
    FUN_140f42a90(DAT_1459da218);
}
}   // namespace f4m_1413c1940

// @f4 0x1413c1960
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1960 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1960()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(4);
}
}   // namespace f4m_1413c1960
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1980
namespace f4m_1413c1980 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

bool FUN_140e9c730(char*, uint32_t, void*);
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_1413c1980(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        uint32_t f8;
    };
    Local20 out1;
    char* value1 = DAT_145aa4388;
    uint32_t value2 = arg1 | 0xffffffff;
    out1.f0 = 0;
    out1.f8 = 0;
    bool result3 = FUN_140e9c730(value1, value2, &out1);
    char* value4 = out1.f0;
    if (value4 != 0) {
        int value5 = DAT_1438cce00;
        if (value5 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value4, false);
    }
    return result3;
}
}   // namespace f4m_1413c1980

// @f4 0x1413c1a00
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a00 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1a00()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(0x20);
}
}   // namespace f4m_1413c1a00
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a20
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a20 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1a20()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(0x40);
}
}   // namespace f4m_1413c1a20
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a40
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a40 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1a40()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(1);
}
}   // namespace f4m_1413c1a40
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a60
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a60 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1a60()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(0x400);
}
}   // namespace f4m_1413c1a60
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a80
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a80 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1a80()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(2);
}
}   // namespace f4m_1413c1a80
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1aa0
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1aa0 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1aa0()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(0x100);
}
}   // namespace f4m_1413c1aa0
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1ac0
namespace f4m_1413c1ac0 {
extern void* DAT_1458d0780;

uint8_t FUN_141b20ce0(void*, uint32_t);

bool FUN_1413c1ac0()
{
    if (FUN_141b20ce0(DAT_1458d0780, 1) != 0) {
        if (FUN_141b20ce0(DAT_1458d0780, 1024) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413c1ac0

// @f4 0x1413c1b10
namespace f4m_1413c1b10 {
extern void* DAT_1458cf080;

void* FUN_140115390(void*, void*);
uint8_t FUN_140130540(void*);
void* FUN_141b41fe0(void*);

bool FUN_1413c1b10(void*, void*, void*, void* object)
{
    void* result = FUN_140115390(DAT_1458cf080, FUN_141b41fe0(object));
    if (result != 0) {
        if (FUN_140130540(result) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413c1b10

// @f4 0x1413c1b50
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1b50 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool FUN_1413c1b50()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(0x80);
}
}   // namespace f4m_1413c1b50
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1b70
namespace f4m_1413c1b70 {
void FUN_140d5e480(void*, unsigned, unsigned);
extern void* DAT_145ac64f0;

void FUN_1413c1b70(void*, void*, void*, unsigned value)
{
    FUN_140d5e480(DAT_145ac64f0, value, 0);
}
}   // namespace f4m_1413c1b70

// @f4 0x1413c1c80
namespace f4m_1413c1c80 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageBufferImpl : CachedErrorMessageBase {
    char* message;
    BSFixedString name;
};

extern char DAT_142d8dfc8;

bool FUN_1401e1440(const BSFixedString* name, int* value);
const char* FUN_141b41fe0(const BSFixedString* name);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);

// Papyrus global native: returns the value of a named misc stat; an unknown name reports an error and returns 0.
int FUN_1413c1c80(VirtualMachine* vm, unsigned int stackId, void*, const BSFixedString* statName)
{
    int value;
    if (!FUN_1401e1440(statName, &value)) {
        char buffer[0x100];
        FormatTextBuffer(buffer, sizeof(buffer), "Misc stat \"%s\" is not a stat.", FUN_141b41fe0(statName));
        CachedErrorMessageBufferImpl errorMessage;
        FUN_14270a120(&errorMessage);
        errorMessage.vtable = &DAT_142d8dfc8;
        errorMessage.message = buffer;
        FUN_141b41ca0(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        FUN_141b41e60(&errorMessage.name);
        FUN_14270a140(&errorMessage);
        return 0;
    }
    return value;
}
}   // namespace f4m_1413c1c80

// @f4 0x1413c1d50
namespace f4m_1413c1d50 {
struct Result1;

struct Result1
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d9d068[];
void FUN_141b0f450(void*, void*);
void FUN_1412b96c0(unsigned char, float, Result1*, float);

void FUN_1413c1d50()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = DAT_142d9d068;
	}
	FUN_1412b96c0(1, 1.0f, r1, 0.0f);
}
}   // namespace f4m_1413c1d50

// @f4 0x1413c1dc0
#pragma push_macro("F4_QUEUE_MANAGER_DECL")
namespace f4m_1413c1dc0 {
#ifndef F4_QUEUE_MANAGER_DECL
#define F4_QUEUE_MANAGER_DECL
class Manager140cf1220 { public: void QueueTask(unsigned); };
#endif
extern void* DAT_145a735c8;

void FUN_1413c1dc0()
{
    static_cast<Manager140cf1220*>(DAT_145a735c8)->QueueTask(1);
}
}   // namespace f4m_1413c1dc0
#pragma pop_macro("F4_QUEUE_MANAGER_DECL")

// @f4 0x1413c1de0
namespace f4m_1413c1de0 {
class NiNode;

// Smart pointer to a reference-counted Ni object. // src: PC_PDB_2019 (NiPointer<NiNode>)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSResource
{
    // Result of a resource database request. // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        RC_OK = 0
    };

    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class EntryT>
    class EntryQueue
    {
    public:
        void Push(EntryT* apEntry);  // 0x14000e6f0 for the model database

        BSSpinLock Lock;
        EntryT* pHead;
        EntryT* pTail;
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);  // 0x141b6e100
    };

    // A ring of entry queues. New work goes to the queue before the current one,
    // so the background thread reaches it one full pass later.
    template <class EntryT, unsigned int N>
    class EntryQueueRing
    {
    public:
        void Push(EntryT* apEntry)
        {
            unsigned __int64 uiQueue = uiCurrentQueue + (N - 1);
            uiQueue &= N - 1;
            Queues[uiQueue].Push(apEntry);
        }

        EntryQueue<EntryT> Queues[N];
        volatile unsigned int uiCurrentQueue;
    };

    // A resource database. // src: PC_PDB_2019
    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        char Unknown[0x88700];
        EntryQueueRing<EntryType, 512> ReleaseQueue;
    };

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;
    };
}

namespace BSModelDB
{
    // src: PC_PDB_2019 (BSModelDB::DBTraits)
    struct DBTraits
    {
        typedef NiPointer<NiNode> DataType;

        // Arguments of a model request. // src: PC_PDB_2019 (BSModelDB::DBTraits::ArgsType)
        struct ArgsType
        {
            unsigned int eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };

    typedef BSResource::EntryDB<DBTraits> DB;
    typedef BSResource::RHandleType<DB::EntryType, DB> Handle;

    // src: PC_PDB_2019 0x141c8de20
    BSResource::ErrorCode Request(const char* apFilename, Handle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

// BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS
extern "C" BSModelDB::DB* DAT_1458cd0a0;

namespace BSScript
{
    class IVirtualMachine;
}

namespace GameScript
{
    namespace
    {
        // Game.RequestModel(string): asks the model database to start loading a model,
        // then lets go of the handle at once.
        // src: PC_PDB_2019 0x1413c1de0
        void st_Game_RequestModel(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
        {
            BSModelDB::Handle handle;
            handle.pEntry = nullptr;

            BSModelDB::DBTraits::ArgsType args;
            args.eLODFadeMult = 0;
            args.uiLoadLevel = 0;
            args.bPrepareAfterLoad = true;
            args.bFaceGenModel = false;
            args.bUseErrorMarker = true;
            args.bPerformProcess = true;
            args.bCreateFadeNode = false;
            args.bLoadTextures = true;

            BSModelDB::Request(arg1.QString(), handle, args, 1);

            // The handle going out of scope: give the entry back to the database.
            BSModelDB::DB::EntryType* pEntry = handle.pEntry;
            if (pEntry)
            {
                BSModelDB::DB* pDB = DAT_1458cd0a0;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                {
                    pDB->ReleaseQueue.Push(pEntry);
                }
            }

            (void)apVM;
            (void)auiStackID;
        }
    }
}
}   // namespace f4m_1413c1de0

// @f4 0x1413c1e80
#pragma push_macro("F4_QUEUE_MANAGER_DECL")
namespace f4m_1413c1e80 {
#ifndef F4_QUEUE_MANAGER_DECL
#define F4_QUEUE_MANAGER_DECL
class Manager140cf1220 { public: void QueueTask(unsigned); };
#endif
extern void* DAT_145a735c8;

void FUN_1413c1e80()
{
    static_cast<Manager140cf1220*>(DAT_145a735c8)->QueueTask(2);
}
}   // namespace f4m_1413c1e80
#pragma pop_macro("F4_QUEUE_MANAGER_DECL")

// @f4 0x1413c1ea0
namespace f4m_1413c1ea0 {
namespace BSScript { class IVirtualMachine; }

class TESObjectREFR;
class TESObjectWEAP;

class Actor
{
public:
    void RewardExperience(float afExperience, bool abDirect, TESObjectREFR* apTarget, TESObjectWEAP* apWeapon);
};
class PlayerCharacter : public Actor
{
};
extern NiPointer<PlayerCharacter> pPlayer;

namespace GameScript {

// src: STRING "RewardPlayerXP" (native function of the script class Game)
void st_Game_RewardPlayerXP(BSScript::IVirtualMachine*, unsigned int, void*, unsigned int auiXPAmount, bool abDirect)
{
    pPlayer->RewardExperience(static_cast<float>(auiXPAmount), abDirect, 0, 0);
}

}
}   // namespace f4m_1413c1ea0

// @f4 0x1413c1ed0
namespace f4m_1413c1ed0 {
struct Point3
{
    float x;
    float y;
    float z;

    void Set(float newX, float newY, float newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct SceneReference
{
    unsigned char referenceState[0xd0];
    Point3 position;
};

extern SceneReference* DAT_145aa4388;
void FUN_14082dbe0(float intensity, const Point3& position, float duration, float rangeScale);

void FUN_1413c1ed0(void*, void*, uint32_t, const SceneReference* source,
                  float intensity, float duration)
{
    const float fullIntensity = 1.0f;
    float strength = intensity;
    if (strength > 0.0f)
    {
        if (strength > fullIntensity)
            strength = fullIntensity;
    }
    else
        strength = 0.0f;

    Point3 position;
    if (source)
    {
        position.Set(source->position.x, source->position.y, source->position.z);
    }
    else
    {
        const SceneReference* fallback = DAT_145aa4388;
        position.x = fallback->position.x;
        position.y = fallback->position.y;
        position.z = fallback->position.z;
    }
    FUN_14082dbe0(strength, position, duration, 1.0f);
}
}   // namespace f4m_1413c1ed0

// @f4 0x1413c1f80
namespace f4m_1413c1f80 {
// src: PC_PDB_2019 0x1413c1f80

namespace BSScript
{
	class IVirtualMachine;
}

namespace Rumble
{
	enum RUMBLE_TYPE
	{
		RUMBLE_LARGE = 0,
		RUMBLE_SMALL = 1
	};

	void AddDiscreteRumble(RUMBLE_TYPE aeType, float afIntensity, float afDuration);
}

template <class T>
inline T Clamp(T arValue, T arMin, T arMax)
{
	T result = arMax;
	if (arValue > arMin)
	{
		if (arValue > arMax)
			return result;
	}
	else
	{
		arValue = arMin;
	}
	return arValue;
}

void FUN_1413c1f80(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apSelf, float afSmallMotor, float afLargeMotor, float afDuration)
{
	afSmallMotor = Clamp(afSmallMotor, 0.0f, 1.0f);
	afLargeMotor = Clamp(afLargeMotor, 0.0f, 1.0f);
	Rumble::AddDiscreteRumble(Rumble::RUMBLE_SMALL, afSmallMotor, afDuration);
	Rumble::AddDiscreteRumble(Rumble::RUMBLE_LARGE, afLargeMotor, afDuration);
}
}   // namespace f4m_1413c1f80

// @f4 0x1413c1ff0
namespace f4m_1413c1ff0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern float DAT_143819480;
extern void* DAT_1458ceb28;
void FUN_14124a340(void*, float);

void FUN_1413c1ff0(void* apArg1, void* apArg2, void* apArg3, float apArg4)
{
    FUN_14124a340(DAT_1458ceb28, DAT_143819480 * apArg4);
}
}   // namespace f4m_1413c1ff0
