// Functions of game/interface/menus/HUDTypes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b37b50  game/interface/menus/HUDTypes.cpp:56
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);
extern "C" void* HUDCRC32_HDT_OBJECTIVE_ADDED;

struct Cls {
    uint8_t unk00[8];
    bool field_08;
    bool field_09;
};

extern "C" Cls* nsHUDTypes_ObjectiveData_ctor_HUDNotificationEvent(Cls* self, void* other)
{
    BSFixedStringCS_ctor_2(self, static_cast<uint8_t*>(other) + 8);
    self->field_08 = *static_cast<void**>(other) != HUDCRC32_HDT_OBJECTIVE_ADDED;
    if (*static_cast<void**>(other) == HUDCRC32_HDT_OBJECTIVE_ADDED &&
        (static_cast<uint8_t*>(*reinterpret_cast<void**>(static_cast<uint8_t*>(other) + 0x18))[0x20] & 1) > 0) {
        self->field_09 = true;
        return self;
    }
    self->field_09 = false;
    return self;
}

// @f4 0x140b37eb0  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// HUDTypes_lambda_825a184f_operator_call: notify the optional object, then report success.
int HUDTypes_lambda_825a184f_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140b37ee0  shared/tesforms/character/BGSBaseAlias.h:166
// src: PDB 1.10.155  (BGSBaseAlias_vtbl)
struct BGSBaseAlias
{
    virtual void Destroy() {}
    virtual bool Load(void*) { return false; }
    virtual void InitItem(void*) {}
    virtual void* QType() { return nullptr; }
    virtual void* QExternalQuest() { return nullptr; }
    virtual void ClearExternalQuest() {}
    virtual void UpdateFromExternalAlias() {}
    virtual void* GetLinkedAlias() { return nullptr; }
};

// Callback that refreshes an alias from its external source; result is a ForEachRes.
// src: PDB 1.10.155
__int64 HUDTypes_lambda_825a184f_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != nullptr)
        apAlias->UpdateFromExternalAlias();
    return 1;
}

// @f4 0x140b37f10  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_nsHUDTypes_ObjectiveData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}

// @f4 0x142a843f0  game/interface/menus/HUDTypes.cpp:29
namespace ns_init_strCompleteQuestSound {
class BSFixedString;

extern BSFixedString strCompleteQuestSound;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strCompleteQuestSound();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestCompleteFixedString()
{
    BSFixedString_ctor_char(&strCompleteQuestSound, "UIQuestComplete");
    atexit_atonexit(atexit_strCompleteQuestSound);
}
}   // namespace ns_init_strCompleteQuestSound

// @f4 0x142a84420  game/interface/menus/HUDTypes.cpp:43
namespace ns_init_strMUSQuestComplete_BoS {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_BoS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_BoS();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteBrotherhoodFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_BoS, "MUSQuestCompleteBrotherhood");
    atexit_atonexit(atexit_strMUSQuestComplete_BoS);
}
}   // namespace ns_init_strMUSQuestComplete_BoS

// @f4 0x142a84450  game/interface/menus/HUDTypes.cpp:44
namespace ns_init_strMUSQuestComplete_Inst {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_Inst;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_Inst();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteInstituteFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_Inst, "MUSQuestCompleteInstitute");
    atexit_atonexit(atexit_strMUSQuestComplete_Inst);
}
}   // namespace ns_init_strMUSQuestComplete_Inst

// @f4 0x142a84480  game/interface/menus/HUDTypes.cpp:46
class BSFixedString;

extern BSFixedString strMUSQuestComplete_MM;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_MM();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteMinutemenFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_MM, "MUSQuestCompleteMinutemen");
    atexit_atonexit(atexit_strMUSQuestComplete_MM);
}

// @f4 0x142a844b0  game/interface/menus/HUDTypes.cpp:45
namespace ns_init_strMUSQuestComplete_MQ {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_MQ;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_MQ();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteMainQuestFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_MQ, "MUSQuestCompleteMainQuest");
    atexit_atonexit(atexit_strMUSQuestComplete_MQ);
}
}   // namespace ns_init_strMUSQuestComplete_MQ

// @f4 0x142a844e0  game/interface/menus/HUDTypes.cpp:47
namespace ns_init_strMUSQuestComplete_RR {
class BSFixedString;

extern BSFixedString strMUSQuestComplete_RR;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMUSQuestComplete_RR();

// src: The initializer's string literal supplies the name.
void InitializeMUSQuestCompleteRailroadFixedString()
{
    BSFixedString_ctor_char(&strMUSQuestComplete_RR, "MUSQuestCompleteRailroad");
    atexit_atonexit(atexit_strMUSQuestComplete_RR);
}
}   // namespace ns_init_strMUSQuestComplete_RR

// @f4 0x142a84510  game/interface/menus/HUDTypes.cpp:37
namespace ns_init_strMarkerSoundBoS {
class BSFixedString;

extern BSFixedString strMarkerSoundBoS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundBoS();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryBrotherhoodFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundBoS, "MUSDiscoveryBrotherhood");
    atexit_atonexit(atexit_strMarkerSoundBoS);
}
}   // namespace ns_init_strMarkerSoundBoS

// @f4 0x142a84540  game/interface/menus/HUDTypes.cpp:34
class BSFixedString;

extern BSFixedString strMarkerSoundCity;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundCity();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryCityFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundCity, "MUSDiscoveryCity");
    atexit_atonexit(atexit_strMarkerSoundCity);
}

// @f4 0x142a84570  game/interface/menus/HUDTypes.cpp:35
namespace ns_init_strMarkerSoundDungeon {
class BSFixedString;

extern BSFixedString strMarkerSoundDungeon;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundDungeon();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryDungeonFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundDungeon, "MUSDiscoveryDungeon");
    atexit_atonexit(atexit_strMarkerSoundDungeon);
}
}   // namespace ns_init_strMarkerSoundDungeon

// @f4 0x142a845a0  game/interface/menus/HUDTypes.cpp:41
namespace ns_init_strMarkerSoundGeneric {
class BSFixedString;

extern BSFixedString strMarkerSoundGeneric;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundGeneric();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryGenericFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundGeneric, "MUSDiscoveryGeneric");
    atexit_atonexit(atexit_strMarkerSoundGeneric);
}
}   // namespace ns_init_strMarkerSoundGeneric

// @f4 0x142a845d0  game/interface/menus/HUDTypes.cpp:38
namespace ns_init_strMarkerSoundInstitute {
class BSFixedString;

extern BSFixedString strMarkerSoundInstitute;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundInstitute();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryInstituteFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundInstitute, "MUSDiscoveryInstitute");
    atexit_atonexit(atexit_strMarkerSoundInstitute);
}
}   // namespace ns_init_strMarkerSoundInstitute

// @f4 0x142a84600  game/interface/menus/HUDTypes.cpp:39
class BSFixedString;

extern BSFixedString strMarkerSoundMinutemen;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundMinutemen();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryMinutemenFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundMinutemen, "MUSDiscoveryMinutemen");
    atexit_atonexit(atexit_strMarkerSoundMinutemen);
}

// @f4 0x142a84630  game/interface/menus/HUDTypes.cpp:40
namespace ns_init_strMarkerSoundRailroad {
class BSFixedString;

extern BSFixedString strMarkerSoundRailroad;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundRailroad();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryRailroadFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundRailroad, "MUSDiscoveryRailroad");
    atexit_atonexit(atexit_strMarkerSoundRailroad);
}
}   // namespace ns_init_strMarkerSoundRailroad

// @f4 0x142a84660  game/interface/menus/HUDTypes.cpp:36
namespace ns_init_strMarkerSoundSanctuary {
class BSFixedString;

extern BSFixedString strMarkerSoundSanctuary;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundSanctuary();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryTownSanctuaryReturnFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundSanctuary, "MUSDiscoveryTownSanctuaryReturn");
    atexit_atonexit(atexit_strMarkerSoundSanctuary);
}
}   // namespace ns_init_strMarkerSoundSanctuary

// @f4 0x142a84690  game/interface/menus/HUDTypes.cpp:33
namespace ns_init_strMarkerSoundTown {
class BSFixedString;

extern BSFixedString strMarkerSoundTown;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strMarkerSoundTown();

// src: The initializer's string literal supplies the name.
void InitializeMUSDiscoveryTownFixedString()
{
    BSFixedString_ctor_char(&strMarkerSoundTown, "MUSDiscoveryTown");
    atexit_atonexit(atexit_strMarkerSoundTown);
}
}   // namespace ns_init_strMarkerSoundTown

// @f4 0x142a846c0  game/interface/menus/HUDTypes.cpp:28
class BSFixedString;

extern BSFixedString strNewQuestSound;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strNewQuestSound();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestNewFixedString()
{
    BSFixedString_ctor_char(&strNewQuestSound, "UIQuestNew");
    atexit_atonexit(atexit_strNewQuestSound);
}

// @f4 0x142a846f0  game/interface/menus/HUDTypes.cpp:30
namespace ns_init_strUpdateQuestSound {
class BSFixedString;

extern BSFixedString strUpdateQuestSound;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strUpdateQuestSound();

// src: The initializer's string literal supplies the name.
void InitializeUIQuestUpdateFixedString()
{
    BSFixedString_ctor_char(&strUpdateQuestSound, "UIQuestUpdate");
    atexit_atonexit(atexit_strUpdateQuestSound);
}
}   // namespace ns_init_strUpdateQuestSound

// @f4 0x142a84720  game/interface/menus/HUDTypes.cpp:31
namespace ns_init_strUpdateSkillSound {
class BSFixedString;

extern BSFixedString strUpdateSkillSound;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strUpdateSkillSound();

// src: The initializer's string literal supplies the name.
void InitializeUISkillIncreaseFixedString()
{
    BSFixedString_ctor_char(&strUpdateSkillSound, "UISkillIncrease");
    atexit_atonexit(atexit_strUpdateSkillSound);
}
}   // namespace ns_init_strUpdateSkillSound

// @f4 0x142bcc610
namespace ns_atexit_strCompleteQuestSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCompleteQuestSound;
void BSFixedString_dtor(void *object);

void atexit_strCompleteQuestSound() { BSFixedString_dtor(&strCompleteQuestSound); }
}   // namespace ns_atexit_strCompleteQuestSound

// @f4 0x142bcc620
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_BoS;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_BoS() { BSFixedString_dtor(&strMUSQuestComplete_BoS); }

// @f4 0x142bcc630
namespace ns_atexit_strMUSQuestComplete_Inst {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_Inst;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_Inst() { BSFixedString_dtor(&strMUSQuestComplete_Inst); }
}   // namespace ns_atexit_strMUSQuestComplete_Inst

// @f4 0x142bcc640
namespace ns_atexit_strMUSQuestComplete_MM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_MM;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_MM() { BSFixedString_dtor(&strMUSQuestComplete_MM); }
}   // namespace ns_atexit_strMUSQuestComplete_MM

// @f4 0x142bcc650
namespace ns_atexit_strMUSQuestComplete_MQ {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_MQ;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_MQ() { BSFixedString_dtor(&strMUSQuestComplete_MQ); }
}   // namespace ns_atexit_strMUSQuestComplete_MQ

// @f4 0x142bcc660
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMUSQuestComplete_RR;
void BSFixedString_dtor(void *object);

void atexit_strMUSQuestComplete_RR() { BSFixedString_dtor(&strMUSQuestComplete_RR); }

// @f4 0x142bcc670
namespace ns_atexit_strMarkerSoundBoS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundBoS;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundBoS() { BSFixedString_dtor(&strMarkerSoundBoS); }
}   // namespace ns_atexit_strMarkerSoundBoS

// @f4 0x142bcc680
namespace ns_atexit_strMarkerSoundCity {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundCity;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundCity() { BSFixedString_dtor(&strMarkerSoundCity); }
}   // namespace ns_atexit_strMarkerSoundCity

// @f4 0x142bcc690
namespace ns_atexit_strMarkerSoundDungeon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundDungeon;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundDungeon() { BSFixedString_dtor(&strMarkerSoundDungeon); }
}   // namespace ns_atexit_strMarkerSoundDungeon

// @f4 0x142bcc6a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundGeneric;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundGeneric() { BSFixedString_dtor(&strMarkerSoundGeneric); }

// @f4 0x142bcc6b0
namespace ns_atexit_strMarkerSoundInstitute {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundInstitute;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundInstitute() { BSFixedString_dtor(&strMarkerSoundInstitute); }
}   // namespace ns_atexit_strMarkerSoundInstitute

// @f4 0x142bcc6c0
namespace ns_atexit_strMarkerSoundMinutemen {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundMinutemen;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundMinutemen() { BSFixedString_dtor(&strMarkerSoundMinutemen); }
}   // namespace ns_atexit_strMarkerSoundMinutemen

// @f4 0x142bcc6d0
namespace ns_atexit_strMarkerSoundRailroad {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundRailroad;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundRailroad() { BSFixedString_dtor(&strMarkerSoundRailroad); }
}   // namespace ns_atexit_strMarkerSoundRailroad

// @f4 0x142bcc6e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundSanctuary;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundSanctuary() { BSFixedString_dtor(&strMarkerSoundSanctuary); }

// @f4 0x142bcc6f0
namespace ns_atexit_strMarkerSoundTown {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strMarkerSoundTown;
void BSFixedString_dtor(void *object);

void atexit_strMarkerSoundTown() { BSFixedString_dtor(&strMarkerSoundTown); }
}   // namespace ns_atexit_strMarkerSoundTown

// @f4 0x142bcc700
namespace ns_atexit_strNewQuestSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strNewQuestSound;
void BSFixedString_dtor(void *object);

void atexit_strNewQuestSound() { BSFixedString_dtor(&strNewQuestSound); }
}   // namespace ns_atexit_strNewQuestSound

// @f4 0x142bcc710
namespace ns_atexit_strUpdateQuestSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strUpdateQuestSound;
void BSFixedString_dtor(void *object);

void atexit_strUpdateQuestSound() { BSFixedString_dtor(&strUpdateQuestSound); }
}   // namespace ns_atexit_strUpdateQuestSound

// @f4 0x142bcc720
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strUpdateSkillSound;
void BSFixedString_dtor(void *object);

void atexit_strUpdateSkillSound() { BSFixedString_dtor(&strUpdateSkillSound); }
