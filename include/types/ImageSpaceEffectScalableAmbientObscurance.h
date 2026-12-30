// ImageSpaceEffectScalableAmbientObscurance: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"

class BSTriShape;
class ImageSpaceEffectParam;

class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectScalableAmbientObscurance();
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    void ActivateEditorMode();

    int m_CurrentFrame;   // 0xb0
    bool EditorMode;   // 0xb4
};   // 0xb8
