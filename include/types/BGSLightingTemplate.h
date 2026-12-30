// BGSLightingTemplate: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/BGSDirectionalAmbientLightingColors.h"
#include "types/INTERIOR_DATA.h"

class BGSGodRays;
class TESFile;

class NiColor;
class BGSLightingTemplate : public TESForm
{
public:
    virtual ~BGSLightingTemplate();
    unsigned int GetDataDirectionalZ();
    float GetDataFogHighNearColorScale();
    float GetDataFogHighFarColorScale();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    INTERIOR_DATA Data;   // 0x20
    BGSGodRays *pGodRays;   // 0xb0
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors;   // 0xb8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetDataAmbient();
    void GetDataAmbientColor(NiColor &);
    void SetDataAmbient(unsigned int);
    unsigned int GetDataDirectional();
    void GetDataDirectionalColor(NiColor &);
    void SetDataDirectional(unsigned int);
    unsigned int GetDataDirectionalXY();
    void SetDataDirectionalXY(unsigned int);
    void SetDataDirectionalZ(unsigned int);
    float GetDataDirectionalFade();
    void SetDataDirectionalFade(float);
    unsigned int GetDataFogNear();
    unsigned int GetDataFogFar();
    unsigned int GetDataFogHighNear();
    unsigned int GetDataFogHighFar();
    void GetDataFogColorNear(NiColor &);
    void GetDataFogColorFar(NiColor &);
    void GetDataFogColorHighNear(NiColor &);
    void GetDataFogColorHighFar(NiColor &);
    void SetDataFogNear(unsigned int);
    void SetDataFogFar(unsigned int);
    void SetDataFogHighNear(unsigned int);
    void SetDataFogHighFar(unsigned int);
    float GetDataFogNearColorScale();
    float GetDataFogFarColorScale();
    void SetDataFogNearColorScale(float);
    void SetDataFogFarColorScale(float);
    void SetDataFogHighNearColorScale(float);
    void SetDataFogHighFarColorScale(float);
    float GetDataFogNearPlane();
    void SetDataFogNearPlane(float);
    float GetDataFogFarPlane();
    void SetDataFogFarPlane(float);
    float GetDataFogHeightMid();
    void SetDataFogHeightMid(float);
    float GetDataFogHeightRange();
    void SetDataFogHeightRange(float);
    float GetDataFogFarHeightMid();
    void SetDataFogFarHeightMid(float);
    float GetDataFogFarHeightRange();
    void SetDataFogFarHeightRange(float);
    float GetDataFogPower();
    void SetDataFogPower(float);
    float GetDataFogClamp();
    void SetDataFogClamp(float);
    float GetDataFogHighDensityScale();
    void SetDataFogHighDensityScale(float);
    float GetDataClipDist();
    void SetDataClipDist(float);
    float GetDataLightFadeStart();
    void SetDataLightFadeStart(float);
    float GetDataLightFadeEnd();
    void SetDataLightFadeEnd(float);
    unsigned int GetDataDirectionalAmbientColor(int) const;
    float GetDataAmbientFresnel() const;
};   // 0xd8
