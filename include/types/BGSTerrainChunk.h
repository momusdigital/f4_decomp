// BGSTerrainChunk: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class BGSTerrainManager;
class BGSTerrainNode;
class BSGeometry;
class BSMultiBoundNode;
class NiTexture;

class BSCullingProcess;
class NiCamera;
class BGSTerrainChunk
{
public:
    // src: PC_PDB_2019
    enum ChunkTextureType
    {
        CHUNK_TEXTURE_DIFFUSE,
        CHUNK_TEXTURE_NORMAL,
    };

    void Attach();
    void Detach();
    static void AttachWater(const bool);
    static void SetMapMode(const bool);
    static unsigned int GetManagerChunkCount(BGSTerrainManager *);
    void Hide();
    void Show();
    static void DeallocateStaticData(const bool);
    static NiTexture *QNoiseTexture();
    static NiTexture *QDetailNormalTexture();
    void Prepare();

    BGSTerrainNode *pNode;   // 0x0
    NiPointer<BSGeometry> spLandMesh;   // 0x8
    NiPointer<BSMultiBoundNode> spWaterNode;   // 0x10
    NiPointer<BSMultiBoundNode> spNode;   // 0x18
    bool bDoneLoading;   // 0x20
    bool bAttached;   // 0x21
    bool bWaterAttached;   // 0x22
    bool bPrepared;   // 0x23

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void OnLoadFinished();
    NiTexture *GetTexture(const int);
    static void UpdateMultiBoundVisibility(const NiCamera *, BSCullingProcess &);
    static void AllocateStaticData();
};   // 0x28
