#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;

extern SettingT<GameSettingCollection> fBlinkDownTime;   // fBlinkDownTime
extern SettingT<GameSettingCollection> fBlinkUpTime;   // fBlinkUpTime
extern SettingT<GameSettingCollection> fBlinkDelayMin;   // fBlinkDelayMin
extern SettingT<GameSettingCollection> fBlinkDelayMax;   // fBlinkDelayMax
extern bool bConstantsAllowForBlinking;   // blinking is possible with the present settings
extern float fBlinkUpTimeRecip;   // the speed that goes with fBlinkUpTime

// src: reasoned name (the handler BSFaceGenAnimationData::InitSDM installs for fBlinkUpTime)
void OnBlinkUpTimeChanged(const Setting& arSetting)
{
    const float time = arSetting.Float();
    fBlinkUpTimeRecip = time > 0.001f ? 1.0f / time : 0.0f;
    bConstantsAllowForBlinking = fBlinkDownTime.Float() > 0.0f && fBlinkUpTime.Float() > 0.0f &&
        fBlinkDelayMin.Float() > 0.0f && fBlinkDelayMax.Float() >= fBlinkDelayMin.Float();
}
