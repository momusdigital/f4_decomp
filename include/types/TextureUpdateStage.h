// TextureUpdateStage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiTexture;
class TextureUpdateStage
{
public:
    virtual bool Update();
    static void Update(float);
    static void Reset();
    static void WaitBatch();
    static bool TestBatch();
    static bool CheckStop(unsigned int);
    static void StartOver();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void EndBatch();
    static void DestroyTextureModifyBatchForce();
    static bool TryAddToBatch(NiTexture *, unsigned int);
    static void ResetBatch();
    static void DetermineDegradeParameters();
};   // 0x8
