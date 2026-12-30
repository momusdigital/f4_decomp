// ImageSpaceTexture: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiTexture;

class ImageSpaceTexture
{
public:
    void SetTextureRenderTarget(int);
    void SetTextureDepthBuffer(int);
    void GetDimensions(int &, int &) const;
    int GetStencilBuffer() const;
    void ClearTexture();
    void SetClampMode(int);
    void SetToDevice(unsigned int);
    void SetCSTextureToDevice(unsigned int);
    void SetVSTextureToDevice(unsigned int);
    void ClearFromDevice(unsigned int);
    void AcquireTarget();
    void ReleaseTarget();

    bool bForceAniso;   // 0x0
    NiTexture *pTexture;   // 0x8
    int iRenderTarget;   // 0x10
    int iDepthBuffer;   // 0x14
    int iStencilBuffer;   // 0x18
    int iFilterMode;   // 0x1c
    int iClampMode;   // 0x20
    bool AcquiredTarget;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetTextureStencilBuffer(int);
    void SetTexture(NiTexture *);
    NiTexture *GetTexture() const;
    int GetRenderTarget() const;
    int GetDepthBuffer() const;
    void SetFilterMode(int);
    bool QIsTexture() const;
    bool QIsRenderTarget() const;
    bool QIsDepthBuffer() const;
    bool QIsStencilBuffer() const;
};   // 0x28
