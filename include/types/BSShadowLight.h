// BSShadowLight: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/NiRect.h"
#include "types/BSLight.h"

class BSCullingGroup;
class NiCamera;
class NiFrustumPlanes;

class BSShadowLight : public BSLight
{
public:
    virtual ~BSShadowLight();
    virtual bool GetIsFrustumLight() const;
    virtual bool GetIsDirectionalLight() const;
    virtual bool GetIsParabolicLight() const;
    virtual bool GetIsDualParabolicLight() const;
    virtual void Accumulate(BSCullingGroup *);
    virtual void Render(unsigned int);
    virtual void SetShadowMapCount(unsigned int);
    virtual unsigned int GetPassExtraParam(unsigned int) const;
    virtual bool GetNeedsClipPlanes() const;
    virtual bool UpdateCamerasI(const NiCamera *);
    virtual bool GetIsShadowLight() const;
    bool UpdateCameras(const NiCamera *);
    void QClipPlanes(unsigned int, NiFrustumPlanes &) const;
    void SetGodrayEmitter(bool);
    bool QIsGodrayEmitter() const;
    float QGodrayIntensity() const;
    void SetGodrayNearClipDistance(float);

    unsigned int uiShadowMapCount;   // 0x190
    __declspec(align(8)) uint8_t lShadowMapData[0x18];   // BSTArray<BSShadowLight::ShadowMapData,BSTArrayHeapAllocator>, 0x198
    unsigned int uiMaskIndex;   // 0x1b0
    unsigned int uiAccumulationIndex;   // 0x1b4
    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> kSceneAccumA;   // 0x1b8
    float fShadowBias;   // 0x1d0
    bool bVolumetricLight;   // 0x1d4
    float fVolumetricLightIntensity;   // 0x1d8
    bool bIsGodrayEmitter;   // 0x1dc
    float fGodrayIntensity;   // 0x1e0
    float fGodrayNearClipDistance;   // 0x1e4
    unsigned int uiGodrayGridResolution;   // 0x1e8
    NiRect<unsigned int> kProjectedBoundingBox;   // 0x1ec

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QMapCount() const;
    int QShadowMap(unsigned int) const;
    void SetGodrayIntensity(float);
    float QGodrayNearClipDistance() const;
    void SetGodrayGridResolution(unsigned int);
    unsigned int QGodrayGridResolution() const;
};   // 0x200
