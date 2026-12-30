// Functions of shared/fileio/BGSPluginsFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <new>
#include "shared/FixedLengthMemoryManagementPol.h"

// @f4 0x140046610  shared/fileio/BGSPluginsFile.cpp:117
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();
    const char* QString() const;
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

private:
    BSStringPool::Entry* pData;
};


template <class T, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    operator const T*() const { return pString ? pString : ""; }
    int SPrintF(const T* pFormat, ...);

private:
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem);
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t i) const { return GetData()[i]; }
    uint32_t QSize() const { return size; }
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.QSize() && uiIndex == (uint32_t)-1; ++i) {
        if (arArray[i] == arItem)
            uiIndex = i;
    }
    if (uiIndex == (uint32_t)-1)
        return arArray.Add(arItem);
    return uiIndex;
}

// The user data folder path (real name unknown).
extern char BSUtilities_pLocalAppDataPath[];

namespace PluginsFile {
// Full path of Plugins.txt; the same steps open WriteOut (0x140046330), so it is kept as one file-local helper.
// src: reasoned name
inline BSFixedString GetPluginsFilename()
{
    BSStringT<char, 260, FixedLengthMemoryManagementPol> kPath;
    kPath.SPrintF("%sPlugins.txt", BSUtilities_pLocalAppDataPath);
    return BSFixedString(kPath);
}

// src: PC_PDB_2019 0x140046610
void CollectFiles(BSTArray<BSFixedString, BSTArrayHeapAllocator>& aFilesList, bool aCheckedOnly)
{
    BSFixedString strdataFilename(GetPluginsFilename());
    FILE* pfile = 0;
    fopen_s(&pfile, strdataFilename.QString(), "r");
    if (pfile) {
        char acLine[512];  // one line of Plugins.txt (real fixed-size buffer)
        while (fgets(acLine, 512, pfile)) {
            size_t uiLength = strlen(acLine);
            if (acLine[0] != '#' && uiLength > 1) {
                if (acLine[uiLength - 1] == '\n')
                    acLine[uiLength - 1] = '\0';
                if (!aCheckedOnly || acLine[0] == '*') {
                    const char* ppluginname = acLine;
                    if (acLine[0] == '*')
                        ppluginname = acLine + 1;
                    AddUnique(aFilesList, BSFixedString(ppluginname));
                }
            }
        }
        fclose(pfile);
    }
}
}
