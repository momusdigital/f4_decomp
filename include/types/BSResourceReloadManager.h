// BSResourceReloadManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include "types/BSDirectoryMonitor.h"

class NiAVObject;

class BSResourceReloadManager : public BSTSingletonSDM<BSResourceReloadManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void RegisterTextureForReload(const char *);
    void RegisterMaterialForReload(const char *);
    void ApplyMaterial(NiAVObject *);

    __declspec(align(8)) uint8_t PendingTextures[0x8];   // BSTList<BSFixedString,BSTListHeapAllocator>, 0x8
    __declspec(align(8)) uint8_t PendingMaterials[0x8];   // BSTList<BSResourceReloadManager::MaterialReloadData,BSTListHeapAllocator>, 0x10
    BSDirectoryMonitor TextureDirectoryMonitor;   // 0x18
    BSDirectoryMonitor MaterialDirectoryMonitor;   // 0x20
    BSSpinLock ListLock;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Shutdown();
    void Update(NiAVObject *);
};   // 0x30
