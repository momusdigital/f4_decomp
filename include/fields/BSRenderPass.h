#pragma once
// The members of BSRenderPass by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSRenderPass
{
    void *pCommandBuffer;   // 0x00
    void *pShader;   // 0x08
    void *pShaderProperty;   // 0x10
    void *pGeometry;   // 0x18
    void *pInstanceGroupPass;   // 0x20
    void *pDebrisInstanceGroupPass_m_pObject;   // 0x28
    void *ppSceneLights;   // 0x30
    void *pNext;   // 0x38
    void *pPassGroupNext;   // 0x40
    unsigned int uiPassEnum;   // 0x48
    unsigned char eAccumulationHint;   // 0x4c
    unsigned char ucExtraParam;   // 0x4d
    unsigned char ucLODMode;   // 0x4e
    bool bFirstPerson;   // 0x4f
    unsigned char ucNumLights;   // 0x50
    char pad51[0x7];
};
}
