#include "f4_common.h"
#include <ctype.h>
#include <intrin.h>
#include <string.h>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSStringPool
{
    struct Entry
    {
        Entry* pLeft;
        volatile long uiFlags;
        unsigned __int64 uiLengthOrPtr;

        bool IsNarrow() const
        {
            return static_cast<bool>((~((unsigned int)uiFlags >> 15)) & 1);
        }

        bool IsIndirect() const
        {
            return static_cast<bool>(((unsigned int)uiFlags >> 14) & 1);
        }
    };
}

struct Sleeper
{
    uint32_t uiSleepCount;

    Sleeper() : uiSleepCount(0) {}

    void DoSleep()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }
};

struct AlignedLock
{
    volatile long uiLock;
    uint8_t pad[12];

    void AcquireRead(Sleeper& arSleeper)
    {
        int32_t value = uiLock;
        for (;;)
        {
            int32_t expected = value & 0x7fffffff;
            int32_t old = _InterlockedCompareExchange(&uiLock, expected + 1, expected);
            if (old == expected)
                return;
            value = old;
            if (value < 0)
            {
                arSleeper.DoSleep();
                value = uiLock;
            }
        }
    }

    void ReleaseRead()
    {
        _InterlockedDecrement(&uiLock);
    }

    template <typename F>
    bool WithTryPromoteToWrite(Sleeper& arSleeper, const F& arFunctor)
    {
        bool ok = _InterlockedCompareExchange(&uiLock, (long)0x80000000, 1) == 1;
        if (ok)
        {
            _mm_mfence();
            arFunctor();
            _mm_mfence();
            _InterlockedExchange(&uiLock, 0);
        }
        else
        {
            _InterlockedDecrement(&uiLock);
            arSleeper.DoSleep();
        }
        return ok;
    }
};

struct BucketTable
{
    BSStringPool::Entry* pBuckets[0x10000];
    AlignedLock Locks[128];
    uint8_t bInitialized;

    AlignedLock& GetLock(uint16_t ausCRC)
    {
        return Locks[(uint32_t)ausCRC & 0x7f];
    }
};

extern const uint16_t usCRCTable[256];
extern BSStringPool::Entry* instance_BSFixedString[0x10000];
extern AlignedLock instance_Locks_0_uiVal[128];
extern uint32_t S1_BSFixedString;
extern uint8_t instance_bInitialized;
extern uint8_t atexit_anonymous_namespace_GetBucketTable_instance;

BucketTable* GetBucketTable_BSFixedString();
void atexit_atonexit(void* arg);
bool FindEntry_char(BSStringPool::Entry*& result, const char* text, uint16_t hash, bool caseSensitive);
void BSStringPool_Entry_Create(BSStringPool::Entry*& result, const char* text, uint16_t hash, uint32_t charCount, uint32_t byteLength, bool flag);
void BSStringPool_Entry_CreateIndirect(BSStringPool::Entry*& result, BSStringPool::Entry* indirect, uint16_t hash);
void BSStringPool_Entry_CreateAfter(BSStringPool::Entry*& result, BSStringPool::Entry* after, const char* text, uint32_t charCount, uint32_t byteLength, bool flag);
const char* BSStringPool_Entry_GetStringC(BSStringPool::Entry* chained);
void BSStringPool_Entry_Release(BSStringPool::Entry*& entry);

static inline uint16_t HashCaseSensitive(const char* text, const uint16_t* table, uint32_t& count)
{
    char c = *text;
    uint32_t hash = 0;
    const char* p = text;
    while (c != 0)
    {
        int32_t val = c;
        hash = table[(val ^ hash) & 0xff] ^ (hash >> 8);
        ++p;
        ++count;
        c = *p;
    }
    return (uint16_t)hash;
}

static inline uint16_t HashCaseInsensitive(const char* text, const uint16_t* table, uint32_t& count)
{
    char raw = *text;
    uint32_t hash = 0;
    const char* p = text;
    while (raw != 0)
    {
        ++p;
        char val = (char)tolower(raw);
        hash = table[(val ^ hash) & 0xff] ^ (hash >> 8);
        ++count;
        raw = *p;
    }
    return (uint16_t)hash;
}

static inline uint16_t HashCaseInsensitiveNoCount(const char* text, const uint16_t* table)
{
    char raw = *text;
    uint32_t hash = 0;
    const char* p = text;
    while (raw != 0)
    {
        ++p;
        char val = (char)tolower(raw);
        hash = table[(val ^ hash) & 0xff] ^ (hash >> 8);
        raw = *p;
    }
    return (uint16_t)hash;
}

static inline void IncrementRef(volatile long* flags)
{
    unsigned int old;
    unsigned int cur = (unsigned int)*flags;
    do
    {
        old = cur;
        if ((cur & 0x3fff) >= 0x3fff)
            break;
        cur = (unsigned int)_InterlockedCompareExchange(flags, (long)(cur + 1), (long)cur);
    } while (cur != old);
}

static inline const char* GetEntryText(BSStringPool::Entry* entry)
{
    if (entry->IsIndirect())
        return BSStringPool_Entry_GetStringC((BSStringPool::Entry*)entry->uiLengthOrPtr);
    return (const char*)(entry + 1);
}

template <typename T>
void GetEntry(BSStringPool::Entry*& apResult, const T* apString, bool abCaseSensitive);

// src: PC_PDB_2019 0x141b43db0
template <>
void GetEntry<char>(BSStringPool::Entry*& apResult, const char* apString, bool abCaseSensitive)
{
    const uint16_t* table = usCRCTable;
    BucketTable* pool = GetBucketTable_BSFixedString();

    uint32_t count = 0;
    uint16_t csHash = abCaseSensitive
        ? HashCaseSensitive(apString, table, count)
        : HashCaseInsensitive(apString, table, count);
    uint32_t byteLength = count + 1;

    AlignedLock* csBucketPtr;
    BSStringPool::Entry* pentry = 0;
    {
        Sleeper sleeper;
        csBucketPtr = &pool->GetLock(csHash);
        AlignedLock& csBucket = *csBucketPtr;
        for (;;)
        {
            csBucket.AcquireRead(sleeper);
            bool found = FindEntry_char(pentry, apString, csHash, abCaseSensitive);
            if (found)
            {
                csBucket.ReleaseRead();
                break;
            }
            if (abCaseSensitive)
            {
                csBucket.ReleaseRead();
                break;
            }
            if (csBucket.WithTryPromoteToWrite(sleeper, [&pentry, apString, csHash, count, byteLength]() {
                    BSStringPool_Entry_Create(pentry, apString, csHash, count, byteLength, false);
                }))
                break;
        }
    }

    if (pentry)
    {
        apResult = pentry;
        return;
    }

    uint16_t ciHash = HashCaseInsensitiveNoCount(apString, table);
    BSStringPool::Entry* pCIEntry;
    bool bCSStringIsIndirect = false;
    {
        Sleeper sleeper;
        AlignedLock& ciBucket = pool->GetLock(ciHash);
        for (;;)
        {
            ciBucket.AcquireRead(sleeper);

            if ((S1_BSFixedString & 1) == 0)
            {
                S1_BSFixedString |= 1;
                AlignedLock* p = instance_Locks_0_uiVal;
                int i = 127;
                do
                {
                    --i;
                    p->uiLock = 0;
                    ++p;
                } while (i >= 0);
                instance_bInitialized = 1;
                memset(instance_BSFixedString, 0, sizeof(instance_BSFixedString));
                atexit_atonexit(&atexit_anonymous_namespace_GetBucketTable_instance);
            }

            BSStringPool::Entry* entry = instance_BSFixedString[ciHash];
            for (; entry; entry = entry->pLeft)
            {
                if (!entry->IsNarrow())
                    continue;
                const char* data = GetEntryText(entry);
                if (_stricmp(data, apString) == 0)
                    break;
            }
            pCIEntry = entry;

            if (entry)
            {
                IncrementRef(&entry->uiFlags);
                const char* data = GetEntryText(entry);
                bCSStringIsIndirect = (strcmp(data, apString) == 0);
                ciBucket.ReleaseRead();
                break;
            }

            if (ciBucket.WithTryPromoteToWrite(sleeper, [&pCIEntry, &bCSStringIsIndirect, apString, ciHash, count, byteLength]() {
                    BSStringPool_Entry_Create(pCIEntry, apString, ciHash, count, byteLength, false);
                    bCSStringIsIndirect = true;
                }))
                break;
        }
    }

    {
        AlignedLock& csBucket = *csBucketPtr;
        Sleeper sleeper;
        bool done;
        do
        {
            csBucket.AcquireRead(sleeper);
            if (FindEntry_char(pentry, apString, csHash, abCaseSensitive))
            {
                csBucket.ReleaseRead();
                break;
            }
            if (bCSStringIsIndirect)
            {
                if (csHash == ciHash)
                {
                    if (pCIEntry)
                        IncrementRef(&pCIEntry->uiFlags);
                    pentry = pCIEntry;
                    csBucket.ReleaseRead();
                    break;
                }
                done = csBucket.WithTryPromoteToWrite(sleeper, [&pentry, &pCIEntry, csHash]() {
                    BSStringPool_Entry_CreateIndirect(pentry, pCIEntry, csHash);
                });
            }
            else if (csHash == ciHash)
            {
                done = csBucket.WithTryPromoteToWrite(sleeper, [&pentry, &pCIEntry, apString, count, byteLength]() {
                    BSStringPool_Entry_CreateAfter(pentry, pCIEntry, apString, count, byteLength, false);
                });
            }
            else
            {
                done = csBucket.WithTryPromoteToWrite(sleeper, [&pentry, apString, csHash, count, byteLength]() {
                    BSStringPool_Entry_Create(pentry, apString, csHash, count, byteLength, false);
                });
            }
        } while (!done);
    }

    BSStringPool_Entry_Release(pCIEntry);
    apResult = pentry;
}
