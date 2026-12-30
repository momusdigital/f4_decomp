// Functions of bsaudio/BSMultisound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x141af0360  bsaudio/BSMultisound.cpp:123
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        size = 0;
        if (BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T)) && auiCount)
        {
            T* pItems = (T*)data;
            for (uint32_t i = 0; i < auiCount; ++i)
                new (&pItems[i]) T();
            size = auiCount;
        }
    }
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

class BSSoundHandle
{
public:
    bool IsPlaying() const;
    bool IsValid();
    bool GetSoundType() { return IsValid(); }
    bool NonForwardingRelease(bool abImmediate);
    void CloneState(uint32_t auiSourceID);

    uint32_t uiID;
    bool bAssumeSuccess;
    uint8_t eState;
};

class BSISoundDescriptor
{
public:
    struct Resolution
    {
        void* data[11];
    };
};

class BSAudioManager
{
public:
    static BSAudioManager* QInstance();
    static BSAudioManager* QPlatformInstance() { return QInstance(); }
    bool GetSoundHandleFromResolution(BSSoundHandle& arHandle, const BSISoundDescriptor::Resolution& arResolution, uint32_t auiFlags);
};

struct BSMultisoundComponent
{
    BSISoundDescriptor::Resolution kResolution;
    BSSoundHandle hSound;
    bool bActive;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* p) : pItem(p) {}
        bool operator!=(const iterator& r) const { return pItem != r.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T* operator->() const { return pItem; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin() { T* p = 0; if (size) p = (T*)data; return iterator(p); }
    iterator end() { return iterator(!size ? 0 : (T*)data + size); }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
    T* GetBuffer() { return (T*)data; }
};

struct AttenEntry
{
    AttenEntry() : uiIndex(0), fAtten(0.0f) {}
    uint32_t uiIndex;
    float fAtten;
};

class BSMultisound;
void GetSortedAttenArray_BSScrapArray_AttenIndexPair(BSScrapArray<AttenEntry>& arArray, const BSMultisound& arMultisound, float afDistance);
inline void GetSortedAttenArray(BSScrapArray<AttenEntry>& arArray, const BSMultisound& arMultisound, float afDistance)
{
    GetSortedAttenArray_BSScrapArray_AttenIndexPair(arArray, arMultisound, afDistance);
}

class BSMultisound
{
public:
    bool Update(float afDistance);

    BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> ComponentA;
    uint32_t uiMasterIndex;
    uint32_t uiUsageFlags;
};

// src: PC_PDB_2019 0x141af0360
bool BSMultisound::Update(float afDistance)
{
    bool bPlaying = false;
    for (BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::iterator it = ComponentA.begin(), end = ComponentA.end(); it != end; ++it)
    {
        bPlaying = it->hSound.GetSoundType();
        if (bPlaying)
            break;
    }

    if (afDistance >= 0.0f)
    {
        uint32_t uiCount = ComponentA.size;
        BSScrapArray<AttenEntry> currentAttenA(uiCount);
        GetSortedAttenArray(currentAttenA, *this, afDistance);

        for (uint32_t i = 0; i < uiCount; ++i)
        {
            BSMultisoundComponent& kComponent = ComponentA[currentAttenA[i].uiIndex];
            if (i >= 4 || currentAttenA[i].fAtten <= 0.0f)
            {
                if (kComponent.bActive && currentAttenA[i].uiIndex != uiMasterIndex)
                {
                    kComponent.hSound.NonForwardingRelease(true);
                    kComponent.bActive = false;
                }
            }
            else if (!kComponent.bActive)
            {
                BSAudioManager::QPlatformInstance()->GetSoundHandleFromResolution(kComponent.hSound, kComponent.kResolution, uiUsageFlags);
                kComponent.hSound.CloneState(ComponentA[uiMasterIndex].hSound.uiID);
                kComponent.bActive = true;
            }
        }

        uint32_t uiBest = currentAttenA[0].uiIndex;
        if (uiBest != uiMasterIndex && ComponentA.GetBuffer()[uiBest].hSound.IsPlaying())
            uiMasterIndex = uiBest;
    }
    return bPlaying;
}
