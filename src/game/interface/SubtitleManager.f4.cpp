// Functions of game/interface/SubtitleManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <float.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <ctype.h>
#include "shared/HandleManager.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSource.h"
#include "types/TESTopic.h"
#include "types/TESConditionItem.h"
#include "types/TESTopicInfo.h"
#include "types/BGSWorldLocation.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDSubtitleDisplayData.h"
#include "types/SubtitleInfo.h"
#include "types/HUDSubtitleDisplayEvent.h"

// @f4 0x1412b2f70  game/interface/SubtitleManager.cpp:39
namespace ns_SubtitleManager_ShowSubtitle {

extern BSReadWriteLock nsSubtitleMgr_SubtitleLock;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SpeakerHandle;


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

extern SpeakerHandle BSUntypedPointerHandle_21_5_hNull;   // the null handle
extern SpeakerHandle hPlayer_2;   // the player's handle

static SpeakerHandle GetHandle(TESObjectREFR* speaker)
{
    if (speaker && !(speaker->BSHandleRefObject::GetRefCount() & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(speaker);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS&);
    ~BSFixedStringCS();
    const char* QString() const;
    BSStringPool::Entry* pData;
};

namespace BSStringUtilities { bool IsWhitespaceString(const char*); }

class TESQuest;
class TESGlobal;
// src: PC_PDB_2019 0x1412b2f70. Only the prefix through bSaidOnce is used.

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template<class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : pEntry(p) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* pEntry;
};

struct SubtitleInfo {
    SpeakerHandle hSpeaker; // name inferred
    BSFixedStringCS text; // name inferred
    TESTopicInfo* pTopicInfo; // name inferred
    int priority; // name inferred
    float distanceSquared; // name inferred
};

typedef BSTArray<SubtitleInfo, BSTArrayHeapAllocator> SubtitleStorage;
unsigned int BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Add(SubtitleStorage*, const SubtitleInfo&); // Add
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Remove(SubtitleStorage*, unsigned int, unsigned int); // Remove

// Inline traversal for the subtitle array. Removal leaves the next element at the same index.
class SubtitleList : public SubtitleStorage {
    typedef SubtitleInfo T;
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const {
        if (size == 0)
            return iterator(0);
        return iterator(GetData());
    }
    iterator end() const {
        if (size == 0)
            return iterator(0);
        return iterator(GetData() + size);
    }
    void Add(const T& entry) { BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Add(this, entry); }
    iterator RemoveAt(iterator pos) {
        unsigned int index = static_cast<unsigned int>(pos.pEntry - GetData());
        BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Remove(this, index, 1);
        if (!size)
            return iterator(0);
        return iterator(GetData() + index);
    }
    iterator RemoveFast(iterator pos);

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end() && result == BSContainer::Continue) {
            bool bshouldDelete = false;
            result = aFunctor(*it.pEntry, bshouldDelete);
            if (bshouldDelete) {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            } else {
                ++it;
            }
        }
    }
};

class BGSScene : public TESForm {
public:
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& GetActors() const;
    TESQuest* ParentQuest() const
    {
        return *reinterpret_cast<TESQuest* const*>(reinterpret_cast<const char*>(this) + 0xA8);
    }
};

class PlayerCharacter
{
public:
    BGSScene* GetCurrentScene() const
    {
        typedef BGSScene* (*GetScene)(const PlayerCharacter*);
        GetScene const* table = *reinterpret_cast<GetScene const* const*>(this);
        return table[92](this);
    }
};

extern PlayerCharacter* pPlayer_2;

class MenuTopicManager {
public:
    const SpeakerHandle& CurrentSpeaker() const
    {
        return *reinterpret_cast<const SpeakerHandle*>(reinterpret_cast<const char*>(this) + 0x14);
    }
    bool InDialogue() const
    {
        return *(reinterpret_cast<const char*>(this) + 0x4C);
    }
};
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;   // MenuTopicManager::pinstanceS

extern float real_7f7fffff;    // initial comparison distance
extern Setting bGeneralSubtitles_G;   // a bool setting, name not known
extern Setting bDialogueSubtitles_G;   // a bool setting, name not known

// Removes the entries of priority 0 or less.  src: reasoned from the inlined predicate
class RemoveLowPriority {
public:
    BSContainer::ForEachResult operator()(SubtitleInfo& arInfo, bool& abShouldDelete) const;
};

inline BSContainer::ForEachResult RemoveLowPriority::operator()(SubtitleInfo& arInfo, bool& abShouldDelete) const
{
    abShouldDelete = arInfo.priority <= 0;
    return BSContainer::Continue;
}

class SceneSpeakerTest {
public:
    // By-reference captures passed into the array traversal.
    bool& shouldShow;
    TESQuest*& pquest;
    SpeakerHandle& hspeaker;
};
// BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach for the lambda above
BSContainer::ForEachResult BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_28f16390(const BSTArray<unsigned int, BSTArrayHeapAllocator>* apArray, const SceneSpeakerTest& arFunctor);

class SubtitleManager : public BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void ShowSubtitle(TESObjectREFR* apSpeaker, const BSFixedStringCS& arSubtitleText, TESTopicInfo* apTopicInfo, bool aSpokenToPlayer);
protected:
    SubtitleList SubtitlePriorityArray;
    SpeakerHandle hCurrentSpeaker;
};

// src: PC_PDB_2019 0x1412b2f70
void SubtitleManager::ShowSubtitle(TESObjectREFR* apSpeaker, const BSFixedStringCS& arSubtitleText, TESTopicInfo* apTopicInfo, bool aSpokenToPlayer)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x42), false, 0, 0);
    if (!apSpeaker || BSStringUtilities::IsWhitespaceString(arSubtitleText.QString()))
        return;

    // Dialogue and ambient subtitles have separate settings.
    bool shouldShow = true;
    {
        SpeakerHandle hspeaker = GetHandle(apSpeaker);
        if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->InDialogue()) {
            shouldShow = false;
            if (!bDialogueSubtitles_G.uValue.b)
                return;
            if (hPlayer_2.iBits == hspeaker.iBits) {
                shouldShow = true;
            } else if (pPlayer_2->GetCurrentScene()) {
                TESQuest* pquest = pPlayer_2->GetCurrentScene()->ParentQuest();
                SceneSpeakerTest kFunctor = { shouldShow, pquest, hspeaker };
                BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_28f16390(&pPlayer_2->GetCurrentScene()->GetActors(), kFunctor);
            } else {
                shouldShow = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->CurrentSpeaker().iBits == hspeaker.iBits;
            }
        } else {
            shouldShow = bGeneralSubtitles_G.uValue.b;
        }
    }
    if (!shouldShow)
        return;

    // Only explicit priorities at either end override the spoken-to-player default.
    int priority = aSpokenToPlayer ? 2 : 1;
    if (apTopicInfo) {
        int topicPriority = apTopicInfo->ucSubtitlePriority;
        if (topicPriority == 0 || topicPriority == 3)
            priority = topicPriority;
    }

    nsSubtitleMgr_SubtitleLock.LockForWrite();
    {
        SubtitleInfo newInfo = {
            SpeakerHandle(GetHandle(apSpeaker)), arSubtitleText, apTopicInfo, priority, real_7f7fffff };
        if (priority > 0) {
            RemoveLowPriority kRemoveTest;
            SubtitlePriorityArray.ConditionalRemove(kRemoveTest, false);
        }
        SubtitlePriorityArray.Add(newInfo);
    }
    nsSubtitleMgr_SubtitleLock.UnlockWrite();
}
}   // namespace ns_SubtitleManager_ShowSubtitle

// @f4 0x1412b3220  game/interface/SubtitleManager.cpp:183
namespace ns_SubtitleManager_HideSubtitle {
class TESObjectREFR;

extern __declspec(thread) int etMemContextS;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern unsigned char nsSubtitleMgr_SubtitleLock[];

extern void BSReadWriteLock_LockForWrite(void* apLock);
extern void BSReadWriteLock_UnlockWrite(void* apLock);
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned* apHandle, TESObjectREFR* apSpeaker);
extern void BSTArray_ConditionalRemove_SubtitleInfo(void* apArray, TESObjectREFR** apSpeaker, bool aRemoveAll);
extern void BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValueIfHasValue(void* apSource);
extern void AIProcess_ClearSubtitleItem(void* apProcess);

class TESObjectREFR
{
public:
	char padding00[0x1a];       // 00
	unsigned char formType;     // 1a
	char padding1B[0xd];        // 1b
	unsigned refCount;          // 28
	char padding2C[0x2d4];      // 2c
	void* pObjectReference;     // 300
};


class SubtitleManager
{
public:
	char singleton[8];                 // 00
	char subtitlePriorityArray[0x18];  // 08
	unsigned hCurrentSpeaker;          // 20
	char padding24[4];                 // 24
	char subtitleDisplayData[0x28];    // 28

	void HideSubtitle(TESObjectREFR* apSpeaker);
};

// Saves the thread-local allocation context and restores it on scope exit.
struct ContextScope
{
	int saved;
	explicit ContextScope(unsigned aContext) : saved(etMemContextS) { etMemContextS = (int)aContext; }
	~ContextScope() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x1412b3220
void SubtitleManager::HideSubtitle(TESObjectREFR* apSpeaker)
{
	ContextScope context(0x42);

	BSReadWriteLock_LockForWrite(nsSubtitleMgr_SubtitleLock);

	unsigned hhideCaller;
	if (apSpeaker == nullptr || (apSpeaker->refCount & 0x3ff) != 0)
		BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&hhideCaller, apSpeaker);
	else
		hhideCaller = BSUntypedPointerHandle_21_5_hNull;

	TESObjectREFR* apSpeakera = reinterpret_cast<TESObjectREFR*>(&hhideCaller);
	BSTArray_ConditionalRemove_SubtitleInfo(subtitlePriorityArray, &apSpeakera, false);

	if (hCurrentSpeaker == hhideCaller)
	{
		BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValueIfHasValue(subtitleDisplayData);

		TESObjectREFR* speaker = (apSpeaker->formType == 0x41) ? apSpeaker : nullptr;
		if (speaker != nullptr && apSpeaker->pObjectReference != nullptr)
			AIProcess_ClearSubtitleItem(apSpeaker->pObjectReference);

		hCurrentSpeaker = BSUntypedPointerHandle_21_5_hNull;
	}

	BSReadWriteLock_UnlockWrite(nsSubtitleMgr_SubtitleLock);
}
}   // namespace ns_SubtitleManager_HideSubtitle

// @f4 0x1412b3310  game/interface/SubtitleManager.cpp:215
namespace ns_SubtitleManager_KillSubtitles {
// src: PC_PDB_2019 0x1412b3310
// void SubtitleManager::KillSubtitles() (Game/Interface/SubtitleManager.cpp): in the subtitle memory context and under
// the subtitle lock, clears the displayed subtitle, drops every queued subtitle and forgets the current speaker.

extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};


// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock nsSubtitleMgr_SubtitleLock;   // the subtitle lock
extern uint32_t BSUntypedPointerHandle_21_5_hNull;          // the null pointer-handle value

// src: PC_PDB_2019 (BSFixedStringCS, reduced)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pData;   // 00
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>, reduced)
struct ObjectRefHandle
{
    uint32_t uiHandle;   // 00
};

// src: PC_PDB_2019 (SubtitleInfo)
struct SubtitleInfo
{
    ObjectRefHandle hSpeaker;    // 00
    BSFixedStringCS Subtitle;    // 08
    float fTargetDistance;       // 10
    bool bForceDisplay;          // 14
    char unk15[0x20 - 0x15];
};

// src: PC_PDB_2019 (BSTValueEventSource<HUDSubtitleDisplayEvent>, reduced)
template <class Event>
class BSTValueEventSource
{
public:
    void ClearValueIfHasValue();

    void* pSinks;   // 00 (the event source's sink array comes first)
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data) {
            unsigned int count = this->size;
            T* items = (T*)this->data;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019
class SubtitleManager
{
public:
    void KillSubtitles();

    void* pSingletonPad;                                                 // 00
    BSTArray<SubtitleInfo, BSTArrayHeapAllocator> SubtitlePriorityArray; // 08
    ObjectRefHandle hCurrentSpeaker;                                     // 20
    BSTValueEventSource<HUDSubtitleDisplayEvent> SubtitleDisplayData;    // 28
};

void SubtitleManager::KillSubtitles()
{
    MemoryContextScope scope(0x42);
    BSAutoWriteLock locker(&nsSubtitleMgr_SubtitleLock);
    SubtitleDisplayData.ClearValueIfHasValue();
    SubtitlePriorityArray.Clear();
    hCurrentSpeaker.uiHandle = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_SubtitleManager_KillSubtitles

// @f4 0x1412b3750  game/interface/SubtitleManager.cpp:252
namespace ns_SubtitleManager_ApplyDistanceCheck {
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

extern BSReadWriteLock nsSubtitleMgr_SubtitleLock;


extern TESObjectREFR* pPlayer_2;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

struct SubtitleInfo {
    BSPointerHandle<TESObjectREFR> hSpeaker; // name inferred
    BSFixedStringCS text; // name inferred
    uint64_t uiUnknown10; // meaning unknown
    int priority; // name inferred
    float distanceSquared; // name inferred
};

template<class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : pEntry(p) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& rhs) {
        if (this != &rhs)
            pEntry = rhs.pEntry;
        return *this;
    }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* pEntry;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return !size ? 0 : GetData(); }
    iterator end() const { return !size ? 0 : GetData() + size; }
    void Remove(unsigned int, unsigned int);
    iterator RemoveAt(iterator pos) {
        unsigned int index = static_cast<unsigned int>(pos.pEntry - GetData());
        Remove(index, 1);
        if (!size)
            return iterator(0);
        return iterator(GetData() + index);
    }
};
template<class T> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    void ClearValueIfHasValue();
};
class SubtitleManager : public BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer> {
protected:
    void ApplyDistanceCheck();
    BSTArray<SubtitleInfo> SubtitlePriorityArray;
    BSPointerHandle<TESObjectREFR> hCurrentSpeaker;
    BSTValueEventSource<HUDSubtitleDisplayEvent> SubtitleDisplayData;
};

// src: PC_PDB_2019 0x1412b3750
void SubtitleManager::ApplyDistanceCheck()
{
    nsSubtitleMgr_SubtitleLock.LockForWrite();
    for (BSTArrayIterator<SubtitleInfo> iter = SubtitlePriorityArray.begin();
         iter.pEntry != SubtitlePriorityArray.end().pEntry; ) {
        NiPointer<TESObjectREFR> spspeaker;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(iter.pEntry->hSpeaker, spspeaker);
        TESObjectREFR* speaker = spspeaker.m_pObject;
        bool removeSpeaker = false;
        if (speaker) {
            bool disabled = (speaker->iFormFlags >> 11) & 1;
            bool deleted = (speaker->iFormFlags >> 5) & 1;
            removeSpeaker = disabled || deleted;
        }
        if (!removeSpeaker) {
            if (speaker)
                iter.pEntry->distanceSquared = speaker->GetWorldLocation().GetDistanceSquared(pPlayer_2->GetWorldLocation());
            else
                iter.pEntry->distanceSquared = FLT_MAX;
            ++iter;
        } else {
            if (iter.pEntry->hSpeaker.uiHandle == hCurrentSpeaker.uiHandle) {
                SubtitleDisplayData.ClearValueIfHasValue();
                hCurrentSpeaker = BSUntypedPointerHandle_21_5_hNull;
            }
            iter = SubtitlePriorityArray.RemoveAt(iter);
        }
    }
    nsSubtitleMgr_SubtitleLock.UnlockWrite();
}
}   // namespace ns_SubtitleManager_ApplyDistanceCheck

// @f4 0x1412b4030  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_a9ed18cf {
#define BSTARRAY_SPECIAL_MEMBERS





template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};

template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SpeakerHandle;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const SpeakerHandle&, NiPointer<T>&);
};

class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
    ~BSFixedStringCS();
};

struct SubtitleInfo {
    SpeakerHandle hSpeaker;
    BSFixedStringCS strSubtitleText;
    TESTopicInfo* pTopicInfo;
    int ePriority;
    float fDistFromPlayer;
};

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

struct HideSubtitlePredicate {
    const SpeakerHandle& hhideCaller;
    BSContainer::ForEachResult operator()(const SubtitleInfo& arInfo, bool& abRemove) const {
        abRemove = arInfo.hSpeaker.value == hhideCaller.value;
        if (!abRemove) {
            NiPointer<TESObjectREFR> speaker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arInfo.hSpeaker, speaker);
            abRemove = !speaker.ptr;
        }
        return BSContainer::kContinue;
    }
};

template<class T>
class BSTArrayConstIterator {
public:
    const T* pCurrent;
    BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}

    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const {
        return pCurrent != other.pCurrent;
    }
};

template<class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    ~BSTArrayIterator() {}
    BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        this->pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    T* items() { return static_cast<T*>(this->data); }
    Iterator begin() { return Iterator(size == 0 ? 0 : items()); }
    Iterator end() { return Iterator(size == 0 ? 0 : items() + size); }
public:
    void Remove(unsigned index, unsigned count);
    Iterator RemoveAt(Iterator where) {
        unsigned index = static_cast<unsigned>(where.pCurrent - items());
        Remove(index, 1);
        if (size == 0)
            return Iterator(0);
        return Iterator(items() + index);
    }
    Iterator RemoveFast(Iterator where) {
        unsigned index = static_cast<unsigned>(where.pCurrent - items());
        unsigned remaining = size - index - 1;
        unsigned moveCount = remaining < 1 ? remaining : 1;
        items()[index].~T();
        MoveItems(items(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        if (size == 0)
            return Iterator(0);
        return Iterator(items() + index);
    }
public:
    template<class F> void ConditionalRemove(const F&, bool);
};

// src: PC_PDB_2019 0x1412b4030
template<> template<>
void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::ConditionalRemove(
    const HideSubtitlePredicate& aFunctor, bool abRemoveFast) {
    Iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (result == BSContainer::kContinue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}

}   // namespace ns_BSTArray_ConditionalRemove_lambda_a9ed18cf
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412b41e0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_dccd8e42 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSFixedStringCS, a case-sensitive pooled string)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    void* pData;
};

// src: PC_PDB_2019 (SubtitleInfo, 32 bytes: the text at 0x8; the time left at 0x18, name assumed)
struct SubtitleInfo
{
    char cData00[0x8];          // not read here
    BSFixedStringCS strText;    // 0x08
    char cData10[0x8];          // not read here
    int iTimeLeft;              // 0x18
    unsigned int uiPad1C;
};

// The lambda that marks subtitles whose time is up.
class lambda_dccd8e42b8d94ce7b3629da014785319
{
public:
    BSContainer::ForEachResult operator()(const SubtitleInfo& arInfo, bool& rbRemove) const
    {
        if (arInfo.iTimeLeft <= 0)
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1412b41e0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<SubtitleInfo>::ConditionalRemove<lambda_dccd8e42b8d94ce7b3629da014785319>(
    const lambda_dccd8e42b8d94ce7b3629da014785319& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_dccd8e42

// @f4 0x1412b4310  bscore/BSTArray.inl:1352
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ConstructItems_SubtitleInfo {
struct BSFixedString
{
    const char* data;

    BSFixedString(const BSFixedString& other) { BSFixedStringCS_ctor_2(other); }

    void BSFixedStringCS_ctor_2(const BSFixedString& other);
};

struct SubtitleInfo
{
    uint32_t key;
    BSFixedString name;
    uint64_t pTopicInfo;
    uint32_t ePriority;
    uint32_t fDistFromPlayer;

    SubtitleInfo(const SubtitleInfo& other)
        : key(other.key), name(other.name), pTopicInfo(other.pTopicInfo), ePriority(other.ePriority), fDistFromPlayer(other.fDistFromPlayer)
    {
    }
};

struct NamedEntryArray
{
    SubtitleInfo* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ConstructItems_SubtitleInfo(uint32_t index, uint32_t count, const SubtitleInfo& value);
};

// Copy-constructs count entries from value, starting at index.
void NamedEntryArray::BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ConstructItems_SubtitleInfo(uint32_t aiStartIndex, uint32_t aiCount, const SubtitleInfo& aP0)
{
    SubtitleInfo* entry = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (entry) SubtitleInfo(aP0);
        ++entry;
    }
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ConstructItems_SubtitleInfo

// @f4 0x1412b4650  bscore/BSTArray.inl:584
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// A case-sensitive pooled string.  src: f4decomp_symbols.json (BSFixedStringCS)
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& arString);
    ~BSFixedStringCS();

    const char* pData;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR> (layout)
struct Unknown_Handle {
    uint32_t uiHandle;
};

// How urgent a subtitle is.  src: PC_PDB_2019 SUBTITLE_PRIORITY
enum SUBTITLE_PRIORITY {
    SUBTITLE_PRIORITY_LOW = 0
};

// One subtitle on screen.  src: PC_PDB_2019 SubtitleInfo
struct SubtitleInfo {
    Unknown_Handle hSpeaker;
    BSFixedStringCS strSubtitleText;
    TESTopicInfo* pTopicInfo;
    SUBTITLE_PRIORITY ePriority;
    float fDistFromPlayer;
};

// BSTArray<SubtitleInfo, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x1412b4650
class Unknown : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Add: appends a copy of aValue and returns its index.  src: PC_PDB_2019 0x1412b4650
    uint32_t BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Add(const SubtitleInfo& aValue);
};

uint32_t Unknown::BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Add(const SubtitleInfo& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(SubtitleInfo));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        SubtitleInfo* slot = static_cast<SubtitleInfo*>(data) + index;
        if (slot) {
            new (slot) SubtitleInfo(aValue);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Add

// @f4 0x1412b4740  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValueIfHasValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDSubtitleDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDSubtitleDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValueIfHasValue();
    // BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces it, when there is one.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDSubtitleDisplayEvent>::ClearValueIfHasValue()
{
    BSAutoLock locker(dataLock);
    if (optionalValue.HasValue()) {
        optionalValue.Reset();
        BroadcastEvent();
    }
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ClearValueIfHasValue

// @f4 0x1412b4b20  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_SetValueIfDifferent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // BSTOptional<HUDSubtitleDisplayData>::SetValueIfDifferent  // src: modding community (Buffout 4 PDB)
    bool SetValueIfDifferent(T& other);

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *storage; }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDSubtitleDisplayEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;

template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    bool SetValueIfDifferent(ValueType& value);
    // BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<HUDSubtitleDisplayEvent>::SetValueIfDifferent(ValueType& arValue)
{
    BSAutoLock locker(dataLock);
    bool changed = optionalValue.SetValueIfDifferent(arValue);
    if (changed) {
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_SetValueIfDifferent

// @f4 0x142acf060  game/interface/SubtitleManager.cpp:25
namespace ns_init_bDialogueSubtitles_G {
// src: PC_PDB_2019 0x142acf060: bDialogueSubtitles_G. One definition, two functions: its dynamic initializer 0x142acf060 and its atexit
// destructor 0x142bf55e0.
SettingT<INIPrefSettingCollection> bDialogueSubtitles_G("bDialogueSubtitles:Interface", false);
}   // namespace ns_init_bDialogueSubtitles_G

// @f4 0x142acf0c0  game/interface/SubtitleManager.cpp:24
namespace ns_init_bGeneralSubtitles_G {
// src: PC_PDB_2019 0x142acf0c0: bGeneralSubtitles_G. One definition, two functions: its dynamic initializer 0x142acf0c0 and its atexit
// destructor 0x142bf5620.
SettingT<INIPrefSettingCollection> bGeneralSubtitles_G("bGeneralSubtitles:Interface", false);
}   // namespace ns_init_bGeneralSubtitles_G

// @f4 0x142bf55e0
namespace ns_atexit_bDialogueSubtitles_G {
// src: PC_PDB_2019 0x142acf060: bDialogueSubtitles_G. One definition, two functions: its dynamic initializer 0x142acf060 and its atexit
// destructor 0x142bf55e0.
SettingT<INIPrefSettingCollection> bDialogueSubtitles_G("bDialogueSubtitles:Interface", false);
}   // namespace ns_atexit_bDialogueSubtitles_G

// @f4 0x142bf5620
// src: PC_PDB_2019 0x142acf0c0: bGeneralSubtitles_G. One definition, two functions: its dynamic initializer 0x142acf0c0 and its atexit
// destructor 0x142bf5620.
SettingT<INIPrefSettingCollection> bGeneralSubtitles_G("bGeneralSubtitles:Interface", false);

// @f4 0x142bf5660
// src: PC_PDB_2019 0x142acf180: fMaxSubtitleDistance_G. One definition, two functions: its dynamic initializer 0x142acf180 and its atexit
// destructor 0x142bf5660.
SettingT<INISettingCollection> fMaxSubtitleDistance_G("fMaxSubtitleDistance:Interface", 1500.0f);
