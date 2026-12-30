// Functions of bsmusic/BSMusicManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/BSIMusicType.h"
#include "BSTEventSink.h"
#include "shared/BSIMusicTrack.h"
#include "BSTEventSource.h"

// @f4 0x142486d60  bsmusic/BSMusicManager.cpp:193
namespace ns_BSMusicManager_InitSDM {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Files the allocations of a scope under a memory context.
struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~Unknown_ContextScope() { etMemContextS = previousContext; }

    uint32_t previousContext;
};


// An event of the music manager.  src: f4decomp_symbols.json (BSMusicEvent)
struct BSMusicEvent;

// A receiver of events of type T.  src: f4decomp_symbols.json (BSTEventSink)

// A sender of events of type T.  src: f4decomp_symbols.json (BSTEventSource)
template <class T>
class BSTEventSource {
public:
    // src: f4decomp_symbols.json (BSTEventSource<BSMusicEvent>::RegisterSink)
    void RegisterSink(BSTEventSink<T>* apSink);
};

// The music types waiting to play, kept in priority order.
class Unknown_MusicArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Moves the music type at an index to its place in the priority order.
void BSTBinaryHeap_MoveUp_BSIMusicType(Unknown_MusicArray* apArray, uint32_t auiIndex);

extern BSIMusicType* pCurrent_2;
extern Unknown_MusicArray MusicQueue;
extern BSTEventSource<BSMusicEvent> MESource;
extern BSIMusicType NoMusicType;
extern BSTEventSink<BSMusicEvent> MESink;

namespace BSMusicManager {
    void InitSDM();
}

// Starts the music manager with the default music type queued.  src: f4decomp_symbols.json (BSMusicManager::InitSDM)
void BSMusicManager::InitSDM()
{
    Unknown_ContextScope context(0x31);
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &MusicQueue;
    uint32_t index = MusicQueue.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), MusicQueue.capacity, sizeof(BSIMusicType*));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != (uint32_t)-1) {
        BSIMusicType** slot = static_cast<BSIMusicType**>(MusicQueue.data) + index;
        if (slot) {
            *slot = &NoMusicType;
        }
        BSTBinaryHeap_MoveUp_BSIMusicType(&MusicQueue, index);
    }
    pCurrent_2 = &NoMusicType;
    MESource.RegisterSink(&MESink);
}

}   // namespace ns_BSMusicManager_InitSDM

// @f4 0x142487220  bsmusic/BSMusicManager.cpp:316
namespace ns_MusicEventSink_ProcessEvent {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Files the allocations of a scope under a memory context.
struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~Unknown_ContextScope() { etMemContextS = previousContext; }

    uint32_t previousContext;
};


// A BSTArray<unsigned int, BSTArrayHeapAllocator>.
class Unknown_UintArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>.
class Unknown_TrackArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A music type.  src: PC_PDB_2019 BSIMusicType
class BSIMusicType {
public:
    // Flag values inferred from the code.
    static const uint32_t MST_REMOVAL_QUEUED = 0x10;
    static const uint32_t MST_DOESNT_QUEUE = 0x40;

    // The order of the virtual functions is inferred from the events that call them.
    virtual ~BSIMusicType();
    virtual void Resume();
    virtual void Pause();
    virtual void Finish(bool abImmediately);
    virtual void DoApplyDuckingAttenuation();
    virtual void DoClearDucking();
    virtual void Restart();

    bool IsRemovalQueued() const { return ((uiFlags >> 4) & 1) != 0; }
    bool DoesntQueue() const { return ((uiFlags >> 6) & 1) != 0; }

    uint32_t uiFlags;
    uint8_t ucPriority;
    uint8_t ucPadding;
    uint16_t usDucksOtherMusicBy;
    float fFadeTime;
    uint32_t uiCurrentTrackIndex;
    Unknown_UintArray TrackHistoryA;
    Unknown_TrackArray TracksA;
    int32_t eTypeStatus;
};

// An event of the music manager.  src: PC_PDB_2019 BSMusicEvent
struct BSMusicEvent {
    enum MUSIC_MESSAGE_TYPE {
        MUSIC_ADD,
        MUSIC_REMOVE,
        MUSIC_REMOVE_IMMEDIATE,
        MUSIC_PAUSE,
        MUSIC_UNPAUSE,
    };

    BSIMusicType* pMusicType;
    const MUSIC_MESSAGE_TYPE eMsgType;
    const char* pDebugMessage;
};

enum BSEventNotifyControl {
    BSEventNotifyControl_Continue,
    BSEventNotifyControl_Stop,
};


class Unknown_MusicArray;

// BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::MoveDown and MoveUp.
// src: PC_PDB_2019 0x142488230, 0x142488380
uint32_t BSTBinaryHeap_MoveDown_BSIMusicType(Unknown_MusicArray* apArray, uint32_t aiIndex);
uint32_t BSTBinaryHeap_MoveUp_BSIMusicType(Unknown_MusicArray* apArray, uint32_t aiIndex);

// The music types waiting to play, kept in priority order: a BSTBinaryHeap<BSIMusicType*>.
class Unknown_MusicArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Find(BSIMusicType* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == 0xffffffff; ++i) {
            if (item == static_cast<BSIMusicType**>(data)[i]) {
                index = i;
            }
        }
        return index;
    }

    BSIMusicType* Top() const
    {
        BSIMusicType* top = nullptr;
        if (size) {
            top = static_cast<BSIMusicType**>(data)[0];
        }
        return top;
    }

    BSIMusicType*& operator[](uint32_t auiIndex) { return static_cast<BSIMusicType**>(data)[auiIndex]; }

    void RemoveAt(uint32_t auiIndex)
    {
        uint32_t last = size - 1;
        if (auiIndex == last) {
            size = last;
        } else {
            BSIMusicType*& item = (*this)[auiIndex];
            BSIMusicType*& lastItem = (*this)[last];
            BSIMusicType* temp = item;
            item = lastItem;
            lastItem = temp;
            --size;
            BSTBinaryHeap_MoveDown_BSIMusicType(this, auiIndex);
        }
    }
};

extern BSIMusicType* pCurrent_2;
extern uint32_t uiPauseCount;
extern BSSpinLock MusicLock;
extern Unknown_MusicArray MusicQueue;

// The music manager's event sink.  src: PC_PDB_2019 (anonymous namespace)::MusicEventSink
class MusicEventSink {
public:
    BSEventNotifyControl MusicEventSink_ProcessEvent(const BSMusicEvent& aEvt, BSTEventSource<BSMusicEvent>* apSource);
};

// Adds, removes, pauses or resumes music types as the events ask.  src: PC_PDB_2019 0x142487220
BSEventNotifyControl MusicEventSink::MusicEventSink_ProcessEvent(const BSMusicEvent& aEvt, BSTEventSource<BSMusicEvent>* apSource)
{
    BSEventNotifyControl result = BSEventNotifyControl_Continue;
    Unknown_ContextScope context(0x31);
    BSAutoLock<BSSpinLock> guard(MusicLock);
    switch (aEvt.eMsgType) {
    case BSMusicEvent::MUSIC_ADD:
        if (aEvt.pMusicType) {
            BSIMusicType* type = aEvt.pMusicType;
            uint32_t index = MusicQueue.Find(type);
            if (index != 0xffffffff && type->IsRemovalQueued()) {
                aEvt.pMusicType->uiFlags &= ~BSIMusicType::MST_REMOVAL_QUEUED;
                if (aEvt.pMusicType->eTypeStatus == 3 || aEvt.pMusicType->eTypeStatus == 4) {
                    aEvt.pMusicType->Finish(true);
                    aEvt.pMusicType->Restart();
                }
            } else {
                if (!type->DoesntQueue() || !MusicQueue.Top() || type->ucPriority < MusicQueue.Top()->ucPriority) {
                    Unknown_Functor functor;
                    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                    functor.allocator = &MusicQueue;
                    uint32_t newIndex = MusicQueue.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), MusicQueue.capacity, sizeof(BSIMusicType*));
                    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                    if (newIndex != 0xffffffff) {
                        BSIMusicType** slot = static_cast<BSIMusicType**>(MusicQueue.data) + newIndex;
                        if (slot) {
                            *slot = aEvt.pMusicType;
                        }
                        BSTBinaryHeap_MoveUp_BSIMusicType(&MusicQueue, newIndex);
                    }
                }
            }
        }
        break;
    case BSMusicEvent::MUSIC_REMOVE:
    case BSMusicEvent::MUSIC_REMOVE_IMMEDIATE:
        if (aEvt.pMusicType) {
            if (pCurrent_2 == aEvt.pMusicType) {
                pCurrent_2->uiFlags |= BSIMusicType::MST_REMOVAL_QUEUED;
                pCurrent_2->Finish(aEvt.eMsgType == BSMusicEvent::MUSIC_REMOVE_IMMEDIATE);
            } else {
                aEvt.pMusicType->Finish(true);
                for (uint32_t i = 0; i < MusicQueue.size; ++i) {
                    if (MusicQueue[i] == aEvt.pMusicType) {
                        MusicQueue.RemoveAt(i);
                        i = MusicQueue.size;
                    }
                }
            }
        }
        break;
    case BSMusicEvent::MUSIC_PAUSE:
        if (pCurrent_2 && uiPauseCount == 0 && pCurrent_2->eTypeStatus != 2) {
            pCurrent_2->Pause();
        }
        ++uiPauseCount;
        break;
    case BSMusicEvent::MUSIC_UNPAUSE:
        if (uiPauseCount) {
            --uiPauseCount;
            if (pCurrent_2 && uiPauseCount == 0 && pCurrent_2->eTypeStatus == 2) {
                pCurrent_2->Resume();
            }
        }
        break;
    default:
        result = BSEventNotifyControl_Stop;
        break;
    }
    return result;
}
}   // namespace ns_MusicEventSink_ProcessEvent
