#pragma once
// The members of BSScaleformExternalTexture by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSScaleformExternalTexture
{
    void *spGamebryoTexture_m_pObject;   // 0x00
    unsigned int uiRenderTarget;   // 0x08
    char pad0c[0x4];
    void *TexturePath_pData;   // 0x10
};
}
