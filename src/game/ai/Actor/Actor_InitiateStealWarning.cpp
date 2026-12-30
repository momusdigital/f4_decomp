#include "f4_common.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "types/PackageLocation.h"
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
enum COMMAND_TYPE {};
enum PACK_TARG_TYPE {};
enum PTYPE {};
class PackageTarget;
class PlayerCharacter;
class TESPackage;
int BSsprintf(char *, unsigned __int64, char const *, ...);
unsigned char * InitializeFields0And8And10(unsigned char *);
namespace SendHUDMessage { void ShowHUDMessage(char const *, char const *, bool, bool); }
class AIProcess {
public:
    void ComputeLastTimeProcessed();
    void SavePackageToExtraData(::Actor *);
    ::COMMAND_TYPE QCommandType();
    void SetCommandType(::COMMAND_TYPE);
    void ClearActionHeadTrackTarget(::Actor *, bool);
    void ClearRunOncePackage(::Actor &);
};
class Actor {
public:
    void InitiateStealWarning(::TESForm * apOwner);
};
class PackageTarget {
public:
    void SetTargType(::PACK_TARG_TYPE);
    void SetTargReference(::TESObjectREFR *);
    void SetTargValue(int);
};
class PlayerCharacter {
public:
    ::Actor * GetActorDoingPlayerCommand();
};
class TESPackage {
public:
    static ::TESPackage * CreatePackage(::PTYPE);
    void SetPackType(::PTYPE);
    void SetPackageLocation(::PackageLocation const *);
    void SetPackageTarget(::PackageTarget *);
    bool IsInterruptPackage();
};

extern uint8_t * sStealTakeBack_uValue_str;
extern uint8_t * pPlayer_2;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t PackageLocation_ctor(uint8_t *);
void PackageLocation_dtor(uint8_t *);

void PackageTarget_dtor(uint8_t *);

int64_t AIProcess_GetPackageThatIsRunning_2(uint8_t *);

uint8_t PlayerCharacter_ModStealWarning(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140d95bd0
void Actor::InitiateStealWarning(::TESForm * apOwner)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apOwner;
    char v2;
    bool v3;
    uint32_t CVar4;
    uint8_t *v5;
    uint8_t *this_00;
    int64_t packageThatIsRunning;
    uint8_t *v7;
    uint8_t loc[32];
    uint8_t target[32];
    char strTemp [272];

    this_00 = pPlayer_2;
    MemoryContextScope ctx0(0x6d);
    v5 = ((uint8_t *)(((::PlayerCharacter *)(this_00))->GetActorDoingPlayerCommand()));
    if (v5 != (uint8_t *)0x0) {
        v5 = ((uint8_t *)(((::PlayerCharacter *)(pPlayer_2))->GetActorDoingPlayerCommand()));
        if (*(int64_t *)(v5 + 0x300) != 0) {
            v5 = ((uint8_t *)(((::PlayerCharacter *)(pPlayer_2))->GetActorDoingPlayerCommand()));
            CVar4 = ((uint32_t)(((::AIProcess *)(*(uint8_t **)(v5 + 0x300)))->QCommandType()));
            if (CVar4 == 6) {
                this_00 = (uint8_t *)((uint8_t *)(((::PlayerCharacter *)(pPlayer_2))->GetActorDoingPlayerCommand()));
                ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCommandType((::COMMAND_TYPE)(0));
            }
        }
    }
    v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x7f0)))(self));
    if (v2 == '\0') {
        ::BSsprintf(strTemp, 0x104, (char const *)("%s"), sStealTakeBack_uValue_str);
        ::SendHUDMessage::ShowHUDMessage((char const *)(strTemp), (char const *)((char *)0x0), true, true);
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearRunOncePackage(*(::Actor *)(self));
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearActionHeadTrackTarget((::Actor *)(self), true);
        if (*(uint8_t **)(self + 0x300) != 0) {
            packageThatIsRunning = AIProcess_GetPackageThatIsRunning_2(*(uint8_t **)(self + 0x300));
            if (packageThatIsRunning != 0) {
                v7 = (uint8_t *)0x0;
                if (*(uint8_t **)(self + 0x300) != 0) {
                    v7 = (uint8_t *)AIProcess_GetPackageThatIsRunning_2(*(uint8_t **)(self + 0x300));
                }
                v3 = ((::TESPackage *)(v7))->IsInterruptPackage();
                if (v3) {
                    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x7b0)))(self);
                }
            }
        }
        v7 = ((uint8_t *)(::TESPackage::CreatePackage((::PTYPE)(0x22))));
        ((::TESPackage *)(v7))->SetPackType((::PTYPE)(0x22));
        *(uint32_t *)(v7 + 0x20) = *(uint32_t *)(v7 + 0x20) | 6;
        PackageLocation_ctor(loc);
        ((::PackageLocation *)(loc))->SetLocReference((::TESObjectREFR *)(this_00));
        ((::TESPackage *)(v7))->SetPackageLocation((::PackageLocation const *)(loc));
        ::InitializeFields0And8And10(target);
        ((::TESPackage *)(v7))->SetPackageTarget((::PackageTarget *)(target));
        *(uint32_t *)(v7 + 0xc0) = 0x28;
        ((::PackageTarget *)(*(uint8_t **)(v7 + 0x40)))->SetTargType((::PACK_TARG_TYPE)(0));
        ((::PackageTarget *)(*(uint8_t **)(v7 + 0x40)))->SetTargReference((::TESObjectREFR *)(this_00));
        ((::PackageTarget *)(*(uint8_t **)(v7 + 0x40)))->SetTargValue(0);
        *(uint32_t *)(v7 + 0x20) = *(uint32_t *)(v7 + 0x20) & 0xff7fffff;
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->ComputeLastTimeProcessed();
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->SavePackageToExtraData((::Actor *)(self));
        (*(void (**)(uint8_t *, uint8_t *, bool, bool, bool))(*(int64_t *)self + 2000))(self,v7,false,true,false);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x648)))(self,0);
        PlayerCharacter_ModStealWarning(pPlayer_2);
        PackageTarget_dtor(target);
        PackageLocation_dtor(loc);
    }
    return;
}
