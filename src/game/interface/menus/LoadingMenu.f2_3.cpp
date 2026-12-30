// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiCamera.h"
#include "types/LoadingMenu.h"

// @f4 0x14129aef0  shared/misc/GlobalFunc.h:138
extern float fLoadingModel_MaxScreenThresholdY_uValue_str;



struct SceneNode
{
    uint8_t unk00[0x1b0];
    const NiCamera* pCamera;
};

struct SceneHolder
{
    const SceneNode* pNode;
};

struct LoadingEvalLambda
{
    const NiPoint3& rPosition;
    const LoadingMenu& rCameraData;
    const SceneHolder& rScene;

    int operator()(float afValue) const
    {
        NiPoint3 kOffset = { 0.0f, 0.0f, (afValue - rCameraData.VerticalBound) + rCameraData.VerticalBoundOffset };
        float fPz = kOffset.z + rPosition.z;
        float fPy = kOffset.y + rPosition.y;
        float fPx = kOffset.x + rPosition.x;
        float fX = 0.0f;
        float fY = 0.0f;
        NiPoint3 kPt;
        kPt.z = fPz;
        kPt.x = fPx;
        kPt.y = fPy;
        rScene.pNode->pCamera->WorldPtToScreenPtNoClip(kPt, fX, fY, 1e-5f);

        if (fY >= fLoadingModel_MaxScreenThresholdY_uValue_str)
            return (fY > fLoadingModel_MaxScreenThresholdY_uValue_str) ? 1 : 0;
        return -1;
    }
};

// src: PC_PDB_2019 0x14129aef0
float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingEvalLambda& arEval)
{
    while (aMax - aMin > aGranularity)
    {
        float fMid = (aMin + aMax) * 0.5f;
        int iCmp = arEval(fMid);
        if (iCmp < 0)
        {
            aMin = fMid;
        }
        else if (iCmp > 0)
        {
            aMax = fMid;
        }
        else
        {
            aMax = fMid;
            aMin = fMid;
        }
    }
    return (aMin + aMax) * 0.5f;
}
