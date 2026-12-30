// Functions of game/interface/menus/LooksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140b42800  game/interface/menus/LooksMenu.cpp:2500
extern BSFixedString BodyCameraRotationSC;     // BodyCameraRotationSC
extern const float real_3f800000;       // 1.0f

class IAnimationGraphManagerHolder
{
public:
    virtual void v00(); virtual void NotifyAnimationGraphImpl(); virtual void EventSuccessfullyProcessed(); virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl(); virtual void SetAnimationGraphManagerImpl(); virtual void PopulateGraphNodesToTarget(); virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables(); virtual void SetupAnimEventSinks(); virtual void DoFailedToLoadGraph(); virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager(); virtual void PostChangeAnimationManager(); virtual void ShouldUpdateAnimation(); virtual void GetGraphVariableCacheSize();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual bool GetGraphVariableFloat(const BSFixedString& asVariable, float& afOut) const;
    bool SetGraphVariable(const BSFixedString& asVariable, float afValue);
};

class PlayerCharacter
{
public:
    char pad00[0x1a];
    unsigned char formType;                 // 0x1a
    char pad1b[0x48 - 0x1b];
    IAnimationGraphManagerHolder animGraphHolder;   // 0x48
};

extern PlayerCharacter* LooksMenuUtils_pTarget1;

class LooksMenu
{
protected:
    void MoveAroundBody(float aDelta);
public:
    void MoveHead(float dx, float dy);
};

// src: PC_PDB_2019 0x140b42800
void LooksMenu::MoveAroundBody(float aDelta)
{
    PlayerCharacter* player = LooksMenuUtils_pTarget1->formType == 0x41 ? LooksMenuUtils_pTarget1 : 0;
    float frotation;
    player->animGraphHolder.GetGraphVariableFloat(BodyCameraRotationSC, frotation);
    frotation += aDelta;
    if (frotation > real_3f800000)
        frotation = real_3f800000;
    else if (frotation < 0.0f)
        frotation = 0.0f;
    player->animGraphHolder.SetGraphVariable(BodyCameraRotationSC, frotation);
}

// @f4 0x140b42890  game/interface/menus/LooksMenu.cpp:2515
extern float LooksMenuUtils_HeadTrackYaw;
extern float LooksMenuUtils_HeadTrackPitch;
extern float fLooksMenuHeadTrackYawMax_uValue_str;
extern float fLooksMenuHeadTrackYawMin_uValue_str;
extern float fLooksMenuHeadTrackPitchMax_uValue_str;
extern float fLooksMenuHeadTrackPitchMin_uValue_str;

void LooksMenu_UpdateLookTarget();

void LooksMenu::MoveHead(float aDeltaYaw, float aDeltaPitch)
{
    float x = LooksMenuUtils_HeadTrackYaw - aDeltaYaw;
    float y = LooksMenuUtils_HeadTrackPitch + aDeltaPitch;
    LooksMenuUtils_HeadTrackYaw = x;
    LooksMenuUtils_HeadTrackPitch = y;
    if (x > fLooksMenuHeadTrackYawMax_uValue_str)
        LooksMenuUtils_HeadTrackYaw = fLooksMenuHeadTrackYawMax_uValue_str;
    else if (x < fLooksMenuHeadTrackYawMin_uValue_str)
        LooksMenuUtils_HeadTrackYaw = fLooksMenuHeadTrackYawMin_uValue_str;
    if (y > fLooksMenuHeadTrackPitchMax_uValue_str)
        LooksMenuUtils_HeadTrackPitch = fLooksMenuHeadTrackPitchMax_uValue_str;
    else if (y < fLooksMenuHeadTrackPitchMin_uValue_str)
        LooksMenuUtils_HeadTrackPitch = fLooksMenuHeadTrackPitchMin_uValue_str;
    LooksMenu_UpdateLookTarget();
}
