// Functions of bsshader/BSShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <string.h>
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/ID3D11Buffer.h"
#include "types/D3D11_MAPPED_SUBRESOURCE.h"
#include "types/ID3D11DeviceContext.h"
#include "shared/BSShader.h"

// @f4 0x142890fe0  bsshader/BSShader.cpp:354
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};





namespace BSGraphics {
    void CheckCurrentThread();

    struct RendererContext {
        unsigned char pad000[8];
        ID3D11Buffer* pConstantBuffers[(0x1b50 - 8) / 8];   // 0x8, one per size in 16-byte rows
        ID3D11Buffer* pCurrentConstantBuffer;              // 0x1b50
    };
}

extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

namespace BSSkin {
    class Instance : public NiRefObject {
    public:
        unsigned char pad010[0x38 - 0x10];
        unsigned int uiBoneCount;           // 0x38
        unsigned char pad03c[0x58 - 0x3c];
        BSSpinLock kLock;                   // 0x58
        unsigned char pad060[0xa0 - 0x60];
        const void* pBoneMatrices;          // 0xa0
        const void* pPrevBoneMatrices;      // 0xa8
    };
}


class BSGeometry : public NiAVObject {
public:
    unsigned char kModelBound[0x10];             // 0x120
    void* spProperties[2];                       // 0x130
    NiPointer<BSSkin::Instance> spSkinInstance;  // 0x140
};


// The renderer's constant-group steps, inline in the game (each checks the render thread first); names after the
// community's BSGraphics::Renderer names (GetShaderConstantGroup, FlushConstantGroup, ApplyConstantGroupVS).
namespace {
// One mapped constant buffer of the renderer context: the context's current-buffer slot and the mapped data.
struct ConstantGroup
{
    ID3D11Buffer** ppBuffer;
    void* pData;
};

inline ConstantGroup GetConstantGroup(unsigned int auiRows)
{
    BSGraphics::CheckCurrentThread();
    BSGraphics::RendererContext* pContext = BSGraphics_pCurContext;
    ConstantGroup kGroup;
    kGroup.ppBuffer = &pContext->pCurrentConstantBuffer;
    *kGroup.ppBuffer = pContext->pConstantBuffers[auiRows];
    D3D11_MAPPED_SUBRESOURCE kMapped;
    BSGraphics_pContext->Map(*kGroup.ppBuffer, 0, 4, 0, &kMapped);
    kGroup.pData = kMapped.pData;
    return kGroup;
}

inline void FlushConstantGroup(const ConstantGroup& arGroup)
{
    BSGraphics::CheckCurrentThread();
    if (*arGroup.ppBuffer)
        BSGraphics_pContext->Unmap(*arGroup.ppBuffer, 0);
}

inline void ApplyConstantGroupVS(const ConstantGroup& arGroup, unsigned int auiSlot)
{
    BSGraphics::CheckCurrentThread();
    BSGraphics_pContext->VSSetConstantBuffers(auiSlot, 1, arGroup.ppBuffer);
}
}

// src: PC_PDB_2019 0x142890fe0
void BSShader::FlushBoneMatrices(const BSGeometry& arGeometry)
{
    MemoryContextScope kContext(0x18);
    BSSkin::Instance* pSkin = arGeometry.spSkinInstance;
    unsigned int uiBones = pSkin->uiBoneCount;
    if (uiBones) {
        BSAutoLock<BSSpinLock>(pSkin->kLock);   // a temporary: the game takes the lock and lets it go at once
        ConstantGroup kBones = GetConstantGroup(uiBones * 3);
        memcpy_s(kBones.pData, uiBones * 3 * sizeof(float[4]), pSkin->pBoneMatrices, uiBones * 3 * sizeof(float[4]));
        FlushConstantGroup(kBones);
        ApplyConstantGroupVS(kBones, 10);
        ConstantGroup kPrevBones = GetConstantGroup(uiBones * 3 + 1);
        memcpy_s(kPrevBones.pData, uiBones * 3 * sizeof(float[4]), pSkin->pPrevBoneMatrices, uiBones * 3 * sizeof(float[4]));
        FlushConstantGroup(kPrevBones);
        ApplyConstantGroupVS(kPrevBones, 9);
    }
}
