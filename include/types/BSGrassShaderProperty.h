// BSGrassShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSLightingShaderProperty.h"
#include "types/BSShaderPropertyLightData.h"

class BSFixedString;
class BSRenderPass;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    virtual ~BSGrassShaderProperty();
    virtual int QClampMode() const;
    virtual void SetClampMode(int);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void PostLinkObject(NiStream &);
    static void SetFadeParameters(float, float, float, float);
    void SetTextureFile(const BSFixedString &);

    BSFixedString TextureFilename;   // 0xe8
    int TextureClampMode;   // 0xf0
    float fWavePeriod;   // 0xf4
    float fPreviousTimer;   // 0xf8
    BSRenderPass *pDepthRenderPass;   // 0x100
    BSShaderPropertyLightData kLightData;   // 0x108
    __declspec(align(8)) uint8_t kDepthRenderPassList[0x8];   // BSShaderProperty::RenderPassArray, 0x130

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSGrassShaderProperty *, NiCloningProcess &);
    void SetWavePeriod(float);
};   // 0x138
