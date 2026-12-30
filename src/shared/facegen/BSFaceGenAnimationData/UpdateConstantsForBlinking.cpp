#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;

extern SettingT<GameSettingCollection> fBlinkDownTime;   // fBlinkDownTime
extern SettingT<GameSettingCollection> fBlinkUpTime;   // fBlinkUpTime
extern SettingT<GameSettingCollection> fBlinkDelayMin;   // fBlinkDelayMin
extern SettingT<GameSettingCollection> fBlinkDelayMax;   // fBlinkDelayMax
extern bool bConstantsAllowForBlinking;   // blinking is possible with the present settings

// src: reasoned name (the handler BSFaceGenAnimationData::InitSDM installs for fBlinkDelayMin and fBlinkDelayMax)
void OnBlinkDelayChanged(const Setting& setting)
{
    bConstantsAllowForBlinking = fBlinkDownTime.Float() > 0.0f && fBlinkUpTime.Float() > 0.0f &&
        fBlinkDelayMin.Float() > 0.0f && fBlinkDelayMax.Float() >= fBlinkDelayMin.Float();
}
