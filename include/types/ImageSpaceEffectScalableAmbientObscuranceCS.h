// ImageSpaceEffectScalableAmbientObscuranceCS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectScalableAmbientObscuranceCS();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    void ToggleSAO();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    void ActivateDownsample2X();
    void ActivateFullResolution();

    __declspec(align(8)) uint8_t RawAOData[0x40];   // ImageSpaceEffectScalableAmbientObscuranceCS::ISSAORawAOCS_CB, 0xb0
    __declspec(align(8)) uint8_t CameraZAndMipsData[0x10];   // ImageSpaceEffectScalableAmbientObscuranceCS::ISSAOCameraZAndMipsCS_CB, 0xf0
    __declspec(align(8)) uint8_t BlurData[0x10];   // ImageSpaceEffectScalableAmbientObscuranceCS::ISAOBlurCS_CB, 0x100
    int m_CurrentFrame;   // 0x110
    bool EditorMode;   // 0x114
    float previousDynamicWidthRatio;   // 0x118
    float previousDynamicHeightRatio;   // 0x11c
    bool DepthBufferRendering;   // 0x120
    bool AOEnabled;   // 0x121

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ActivateEditorMode();
    static void Init();
    static void SetUseAsync(bool);
    static bool QUseAsync();
};   // 0x128
