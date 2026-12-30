// BSImagespaceShaderLensFlare: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSImagespaceShader.h"
#include "types/ImageSpaceShaderParam.h"
#include "types/ImageSpaceTexture.h"

struct BSLensFlareSpriteData;
class BSLight;
class NiCamera;
class NiTexture;

class BSLensFlareRenderData;
class BSImagespaceShaderLensFlare : public BSImagespaceShader
{
public:
    virtual ~BSImagespaceShaderLensFlare();
    static void QueueLight(BSLight *);
    static void RenderLensFlare(const NiCamera &);
    static void SetupVisLightData(const NiCamera &);
    static void InitLensFlare();
    bool SetupLensFlare(const NiCamera &, const BSLight *);
    void SetupLensFlareSprite(const BSLensFlareSpriteData &, const NiPointer<NiTexture>, bool, unsigned int, unsigned int);
    static void RenderLensFlareSprite(const NiCamera &, BSImagespaceShaderLensFlare *, const BSLight *);
    static void RestoreRenderState();

    ImageSpaceShaderParam Param;   // 0x240
    ImageSpaceTexture RenderTarget;   // 0x2d0
    ImageSpaceTexture LensFlareSampler;   // 0x2f8
    ImageSpaceTexture DepthSampler;   // 0x320
    float fAngle;   // 0x348
    float fLensFlareAlignment;   // 0x34c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void ShutdownLensFlare();
    static void SetSolarLensFlareDO(BSLensFlareRenderData *);
    void SetupStaticParameters();
};   // 0x350
