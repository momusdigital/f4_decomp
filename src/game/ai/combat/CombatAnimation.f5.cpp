// Functions of game/ai/combat/CombatAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "types/BGSAction.h"
#include "types/ActionOutput.h"

// @f4 0x140ffa890  game/ai/combat/CombatAnimation.cpp:466
namespace ns_CombatMovementAnimation_ctor {
template<class T> class NiPointer {public:T* ptr;};
class ActionInput {
public:
    struct Data {union {float fData;int iData;unsigned int uiData;};Data():fData(0) {}};
    enum ACTIONPRIORITY {};
    virtual ~ActionInput();
    NiPointer<TESObjectREFR> spRef,spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
};
class TESIdleForm;
class BGSActionData:public ActionInput,public ActionOutput {public:unsigned int uiFlags;};
class TESActionData:public BGSActionData {};
template<class T> struct __declspec(align(8)) BSScrapArray {unsigned char storage[32];};
namespace AnimationSystemUtils {class UtilsClipData;}
class NiPoint3 {
public:
    float x,y,z;
    float UnitizeGetLength();
    float GetZAngleFromVector()const;
};
float GetAngleDelta(float first,float second);
enum COMBAT_DIRECTION {};
class CombatUtilities {public:static COMBAT_DIRECTION GetCombatDirection(float angle);};
class CombatAnimation {
public:
    enum ANIM {};
    enum STATE {};
    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
    CombatAnimation(Actor*,ANIM,ActionInput::Data);
};
class CombatMovementAnimation:public CombatAnimation {
public:
    NiPoint3 MovementVector,EndLocation;
    float fMovementDirection,fMovementDistance;
    CombatMovementAnimation(Actor* actor,ANIM anim,const NiPoint3& movement);
};
// src: PC_PDB_2019 0x140ffa890
CombatMovementAnimation::CombatMovementAnimation(Actor* apActor,ANIM aeAnim,const NiPoint3& arMovementVector)
    :CombatAnimation(apActor,aeAnim,ActionInput::Data()),MovementVector(arMovementVector) {
    NiPoint3* vector=&MovementVector;
    fMovementDistance=vector->UnitizeGetLength();
    float direction=0;
    if(vector->x!=0 || vector->y!=0)direction=vector->GetZAngleFromVector();
    fMovementDirection=direction;
    float heading=static_cast<Actor*>(ActionData.spRef.ptr)->GetAimHeading();
    ActionData.ActionData.iData=CombatUtilities::GetCombatDirection(GetAngleDelta(heading,direction));
}
}   // namespace ns_CombatMovementAnimation_ctor
