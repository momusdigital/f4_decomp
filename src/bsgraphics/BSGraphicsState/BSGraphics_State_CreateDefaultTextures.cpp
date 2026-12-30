#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"

extern __declspec(thread) uint32_t etMemContextS;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int minimum, unsigned int limit);
}

namespace BSGraphics {
class Texture;
enum Usage { UsageDefault = 0 };
enum Format { FormatRGBA8UNorm = 28 };
class Renderer {
public:
    Texture* CreateTextureFromBuffer(unsigned width, unsigned height, char* pixels,
        bool, bool, Usage usage, Format format, bool);
};
extern Renderer gRenderer;
}

class NiTexture : public NiRefObject {
public:
    static NiTexture* CreateEmpty(const BSFixedString& name, bool, bool);
    unsigned char beforeRendererTexture[0x28];
    BSGraphics::Texture* rendererTexture;
};

namespace BSGraphics {
class State {
public:
    void CreateDefaultTextures();
    unsigned char beforeDefaultTextures[0xb8];
    NiPointer<NiTexture> pDefaultTextureBlack;
    NiPointer<NiTexture> pDefaultTextureWhite;
    NiPointer<NiTexture> pDefaultTextureGrey;
    NiPointer<NiTexture> pDefaultHeightMap;
    NiPointer<NiTexture> pDefaultReflectionCubeMap;
    NiPointer<NiTexture> pDefaultFaceDetailMap;
    NiPointer<NiTexture> pDefaultHighFreqNormalMap;
    NiPointer<NiTexture> pDefaultTexEffectMap;
    NiPointer<NiTexture> pDefaultTextureWhiteNoiseMap;
    NiPointer<NiTexture> pDefaultTextureWhiteNoiseMapSmall;
    NiPointer<NiTexture> pDefaultTextureNormalMap;
    NiPointer<NiTexture> pDefaultTextureDiffuseMap;
    NiPointer<NiTexture> pDefaultSplineMap;
    NiPointer<NiTexture> pDefaultTextureDissolvePattern;
};
}

namespace {
class ScopedMemoryContext {
public:
    ScopedMemoryContext(uint32_t value)
        : previous(etMemContextS) { etMemContextS = value; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    uint32_t previous;
};

__forceinline void assignTexture(NiPointer<NiTexture>& slot, NiTexture* texture)
{
    NiTexture* old = slot.m_pObject;
    if (old == texture)
        return;
    if (texture)
        texture->IncRefCount();
    slot.m_pObject = texture;
    if (old)
        old->DecRefCount();
}

inline void setGrey(char*& pixel, unsigned int level)
{
    *pixel++ = static_cast<char>(level);
    *pixel++ = static_cast<char>(level);
    *pixel++ = static_cast<char>(level);
    *pixel++ = static_cast<char>(level);
}

template<unsigned Side>
inline void fillPattern(char* pixels, const unsigned* levels)
{
    for (unsigned row = 0; row < Side; ++row) {
        for (unsigned col = 0; col < Side; ++col) {
            unsigned level = levels[row * Side + col];
            setGrey(pixels, level);
        }
    }
}

__forceinline void upload(NiPointer<NiTexture>& slot, NiTexture* texture,
                          const MemoryManager::AutoScrapBuffer& buffer, unsigned int side)
{
    using namespace BSGraphics;
    texture->rendererTexture = gRenderer.CreateTextureFromBuffer(side, side,
        static_cast<char*>(buffer.pPtr), false, false, UsageDefault, FormatRGBA8UNorm, false);
    assignTexture(slot, texture);
}

}

// src: PC_PDB_2019 0x141d21b90
void BSGraphics::State::CreateDefaultTextures()
{
    ScopedMemoryContext tempMemContext20(0x40);
    // Each ordered-dither threshold is copied into all four channels.
    unsigned int ditherpattern[64] = {
         0, 32,  8, 40,  2, 34, 10, 42,
        48, 16, 56, 24, 50, 18, 58, 26,
        12, 44,  4, 36, 14, 46,  6, 38,
        60, 28, 52, 20, 62, 30, 54, 22,
         3, 35, 11, 43,  1, 33,  9, 41,
        51, 19, 59, 27, 49, 17, 57, 25,
        15, 47,  7, 39, 13, 45,  5, 37,
        63, 31, 55, 23, 61, 29, 53, 21
    };
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_WhiteNoiseMapSmall"), false, false);
        MemoryManager::AutoScrapBuffer buffer(8 * 8 * 4, 8);
        fillPattern<8>(static_cast<char*>(buffer.pPtr), ditherpattern);
        upload(pDefaultTextureWhiteNoiseMapSmall, texture, buffer, 8);
    }
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_WhiteNoiseMap"), false, false);
        MemoryManager::AutoScrapBuffer buffer(128 * 128 * 4, 8);
        char* pixel = static_cast<char*>(buffer.pPtr);
        for (size_t row = 0; row < 128; ++row)
            for (size_t col = 0; col < 128; ++col)
                setGrey(pixel, BSRandom::UnsignedInt(0, 256));
        upload(pDefaultTextureWhiteNoiseMap, texture, buffer, 128);
    }
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_NormalMap"), false, false);
        MemoryManager::AutoScrapBuffer buffer(4, 8);
        *static_cast<unsigned int*>(buffer.pPtr) = 0xffff8080;
        upload(pDefaultTextureNormalMap, texture, buffer, 1);
    }
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_DiffuseMap"), false, false);
        MemoryManager::AutoScrapBuffer buffer(4, 8);
        *static_cast<unsigned int*>(buffer.pPtr) = 0xffff0080;
        upload(pDefaultTextureDiffuseMap, texture, buffer, 1);
    }
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_Black"), false, false);
        MemoryManager::AutoScrapBuffer buffer(4, 8);
        *static_cast<unsigned int*>(buffer.pPtr) = 0xff000000;
        upload(pDefaultTextureBlack, texture, buffer, 1);
    }
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_White"), false, false);
        MemoryManager::AutoScrapBuffer buffer(4, 8);
        *static_cast<unsigned int*>(buffer.pPtr) = 0xffffffff;
        upload(pDefaultTextureWhite, texture, buffer, 1);
    }
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_Grey"), false, false);
        MemoryManager::AutoScrapBuffer buffer(4, 8);
        *static_cast<unsigned int*>(buffer.pPtr) = 0x80808080;
        upload(pDefaultTextureGrey, texture, buffer, 1);
    }
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_FaceDetailMap"), false, false);
        MemoryManager::AutoScrapBuffer buffer(4, 8);
        *static_cast<unsigned int*>(buffer.pPtr) = 0x40404040;
        upload(pDefaultFaceDetailMap, texture, buffer, 1);
    }
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_SplineMap"), false, false);
        MemoryManager::AutoScrapBuffer buffer(4, 8);
        *static_cast<unsigned int*>(buffer.pPtr) = 0xff808080;
        upload(pDefaultSplineMap, texture, buffer, 1);
    }
    unsigned int uipattern[16] = {
        0x00, 0x88, 0x22, 0xaa,
        0xcc, 0x44, 0xee, 0x66,
        0x33, 0xbb, 0x11, 0x99,
        0xff, 0x77, 0xdd, 0x55
    };
    {
        NiTexture* texture = NiTexture::CreateEmpty(BSFixedString("DefaultTexture_DissolvePattern"), false, false);
        MemoryManager::AutoScrapBuffer buffer(4 * 4 * 4, 8);
        fillPattern<4>(static_cast<char*>(buffer.pPtr), uipattern);
        upload(pDefaultTextureDissolvePattern, texture, buffer, 4);
    }
    assignTexture(pDefaultHeightMap, pDefaultTextureBlack.m_pObject);
    assignTexture(pDefaultTexEffectMap, pDefaultTextureBlack.m_pObject);
}
