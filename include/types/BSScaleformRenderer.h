// BSScaleformRenderer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSource.h"

struct SFRendererInitializedEvent;

class BSScaleformRenderer : public BSTEventSource<SFRendererInitializedEvent>
{
public:
    void Initialize();
    void BeginScene();
    void EndScene();
    void SetCurrentRenderTarget();
    void ClearRenderTargets();
    void *GetTextureManager() const;

    __declspec(align(8)) uint8_t spRenderer[0x8];   // Scaleform::Ptr<Scaleform::Render::Renderer2D>, 0x58
    __declspec(align(8)) uint8_t spRenderConfig[0x8];   // Scaleform::Ptr<Scaleform::Render::HAL>, 0x60
    __declspec(align(8)) uint8_t spTextureManager[0x8];   // Scaleform::Ptr<Scaleform::Render::TextureManager>, 0x68
    void *pRenderTargets[100];   // Scaleform::Render::RenderTarget *, 0x70
    bool bInitialized;   // 0x390

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void BeginFrame();
    void EndFrame();
    void LostDevice();
};   // 0x398
