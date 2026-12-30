// ScreenSplatterTextureManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonImplicit.h"

class ScreenSplatterTextureManager : public BSTSingletonImplicit<ScreenSplatterTextureManager>
{
public:
    void Update();
    void ReleaseAll();

    __declspec(align(8)) uint8_t Handles[0x18];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B, 0x0
    bool bComplete[3];   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Begin();
};   // 0x20
