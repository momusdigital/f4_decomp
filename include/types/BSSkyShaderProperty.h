// BSSkyShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/BSShaderProperty.h"

class BSFixedString;
class BSGeometry;
class BSShaderAccumulator;
class NiRTTI;
class NiStream;
class NiTexture;

class NiCloningProcess;
class BSSkyShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSSkyShaderProperty();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SaveBinary(NiStream &);
    virtual void PostLinkObject(NiStream &);
    virtual void *GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    void SetTextureFile(const BSFixedString &);
    void SetTexture(unsigned int, NiTexture *);

    NiColorA VertexColor;   // 0x70
    NiPointer<NiTexture> spTexture[3];   // 0x80
    BSFixedString TextureFilename;   // 0x98
    float fBlendValue;   // 0xa0
    unsigned short usCloudLayer;   // 0xa4
    bool bFadeSecondTexture;   // 0xa6
    int SkyObjectType;   // 0xa8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSSkyShaderProperty *, NiCloningProcess &);
    void SetSkyObjectType(int);
    bool GetVCOnly() const;
};   // 0xb0
