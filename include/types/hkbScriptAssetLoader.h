// hkbScriptAssetLoader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbScriptAssetLoader : public hkReferencedObject
{
public:
    virtual ~hkbScriptAssetLoader();
    virtual void loadScript(const char *, bool);
    virtual void clearEntries();

    bool m_precompileScripts;   // 0x10
    __declspec(align(8)) uint8_t m_scriptEntries[0x18];   // hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *,hkContainerHeapAllocator>, 0x18
};   // 0x30
