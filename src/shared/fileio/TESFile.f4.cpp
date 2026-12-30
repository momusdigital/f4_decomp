// Functions of shared/fileio/TESFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <string.h>
#include <stdio.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "shared/DFALL.h"
#include "shared/NiTMapItem.h"
#include "shared/TESDataHandler.h"
#include "types/FORM_GROUP.h"
#include "types/FORM.h"
#include "types/TESObjectCELL.h"

// @f4 0x14012d740  shared/fileio/TESFile.cpp:226
namespace ns_TESFile_ctor {
// Sets up a plugin file object: clears its state, opens the file and reads its
// header, reads the master information when the file has contents, then closes
// the file again (putting back the old copy if one was kept).

extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

// Switches the calling thread's memory context for the lifetime of the object.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = old; }
    uint32_t old;
};

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* initState);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

class BSFile
{
public:
    virtual ~BSFile();
};

class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY,
        WRITE_ONLY,
        APPEND_ONLY
    };
};

struct TESDataHandler
{
    uint8_t unk000[0x100d];
    bool    bHasDesiredFiles;    // +0x100d
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern char BSTScatterTableKernel_deadbeef_uint_TESFile[];
int  BSSystemFile_DeleteFileA(const char* path);
void BSCoreMessage_Command(const char* text, void* a, void* b, void* c);

class TESFile;

// One slot of the per-thread file table.
struct FileMapEntry
{
    uint64_t key;
    TESFile* value;              // +0x08
    void*    next;               // +0x10
};
void BSTScatterTableKernel_NoOpFunctor_uint_TESFile(FileMapEntry* entry, TESFile** value);


struct FILE_HEADER
{
    float    version;
    uint32_t formCount;
    uint32_t nextFormID;
};

struct Info
{
    uint64_t AccessTime;
    uint64_t ModifyTime;
    uint64_t CreateTime;
    uint64_t uiFileSize;
};

struct FileString
{
    char*    pString;
    uint16_t usLen;
    uint16_t usMaxLen;
};

inline void ZeroStruct(void* memory, size_t size) { memset(memory, 0, size); }

class TESFile
{
public:
    TESFile(const char* ppath, const char* pfilename, unsigned int auiBufferSize, NiFile::OpenMode accessmode, TESFile* apParentFile);
    bool OpenTES(const char* ppath, const char* pfilename, NiFile::OpenMode accessmode, bool abLockFile);
    void LoadTESInfo(TESFile* apParentFile);
    void EndGroup();
    void CloseGroup();

    // Closes every open group and the file; when a locked copy was kept, the
    // temporary ".tes" file takes the place of the original.
    inline bool CloseFile(bool abForce)
    {
        if (!abForce && BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bHasDesiredFiles)
            return true;
        MemoryContextScope context(9);
        while (m_grouplist.m_item)
        {
            if (TESDataHandler_bSaveLoad)
                EndGroup();
            else
                CloseGroup();
        }
        if (m_pFile)
        {
            delete m_pFile;
            m_pFile = 0;
        }
        if (pDecompressedFormBuffer)
        {
            pDecompressedFormBuffer = 0;
            iDecompressedFormBufferSize = 0;
        }
        if (m_pLockedFile)
        {
            char path[0x104];
            strcpy_s(path, 0x104, m_Path);
            strcat_s(path, 0x104, m_Filename);
            char tempPath[0x104];
            strcpy_s(tempPath, 0x104, m_Path);
            char* dot = strchr(m_Filename, '.');
            if (dot)
            {
                *dot = 0;
                strcat_s(tempPath, 0x104, m_Filename);
                strcat_s(tempPath, 0x104, ".tes");
                *dot = '.';
            }
            else
            {
                strcat_s(tempPath, 0x104, m_Filename);
                strcat_s(tempPath, 0x104, ".tes");
            }
            if (m_pLockedFile)
                delete m_pLockedFile;
            m_pLockedFile = 0;
            if (BSSystemFile_DeleteFileA(path) != 0)
            {
                m_lastError = 9;
                BSCoreMessage_Command("ShowNext", 0, 0, 0);
                return false;
            }
            if (rename(tempPath, path) != 0)
            {
                m_lastError = 9;
                BSCoreMessage_Command("ShowNext", 0, 0, 0);
                return false;
            }
        }
        return true;
    }

    uint32_t      m_lastError;                 // +0x000
    TESFile*      pThreadSafeParent;           // +0x008
    uint8_t       mapPad[0x0c];                // +0x010
    uint32_t      mapCapacity;                 // +0x01c
    uint32_t      mapFree;                     // +0x020
    uint32_t      mapGood;                     // +0x024
    void*         mapSentinel;                 // +0x028
    uint64_t      mapAllocatorPad;             // +0x030
    FileMapEntry* mapEntries[1];               // +0x038
    void*         spPageCache;                 // +0x040
    BSFile*       m_pLockedFile;               // +0x048
    BSFile*       m_pFile;                     // +0x050
    void*         pFormUserDataBitArray;       // +0x058
    void*         pFormVersionBitArray;        // +0x060
    void*         pFormIDBitArray;             // +0x068
    char          m_Filename[0x104];           // +0x070
    char          m_Path[0x104];               // +0x174
    char*         m_pBuffer;                   // +0x278
    uint32_t      m_uiBufferAllocSize;         // +0x280
    uint32_t      m_firstCellOffset;           // +0x284
    uint32_t      m_currCellOffset;            // +0x288
    TESObjectCELL*         m_pCurrCell;                 // +0x290
    uint32_t      m_currRefOffset;             // +0x298
    FORM          m_currentform;               // +0x29c
    uint32_t      m_currentchunkID;            // +0x2b4
    uint32_t      m_actualChunkSize;           // +0x2b8
    uint32_t      m_filesize;                  // +0x2bc
    uint32_t      m_fileoffset;                // +0x2c0
    uint32_t      m_formoffset;                // +0x2c4
    uint32_t      m_chunkoffset;               // +0x2c8
    FORM          m_saveform;                  // +0x2cc
    uint32_t      m_saveformoffset;            // +0x2e4
    uint32_t      m_savechunkoffset;           // +0x2e8
    BSSimpleList<FORM_GROUP*> m_grouplist;     // +0x2f0
    bool          bHasGroups;                  // +0x300
    Info      m_FileInfo;                  // +0x308
    FILE_HEADER   fileHeaderInfo;              // +0x328
    uint32_t      m_Flags;                     // +0x334
    BSSimpleList<char*> listMasters;           // +0x338
    BSSimpleList<uint64_t*> listMastersData;   // +0x348
    uint32_t      iMasterCount;                // +0x358
    TESFile**     m_pMasterPtrs;               // +0x360
    uint64_t      DeletedFormTime;             // +0x368
    uint8_t       cCompileIndex;               // +0x370
    uint16_t      sSmallFileCompileIndex;      // +0x372
    FileString    cCreatedBy;                  // +0x378
    FileString    cSummary;                    // +0x388
    char*         pDecompressedFormBuffer;     // +0x398
    uint32_t      iDecompressedFormBufferSize; // +0x3a0
    void*         pReservedDecompressionBuffer;     // +0x3a8
    uint32_t      iReservedDecompressionBufferSize; // +0x3b0
    void*         pInteriorCellOffsetData;     // +0x3b8
};

// src: PC_PDB_2019 0x14012d740
TESFile::TESFile(const char* ppath, const char* pfilename, unsigned int auiBufferSize, NiFile::OpenMode accessmode, TESFile* apParentFile)
{
    mapSentinel = BSTScatterTableKernel_deadbeef_uint_TESFile;
    mapCapacity = 0;
    mapFree = 0;
    mapGood = 0;
    mapEntries[0] = 0;
    spPageCache = 0;
    m_grouplist.m_item = 0;
    m_grouplist.m_pkNext = 0;
    listMasters.m_item = 0;
    listMasters.m_pkNext = 0;
    listMastersData.m_item = 0;
    listMastersData.m_pkNext = 0;
    cCreatedBy.pString = 0;
    cCreatedBy.usLen = 0;
    cCreatedBy.usMaxLen = 0;
    cSummary.pString = 0;
    cSummary.usLen = 0;
    cSummary.usMaxLen = 0;
    pReservedDecompressionBuffer = 0;
    iReservedDecompressionBufferSize = 0;
    pInteriorCellOffsetData = 0;
    pDecompressedFormBuffer = 0;
    iDecompressedFormBufferSize = 0;
    m_firstCellOffset = 0;
    m_currCellOffset = 0;
    m_pCurrCell = 0;
    pThreadSafeParent = 0;
    if (mapEntries[0])
    {
        FileMapEntry* entry = mapEntries[0];
        uint32_t i = mapCapacity;
        while (i--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_uint_TESFile(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeMemory(mapEntries[0]);
        mapCapacity = 0;
        mapEntries[0] = 0;
    }
    else
        mapCapacity = 0;
    mapFree = 0;
    mapGood = 0;
    m_lastError = 0;
    m_filesize = 0;
    m_fileoffset = 0;
    m_formoffset = 0;
    m_chunkoffset = 0;
    fileHeaderInfo.nextFormID = 0;
    m_Flags = 0;
    m_pMasterPtrs = 0;
    m_pLockedFile = 0;
    m_pFile = 0;
    iMasterCount = 0;
    cCompileIndex = 0xff;
    m_currRefOffset = 0;
    m_saveformoffset = 0;
    m_savechunkoffset = 0;
    m_pBuffer = 0;
    m_uiBufferAllocSize = auiBufferSize ? auiBufferSize : 0x10000;
    ZeroStruct(&m_currentform, sizeof(m_currentform));
    memset(&m_FileInfo, 0, sizeof(m_FileInfo));
    memset(&DeletedFormTime, 0, sizeof(DeletedFormTime));
    m_currentchunkID = 0;
    m_actualChunkSize = 0;
    memset(&fileHeaderInfo, 0, sizeof(fileHeaderInfo));
    fileHeaderInfo.nextFormID = 0x800;
    fileHeaderInfo.version = 1.0f;
    if (OpenTES(ppath, pfilename, accessmode, false))
    {
        if (m_FileInfo.uiFileSize)
            LoadTESInfo(apParentFile);
        CloseFile(false);
    }
}
}   // namespace ns_TESFile_ctor

// @f4 0x14012db50  shared/fileio/TESFile.cpp:329
namespace ns_TESFile_dtor {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Returns a block to the engine heap.
inline void HeapFree(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Switches the thread's memory context and remembers the previous one.
struct ContextScope_TESFile_dtor {
    uint32_t old;
    explicit ContextScope_TESFile_dtor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~ContextScope_TESFile_dtor() { etMemContextS = old; }
};

// The engine's singly linked list with an embedded head node; the destructor frees the nodes.
struct MasterList_BSSimpleList_char_dtor_TESFile {
    ~MasterList_BSSimpleList_char_dtor_TESFile();
    char* m_item;
    MasterList_BSSimpleList_char_dtor_TESFile* m_pkNext;
};
struct MasterDataList_BSSimpleList_ULARGE_INTEGER_dtor {
    ~MasterDataList_BSSimpleList_ULARGE_INTEGER_dtor();
    void* m_item;
    MasterDataList_BSSimpleList_ULARGE_INTEGER_dtor* m_pkNext;
};
struct GroupList_BSSimpleList_FORM_GROUP_dtor {
    ~GroupList_BSSimpleList_FORM_GROUP_dtor();
    void* m_item;
    GroupList_BSSimpleList_FORM_GROUP_dtor* m_pkNext;
};

// Frees every item, then every node after the head, and clears the head item.
template <class L>
__forceinline void FreeAll(L& list)
{
    for (L* node = &list; node; node = node->m_pkNext) {
        if (node->m_item)
            HeapFree(node->m_item);
    }
    while (list.m_pkNext) {
        L* after = list.m_pkNext->m_pkNext;
        list.m_pkNext->m_pkNext = 0;
        L* removed = list.m_pkNext;
        if (removed) {
            removed->~L();
            HeapFree(removed);
        }
        list.m_pkNext = after;
    }
    list.m_item = 0;
}

// The scatter table of a hash map.
struct Table_BSTScatterTableBase_dtor_uint_TESFile {
    ~Table_BSTScatterTableBase_dtor_uint_TESFile();
    void BSTScatterTableBase_KillTable_lambda_27b39169(void** item, bool flag);
    uint32_t unk00;
    uint32_t size;
    uint32_t free;
};

struct FileMap_TESFile_dtor {
    uint64_t unk00;
    Table_BSTScatterTableBase_dtor_uint_TESFile table;
    uint8_t unk14[0x1c];
};

namespace BSFile {
struct BSFile_PageCache_dtor_ {
    ~BSFile_PageCache_dtor_();
    long refCount;
};
}

struct PageCachePtr_TESFile_dtor {
    BSFile::BSFile_PageCache_dtor_* ptr;
    ~PageCachePtr_TESFile_dtor()
    {
        BSFile::BSFile_PageCache_dtor_* p = ptr;
        if (p && !_InterlockedDecrement(&p->refCount)) {
            p->~BSFile_PageCache_dtor_();
            HeapFree(p);
        }
    }
};

struct String_TESFile_dtor {
    char* data;
    uint16_t length;
    uint16_t capacity;
    ~String_TESFile_dtor()
    {
        if (data) {
            HeapFree(data);
            data = 0;
        }
    }
};

struct CellOffsets_TESFile_dtor {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ~CellOffsets_TESFile_dtor()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class TESFile {
public:
    ~TESFile();
    bool CloseTES(bool flag);
    void RemoveFromOwnedIDMap();

    uint32_t m_lastError;                               // 000
    TESFile* pThreadSafeParent;                         // 008
    FileMap_TESFile_dtor ThreadSafeFileMap;            // 010
    PageCachePtr_TESFile_dtor spPageCache;             // 040
    uint8_t unk048[0x230];                              // 048
    char* m_pBuffer;                                    // 278
    uint8_t unk280[0x70];                               // 280
    GroupList_BSSimpleList_FORM_GROUP_dtor m_grouplist;                // 2F0
    uint8_t unk300[0x38];                               // 300
    MasterList_BSSimpleList_char_dtor_TESFile listMasters;               // 338
    MasterDataList_BSSimpleList_ULARGE_INTEGER_dtor listMastersData;       // 348
    uint32_t iMasterCount;                              // 358
    TESFile** m_pMasterPtrs;                            // 360
    uint64_t DeletedFormTime;                           // 368
    uint64_t unk370;                                    // 370
    String_TESFile_dtor cCreatedBy;                    // 378
    String_TESFile_dtor cSummary;                      // 388
    char* pDecompressedFormBuffer;                      // 398
    uint32_t iDecompressedFormBufferSize;               // 3A0
    void* pReservedDecompressionBuffer;                 // 3A8
    uint32_t iReservedDecompressionBufferSize;          // 3B0
    CellOffsets_TESFile_dtor* pInteriorCellOffsetData; // 3B8
};

// src: PC_PDB_2019 0x14012db50
TESFile::~TESFile()
{
    ContextScope_TESFile_dtor outer(0x61);
    CloseTES(true);
    FreeAll(listMasters);
    FreeAll(listMastersData);
    HeapFree(m_pBuffer);
    HeapFree(m_pMasterPtrs);
    m_pMasterPtrs = 0;
    RemoveFromOwnedIDMap();
    {
        ContextScope_TESFile_dtor saved(0x61);
        Table_BSTScatterTableBase_dtor_uint_TESFile* table = &ThreadSafeFileMap.table;
        if (table->size - table->free) {
            void* item;
            table->BSTScatterTableBase_KillTable_lambda_27b39169(&item, true);
        }
    }
    if (!pThreadSafeParent) {
        CellOffsets_TESFile_dtor* offsets = pInteriorCellOffsetData;
        if (offsets) {
            offsets->~CellOffsets_TESFile_dtor();
            HeapFree(offsets);
        }
    }
    pInteriorCellOffsetData = 0;
    HeapFree(pReservedDecompressionBuffer);

}
}   // namespace ns_TESFile_dtor

// @f4 0x14012e8b0  shared/fileio/TESFile.cpp:726
namespace ns_TESFile_CloseTES {
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

struct BSFile {
    virtual ~BSFile();
};
struct FORM_GROUP;
struct TESFile {
    unsigned m_lastError;
    char threadAndCache[0x44];
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* bitArrays[3];
    char m_Filename[260];
    char m_Path[260];
    char parseState[120];
    BSSimpleList<FORM_GROUP*> m_grouplist;
    char headerAndMasters[152];
    char* pDecompressedFormBuffer;
    unsigned iDecompressedFormBufferSize;
    bool CloseTES(bool abForceClose);
};
extern void TESFile_EndGroup(TESFile*);
extern void TESFile_CloseGroup(TESFile*);
extern int BSSystemFile_DeleteFileA(const char*);
extern void BSCoreMessage_Command(const char*, void*, void*, void*);
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x14012e8b0
bool TESFile::CloseTES(bool abForceClose) {
    if (!abForceClose && BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData)
        return true;
    MemoryContext context(9);
    while (m_grouplist.m_item) {
        if (TESDataHandler_bSaveLoad)
            TESFile_EndGroup(this);
        else
            TESFile_CloseGroup(this);
    }
    if (m_pFile) {
        delete m_pFile;
        m_pFile = 0;
    }
    if (pDecompressedFormBuffer) {
        pDecompressedFormBuffer = 0;
        iDecompressedFormBufferSize = 0;
    }
    if (m_pLockedFile) {
        char szFilename[260], szTempname[260];
        strcpy_s(szFilename, m_Path);
        strcat_s(szFilename, m_Filename);
        strcpy_s(szTempname, m_Path);
        char* extension = strchr(m_Filename, '.');
        if (extension) {
            *extension = 0;
            strcat_s(szTempname, m_Filename);
            strcat_s(szTempname, ".tes");
            *extension = '.';
        } else {
            strcat_s(szTempname, m_Filename);
            strcat_s(szTempname, ".tes");
        }
        delete m_pLockedFile;
        m_pLockedFile = 0;
        if (BSSystemFile_DeleteFileA(szFilename) || rename(szTempname, szFilename)) {
            m_lastError = 9;
            BSCoreMessage_Command("ShowNext", 0, 0, 0);
            return false;
        }
    }
    return true;
}
}   // namespace ns_TESFile_CloseTES

// @f4 0x14012eaf0  shared/fileio/TESFile.cpp:834
namespace ns_TESFile_DeleteTES {
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

struct BSFile {
    virtual ~BSFile();
};
struct FORM_GROUP;
struct TESFile {
    unsigned m_lastError;
    char threadAndCache[0x44];
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* bitArrays[3];
    char m_Filename[260];
    char m_Path[260];
    char parseState[120];
    BSSimpleList<FORM_GROUP*> m_grouplist;
    char headerAndMasters[152];
    char* pDecompressedFormBuffer;
    unsigned iDecompressedFormBufferSize;
    bool CloseTES(bool abForceClose);
    bool DeleteTES();
};
extern void TESFile_EndGroup(TESFile*);
extern void TESFile_CloseGroup(TESFile*);
extern int BSSystemFile_DeleteFileA(const char*);
extern void BSCoreMessage_Command(const char*, void*, void*, void*);
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    ~MemoryContext() { etMemContextS = previous; }
};

inline bool TESFile::CloseTES(bool abForceClose) {
    if (!abForceClose && BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData)
        return true;
    MemoryContext context(9);
    while (m_grouplist.m_item) {
        if (TESDataHandler_bSaveLoad)
            TESFile_EndGroup(this);
        else
            TESFile_CloseGroup(this);
    }
    if (m_pFile) {
        delete m_pFile;
        m_pFile = 0;
    }
    if (pDecompressedFormBuffer) {
        pDecompressedFormBuffer = 0;
        iDecompressedFormBufferSize = 0;
    }
    if (m_pLockedFile) {
        char szFilename[260], szTempname[260];
        strcpy_s(szFilename, m_Path);
        strcat_s(szFilename, m_Filename);
        strcpy_s(szTempname, m_Path);
        char* extension = strchr(m_Filename, '.');
        if (extension) {
            *extension = 0;
            strcat_s(szTempname, m_Filename);
            strcat_s(szTempname, ".tes");
            *extension = '.';
        } else {
            strcat_s(szTempname, m_Filename);
            strcat_s(szTempname, ".tes");
        }
        delete m_pLockedFile;
        m_pLockedFile = 0;
        if (BSSystemFile_DeleteFileA(szFilename) || rename(szTempname, szFilename)) {
            m_lastError = 9;
            BSCoreMessage_Command("ShowNext", 0, 0, 0);
            return false;
        }
    }
    return true;
}

// src: PC_PDB_2019 0x14012eaf0
bool TESFile::DeleteTES() {
    MemoryContext context(9);
    CloseTES(false);
    char szFilename[260];
    strcpy_s(szFilename, m_Path);
    strcat_s(szFilename, m_Filename);
    return BSSystemFile_DeleteFileA(szFilename) == 0;
}
}   // namespace ns_TESFile_DeleteTES

// @f4 0x14012ed70  shared/fileio/TESFile.cpp:852
namespace ns_TESFile_LoadTESInfo {
union ULARGE_INTEGER {
  struct {
    unsigned long LowPart, HighPart;
  };
  unsigned __int64 QuadPart;
};
class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *data;
    AutoScrapBuffer(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    ~AutoScrapBuffer();
  };
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment,
                 bool abAlignmentRequired);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
static inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer;
}
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
extern void BSTArrayHeapAllocator_ctor(void *);
extern void BSTArrayBase_ctor(void *);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize,
                          unsigned int auiElemSize);
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct InteriorCellOffsetDataStruct {
  unsigned uiCellID, uiOffset, uiSize;
};
class InteriorCellOffsetArray {
public:
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
  InteriorCellOffsetArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
  }
  void *operator new(size_t aSize) {
    return GetMemoryManager().Allocate(aSize, 0, false);
  }
  void operator delete(void *) {}
  void SetAllocSize(unsigned auiNewAllocSize) {
    struct AllocatorFunctor {
      const void *const *table;
      InteriorCellOffsetArray *allocator;
    };
    AllocatorFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    BSTArrayBase_SetAllocSize(&base, &functor, allocator.capacity, auiNewAllocSize,
                  sizeof(InteriorCellOffsetDataStruct));
    functor.table = BSTArrayBase_IAllocatorFunctor_vftable;
  }
};
class BSFile {
public:
  virtual void BSFile0();
  virtual void BSFile1();
  virtual void BSFile2();
  virtual void BSFile3();
  virtual void BSFile4();
  virtual void BSFile5();
  virtual void BSFile6();
  virtual void Seek(int aiOffset, int aiWhence);
  virtual void BSFile8();
  virtual void BSFile9();
  virtual void BSFile10();
  virtual unsigned GetFileSize();
};
struct FILE_HEADER {
  float fVersion;
  unsigned uiFormCount, uiNextFormID;
};
class BSStringT {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
};
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT *self, char const *apString,
                          unsigned __int64 auiMaxLen);
extern int TESForm_GetFormTypeFromFormString(unsigned int aiFormString);
extern int NiFile_ms_iSeekSet[];
extern unsigned formEnumString_1_iFormString;
extern const char str_esm[], str_esl[];
class NiFile {
public:
  enum OpenMode { READ_ONLY };
};
enum TES_RETURN_CODE { TES_SUCCESS = 0, TES_OPEN_FAILED = 2, TES_NOT_TES = 11 };
class TESFile {
public:
  TES_RETURN_CODE m_lastError;
  char fileState[0x50 - 4];
  BSFile *m_pFile;
  char bitArrays[0x70 - 0x58];
  char m_Filename[260];
  char m_Path[260];
  char bufferState[0x29c - 0x278];
  FORM m_currentform;
  unsigned m_currentchunkID;
  unsigned m_actualChunkSize;
  unsigned m_filesize;
  unsigned m_fileoffset;
  unsigned m_formoffset;
  unsigned m_chunkoffset;
  char saveState[0x300 - 0x2cc];
  bool bHasGroups;
  char fileInfo[0x328 - 0x301];
  FILE_HEADER fileHeaderInfo;
  unsigned m_Flags;
  BSSimpleList<char *> listMasters;
  BSSimpleList<ULARGE_INTEGER *> listMastersData;
  unsigned iMasterCount;
  TESFile **m_pMasterPtrs;
  unsigned long long DeletedFormTime;
  unsigned char cCompileIndex;
  unsigned short sSmallFileCompileIndex;
  BSStringT cCreatedBy;
  BSStringT cSummary;
  char decompression[0x3b8 - 0x398];
  InteriorCellOffsetArray *pInteriorCellOffsetData;

protected:
  void ClearMasterLists();
  bool ReadFormHeader();
  bool ReadChunkHeader();

public:
  bool OpenTES(const char *apPath, const char *apFilename,
               NiFile::OpenMode aeAccessmode, bool abLock);
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool NextChunk();
  bool NextForm(bool abSkipIgnored);
  __forceinline int GetFormType() {
    if (!m_currentform.form) {
      if (!ReadFormHeader())
        return 0;
      m_currentchunkID = 0;
      m_actualChunkSize = 0;
      ReadChunkHeader();
    }
    return TESForm_GetFormTypeFromFormString(m_currentform.form);
  }
  __forceinline void SetOffsetToStart() {
    if (m_pFile)
      m_pFile->Seek(0, NiFile_ms_iSeekSet[0]);
    m_fileoffset = 0;
    m_formoffset = 0;
    m_chunkoffset = 0;
    memset(&m_currentform, 0, sizeof(m_currentform));
    GetFormType();
  }
  __forceinline bool IsExtension(const char *apExtension) const {
    return !_stricmp(m_Filename + strlen(m_Filename) - 3, apExtension);
  }
  TES_RETURN_CODE LoadTESInfo(TESFile *apParentFile);
};
static __forceinline bool IsGroupOrNone(unsigned char aeType) {
  if (aeType == 0 || aeType == 2)
    return true;
  return false;
}
template <class T> static __forceinline void AddTail(BSSimpleList<T> &arList, T aItem) {
  BSSimpleList<T> *node = &arList;
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item) {
    typedef BSSimpleList<T> Node;
    void *storage = GetMemoryManager().Allocate(sizeof(Node), 0, false);
    Node value = {aItem, 0};
    node->m_pkNext = new (storage) Node(value);
  } else {
    node->m_item = aItem;
  }
}

// src: PC_PDB_2019 0x14012ed70
TES_RETURN_CODE TESFile::LoadTESInfo(TESFile *apParentFile) {
  MemoryContext context(0x61);
  ClearMasterLists();
  if (!m_pFile) {
    if (!OpenTES(m_Path, m_Filename, NiFile::READ_ONLY, false))
      return TES_OPEN_FAILED;
  } else {
    SetOffsetToStart();
  }
  m_filesize = m_pFile->GetFileSize();
  if (m_currentform.form != formEnumString_1_iFormString)
    return TES_NOT_TES;
  if (apParentFile)
    pInteriorCellOffsetData = apParentFile->pInteriorCellOffsetData;
  else
    pInteriorCellOffsetData = new InteriorCellOffsetArray;
  do {
    switch (static_cast<int>(m_currentchunkID)) {
    case 'MANC': {
      MemoryManager::AutoScrapBuffer buff(m_actualChunkSize, 8);
      char *pBuffer = buff.data;
      GetChunkData(pBuffer, 0x200);
      BSStringT_char_1_DynamicMemoryManagementPol_Set(&cCreatedBy, pBuffer, 0);
      break;
    }
    case 'MANS': {
      MemoryManager::AutoScrapBuffer buff(m_actualChunkSize, 8);
      char *pBuffer = buff.data;
      GetChunkData(pBuffer, 0x200);
      BSStringT_char_1_DynamicMemoryManagementPol_Set(&cSummary, pBuffer, 0);
      break;
    }
    case 'CCNI': {
      unsigned uiownedInteriorCellCount = 0;
      GetChunkData(&uiownedInteriorCellCount, sizeof(uiownedInteriorCellCount));
      if (!apParentFile)
        pInteriorCellOffsetData->SetAllocSize(
            uiownedInteriorCellCount * sizeof(InteriorCellOffsetDataStruct));
      break;
    }
    case 'ATAD': {
      ULARGE_INTEGER *pData = static_cast<ULARGE_INTEGER *>(
          GetMemoryManager().Allocate(sizeof(ULARGE_INTEGER), 0, false));
      GetChunkData(pData, sizeof(ULARGE_INTEGER));
      if (pData)
        AddTail(listMastersData, pData);
      break;
    }
    case 'TSAM': {
      unsigned uiSize = m_actualChunkSize;
      char *pMaster =
          static_cast<char *>(GetMemoryManager().Allocate(uiSize, 0, false));
      GetChunkData(pMaster, uiSize);
      if (pMaster)
        AddTail(listMasters, pMaster);
      ++iMasterCount;
      break;
    }
    case 'RDEH':
      GetChunkData(&fileHeaderInfo, sizeof(fileHeaderInfo));
      if (fileHeaderInfo.uiNextFormID <= 0x7ff)
        fileHeaderInfo.uiNextFormID = 0x800;
      fileHeaderInfo.uiNextFormID =
          (fileHeaderInfo.uiNextFormID & 0xffffff) | (cCompileIndex << 24);
      break;
    }
  } while (NextChunk());
  m_Flags &= ~0x391u;
  m_Flags |= m_currentform.flags & 0x391;
  if (IsExtension(str_esm) || IsExtension(str_esl))
    m_Flags |= 1;
  if (IsExtension(str_esl))
    m_Flags |= 0x200;
  while (GetFormType() == 1)
    NextForm(true);
  bHasGroups = IsGroupOrNone(static_cast<unsigned char>(GetFormType()));
  SetOffsetToStart();
  return TES_SUCCESS;
}
}   // namespace ns_TESFile_LoadTESInfo

// @f4 0x14012fa50  shared/fileio/TESFile.cpp:1478
namespace ns_TESFile_AddMaster {
typedef void *HANDLE;
static const unsigned MAX_PATH = 260;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
union ULARGE_INTEGER {
  struct {
    unsigned long LowPart, HighPart;
  };
  unsigned __int64 QuadPart;
};
extern "C" __declspec(dllimport) HANDLE __stdcall
FindFirstFileA(const char *, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
static inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer;
}
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
extern const char str_s[];
extern int FormatTextBuffer(char *, size_t, const char *, ...);
class TESFile {
public:
  char fileState[112];
  char m_Filename[260];
  char pathAndHeaders[452];
  BSSimpleList<char *> listMasters;
  BSSimpleList<ULARGE_INTEGER *> listMastersData;
  unsigned iMasterCount;
  void AddMaster(const char *szMaster);
};

// src: PC_PDB_2019 0x14012fa50
void TESFile::AddMaster(const char *szMaster) {
  if (!_stricmp(m_Filename, szMaster))
    return;
  MemoryContext context(97);
  size_t length = strlen(szMaster);
  char *name =
      static_cast<char *>(GetMemoryManager().Allocate(length + 1, 0, false));
  strcpy_s(name, length + 1, szMaster);
  if (name) {
    BSSimpleList<char *> *node = &listMasters;
    while (node->m_pkNext)
      node = node->m_pkNext;
    if (node->m_item) {
      typedef BSSimpleList<char *> Node;
      void *storage = GetMemoryManager().Allocate(sizeof(Node), 0, false);
      Node value = {name, 0};
      node->m_pkNext = new (storage) Node(value);
    } else {
      node->m_item = name;
    }
  }
  char message[MAX_PATH];
  WIN32_FIND_DATAA fdata;
  FormatTextBuffer(message, sizeof(message), str_s, szMaster);
  HANDLE file = FindFirstFileA(message, &fdata);
  if (file != reinterpret_cast<HANDLE>(-1))
    FindClose(file);
  else
    memset(&fdata, 0, sizeof(fdata));
  ULARGE_INTEGER *size = static_cast<ULARGE_INTEGER *>(
      GetMemoryManager().Allocate(sizeof(ULARGE_INTEGER), 0, false));
  size->LowPart = fdata.nFileSizeLow;
  size->HighPart = fdata.nFileSizeHigh;
  {
    BSSimpleList<ULARGE_INTEGER *> *node = &listMastersData;
    while (node->m_pkNext)
      node = node->m_pkNext;
    if (node->m_item) {
      typedef BSSimpleList<ULARGE_INTEGER *> Node;
      void *storage = GetMemoryManager().Allocate(sizeof(Node), 0, false);
      Node value = {size, 0};
      node->m_pkNext = new (storage) Node(value);
    } else {
      node->m_item = size;
    }
  }
  ++iMasterCount;
}
}   // namespace ns_TESFile_AddMaster

// @f4 0x14012fcf0  shared/fileio/TESFile.cpp:1518
namespace ns_TESFile_AddMasters {
// src: PC_PDB_2019 0x14012fcf0

extern "C" __declspec(thread) uint32_t etMemContextS;

struct TlsScopeGuard {
    TlsScopeGuard(uint32_t val) : saved(etMemContextS) { etMemContextS = val; }
    ~TlsScopeGuard() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 0x14012fcf0
class TESFile {
public:
    void AddMaster(const char* apFileName);
    bool AddMasters(BSSimpleList<TESFile*>* apMasterFiles);

    uint8_t unk00[0x70];
    char fileName[0x334 - 0x70]; // +0x70
    uint32_t flags334; // +0x334
    BSSimpleList<const char*> masterNames; // +0x338
};

// src: PC_PDB_2019 0x14012fcf0
bool TESFile::AddMasters(BSSimpleList<TESFile*>* apFileList)
{
    TlsScopeGuard tlsGuard(0x61);
    bool bAdded = false;
    if (apFileList) {
        BSSimpleList<TESFile*>* pNode = apFileList;
        do {
            if (!pNode->m_pkNext && !pNode->m_item) {
                break;
            }
            TESFile* pFile = pNode->m_item;
            if ((pFile->flags334 & 1) && pFile != this) {
                BSSimpleList<const char*>* pMaster = &masterNames;
                bool bFound = false;
                while (pMaster && (pMaster->m_pkNext || pMaster->m_item)) {
                    if (_stricmp(pMaster->m_item, pFile->fileName) == 0) {
                        bFound = true;
                        break;
                    }
                    pMaster = pMaster->m_pkNext;
                }
                if (!bFound) {
                    AddMaster(pFile->fileName);
                    bAdded = true;
                }
            }
            pNode = pNode->m_pkNext;
        } while (pNode);
    }
    return bAdded;
}
}   // namespace ns_TESFile_AddMasters

// @f4 0x14012fe00  shared/fileio/TESFile.cpp:1557
namespace ns_TESFile_RemoveMaster {
union _ULARGE_INTEGER {
    unsigned __int64 QuadPart;
};

extern void BSSimpleList_char_RemoveAll_TESFile(BSSimpleList<char*>*, void*, void*);
extern void BSSimpleList_ULARGE_INTEGER_RemoveAll(BSSimpleList<_ULARGE_INTEGER*>*, void*, void*);

struct MemoryContextScope {
    unsigned uiPrevious;
    MemoryContextScope(unsigned uiContext) : uiPrevious(etMemContextS) {
        etMemContextS = uiContext;
    }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

template <class T>
static __forceinline void ListRemoveAll(BSSimpleList<T>* p);

template <>
__forceinline void ListRemoveAll<char*>(BSSimpleList<char*>* p) {
    BSSimpleList_char_RemoveAll_TESFile(p, 0, 0);
}

template <>
__forceinline void ListRemoveAll<_ULARGE_INTEGER*>(BSSimpleList<_ULARGE_INTEGER*>* p) {
    BSSimpleList_ULARGE_INTEGER_RemoveAll(p, 0, 0);
}

template <class T>
static __forceinline bool ListIsEmpty(const BSSimpleList<T>* p) {
    return !p->m_pkNext && !p->m_item;
}

template <class T>
static __forceinline void ListDeleteNode(BSSimpleList<T>* pNode) {
    ListRemoveAll(pNode);
    MemoryManager::Instance().Deallocate(pNode, false);
}

template <class T>
static __forceinline void ListRemoveHead(BSSimpleList<T>* pList) {
    BSSimpleList<T>* pNext = pList->m_pkNext;
    if (pNext) {
        pList->m_pkNext = pNext->m_pkNext;
        pList->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        ListDeleteNode(pNext);
    } else {
        pList->m_item = 0;
    }
}

template <class T>
static __forceinline void ListRemove(BSSimpleList<T>* pList, T aItem) {
    if (!aItem || ListIsEmpty(pList))
        return;
    BSSimpleList<T>* pCur = pList;
    BSSimpleList<T>* pPrev = pList;
    do {
        if (pCur->m_item == aItem)
            break;
        pPrev = pCur;
        pCur = pCur->m_pkNext;
    } while (pCur);
    if (pCur) {
        if (pCur == pList) {
            ListRemoveHead(pList);
        } else {
            pPrev->m_pkNext = pCur->m_pkNext;
            pCur->m_pkNext = 0;
            ListDeleteNode(pCur);
        }
    }
}

class TESFile {
public:
    char pad000[0x338];
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    char pad35C[0x64];

    void RemoveMaster(unsigned int aiIndex);
};

// src: PC_PDB_2019 0x14012fe00
void TESFile::RemoveMaster(unsigned int aiIndex) {
    MemoryContextScope context(97);
    if (!aiIndex)
        return;

    BSSimpleList<char*>* pMaster = &listMasters;
    BSSimpleList<_ULARGE_INTEGER*>* pData = &listMastersData;
    BSSimpleList<char*>* pPrevMaster = 0;
    BSSimpleList<_ULARGE_INTEGER*>* pPrevData = 0;
    --aiIndex;

    while (pMaster && !ListIsEmpty(pMaster)) {
        if (!aiIndex) {
            _ULARGE_INTEGER* pDataItem = pData->m_item;
            char* pMasterItem = pMaster->m_item;
            if (pPrevMaster) {
                ListRemove(pPrevMaster, pMasterItem);
                ListRemove(pPrevData, pDataItem);
            } else {
                ListRemoveHead(pMaster);
                ListRemoveHead(pData);
            }
            MemoryManager::Instance().Deallocate(pMasterItem, false);
            MemoryManager::Instance().Deallocate(pDataItem, false);
            --iMasterCount;
            return;
        }
        --aiIndex;
        pPrevData = pData;
        pData = pData->m_pkNext;
        pPrevMaster = pMaster;
        pMaster = pMaster->m_pkNext;
    }
}
}   // namespace ns_TESFile_RemoveMaster

// @f4 0x140130570  shared/fileio/TESFile.cpp:3161
namespace ns_TESFile_AddToDataHandler {
// src: PC_PDB_2019 0x140130570
extern __declspec(thread) unsigned etMemContextS;struct MemoryContext{unsigned old;MemoryContext(unsigned n):old(etMemContextS){etMemContextS=n;}~MemoryContext(){etMemContextS=old;}};
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void*MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
class TESFile{public:void*unk0;void*unk8;void*unk10;void*unk18;void*unk20;void*unk28;void*unk30;void*unk38;void*unk40;void*unk48;void*unk50;void*unk58;void*unk60;void*unk68;void*unk70;void*unk78;void*unk80;void*unk88;void*unk90;void*unk98;void*unka0;void*unka8;void*unkb0;void*unkb8;void*unkc0;void*unkc8;void*unkd0;void*unkd8;void*unke0;void*unke8;void*unkf0;void*unkf8;void*unk100;void*unk108;void*unk110;void*unk118;void*unk120;void*unk128;void*unk130;void*unk138;void*unk140;void*unk148;void*unk150;void*unk158;void*unk160;void*unk168;void*unk170;void*unk178;void*unk180;void*unk188;void*unk190;void*unk198;void*unk1a0;void*unk1a8;void*unk1b0;void*unk1b8;void*unk1c0;void*unk1c8;void*unk1d0;void*unk1d8;void*unk1e0;void*unk1e8;void*unk1f0;void*unk1f8;void*unk200;void*unk208;void*unk210;void*unk218;void*unk220;void*unk228;void*unk230;void*unk238;void*unk240;void*unk248;void*unk250;void*unk258;void*unk260;void*unk268;void*unk270;void*unk278;void*unk280;void*unk288;void*unk290;void*unk298;void*unk2a0;void*unk2a8;void*unk2b0;void*unk2b8;void*unk2c0;void*unk2c8;void*unk2d0;void*unk2d8;void*unk2e0;void*unk2e8;void*unk2f0;void*unk2f8;void*unk300;void*unk308;void*unk310;void*unk318;void*unk320;void*unk328;unsigned fileHeaderInfo;unsigned m_Flags;bool IsActive()const{return(m_Flags>>2)&1;}void AddToDataHandler();};
struct DataHandler{void*unk0;void*unk8;void*unk10;void*unk18;void*unk20;void*unk28;void*unk30;void*unk38;void*unk40;void*unk48;void*unk50;void*unk58;void*unk60;void*unk68;void*unk70;void*unk78;void*unk80;void*unk88;void*unk90;void*unk98;void*unka0;void*unka8;void*unkb0;void*unkb8;void*unkc0;void*unkc8;void*unkd0;void*unkd8;void*unke0;void*unke8;void*unkf0;void*unkf8;void*unk100;void*unk108;void*unk110;void*unk118;void*unk120;void*unk128;void*unk130;void*unk138;void*unk140;void*unk148;void*unk150;void*unk158;void*unk160;void*unk168;void*unk170;void*unk178;void*unk180;void*unk188;void*unk190;void*unk198;void*unk1a0;void*unk1a8;void*unk1b0;void*unk1b8;void*unk1c0;void*unk1c8;void*unk1d0;void*unk1d8;void*unk1e0;void*unk1e8;void*unk1f0;void*unk1f8;void*unk200;void*unk208;void*unk210;void*unk218;void*unk220;void*unk228;void*unk230;void*unk238;void*unk240;void*unk248;void*unk250;void*unk258;void*unk260;void*unk268;void*unk270;void*unk278;void*unk280;void*unk288;void*unk290;void*unk298;void*unk2a0;void*unk2a8;void*unk2b0;void*unk2b8;void*unk2c0;void*unk2c8;void*unk2d0;void*unk2d8;void*unk2e0;void*unk2e8;void*unk2f0;void*unk2f8;void*unk300;void*unk308;void*unk310;void*unk318;void*unk320;void*unk328;void*unk330;void*unk338;void*unk340;void*unk348;void*unk350;void*unk358;void*unk360;void*unk368;void*unk370;void*unk378;void*unk380;void*unk388;void*unk390;void*unk398;void*unk3a0;void*unk3a8;void*unk3b0;void*unk3b8;void*unk3c0;void*unk3c8;void*unk3d0;void*unk3d8;void*unk3e0;void*unk3e8;void*unk3f0;void*unk3f8;void*unk400;void*unk408;void*unk410;void*unk418;void*unk420;void*unk428;void*unk430;void*unk438;void*unk440;void*unk448;void*unk450;void*unk458;void*unk460;void*unk468;void*unk470;void*unk478;void*unk480;void*unk488;void*unk490;void*unk498;void*unk4a0;void*unk4a8;void*unk4b0;void*unk4b8;void*unk4c0;void*unk4c8;void*unk4d0;void*unk4d8;void*unk4e0;void*unk4e8;void*unk4f0;void*unk4f8;void*unk500;void*unk508;void*unk510;void*unk518;void*unk520;void*unk528;void*unk530;void*unk538;void*unk540;void*unk548;void*unk550;void*unk558;void*unk560;void*unk568;void*unk570;void*unk578;void*unk580;void*unk588;void*unk590;void*unk598;void*unk5a0;void*unk5a8;void*unk5b0;void*unk5b8;void*unk5c0;void*unk5c8;void*unk5d0;void*unk5d8;void*unk5e0;void*unk5e8;void*unk5f0;void*unk5f8;void*unk600;void*unk608;void*unk610;void*unk618;void*unk620;void*unk628;void*unk630;void*unk638;void*unk640;void*unk648;void*unk650;void*unk658;void*unk660;void*unk668;void*unk670;void*unk678;void*unk680;void*unk688;void*unk690;void*unk698;void*unk6a0;void*unk6a8;void*unk6b0;void*unk6b8;void*unk6c0;void*unk6c8;void*unk6d0;void*unk6d8;void*unk6e0;void*unk6e8;void*unk6f0;void*unk6f8;void*unk700;void*unk708;void*unk710;void*unk718;void*unk720;void*unk728;void*unk730;void*unk738;void*unk740;void*unk748;void*unk750;void*unk758;void*unk760;void*unk768;void*unk770;void*unk778;void*unk780;void*unk788;void*unk790;void*unk798;void*unk7a0;void*unk7a8;void*unk7b0;void*unk7b8;void*unk7c0;void*unk7c8;void*unk7d0;void*unk7d8;void*unk7e0;void*unk7e8;void*unk7f0;void*unk7f8;void*unk800;void*unk808;void*unk810;void*unk818;void*unk820;void*unk828;void*unk830;void*unk838;void*unk840;void*unk848;void*unk850;void*unk858;void*unk860;void*unk868;void*unk870;void*unk878;void*unk880;void*unk888;void*unk890;void*unk898;void*unk8a0;void*unk8a8;void*unk8b0;void*unk8b8;void*unk8c0;void*unk8c8;void*unk8d0;void*unk8d8;void*unk8e0;void*unk8e8;void*unk8f0;void*unk8f8;void*unk900;void*unk908;void*unk910;void*unk918;void*unk920;void*unk928;void*unk930;void*unk938;void*unk940;void*unk948;void*unk950;void*unk958;void*unk960;void*unk968;void*unk970;void*unk978;void*unk980;void*unk988;void*unk990;void*unk998;void*unk9a0;void*unk9a8;void*unk9b0;void*unk9b8;void*unk9c0;void*unk9c8;void*unk9d0;void*unk9d8;void*unk9e0;void*unk9e8;void*unk9f0;void*unk9f8;void*unka00;void*unka08;void*unka10;void*unka18;void*unka20;void*unka28;void*unka30;void*unka38;void*unka40;void*unka48;void*unka50;void*unka58;void*unka60;void*unka68;void*unka70;void*unka78;void*unka80;void*unka88;void*unka90;void*unka98;void*unkaa0;void*unkaa8;void*unkab0;void*unkab8;void*unkac0;void*unkac8;void*unkad0;void*unkad8;void*unkae0;void*unkae8;void*unkaf0;void*unkaf8;void*unkb00;void*unkb08;void*unkb10;void*unkb18;void*unkb20;void*unkb28;void*unkb30;void*unkb38;void*unkb40;void*unkb48;void*unkb50;void*unkb58;void*unkb60;void*unkb68;void*unkb70;void*unkb78;void*unkb80;void*unkb88;void*unkb90;void*unkb98;void*unkba0;void*unkba8;void*unkbb0;void*unkbb8;void*unkbc0;void*unkbc8;void*unkbd0;void*unkbd8;void*unkbe0;void*unkbe8;void*unkbf0;void*unkbf8;void*unkc00;void*unkc08;void*unkc10;void*unkc18;void*unkc20;void*unkc28;void*unkc30;void*unkc38;void*unkc40;void*unkc48;void*unkc50;void*unkc58;void*unkc60;void*unkc68;void*unkc70;void*unkc78;void*unkc80;void*unkc88;void*unkc90;void*unkc98;void*unkca0;void*unkca8;void*unkcb0;void*unkcb8;void*unkcc0;void*unkcc8;void*unkcd0;void*unkcd8;void*unkce0;void*unkce8;void*unkcf0;void*unkcf8;void*unkd00;void*unkd08;void*unkd10;void*unkd18;void*unkd20;void*unkd28;void*unkd30;void*unkd38;void*unkd40;void*unkd48;void*unkd50;void*unkd58;void*unkd60;void*unkd68;void*unkd70;void*unkd78;void*unkd80;void*unkd88;void*unkd90;void*unkd98;void*unkda0;void*unkda8;void*unkdb0;void*unkdb8;void*unkdc0;void*unkdc8;void*unkdd0;void*unkdd8;void*unkde0;void*unkde8;void*unkdf0;void*unkdf8;void*unke00;void*unke08;void*unke10;void*unke18;void*unke20;void*unke28;void*unke30;void*unke38;void*unke40;void*unke48;void*unke50;void*unke58;void*unke60;void*unke68;void*unke70;void*unke78;void*unke80;void*unke88;void*unke90;void*unke98;void*unkea0;void*unkea8;void*unkeb0;void*unkeb8;void*unkec0;void*unkec8;void*unked0;void*unked8;void*unkee0;void*unkee8;void*unkef0;void*unkef8;void*unkf00;void*unkf08;void*unkf10;void*unkf18;void*unkf20;void*unkf28;void*unkf30;void*unkf38;void*unkf40;void*unkf48;void*unkf50;void*unkf58;void*unkf60;void*unkf68;void*unkf70;void*unkf78;void*unkf80;void*unkf88;void*unkf90;void*unkf98;void*unkfa0;void*unkfa8;BSSimpleList<TESFile*>files;void TESDataHandler_AddCompiledFile(TESFile*);};extern DataHandler*BSTSingletonSDMBase_pinstanceS_TESDataHandler;
struct FileNode:BSSimpleList<TESFile*>{FileNode(TESFile*p){m_item=p;m_pkNext=0;}};
void TESFile::AddToDataHandler(){MemoryContext context(0x56);BSSimpleList<TESFile*>*list=&BSTSingletonSDMBase_pinstanceS_TESDataHandler->files;BSSimpleList<TESFile*>*node=list;while(node){if(node->m_item==this)break;node=node->m_pkNext;}if(!node&&this){BSSimpleList<TESFile*>*last=list;while(last->m_pkNext)last=last->m_pkNext;if(last->m_item){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(FileNode),0,false);last->m_pkNext=memory?new(memory)FileNode(this):0;}else last->m_item=this;}if(IsActive())BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_AddCompiledFile(this);}
}   // namespace ns_TESFile_AddToDataHandler

// @f4 0x140131a60  shared/fileio/TESFile.cpp:2394
namespace ns_TESFile_GetChunkString {
class BSFixedString  // src: RTTI
{
public:
	BSFixedString& operator=(const char* a_string);

	const char* data;  // 00
};

class MemoryManager  // src: RTTI
{
public:
	class AutoScrapBuffer  // src: symbol registry
	{
	public:
		AutoScrapBuffer(uint64_t a_size, uint64_t a_alignment);
		~AutoScrapBuffer();

		void* data;  // 00
	};
};

class TESFile  // src: RTTI
{
public:
	bool GetChunkData(void* a_buffer, uint32_t a_size);
	bool GetChunkString(BSFixedString& a_string);

	uint8_t  unk000[0x2B8];
	uint32_t chunkSize;  // 2B8
};

bool TESFile::GetChunkString(BSFixedString& arOutString)
{
	uint32_t size = chunkSize;
	if (size) {
		MemoryManager::AutoScrapBuffer temp(size, 8);
		void* data = temp.data;
		GetChunkData(data, chunkSize);
		arOutString = static_cast<const char*>(data);
	}
	return true;
}
}   // namespace ns_TESFile_GetChunkString

// @f4 0x140132430  shared/fileio/TESFile.cpp:3604
namespace ns_TESFile_ClearThreadSafeFiles {
class TESFile;
struct ThreadSafeFileTable;
struct DeleteThreadSafeFile;

extern __declspec(thread) uint32_t etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

struct DeleteThreadSafeFile {};
void BSTScatterTableBase_KillTable_lambda_27b39169(ThreadSafeFileTable* table, DeleteThreadSafeFile& deleteFile, bool releaseStorage);

class TESFile {
public:
    void ClearThreadSafeFiles();
};

// src: PC_PDB_2019 0x140132430
void TESFile::ClearThreadSafeFiles()
{
    const size_t threadSafeFilesOffset = 0x18;
    const size_t capacityOffset = 4;
    const size_t freeEntriesOffset = 8;
    const uint32_t threadSafeFileContext = 0x61;
    AutoMemContext context(threadSafeFileContext);

    unsigned char* table = reinterpret_cast<unsigned char*>(this) + threadSafeFilesOffset;
    const uint32_t capacity = *reinterpret_cast<const uint32_t*>(table + capacityOffset);
    const uint32_t freeEntries = *reinterpret_cast<const uint32_t*>(table + freeEntriesOffset);
    const uint32_t usedEntries = capacity - freeEntries;
    if (usedEntries == 0)
        return;

    DeleteThreadSafeFile clearFn;
    BSTScatterTableBase_KillTable_lambda_27b39169(reinterpret_cast<ThreadSafeFileTable*>(table), clearFn, true);
}
}   // namespace ns_TESFile_ClearThreadSafeFiles

// @f4 0x140132500  shared/fileio/TESFile.cpp:4173
namespace ns_TESFile_DecompressCurrentForm {
extern __declspec(thread) unsigned etMemContextS;
extern unsigned formEnumString_2_iFormString;
extern unsigned char TESForm_GetFormTypeFromFormString(unsigned int aiFormString);
extern void *ourRealloc(void *apPtr, unsigned __int64 aSize);
extern void *ourMalloc(unsigned __int64 aSize);
extern void *scrapMalloc(void *, unsigned, unsigned __int64);
extern void scrapFree(void *, void *);

class MemoryManager {
public:
    struct AutoScrapBuffer {
        char *data;
        AutoScrapBuffer(unsigned __int64, unsigned __int64);
        ~AutoScrapBuffer();
    };
};

struct BSFile {
    virtual void Destroy() = 0;
    virtual void Open() = 0;
    virtual void Close() = 0;
    virtual void Seek() = 0;
    virtual void Write() = 0;
    virtual unsigned __int64 ReadData(void *, unsigned __int64) = 0;
    unsigned __int64 position;
    unsigned __int64 Read(void *data, unsigned __int64 size) {
        unsigned __int64 count = ReadData(data, size);
        position += count;
        return count;
    }
};

struct ZStream {
    char *next_in;
    unsigned avail_in, total_in;
    char *next_out;
    unsigned avail_out, total_out;
    char *msg;
    void *state;
    void *(*zalloc)(void *, unsigned, unsigned __int64);
    void (*zfree)(void *, void *);
    void *opaque;
    int data_type;
    unsigned adler, reserved;
};
extern int inflateInit_2(ZStream *, const char *, int);
extern "C" int inflate(ZStream *, int);
extern "C" int inflateEnd(ZStream *);

struct TESFile {
    char fileState[0x50];
    BSFile *m_pFile;
    char formState[0x29c-0x58];
    struct { unsigned form, length, flags; } m_currentform;
    char groupState[0x398-0x2a8];
    char *pDecompressedFormBuffer;
    unsigned iDecompressedFormBufferSize;
    void *pReservedDecompressionBuffer;
    unsigned iReservedDecompressionBufferSize;
    void ClearDecompressedFormBuffer() {
        if (pDecompressedFormBuffer) {
            pDecompressedFormBuffer = 0;
            iDecompressedFormBufferSize = 0;
        }
    }
protected:
    void DecompressCurrentForm();
};

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x140132500
void TESFile::DecompressCurrentForm()
{
    MemoryContext scope(12);
    if (m_currentform.length && m_currentform.form != formEnumString_2_iFormString &&
        (m_currentform.flags & 0x40000) && TESForm_GetFormTypeFromFormString(m_currentform.form)) {
        MemoryManager::AutoScrapBuffer buffer(m_currentform.length + 1, 8);
        char *data = buffer.data;
        if (data && m_pFile->Read(data, m_currentform.length) == m_currentform.length) {
            unsigned size = *reinterpret_cast<unsigned *>(data);
            char *compressed = data + 4;
            data[m_currentform.length] = 0;
            if (pReservedDecompressionBuffer) {
                if (size > iReservedDecompressionBufferSize) {
                    pReservedDecompressionBuffer = ourRealloc(pReservedDecompressionBuffer, size);
                    iReservedDecompressionBufferSize = size;
                }
            } else {
                pReservedDecompressionBuffer = ourMalloc(size);
            }
            pDecompressedFormBuffer = static_cast<char *>(pReservedDecompressionBuffer);
            iDecompressedFormBufferSize = size;

            ZStream zstream;
            __int64 localState[0x1bf0/8];
            zstream.zalloc = scrapMalloc;
            zstream.zfree = scrapFree;
            zstream.opaque = 0;
            zstream.avail_in = 0;
            zstream.next_in = 0;
            zstream.state = localState;
            if (inflateInit_2(&zstream, "1.2.7", sizeof(zstream))) {
                inflateEnd(&zstream);
                ClearDecompressedFormBuffer();
                return;
            }
            zstream.avail_in = m_currentform.length - 4;
            zstream.next_in = compressed;
            zstream.avail_out = size;
            zstream.next_out = pDecompressedFormBuffer;
            int result = inflate(&zstream, 0);
            if (result == -2 || result == 2 || result == -3 || result == -4) {
                inflateEnd(&zstream);
                ClearDecompressedFormBuffer();
                return;
            }
            if (result != 1) {
                inflateEnd(&zstream);
                ClearDecompressedFormBuffer();
                return;
            }
            inflateEnd(&zstream);
        }
    }
}
}   // namespace ns_TESFile_DecompressCurrentForm

// @f4 0x140132b60  shared/fileio/TESFile.cpp:3628
namespace ns_TESFile_GetThreadSafeFileForThread {
enum MEM_CONTEXT {};

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace NiFile {
enum OpenMode { READ_ONLY = 0 };
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140133de0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }
        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);
        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
struct BSTDefaultScatterTable {};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class BSFile {
public:
    class PageCache;
    void SetPageCache(const BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>& aspCache,
                      unsigned char aucCompileIndex);
};

class TESPageCache {
public:
    BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> spPageCache;
};

extern TESPageCache* BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS;

class TESFile;

class TESDataHandler {
public:
    uint64_t unk000;
    uint64_t pSinksA_pBuffer;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pObjectList;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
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
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t pRegionList;
    uint64_t unkF58;
    uint64_t arrayInteriorCells_m_pBase;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t arrayAddonNodes_m_pBase;
    uint64_t unkF80;
    uint64_t listBadForms_m_pkHead;
    uint64_t listBadForms_m_pkTail;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t pActiveFile;
    BSSimpleList<TESFile*> listFiles;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct FILE_HEADER {
    float fVersion;
    unsigned int iFormCount;
    int iNextID;
};

class TESFile {
public:
    TESFile(const char* apPath, const char* apFilename, unsigned int auiBufferSize, NiFile::OpenMode aeMode,
            TESFile* apParent);

    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    bool OpenTES(const char* apPath, const char* apFilename, NiFile::OpenMode aeMode, bool abUnknown);
    bool GenIndexTable(BSSimpleList<TESFile*>* apList, bool abUnknown);
    TESFile* GetThreadSafeFileForThread(unsigned int aiThreadID, unsigned int auiBufferSize);

    void SetCompileIndex(unsigned char aucIndex)
    {
        fileHeaderInfo.iNextID &= ~0xff000000;
        cCompileIndex = aucIndex;
        fileHeaderInfo.iNextID |= aucIndex << 24;
        if (m_pFile && BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS && aucIndex != 0xfe)
            m_pFile->SetPageCache(BSTSingletonExplicit_TESPageCache_QinstancePtr_pInstanceS->spPageCache, aucIndex);
    }

    unsigned int m_lastError;
    TESFile* pThreadSafeParent;
    BSTHashMap<unsigned int, TESFile*, BSTDefaultScatterTable> ThreadSafeFileMap;
    uint64_t spPageCache_pPtr;
    uint64_t m_pLockedFile;
    BSFile* m_pFile;
    uint64_t pFormUserDataBitArray;
    uint64_t pFormVersionBitArray;
    uint64_t pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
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
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t m_FileInfo_uiFileSize;
    FILE_HEADER fileHeaderInfo;
    unsigned int m_Flags;
    uint64_t listMasters_m_item;
    uint64_t listMasters_m_pkNext;
    uint64_t listMastersData_m_item;
    uint64_t listMastersData_m_pkNext;
    uint64_t unk358;
    uint64_t m_pMasterPtrs;
    uint64_t unk368;
    unsigned char cCompileIndex;
    unsigned short sSmallFileCompileIndex;
    uint32_t unk374;
    uint64_t cCreatedBy_pString;
    uint64_t unk380;
    uint64_t cSummary_pString;
    uint64_t unk390;
    uint64_t pDecompressedFormBuffer;
    uint64_t unk3A0;
    uint64_t pReservedDecompressionBuffer;
    uint64_t unk3B0;
    void* pInteriorCellOffsetData;
};

// src: PC_PDB_2019 0x140132b60
TESFile* TESFile::GetThreadSafeFileForThread(unsigned int aiThreadID, unsigned int auiBufferSize)
{
    TESFile* pretfile;
    if (!ThreadSafeFileMap.GetAt(aiThreadID, pretfile) || !pretfile) {
        AutoMemContext kContext(static_cast<MEM_CONTEXT>(0x61), false, 0, 0);
        pretfile = new TESFile(m_Path, m_Filename, auiBufferSize, NiFile::READ_ONLY, this);
        TESFile* pFile = pretfile;
        if (m_Flags & 1)
            pFile->m_Flags |= 1;
        else
            pFile->m_Flags &= ~1u;
        pFile->SetCompileIndex(cCompileIndex);
        pFile->sSmallFileCompileIndex = sSmallFileCompileIndex;
        pFile->GenIndexTable(&BSTSingletonSDMBase_pinstanceS_TESDataHandler->listFiles, false);

        TESFile* pParent = this;
        while (pParent->pThreadSafeParent)
            pParent = pParent->pThreadSafeParent;
        pFile->pThreadSafeParent = pParent;

        pFile->OpenTES(pFile->m_Path, pFile->m_Filename, NiFile::READ_ONLY, false);
        ThreadSafeFileMap.SetAt(aiThreadID, pretfile);
        pFile->pInteriorCellOffsetData = pInteriorCellOffsetData;
    }
    return pretfile;
}
}   // namespace ns_TESFile_GetThreadSafeFileForThread

// @f4 0x140133170  shared/fileio/TESFile.cpp:3964
namespace ns_TESFile_SetTempIDOwnedByFile {
extern unsigned tls_index;                     // _tls_index  // src: PDB 1.10.155
extern "C" __declspec(thread) int etMemContextS;   // thread-local load marker

extern const unsigned char NiTMapBase_vftable_uint_TESFile[];
extern const unsigned char NiTMap_unsigned_int_TESFile_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 TESFile_pOwnedTempIDMap;
extern unsigned TESFile_iOwnerFileCount;

void memset_2(__int64, int, __int64);
void NiTMapBase_SetAt_uint_TESFile(void*, unsigned int, void*);
void* MemoryManager_Allocate(void*, unsigned int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);
void* NiMalloc_uint64(unsigned int);

struct NiTMap
{
    void* vtable;
    unsigned int m_uiHashSize;
    void* m_ppkHashTable;
    unsigned int m_uiCount;
};

struct TESFile
{
    char pad[0x334];
    unsigned int m_Flags;
};

// Saves and replaces the thread-local load marker for the scope.
struct LoadTagScope
{
    int saved;
    LoadTagScope() : saved(etMemContextS) { etMemContextS = 0x61; }
    ~LoadTagScope() { etMemContextS = saved; }
};

// TESFile::SetTempIDOwnedByFile  // src: PDB 1.10.155
void TESFile_SetTempIDOwnedByFile(unsigned int aiID, TESFile* apFile)
{
    LoadTagScope scope;

    NiTMap* map = (NiTMap*)TESFile_pOwnedTempIDMap;
    if ( map == nullptr )
    {
        if ( MemoryManager_Instance_uiinitFence != 2 )
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        map = (NiTMap*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        if ( map != nullptr )
        {
            map->vtable = (void*)NiTMapBase_vftable_uint_TESFile;
            map->m_uiHashSize = 1001;
            map->m_uiCount = 0;
            void* table = NiMalloc_uint64(0x1f48);
            map->m_ppkHashTable = table;
            size_t tableSize = 8LL * map->m_uiHashSize;
            memset_2((__int64)table, 0, (__int64)tableSize);
            map->vtable = (void*)NiTMap_unsigned_int_TESFile_vftable;
        }
        else
        {
            map = nullptr;
        }
        TESFile_pOwnedTempIDMap = (__int64)map;
    }

    NiTMapBase_SetAt_uint_TESFile(map, aiID, apFile);

    TESFile* file = apFile;
    unsigned int flags = file->m_Flags;
    if ( (flags & 0x20) == 0 )
    {
        file->m_Flags = flags | 0x20;
        ++TESFile_iOwnerFileCount;
    }
}
}   // namespace ns_TESFile_SetTempIDOwnedByFile

// @f4 0x140133420  shared/fileio/TESFile.cpp:3913
namespace ns_TESFile_RemoveFromOwnedIDMap {
class TESFile;

enum MEM_CONTEXT {
    MEM_CONTEXT_TESFILE = 0x61
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

void* NiMalloc(size_t auiSize);
void NiFree(void* apMem);

struct AutoMemContext {
    AutoMemContext(MEM_CONTEXT eNewContext) {
        m_eOldContext = etMemContextS;
        etMemContextS = eNewContext;
    }

    ~AutoMemContext() {
        etMemContextS = m_eOldContext;
    }

    MEM_CONTEXT m_eOldContext;
};

struct Block64 {
    uint64_t Q0;
    uint64_t Q1;
    uint64_t Q2;
    uint64_t Q3;
    uint64_t Q4;
    uint64_t Q5;
    uint64_t Q6;
    uint64_t Q7;
};

struct Block512 {
    Block64 B0;
    Block64 B1;
    Block64 B2;
    Block64 B3;
    Block64 B4;
    Block64 B5;
    Block64 B6;
    Block64 B7;
};

template <class T>
class NiTMallocInterface {
public:
    static T* Allocate(unsigned int auiNumElements) {
        return static_cast<T*>(NiMalloc(sizeof(T) * auiNumElements));
    }

    static void Deallocate(T* apArray) {
        NiFree(apArray);
    }
};

template <class T, class TAlloc>
class __declspec(novtable) NiTArray {
public:
    NiTArray(unsigned int auiMaxSize = 0, unsigned int auiGrowBy = 1) {
        m_usMaxSize = static_cast<uint16_t>(auiMaxSize);
        m_usGrowBy = static_cast<uint16_t>(auiGrowBy);
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0) {
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        } else {
            m_pBase = NULL;
        }
    }

    virtual ~NiTArray() {
        TAlloc::Deallocate(m_pBase);
    }

    void SetSize(unsigned int auiNewSize);

    const T& GetAt(unsigned int auiIndex) const {
        return m_pBase[auiIndex];
    }

    void SetAt(unsigned int auiIndex, const T& arElement) {
        if (auiIndex >= m_usSize) {
            m_usSize = static_cast<uint16_t>(auiIndex + 1);
            if (arElement != 0) {
                ++m_usESize;
            }
        } else {
            if (arElement != 0) {
                if (m_pBase[auiIndex] == 0) {
                    ++m_usESize;
                }
            } else if (m_pBase[auiIndex] != 0) {
                --m_usESize;
            }
        }
        m_pBase[auiIndex] = arElement;
    }

    void SetAtGrow(unsigned int auiIndex, const T& arElement) {
        if (auiIndex >= m_usMaxSize) {
            SetSize(auiIndex + m_usGrowBy);
        }
        SetAt(auiIndex, arElement);
    }

protected:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetSize(unsigned int auiNewSize) {
    if (auiNewSize == m_usMaxSize) {
        return;
    }
    unsigned int i;
    if (auiNewSize < m_usSize) {
        for (i = auiNewSize; i < m_usSize; ++i) {
            if (m_pBase[i] != 0) {
                m_pBase[i] = 0;
                --m_usESize;
            }
        }
        m_usSize = static_cast<uint16_t>(auiNewSize);
    }
    T* pSaveBase = m_pBase;
    m_usMaxSize = static_cast<uint16_t>(auiNewSize);
    if (auiNewSize > 0) {
        m_pBase = TAlloc::Allocate(m_usMaxSize);
        for (i = 0; i < m_usSize; ++i) {
            m_pBase[i] = pSaveBase[i];
        }
        for (i = m_usSize; i < m_usMaxSize; ++i) {
            m_pBase[i] = 0;
        }
    } else {
        m_pBase = NULL;
    }
    TAlloc::Deallocate(pSaveBase);
}

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(unsigned int auiMaxSize = 0, unsigned int auiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(auiMaxSize, auiGrowBy) {}

};

typedef void* NiTMapIterator;

template <class TAllocator, class TKEY, class TVAL>
class NiTMapBase {
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY aKey) const;

    void RemoveAll();
    bool RemoveAt(TKEY aKey);

    NiTMapIterator GetFirstPos() const {
        for (unsigned int i = 0; i < m_uiHashSize; i++) {
            if (m_ppkHashTable[i])
                return m_ppkHashTable[i];
        }
        return 0;
    }

    void GetNext(NiTMapIterator& pos, TKEY& key, TVAL& val) const {
        NiTMapItem<TKEY, TVAL>* pkItem = (NiTMapItem<TKEY, TVAL>*) pos;
        key = pkItem->m_key;
        val = pkItem->m_val;
        if (pkItem->m_pkNext) {
            pos = pkItem->m_pkNext;
            return;
        }
        unsigned int i = KeyToHashIndex(pkItem->m_key);
        for (++i; i < m_uiHashSize; i++) {
            pkItem = m_ppkHashTable[i];
            if (pkItem) {
                pos = pkItem;
                return;
            }
        }
        pos = 0;
    }

    uint32_t m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
};

typedef NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile*> >, unsigned int, TESFile*> OwnedIDMap;

extern "C" {
extern OwnedIDMap* TESFile_pOwnedTempIDMap;
extern uint32_t TESFile_iOwnerFileCount;
}

class TESFile {
public:
    void RemoveFromOwnedIDMap();

    Block512 Chunk0;
    Block64 Chunk1;
    Block64 Chunk2;
    Block64 Chunk3;
    Block64 Chunk4;
    uint64_t Field300;
    uint64_t Field308;
    uint64_t Field310;
    uint64_t Field318;
    uint64_t m_FileInfo_uiFileSize;
    uint64_t Field328;
    uint32_t fileHeaderInfo_iNextFormID;
    uint32_t m_Flags;
};

// src: PC_PDB_2019 0x140133420
void TESFile::RemoveFromOwnedIDMap() {
    AutoMemContext oMemContext(MEM_CONTEXT_TESFILE);

    if ((m_Flags & 0x20u) != 0) {
        m_Flags &= ~0x20u;
        if (--TESFile_iOwnerFileCount == 0) {
            TESFile_pOwnedTempIDMap->RemoveAll();
            delete TESFile_pOwnedTempIDMap;
            TESFile_pOwnedTempIDMap = NULL;
        } else {
            NiTPrimitiveArray<unsigned int> ownedIDs(100, 100);
            uint32_t uiCount = 0;
            NiTMapIterator pPos = TESFile_pOwnedTempIDMap->GetFirstPos();
            while (pPos) {
                unsigned int uiKey;
                TESFile* pFile;
                TESFile_pOwnedTempIDMap->GetNext(pPos, uiKey, pFile);
                if (pFile == this) {
                    ownedIDs.SetAtGrow(uiCount++, uiKey);
                }
            }

            for (uint32_t i = 0; i < uiCount; ++i) {
                TESFile_pOwnedTempIDMap->RemoveAt(ownedIDs.GetAt(i));
            }
        }
    }
}
}   // namespace ns_TESFile_RemoveFromOwnedIDMap

// @f4 0x1429aa570  shared/fileio/TESFile.cpp:87
namespace ns_init_bEnableFileStreamerForESM {
// src: PC_PDB_2019 0x1429aa570: bEnableFileStreamerForESM. One definition, two functions: its dynamic initializer 0x1429aa570 and its atexit
// destructor 0x142b56ff0.
SettingT<INISettingCollection> bEnableFileStreamerForESM("bEnableFileStreamerForESM:General", true);
}   // namespace ns_init_bEnableFileStreamerForESM

// @f4 0x1429aa5d0  shared/fileio/TESFile.cpp:72
// src: PC_PDB_2019 0x1429aa5d0: fMasterFilePreLoadMB. One definition, two functions: its dynamic initializer 0x1429aa5d0 and its atexit
// destructor 0x142b57030.
SettingT<INISettingCollection> fMasterFilePreLoadMB("fMasterFilePreLoadMB:General", 40.0f);

// @f4 0x1429aa640  shared/fileio/TESFile.cpp:88
namespace ns_init_iESMFileStreamerPriority {
// src: PC_PDB_2019 0x1429aa640: iESMFileStreamerPriority. One definition, two functions: its dynamic initializer 0x1429aa640 and its atexit
// destructor 0x142b57070.
SettingT<INISettingCollection> iESMFileStreamerPriority("iESMFileStreamerPriority:General", 1);
}   // namespace ns_init_iESMFileStreamerPriority

// @f4 0x142b56ff0
// src: PC_PDB_2019 0x1429aa570: bEnableFileStreamerForESM. One definition, two functions: its dynamic initializer 0x1429aa570 and its atexit
// destructor 0x142b56ff0.
SettingT<INISettingCollection> bEnableFileStreamerForESM("bEnableFileStreamerForESM:General", true);

// @f4 0x142b57030
namespace ns_atexit_fMasterFilePreLoadMB {
// src: PC_PDB_2019 0x1429aa5d0: fMasterFilePreLoadMB. One definition, two functions: its dynamic initializer 0x1429aa5d0 and its atexit
// destructor 0x142b57030.
SettingT<INISettingCollection> fMasterFilePreLoadMB("fMasterFilePreLoadMB:General", 40.0f);
}   // namespace ns_atexit_fMasterFilePreLoadMB

// @f4 0x142b57070
// src: PC_PDB_2019 0x1429aa640: iESMFileStreamerPriority. One definition, two functions: its dynamic initializer 0x1429aa640 and its atexit
// destructor 0x142b57070.
SettingT<INISettingCollection> iESMFileStreamerPriority("iESMFileStreamerPriority:General", 1);
