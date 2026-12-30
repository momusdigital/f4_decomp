// BSWaterShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSShaderProperty.h"
#include "types/BSShaderPropertyLightData.h"
#include "types/NiPlane.h"

class BSGeometry;
class BSShaderAccumulator;
class BSWaterShaderMaterial;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSWaterShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSWaterShaderProperty();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void *GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    void *GetDebugRenderPasses(BSGeometry *);
    bool GetWaterFlag(unsigned int) const;
    void SetWaterFlag(unsigned int, bool);
    BSWaterShaderMaterial *QWaterShaderMaterial();
    const BSWaterShaderMaterial *QWaterShaderMaterial() const;

    unsigned int uiWaterFlags;   // 0x70
    unsigned int iStencilMask;   // 0x74
    NiPlane kWaterPlane;   // 0x78
    __declspec(align(8)) uint8_t kSimpleRenderPassArray[0x8];   // BSShaderProperty::RenderPassArray, 0x88
    __declspec(align(8)) uint8_t kRainOcclusionMapRenderPassList[0x8];   // BSShaderProperty::RenderPassArray, 0x90
    BSShaderPropertyLightData kLightData;   // 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSWaterShaderProperty *, NiCloningProcess &);
    void *GetSimpleRenderPassArray(BSGeometry *);
    bool QSSREnabled() const;
};   // 0xc0
