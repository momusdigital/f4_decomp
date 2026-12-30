// src: PC_PDB_2019 0x141c9a100 (function name, parameter name, class layouts, helper names)
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The function-local static deadbeef (the cache's tombstone marker).
extern unsigned char BSResource_REntryCache_deadbeef_NiTexture[4];

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

class NiTexture;

// src: reasoned (smart pointer holding one object pointer)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members)
    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

}

// The EntryBase constructor (the symbol map does not bind it).
void BSResource_EntryBase_ctor_uint(BSResource::EntryBase* apEntry, const BSResource::ID& arID, unsigned int auiCtrl);

namespace BSResource
{
    // src: PDB 1.10.155 (members)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        Entry(const ID& arID)
        {
            BSResource_EntryBase_ctor_uint(this, arID, 0xA0000000);
            pNext = 0;
            Data.m_pObject = 0;
            UserFlags = 0;
        }

        void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    // src: PC_PDB_2019 (Allocate, Deallocate)
    struct DAP
    {
        static void* Allocate(unsigned int auiSize);  // 0x141b7db90
        static void Deallocate(void* apMem);          // 0x141b7dbe0
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>
        TextureEntry;

    typedef EntryCacheTraits<NiPointer<NiTexture>,
                             EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs, DAP, 64>
        TextureCacheTraits;

    // src: PC_PDB_2019 (AcquireFresh, Search, AcquireReadCtrl, TryAcquireWriteOrResetCtrl, members)
    template <>
    class REntryCache<TextureCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        TextureEntry* AcquireFresh(const ID& arID);

    private:
        static TextureEntry* QTombstone() { return reinterpret_cast<TextureEntry*>(BSResource_REntryCache_deadbeef_NiTexture); }

        TextureEntry** Search(const ID& arID, const TextureEntry* const apTombstone) const;

        void AcquireReadCtrl(BSSafeSleep& arSleep)
        {
            unsigned int uiCtrl = Ctrl.Value;
            for (;;)
            {
                uiCtrl &= ~WRITE_MARK;
                unsigned int uiOld = Ctrl.CAS(uiCtrl + 1, uiCtrl);
                if (uiOld == uiCtrl)
                    return;
                if (uiOld & WRITE_MARK)
                {
                    arSleep.Sleep();
                    uiCtrl = Ctrl.Value;
                }
                else
                {
                    uiCtrl = uiOld;
                }
            }
        }

        bool TryAcquireWriteOrResetCtrl(BSSafeSleep& arSleep)
        {
            bool bAcquired = Ctrl.CAS(WRITE_MARK, 1) == 1;
            if (!bAcquired)
            {
                _InterlockedDecrement((long*)&Ctrl.Value);
                arSleep.Sleep();
            }
            else
            {
                _mm_mfence();
            }
            return bAcquired;
        }

        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        TextureEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<TextureCacheTraits> TextureCache;

    // src: PC_PDB_2019 0x141c9a100
    TextureEntry* TextureCache::AcquireFresh(const ID& arID)
    {
        TextureEntry* pEntry = 0;
        BSSafeSleep sleeper;
        do
        {
            AcquireReadCtrl(sleeper);
            TextureEntry** ppSlot = Search(arID, QTombstone());
            if (ppSlot)
            {
                TextureEntry* pOld = *ppSlot;
                unsigned int uiWasTombstone = pOld == QTombstone();
                if (TryAcquireWriteOrResetCtrl(sleeper))
                {
                    pEntry = new TextureEntry(arID);
                    *ppSlot = pEntry;
                    TombstoneCount -= uiWasTombstone;
                    if (uiWasTombstone || !pOld)
                        ++Active;
                    ReleaseWriteCtrl();
                }
            }
            else if (TryAcquireWriteOrResetCtrl(sleeper))
            {
                unsigned int uiNewSize = TableSize << 1;
                TextureEntry** ppNewTable = static_cast<TextureEntry**>(DAP::Allocate(uiNewSize * sizeof(TextureEntry*)));
                memset(ppNewTable, 0, uiNewSize * sizeof(TextureEntry*));
                for (unsigned int i = 0; i < TableSize; ++i)
                {
                    TextureEntry* pMove = ppTable[i];
                    if (pMove && pMove != QTombstone())
                    {
                        unsigned int uiIndex = pMove->NameID.uiFile & (uiNewSize - 1);
                        unsigned int uiCount = uiNewSize - 1;
                        do
                        {
                            if (!ppNewTable[uiIndex])
                            {
                                ppNewTable[uiIndex] = pMove;
                                uiCount = 1;
                            }
                            else
                            {
                                uiIndex = (uiIndex * 5 + 1) & (uiNewSize - 1);
                            }
                        } while (--uiCount != 0);
                    }
                }
                pEntry = new TextureEntry(arID);
                unsigned int uiIndex = pEntry->NameID.uiFile & (uiNewSize - 1);
                unsigned int uiCount = uiNewSize - 1;
                do
                {
                    if (!ppNewTable[uiIndex])
                    {
                        ppNewTable[uiIndex] = pEntry;
                        uiCount = 1;
                    }
                    else
                    {
                        uiIndex = (uiIndex * 5 + 1) & (uiNewSize - 1);
                    }
                } while (--uiCount != 0);
                DAP::Deallocate(ppTable);
                ++Active;
                ++Misses;
                ppTable = ppNewTable;
                TableSize = uiNewSize;
                TombstoneCount = 0;
                ReleaseWriteCtrl();
            }
        } while (!pEntry);
        return pEntry;
    }
}
