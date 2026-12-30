// BSShadowFrustumLight: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSShadowLight.h"

class BSFadeNode;
class NiCamera;
class NiLight;
class NiPoint3;

class BSShadowFrustumLight : public BSShadowLight
{
public:
    virtual ~BSShadowFrustumLight();
    virtual void SetLight(NiLight *);
    void UpdateCameraFocused(const NiPoint3 &, const NiPoint3 &, const NiCamera *);
    virtual bool UpdateCamerasI(const NiCamera *);

    float fNearClip;   // 0x200
    float fFarClip;   // 0x204
    BSFadeNode *pFocusObject;   // 0x208

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void QNearAndFarClip(float &, float &) const;
};   // 0x210
