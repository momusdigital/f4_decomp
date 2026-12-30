// Functions of bssystem/BSTBTreeFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BSSystemFile.h"

// @f4 0x141b59380  bssystem/BSTBTreeFile.cpp:133
namespace ns_BSBTreeFile_PageFile_dtor {
// BSBTreeFile::PageFile destructor  // src: PDB 1.10.155


struct PageFile {
    BSSystemFile File;
    unsigned int uiOwnerCount;
    unsigned int uiPhysicalSize;
    unsigned int uiLogicalSize;
    unsigned int uiPageSize;
    unsigned int uiPageShift;
    bool bValid;
};

struct Params {
    unsigned int uiMagic;
    unsigned int uiLogicalSize;
    unsigned int uiPageSize;
    unsigned int uiPageShift;
};

enum ErrorCode { EC_NONE = 0 };

extern ErrorCode BSSystemFile_DoSeek(PageFile* file, long long offset, int origin, long long* transferred);
extern ErrorCode BSSystemFile_DoWrite(PageFile* file, const Params* params, unsigned int size, long long* transferred);
extern void BSSystemFile_dtor(PageFile* file);

void BSBTreeFile_PageFile_dtor(PageFile* thisPtr)
{
    if (thisPtr->bValid) {
        Params params;
        params.uiMagic = 0x9A6EF17E;
        params.uiLogicalSize = thisPtr->uiLogicalSize;
        params.uiPageSize = thisPtr->uiPageSize;
        params.uiPageShift = thisPtr->uiPageShift;
        long long transferred;
        ErrorCode status = BSSystemFile_DoSeek(thisPtr, 0, BSSystemFile::SM_SET, &transferred);
        thisPtr->File.uiFlags = (thisPtr->File.uiFlags & 0x80000000) | status;
        if (status == EC_NONE) {
            ErrorCode writeStatus = BSSystemFile_DoWrite(thisPtr, &params, 16, &transferred);
            thisPtr->File.uiFlags = (thisPtr->File.uiFlags & 0x80000000) | writeStatus;
        }
    }
    BSSystemFile_dtor(thisPtr);
}
}   // namespace ns_BSBTreeFile_PageFile_dtor

// @f4 0x141b59470  bssystem/BSTBTreeFile.cpp:181
namespace ns_BSBTreeFile_PageFile_Read {
class BSSystemFile
{
public:
	enum ErrorCode
	{
		kErrorNone = 0,
		kErrorInvalidOffset = 6
	};

	ErrorCode ReadAt(void* apDest, unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned __int64& arRead) const
	{
		ErrorCode eError = DoReadAt(apDest, auiSize, auiOffset, arRead);
		uiState = (uiState & 0x80000000) | eError;
		return eError;
	}

private:
	ErrorCode DoReadAt(void* apDest, unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned __int64& arRead) const;

	mutable unsigned int uiState; // the last error in the low 31 bits, a flag in bit 31
	void* hFile;
};

namespace BSBTreeFile
{
	class PageFile
	{
	public:
		BSSystemFile::ErrorCode Read(void* apDest, unsigned __int64 auiPageIndex);

		BSSystemFile File;
		unsigned int uiOwnerCount;
		unsigned int uiPhysicalSize;
		unsigned int uiLogicalSize;
		unsigned int uiPageSize;
		unsigned int uiPageShift;
		bool bValid;
	};

	// src: PC_PDB_2019 0x141b59470 (BSSystem/BSTBTreeFile.cpp)
	BSSystemFile::ErrorCode PageFile::Read(void* apDest, unsigned __int64 auiPageIndex)
	{
		unsigned __int64 ult = 0;
		const unsigned __int64 uiOffset = auiPageIndex << uiPageShift;
		if (uiOffset && uiOffset < uiPhysicalSize)
			return File.ReadAt(apDest, uiPageSize, uiOffset, ult);
		return BSSystemFile::kErrorInvalidOffset;
	}
}
}   // namespace ns_BSBTreeFile_PageFile_Read

// @f4 0x141b594d0  bssystem/BSTBTreeFile.cpp:198
namespace ns_BSBTreeFile_PageFile_Write {
// src: PC_PDB_2019 0x141b594d0 (BSBTreeFile::PageFile::Write in BSSystem/BSTBTreeFile.cpp)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

// src: PC_PDB_2019 (BSSystemFile)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_NONE = 0,
        BSSF_NOT_EXIST = 1,
        BSSF_INVALID_PATH = 2,
        BSSF_FILE_ERROR = 3,
        BSSF_INVALID_TYPE = 4,
        BSSF_MEMORY_ERROR = 5,
        BSSF_INVALID_PARAM = 6
    };

    enum SeekMode
    {
        BSSF_SEEK_SET = 0,
        BSSF_SEEK_CUR = 1,
        BSSF_SEEK_END = 2
    };

    // Seeks and keeps the result as the file's last error.
    ErrorCode Seek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& auiPos)
    {
        ErrorCode eError = DoSeek(aiOffset, aeMode, auiPos);
        uiFlags &= 0x80000000;
        uiFlags |= eError;
        return eError;
    }

    // Writes and keeps the result as the file's last error.
    ErrorCode Write(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten)
    {
        ErrorCode eError = DoWrite(apBuffer, auiBytes, auiWritten);
        uiFlags &= 0x80000000;
        uiFlags |= eError;
        return eError;
    }

    unsigned int uiFlags;   // 0x00: the last error, with the top bit kept
    void* hFile;            // 0x08

private:
    ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& auiPos) const;
    ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWritten) const;
};

namespace BSBTreeFile
{
// src: PC_PDB_2019 (BSBTreeFile::PageFile)
class PageFile
{
public:
    BSSystemFile::ErrorCode Write(const void* apSrc, unsigned __int64 auiPageIndex);

    BSSystemFile File;            // 0x00
    unsigned int uiOwnerCount;    // 0x10
    unsigned int uiPhysicalSize;  // 0x14
    unsigned int uiLogicalSize;   // 0x18
    unsigned int uiPageSize;      // 0x1c
    unsigned int uiPageShift;     // 0x20
    bool bValid;                  // 0x24
};

// Writes one page at its place in the file; page 0 and pages past the logical end are refused.
BSSystemFile::ErrorCode PageFile::Write(const void* apSrc, unsigned __int64 auiPageIndex)
{
    unsigned __int64 ult = 0;
    BSSystemFile::ErrorCode eError = BSSystemFile::BSSF_INVALID_PARAM;
    unsigned __int64 uiOffset = auiPageIndex << uiPageShift;
    if (uiOffset && uiOffset < uiLogicalSize)
    {
        eError = File.Seek(uiOffset, BSSystemFile::BSSF_SEEK_SET, ult);
        if (eError == BSSystemFile::BSSF_NONE && ult == uiOffset)
        {
            eError = File.Write(apSrc, uiPageSize, ult);
            if (uiOffset + uiPageSize > uiPhysicalSize)
                uiPhysicalSize = (unsigned int)(uiOffset + uiPageSize);
        }
    }
    return eError;
}
}
}   // namespace ns_BSBTreeFile_PageFile_Write

// @f4 0x141b59590  bssystem/BSTBTreeFile.cpp:226
// Reasoned: the power-of-two capacity for 1.5 times the count (at most 2^31).
uint32_t BSBTreeFile_PageInfoTable_QRequiredTableSize(uint32_t count)
{
    uint32_t wanted = (count * 3) >> 1;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < wanted && steps-- != 0)
        size += size;
    return size;
}

// @f4 0x141b595c0  bssystem/BSTBTreeFile.cpp:267
uint64_t * BSBTreeFile_PageInfoTable_ctor(uint64_t *self,uint64_t appTable,uint32_t auiTableSize,uint64_t apInfoA,uint32_t auiPageCount)
{
  uint64_t *value1;
  uint64_t value2;
  int64_t index;

  index = 0;
  self[2] = appTable;
  self[3] = apInfoA;
  *(uint32_t *)(self + 4) = auiTableSize;
  *self = 0;
  self[1] = 0;
  *(uint64_t *)((int64_t)self + 0x24) = 0;
  if (auiPageCount != 0) {
    value2 = (uint64_t)auiPageCount;
    do {
      value1 = (uint64_t *)(self[3] + index);
      index = index + 0x18;
      *value1 = *self;
      *self = (uint64_t)value1;
      value2 = value2 - 1;
    } while (value2 != 0);
    memset((void *)(self[2]), (int)(0), (size_t)((uint64_t)auiTableSize << 3));
  }
  return self;
}

// @f4 0x141b59630  bssystem/BSTBTreeFile.cpp:286
// Does nothing (an empty override or callback).
void BSBTreeFile_PageInfoTable_dtor()
{
}

// @f4 0x141b59640  bssystem/BSTBTreeFile.cpp:402
namespace ns_BSBTreeFile_PageInfoTable_AcquireInfo_BSTBTreeFile {
namespace BSBTreeFile {
struct PageInfo {
  enum { kActive = 0x20000000u, kOnLRU = 0x40000000u, kDirty = 0x80000000u };
  PageInfo *pLeft;
  PageInfo *pRight;
  unsigned uiFlags;
  unsigned uiData;
};
}
extern char uiPageCacheTombstone; // Deleted slot marker

namespace BSBTreeFile {
class PageInfoTable {
public:
  PageInfo *pAvail;
  PageInfo *pLRU;
  PageInfo **ppTable;
  PageInfo *pInfoA;
  unsigned uiTableSize;
  unsigned uiActiveCount;
  unsigned uiDirtyOnLRU;

  void RemoveFromLRU(PageInfo *apInfo) {
    PageInfo *pRight = apInfo->pRight;
    if (pRight == apInfo) {
      pLRU = 0;
    } else {
      if (pLRU == apInfo)
        pLRU = pRight;
      pRight->pLeft = apInfo->pLeft;
      apInfo->pLeft->pRight = pRight;
    }
    apInfo->uiFlags &= ~PageInfo::kOnLRU;
    apInfo->pRight = 0;
    apInfo->pLeft = 0;
    uiDirtyOnLRU -= apInfo->uiFlags >> 31;
  }

  bool AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex, unsigned __int64 &aruiDirtyIndex,
                   unsigned __int64 &aruiCached, unsigned __int64 auiToAcquireIfCached);

private:
  PageInfo *GetPage(unsigned __int64 &aruiDirtyIndex) {
    PageInfo *pNew = pAvail;
    if (pNew) {
      pAvail = pNew->pLeft;
      pNew->pLeft = 0;
      aruiDirtyIndex = 0;
    } else {
      pNew = PopLRU();
      if (pNew)
        aruiDirtyIndex = (pNew->uiFlags & PageInfo::kDirty) ? pNew->uiData : 0;
    }
    return pNew;
  }

  PageInfo *PopLRU();
};

// src: PC_PDB_2019 0x141b59640
bool PageInfoTable::AcquireInfo(PageInfo *&arpPage, unsigned __int64 auiPageIndex,
                                unsigned __int64 &aruiDirtyIndex, unsigned __int64 &aruiCached,
                                unsigned __int64 auiToAcquireIfCached) {
  PageInfo *pInfo = 0;
  const unsigned invalidIndex = ~0u;
  unsigned freeIndex = invalidIndex;
  unsigned count = uiTableSize;
  const unsigned mask = uiTableSize - 1;
  unsigned index = static_cast<unsigned>(auiPageIndex) & mask;
  bool bDone = false;
  bool bSuccess = false;

  do {
    PageInfo *const &pEntry = ppTable[index];
    if (!pEntry) {
      if (freeIndex == invalidIndex)
        freeIndex = index;
      bDone = true;
    } else if (pEntry == reinterpret_cast<PageInfo *>(&uiPageCacheTombstone)) {
      if (freeIndex == invalidIndex)
        freeIndex = index;
    } else if (pEntry->uiData == auiPageIndex) {
      pInfo = pEntry;
      if (pInfo->uiFlags & PageInfo::kOnLRU) {
        RemoveFromLRU(pInfo);
        pInfo->uiFlags |= 1;
      } else {
        pInfo->uiFlags += static_cast<unsigned>(auiToAcquireIfCached);
      }
      bSuccess = true;
      aruiCached = 1;
      aruiDirtyIndex = 0;
      bDone = bSuccess;
    }
    index = (index * 5 + 1) & mask;
  } while (--count && !bDone);

  if (!pInfo) {
    pInfo = GetPage(aruiDirtyIndex);
    if (pInfo) {
      pInfo->uiFlags = PageInfo::kActive | 1;
      pInfo->uiData = static_cast<unsigned>(auiPageIndex);
      ppTable[freeIndex] = pInfo;
      ++uiActiveCount;
      aruiCached = 0;
      bSuccess = true;
    }
  }

  arpPage = pInfo;
  return bSuccess;
}
}
}   // namespace ns_BSBTreeFile_PageInfoTable_AcquireInfo_BSTBTreeFile

// @f4 0x141b59810  bssystem/BSTBTreeFile.cpp:494
namespace ns_BSBTreeFile_PageInfoTable_AcquireInfo_BSTBTreeFile_2 {
namespace BSBTreeFile {
struct PageInfo;
}
extern BSBTreeFile::PageInfo uiPageCacheTombstone;
namespace BSBTreeFile {
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    unsigned int uiFlags;
    unsigned int uiData;
};
class PageInfoTable
{
public:
    PageInfo* pAvail;
    PageInfo* pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    unsigned int uiTableSize;
    unsigned int uiActiveCount;
    unsigned int uiDirtyOnLRU;
    bool AcquireInfo(PageInfo*& arpPage, unsigned long long auiPageIndex, unsigned long long& aruiDirtyIndex);
private:
    PageInfo* PopLRU();
};
// src: PC_PDB_2019 0x141b59810
bool PageInfoTable::AcquireInfo(PageInfo*& arpPage, unsigned long long auiPageIndex, unsigned long long& aruiDirtyIndex)
{
    PageInfo* pPage = pAvail;
    if (pPage)
    {
        pAvail = pPage->pLeft;
        pPage->pLeft = 0;
        aruiDirtyIndex = 0;
    }
    else
    {
        pPage = PopLRU();
        if (pPage)
        {
            unsigned int d = (pPage->uiFlags & 0x80000000) ? pPage->uiData : 0;
            aruiDirtyIndex = d;
        }
    }
    bool bResult = false;
    if (pPage)
    {
        unsigned int uiSize = uiTableSize;
        unsigned int uiMask = uiSize - 1;
        unsigned int uiIndex = (unsigned int)auiPageIndex & uiMask;
        do
        {
            PageInfo* pExisting = ppTable[uiIndex];
            if (!pExisting || pExisting == &uiPageCacheTombstone)
            {
                pPage->uiFlags = 0x20000001;
                pPage->uiData = (unsigned int)auiPageIndex;
                ppTable[uiIndex] = pPage;
                ++uiActiveCount;
                bResult = true;
            }
            else
            {
                uiIndex = (uiIndex * 5 + 1) & uiMask;
            }
            --uiSize;
        } while (uiSize && !bResult);
    }
    arpPage = pPage;
    return bResult;
}
}
}   // namespace ns_BSBTreeFile_PageInfoTable_AcquireInfo_BSTBTreeFile_2

// @f4 0x141b59900  bssystem/BSTBTreeFile.cpp:534
namespace ns_BSBTreeFile_PageInfoTable_ReleaseInfo {
namespace BSBTreeFile
{
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    unsigned int uiFlags;
    unsigned int uiData;
};

class PageInfoTable
{
public:
    PageInfo* pAvail;
    PageInfo* pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    unsigned int uiTableSize;
    unsigned int uiActiveCount;
    unsigned int uiDirtyOnLRU;

    void ReleaseInfo(PageInfo*& arpPage);
};

// src: PC_PDB_2019 0x141b59900
void PageInfoTable::ReleaseInfo(PageInfo*& arpPage)
{
    unsigned int uiFlags = arpPage->uiFlags - 1;
    if ((uiFlags & 0x0FFFFFFFu) == 0)
    {
        if ((uiFlags & 0x10000000u) != 0)
        {
            arpPage->uiFlags = 0;
            arpPage->pLeft = pAvail;
            pAvail = arpPage;
        }
        else
        {
            if (pLRU)
            {
                arpPage->pRight = pLRU;
                arpPage->pLeft = pLRU->pLeft;
                pLRU->pLeft->pRight = arpPage;
                pLRU->pLeft = arpPage;
            }
            else
            {
                arpPage->pLeft = arpPage->pRight = arpPage;
                pLRU = arpPage;
            }
            uiDirtyOnLRU += (uiFlags >> 31);
            arpPage->uiFlags = uiFlags | 0x40000000u;
        }
        arpPage = 0;
    }
    else
    {
        arpPage->uiFlags = uiFlags;
    }
}
}
}   // namespace ns_BSBTreeFile_PageInfoTable_ReleaseInfo

// @f4 0x141b599b0  bssystem/BSTBTreeFile.cpp:582
namespace ns_BSBTreeFile_PageInfoTable_RemoveUnusedDirtyPages {
namespace BSBTreeFile
{
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    uint32_t uiFlags;
    uint32_t uiData;
};

class PageInfoTable
{
public:
    void RemoveUnusedDirtyPages(PageInfo const*& arpHead, bool abSort);

private:
    PageInfo* pAvail;
    PageInfo* pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    uint32_t uiTableSize;
    uint32_t uiActiveCount;
    uint32_t uiDirtyOnLRU;
};
}

extern unsigned int uiPageCacheTombstone;

// src: PC_PDB_2019 0x141b599b0
void BSBTreeFile::PageInfoTable::RemoveUnusedDirtyPages(PageInfo const*& arpHead, bool abSort)
{
    uint32_t remaining = uiDirtyOnLRU;
    PageInfo* pl = 0;

    if (remaining != 0)
    {
        PageInfo* page = pLRU;
        PageInfo* sentinel = reinterpret_cast<PageInfo*>(&uiPageCacheTombstone);
        do
        {
            PageInfo* next = page->pRight;
            if ((page->uiFlags & 0x40000000u) != 0)
            {
                const uint32_t mask = uiTableSize - 1;
                uint32_t slot = page->uiData & mask;
                bool found = false;
                do
                {
                    if (ppTable[slot] == page)
                    {
                        ppTable[slot] = sentinel;
                        --uiActiveCount;
                        found = true;
                    }
                    slot = (slot * 5 + 1) & mask;
                } while (!found);

                PageInfo* nextNode = page->pRight;
                if (nextNode == page)
                    pLRU = 0;
                else
                {
                    if (pLRU == page)
                        pLRU = nextNode;
                    nextNode->pLeft = page->pLeft;
                    page->pLeft->pRight = nextNode;
                }
                page->uiFlags &= ~0x40000000u;
                page->pLeft = 0;
                page->pRight = 0;
                uiDirtyOnLRU -= page->uiFlags >> 31;
                page->pLeft = pl;
                pl = page;
                page->uiFlags = 0;
                --remaining;
            }
            page = next;
        } while (remaining != 0);

        if (!abSort || pl == 0)
        {
            arpHead = pl;
            return;
        }

        PageInfo* output;

        uint32_t width = 1;
        for (;;)
        {
            PageInfo** tail = &output;
            output = 0;
            uint32_t runPairs = 0;
            while (pl != 0)
            {
                PageInfo* rightRun = pl;

                uint32_t leftCount = 0;
                uint32_t rightCount = width;
                uint32_t steps = width;
                ++runPairs;
                do
                {
                    rightRun = rightRun->pLeft;
                    ++leftCount;
                    --steps;
                } while (steps != 0 && rightRun != 0);

                while (leftCount || (rightCount && rightRun))
                {
                    PageInfo* node;
                    if (!leftCount)
                    {
                        node = rightRun;
                        rightRun = rightRun->pLeft;
                        --rightCount;
                    }
                    else if (!rightCount || !rightRun)
                    {
                        node = pl;
                        pl = pl->pLeft;
                        --leftCount;
                    }
                    else if (pl->uiData < rightRun->uiData)
                    {
                        node = pl;
                        pl = pl->pLeft;
                        --leftCount;
                    }
                    else
                    {
                        node = rightRun;
                        rightRun = rightRun->pLeft;
                        --rightCount;
                    }
                    *tail = node;
                    tail = &node->pLeft;
                }
                pl = rightRun;
            }
            width += width;
            *tail = 0;
            if (runPairs == 1)
                break;
            pl = output;
        }
        arpHead = output;
    }
    else
        arpHead = 0;
}
}   // namespace ns_BSBTreeFile_PageInfoTable_RemoveUnusedDirtyPages

// @f4 0x141b59bc0  bssystem/BSTBTreeFile.cpp:366
namespace ns_BSBTreeFile_PageInfoTable_AllocatePage {
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;
    uint32_t uiFlags;
    uint32_t uiData;

    uint32_t GetKey() const
    {
        return (uiFlags & 0x80000000u) ? uiData : 0;
    }
};

struct PageInfoTable
{
    PageInfo* pAvail;
    PageInfo* pLRU;

    PageInfo* BSBTreeFile_PageInfoTable_AllocatePage(size_t& previousKey);
};

PageInfo* BSBTreeFile_PageInfoTable_PopLRU(PageInfoTable* cache);

PageInfo* PageInfoTable::BSBTreeFile_PageInfoTable_AllocatePage(size_t& aruiDirtyIndex)
{
    PageInfo* node = pAvail;
    if (node)
    {
        pAvail = node->pLeft;
        node->pLeft = 0;
        aruiDirtyIndex = 0;
    }
    else
    {
        node = BSBTreeFile_PageInfoTable_PopLRU(this);
        if (node)
            aruiDirtyIndex = node->GetKey();
    }
    return node;
}
}   // namespace ns_BSBTreeFile_PageInfoTable_AllocatePage

// @f4 0x141b59c30  bssystem/BSTBTreeFile.cpp:348
namespace ns_BSBTreeFile_PageInfoTable_PopLRU {
// Cached entry: ring links, state flags (bit 30 queued, bit 31 pinned) and its hash.
struct PageInfo
{
    PageInfo* pLeft;
    PageInfo* pRight;  // 0x08
    uint32_t uiFlags;    // 0x10
    uint32_t uiData;     // 0x14
};

// Placeholder stored in a hash slot whose entry was removed.
extern uint32_t uiPageCacheTombstone;

// Cache: a ring of queued entries plus an open-addressed table of them.
struct PageInfoTable
{
    uint64_t pAvail;
    PageInfo* pLRU;       // 0x08
    PageInfo** ppTable;     // 0x10
    uint64_t pInfoA;
    uint32_t uiTableSize;      // 0x20
    uint32_t uiActiveCount;          // 0x24
    uint32_t uiDirtyOnLRU;   // 0x28

    PageInfo* BSBTreeFile_PageInfoTable_PopLRU();
};

// Takes the entry at the head of the ring out of the table and the ring and returns it (null when empty).
PageInfo* PageInfoTable::BSBTreeFile_PageInfoTable_PopLRU()
{
    PageInfo* entry = pLRU;
    if (entry)
    {
        uint32_t mask = uiTableSize - 1;
        uint32_t index = entry->uiData & mask;
        bool removed = false;
        do
        {
            if (ppTable[index] == entry)
            {
                ppTable[index] = reinterpret_cast<PageInfo*>(&uiPageCacheTombstone);
                --uiActiveCount;
                removed = true;
            }
            index = (index * 5 + 1) & mask;
        } while (!removed);

        PageInfo* next = entry->pRight;
        if (next == entry)
        {
            pLRU = 0;
        }
        else
        {
            if (pLRU == entry)
                pLRU = next;
            next->pLeft = entry->pLeft;
            entry->pLeft->pRight = next;
        }
        entry->uiFlags &= ~0x40000000u;
        entry->pRight = 0;
        entry->pLeft = 0;
        uiDirtyOnLRU -= entry->uiFlags >> 31;
    }
    return entry;
}
}   // namespace ns_BSBTreeFile_PageInfoTable_PopLRU

// @f4 0x141b59d30  bssystem/BSTBTreeFile.cpp:292
namespace ns_BSBTreeFile_PageInfoTable_RemoveFromTable {
// The open-addressed slot table: the slot block at 0x10, the capacity at 0x20
// (a power of two) and the live count at 0x24.  src: reasoned name
struct PageInfoTable {
    unsigned char pad00[0x10];
    void** ppTable;                    // 0x10
    unsigned char pad18[0x20 - 0x18];
    uint32_t uiTableSize;               // 0x20
    uint32_t uiActiveCount;                  // 0x24
};

// The key object as far as removal needs it: its stored hash at 0x14.
// src: reasoned name
struct PageInfo {
    unsigned char pad00[0x14];
    uint32_t uiData;                   // 0x14
};

// The vacated-slot marker object.  src: reasoned name (its first dword is
// 0xDEADBEEF and slot pointers are compared by identity)
extern "C" unsigned char uiPageCacheTombstone[];

// Removes the key from the open-addressed table.  src: reasoned name
void BSBTreeFile_PageInfoTable_RemoveFromTable(PageInfoTable* self, PageInfo* apPage)
{
    uint32_t mask = self->uiTableSize - 1;
    uint32_t index = apPage->uiData & mask;
    bool removed = false;

    do {
        if (self->ppTable[index] == apPage) {
            self->ppTable[index] = uiPageCacheTombstone;
            --self->uiActiveCount;
            removed = true;
        }

        index = (index * 5 + 1) & mask;
    } while (!removed);
}
}   // namespace ns_BSBTreeFile_PageInfoTable_RemoveFromTable

// @f4 0x141b59d90  bssystem/BSTBTreeFile.cpp:686
// A small record whose first field is a 32-bit value.
struct Record
{
    unsigned int value;
};

// src: reasoned name (assigns the value and returns the record).
Record* BSBTreeFile_MemoryPager_ctor(Record* self, unsigned int unused, unsigned int value)
{
    self->value = value;
    return self;
}

// @f4 0x141b59da0  bssystem/BSTBTreeFile.cpp:688
// Does nothing (an empty override or callback).
void BSBTreeFile_MemoryPager_dtor()
{
}

// @f4 0x141b59db0  bssystem/BSTBTreeFile.cpp:690
void* BSBTreeFile_MemoryPager_AllocatePage(void* a, void* b, void* c, int* done);

// src: reasoned; sets *done, then forwards everything to BSBTreeFile_MemoryPager_AllocatePage. Name unknown.
void* BSBTreeFile_MemoryPager_AcquireRoot(void* a, void* b, void* c, int* done)
{
    *done = 1;
    return BSBTreeFile_MemoryPager_AllocatePage(a, b, c, done);
}

// @f4 0x141b59dd0  bssystem/BSTBTreeFile.cpp:695
namespace ns_BSBTreeFile_MemoryPager_AllocatePage {
struct MemoryManager;

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apState);
void* MemoryManager_Allocate(MemoryManager* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AllocationContextScope {
    int32_t iPrevious;

    void Enter(int32_t aiContext) {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }

    void Leave() {
        etMemContextS = iPrevious;
    }
};

struct MemoryPager {
    uint32_t uiPageSize;
    bool AllocatePage(void*& arpPage, uint64_t& aruiPageIndex);
};

bool MemoryPager::AllocatePage(void*& arpPage, uint64_t& aruiPageIndex) {
    AllocationContextScope kScope;
    kScope.Enter(9);
    MemoryManager* pManager = GetMemoryManager();
    void* pPage = MemoryManager_Allocate(pManager, uiPageSize, 0x80, true);
    arpPage = pPage;
    aruiPageIndex = reinterpret_cast<uint64_t>(pPage);
    kScope.Leave();
    return pPage != 0;
}
}   // namespace ns_BSBTreeFile_MemoryPager_AllocatePage

// @f4 0x141b59e80  bssystem/BSTBTreeFile.cpp:706
namespace ns_BSBTreeFile_MemoryPager_DeallocatePage {
struct MemoryManager;
struct HeapAllocator;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t active)
    {
        previous = etMemContextS;
        etMemContextS = active;
    }

    void Leave() const { etMemContextS = previous; }
};

inline void FreeAligned(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, true);
}

void BSBTreeFile_MemoryPager_DeallocatePage(HeapAllocator*, void* apPage)
{
    AllocationContextScope scope;
    scope.Enter(9);
    FreeAligned(apPage);
    scope.Leave();
}
}   // namespace ns_BSBTreeFile_MemoryPager_DeallocatePage
