#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "types/BSCriticalSection.h"

extern __declspec(thread) uint32_t etMemContextS;


extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(BSCriticalSection* lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(BSCriticalSection* lpCriticalSection);
}

struct AutoMemContext {
    uint32_t uiOldContext;
    AutoMemContext(uint32_t auiContext) {
        uiOldContext = etMemContextS;
        etMemContextS = auiContext;
    }
    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }
};

inline void* operator new(size_t, void* apPtr) { return apPtr; }
void* operator new[](size_t aSize);

class BSHash {
public:
    enum HASHPROCESS {
        HASH_DEFAULT = 0
    };
    BSHash(const char* apString, HASHPROCESS aeProcess = HASH_DEFAULT);
    int32_t WildCardCompare(BSHash& arOther);
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
    uint64_t uiHash;
};

void QuickSortHashArray(BSHash** appArray, int32_t aiLow, int32_t aiHigh);

struct BSFileEntry {
    BSHash kHash;
    uint32_t iSize;
    uint32_t iOffset;
};

struct BSDirectoryEntry {
    BSHash kHash;
    uint32_t uiFiles;
    uint32_t pad0c;
    BSFileEntry* pFiles;
};

class Archive {
public:
    uint8_t pad00[0x1e8];
    BSDirectoryEntry* pDirectories;
    uint8_t pad1f0[0x20];
    BSCriticalSection csLock;
    uint8_t ucFlags;

    __declspec(noalias) bool FindDirectory(BSHash& arDirHash, uint64_t& aruiDirIndex, const char* apDebugName); // Q14: same TU (BSArchive.cpp); MSVC C2 intramodule escape analysis sees &uiDirIndex does not escape
    char* GetFileString(uint64_t auiDirIndex, uint64_t auiFileIndex);
};

__forceinline void* AllocMemory(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

class ArchiveManager {
public:
    static BSHash** AddArchiveToFileList(
        Archive* apArchive,
        uint32_t auiNumHashes,
        BSHash** appHashArray,
        BSHash& arDirHash,
        BSHash& arFileHash,
        BSSimpleList<const char*>* apFileList,
        const char* apPathPrefix);
};

// src: PC_PDB_2019 0x141b5b8d0
BSHash** ArchiveManager::AddArchiveToFileList(
    Archive* apArchive,
    uint32_t aiNumFiles,
    BSHash** apHashArray,
    BSHash& arDirectoryHash,
    BSHash& arSearchHash,
    BSSimpleList<const char*>* apFileNameList,
    const char* apBaseFilename)
{
    AutoMemContext kMemCtx(9);
    EnterCriticalSection(&apArchive->csLock);

    uint64_t idirectoryIndex;
    if (apArchive->FindDirectory(arDirectoryHash, idirectoryIndex, 0)) {
        if (!apHashArray && aiNumFiles) {
            apHashArray = new BSHash*[aiNumFiles];
            BSSimpleList<const char*>* pCur = apFileNameList;
            for (uint32_t i = 0; i < aiNumFiles; ++i) {
                const char* pItem = pCur->m_item;
                apHashArray[i] = new BSHash(pItem, BSHash::HASH_DEFAULT);
                pCur = pCur->m_pkNext;
            }
            QuickSortHashArray(apHashArray, 0, static_cast<int32_t>(aiNumFiles - 1));
        }

        BSDirectoryEntry* pDir = &apArchive->pDirectories[idirectoryIndex];
        for (uint64_t i = 0; i < pDir->uiFiles; ++i) {
            BSFileEntry* pFile = &pDir->pFiles[i];
            bool bA = ((apArchive->ucFlags >> 3) & 1) != 0;
            bool bF = (pFile->iOffset >> 31) != 0;
            if (bA != bF) {
                continue;
            }
            if ((pFile->iOffset & 0x7fffffff) == 0) {
                continue;
            }

            int32_t iCmp = arSearchHash.WildCardCompare(pFile->kHash);
            if (iCmp == 0) {
                if (aiNumFiles) {
                    bool bFound = false;
                    uint32_t uiLow = 0;
                    uint32_t uiHigh = aiNumFiles;
                    uint32_t uiHalf;
                    do {
                        uiHalf = (uiHigh - uiLow) >> 1;
                        uint32_t uiMid = uiLow + uiHalf;
                        if (pFile->kHash.uiHash >= apHashArray[uiMid]->uiHash) {
                            if (pFile->kHash.uiHash > apHashArray[uiMid]->uiHash) {
                                uiLow = uiMid;
                            } else {
                                bFound = true;
                                break;
                            }
                        } else {
                            uiHigh = uiMid;
                        }
                    } while (uiHalf);
                    if (bFound) {
                        continue;
                    }
                }

                char* pFileName = apArchive->GetFileString(idirectoryIndex, i);
                size_t ulFileLen = strlen(pFileName);
                size_t ulPrefixLen = strlen(apBaseFilename);
                size_t ulTotalLen = ulPrefixLen + 1 + ulFileLen;
                char* pFullPath = static_cast<char*>(MemoryManager::Instance().Allocate(ulTotalLen, 0, false));
                strcpy_s(pFullPath, ulTotalLen, apBaseFilename);
                strcat_s(pFullPath, ulTotalLen, pFileName);
                if (pFullPath) {
                    if (apFileNameList->m_item) {
                        BSSimpleList<const char*>* pRaw = static_cast<BSSimpleList<const char*>*>(
                            AllocMemory(sizeof(BSSimpleList<const char*>)));
                        BSSimpleList<const char*>* pNode;
                        if (pRaw) {
                            const char* pOldItem = apFileNameList->m_item;
                            pRaw->m_pkNext = 0;
                            pRaw->m_item = pOldItem;
                            pNode = pRaw;
                        } else {
                            pNode = 0;
                        }
                        pNode->m_pkNext = apFileNameList->m_pkNext;
                        apFileNameList->m_pkNext = pNode;
                        apFileNameList->m_item = pFullPath;
                    } else {
                        apFileNameList->m_item = pFullPath;
                    }
                }
            } else if (iCmp < 0) {
                break;
            }
        }
    }

    LeaveCriticalSection(&apArchive->csLock);
    return apHashArray;
}
