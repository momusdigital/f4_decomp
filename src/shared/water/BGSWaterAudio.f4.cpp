// Functions of shared/water/BGSWaterAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "shared/BSISoundCategory.h"
#include "shared/BSTIteratorBase.h"
#include "BSTSingletonImplicit.h"
#include "BSSoundHandle.h"
#include "types/NiNode.h"
#include "types/BGSReverbParameters.h"

// @f4 0x1407d3210  shared/water/BGSWaterAudio.cpp:129
namespace ns_BGSWaterAudio_dtor {
// Shuts the water sounds down: stops the three looping sounds and empties the shared sound table.

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's memory context for the lifetime of the scope.
struct MemoryContextScope
{
    uint32_t previous;
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};


// Visits the entries of the water sound table as it is emptied.
struct Unknown_Visitor
{
};

void SoundIDReleaseFunc_operator_call_NiNode(Unknown_Visitor* visitor, uint64_t key, uint64_t value);

struct Unknown_Entry
{
    uint64_t key;
    uint64_t value;
    Unknown_Entry* next;
};

class Unknown_Table
{
public:
    // Hands every used entry to the visitor and marks it free.
    void Clear()
    {
        if (entries) {
            Unknown_Entry* entry = entries;
            uint32_t count = capacity;
            while (count) {
                --count;
                if (entry->next) {
                    Unknown_Visitor visitor;
                    SoundIDReleaseFunc_operator_call_NiNode(&visitor, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        lastFree = capacity;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown_Entry* entries;
};

extern BSSoundHandle hAWSound;
extern BSSoundHandle hAWSound2D;
extern BSSoundHandle hUnderwaterSound;
extern Unknown_Table PlacedWaterEmittersA_at_8;
extern void* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;

class BGSWaterAudio
{
public:
    ~BGSWaterAudio();
};

// src: PC_PDB_2019 0x1407d3210
BGSWaterAudio::~BGSWaterAudio()
{
    {
        MemoryContextScope scope(47);
        hAWSound2D.Release(true);
        hAWSound.Release(true);
        hUnderwaterSound.Release(true);
        PlacedWaterEmittersA_at_8.Clear();
    }
    BSTSingletonSDMBase_pinstanceS_BGSWaterAudio = 0;
}
}   // namespace ns_BGSWaterAudio_dtor

// @f4 0x1407d3c70  shared/water/BGSWaterAudio.cpp:186
namespace ns_BGSWaterAudio_UnRegisterWaterAudioEmitter {
extern bool BSSoundHandle_Stop(BSSoundHandle *);

extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern void MemoryManager_Deallocate(void *, void *, bool);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern __declspec(thread) unsigned etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern BSSpinLock AudioRegistrationLock;
struct SoundArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    BSSoundHandle *cursor;
    Iterator(BSSoundHandle *p) : cursor(p) {}
    BSSoundHandle &operator*() const { return *cursor; }
    bool operator!=(const Iterator &rhs) const { return cursor != rhs.cursor; }
    Iterator &operator++() {
      ++cursor;
      return *this;
    }
  };
  Iterator begin() {
    BSSoundHandle *p = 0;
    if (size)
      p = static_cast<BSSoundHandle *>(data);
    return Iterator(p);
  }
  Iterator end() {
    BSSoundHandle *p;
    if (!size)
      p = 0;
    else
      p = static_cast<BSSoundHandle *>(data) + size;
    return Iterator(p);
  }
  ~SoundArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
  }
};
struct SoundTable {
  struct Entry {
    NiNode *key;
    SoundArray *value;
    Entry *next;
  };
  unsigned state, capacity;
  unsigned freeCount, freeOffset;
  Entry *sentinel;
  void *alloc;
  Entry *entries;
  bool Get(NiNode *apNode, SoundArray *&psndIDA) const {
    unsigned crc;
    BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<size_t>(apNode), 0);
    const SoundTable &table = *this;
    SoundTable::Entry *found = 0;
    if (table.entries) {
      SoundTable::Entry *e = table.entries + (crc & (table.capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == apNode) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != table.sentinel);
      }
    }
    bool present = found != 0;
    if (present)
      psndIDA = found->value;
    return present;
  }
};
extern SoundTable PlacedWaterEmittersA_at_8;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(etMemContextS) {
    etMemContextS = next;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class BGSWaterAudio {
public:
  void UnRegisterWaterAudioEmitter(NiNode *);
};
// src: PC_PDB_2019 0x1407d3c70
void BGSWaterAudio::UnRegisterWaterAudioEmitter(NiNode *apNode) {
  MemoryContext context(47);
  AudioRegistrationLock.Lock();
  SoundArray *handles;
  if (PlacedWaterEmittersA_at_8.Get(apNode, handles) && handles) {
    for (SoundArray::Iterator it = handles->begin(), end = handles->end();
         it.cursor != end.cursor; ++it.cursor) {
      BSSoundHandle_Stop(it.cursor);
      it.cursor->Release(true);
    }
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(apNode), 0);
    SoundTable &table = PlacedWaterEmittersA_at_8;
    if (table.entries) {
      SoundTable::Entry *entry = table.entries + ((table.capacity - 1) & hash);
      if (entry->next) {
        SoundTable::Entry *previous = 0;
        do {
          if (entry->key == apNode) {

            SoundTable::Entry *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;

            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
    delete handles;
  }
  AudioRegistrationLock.Unlock();
}
}   // namespace ns_BGSWaterAudio_UnRegisterWaterAudioEmitter

// @f4 0x1407d3f20  shared/water/BGSWaterAudio.cpp:395
namespace ns_BGSWaterAudio_SetUnderWater {
// BGSWaterAudio::SetUnderWater: starts or stops the underwater loop and reverb, and mutes or unmutes
// the sound categories that are muted under water.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context

// Sets the thread's memory context while it lives.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }
    unsigned int uiSaved;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
    virtual ~BSISoundDescriptor();
};


class BSAudioManager
{
public:
    static BSAudioManager* QInstance();                 // QInstance
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afVolume, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);
};

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Mute(bool abFade, unsigned short ausMilliseconds);

    BSISoundCategory* pCategory;
};

struct Holder;
void send_holder(Holder* apHolder, bool abFade, unsigned short ausMilliseconds);   // BSSoundCategoryHandle::Unmute (folded)


namespace TESAudio
{
    void SetReverbOverride(BGSReverbParameters* apReverb);
    void ClearReverbOverride();
}

// src: PC_PDB_2019 (BGSSoundDescriptorForm: its descriptor at 0x20)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

class TESFullNameStandIn
{
public:
    virtual ~TESFullNameStandIn();
    void* pName;
};

// src: PC_PDB_2019 (BGSSoundCategory: its sound category at 0x30, flags at 0x60)
class BGSSoundCategory : public TESForm, public TESFullNameStandIn, public BSISoundCategory
{
public:
    enum
    {
        kMuteWhenSubmerged = 1
    };

    bool QDeleted() const { return (iFormFlags >> 5) & 1; }

    char cPad38[0x60 - 0x38];
    unsigned int uiFlags;   // 60
};

// src: PC_PDB_2019 (BGSDefaultObjectManager: the underwater loop and reverb objects)
class BGSDefaultObjectManager
{
public:
    char cPad00[0x650];
    BGSSoundDescriptorForm* pUnderwaterLoop;   // 650
    BGSReverbParameters* pUnderwaterReverb;    // 658
};


class TESDataHandler
{
public:
    char cPad00[0xcf8];
    BSTArray<BGSSoundCategory*> kSoundCategories;   // cf8
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler
extern BSSoundHandle hUnderwaterSound;     // the underwater loop

class BGSWaterAudio
{
public:
    void SetUnderWater(bool abUnderwater);
};

// The lambda in SetUnderWater: mutes or unmutes one category that is muted under water.
struct MuteSubmergedCategory
{
    MuteSubmergedCategory(bool& arbUnderwater) : rbUnderwater(arbUnderwater) {}
    __forceinline bool operator()(BGSSoundCategory* apCategory) const
    {
        if (!apCategory->QDeleted() && (apCategory->uiFlags & BGSSoundCategory::kMuteWhenSubmerged))
        {
            BSSoundCategoryHandle kHandle(apCategory);
            if (rbUnderwater)
                kHandle.Mute(true, 100);
            else
                send_holder(reinterpret_cast<Holder*>(&kHandle), true, 100);
        }
        return true;
    }
    bool& rbUnderwater;
};

// src: PC_PDB_2019 0x1407d3f20
void BGSWaterAudio::SetUnderWater(bool abUnderwater)
{
    MemoryContextScope kScope(0x2f);
    if (abUnderwater)
    {
        BGSSoundDescriptorForm* pLoop = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pUnderwaterLoop;
        if (pLoop && !hUnderwaterSound.IsValid())
        {
            BSAudioManager::QInstance()->GetSoundHandle(hUnderwaterSound, *pLoop, 0.0f, 0x10, 0);
            hUnderwaterSound.Play();
        }
        TESAudio::SetReverbOverride(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pUnderwaterReverb);
    }
    else
    {
        hUnderwaterSound.FadeOutAndRelease(100);
        TESAudio::ClearReverbOverride();
    }
    MuteSubmergedCategory kMute(abUnderwater);
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->kSoundCategories.ForEach(kMute);
}
}   // namespace ns_BGSWaterAudio_SetUnderWater

// @f4 0x1407d4690  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_aa0ff58c {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // A copy of its own: an iterator passed by value goes out as a copy in memory (the call to RemoveFast shows it).
    BSTArrayIterator(const BSTArrayIterator& arOther) : pEntry(arOther.pEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it.  src: PC_PDB_2019 (size N + 8)
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return uiLocal ? cLocalBuffer : pHeapBuffer; }

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Removes items, keeping the order.
    void Remove(unsigned int auiIndex, unsigned int auiCount)
    {
        if (auiCount == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            const unsigned int uiMoveCount = size - auiIndex - auiCount;
            MoveItems(this->QBuffer(), auiIndex, auiIndex + auiCount, uiMoveCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(const iterator& aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter);

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

// The functor BGSWaterAudio hands to ConditionalRemove: drops the one point it was given and stops.  src: PC_PDB_2019
// (<lambda_aa0ff58c8be2cc8e97e483cf68e38931>; capture name inferred)
struct lambda_aa0ff58c8be2cc8e97e483cf68e38931
{
    BSContainer::ForEachResult operator()(NiPoint3& arPoint, bool& abShouldDelete) const
    {
        abShouldDelete = &arPoint == rpPoint;
        return abShouldDelete ? BSContainer::kStop : BSContainer::kContinue;
    }

    NiPoint3*& rpPoint;
};

// src: PC_PDB_2019 0x1407d4690
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108> >::ConditionalRemove<const lambda_aa0ff58c8be2cc8e97e483cf68e38931>(
    const lambda_aa0ff58c8be2cc8e97e483cf68e38931& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_aa0ff58c
