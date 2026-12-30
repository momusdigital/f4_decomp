// Functions of bssystem/FilePathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x141b45af0  bssystem/FilePathUtilities.cpp:237

// src: PDB 1.10.155 (class template BSStringT<char,260,FixedLengthMemoryManagementPol>: the members pString, sLen and sMaxLen; the inline buffer stands in for the policy base, whose member the PDB names pMemberString; the size, 0x118)
template <class T, int kSize, class Policy>
class BSStringT
{
public:
    operator const T*() const { return pString ? pString : ""; }

private:
    T cBuffer[kSize];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PDB 1.10.155 (class template BSStaticStringT<260>, base BSStringT)
template <int kSize>
class BSStaticStringT : public BSStringT<char, kSize, FixedLengthMemoryManagementPol>
{
};

// src: PDB 1.10.155 (struct template BSTTuple<const char*,unsigned __int64>: the members First and Second, the size, 0x10)
template <class T0, class TSecond>
struct BSTTuple
{
    T0 First;
    TSecond Second;
};



// A list of fixed-size pages of objects; new objects go to the current page.
// src: PDB 1.10.155 (class template BSTObjectArena<BSTTuple<const char*,unsigned __int64>,BSTObjectArenaScrapAlloc,32>: the base, the members pHead, ppTail, pCurr, pAvail, pCurrAddPos, pCurrHeadPos and Size at their offsets, the size, 0x40; the page and iterator types are stand-ins of ours: the PDB's page is a 512-byte buffer and a next pointer, and its position members are char pointers)
template <class T, class Alloc, unsigned int kPageSize>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[kPageSize];
        Page* pNext;
    };

    struct const_iterator
    {
        const_iterator(const T* apPos, const Page* apPage) : pPos(apPos), pPage(apPage) {}
        const_iterator(const const_iterator& arOther) : pPos(arOther.pPos), pPage(arOther.pPage) {}

        bool operator!=(const const_iterator& arOther) const { return pPos != arOther.pPos; }
        const T* operator->() const { return pPos; }
        void operator++()
        {
            if (++pPos >= pPage->aItems + kPageSize)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->aItems;
            }
        }

        const T* pPos;
        const Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    const_iterator end() const
    {
        const T* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->aItems + kPageSize && pCurr->pNext)
            pPos = pCurr->pNext->aItems;
        return const_iterator(pPos, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<BSTTuple<const char*, size_t>, BSTObjectArenaScrapAlloc, 32> PathArray;

namespace
{
    bool MakePathIntoArray(const char* apPathC, PathArray& arPathA);
}

namespace FilePathUtilities
{
    bool Join(const char* apLeftC, const char* apRightC, BSStaticStringT<260>& arResult);
    bool RelPath(const char* apFilePathToComputeAsRelativeC, const char* apStartPathC, BSStaticStringT<260>& arRelativePath);
}

// src: PC_PDB_2019 0x141b45af0
bool FilePathUtilities::RelPath(const char* apFilePathToComputeAsRelativeC, const char* apStartPathC, BSStaticStringT<260>& arRelativePath)
{
    bool bChanged = false;
    PathArray pathToMakeRelativeA;
    PathArray startPathA;
    if (MakePathIntoArray(apFilePathToComputeAsRelativeC, pathToMakeRelativeA) && MakePathIntoArray(apStartPathC, startPathA))
    {
        PathArray::const_iterator startIter = startPathA.begin();
        PathArray::const_iterator pathIter = pathToMakeRelativeA.begin();
        while (startIter != startPathA.end() && pathIter != pathToMakeRelativeA.end()
            && startIter->Second == pathIter->Second)
        {
            const char* startPart = startIter->First; // Q14: start path piece text, kept for the bytes (the PDB lists no such local); without it the text is 792 B as well but two saved registers swap and it does not match
            const char* pathPart = pathIter->First; // Q14: path piece text, kept for the bytes (the PDB lists no such local); written at its use the text does not match (keeping only one of the two does not match either)
            if (_strnicmp(startPart, pathPart, startIter->Second) != 0)
                break;
            ++startIter;
            ++pathIter;
        }
        for (; startIter != startPathA.end(); ++startIter)
        {
            Join("..\\", arRelativePath, arRelativePath);
            bChanged = true;
        }
        if (pathIter != pathToMakeRelativeA.end())
        {
            Join(arRelativePath, pathIter->First, arRelativePath);
            bChanged = true;
        }
    }
    return bChanged;
}
