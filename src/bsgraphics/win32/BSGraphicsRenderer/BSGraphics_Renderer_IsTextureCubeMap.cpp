#include "f4_common.h"

struct TextureInfo {
    uint8_t type; // +0x0
    uint32_t dimension; // +0x4
    unsigned char permtail[12]; // +0x8
    __forceinline TextureInfo(const TextureInfo& rhs_) { type = rhs_.type; dimension = rhs_.dimension; memcpy(permtail, rhs_.permtail, sizeof(permtail)); }
    TextureInfo() {}
    ~TextureInfo() throw() {}
};

struct ID3D11ShaderResourceView {
    void** vtable;
};

struct Texture {
    ID3D11ShaderResourceView* pSRView;
    ~Texture() throw() {}
};

struct NiTexture {
    uint8_t pad0[0x38];
    Texture* textureData;
    __forceinline Texture* GetTextureData() const { return textureData; }
    __forceinline NiTexture& operator=(const NiTexture& rhs_) { textureData = rhs_.textureData; memcpy(pad0, rhs_.pad0, sizeof(pad0)); return *this; }
};

typedef void (*GetDescFunction)(ID3D11ShaderResourceView*, TextureInfo*);

bool BSGraphics_Renderer_IsTextureCubeMap(void* self, NiTexture* apTexture)
{
    __declspec(align(8)) Texture* __restrict data;
    data = apTexture ? apTexture->GetTextureData() : nullptr;
    if (data && (&data->pSRView)[0]) {
        __declspec(align(16)) TextureInfo kSRVDesc;
        ((GetDescFunction)data->pSRView->vtable[8])((&data->pSRView)[0], &kSRVDesc);
        return kSRVDesc.dimension == 9;
    }
    return false;
}
