// src/f4staging/f4blk_140470000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x14047e290
namespace f4m_14047e290 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;  // +0x08
    uint8_t ucType;      // +0x10
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    BSExtraData* pHead;  // +0x00
};

class ExtraDataList {
public:
    void* vtable;            // +0x00
    BaseExtraList extra;     // +0x08
    void* pTail;             // +0x10
    void* pFlags;            // +0x18
    BSReadWriteLock lock;    // +0x20
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K key;                          // +0x00
    V value;                        // +0x08
    BSTScatterTableEntry* pNext;    // +0x10
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    class iterator {
    public:
        iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Entry& operator*() const { return *pEntry; }
        Entry* operator->() const { return pEntry; }
        iterator& operator++() {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    // Slot test used when the iterator seeks its first occupied entry.
    static bool IsEmptySlot(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }

    iterator begin() const {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pEntries) {
            pEnd = pEntries + uiCapacity;
            pEntry = pEntries;
            while (IsEmptySlot(pEntry, pEnd))
                ++pEntry;
        }
        return iterator(pEntry, pEnd);
    }
    iterator end() const {
        Entry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return iterator(pEnd, pEnd);
    }

    uint64_t uiPad00;     // +0x00
    uint32_t uiPad08;     // +0x08
    uint32_t uiCapacity;  // +0x0c
    uint32_t uiFree;      // +0x10
    uint32_t uiGood;      // +0x14
    Entry* pSentinel;     // +0x18
    uint64_t uiPad20;     // +0x20
    Entry* pEntries;      // +0x28
};

class ExtraAnimSounds : public BSExtraData {
public:
    class SoundData {
    public:
        uint32_t uiRefCount;        // +0x00
        BSFixedString strSound;     // +0x08
        uint32_t uiData;            // +0x10
    };

    BSTHashMap<BSFixedString, BSTSmartPointer<SoundData> > kSounds;  // +0x18
};

class TESObjectREFR;

namespace BGSAnimSoundStateManager {
    void StartSavedSound(TESObjectREFR& arRef, const BSFixedString& arKey, const BSFixedString& arSound, unsigned int auiData);
}

class TESObjectREFR {
public:
    void StartSavedAnimSounds();

    uint8_t unk00[0x100];
    ExtraDataList* spExtraList;  // +0x100
};

// src: PC_PDB_2019 0x14047e290
void TESObjectREFR::StartSavedAnimSounds() {
    ExtraDataList* pList = spExtraList;
    ExtraAnimSounds* pSounds;
    {
        BSAutoReadLock kLock(&pList->lock);
        pSounds = static_cast<ExtraAnimSounds*>(pList->extra.GetExtraData(0xcf));
    }
    if (pSounds) {
        for (auto& rEntry : pSounds->kSounds) {
            BGSAnimSoundStateManager::StartSavedSound(*this, rEntry.key, rEntry.value->strSound, rEntry.value->uiData);
        }
    }
}
}   // namespace f4m_14047e290
