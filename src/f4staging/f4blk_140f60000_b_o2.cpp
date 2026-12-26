// src/f4staging/f4blk_140f60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x140f6b180
namespace f4m_140f6b180 {
void FUN_140011500(void* target);

int32_t FUN_140f6b180(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_140f6b180

// @f4 0x140f6b1b0
namespace f4m_140f6b1b0 {
void FUN_1400115b0(void* target);

int32_t FUN_140f6b1b0(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_140f6b1b0

// @f4 0x140f6b2b0
namespace f4m_140f6b2b0 {
struct Tag {};

void FUN_140f70050(void*, void*);
extern "C" __declspec(noalias) int FUN_140e007c0(void*, int);
__declspec(noalias) void* FUN_140e00870(void*, int32_t, int);

uint8_t FUN_140f6b2b0(void* apThis, void* arActor, Tag)
{
    int equipIndex;
    FUN_140f70050(&equipIndex, arActor);
    FUN_140e00870(arActor, equipIndex, FUN_140e007c0(arActor, equipIndex) > 8 ? 0xd : 4);
    return true;
}
}   // namespace f4m_140f6b2b0

// @f4 0x140f6b300
namespace f4m_140f6b300 {
class BSFixedString;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}

    unsigned int uiIndex;
};

// The attack states this function uses (names from the modding community's tables).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

__declspec(noalias) BGSEquipIndex FUN_140f70050();

// src: PC_PDB_2019 (Actor: its attack state functions)
class Actor
{
public:
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
    void SetAttackState(BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeState);
};

// src: PC_PDB_2019 (AttackWinEndHandler)
class AttackWinEndHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// Ends the attack window: an attack in progress moves on to its follow-through (the bow's own one for bow states).
// src: PC_PDB_2019 0x140f6b300
bool AttackWinEndHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    const BGSEquipIndex equipIndex = FUN_140f70050();
    const ATTACK_STATE_ENUM eState = arActor.GetAttackState(equipIndex);
    if (eState != ATTACK_STATE_NONE)
        arActor.SetAttackState(equipIndex, eState > ATTACK_STATE_BOW_DRAW ? ATTACK_STATE_BOW_FOLLOW_THROUGH : ATTACK_STATE_FOLLOW_THROUGH);
    return true;
}
}   // namespace f4m_140f6b300

// @f4 0x140f6b350
namespace f4m_140f6b350 {
/* Forward declarations */
struct AIProcess; // src: PDB 1.10.155
struct BSFixedString; // src: PDB 1.10.155
struct AttackStopHandler; // src: PDB 1.10.155

struct BGSEquipIndex { // src: PDB 1.10.155
    unsigned int uiIndex;
};

/* Actor minimal declaration — pCurrentProcess at offset 0x300 */
struct Actor { // src: PDB 1.10.155
    char pad_000[0x300];
    AIProcess *pCurrentProcess;
};

/* Callee declarations */
void __fastcall FUN_140e473f0(AIProcess *pCurrentProcess); // AIProcess::ClearAttackData // src: PDB 1.10.155
BGSEquipIndex* __fastcall FUN_140f70050(BGSEquipIndex *outResult, Actor *arActor, const BSFixedString *arPayload); // GetMeleeEquipIndexFromPayload // src: PDB 1.10.155
void __fastcall FUN_140e00870(Actor *arActor, unsigned int uiIndex, int zero); // Actor::SetAttackState // src: PDB 1.10.155

char __fastcall FUN_140f6b350(AttackStopHandler *pHandler, Actor *arActor, const BSFixedString *arPayload)
{
    AIProcess *pCurrentProcess = arActor->pCurrentProcess;
    if (pCurrentProcess != nullptr) {
        FUN_140e473f0(pCurrentProcess);
    }
    BGSEquipIndex meleeEquipIndex;
    BGSEquipIndex *pResult = FUN_140f70050(&meleeEquipIndex, arActor, arPayload);
    FUN_140e00870(arActor, pResult->uiIndex, 0);
    return 1;
}
}   // namespace f4m_140f6b350

// @f4 0x140f6b3b0
namespace f4m_140f6b3b0 {
class Actor;

class BSFixedString;

class RecoilStopHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct RecoilStopHandlerActorView {
    uint8_t unk000[0x134];
    uint32_t flags134;   // 134
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (RecoilStopHandler). It
// clears bits 0x40 and 0x80 of the actor's +0x134 flags and reports the event handled.
bool ExecuteHandler(RecoilStopHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<RecoilStopHandlerActorView*>(&actor)->flags134 &= ~0xC0u;
    return true;
}
}   // namespace f4m_140f6b3b0

// @f4 0x140f6b3d0
namespace f4m_140f6b3d0 {
class Arg1;
struct Result0;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual Result0* V124(unsigned int);
};

struct Result0
{
	char pad00[0x28];
	unsigned __int64 u28;
};

unsigned char FUN_140c63700(Result0*, unsigned int, unsigned char);

unsigned char FUN_140f6b3d0(void*, Arg1* apArg1)
{
	Result0* r0 = apArg1->V124(0);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u28)
	{
	unsigned char r1 = FUN_140c63700(v0, 0, 1);
	unsigned __int64 v1 = r1;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140f6b3d0

// @f4 0x140f6b420
namespace f4m_140f6b420 {
class Arg1;
struct Result0;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual Result0* V124(unsigned int);
};

struct Result0
{
	char pad00[0x28];
	unsigned __int64 u28;
};

unsigned char FUN_140c63700(Result0*, unsigned int, unsigned char);

unsigned char FUN_140f6b420(void*, Arg1* apArg1)
{
	Result0* r0 = apArg1->V124(1);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u28)
	{
	unsigned char r1 = FUN_140c63700(v0, 0, 1);
	unsigned __int64 v1 = r1;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140f6b420

// @f4 0x140f6b470
namespace f4m_140f6b470 {
// src: PC_PDB_2019 0x140f6b470

class AIProcess;
class Actor;
class ActorValue;
class MagicCaster;
class TESBoundObject;
class TESShout;

enum VOICE_STATE {
    VOICE_STATE_DEFAULT = 0,
    VOICE_STATE_ATTACK = 1,
    VOICE_STATE_SPELL_READY = 4,
    VOICE_STATE_SPELL_FIRE = 5
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue {
public:
    char reserved[0x220];
    uint64_t index;
};

class TESShout {
public:
    enum VariationID {
        VARIATION_NONE = 0,
        VARIATION_SECOND = 1,
        VARIATION_THIRD = 2,
        VARIATION_FOURTH = 3
    };

    struct VariationData {
        float magnitude;
        char reserved[20];
    };

    VariationData variations[9];

    static void Rumble(VariationID aVariation);
};

class MagicCaster {
public:
    char reserved[0x28];
    TESBoundObject* pCurrentSpell;

    bool ReleaseCast(TESBoundObject* apTarget, bool abInstant);
};

class AIProcess {
public:
    VOICE_STATE GetCurrentVoiceState() const;
    void SetCurrentVoiceState(VOICE_STATE aState);
    TESShout::VariationID GetCurrentShoutVariation() const;
    TESShout* GetCurrentShout() const;
    void SetVoiceRecoveryTime(float aTime);
    void FinishCurrentShout(bool bInterrupt, const char* apReason);
};

class ActorVTableBase {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void unused15() = 0;
    virtual void unused16() = 0;
    virtual void unused17() = 0;
    virtual void unused18() = 0;
    virtual void unused19() = 0;
    virtual void unused20() = 0;
    virtual void unused21() = 0;
    virtual void unused22() = 0;
    virtual void unused23() = 0;
    virtual void unused24() = 0;
    virtual void unused25() = 0;
    virtual void unused26() = 0;
    virtual void unused27() = 0;
    virtual void unused28() = 0;
    virtual void unused29() = 0;
    virtual void unused30() = 0;
    virtual void unused31() = 0;
    virtual void unused32() = 0;
    virtual void unused33() = 0;
    virtual void unused34() = 0;
    virtual void unused35() = 0;
    virtual void unused36() = 0;
    virtual void unused37() = 0;
    virtual void unused38() = 0;
    virtual void unused39() = 0;
    virtual void unused40() = 0;
    virtual void unused41() = 0;
    virtual void unused42() = 0;
    virtual void unused43() = 0;
    virtual void unused44() = 0;
    virtual void unused45() = 0;
    virtual void unused46() = 0;
    virtual void unused47() = 0;
    virtual void unused48() = 0;
    virtual void unused49() = 0;
    virtual void unused50() = 0;
    virtual void unused51() = 0;
    virtual void unused52() = 0;
    virtual void unused53() = 0;
    virtual void unused54() = 0;
    virtual void unused55() = 0;
    virtual void unused56() = 0;
    virtual void unused57() = 0;
    virtual void unused58() = 0;
    virtual void unused59() = 0;
    virtual void unused60() = 0;
    virtual void unused61() = 0;
    virtual void unused62() = 0;
    virtual void unused63() = 0;
    virtual void unused64() = 0;
    virtual void unused65() = 0;
    virtual void unused66() = 0;
    virtual void unused67() = 0;
    virtual void unused68() = 0;
    virtual void unused69() = 0;
    virtual void unused70() = 0;
    virtual void unused71() = 0;
    virtual void unused72() = 0;
    virtual void unused73() = 0;
    virtual void unused74() = 0;
    virtual void unused75() = 0;
    virtual void unused76() = 0;
    virtual void unused77() = 0;
    virtual void unused78() = 0;
    virtual void unused79() = 0;
    virtual void unused80() = 0;
    virtual void unused81() = 0;
    virtual void unused82() = 0;
    virtual void unused83() = 0;
    virtual void unused84() = 0;
    virtual void unused85() = 0;
    virtual void unused86() = 0;
    virtual void unused87() = 0;
    virtual void unused88() = 0;
    virtual void unused89() = 0;
    virtual void unused90() = 0;
    virtual void unused91() = 0;
    virtual void unused92() = 0;
    virtual void unused93() = 0;
    virtual void unused94() = 0;
    virtual void unused95() = 0;
    virtual void unused96() = 0;
    virtual void unused97() = 0;
    virtual void unused98() = 0;
    virtual void unused99() = 0;
    virtual void unused100() = 0;
    virtual void unused101() = 0;
    virtual void unused102() = 0;
    virtual void unused103() = 0;
    virtual void unused104() = 0;
    virtual void unused105() = 0;
    virtual void unused106() = 0;
    virtual void unused107() = 0;
    virtual void unused108() = 0;
    virtual void unused109() = 0;
    virtual void unused110() = 0;
    virtual void unused111() = 0;
    virtual void unused112() = 0;
    virtual void unused113() = 0;
    virtual void unused114() = 0;
    virtual void unused115() = 0;
    virtual void unused116() = 0;
    virtual void unused117() = 0;
    virtual void unused118() = 0;
    virtual void unused119() = 0;
    virtual void unused120() = 0;
    virtual void unused121() = 0;
    virtual void unused122() = 0;
    virtual void unused123() = 0;
    virtual MagicCaster* GetMagicCaster(int aType) = 0;
};

class ActorValueOwner {
public:
    virtual void unused0() = 0;
    virtual float GetActorValue(uint64_t aIndex) = 0;
};

class ActorBase : public ActorVTableBase {
public:
    char reserved[0x50];
};

class Actor : public ActorBase, public ActorValueOwner {
public:
    char reserved[0x2a0];
    AIProcess* pCurrentProcess;
};

extern Actor* DAT_1459d6fd0;
extern const char DAT_142d510e0[];

class VoiceSpellFireHandler {
protected:
    virtual bool executeHandler(Actor& arActor, BSFixedString const& arEventName);
};

bool VoiceSpellFireHandler::executeHandler(Actor& arActor, BSFixedString const&)
{
    AIProcess* pProcess = arActor.pCurrentProcess;
    if (!pProcess)
        return false;
    if (pProcess->GetCurrentVoiceState() != VOICE_STATE_SPELL_READY)
        return false;

    MagicCaster* pCaster = arActor.GetMagicCaster(2);
    if (!pCaster || !pCaster->pCurrentSpell || !pCaster->ReleaseCast(nullptr, true)) {
        pProcess->FinishCurrentShout(false, DAT_142d510e0);
        return false;
    }

    pProcess->SetCurrentVoiceState(VOICE_STATE_SPELL_FIRE);
    TESShout::VariationID variation = pProcess->GetCurrentShoutVariation();
    TESShout* pShout = pProcess->GetCurrentShout();

    float magnitude;
    if (static_cast<unsigned int>(variation) <= 3)
        magnitude = pShout->variations[static_cast<int>(variation) + 5].magnitude;
    else
        magnitude = 0.0f;

    ActorValue& value = BSTSingletonImplicit<ActorValue>::QInstance();
    ActorValueOwner& owner = arActor;
    float recovery = owner.GetActorValue(value.index) * magnitude;
    pProcess->SetVoiceRecoveryTime(recovery);

    if (&arActor == DAT_1459d6fd0)
        TESShout::Rumble(variation);
    return true;
}
}   // namespace f4m_140f6b470

// @f4 0x140f6b590
namespace f4m_140f6b590 {
extern "C" void FUN_140c66b90(void* a1);

struct ObjVtbl;

struct Obj
{
    ObjVtbl* m_pVtbl;
    char pad008[0x20];
    void* m_p28;
    unsigned int m_u30;
};

struct ObjVtbl
{
    char pad000[0x3e0];
    Obj* (*m_pfn3e0)(Obj* aSelf, int aFlags);
};

bool FUN_140f6b590(void* self, Obj* a2)
{
    Obj* r = a2->m_pVtbl->m_pfn3e0(a2, 0);
    if (r != NULL && r->m_u30 == 1)
    {
        FUN_140c66b90(r);
        return r->m_p28 ? true : false;
    }
    return false;
}
}   // namespace f4m_140f6b590

// @f4 0x140f6b5e0
namespace f4m_140f6b5e0 {
struct ResolvedNode_140f6b5e0;

struct Owner_140f6b5e0 {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual ResolvedNode_140f6b5e0* unk3e0(int kind);
};

struct ResolvedNode_140f6b5e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t kind;
};

void FUN_140c66b90(ResolvedNode_140f6b5e0* node);

bool FUN_140f6b5e0(void* unused, Owner_140f6b5e0* owner)
{
    ResolvedNode_140f6b5e0* node = owner->unk3e0(1);
    bool result = false;
    if (node != 0 && node->kind == 1) {
        FUN_140c66b90(node);
        result = node->unk28 != 0;
    }
    return result;
}
}   // namespace f4m_140f6b5e0

// @f4 0x140f6b630
namespace f4m_140f6b630 {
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
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual Object2* vf124(int);
    uint8_t pad8[0x2f8];
    void* m300;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
    int m30;
};

void FUN_140c66b90(Object2*);
void FUN_140e46e80(void*, int);

bool FUN_140f6b630(void* apArg1, Object* apArg2)
{
    bool value4 = 0;
    Object2* result = apArg2->vf124(2);
    if (result != 0)
    {
        bool value3 = 0;
        if (result->m30 == 1)
        {
            FUN_140c66b90(result);
            value3 = (result->m28 != 0);
        }
        value4 = value3;
    }
    if (apArg2->m300 != 0)
    {
        if (value4 != 0)
        {
            FUN_140e46e80(apArg2->m300, 2);
        }
        return value4;
    }
    return false;
}
}   // namespace f4m_140f6b630

// @f4 0x140f6b6c0
namespace f4m_140f6b6c0 {
struct Source_140f6b6c0 {
    uint8_t unk00;
};

struct Object_140f6b6c0 {
    uint8_t unk00[0x134];
    uint32_t flags;
    uint8_t unk138[0x1c8];
    Source_140f6b6c0* source;
};

struct Manager_140f6b6c0 {
    uint8_t unk00[0x64];
    uint32_t field64;
};

struct Result_140f6b6c0 {
    uint32_t value;
};

extern "C" {
extern Manager_140f6b6c0* DAT_1458ceb28;
BSSpinLock* FUN_140e7ace0(Source_140f6b6c0* source, Object_140f6b6c0* obj);
void* FUN_140e7ad00(Source_140f6b6c0* source);
void FUN_140f718f0(void* receiver, void** values);
Result_140f6b6c0* FUN_140d89690(Object_140f6b6c0* obj, void* out);
bool FUN_140024370(Object_140f6b6c0* obj);
void FUN_14124d4f0(Manager_140f6b6c0* manager, bool flag);
}

bool FUN_140f6b6c0(void* unused, Object_140f6b6c0* obj, void* unused2)
{
    void* holder[2];
    holder[0] = obj;
    uint8_t code = 0x2b;
    holder[1] = holder;

    Source_140f6b6c0* source = obj->source;
    BSSpinLock* lock = FUN_140e7ace0(source, obj);
    if (lock)
        lock->Lock();

    void* receiver = FUN_140e7ad00(source);
    if (receiver) {
        void* values[2];
        values[0] = &code;
        values[1] = &holder[1];
        FUN_140f718f0(receiver, values);
    }

    if (lock)
        lock->Unlock();

    uint32_t masked = (obj->flags >> 1) & 7u;
    if ((int32_t)masked < 3) {
        uint64_t output;
        Manager_140f6b6c0* manager = DAT_1458ceb28;
        Result_140f6b6c0* result = FUN_140d89690(obj, &output);
        if (result->value == manager->field64 || FUN_140024370(obj))
            FUN_14124d4f0(DAT_1458ceb28, true);
    }

    return true;
}
}   // namespace f4m_140f6b6c0

// @f4 0x140f6b860
namespace f4m_140f6b860 {
class Actor;

class BSFixedString;

class WeaponDrawHandler;

void FUN_140d6dc70(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (WeaponDrawHandler). The animation-event handler calls FUN_140d6dc70 on the actor and reports the event handled.
bool ExecuteHandler(WeaponDrawHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d6dc70(&actor);
    return true;
}
}   // namespace f4m_140f6b860

// @f4 0x140f6b880
namespace f4m_140f6b880 {
class Actor;

class BSFixedString;

class WeaponSheatheHandler;

void FUN_140d6ddb0(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (WeaponSheatheHandler). The animation-event handler calls FUN_140d6ddb0 on the actor and reports the event handled.
bool ExecuteHandler(WeaponSheatheHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d6ddb0(&actor);
    return true;
}
}   // namespace f4m_140f6b880

// @f4 0x140f6b8a0
namespace f4m_140f6b8a0 {
struct CameraOverrideState {
    char base[0x64];
    unsigned int trackedId;
};

struct CameraStartEvent;
extern CameraOverrideState* DAT_1458ceb28;
extern const unsigned int* FUN_140d89690(const CameraStartEvent*, unsigned int*);
extern void UpdateManagedByteProperty(void*, unsigned char);

bool FUN_140f6b8a0(void*, const CameraStartEvent* event, void*)
{
    CameraOverrideState* state = DAT_1458ceb28;
    unsigned int id;
    if (*FUN_140d89690(event, &id) == state->trackedId)
        UpdateManagedByteProperty(DAT_1458ceb28, 1);

    return true;
}
}   // namespace f4m_140f6b8a0

// @f4 0x140f6b8e0
namespace f4m_140f6b8e0 {
// src: reasoned (the camera override: its owner id at 0x64)
struct CameraOverride_140f6b8e0
{
    uint8_t  unk00[0x64];
    uint32_t ownerID; // 0x64
};

extern CameraOverride_140f6b8e0* DAT_1458ceb28; // the active camera override

const uint32_t* FUN_140d89690(void* event, uint32_t* buffer); // the event's owner id
void            FUN_14124d550(CameraOverride_140f6b8e0* override, void* unused);

// src: RTTI
class CameraOverrideStopHandler
{
public:
    bool FUN_140f6b8e0(void* event, void* source);
};

// Virtual slot 1: stops the camera override when the event comes from its owner. Always handled.
bool CameraOverrideStopHandler::FUN_140f6b8e0(void* event, void* source)
{
    CameraOverride_140f6b8e0* active = DAT_1458ceb28;
    uint32_t buffer;
    if (*FUN_140d89690(event, &buffer) == active->ownerID)
        FUN_14124d550(DAT_1458ceb28, NULL);
    return true;
}
}   // namespace f4m_140f6b8e0

// @f4 0x140f6b920
namespace f4m_140f6b920 {
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        if (pInstanceData && --pInstanceData->iRefCount == 0)
            delete pInstanceData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    bool operator!=(const BGSEquipIndex& akIndex) const { return uiIndex != akIndex.uiIndex; }

    unsigned int uiIndex;
};


// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14
};

class Actor
{
public:
    virtual ~Actor();
    // Slots 1 to 191 are not called here.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool IsDead(bool abNotEssential) const; // slot 192

    void MeleeAttack(BGSEquipIndex aeEquipIndex, bool abHit);
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aeEquipIndex) const;
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
};

// The equip index an animation event's payload names (a helper of the handlers' unit, not in the symbol map).
BGSEquipIndex FUN_140f70050(Actor& arActor, const BSFixedString& arPayload);

class HitFrameHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6b920
bool HitFrameHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    if (!arActor.IsDead(false))
    {
        const BGSEquipIndex kPayloadIndex = FUN_140f70050(arActor, arPayload);
        BGSEquipIndex equipIndex(kPayloadIndex);
        arActor.MeleeAttack(equipIndex, true);
        if (arActor.GetAttackState(equipIndex) == ATTACK_STATE_SWING)
        {
            arActor.SetAttackState(equipIndex, ATTACK_STATE_HIT);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f6b920

// @f4 0x140f6b9a0
namespace f4m_140f6b9a0 {
// The 8-byte result filled by the lookup.  src: reasoned name
struct AttackInfo {
    uint64_t m_uValue;   // +0x00
};

// Fills the result block and returns it.  src: traced callee
extern "C" AttackInfo* FUN_140f70050(AttackInfo* pResult, void* pArg1,
                                     void* pArg2);
// Applies the value to the handler's target.  src: traced callee
extern "C" void FUN_140e01370(void* pTarget, uint32_t uValue);

// Starts the handler with the looked-up value.
// src: RTTI (AnticipateAttackHandler, virtual function slot 1)
bool FUN_140f6b9a0(void* self, void* pTarget, void* pArg)
{
    (void)self;

    AttackInfo info;
    AttackInfo* pInfo = FUN_140f70050(&info, pTarget, pArg);
    FUN_140e01370(pTarget, *(uint32_t*)pInfo);
    return true;
}
}   // namespace f4m_140f6b9a0

// @f4 0x140f6b9d0
namespace f4m_140f6b9d0 {
class Actor;

class BSFixedString;

class StaggeredStopHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct StaggeredStopHandlerActorView {
    uint8_t unk000[0x134];
    uint32_t flags134;   // 134
};

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (StaggeredStopHandler). It
// clears bit 0x200 of the actor's +0x134 flags and reports the event handled.
bool ExecuteHandler(StaggeredStopHandler* handler, Actor& actor, const BSFixedString& tag)
{
    reinterpret_cast<StaggeredStopHandlerActorView*>(&actor)->flags134 &= ~0x200u;
    return true;
}
}   // namespace f4m_140f6b9d0

// @f4 0x140f6bbc0
namespace f4m_140f6bbc0 {
class BGSKeyword;
class TESObjectREFR;
class TBO_InstanceData;

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
extern const ObjectRefHandle DAT_1438cce04;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword,
                          const TBO_InstanceData *apData) const throw();
};

class TESObjectREFRSinks {
public:
  virtual ~TESObjectREFRSinks();
  char sinkData[0x18];
};

class ExtraDataList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public TESObjectREFRSinks,
                      public IKeywordFormBase {
public:
  char referenceState[0xe0 - 0x58];
  TESForm *pObjectReference;
  char referencePlacement[0x18];
  ExtraDataList *extraList;
  ObjectRefHandle GetHandle() throw();
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class AIProcess {
public:
  ObjectRefHandle FUN_140e75370() const throw();
};
class Actor : public TESObjectREFR {
public:
  char magicAndActorState[0x134 - sizeof(TESObjectREFR)];
  unsigned actorStateFlags;
  char eventSources[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  ObjectRefHandle GetOccupiedFurniture() const {
    return pCurrentProcess ? ObjectRefHandle(pCurrentProcess->FUN_140e75370())
                           : ObjectRefHandle(DAT_1438cce04);
  }
};
class PlayerCamera;
class BSInputEnableManager;
class BSInputEnableLayer {
public:
  unsigned uiLayer;
};
extern BGSKeyword *FUN_1401e29d0() throw();

extern BGSKeyword *DAT_1458e34f0;
extern PlayerCamera *DAT_1458ceb28;
extern BSInputEnableManager *DAT_1458d0780;
extern void FUN_14124b320(PlayerCamera *, bool) throw();
extern void FUN_14009aca0(const ExtraDataList *, BSInputEnableLayer *&) throw();
extern void FUN_141b21ea0(BSInputEnableManager *, unsigned, unsigned, bool,
                          int) throw();
extern bool FUN_1403152e0(const TESObjectREFR &) throw();
extern bool FUN_140315310(const TESObjectREFR &) throw();
extern bool FUN_140315370(const TESObjectREFR &) throw();
extern void FUN_1403f7520(TESObjectREFR *, const char *, unsigned) throw();
extern unsigned FUN_141b22460(BSInputEnableLayer *) throw();
struct InputLayerPtr {
  BSInputEnableLayer *ptr;
  InputLayerPtr() : ptr(0) {}
  ~InputLayerPtr() throw() {
    BSInputEnableLayer *layer = ptr;
    if (layer && !FUN_141b22460(layer))
      MemoryManager::Instance().Deallocate(layer, false);
  }
};
class SitWaitMenu {
public:
  static void OnEnterFurniture(ObjectRefHandle) throw();
};
template <class T, class U> class IHandlerFunctor {
public:
  virtual ~IHandlerFunctor();
  virtual bool executeHandler(T &arActor, const U &) = 0;
  long refCount;
};
class ChairEnterHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
  virtual bool executeHandler(Actor &arActor, const BSFixedString &);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class PlayerChairEnterHandler : public ChairEnterHandler {
protected:
  virtual bool executeHandler(Actor &, const BSFixedString &) throw();
};

// src: PC_PDB_2019 0x140f6bbc0
bool PlayerChairEnterHandler::executeHandler(
    Actor &arActor, const BSFixedString &arPayload) throw() {
  if ((arActor.actorStateFlags & 0xc0000) == 0x40000) {
    ObjectRefHandle curFur = arActor.GetOccupiedFurniture();
    NiPointer<TESObjectREFR> spfurptr;
    RefManager::GetSmartPointer(curFur, spfurptr);
    bool hasKeyword = false;
    if (spfurptr) {
      BGSKeyword *keyword = FUN_1401e29d0();
      hasKeyword = spfurptr->HasKeyword(keyword, 0);
    }
    if (!hasKeyword)
      FUN_14124b320(DAT_1458ceb28, true);
    const ObjectRefHandle occupied = arActor.GetOccupiedFurniture();
    NiPointer<TESObjectREFR> spfurniture;
    RefManager::GetSmartPointer(occupied, spfurniture);
    if (spfurniture && spfurniture->pObjectReference &&
        spfurniture->pObjectReference->cFormType != 0x37) {
      SitWaitMenu::OnEnterFurniture(spfurniture->GetHandle());
      InputLayerPtr penableLayer;
      FUN_14009aca0(spfurniture->extraList, penableLayer.ptr);
      if (penableLayer.ptr) {
        BGSKeyword *keyword = DAT_1458e34f0;
        unsigned flags = 0x945;
        if ((!FUN_1403152e0(*spfurptr) && !FUN_140315310(*spfurptr)) ||
            (keyword && spfurniture->HasKeyword(keyword, 0)))
          flags |= 0x20;
        FUN_141b21ea0(DAT_1458d0780, penableLayer.ptr->uiLayer, flags, true, 1);
      }
      if (!FUN_140315370(*spfurniture))
        FUN_1403f7520(spfurniture, "ChairEnterHandler", 0x40);
    }
  }
  return ChairEnterHandler::executeHandler(arActor, arPayload);
}
}   // namespace f4m_140f6bbc0

// @f4 0x140f6bfc0
namespace f4m_140f6bfc0 {
class BSFixedString;

// Sit and sleep states (names as in the modding community's Fallout 4 headers).
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SLEEPING = 7
};

class ActorState
{
public:
    virtual ~ActorState();
    // Slots 1 to 34 are not called here.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();

    bool SetSitSleepState(SIT_SLEEP_STATE aeState) { return DoSetSitSleepState(aeState); }

protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE aeState) = 0; // slot 35
};

class Actor;

class AIProcess
{
public:
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
};

class Actor
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    ActorState& QActorState() { return *reinterpret_cast<ActorState*>(reinterpret_cast<char*>(this) + 0x128); }
    // Bits 18-19 of the ActorState flags word at +0x134 (the modding community calls them the interacting state).
    unsigned int QStateBits18() const { return (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x134) >> 18) & 3; }
    int FUN_140db8920() const; // Actor::GetProcessLevel (not in the map): the current process's level, -1 without one
};

namespace SitSleepIdleHandlerHelper
{
    // src: PC_PDB_2019 0x140f702d0 (inlined here)
    inline bool SetActorSitSleepState(Actor& arActor, const SIT_SLEEP_STATE& aeState)
    {
        bool bResult = true;
        AIProcess* pProcess = arActor.QCurrentProcess();
        if (pProcess && arActor.FUN_140db8920() <= 1)
            pProcess->SetSitSleepState(&arActor, aeState);
        else
            bResult = arActor.QActorState().SetSitSleepState(aeState);
        return bResult;
    }
}

class BedEnterHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6bfc0
bool BedEnterHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    bool bResult = true;
    if (arActor.QStateBits18() == 1)
        bResult = SitSleepIdleHandlerHelper::SetActorSitSleepState(arActor, SIT_SLEEP_STATE_IS_SLEEPING);
    return bResult;
}
}   // namespace f4m_140f6bfc0
