#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

extern __declspec(thread) uint32_t etMemContextS;

// The engine heap.  src: modding community (MemoryManager)
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* operator new[](size_t size, MemoryManager& manager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

inline void operator delete[](void* block, MemoryManager& manager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    manager.Deallocate(block, false);
}

struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class Unknown_Item {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    char unk70[8];
};

struct Unknown_ItemNode {
    Unknown_Item* item;
    Unknown_ItemNode* next;
};

struct Unknown_NameNode {
    const char* item;
    Unknown_NameNode* next;
};

class TESFile {
public:
    uint64_t unk00;
    uint64_t pThreadSafeParent;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t ThreadSafeFileMap_pTerminator;
    uint64_t unk30;
    uint64_t ThreadSafeFileMap_pTable;
    uint64_t spPageCache;
    uint64_t m_pLockedFile;
    uint64_t m_pFile;
    uint64_t pFormUserDataBitArray;
    uint64_t pFormVersionBitArray;
    uint64_t pFormIDBitArray;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t m_pBuffer;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t m_pCurrCell;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t m_grouplist_m_item;
    uint64_t m_grouplist_m_pkNext;
    uint64_t unk300;
    uint64_t m_FileInfo_AccessTime;
    uint64_t m_FileInfo_ModifyTime;
    uint64_t m_FileInfo_CreateTime;
    uint64_t m_FileInfo_uiFileSize;
    uint64_t unk328;
    uint64_t unk330;
    Unknown_NameNode listMasters;
    uint64_t listMastersData_m_item;
    uint64_t listMastersData_m_pkNext;
    uint32_t iMasterCount;
    uint32_t unk35C;
    Unknown_Item** m_pMasterPtrs;

    bool TESFile_GenIndexTable(Unknown_ItemNode* items);
};

bool TESFile::TESFile_GenIndexTable(Unknown_ItemNode* pFileList)
{
    Unknown_ContextScope context(0x61);
    Unknown_NameNode* names = &listMasters;
    uint32_t count = iMasterCount;
    if (m_pMasterPtrs) {
        operator delete[](m_pMasterPtrs, MemoryManager_Instance_cbuffer);
    }
    m_pMasterPtrs = nullptr;
    if (!count) {
        return true;
    }
    Unknown_Item** found = new (MemoryManager_Instance_cbuffer) Unknown_Item*[count];
    uint32_t index = 0;
    bool result = true;
    m_pMasterPtrs = found;
    for (; names && names->item; names = names->next, ++index) {
        Unknown_ItemNode* node = pFileList;
        while (node && node->item) {
            Unknown_Item* item = node->item;
            if (!_stricmp(names->item, item->unk70)) {
                found[index] = item;
                break;
            }
            node = node->next;
            if (!node || !node->item) {
                found[index] = nullptr;
                result = false;
            }
        }
    }
    return result;
}
