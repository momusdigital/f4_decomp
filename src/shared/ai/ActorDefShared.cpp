// Functions of shared/ai/ActorDefShared in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14069af10  shared/ai/ActorDefShared.cpp:178
uint32_t GetStanceKey_ACTOR_STANCE_ACTOR_STANCE_MODIFIER(uint32_t value, uint32_t value2)
{
    return value2 << 8 | value;
}

// @f4 0x14069af20  shared/ai/ActorDefShared.cpp:188
// Packs a 16-bit low part and two bytes into one 32-bit value: low | byte2 << 16 | byte3 << 24.  src: reasoned name
unsigned int PackLowAndHighBytes(unsigned int low, unsigned int byte2, unsigned int byte3)
{
    return ((byte3 << 8 | byte2) << 16) | low;
}

// @f4 0x142a555d0  shared/ai/ActorDefShared.cpp:28
namespace ns_init_ActionGunChange {
extern unsigned char ActionGunChange[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionGunChange();

void init_ActionGunChange()
{
    BGSDefaultObject_ctor(ActionGunChange, "ActionGunChange_DO", 6, "The action sent when the player is switching weapons.");
    atexit_atonexit(atexit_ActionGunChange);
}
}   // namespace ns_init_ActionGunChange

// @f4 0x142a55610  shared/ai/ActorDefShared.cpp:25
namespace ns_init_ActionSwimStart {
extern unsigned char ActionSwimStart[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionSwimStart();

void init_ActionSwimStart()
{
    BGSDefaultObject_ctor(ActionSwimStart, "ActionSwimStart_DO", 6, "The action sent when an actor should start swimming.");
    atexit_atonexit(atexit_ActionSwimStart);
}
}   // namespace ns_init_ActionSwimStart

// @f4 0x142a55650  shared/ai/ActorDefShared.cpp:26
namespace ns_init_ActionSwimStop {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition ActionSwimStop;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                   const char* description);
void atexit_ActionSwimStop();
int atexit_atonexit(void (*cleanup)());

int init_ActionSwimStop()
{
    BGSDefaultObject_ctor(&ActionSwimStop, "ActionSwimStop_DO", 6,
                   "The action sent when an actor should stop swimming.");
    return atexit_atonexit(atexit_ActionSwimStop);
}
}   // namespace ns_init_ActionSwimStop

// @f4 0x142a55690  shared/ai/ActorDefShared.cpp:29
namespace ns_init_Chargen3rdPersonCamera {
extern unsigned char Chargen3rdPersonCamera[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Chargen3rdPersonCamera();

void init_Chargen3rdPersonCamera()
{
    BGSDefaultObject_ctor(Chargen3rdPersonCamera, "Chargen3rdPersonCamera_DO", 4, "This keyword is used to ignore user input data for the 3rd person camera. (0=normal, any other value=skip user data)");
    atexit_atonexit(atexit_Chargen3rdPersonCamera);
}
}   // namespace ns_init_Chargen3rdPersonCamera

// @f4 0x142a556d0  shared/ai/ActorDefShared.cpp:42
namespace ns_init_JumpHeightModifyingActorValueDO {
extern unsigned char JumpHeightModifyingActorValueDO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_JumpHeightModifyingActorValueDO();

void init_JumpHeightModifyingActorValueDO()
{
    BGSDefaultObject_ctor(JumpHeightModifyingActorValueDO, "JumpHeighModifyingActorValueDO", 0x62, "Multiplies the actor's jump height");
    atexit_atonexit(atexit_JumpHeightModifyingActorValueDO);
}
}   // namespace ns_init_JumpHeightModifyingActorValueDO

// @f4 0x142a55710  shared/ai/ActorDefShared.cpp:21
namespace ns_init_KeywordActorTypeDogDO_SC {
extern unsigned char KeywordActorTypeDogDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordActorTypeDogDO_SC();

void init_KeywordActorTypeDogDO_SC()
{
    BGSDefaultObject_ctor(KeywordActorTypeDogDO_SC, "KeywordActorTypeDog_DO", 4, "This identifies an actor that is a dog.");
    atexit_atonexit(atexit_KeywordActorTypeDogDO_SC);
}
}   // namespace ns_init_KeywordActorTypeDogDO_SC

// @f4 0x142a55750  shared/ai/ActorDefShared.cpp:23
extern unsigned char KeywordPlayerCanStimpak[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordPlayerCanStimpak();

void init_KeywordPlayerCanStimpak()
{
    BGSDefaultObject_ctor(KeywordPlayerCanStimpak, "KeywordPlayerCanStimpak", 4, "This identifies an actor that can get a stimpak from the player when in bleedout.");
    atexit_atonexit(atexit_KeywordPlayerCanStimpak);
}

// @f4 0x142a55790  shared/ai/ActorDefShared.cpp:40
namespace ns_init_KeywordRoboticsExpertCommandMode {
extern unsigned char KeywordRoboticsExpertCommandMode[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordRoboticsExpertCommandMode();

void init_KeywordRoboticsExpertCommandMode()
{
    BGSDefaultObject_ctor(KeywordRoboticsExpertCommandMode, "KeywordRoboticsExpertCommandMode_DO", 4, "This actor is in Robotics Expert Command Mode.");
    atexit_atonexit(atexit_KeywordRoboticsExpertCommandMode);
}
}   // namespace ns_init_KeywordRoboticsExpertCommandMode

// @f4 0x142a557d0  shared/ai/ActorDefShared.cpp:22
namespace ns_init_NoPathFailureWarpingKeyword_SC {
extern unsigned char NoPathFailureWarpingKeyword_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_NoPathFailureWarpingKeyword_SC();

void init_NoPathFailureWarpingKeyword_SC()
{
    BGSDefaultObject_ctor(NoPathFailureWarpingKeyword_SC, "NoPathFailureWarping_DO", 4, "This disables path failure warping.");
    atexit_atonexit(atexit_NoPathFailureWarpingKeyword_SC);
}
}   // namespace ns_init_NoPathFailureWarpingKeyword_SC

// @f4 0x142a55810  shared/ai/ActorDefShared.cpp:31
namespace ns_init_PerkGrenadeTrajectoryObject_DO {
extern unsigned char PerkGrenadeTrajectoryObject_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PerkGrenadeTrajectoryObject_DO();

void init_PerkGrenadeTrajectoryObject_DO()
{
    BGSDefaultObject_ctor(PerkGrenadeTrajectoryObject_DO, "PerkGrenadeTrajectoryObject_DO", 0x24, "The object used for the grenade trajectory perk");
    atexit_atonexit(atexit_PerkGrenadeTrajectoryObject_DO);
}
}   // namespace ns_init_PerkGrenadeTrajectoryObject_DO

// @f4 0x142a55850  shared/ai/ActorDefShared.cpp:32
namespace ns_init_PerkGrenadeTrajectoryShader_DO {
extern unsigned char PerkGrenadeTrajectoryShader_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PerkGrenadeTrajectoryShader_DO();

void init_PerkGrenadeTrajectoryShader_DO()
{
    BGSDefaultObject_ctor(PerkGrenadeTrajectoryShader_DO, "PerkGrenadeTrajectoryShader_DO", 0x58, "The effect shader used for the grenade trajectory perk");
    atexit_atonexit(atexit_PerkGrenadeTrajectoryShader_DO);
}
}   // namespace ns_init_PerkGrenadeTrajectoryShader_DO

// @f4 0x142bb7fe0
namespace ns_atexit_ActionGunChange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionGunChange;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionGunChange() { BGSDefaultObject_dtor(&ActionGunChange); }
}   // namespace ns_atexit_ActionGunChange

// @f4 0x142bb7ff0
namespace ns_atexit_ActionSwimStart {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionSwimStart;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionSwimStart() { BGSDefaultObject_dtor(&ActionSwimStart); }
}   // namespace ns_atexit_ActionSwimStart

// @f4 0x142bb8000
namespace ns_atexit_ActionSwimStop {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionSwimStop;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionSwimStop() { BGSDefaultObject_dtor(&ActionSwimStop); }
}   // namespace ns_atexit_ActionSwimStop

// @f4 0x142bb8010
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Chargen3rdPersonCamera;
void BGSDefaultObject_dtor(void *object);

void atexit_Chargen3rdPersonCamera() { BGSDefaultObject_dtor(&Chargen3rdPersonCamera); }

// @f4 0x142bb8020
namespace ns_atexit_JumpHeightModifyingActorValueDO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JumpHeightModifyingActorValueDO;
void BGSDefaultObject_dtor(void *object);

void atexit_JumpHeightModifyingActorValueDO() { BGSDefaultObject_dtor(&JumpHeightModifyingActorValueDO); }
}   // namespace ns_atexit_JumpHeightModifyingActorValueDO

// @f4 0x142bb8030
namespace ns_atexit_KeywordActorTypeDogDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordActorTypeDogDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordActorTypeDogDO_SC() { BGSDefaultObject_dtor(&KeywordActorTypeDogDO_SC); }
}   // namespace ns_atexit_KeywordActorTypeDogDO_SC

// @f4 0x142bb8040
namespace ns_atexit_KeywordPlayerCanStimpak {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlayerCanStimpak;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordPlayerCanStimpak() { BGSDefaultObject_dtor(&KeywordPlayerCanStimpak); }
}   // namespace ns_atexit_KeywordPlayerCanStimpak

// @f4 0x142bb8050
namespace ns_atexit_KeywordRoboticsExpertCommandMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordRoboticsExpertCommandMode;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordRoboticsExpertCommandMode() { BGSDefaultObject_dtor(&KeywordRoboticsExpertCommandMode); }
}   // namespace ns_atexit_KeywordRoboticsExpertCommandMode

// @f4 0x142bb8060
namespace ns_atexit_NoPathFailureWarpingKeyword_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoPathFailureWarpingKeyword_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_NoPathFailureWarpingKeyword_SC() { BGSDefaultObject_dtor(&NoPathFailureWarpingKeyword_SC); }
}   // namespace ns_atexit_NoPathFailureWarpingKeyword_SC

// @f4 0x142bb8070
namespace ns_atexit_PerkGrenadeTrajectoryObject_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkGrenadeTrajectoryObject_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_PerkGrenadeTrajectoryObject_DO() { BGSDefaultObject_dtor(&PerkGrenadeTrajectoryObject_DO); }
}   // namespace ns_atexit_PerkGrenadeTrajectoryObject_DO

// @f4 0x142bb8080
namespace ns_atexit_PerkGrenadeTrajectoryShader_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkGrenadeTrajectoryShader_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_PerkGrenadeTrajectoryShader_DO() { BGSDefaultObject_dtor(&PerkGrenadeTrajectoryShader_DO); }
}   // namespace ns_atexit_PerkGrenadeTrajectoryShader_DO
