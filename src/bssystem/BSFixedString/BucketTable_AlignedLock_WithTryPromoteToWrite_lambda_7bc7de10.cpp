#include "f4_common.h"
#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class BSStringPool { public: class Entry; };
class BSStringPool::Entry
{
public:
    static void CreateIndirect(Entry*& arpDest, Entry* apSrc, unsigned short ausLen);
};

struct BSSafeSleep
{
    uint32_t uiCounter;
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
            ::Sleep(1);
    }
};

struct Functor
{
    BSStringPool::Entry** ppDest;
    BSStringPool::Entry* pSrc;
    unsigned short usLen;
    void operator()() const { BSStringPool::Entry::CreateIndirect(*ppDest, pSrc, usLen); }
};

// src: PC_PDB_2019 0x141b44b50
bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_7bc7de10(volatile long* lock, BSSafeSleep& arSleeper, const Functor& arFunctor)
{
    bool promoted = _InterlockedCompareExchange(lock, 0x80000000, 1) == 1;
    if (promoted)
    {
        _mm_mfence();
        arFunctor();
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
    else
    {
        _InterlockedDecrement(lock);
        arSleeper.Sleep();
    }
    return promoted;
}
