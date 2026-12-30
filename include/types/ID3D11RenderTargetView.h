// ID3D11RenderTargetView: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ID3D11View.h"

struct D3D11_RENDER_TARGET_VIEW_DESC;

struct ID3D11RenderTargetView : public ID3D11View
{
public:
    virtual void GetDesc(D3D11_RENDER_TARGET_VIEW_DESC *);
};   // 0x8
