// Functions of shared/tesforms/world/TESObjectREFR_Events in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <memory>
#include "shared/ArrayCount.h"
#include "shared/EventSourceSpinLock.h"

// @f4 0x14043ccb0  bscore/bstarrayalg.h:197
namespace ns_Find_TESTrackedStatsEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrackedStatsEvent>*, BSTEventSink<TESTrackedStatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrackedStatsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrackedStatsEvent* a, const BSTEventSinkTESTrackedStatsEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESTrackedStatsEvent_ArrayEqualFunctor(BSTEventSinkTESTrackedStatsEventPtrArray& arArray, BSTEventSinkTESTrackedStatsEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESTrackedStatsEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTrackedStatsEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESTrackedStatsEvent_ArrayEqualFunctor

// @f4 0x14043cd00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESTrackedStatsEvent {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESTrackedStatsEvent(BSTEventSinkTESTrackedStatsEventPtrArray& arArray, BSTEventSinkTESTrackedStatsEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrackedStatsEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESTrackedStatsEvent

// @f4 0x14043cd50  bscore/bstarrayalg.h:197
namespace ns_Find_TESTrapHitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrapHitEvent>*, BSTEventSink<TESTrapHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrapHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrapHitEvent* a, const BSTEventSinkTESTrapHitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESTrapHitEvent_ArrayEqualFunctor(BSTEventSinkTESTrapHitEventPtrArray& arArray, BSTEventSinkTESTrapHitEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESTrapHitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTrapHitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESTrapHitEvent_ArrayEqualFunctor

// @f4 0x14043cda0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESTrapHitEvent {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESTrapHitEvent(BSTEventSinkTESTrapHitEventPtrArray& arArray, BSTEventSinkTESTrapHitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrapHitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESTrapHitEvent

// @f4 0x14043cdf0  bscore/bstarrayalg.h:197
namespace ns_Find_TESTriggerEnterEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEnterEvent>*, BSTEventSink<TESTriggerEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEnterEvent* a, const BSTEventSinkTESTriggerEnterEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESTriggerEnterEvent_ArrayEqualFunctor(BSTEventSinkTESTriggerEnterEventPtrArray& arArray, BSTEventSinkTESTriggerEnterEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESTriggerEnterEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTriggerEnterEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESTriggerEnterEvent_ArrayEqualFunctor

// @f4 0x14043ce40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESTriggerEnterEvent {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESTriggerEnterEvent(BSTEventSinkTESTriggerEnterEventPtrArray& arArray, BSTEventSinkTESTriggerEnterEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEnterEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESTriggerEnterEvent

// @f4 0x14043ce90  bscore/bstarrayalg.h:197
namespace ns_Find_TESTriggerEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEvent>*, BSTEventSink<TESTriggerEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEvent* a, const BSTEventSinkTESTriggerEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESTriggerEvent_ArrayEqualFunctor(BSTEventSinkTESTriggerEventPtrArray& arArray, BSTEventSinkTESTriggerEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESTriggerEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTriggerEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESTriggerEvent_ArrayEqualFunctor

// @f4 0x14043cee0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESTriggerEvent {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESTriggerEvent(BSTEventSinkTESTriggerEventPtrArray& arArray, BSTEventSinkTESTriggerEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESTriggerEvent

// @f4 0x14043cf30  bscore/bstarrayalg.h:197
namespace ns_Find_TESTriggerLeaveEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerLeaveEvent>*, BSTEventSink<TESTriggerLeaveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerLeaveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerLeaveEvent* a, const BSTEventSinkTESTriggerLeaveEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESTriggerLeaveEvent_ArrayEqualFunctor(BSTEventSinkTESTriggerLeaveEventPtrArray& arArray, BSTEventSinkTESTriggerLeaveEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESTriggerLeaveEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTriggerLeaveEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESTriggerLeaveEvent_ArrayEqualFunctor

// @f4 0x14043cf80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESTriggerLeaveEvent {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESTriggerLeaveEvent(BSTEventSinkTESTriggerLeaveEventPtrArray& arArray, BSTEventSinkTESTriggerLeaveEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerLeaveEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESTriggerLeaveEvent

// @f4 0x14043cfd0  bscore/bstarrayalg.h:197
namespace ns_Find_TESUniqueIDChangeEvent_ArrayEqualFunctor {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESUniqueIDChangeEvent>*, BSTEventSink<TESUniqueIDChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESUniqueIDChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESUniqueIDChangeEvent* a, const BSTEventSinkTESUniqueIDChangeEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESUniqueIDChangeEvent_ArrayEqualFunctor(BSTEventSinkTESUniqueIDChangeEventPtrArray& arArray, BSTEventSinkTESUniqueIDChangeEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESUniqueIDChangeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESUniqueIDChangeEvent_ArrayEqualFunctor

// @f4 0x14043d020  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESUniqueIDChangeEvent {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESUniqueIDChangeEvent(BSTEventSinkTESUniqueIDChangeEventPtrArray& arArray, BSTEventSinkTESUniqueIDChangeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESUniqueIDChangeEvent

// @f4 0x14043d070  bscore/bstarrayalg.h:197
namespace ns_Find_TESWaitStartEvent_ArrayEqualFunctor {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStartEvent>*, BSTEventSink<TESWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStartEvent* a, const BSTEventSinkTESWaitStartEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESWaitStartEvent_ArrayEqualFunctor(BSTEventSinkTESWaitStartEventPtrArray& arArray, BSTEventSinkTESWaitStartEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESWaitStartEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESWaitStartEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESWaitStartEvent_ArrayEqualFunctor

// @f4 0x14043d0c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESWaitStartEvent {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESWaitStartEvent(BSTEventSinkTESWaitStartEventPtrArray& arArray, BSTEventSinkTESWaitStartEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStartEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESWaitStartEvent

// @f4 0x14043d110  bscore/bstarrayalg.h:197
namespace ns_Find_TESWaitStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStopEvent>*, BSTEventSink<TESWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStopEvent* a, const BSTEventSinkTESWaitStopEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESWaitStopEvent_ArrayEqualFunctor(BSTEventSinkTESWaitStopEventPtrArray& arArray, BSTEventSinkTESWaitStopEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESWaitStopEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESWaitStopEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESWaitStopEvent_ArrayEqualFunctor

// @f4 0x14043d160  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESWaitStopEvent {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESWaitStopEvent(BSTEventSinkTESWaitStopEventPtrArray& arArray, BSTEventSinkTESWaitStopEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStopEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESWaitStopEvent

// @f4 0x14043d1b0  bscore/bstarrayalg.h:197
namespace ns_Find_TerminalMenuItemRunEvent_ArrayEqualFunctor {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TerminalMenuItemRunEvent>*, BSTEventSink<TerminalMenuItemRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTerminalMenuItemRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTerminalMenuItemRunEvent* a, const BSTEventSinkTerminalMenuItemRunEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TerminalMenuItemRunEvent_ArrayEqualFunctor(BSTEventSinkTerminalMenuItemRunEventPtrArray& arArray, BSTEventSinkTerminalMenuItemRunEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTerminalMenuItemRunEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TerminalMenuItemRunEvent_ArrayEqualFunctor

// @f4 0x14043d200  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TerminalMenuItemRunEvent {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TerminalMenuItemRunEvent(BSTEventSinkTerminalMenuItemRunEventPtrArray& arArray, BSTEventSinkTerminalMenuItemRunEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TerminalMenuItemRunEvent

// @f4 0x14043d250  bscore/bstarrayalg.h:197
namespace ns_Find_WorkshopNPCTransferEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WorkshopNPCTransferEvent>*, BSTEventSink<WorkshopNPCTransferEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshopNPCTransferEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshopNPCTransferEvent* a, const BSTEventSinkWorkshopNPCTransferEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_WorkshopNPCTransferEvent_ArrayEqualFunctor(BSTEventSinkWorkshopNPCTransferEventPtrArray& arArray, BSTEventSinkWorkshopNPCTransferEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshopNPCTransferEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_WorkshopNPCTransferEvent_ArrayEqualFunctor

// @f4 0x14043d2a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_WorkshopNPCTransferEvent {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_WorkshopNPCTransferEvent(BSTEventSinkWorkshopNPCTransferEventPtrArray& arArray, BSTEventSinkWorkshopNPCTransferEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_WorkshopNPCTransferEvent

// @f4 0x14043d2f0  bscore/bstarrayalg.h:197
namespace ns_Find_TESHitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESHitEvent>*, BSTEventSink<TESHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESHitEvent* a, const BSTEventSinkTESHitEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESHitEvent_ArrayEqualFunctor(BSTEventSinkTESHitEventPtrArray& arArray, BSTEventSinkTESHitEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESHitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESHitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESHitEvent_ArrayEqualFunctor

// @f4 0x14043d340  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESHitEvent {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESHitEvent(BSTEventSinkTESHitEventPtrArray& arArray, BSTEventSinkTESHitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESHitEvent

// @f4 0x14043d390  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSEventProcessedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSEventProcessedEvent>*, BSTEventSink<BGSEventProcessedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSEventProcessedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSEventProcessedEvent* a, const BSTEventSinkBGSEventProcessedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSEventProcessedEvent_ArrayEqualFunctor(BSTEventSinkBGSEventProcessedEventPtrArray& arArray, BSTEventSinkBGSEventProcessedEvent*& arValue, BSTEventSinkBGSEventProcessedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSEventProcessedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSEventProcessedEvent_ArrayEqualFunctor

// @f4 0x14043d3f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSEventProcessedEvent {
struct BSTEventSinkBGSEventProcessedEvent;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSEventProcessedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSEventProcessedEvent(BSTEventSinkBGSEventProcessedEventPtrArray& arArray, BSTEventSinkBGSEventProcessedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSEventProcessedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSEventProcessedEvent

// @f4 0x14043d450  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSLocationLoadedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSLocationLoadedEvent>*, BSTEventSink<BGSLocationLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSLocationLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSLocationLoadedEvent* a, const BSTEventSinkBGSLocationLoadedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSLocationLoadedEvent_ArrayEqualFunctor(BSTEventSinkBGSLocationLoadedEventPtrArray& arArray, BSTEventSinkBGSLocationLoadedEvent*& arValue, BSTEventSinkBGSLocationLoadedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSLocationLoadedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSLocationLoadedEvent_ArrayEqualFunctor

// @f4 0x14043d4b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSLocationLoadedEvent {
struct BSTEventSinkBGSLocationLoadedEvent;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSLocationLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSLocationLoadedEvent(BSTEventSinkBGSLocationLoadedEventPtrArray& arArray, BSTEventSinkBGSLocationLoadedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSLocationLoadedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSLocationLoadedEvent

// @f4 0x14043d510  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerCompanionDismiss_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTEventSink<BGSOnPlayerCompanionDismiss>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCompanionDismiss* a, const BSTEventSinkBGSOnPlayerCompanionDismiss* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerCompanionDismiss_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& arArray, BSTEventSinkBGSOnPlayerCompanionDismiss*& arValue, BSTEventSinkBGSOnPlayerCompanionDismissEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerCompanionDismiss_ArrayEqualFunctor

// @f4 0x14043d570  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerCompanionDismiss {
struct BSTEventSinkBGSOnPlayerCompanionDismiss;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCompanionDismissPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerCompanionDismiss(BSTEventSinkBGSOnPlayerCompanionDismissPtrArray& arArray, BSTEventSinkBGSOnPlayerCompanionDismiss*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCompanionDismiss**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerCompanionDismiss

// @f4 0x14043d5d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerCreateRobotEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTEventSink<BGSOnPlayerCreateRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerCreateRobotEvent* a, const BSTEventSinkBGSOnPlayerCreateRobotEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerCreateRobotEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& arArray, BSTEventSinkBGSOnPlayerCreateRobotEvent*& arValue, BSTEventSinkBGSOnPlayerCreateRobotEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerCreateRobotEvent_ArrayEqualFunctor

// @f4 0x14043d630  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerCreateRobotEvent {
struct BSTEventSinkBGSOnPlayerCreateRobotEvent;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerCreateRobotEvent(BSTEventSinkBGSOnPlayerCreateRobotEventPtrArray& arArray, BSTEventSinkBGSOnPlayerCreateRobotEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerCreateRobotEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerCreateRobotEvent

// @f4 0x14043d690  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerEnterVertibirdEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* a, const BSTEventSinkBGSOnPlayerEnterVertibirdEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerEnterVertibirdEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& arArray, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& arValue, BSTEventSinkBGSOnPlayerEnterVertibirdEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerEnterVertibirdEvent_ArrayEqualFunctor

// @f4 0x14043d6f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerEnterVertibirdEvent {
struct BSTEventSinkBGSOnPlayerEnterVertibirdEvent;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerEnterVertibirdEvent(BSTEventSinkBGSOnPlayerEnterVertibirdEventPtrArray& arArray, BSTEventSinkBGSOnPlayerEnterVertibirdEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerEnterVertibirdEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerEnterVertibirdEvent

// @f4 0x14043d750  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerFallLongDistances_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTEventSink<BGSOnPlayerFallLongDistances>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFallLongDistances* a, const BSTEventSinkBGSOnPlayerFallLongDistances* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerFallLongDistances_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& arArray, BSTEventSinkBGSOnPlayerFallLongDistances*& arValue, BSTEventSinkBGSOnPlayerFallLongDistancesEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerFallLongDistances_ArrayEqualFunctor

// @f4 0x14043d7b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerFallLongDistances {
struct BSTEventSinkBGSOnPlayerFallLongDistances;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerFallLongDistances(BSTEventSinkBGSOnPlayerFallLongDistancesPtrArray& arArray, BSTEventSinkBGSOnPlayerFallLongDistances*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFallLongDistances**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerFallLongDistances

// @f4 0x14043d810  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerFireWeaponEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTEventSink<BGSOnPlayerFireWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerFireWeaponEvent* a, const BSTEventSinkBGSOnPlayerFireWeaponEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerFireWeaponEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& arArray, BSTEventSinkBGSOnPlayerFireWeaponEvent*& arValue, BSTEventSinkBGSOnPlayerFireWeaponEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerFireWeaponEvent_ArrayEqualFunctor

// @f4 0x14043d870  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerFireWeaponEvent {
struct BSTEventSinkBGSOnPlayerFireWeaponEvent;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerFireWeaponEvent(BSTEventSinkBGSOnPlayerFireWeaponEventPtrArray& arArray, BSTEventSinkBGSOnPlayerFireWeaponEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerFireWeaponEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerFireWeaponEvent

// @f4 0x14043d8d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerHealTeammateEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTEventSink<BGSOnPlayerHealTeammateEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerHealTeammateEvent* a, const BSTEventSinkBGSOnPlayerHealTeammateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerHealTeammateEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& arArray, BSTEventSinkBGSOnPlayerHealTeammateEvent*& arValue, BSTEventSinkBGSOnPlayerHealTeammateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerHealTeammateEvent_ArrayEqualFunctor

// @f4 0x14043d930  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerHealTeammateEvent {
struct BSTEventSinkBGSOnPlayerHealTeammateEvent;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerHealTeammateEvent(BSTEventSinkBGSOnPlayerHealTeammateEventPtrArray& arArray, BSTEventSinkBGSOnPlayerHealTeammateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerHealTeammateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerHealTeammateEvent

// @f4 0x14043d990  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerModArmorWeaponEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* a, const BSTEventSinkBGSOnPlayerModArmorWeaponEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerModArmorWeaponEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& arArray, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& arValue, BSTEventSinkBGSOnPlayerModArmorWeaponEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerModArmorWeaponEvent_ArrayEqualFunctor

// @f4 0x14043d9f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerModArmorWeaponEvent {
struct BSTEventSinkBGSOnPlayerModArmorWeaponEvent;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerModArmorWeaponEvent(BSTEventSinkBGSOnPlayerModArmorWeaponEventPtrArray& arArray, BSTEventSinkBGSOnPlayerModArmorWeaponEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModArmorWeaponEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerModArmorWeaponEvent

// @f4 0x14043da50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerModRobotEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTEventSink<BGSOnPlayerModRobotEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerModRobotEvent* a, const BSTEventSinkBGSOnPlayerModRobotEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerModRobotEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& arArray, BSTEventSinkBGSOnPlayerModRobotEvent*& arValue, BSTEventSinkBGSOnPlayerModRobotEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerModRobotEvent_ArrayEqualFunctor

// @f4 0x14043dab0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerModRobotEvent {
struct BSTEventSinkBGSOnPlayerModRobotEvent;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerModRobotEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerModRobotEvent(BSTEventSinkBGSOnPlayerModRobotEventPtrArray& arArray, BSTEventSinkBGSOnPlayerModRobotEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerModRobotEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerModRobotEvent

// @f4 0x14043db10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerSwimmingEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTEventSink<BGSOnPlayerSwimmingEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerSwimmingEvent* a, const BSTEventSinkBGSOnPlayerSwimmingEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerSwimmingEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& arArray, BSTEventSinkBGSOnPlayerSwimmingEvent*& arValue, BSTEventSinkBGSOnPlayerSwimmingEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerSwimmingEvent_ArrayEqualFunctor

// @f4 0x14043db70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerSwimmingEvent {
struct BSTEventSinkBGSOnPlayerSwimmingEvent;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerSwimmingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerSwimmingEvent(BSTEventSinkBGSOnPlayerSwimmingEventPtrArray& arArray, BSTEventSinkBGSOnPlayerSwimmingEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerSwimmingEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerSwimmingEvent

// @f4 0x14043dbd0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnPlayerUseWorkBenchEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* a, const BSTEventSinkBGSOnPlayerUseWorkBenchEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnPlayerUseWorkBenchEvent_ArrayEqualFunctor(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& arArray, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& arValue, BSTEventSinkBGSOnPlayerUseWorkBenchEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnPlayerUseWorkBenchEvent_ArrayEqualFunctor

// @f4 0x14043dc30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnPlayerUseWorkBenchEvent {
struct BSTEventSinkBGSOnPlayerUseWorkBenchEvent;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnPlayerUseWorkBenchEvent(BSTEventSinkBGSOnPlayerUseWorkBenchEventPtrArray& arArray, BSTEventSinkBGSOnPlayerUseWorkBenchEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnPlayerUseWorkBenchEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnPlayerUseWorkBenchEvent

// @f4 0x14043dc90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSOnSpeechChallengeAvailable_ArrayEqualFunctor {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTEventSink<BGSOnSpeechChallengeAvailable>*>: tells whether two items are the same.
struct BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor {
    bool operator()(const BSTEventSinkBGSOnSpeechChallengeAvailable* a, const BSTEventSinkBGSOnSpeechChallengeAvailable* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSOnSpeechChallengeAvailable_ArrayEqualFunctor(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& arArray, BSTEventSinkBGSOnSpeechChallengeAvailable*& arValue, BSTEventSinkBGSOnSpeechChallengeAvailableEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSOnSpeechChallengeAvailable_ArrayEqualFunctor

// @f4 0x14043dcf0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSOnSpeechChallengeAvailable {
struct BSTEventSinkBGSOnSpeechChallengeAvailable;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSOnSpeechChallengeAvailable(BSTEventSinkBGSOnSpeechChallengeAvailablePtrArray& arArray, BSTEventSinkBGSOnSpeechChallengeAvailable*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSOnSpeechChallengeAvailable**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSOnSpeechChallengeAvailable

// @f4 0x14043dd50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSRadiationDamageEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSRadiationDamageEvent>*, BSTEventSink<BGSRadiationDamageEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSRadiationDamageEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSRadiationDamageEvent* a, const BSTEventSinkBGSRadiationDamageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSRadiationDamageEvent_ArrayEqualFunctor(BSTEventSinkBGSRadiationDamageEventPtrArray& arArray, BSTEventSinkBGSRadiationDamageEvent*& arValue, BSTEventSinkBGSRadiationDamageEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSRadiationDamageEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSRadiationDamageEvent_ArrayEqualFunctor

// @f4 0x14043ddb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSRadiationDamageEvent {
struct BSTEventSinkBGSRadiationDamageEvent;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSRadiationDamageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSRadiationDamageEvent(BSTEventSinkBGSRadiationDamageEventPtrArray& arArray, BSTEventSinkBGSRadiationDamageEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSRadiationDamageEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSRadiationDamageEvent

// @f4 0x14043de10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HolotapeChatterEvent_ArrayEqualFunctor {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapeChatterEvent>*, BSTEventSink<HolotapeChatterEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapeChatterEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapeChatterEvent* a, const BSTEventSinkHolotapeChatterEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_HolotapeChatterEvent_ArrayEqualFunctor(BSTEventSinkHolotapeChatterEventPtrArray& arArray, BSTEventSinkHolotapeChatterEvent*& arValue, BSTEventSinkHolotapeChatterEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHolotapeChatterEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HolotapeChatterEvent_ArrayEqualFunctor

// @f4 0x14043de70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HolotapeChatterEvent {
struct BSTEventSinkHolotapeChatterEvent;  // BSTEventSink<HolotapeChatterEvent>

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeChatterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_HolotapeChatterEvent(BSTEventSinkHolotapeChatterEventPtrArray& arArray, BSTEventSinkHolotapeChatterEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapeChatterEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HolotapeChatterEvent

// @f4 0x14043ded0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HolotapePlayEvent_ArrayEqualFunctor {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HolotapePlayEvent>*, BSTEventSink<HolotapePlayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHolotapePlayEventEqualFunctor {
    bool operator()(const BSTEventSinkHolotapePlayEvent* a, const BSTEventSinkHolotapePlayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_HolotapePlayEvent_ArrayEqualFunctor(BSTEventSinkHolotapePlayEventPtrArray& arArray, BSTEventSinkHolotapePlayEvent*& arValue, BSTEventSinkHolotapePlayEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHolotapePlayEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HolotapePlayEvent_ArrayEqualFunctor

// @f4 0x14043df30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HolotapePlayEvent {
struct BSTEventSinkHolotapePlayEvent;  // BSTEventSink<HolotapePlayEvent>

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapePlayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_HolotapePlayEvent(BSTEventSinkHolotapePlayEventPtrArray& arArray, BSTEventSinkHolotapePlayEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHolotapePlayEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HolotapePlayEvent

// @f4 0x14043df90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESActivateEvent_ArrayEqualFunctor {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActivateEvent>*, BSTEventSink<TESActivateEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActivateEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActivateEvent* a, const BSTEventSinkTESActivateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESActivateEvent_ArrayEqualFunctor(BSTEventSinkTESActivateEventPtrArray& arArray, BSTEventSinkTESActivateEvent*& arValue, BSTEventSinkTESActivateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESActivateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESActivateEvent_ArrayEqualFunctor

// @f4 0x14043dff0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESActivateEvent {
struct BSTEventSinkTESActivateEvent;  // BSTEventSink<TESActivateEvent>

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActivateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESActivateEvent(BSTEventSinkTESActivateEventPtrArray& arArray, BSTEventSinkTESActivateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActivateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESActivateEvent

// @f4 0x14043e050  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESActiveEffectApplyRemoveEvent_ArrayEqualFunctor {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTEventSink<TESActiveEffectApplyRemoveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActiveEffectApplyRemoveEvent* a, const BSTEventSinkTESActiveEffectApplyRemoveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESActiveEffectApplyRemoveEvent_ArrayEqualFunctor(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& arArray, BSTEventSinkTESActiveEffectApplyRemoveEvent*& arValue, BSTEventSinkTESActiveEffectApplyRemoveEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESActiveEffectApplyRemoveEvent_ArrayEqualFunctor

// @f4 0x14043e0b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESActiveEffectApplyRemoveEvent {
struct BSTEventSinkTESActiveEffectApplyRemoveEvent;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESActiveEffectApplyRemoveEvent(BSTEventSinkTESActiveEffectApplyRemoveEventPtrArray& arArray, BSTEventSinkTESActiveEffectApplyRemoveEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActiveEffectApplyRemoveEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESActiveEffectApplyRemoveEvent

// @f4 0x14043e110  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESActorLocationChangeEvent_ArrayEqualFunctor {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESActorLocationChangeEvent>*, BSTEventSink<TESActorLocationChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESActorLocationChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESActorLocationChangeEvent* a, const BSTEventSinkTESActorLocationChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESActorLocationChangeEvent_ArrayEqualFunctor(BSTEventSinkTESActorLocationChangeEventPtrArray& arArray, BSTEventSinkTESActorLocationChangeEvent*& arValue, BSTEventSinkTESActorLocationChangeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESActorLocationChangeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESActorLocationChangeEvent_ArrayEqualFunctor

// @f4 0x14043e170  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESActorLocationChangeEvent {
struct BSTEventSinkTESActorLocationChangeEvent;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESActorLocationChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESActorLocationChangeEvent(BSTEventSinkTESActorLocationChangeEventPtrArray& arArray, BSTEventSinkTESActorLocationChangeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESActorLocationChangeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESActorLocationChangeEvent

// @f4 0x14043e1d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESBookReadEvent_ArrayEqualFunctor {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESBookReadEvent>*, BSTEventSink<TESBookReadEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESBookReadEventEqualFunctor {
    bool operator()(const BSTEventSinkTESBookReadEvent* a, const BSTEventSinkTESBookReadEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESBookReadEvent_ArrayEqualFunctor(BSTEventSinkTESBookReadEventPtrArray& arArray, BSTEventSinkTESBookReadEvent*& arValue, BSTEventSinkTESBookReadEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESBookReadEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESBookReadEvent_ArrayEqualFunctor

// @f4 0x14043e230  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESBookReadEvent {
struct BSTEventSinkTESBookReadEvent;  // BSTEventSink<TESBookReadEvent>

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESBookReadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESBookReadEvent(BSTEventSinkTESBookReadEventPtrArray& arArray, BSTEventSinkTESBookReadEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESBookReadEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESBookReadEvent

// @f4 0x14043e290  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESCellAttachDetachEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellAttachDetachEvent>*, BSTEventSink<TESCellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellAttachDetachEvent* a, const BSTEventSinkTESCellAttachDetachEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESCellAttachDetachEvent_ArrayEqualFunctor(BSTEventSinkTESCellAttachDetachEventPtrArray& arArray, BSTEventSinkTESCellAttachDetachEvent*& arValue, BSTEventSinkTESCellAttachDetachEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCellAttachDetachEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESCellAttachDetachEvent_ArrayEqualFunctor

// @f4 0x14043e2f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESCellAttachDetachEvent {
struct BSTEventSinkTESCellAttachDetachEvent;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESCellAttachDetachEvent(BSTEventSinkTESCellAttachDetachEventPtrArray& arArray, BSTEventSinkTESCellAttachDetachEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellAttachDetachEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESCellAttachDetachEvent

// @f4 0x14043e350  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESCellFullyLoadedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellFullyLoadedEvent>*, BSTEventSink<TESCellFullyLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellFullyLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellFullyLoadedEvent* a, const BSTEventSinkTESCellFullyLoadedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESCellFullyLoadedEvent_ArrayEqualFunctor(BSTEventSinkTESCellFullyLoadedEventPtrArray& arArray, BSTEventSinkTESCellFullyLoadedEvent*& arValue, BSTEventSinkTESCellFullyLoadedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESCellFullyLoadedEvent_ArrayEqualFunctor

// @f4 0x14043e3b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESCellFullyLoadedEvent {
struct BSTEventSinkTESCellFullyLoadedEvent;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellFullyLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESCellFullyLoadedEvent(BSTEventSinkTESCellFullyLoadedEventPtrArray& arArray, BSTEventSinkTESCellFullyLoadedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellFullyLoadedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESCellFullyLoadedEvent

// @f4 0x14043e410  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESCellReadyToApplyDecalsEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTEventSink<TESCellReadyToApplyDecalsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCellReadyToApplyDecalsEvent* a, const BSTEventSinkTESCellReadyToApplyDecalsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESCellReadyToApplyDecalsEvent_ArrayEqualFunctor(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& arArray, BSTEventSinkTESCellReadyToApplyDecalsEvent*& arValue, BSTEventSinkTESCellReadyToApplyDecalsEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESCellReadyToApplyDecalsEvent_ArrayEqualFunctor

// @f4 0x14043e470  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESCellReadyToApplyDecalsEvent {
struct BSTEventSinkTESCellReadyToApplyDecalsEvent;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESCellReadyToApplyDecalsEvent(BSTEventSinkTESCellReadyToApplyDecalsEventPtrArray& arArray, BSTEventSinkTESCellReadyToApplyDecalsEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCellReadyToApplyDecalsEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESCellReadyToApplyDecalsEvent

// @f4 0x14043e4d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESCombatEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCombatEvent>*, BSTEventSink<TESCombatEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCombatEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCombatEvent* a, const BSTEventSinkTESCombatEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESCombatEvent_ArrayEqualFunctor(BSTEventSinkTESCombatEventPtrArray& arArray, BSTEventSinkTESCombatEvent*& arValue, BSTEventSinkTESCombatEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCombatEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESCombatEvent_ArrayEqualFunctor

// @f4 0x14043e530  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESCombatEvent {
struct BSTEventSinkTESCombatEvent;  // BSTEventSink<TESCombatEvent>

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCombatEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESCombatEvent(BSTEventSinkTESCombatEventPtrArray& arArray, BSTEventSinkTESCombatEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCombatEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESCombatEvent

// @f4 0x14043e590  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESCommandModeCompleteCommandEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTEventSink<TESCommandModeCompleteCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeCompleteCommandEvent* a, const BSTEventSinkTESCommandModeCompleteCommandEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESCommandModeCompleteCommandEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& arArray, BSTEventSinkTESCommandModeCompleteCommandEvent*& arValue, BSTEventSinkTESCommandModeCompleteCommandEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESCommandModeCompleteCommandEvent_ArrayEqualFunctor

// @f4 0x14043e5f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESCommandModeCompleteCommandEvent {
struct BSTEventSinkTESCommandModeCompleteCommandEvent;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeCompleteCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESCommandModeCompleteCommandEvent(BSTEventSinkTESCommandModeCompleteCommandEventPtrArray& arArray, BSTEventSinkTESCommandModeCompleteCommandEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeCompleteCommandEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESCommandModeCompleteCommandEvent

// @f4 0x14043e650  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESCommandModeEnterEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeEnterEvent>*, BSTEventSink<TESCommandModeEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeEnterEvent* a, const BSTEventSinkTESCommandModeEnterEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESCommandModeEnterEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeEnterEventPtrArray& arArray, BSTEventSinkTESCommandModeEnterEvent*& arValue, BSTEventSinkTESCommandModeEnterEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCommandModeEnterEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESCommandModeEnterEvent_ArrayEqualFunctor

// @f4 0x14043e6b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESCommandModeEnterEvent {
struct BSTEventSinkTESCommandModeEnterEvent;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESCommandModeEnterEvent(BSTEventSinkTESCommandModeEnterEventPtrArray& arArray, BSTEventSinkTESCommandModeEnterEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeEnterEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESCommandModeEnterEvent

// @f4 0x14043e710  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESCommandModeExitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeExitEvent>*, BSTEventSink<TESCommandModeExitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeExitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeExitEvent* a, const BSTEventSinkTESCommandModeExitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESCommandModeExitEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeExitEventPtrArray& arArray, BSTEventSinkTESCommandModeExitEvent*& arValue, BSTEventSinkTESCommandModeExitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCommandModeExitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESCommandModeExitEvent_ArrayEqualFunctor

// @f4 0x14043e770  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESCommandModeExitEvent {
struct BSTEventSinkTESCommandModeExitEvent;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeExitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESCommandModeExitEvent(BSTEventSinkTESCommandModeExitEventPtrArray& arArray, BSTEventSinkTESCommandModeExitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeExitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESCommandModeExitEvent

// @f4 0x14043e7d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESCommandModeGiveCommandEvent_ArrayEqualFunctor {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTEventSink<TESCommandModeGiveCommandEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor {
    bool operator()(const BSTEventSinkTESCommandModeGiveCommandEvent* a, const BSTEventSinkTESCommandModeGiveCommandEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESCommandModeGiveCommandEvent_ArrayEqualFunctor(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& arArray, BSTEventSinkTESCommandModeGiveCommandEvent*& arValue, BSTEventSinkTESCommandModeGiveCommandEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESCommandModeGiveCommandEvent_ArrayEqualFunctor

// @f4 0x14043e830  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESCommandModeGiveCommandEvent {
struct BSTEventSinkTESCommandModeGiveCommandEvent;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESCommandModeGiveCommandEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESCommandModeGiveCommandEvent(BSTEventSinkTESCommandModeGiveCommandEventPtrArray& arArray, BSTEventSinkTESCommandModeGiveCommandEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESCommandModeGiveCommandEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESCommandModeGiveCommandEvent

// @f4 0x14043e890  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESConsciousnessEvent_ArrayEqualFunctor {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESConsciousnessEvent>*, BSTEventSink<TESConsciousnessEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESConsciousnessEventEqualFunctor {
    bool operator()(const BSTEventSinkTESConsciousnessEvent* a, const BSTEventSinkTESConsciousnessEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESConsciousnessEvent_ArrayEqualFunctor(BSTEventSinkTESConsciousnessEventPtrArray& arArray, BSTEventSinkTESConsciousnessEvent*& arValue, BSTEventSinkTESConsciousnessEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESConsciousnessEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESConsciousnessEvent_ArrayEqualFunctor

// @f4 0x14043e8f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESConsciousnessEvent {
struct BSTEventSinkTESConsciousnessEvent;  // BSTEventSink<TESConsciousnessEvent>

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESConsciousnessEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESConsciousnessEvent(BSTEventSinkTESConsciousnessEventPtrArray& arArray, BSTEventSinkTESConsciousnessEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESConsciousnessEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESConsciousnessEvent

// @f4 0x14043e950  bscore/bstarrayalg.h:305
struct HeapAllocator64 // src: reasoned
{
    uint64_t* data;
    uint32_t capacity;
};

struct SmallSetArray64 // src: reasoned
{
    HeapAllocator64 allocator;
    uint32_t size;

    bool IsInArray_TESContainerChangedEvent_ArrayEqualFunctor( const uint64_t& item ) const;
};

bool SmallSetArray64::IsInArray_TESContainerChangedEvent_ArrayEqualFunctor( const uint64_t& item ) const
{
    int32_t found = -1;
    uint32_t count = size;
    for ( uint32_t i = 0; i < count; ++i )
    {
        if ( found != -1 )
        {
            break;
        }
        if ( allocator.data[i] == item )
        {
            found = static_cast<int32_t>( i );
        }
    }
    return found != -1;
}

// @f4 0x14043e9b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESContainerChangedEvent {
struct BSTEventSinkTESContainerChangedEvent;  // BSTEventSink<TESContainerChangedEvent>

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESContainerChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESContainerChangedEvent(BSTEventSinkTESContainerChangedEventPtrArray& arArray, BSTEventSinkTESContainerChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESContainerChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESContainerChangedEvent

// @f4 0x14043ea10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESDeathEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeathEvent>*, BSTEventSink<TESDeathEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeathEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeathEvent* a, const BSTEventSinkTESDeathEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESDeathEvent_ArrayEqualFunctor(BSTEventSinkTESDeathEventPtrArray& arArray, BSTEventSinkTESDeathEvent*& arValue, BSTEventSinkTESDeathEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESDeathEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESDeathEvent_ArrayEqualFunctor

// @f4 0x14043ea70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESDeathEvent {
struct BSTEventSinkTESDeathEvent;  // BSTEventSink<TESDeathEvent>

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESDeathEvent(BSTEventSinkTESDeathEventPtrArray& arArray, BSTEventSinkTESDeathEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeathEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESDeathEvent

// @f4 0x14043ead0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESDeferredKillEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDeferredKillEvent>*, BSTEventSink<TESDeferredKillEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDeferredKillEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDeferredKillEvent* a, const BSTEventSinkTESDeferredKillEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESDeferredKillEvent_ArrayEqualFunctor(BSTEventSinkTESDeferredKillEventPtrArray& arArray, BSTEventSinkTESDeferredKillEvent*& arValue, BSTEventSinkTESDeferredKillEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESDeferredKillEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESDeferredKillEvent_ArrayEqualFunctor

// @f4 0x14043eb30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESDeferredKillEvent {
struct BSTEventSinkTESDeferredKillEvent;  // BSTEventSink<TESDeferredKillEvent>

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDeferredKillEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESDeferredKillEvent(BSTEventSinkTESDeferredKillEventPtrArray& arArray, BSTEventSinkTESDeferredKillEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDeferredKillEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESDeferredKillEvent

// @f4 0x14043eb90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESDestructionStageChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDestructionStageChangedEvent>*, BSTEventSink<TESDestructionStageChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDestructionStageChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDestructionStageChangedEvent* a, const BSTEventSinkTESDestructionStageChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESDestructionStageChangedEvent_ArrayEqualFunctor(BSTEventSinkTESDestructionStageChangedEventPtrArray& arArray, BSTEventSinkTESDestructionStageChangedEvent*& arValue, BSTEventSinkTESDestructionStageChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESDestructionStageChangedEvent_ArrayEqualFunctor

// @f4 0x14043ebf0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESDestructionStageChangedEvent {
struct BSTEventSinkTESDestructionStageChangedEvent;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDestructionStageChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESDestructionStageChangedEvent(BSTEventSinkTESDestructionStageChangedEventPtrArray& arArray, BSTEventSinkTESDestructionStageChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDestructionStageChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESDestructionStageChangedEvent

// @f4 0x14043ec50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESEnterBleedoutEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterBleedoutEvent>*, BSTEventSink<TESEnterBleedoutEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterBleedoutEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterBleedoutEvent* a, const BSTEventSinkTESEnterBleedoutEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESEnterBleedoutEvent_ArrayEqualFunctor(BSTEventSinkTESEnterBleedoutEventPtrArray& arArray, BSTEventSinkTESEnterBleedoutEvent*& arValue, BSTEventSinkTESEnterBleedoutEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEnterBleedoutEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESEnterBleedoutEvent_ArrayEqualFunctor

// @f4 0x14043ecb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESEnterBleedoutEvent {
struct BSTEventSinkTESEnterBleedoutEvent;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterBleedoutEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESEnterBleedoutEvent(BSTEventSinkTESEnterBleedoutEventPtrArray& arArray, BSTEventSinkTESEnterBleedoutEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterBleedoutEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESEnterBleedoutEvent

// @f4 0x14043ed10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESEnterSneakingEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEnterSneakingEvent>*, BSTEventSink<TESEnterSneakingEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEnterSneakingEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEnterSneakingEvent* a, const BSTEventSinkTESEnterSneakingEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESEnterSneakingEvent_ArrayEqualFunctor(BSTEventSinkTESEnterSneakingEventPtrArray& arArray, BSTEventSinkTESEnterSneakingEvent*& arValue, BSTEventSinkTESEnterSneakingEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEnterSneakingEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESEnterSneakingEvent_ArrayEqualFunctor

// @f4 0x14043ed70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESEnterSneakingEvent {
struct BSTEventSinkTESEnterSneakingEvent;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEnterSneakingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESEnterSneakingEvent(BSTEventSinkTESEnterSneakingEventPtrArray& arArray, BSTEventSinkTESEnterSneakingEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEnterSneakingEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESEnterSneakingEvent

// @f4 0x14043edd0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESEquipEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEquipEvent>*, BSTEventSink<TESEquipEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEquipEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEquipEvent* a, const BSTEventSinkTESEquipEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESEquipEvent_ArrayEqualFunctor(BSTEventSinkTESEquipEventPtrArray& arArray, BSTEventSinkTESEquipEvent*& arValue, BSTEventSinkTESEquipEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEquipEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESEquipEvent_ArrayEqualFunctor

// @f4 0x14043ee30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESEquipEvent {
struct BSTEventSinkTESEquipEvent;  // BSTEventSink<TESEquipEvent>

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEquipEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESEquipEvent(BSTEventSinkTESEquipEventPtrArray& arArray, BSTEventSinkTESEquipEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEquipEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESEquipEvent

// @f4 0x14043ee90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESEscortWaitStartEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStartEvent>*, BSTEventSink<TESEscortWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStartEvent* a, const BSTEventSinkTESEscortWaitStartEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESEscortWaitStartEvent_ArrayEqualFunctor(BSTEventSinkTESEscortWaitStartEventPtrArray& arArray, BSTEventSinkTESEscortWaitStartEvent*& arValue, BSTEventSinkTESEscortWaitStartEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEscortWaitStartEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESEscortWaitStartEvent_ArrayEqualFunctor

// @f4 0x14043eef0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESEscortWaitStartEvent {
struct BSTEventSinkTESEscortWaitStartEvent;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESEscortWaitStartEvent(BSTEventSinkTESEscortWaitStartEventPtrArray& arArray, BSTEventSinkTESEscortWaitStartEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStartEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESEscortWaitStartEvent

// @f4 0x14043ef50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESEscortWaitStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESEscortWaitStopEvent>*, BSTEventSink<TESEscortWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESEscortWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESEscortWaitStopEvent* a, const BSTEventSinkTESEscortWaitStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESEscortWaitStopEvent_ArrayEqualFunctor(BSTEventSinkTESEscortWaitStopEventPtrArray& arArray, BSTEventSinkTESEscortWaitStopEvent*& arValue, BSTEventSinkTESEscortWaitStopEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESEscortWaitStopEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESEscortWaitStopEvent_ArrayEqualFunctor

// @f4 0x14043efb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESEscortWaitStopEvent {
struct BSTEventSinkTESEscortWaitStopEvent;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESEscortWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESEscortWaitStopEvent(BSTEventSinkTESEscortWaitStopEventPtrArray& arArray, BSTEventSinkTESEscortWaitStopEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESEscortWaitStopEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESEscortWaitStopEvent

// @f4 0x14043f010  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESExitFurnitureEvent_ArrayEqualFunctor {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESExitFurnitureEvent>*, BSTEventSink<TESExitFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESExitFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESExitFurnitureEvent* a, const BSTEventSinkTESExitFurnitureEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESExitFurnitureEvent_ArrayEqualFunctor(BSTEventSinkTESExitFurnitureEventPtrArray& arArray, BSTEventSinkTESExitFurnitureEvent*& arValue, BSTEventSinkTESExitFurnitureEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESExitFurnitureEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESExitFurnitureEvent_ArrayEqualFunctor

// @f4 0x14043f070  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESExitFurnitureEvent {
struct BSTEventSinkTESExitFurnitureEvent;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESExitFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESExitFurnitureEvent(BSTEventSinkTESExitFurnitureEventPtrArray& arArray, BSTEventSinkTESExitFurnitureEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESExitFurnitureEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESExitFurnitureEvent

// @f4 0x14043f0d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESFormDeleteEvent_ArrayEqualFunctor {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormDeleteEvent>*, BSTEventSink<TESFormDeleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormDeleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormDeleteEvent* a, const BSTEventSinkTESFormDeleteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESFormDeleteEvent_ArrayEqualFunctor(BSTEventSinkTESFormDeleteEventPtrArray& arArray, BSTEventSinkTESFormDeleteEvent*& arValue, BSTEventSinkTESFormDeleteEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESFormDeleteEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESFormDeleteEvent_ArrayEqualFunctor

// @f4 0x14043f130  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESFormDeleteEvent {
struct BSTEventSinkTESFormDeleteEvent;  // BSTEventSink<TESFormDeleteEvent>

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormDeleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESFormDeleteEvent(BSTEventSinkTESFormDeleteEventPtrArray& arArray, BSTEventSinkTESFormDeleteEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormDeleteEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESFormDeleteEvent

// @f4 0x14043f190  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESFormIDRemapEvent_ArrayEqualFunctor {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFormIDRemapEvent>*, BSTEventSink<TESFormIDRemapEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFormIDRemapEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFormIDRemapEvent* a, const BSTEventSinkTESFormIDRemapEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESFormIDRemapEvent_ArrayEqualFunctor(BSTEventSinkTESFormIDRemapEventPtrArray& arArray, BSTEventSinkTESFormIDRemapEvent*& arValue, BSTEventSinkTESFormIDRemapEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESFormIDRemapEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESFormIDRemapEvent_ArrayEqualFunctor

// @f4 0x14043f1f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESFormIDRemapEvent {
struct BSTEventSinkTESFormIDRemapEvent;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFormIDRemapEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESFormIDRemapEvent(BSTEventSinkTESFormIDRemapEventPtrArray& arArray, BSTEventSinkTESFormIDRemapEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFormIDRemapEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESFormIDRemapEvent

// @f4 0x14043f250  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESFurnitureEvent_ArrayEqualFunctor {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESFurnitureEvent>*, BSTEventSink<TESFurnitureEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESFurnitureEventEqualFunctor {
    bool operator()(const BSTEventSinkTESFurnitureEvent* a, const BSTEventSinkTESFurnitureEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESFurnitureEvent_ArrayEqualFunctor(BSTEventSinkTESFurnitureEventPtrArray& arArray, BSTEventSinkTESFurnitureEvent*& arValue, BSTEventSinkTESFurnitureEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESFurnitureEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESFurnitureEvent_ArrayEqualFunctor

// @f4 0x14043f2b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESFurnitureEvent {
struct BSTEventSinkTESFurnitureEvent;  // BSTEventSink<TESFurnitureEvent>

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESFurnitureEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESFurnitureEvent(BSTEventSinkTESFurnitureEventPtrArray& arArray, BSTEventSinkTESFurnitureEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESFurnitureEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESFurnitureEvent

// @f4 0x14043f310  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESGrabReleaseEvent_ArrayEqualFunctor {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESGrabReleaseEvent>*, BSTEventSink<TESGrabReleaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESGrabReleaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESGrabReleaseEvent* a, const BSTEventSinkTESGrabReleaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESGrabReleaseEvent_ArrayEqualFunctor(BSTEventSinkTESGrabReleaseEventPtrArray& arArray, BSTEventSinkTESGrabReleaseEvent*& arValue, BSTEventSinkTESGrabReleaseEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESGrabReleaseEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESGrabReleaseEvent_ArrayEqualFunctor

// @f4 0x14043f370  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESGrabReleaseEvent {
struct BSTEventSinkTESGrabReleaseEvent;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESGrabReleaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESGrabReleaseEvent(BSTEventSinkTESGrabReleaseEventPtrArray& arArray, BSTEventSinkTESGrabReleaseEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESGrabReleaseEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESGrabReleaseEvent

// @f4 0x14043f3d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESInitScriptEvent_ArrayEqualFunctor {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESInitScriptEvent>*, BSTEventSink<TESInitScriptEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESInitScriptEventEqualFunctor {
    bool operator()(const BSTEventSinkTESInitScriptEvent* a, const BSTEventSinkTESInitScriptEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESInitScriptEvent_ArrayEqualFunctor(BSTEventSinkTESInitScriptEventPtrArray& arArray, BSTEventSinkTESInitScriptEvent*& arValue, BSTEventSinkTESInitScriptEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESInitScriptEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESInitScriptEvent_ArrayEqualFunctor

// @f4 0x14043f430  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESInitScriptEvent {
struct BSTEventSinkTESInitScriptEvent;  // BSTEventSink<TESInitScriptEvent>

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESInitScriptEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESInitScriptEvent(BSTEventSinkTESInitScriptEventPtrArray& arArray, BSTEventSinkTESInitScriptEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESInitScriptEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESInitScriptEvent

// @f4 0x14043f490  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESLimbCrippleEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLimbCrippleEvent>*, BSTEventSink<TESLimbCrippleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLimbCrippleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLimbCrippleEvent* a, const BSTEventSinkTESLimbCrippleEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESLimbCrippleEvent_ArrayEqualFunctor(BSTEventSinkTESLimbCrippleEventPtrArray& arArray, BSTEventSinkTESLimbCrippleEvent*& arValue, BSTEventSinkTESLimbCrippleEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESLimbCrippleEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESLimbCrippleEvent_ArrayEqualFunctor

// @f4 0x14043f4f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESLimbCrippleEvent {
struct BSTEventSinkTESLimbCrippleEvent;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLimbCrippleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESLimbCrippleEvent(BSTEventSinkTESLimbCrippleEventPtrArray& arArray, BSTEventSinkTESLimbCrippleEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLimbCrippleEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESLimbCrippleEvent

// @f4 0x14043f550  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESLoadGameEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLoadGameEvent>*, BSTEventSink<TESLoadGameEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLoadGameEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLoadGameEvent* a, const BSTEventSinkTESLoadGameEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESLoadGameEvent_ArrayEqualFunctor(BSTEventSinkTESLoadGameEventPtrArray& arArray, BSTEventSinkTESLoadGameEvent*& arValue, BSTEventSinkTESLoadGameEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESLoadGameEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESLoadGameEvent_ArrayEqualFunctor

// @f4 0x14043f5b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESLoadGameEvent {
struct BSTEventSinkTESLoadGameEvent;  // BSTEventSink<TESLoadGameEvent>

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESLoadGameEvent(BSTEventSinkTESLoadGameEventPtrArray& arArray, BSTEventSinkTESLoadGameEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLoadGameEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESLoadGameEvent

// @f4 0x14043f610  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESLocationClearedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLocationClearedEvent>*, BSTEventSink<TESLocationClearedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLocationClearedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLocationClearedEvent* a, const BSTEventSinkTESLocationClearedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESLocationClearedEvent_ArrayEqualFunctor(BSTEventSinkTESLocationClearedEventPtrArray& arArray, BSTEventSinkTESLocationClearedEvent*& arValue, BSTEventSinkTESLocationClearedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESLocationClearedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESLocationClearedEvent_ArrayEqualFunctor

// @f4 0x14043f670  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESLocationClearedEvent {
struct BSTEventSinkTESLocationClearedEvent;  // BSTEventSink<TESLocationClearedEvent>

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLocationClearedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESLocationClearedEvent(BSTEventSinkTESLocationClearedEventPtrArray& arArray, BSTEventSinkTESLocationClearedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLocationClearedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESLocationClearedEvent

// @f4 0x14043f6d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESLockChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESLockChangedEvent>*, BSTEventSink<TESLockChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESLockChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESLockChangedEvent* a, const BSTEventSinkTESLockChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESLockChangedEvent_ArrayEqualFunctor(BSTEventSinkTESLockChangedEventPtrArray& arArray, BSTEventSinkTESLockChangedEvent*& arValue, BSTEventSinkTESLockChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESLockChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESLockChangedEvent_ArrayEqualFunctor

// @f4 0x14043f730  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESLockChangedEvent {
struct BSTEventSinkTESLockChangedEvent;  // BSTEventSink<TESLockChangedEvent>

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESLockChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESLockChangedEvent(BSTEventSinkTESLockChangedEventPtrArray& arArray, BSTEventSinkTESLockChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESLockChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESLockChangedEvent

// @f4 0x14043f790  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESMagicEffectApplyEvent_ArrayEqualFunctor {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicEffectApplyEvent>*, BSTEventSink<TESMagicEffectApplyEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicEffectApplyEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicEffectApplyEvent* a, const BSTEventSinkTESMagicEffectApplyEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESMagicEffectApplyEvent_ArrayEqualFunctor(BSTEventSinkTESMagicEffectApplyEventPtrArray& arArray, BSTEventSinkTESMagicEffectApplyEvent*& arValue, BSTEventSinkTESMagicEffectApplyEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESMagicEffectApplyEvent_ArrayEqualFunctor

// @f4 0x14043f7f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESMagicEffectApplyEvent {
struct BSTEventSinkTESMagicEffectApplyEvent;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicEffectApplyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESMagicEffectApplyEvent(BSTEventSinkTESMagicEffectApplyEventPtrArray& arArray, BSTEventSinkTESMagicEffectApplyEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicEffectApplyEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESMagicEffectApplyEvent

// @f4 0x14043f850  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESMagicWardHitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESMagicWardHitEvent>*, BSTEventSink<TESMagicWardHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESMagicWardHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESMagicWardHitEvent* a, const BSTEventSinkTESMagicWardHitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESMagicWardHitEvent_ArrayEqualFunctor(BSTEventSinkTESMagicWardHitEventPtrArray& arArray, BSTEventSinkTESMagicWardHitEvent*& arValue, BSTEventSinkTESMagicWardHitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESMagicWardHitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESMagicWardHitEvent_ArrayEqualFunctor

// @f4 0x14043f8b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESMagicWardHitEvent {
struct BSTEventSinkTESMagicWardHitEvent;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESMagicWardHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESMagicWardHitEvent(BSTEventSinkTESMagicWardHitEventPtrArray& arArray, BSTEventSinkTESMagicWardHitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESMagicWardHitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESMagicWardHitEvent

// @f4 0x14043f910  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESObjectLoadedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectLoadedEvent>*, BSTEventSink<TESObjectLoadedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectLoadedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectLoadedEvent* a, const BSTEventSinkTESObjectLoadedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectLoadedEvent_ArrayEqualFunctor(BSTEventSinkTESObjectLoadedEventPtrArray& arArray, BSTEventSinkTESObjectLoadedEvent*& arValue, BSTEventSinkTESObjectLoadedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESObjectLoadedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectLoadedEvent_ArrayEqualFunctor

// @f4 0x14043f970  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESObjectLoadedEvent {
struct BSTEventSinkTESObjectLoadedEvent;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectLoadedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESObjectLoadedEvent(BSTEventSinkTESObjectLoadedEventPtrArray& arArray, BSTEventSinkTESObjectLoadedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectLoadedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESObjectLoadedEvent

// @f4 0x14043f9d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESObjectREFRTranslationEvent_ArrayEqualFunctor {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTEventSink<TESObjectREFRTranslationEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESObjectREFRTranslationEventEqualFunctor {
    bool operator()(const BSTEventSinkTESObjectREFRTranslationEvent* a, const BSTEventSinkTESObjectREFRTranslationEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFRTranslationEvent_ArrayEqualFunctor(BSTEventSinkTESObjectREFRTranslationEventPtrArray& arArray, BSTEventSinkTESObjectREFRTranslationEvent*& arValue, BSTEventSinkTESObjectREFRTranslationEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFRTranslationEvent_ArrayEqualFunctor

// @f4 0x14043fa30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESObjectREFRTranslationEvent {
struct BSTEventSinkTESObjectREFRTranslationEvent;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESObjectREFRTranslationEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESObjectREFRTranslationEvent(BSTEventSinkTESObjectREFRTranslationEventPtrArray& arArray, BSTEventSinkTESObjectREFRTranslationEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESObjectREFRTranslationEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESObjectREFRTranslationEvent

// @f4 0x14043fa90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESOnPCDialogueTargetEvent_ArrayEqualFunctor {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTEventSink<TESOnPCDialogueTargetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOnPCDialogueTargetEvent* a, const BSTEventSinkTESOnPCDialogueTargetEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESOnPCDialogueTargetEvent_ArrayEqualFunctor(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& arArray, BSTEventSinkTESOnPCDialogueTargetEvent*& arValue, BSTEventSinkTESOnPCDialogueTargetEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESOnPCDialogueTargetEvent_ArrayEqualFunctor

// @f4 0x14043faf0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESOnPCDialogueTargetEvent {
struct BSTEventSinkTESOnPCDialogueTargetEvent;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOnPCDialogueTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESOnPCDialogueTargetEvent(BSTEventSinkTESOnPCDialogueTargetEventPtrArray& arArray, BSTEventSinkTESOnPCDialogueTargetEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOnPCDialogueTargetEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESOnPCDialogueTargetEvent

// @f4 0x14043fb50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESOpenCloseEvent_ArrayEqualFunctor {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESOpenCloseEvent>*, BSTEventSink<TESOpenCloseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESOpenCloseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESOpenCloseEvent* a, const BSTEventSinkTESOpenCloseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESOpenCloseEvent_ArrayEqualFunctor(BSTEventSinkTESOpenCloseEventPtrArray& arArray, BSTEventSinkTESOpenCloseEvent*& arValue, BSTEventSinkTESOpenCloseEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESOpenCloseEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESOpenCloseEvent_ArrayEqualFunctor

// @f4 0x14043fbb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESOpenCloseEvent {
struct BSTEventSinkTESOpenCloseEvent;  // BSTEventSink<TESOpenCloseEvent>

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESOpenCloseEvent(BSTEventSinkTESOpenCloseEventPtrArray& arArray, BSTEventSinkTESOpenCloseEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESOpenCloseEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESOpenCloseEvent

// @f4 0x14043fc10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESPackageEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPackageEvent>*, BSTEventSink<TESPackageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPackageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPackageEvent* a, const BSTEventSinkTESPackageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESPackageEvent_ArrayEqualFunctor(BSTEventSinkTESPackageEventPtrArray& arArray, BSTEventSinkTESPackageEvent*& arValue, BSTEventSinkTESPackageEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESPackageEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESPackageEvent_ArrayEqualFunctor

// @f4 0x14043fc70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESPackageEvent {
struct BSTEventSinkTESPackageEvent;  // BSTEventSink<TESPackageEvent>

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPackageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESPackageEvent(BSTEventSinkTESPackageEventPtrArray& arArray, BSTEventSinkTESPackageEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPackageEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESPackageEvent

// @f4 0x14043fcd0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESPerkEntryRunEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPerkEntryRunEvent>*, BSTEventSink<TESPerkEntryRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPerkEntryRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPerkEntryRunEvent* a, const BSTEventSinkTESPerkEntryRunEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESPerkEntryRunEvent_ArrayEqualFunctor(BSTEventSinkTESPerkEntryRunEventPtrArray& arArray, BSTEventSinkTESPerkEntryRunEvent*& arValue, BSTEventSinkTESPerkEntryRunEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESPerkEntryRunEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESPerkEntryRunEvent_ArrayEqualFunctor

// @f4 0x14043fd30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESPerkEntryRunEvent {
struct BSTEventSinkTESPerkEntryRunEvent;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPerkEntryRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESPerkEntryRunEvent(BSTEventSinkTESPerkEntryRunEventPtrArray& arArray, BSTEventSinkTESPerkEntryRunEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPerkEntryRunEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESPerkEntryRunEvent

// @f4 0x14043fd90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESPickNewIdleEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickNewIdleEvent>*, BSTEventSink<TESPickNewIdleEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickNewIdleEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickNewIdleEvent* a, const BSTEventSinkTESPickNewIdleEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESPickNewIdleEvent_ArrayEqualFunctor(BSTEventSinkTESPickNewIdleEventPtrArray& arArray, BSTEventSinkTESPickNewIdleEvent*& arValue, BSTEventSinkTESPickNewIdleEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESPickNewIdleEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESPickNewIdleEvent_ArrayEqualFunctor

// @f4 0x14043fdf0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESPickNewIdleEvent {
struct BSTEventSinkTESPickNewIdleEvent;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickNewIdleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESPickNewIdleEvent(BSTEventSinkTESPickNewIdleEventPtrArray& arArray, BSTEventSinkTESPickNewIdleEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickNewIdleEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESPickNewIdleEvent

// @f4 0x14043fe50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESPickpocketFailedEvent_ArrayEqualFunctor {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESPickpocketFailedEvent>*, BSTEventSink<TESPickpocketFailedEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESPickpocketFailedEventEqualFunctor {
    bool operator()(const BSTEventSinkTESPickpocketFailedEvent* a, const BSTEventSinkTESPickpocketFailedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESPickpocketFailedEvent_ArrayEqualFunctor(BSTEventSinkTESPickpocketFailedEventPtrArray& arArray, BSTEventSinkTESPickpocketFailedEvent*& arValue, BSTEventSinkTESPickpocketFailedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESPickpocketFailedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESPickpocketFailedEvent_ArrayEqualFunctor

// @f4 0x14043feb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESPickpocketFailedEvent {
struct BSTEventSinkTESPickpocketFailedEvent;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESPickpocketFailedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESPickpocketFailedEvent(BSTEventSinkTESPickpocketFailedEventPtrArray& arArray, BSTEventSinkTESPickpocketFailedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESPickpocketFailedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESPickpocketFailedEvent

// @f4 0x14043ff10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESQuestInitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestInitEvent>*, BSTEventSink<TESQuestInitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestInitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestInitEvent* a, const BSTEventSinkTESQuestInitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESQuestInitEvent_ArrayEqualFunctor(BSTEventSinkTESQuestInitEventPtrArray& arArray, BSTEventSinkTESQuestInitEvent*& arValue, BSTEventSinkTESQuestInitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESQuestInitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESQuestInitEvent_ArrayEqualFunctor

// @f4 0x14043ff70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESQuestInitEvent {
struct BSTEventSinkTESQuestInitEvent;  // BSTEventSink<TESQuestInitEvent>

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestInitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESQuestInitEvent(BSTEventSinkTESQuestInitEventPtrArray& arArray, BSTEventSinkTESQuestInitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestInitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESQuestInitEvent

// @f4 0x14043ffd0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESQuestStageEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageEvent>*, BSTEventSink<TESQuestStageEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageEvent* a, const BSTEventSinkTESQuestStageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESQuestStageEvent_ArrayEqualFunctor(BSTEventSinkTESQuestStageEventPtrArray& arArray, BSTEventSinkTESQuestStageEvent*& arValue, BSTEventSinkTESQuestStageEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESQuestStageEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESQuestStageEvent_ArrayEqualFunctor

// @f4 0x140440030  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESQuestStageEvent {
struct BSTEventSinkTESQuestStageEvent;  // BSTEventSink<TESQuestStageEvent>

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESQuestStageEvent(BSTEventSinkTESQuestStageEventPtrArray& arArray, BSTEventSinkTESQuestStageEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESQuestStageEvent

// @f4 0x140440090  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESQuestStageItemDoneEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTEventSink<TESQuestStageItemDoneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStageItemDoneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStageItemDoneEvent* a, const BSTEventSinkTESQuestStageItemDoneEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESQuestStageItemDoneEvent_ArrayEqualFunctor(BSTEventSinkTESQuestStageItemDoneEventPtrArray& arArray, BSTEventSinkTESQuestStageItemDoneEvent*& arValue, BSTEventSinkTESQuestStageItemDoneEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESQuestStageItemDoneEvent_ArrayEqualFunctor

// @f4 0x1404400f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESQuestStageItemDoneEvent {
struct BSTEventSinkTESQuestStageItemDoneEvent;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStageItemDoneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESQuestStageItemDoneEvent(BSTEventSinkTESQuestStageItemDoneEventPtrArray& arArray, BSTEventSinkTESQuestStageItemDoneEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStageItemDoneEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESQuestStageItemDoneEvent

// @f4 0x140440150  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESQuestStartStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESQuestStartStopEvent>*, BSTEventSink<TESQuestStartStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESQuestStartStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESQuestStartStopEvent* a, const BSTEventSinkTESQuestStartStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESQuestStartStopEvent_ArrayEqualFunctor(BSTEventSinkTESQuestStartStopEventPtrArray& arArray, BSTEventSinkTESQuestStartStopEvent*& arValue, BSTEventSinkTESQuestStartStopEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESQuestStartStopEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESQuestStartStopEvent_ArrayEqualFunctor

// @f4 0x1404401b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESQuestStartStopEvent {
struct BSTEventSinkTESQuestStartStopEvent;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestStartStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESQuestStartStopEvent(BSTEventSinkTESQuestStartStopEventPtrArray& arArray, BSTEventSinkTESQuestStartStopEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESQuestStartStopEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESQuestStartStopEvent

// @f4 0x140440210  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESResetEvent_ArrayEqualFunctor {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESResetEvent>*, BSTEventSink<TESResetEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESResetEventEqualFunctor {
    bool operator()(const BSTEventSinkTESResetEvent* a, const BSTEventSinkTESResetEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESResetEvent_ArrayEqualFunctor(BSTEventSinkTESResetEventPtrArray& arArray, BSTEventSinkTESResetEvent*& arValue, BSTEventSinkTESResetEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESResetEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESResetEvent_ArrayEqualFunctor

// @f4 0x140440270  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESResetEvent {
struct BSTEventSinkTESResetEvent;  // BSTEventSink<TESResetEvent>

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESResetEvent(BSTEventSinkTESResetEventPtrArray& arArray, BSTEventSinkTESResetEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResetEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESResetEvent

// @f4 0x1404402d0  bscore/bstarrayalg.h:305
struct ArrayAlloc {  // src: reasoned
    uint64_t* data;
    uint32_t capacity;
};

struct PtrArray {  // src: reasoned
    ArrayAlloc alloc;
    uint32_t count;

    bool IsInArray_TESResolveNPCTemplatesEvent_ArrayEqualFunctor(const uint64_t& item) const;  // src: reasoned
};

bool PtrArray::IsInArray_TESResolveNPCTemplatesEvent_ArrayEqualFunctor(const uint64_t& item) const {
    int32_t found = -1;
    uint32_t countVal = count;
    for (uint32_t i = 0; i < countVal && found == -1; ++i) {
        if (alloc.data[i] == item) {
            found = static_cast<int32_t>(i);
        }
    }
    return found != -1;
}

// @f4 0x140440330  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESResolveNPCTemplatesEvent {
struct BSTEventSinkTESResolveNPCTemplatesEvent;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESResolveNPCTemplatesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESResolveNPCTemplatesEvent(BSTEventSinkTESResolveNPCTemplatesEventPtrArray& arArray, BSTEventSinkTESResolveNPCTemplatesEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESResolveNPCTemplatesEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESResolveNPCTemplatesEvent

// @f4 0x140440390  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESSceneActionEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneActionEvent>*, BSTEventSink<TESSceneActionEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneActionEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneActionEvent* a, const BSTEventSinkTESSceneActionEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESSceneActionEvent_ArrayEqualFunctor(BSTEventSinkTESSceneActionEventPtrArray& arArray, BSTEventSinkTESSceneActionEvent*& arValue, BSTEventSinkTESSceneActionEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSceneActionEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESSceneActionEvent_ArrayEqualFunctor

// @f4 0x1404403f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESSceneActionEvent {
struct BSTEventSinkTESSceneActionEvent;  // BSTEventSink<TESSceneActionEvent>

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneActionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESSceneActionEvent(BSTEventSinkTESSceneActionEventPtrArray& arArray, BSTEventSinkTESSceneActionEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneActionEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESSceneActionEvent

// @f4 0x140440450  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESSceneEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSceneEvent>*, BSTEventSink<TESSceneEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSceneEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSceneEvent* a, const BSTEventSinkTESSceneEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESSceneEvent_ArrayEqualFunctor(BSTEventSinkTESSceneEventPtrArray& arArray, BSTEventSinkTESSceneEvent*& arValue, BSTEventSinkTESSceneEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSceneEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESSceneEvent_ArrayEqualFunctor

// @f4 0x1404404b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESSceneEvent {
struct BSTEventSinkTESSceneEvent;  // BSTEventSink<TESSceneEvent>

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSceneEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESSceneEvent(BSTEventSinkTESSceneEventPtrArray& arArray, BSTEventSinkTESSceneEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSceneEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESSceneEvent

// @f4 0x140440510  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESScenePhaseEvent_ArrayEqualFunctor {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESScenePhaseEvent>*, BSTEventSink<TESScenePhaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESScenePhaseEventEqualFunctor {
    bool operator()(const BSTEventSinkTESScenePhaseEvent* a, const BSTEventSinkTESScenePhaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESScenePhaseEvent_ArrayEqualFunctor(BSTEventSinkTESScenePhaseEventPtrArray& arArray, BSTEventSinkTESScenePhaseEvent*& arValue, BSTEventSinkTESScenePhaseEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESScenePhaseEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESScenePhaseEvent_ArrayEqualFunctor

// @f4 0x140440570  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESScenePhaseEvent {
struct BSTEventSinkTESScenePhaseEvent;  // BSTEventSink<TESScenePhaseEvent>

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESScenePhaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESScenePhaseEvent(BSTEventSinkTESScenePhaseEventPtrArray& arArray, BSTEventSinkTESScenePhaseEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESScenePhaseEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESScenePhaseEvent

// @f4 0x1404405d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESSellEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSellEvent>*, BSTEventSink<TESSellEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSellEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSellEvent* a, const BSTEventSinkTESSellEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESSellEvent_ArrayEqualFunctor(BSTEventSinkTESSellEventPtrArray& arArray, BSTEventSinkTESSellEvent*& arValue, BSTEventSinkTESSellEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSellEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESSellEvent_ArrayEqualFunctor

// @f4 0x140440630  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESSellEvent {
struct BSTEventSinkTESSellEvent;  // BSTEventSink<TESSellEvent>

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESSellEvent(BSTEventSinkTESSellEventPtrArray& arArray, BSTEventSinkTESSellEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSellEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESSellEvent

// @f4 0x140440690  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESSleepStartEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStartEvent>*, BSTEventSink<TESSleepStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStartEvent* a, const BSTEventSinkTESSleepStartEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESSleepStartEvent_ArrayEqualFunctor(BSTEventSinkTESSleepStartEventPtrArray& arArray, BSTEventSinkTESSleepStartEvent*& arValue, BSTEventSinkTESSleepStartEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSleepStartEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESSleepStartEvent_ArrayEqualFunctor

// @f4 0x1404406f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESSleepStartEvent {
struct BSTEventSinkTESSleepStartEvent;  // BSTEventSink<TESSleepStartEvent>

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESSleepStartEvent(BSTEventSinkTESSleepStartEventPtrArray& arArray, BSTEventSinkTESSleepStartEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStartEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESSleepStartEvent

// @f4 0x140440750  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESSleepStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSleepStopEvent>*, BSTEventSink<TESSleepStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSleepStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSleepStopEvent* a, const BSTEventSinkTESSleepStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESSleepStopEvent_ArrayEqualFunctor(BSTEventSinkTESSleepStopEventPtrArray& arArray, BSTEventSinkTESSleepStopEvent*& arValue, BSTEventSinkTESSleepStopEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSleepStopEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESSleepStopEvent_ArrayEqualFunctor

// @f4 0x1404407b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESSleepStopEvent {
struct BSTEventSinkTESSleepStopEvent;  // BSTEventSink<TESSleepStopEvent>

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSleepStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESSleepStopEvent(BSTEventSinkTESSleepStopEventPtrArray& arArray, BSTEventSinkTESSleepStopEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSleepStopEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESSleepStopEvent

// @f4 0x140440810  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESSpellCastEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSpellCastEvent>*, BSTEventSink<TESSpellCastEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSpellCastEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSpellCastEvent* a, const BSTEventSinkTESSpellCastEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESSpellCastEvent_ArrayEqualFunctor(BSTEventSinkTESSpellCastEventPtrArray& arArray, BSTEventSinkTESSpellCastEvent*& arValue, BSTEventSinkTESSpellCastEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSpellCastEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESSpellCastEvent_ArrayEqualFunctor

// @f4 0x140440870  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESSpellCastEvent {
struct BSTEventSinkTESSpellCastEvent;  // BSTEventSink<TESSpellCastEvent>

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSpellCastEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESSpellCastEvent(BSTEventSinkTESSpellCastEventPtrArray& arArray, BSTEventSinkTESSpellCastEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSpellCastEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESSpellCastEvent

// @f4 0x1404408d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESSwitchRaceCompleteEvent_ArrayEqualFunctor {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTEventSink<TESSwitchRaceCompleteEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor {
    bool operator()(const BSTEventSinkTESSwitchRaceCompleteEvent* a, const BSTEventSinkTESSwitchRaceCompleteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESSwitchRaceCompleteEvent_ArrayEqualFunctor(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& arArray, BSTEventSinkTESSwitchRaceCompleteEvent*& arValue, BSTEventSinkTESSwitchRaceCompleteEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESSwitchRaceCompleteEvent_ArrayEqualFunctor

// @f4 0x140440930  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESSwitchRaceCompleteEvent {
struct BSTEventSinkTESSwitchRaceCompleteEvent;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESSwitchRaceCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESSwitchRaceCompleteEvent(BSTEventSinkTESSwitchRaceCompleteEventPtrArray& arArray, BSTEventSinkTESSwitchRaceCompleteEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESSwitchRaceCompleteEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESSwitchRaceCompleteEvent

// @f4 0x140440990  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESTopicInfoEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTopicInfoEvent>*, BSTEventSink<TESTopicInfoEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTopicInfoEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTopicInfoEvent* a, const BSTEventSinkTESTopicInfoEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESTopicInfoEvent_ArrayEqualFunctor(BSTEventSinkTESTopicInfoEventPtrArray& arArray, BSTEventSinkTESTopicInfoEvent*& arValue, BSTEventSinkTESTopicInfoEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTopicInfoEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESTopicInfoEvent_ArrayEqualFunctor

// @f4 0x1404409f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESTopicInfoEvent {
struct BSTEventSinkTESTopicInfoEvent;  // BSTEventSink<TESTopicInfoEvent>

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTopicInfoEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESTopicInfoEvent(BSTEventSinkTESTopicInfoEventPtrArray& arArray, BSTEventSinkTESTopicInfoEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTopicInfoEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESTopicInfoEvent

// @f4 0x140440a50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESTrackedStatsEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrackedStatsEvent>*, BSTEventSink<TESTrackedStatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrackedStatsEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrackedStatsEvent* a, const BSTEventSinkTESTrackedStatsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESTrackedStatsEvent_ArrayEqualFunctor(BSTEventSinkTESTrackedStatsEventPtrArray& arArray, BSTEventSinkTESTrackedStatsEvent*& arValue, BSTEventSinkTESTrackedStatsEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTrackedStatsEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESTrackedStatsEvent_ArrayEqualFunctor

// @f4 0x140440ab0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESTrackedStatsEvent {
struct BSTEventSinkTESTrackedStatsEvent;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrackedStatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESTrackedStatsEvent(BSTEventSinkTESTrackedStatsEventPtrArray& arArray, BSTEventSinkTESTrackedStatsEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrackedStatsEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESTrackedStatsEvent

// @f4 0x140440b10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESTrapHitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTrapHitEvent>*, BSTEventSink<TESTrapHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTrapHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTrapHitEvent* a, const BSTEventSinkTESTrapHitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESTrapHitEvent_ArrayEqualFunctor(BSTEventSinkTESTrapHitEventPtrArray& arArray, BSTEventSinkTESTrapHitEvent*& arValue, BSTEventSinkTESTrapHitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTrapHitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESTrapHitEvent_ArrayEqualFunctor

// @f4 0x140440b70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESTrapHitEvent {
struct BSTEventSinkTESTrapHitEvent;  // BSTEventSink<TESTrapHitEvent>

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTrapHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESTrapHitEvent(BSTEventSinkTESTrapHitEventPtrArray& arArray, BSTEventSinkTESTrapHitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTrapHitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESTrapHitEvent

// @f4 0x140440bd0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESTriggerEnterEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEnterEvent>*, BSTEventSink<TESTriggerEnterEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEnterEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEnterEvent* a, const BSTEventSinkTESTriggerEnterEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESTriggerEnterEvent_ArrayEqualFunctor(BSTEventSinkTESTriggerEnterEventPtrArray& arArray, BSTEventSinkTESTriggerEnterEvent*& arValue, BSTEventSinkTESTriggerEnterEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTriggerEnterEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESTriggerEnterEvent_ArrayEqualFunctor

// @f4 0x140440c30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESTriggerEnterEvent {
struct BSTEventSinkTESTriggerEnterEvent;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEnterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESTriggerEnterEvent(BSTEventSinkTESTriggerEnterEventPtrArray& arArray, BSTEventSinkTESTriggerEnterEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEnterEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESTriggerEnterEvent

// @f4 0x140440c90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESTriggerEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerEvent>*, BSTEventSink<TESTriggerEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerEvent* a, const BSTEventSinkTESTriggerEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESTriggerEvent_ArrayEqualFunctor(BSTEventSinkTESTriggerEventPtrArray& arArray, BSTEventSinkTESTriggerEvent*& arValue, BSTEventSinkTESTriggerEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTriggerEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESTriggerEvent_ArrayEqualFunctor

// @f4 0x140440cf0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESTriggerEvent {
struct BSTEventSinkTESTriggerEvent;  // BSTEventSink<TESTriggerEvent>

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESTriggerEvent(BSTEventSinkTESTriggerEventPtrArray& arArray, BSTEventSinkTESTriggerEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESTriggerEvent

// @f4 0x140440d50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESTriggerLeaveEvent_ArrayEqualFunctor {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESTriggerLeaveEvent>*, BSTEventSink<TESTriggerLeaveEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESTriggerLeaveEventEqualFunctor {
    bool operator()(const BSTEventSinkTESTriggerLeaveEvent* a, const BSTEventSinkTESTriggerLeaveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESTriggerLeaveEvent_ArrayEqualFunctor(BSTEventSinkTESTriggerLeaveEventPtrArray& arArray, BSTEventSinkTESTriggerLeaveEvent*& arValue, BSTEventSinkTESTriggerLeaveEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESTriggerLeaveEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESTriggerLeaveEvent_ArrayEqualFunctor

// @f4 0x140440db0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESTriggerLeaveEvent {
struct BSTEventSinkTESTriggerLeaveEvent;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESTriggerLeaveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESTriggerLeaveEvent(BSTEventSinkTESTriggerLeaveEventPtrArray& arArray, BSTEventSinkTESTriggerLeaveEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESTriggerLeaveEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESTriggerLeaveEvent

// @f4 0x140440e10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESUniqueIDChangeEvent_ArrayEqualFunctor {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESUniqueIDChangeEvent>*, BSTEventSink<TESUniqueIDChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESUniqueIDChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkTESUniqueIDChangeEvent* a, const BSTEventSinkTESUniqueIDChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESUniqueIDChangeEvent_ArrayEqualFunctor(BSTEventSinkTESUniqueIDChangeEventPtrArray& arArray, BSTEventSinkTESUniqueIDChangeEvent*& arValue, BSTEventSinkTESUniqueIDChangeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESUniqueIDChangeEvent_ArrayEqualFunctor

// @f4 0x140440e70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESUniqueIDChangeEvent {
struct BSTEventSinkTESUniqueIDChangeEvent;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESUniqueIDChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESUniqueIDChangeEvent(BSTEventSinkTESUniqueIDChangeEventPtrArray& arArray, BSTEventSinkTESUniqueIDChangeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESUniqueIDChangeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESUniqueIDChangeEvent

// @f4 0x140440ed0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESWaitStartEvent_ArrayEqualFunctor {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStartEvent>*, BSTEventSink<TESWaitStartEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStartEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStartEvent* a, const BSTEventSinkTESWaitStartEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESWaitStartEvent_ArrayEqualFunctor(BSTEventSinkTESWaitStartEventPtrArray& arArray, BSTEventSinkTESWaitStartEvent*& arValue, BSTEventSinkTESWaitStartEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESWaitStartEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESWaitStartEvent_ArrayEqualFunctor

// @f4 0x140440f30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESWaitStartEvent {
struct BSTEventSinkTESWaitStartEvent;  // BSTEventSink<TESWaitStartEvent>

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStartEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESWaitStartEvent(BSTEventSinkTESWaitStartEventPtrArray& arArray, BSTEventSinkTESWaitStartEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStartEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESWaitStartEvent

// @f4 0x140440f90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESWaitStopEvent_ArrayEqualFunctor {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESWaitStopEvent>*, BSTEventSink<TESWaitStopEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESWaitStopEventEqualFunctor {
    bool operator()(const BSTEventSinkTESWaitStopEvent* a, const BSTEventSinkTESWaitStopEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESWaitStopEvent_ArrayEqualFunctor(BSTEventSinkTESWaitStopEventPtrArray& arArray, BSTEventSinkTESWaitStopEvent*& arValue, BSTEventSinkTESWaitStopEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESWaitStopEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESWaitStopEvent_ArrayEqualFunctor

// @f4 0x140440ff0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESWaitStopEvent {
struct BSTEventSinkTESWaitStopEvent;  // BSTEventSink<TESWaitStopEvent>

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESWaitStopEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESWaitStopEvent(BSTEventSinkTESWaitStopEventPtrArray& arArray, BSTEventSinkTESWaitStopEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESWaitStopEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESWaitStopEvent

// @f4 0x140441050  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TerminalMenuItemRunEvent_ArrayEqualFunctor {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TerminalMenuItemRunEvent>*, BSTEventSink<TerminalMenuItemRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTerminalMenuItemRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTerminalMenuItemRunEvent* a, const BSTEventSinkTerminalMenuItemRunEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TerminalMenuItemRunEvent_ArrayEqualFunctor(BSTEventSinkTerminalMenuItemRunEventPtrArray& arArray, BSTEventSinkTerminalMenuItemRunEvent*& arValue, BSTEventSinkTerminalMenuItemRunEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TerminalMenuItemRunEvent_ArrayEqualFunctor

// @f4 0x1404410b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TerminalMenuItemRunEvent {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TerminalMenuItemRunEvent(BSTEventSinkTerminalMenuItemRunEventPtrArray& arArray, BSTEventSinkTerminalMenuItemRunEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TerminalMenuItemRunEvent

// @f4 0x140441110  bscore/bstarrayalg.h:305
namespace ns_IsInArray_WorkshopNPCTransferEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WorkshopNPCTransferEvent>*, BSTEventSink<WorkshopNPCTransferEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshopNPCTransferEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshopNPCTransferEvent* a, const BSTEventSinkWorkshopNPCTransferEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_WorkshopNPCTransferEvent_ArrayEqualFunctor(BSTEventSinkWorkshopNPCTransferEventPtrArray& arArray, BSTEventSinkWorkshopNPCTransferEvent*& arValue, BSTEventSinkWorkshopNPCTransferEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_WorkshopNPCTransferEvent_ArrayEqualFunctor

// @f4 0x140441170  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_WorkshopNPCTransferEvent {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_WorkshopNPCTransferEvent(BSTEventSinkWorkshopNPCTransferEventPtrArray& arArray, BSTEventSinkWorkshopNPCTransferEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_WorkshopNPCTransferEvent

// @f4 0x1404411d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESHitEvent_ArrayEqualFunctor {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESHitEvent>*, BSTEventSink<TESHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESHitEvent* a, const BSTEventSinkTESHitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESHitEvent_ArrayEqualFunctor(BSTEventSinkTESHitEventPtrArray& arArray, BSTEventSinkTESHitEvent*& arValue, BSTEventSinkTESHitEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESHitEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESHitEvent_ArrayEqualFunctor

// @f4 0x140441230  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESHitEvent {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESHitEvent(BSTEventSinkTESHitEventPtrArray& arArray, BSTEventSinkTESHitEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHitEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESHitEvent

// @f4 0x140441290  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSEventProcessedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSEventProcessedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSEventProcessedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSEventProcessedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSEventProcessedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSEventProcessedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSEventProcessedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSEventProcessedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSEventProcessedEvent);
    }
    return &anonymous_namespace_QSource_BGSEventProcessedEvent_eventSource;
}
}   // namespace ns_QSource_BGSEventProcessedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441330  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSLocationLoadedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSLocationLoadedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSLocationLoadedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSLocationLoadedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSLocationLoadedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSLocationLoadedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSLocationLoadedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSLocationLoadedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSLocationLoadedEvent);
    }
    return &anonymous_namespace_QSource_BGSLocationLoadedEvent_eventSource;
}
}   // namespace ns_QSource_BGSLocationLoadedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404413d0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerCompanionDismiss {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerCompanionDismiss_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_BGSOnPlayerCompanionDismiss;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerCompanionDismiss();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerCompanionDismiss()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_BGSOnPlayerCompanionDismiss & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_BGSOnPlayerCompanionDismiss |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerCompanionDismiss_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerCompanionDismiss);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerCompanionDismiss_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerCompanionDismiss
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441470  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerCreateRobotEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerCreateRobotEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_BGSOnPlayerCreateRobotEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerCreateRobotEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerCreateRobotEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_BGSOnPlayerCreateRobotEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_BGSOnPlayerCreateRobotEvent |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerCreateRobotEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerCreateRobotEvent);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerCreateRobotEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerCreateRobotEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441510  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerEnterVertibirdEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerEnterVertibirdEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_BGSOnPlayerEnterVertibirdEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerEnterVertibirdEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerEnterVertibirdEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_BGSOnPlayerEnterVertibirdEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_BGSOnPlayerEnterVertibirdEvent |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerEnterVertibirdEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerEnterVertibirdEvent);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerEnterVertibirdEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerEnterVertibirdEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404415b0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerFallLongDistances {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerFallLongDistances_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_BGSOnPlayerFallLongDistances;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerFallLongDistances();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerFallLongDistances()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_BGSOnPlayerFallLongDistances & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_BGSOnPlayerFallLongDistances |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerFallLongDistances_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerFallLongDistances);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerFallLongDistances_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerFallLongDistances
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441650  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerFireWeaponEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerFireWeaponEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_BGSOnPlayerFireWeaponEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerFireWeaponEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerFireWeaponEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_BGSOnPlayerFireWeaponEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_BGSOnPlayerFireWeaponEvent |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerFireWeaponEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerFireWeaponEvent);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerFireWeaponEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerFireWeaponEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404416f0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerHealTeammateEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerHealTeammateEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_BGSOnPlayerHealTeammateEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerHealTeammateEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerHealTeammateEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_BGSOnPlayerHealTeammateEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_BGSOnPlayerHealTeammateEvent |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerHealTeammateEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerHealTeammateEvent);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerHealTeammateEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerHealTeammateEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441790  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerModArmorWeaponEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerModArmorWeaponEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_BGSOnPlayerModArmorWeaponEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerModArmorWeaponEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerModArmorWeaponEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_BGSOnPlayerModArmorWeaponEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_BGSOnPlayerModArmorWeaponEvent |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerModArmorWeaponEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerModArmorWeaponEvent);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerModArmorWeaponEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerModArmorWeaponEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441830  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerModRobotEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerModRobotEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerModRobotEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerModRobotEvent);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerModRobotEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerModRobotEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404418d0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerSwimmingEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerSwimmingEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerSwimmingEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerSwimmingEvent);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerSwimmingEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerSwimmingEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441970  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnPlayerUseWorkBenchEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnPlayerUseWorkBenchEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_BGSOnPlayerUseWorkBenchEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerUseWorkBenchEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnPlayerUseWorkBenchEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_BGSOnPlayerUseWorkBenchEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_BGSOnPlayerUseWorkBenchEvent |= initialized;
        anonymous_namespace_QSource_BGSOnPlayerUseWorkBenchEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnPlayerUseWorkBenchEvent);
    }
    return &anonymous_namespace_QSource_BGSOnPlayerUseWorkBenchEvent_eventSource;
}
}   // namespace ns_QSource_BGSOnPlayerUseWorkBenchEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441a10  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSOnSpeechChallengeAvailable {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSOnSpeechChallengeAvailable_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_BGSOnSpeechChallengeAvailable;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSOnSpeechChallengeAvailable();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSOnSpeechChallengeAvailable()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_BGSOnSpeechChallengeAvailable & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_BGSOnSpeechChallengeAvailable |= initialized;
        anonymous_namespace_QSource_BGSOnSpeechChallengeAvailable_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSOnSpeechChallengeAvailable);
    }
    return &anonymous_namespace_QSource_BGSOnSpeechChallengeAvailable_eventSource;
}
}   // namespace ns_QSource_BGSOnSpeechChallengeAvailable
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441ab0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_BGSRadiationDamageEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_BGSRadiationDamageEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_BGSRadiationDamageEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_BGSRadiationDamageEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_BGSRadiationDamageEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_BGSRadiationDamageEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_BGSRadiationDamageEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_BGSRadiationDamageEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_BGSRadiationDamageEvent);
    }
    return &anonymous_namespace_QSource_BGSRadiationDamageEvent_eventSource;
}
}   // namespace ns_QSource_BGSRadiationDamageEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441b50  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_HolotapeChatterEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_HolotapeChatterEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_HolotapeChatterEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_HolotapeChatterEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_HolotapeChatterEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_HolotapeChatterEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_HolotapeChatterEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_HolotapeChatterEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_HolotapeChatterEvent);
    }
    return &anonymous_namespace_QSource_HolotapeChatterEvent_eventSource;
}
}   // namespace ns_QSource_HolotapeChatterEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441bf0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_HolotapePlayEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_HolotapePlayEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_HolotapePlayEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_HolotapePlayEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_HolotapePlayEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_HolotapePlayEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_HolotapePlayEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_HolotapePlayEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_HolotapePlayEvent);
    }
    return &anonymous_namespace_QSource_HolotapePlayEvent_eventSource;
}
}   // namespace ns_QSource_HolotapePlayEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441c90  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESActivateEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESActivateEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESActivateEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESActivateEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESActivateEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESActivateEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESActivateEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESActivateEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESActivateEvent);
    }
    return &anonymous_namespace_QSource_TESActivateEvent_eventSource;
}
}   // namespace ns_QSource_TESActivateEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441d30  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESActiveEffectApplyRemoveEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESActiveEffectApplyRemoveEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESActiveEffectApplyRemoveEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESActiveEffectApplyRemoveEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESActiveEffectApplyRemoveEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESActiveEffectApplyRemoveEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESActiveEffectApplyRemoveEvent |= initialized;
        anonymous_namespace_QSource_TESActiveEffectApplyRemoveEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESActiveEffectApplyRemoveEvent);
    }
    return &anonymous_namespace_QSource_TESActiveEffectApplyRemoveEvent_eventSource;
}
}   // namespace ns_QSource_TESActiveEffectApplyRemoveEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441dd0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESActorLocationChangeEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESActorLocationChangeEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESActorLocationChangeEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESActorLocationChangeEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESActorLocationChangeEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESActorLocationChangeEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESActorLocationChangeEvent |= initialized;
        anonymous_namespace_QSource_TESActorLocationChangeEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESActorLocationChangeEvent);
    }
    return &anonymous_namespace_QSource_TESActorLocationChangeEvent_eventSource;
}
}   // namespace ns_QSource_TESActorLocationChangeEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441e70  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESBookReadEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESBookReadEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESBookReadEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESBookReadEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESBookReadEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESBookReadEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESBookReadEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESBookReadEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESBookReadEvent);
    }
    return &anonymous_namespace_QSource_TESBookReadEvent_eventSource;
}
}   // namespace ns_QSource_TESBookReadEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441f10  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCellAttachDetachEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCellAttachDetachEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCellAttachDetachEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESCellAttachDetachEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCellAttachDetachEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCellAttachDetachEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCellAttachDetachEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCellAttachDetachEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESCellAttachDetachEvent);
    }
    return &anonymous_namespace_QSource_TESCellAttachDetachEvent_eventSource;
}
}   // namespace ns_QSource_TESCellAttachDetachEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441fb0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCellFullyLoadedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCellFullyLoadedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCellFullyLoadedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESCellFullyLoadedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCellFullyLoadedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCellFullyLoadedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCellFullyLoadedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCellFullyLoadedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESCellFullyLoadedEvent);
    }
    return &anonymous_namespace_QSource_TESCellFullyLoadedEvent_eventSource;
}
}   // namespace ns_QSource_TESCellFullyLoadedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442050  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCellReadyToApplyDecalsEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCellReadyToApplyDecalsEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESCellReadyToApplyDecalsEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESCellReadyToApplyDecalsEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCellReadyToApplyDecalsEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESCellReadyToApplyDecalsEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESCellReadyToApplyDecalsEvent |= initialized;
        anonymous_namespace_QSource_TESCellReadyToApplyDecalsEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESCellReadyToApplyDecalsEvent);
    }
    return &anonymous_namespace_QSource_TESCellReadyToApplyDecalsEvent_eventSource;
}
}   // namespace ns_QSource_TESCellReadyToApplyDecalsEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404420f0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCombatEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCombatEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCombatEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESCombatEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCombatEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCombatEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCombatEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCombatEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESCombatEvent);
    }
    return &anonymous_namespace_QSource_TESCombatEvent_eventSource;
}
}   // namespace ns_QSource_TESCombatEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442190  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCommandModeCompleteCommandEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESCommandModeCompleteCommandEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESCommandModeCompleteCommandEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCommandModeCompleteCommandEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESCommandModeCompleteCommandEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESCommandModeCompleteCommandEvent |= initialized;
        anonymous_namespace_QSource_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESCommandModeCompleteCommandEvent);
    }
    return &anonymous_namespace_QSource_eventSource;
}
}   // namespace ns_QSource_TESCommandModeCompleteCommandEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442230  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCommandModeEnterEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCommandModeEnterEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCommandModeEnterEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESCommandModeEnterEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCommandModeEnterEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCommandModeEnterEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCommandModeEnterEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCommandModeEnterEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESCommandModeEnterEvent);
    }
    return &anonymous_namespace_QSource_TESCommandModeEnterEvent_eventSource;
}
}   // namespace ns_QSource_TESCommandModeEnterEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404422d0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCommandModeExitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCommandModeExitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESCommandModeExitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESCommandModeExitEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCommandModeExitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESCommandModeExitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESCommandModeExitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESCommandModeExitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESCommandModeExitEvent);
    }
    return &anonymous_namespace_QSource_TESCommandModeExitEvent_eventSource;
}
}   // namespace ns_QSource_TESCommandModeExitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442370  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESCommandModeGiveCommandEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESCommandModeGiveCommandEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESCommandModeGiveCommandEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESCommandModeGiveCommandEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESCommandModeGiveCommandEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESCommandModeGiveCommandEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESCommandModeGiveCommandEvent |= initialized;
        anonymous_namespace_QSource_TESCommandModeGiveCommandEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESCommandModeGiveCommandEvent);
    }
    return &anonymous_namespace_QSource_TESCommandModeGiveCommandEvent_eventSource;
}
}   // namespace ns_QSource_TESCommandModeGiveCommandEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442410  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESConsciousnessEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESConsciousnessEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESConsciousnessEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESConsciousnessEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESConsciousnessEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESConsciousnessEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESConsciousnessEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESConsciousnessEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESConsciousnessEvent);
    }
    return &anonymous_namespace_QSource_TESConsciousnessEvent_eventSource;
}
}   // namespace ns_QSource_TESConsciousnessEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404424b0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESContainerChangedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESContainerChangedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESContainerChangedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESContainerChangedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESContainerChangedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESContainerChangedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESContainerChangedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESContainerChangedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESContainerChangedEvent);
    }
    return &anonymous_namespace_QSource_TESContainerChangedEvent_eventSource;
}
}   // namespace ns_QSource_TESContainerChangedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442550  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESDeathEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESDeathEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESDeathEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESDeathEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESDeathEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESDeathEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESDeathEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESDeathEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESDeathEvent);
    }
    return &anonymous_namespace_QSource_TESDeathEvent_eventSource;
}
}   // namespace ns_QSource_TESDeathEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404425f0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESDeferredKillEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESDeferredKillEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESDeferredKillEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESDeferredKillEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESDeferredKillEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESDeferredKillEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESDeferredKillEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESDeferredKillEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESDeferredKillEvent);
    }
    return &anonymous_namespace_QSource_TESDeferredKillEvent_eventSource;
}
}   // namespace ns_QSource_TESDeferredKillEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442690  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESDestructionStageChangedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESDestructionStageChangedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESDestructionStageChangedEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESDestructionStageChangedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESDestructionStageChangedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESDestructionStageChangedEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESDestructionStageChangedEvent |= initialized;
        anonymous_namespace_QSource_TESDestructionStageChangedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESDestructionStageChangedEvent);
    }
    return &anonymous_namespace_QSource_TESDestructionStageChangedEvent_eventSource;
}
}   // namespace ns_QSource_TESDestructionStageChangedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442730  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEnterBleedoutEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEnterBleedoutEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEnterBleedoutEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESEnterBleedoutEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEnterBleedoutEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEnterBleedoutEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEnterBleedoutEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEnterBleedoutEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESEnterBleedoutEvent);
    }
    return &anonymous_namespace_QSource_TESEnterBleedoutEvent_eventSource;
}
}   // namespace ns_QSource_TESEnterBleedoutEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404427d0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEnterSneakingEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEnterSneakingEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEnterSneakingEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESEnterSneakingEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEnterSneakingEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEnterSneakingEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEnterSneakingEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEnterSneakingEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESEnterSneakingEvent);
    }
    return &anonymous_namespace_QSource_TESEnterSneakingEvent_eventSource;
}
}   // namespace ns_QSource_TESEnterSneakingEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442870  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEquipEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEquipEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEquipEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESEquipEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEquipEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEquipEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEquipEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEquipEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESEquipEvent);
    }
    return &anonymous_namespace_QSource_TESEquipEvent_eventSource;
}
}   // namespace ns_QSource_TESEquipEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442910  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEscortWaitStartEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEscortWaitStartEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEscortWaitStartEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESEscortWaitStartEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEscortWaitStartEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEscortWaitStartEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEscortWaitStartEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEscortWaitStartEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESEscortWaitStartEvent);
    }
    return &anonymous_namespace_QSource_TESEscortWaitStartEvent_eventSource;
}
}   // namespace ns_QSource_TESEscortWaitStartEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404429b0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESEscortWaitStopEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESEscortWaitStopEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESEscortWaitStopEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESEscortWaitStopEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESEscortWaitStopEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESEscortWaitStopEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESEscortWaitStopEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESEscortWaitStopEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESEscortWaitStopEvent);
    }
    return &anonymous_namespace_QSource_TESEscortWaitStopEvent_eventSource;
}
}   // namespace ns_QSource_TESEscortWaitStopEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442a50  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESExitFurnitureEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESExitFurnitureEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESExitFurnitureEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESExitFurnitureEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESExitFurnitureEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESExitFurnitureEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESExitFurnitureEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESExitFurnitureEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESExitFurnitureEvent);
    }
    return &anonymous_namespace_QSource_TESExitFurnitureEvent_eventSource;
}
}   // namespace ns_QSource_TESExitFurnitureEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442af0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESFormDeleteEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESFormDeleteEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESFormDeleteEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESFormDeleteEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESFormDeleteEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESFormDeleteEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESFormDeleteEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESFormDeleteEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESFormDeleteEvent);
    }
    return &anonymous_namespace_QSource_TESFormDeleteEvent_eventSource;
}
}   // namespace ns_QSource_TESFormDeleteEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442b90  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESFormIDRemapEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESFormIDRemapEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESFormIDRemapEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESFormIDRemapEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESFormIDRemapEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESFormIDRemapEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESFormIDRemapEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESFormIDRemapEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESFormIDRemapEvent);
    }
    return &anonymous_namespace_QSource_TESFormIDRemapEvent_eventSource;
}
}   // namespace ns_QSource_TESFormIDRemapEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442c30  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESFurnitureEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESFurnitureEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESFurnitureEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESFurnitureEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESFurnitureEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESFurnitureEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESFurnitureEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESFurnitureEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESFurnitureEvent);
    }
    return &anonymous_namespace_QSource_TESFurnitureEvent_eventSource;
}
}   // namespace ns_QSource_TESFurnitureEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442cd0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESGrabReleaseEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESGrabReleaseEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESGrabReleaseEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESGrabReleaseEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESGrabReleaseEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESGrabReleaseEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESGrabReleaseEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESGrabReleaseEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESGrabReleaseEvent);
    }
    return &anonymous_namespace_QSource_TESGrabReleaseEvent_eventSource;
}
}   // namespace ns_QSource_TESGrabReleaseEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442d70  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESInitScriptEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESInitScriptEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESInitScriptEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESInitScriptEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESInitScriptEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESInitScriptEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESInitScriptEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESInitScriptEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESInitScriptEvent);
    }
    return &anonymous_namespace_QSource_TESInitScriptEvent_eventSource;
}
}   // namespace ns_QSource_TESInitScriptEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442e10  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESLimbCrippleEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESLimbCrippleEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESLimbCrippleEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESLimbCrippleEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESLimbCrippleEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESLimbCrippleEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESLimbCrippleEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESLimbCrippleEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESLimbCrippleEvent);
    }
    return &anonymous_namespace_QSource_TESLimbCrippleEvent_eventSource;
}
}   // namespace ns_QSource_TESLimbCrippleEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442eb0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESLoadGameEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESLoadGameEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESLoadGameEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESLoadGameEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESLoadGameEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESLoadGameEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESLoadGameEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESLoadGameEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESLoadGameEvent);
    }
    return &anonymous_namespace_QSource_TESLoadGameEvent_eventSource;
}
}   // namespace ns_QSource_TESLoadGameEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442f50  shared/tesforms/world/TESObjectREFR_Events.cpp:162
namespace ns_QSource_TESLocationClearedEvent {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t anonymous_namespace_QSource_TESLocationClearedEvent_local_static_guard;
extern LocalBSTEventSource anonymous_namespace_QSource_TESLocationClearedEvent_eventSource;
void atexit_anonymous_namespace_QSource_eventSource_TESLocationClearedEvent();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(anonymous_namespace_QSource_TESLocationClearedEvent_local_static_guard & 1)) {
        anonymous_namespace_QSource_TESLocationClearedEvent_local_static_guard |= 1;
        anonymous_namespace_QSource_TESLocationClearedEvent_eventSource.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_anonymous_namespace_QSource_eventSource_TESLocationClearedEvent);
    }
    return &anonymous_namespace_QSource_TESLocationClearedEvent_eventSource;
}
}   // namespace ns_QSource_TESLocationClearedEvent

// @f4 0x140442ff0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESLockChangedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESLockChangedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESLockChangedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESLockChangedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESLockChangedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESLockChangedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESLockChangedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESLockChangedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESLockChangedEvent);
    }
    return &anonymous_namespace_QSource_TESLockChangedEvent_eventSource;
}
}   // namespace ns_QSource_TESLockChangedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443090  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESMagicEffectApplyEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESMagicEffectApplyEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESMagicEffectApplyEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESMagicEffectApplyEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESMagicEffectApplyEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESMagicEffectApplyEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESMagicEffectApplyEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESMagicEffectApplyEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESMagicEffectApplyEvent);
    }
    return &anonymous_namespace_QSource_TESMagicEffectApplyEvent_eventSource;
}
}   // namespace ns_QSource_TESMagicEffectApplyEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443130  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESMagicWardHitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESMagicWardHitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESMagicWardHitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESMagicWardHitEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESMagicWardHitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESMagicWardHitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESMagicWardHitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESMagicWardHitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESMagicWardHitEvent);
    }
    return &anonymous_namespace_QSource_TESMagicWardHitEvent_eventSource;
}
}   // namespace ns_QSource_TESMagicWardHitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404431d0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESObjectLoadedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESObjectLoadedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESObjectLoadedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectLoadedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESObjectLoadedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESObjectLoadedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESObjectLoadedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESObjectLoadedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectLoadedEvent);
    }
    return &anonymous_namespace_QSource_TESObjectLoadedEvent_eventSource;
}
}   // namespace ns_QSource_TESObjectLoadedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443270  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESObjectREFRTranslationEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESObjectREFRTranslationEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESObjectREFRTranslationEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESObjectREFRTranslationEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESObjectREFRTranslationEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESObjectREFRTranslationEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESObjectREFRTranslationEvent |= initialized;
        anonymous_namespace_QSource_TESObjectREFRTranslationEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESObjectREFRTranslationEvent);
    }
    return &anonymous_namespace_QSource_TESObjectREFRTranslationEvent_eventSource;
}
}   // namespace ns_QSource_TESObjectREFRTranslationEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443310  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESOnPCDialogueTargetEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESOnPCDialogueTargetEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESOnPCDialogueTargetEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESOnPCDialogueTargetEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESOnPCDialogueTargetEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESOnPCDialogueTargetEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESOnPCDialogueTargetEvent |= initialized;
        anonymous_namespace_QSource_TESOnPCDialogueTargetEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESOnPCDialogueTargetEvent);
    }
    return &anonymous_namespace_QSource_TESOnPCDialogueTargetEvent_eventSource;
}
}   // namespace ns_QSource_TESOnPCDialogueTargetEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404433b0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESOpenCloseEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESOpenCloseEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESOpenCloseEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESOpenCloseEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESOpenCloseEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESOpenCloseEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESOpenCloseEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESOpenCloseEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESOpenCloseEvent);
    }
    return &anonymous_namespace_QSource_TESOpenCloseEvent_eventSource;
}
}   // namespace ns_QSource_TESOpenCloseEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443450  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESPackageEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESPackageEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESPackageEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESPackageEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESPackageEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESPackageEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESPackageEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESPackageEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESPackageEvent);
    }
    return &anonymous_namespace_QSource_TESPackageEvent_eventSource;
}
}   // namespace ns_QSource_TESPackageEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404434f0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESPerkEntryRunEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESPerkEntryRunEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESPerkEntryRunEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESPerkEntryRunEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESPerkEntryRunEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESPerkEntryRunEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESPerkEntryRunEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESPerkEntryRunEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESPerkEntryRunEvent);
    }
    return &anonymous_namespace_QSource_TESPerkEntryRunEvent_eventSource;
}
}   // namespace ns_QSource_TESPerkEntryRunEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443590  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESPickNewIdleEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESPickNewIdleEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESPickNewIdleEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESPickNewIdleEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESPickNewIdleEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESPickNewIdleEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESPickNewIdleEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESPickNewIdleEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESPickNewIdleEvent);
    }
    return &anonymous_namespace_QSource_TESPickNewIdleEvent_eventSource;
}
}   // namespace ns_QSource_TESPickNewIdleEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443630  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESPickpocketFailedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESPickpocketFailedEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESPickpocketFailedEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESPickpocketFailedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESPickpocketFailedEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESPickpocketFailedEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESPickpocketFailedEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESPickpocketFailedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESPickpocketFailedEvent);
    }
    return &anonymous_namespace_QSource_TESPickpocketFailedEvent_eventSource;
}
}   // namespace ns_QSource_TESPickpocketFailedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404436d0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESQuestInitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESQuestInitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESQuestInitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESQuestInitEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESQuestInitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESQuestInitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESQuestInitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESQuestInitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESQuestInitEvent);
    }
    return &anonymous_namespace_QSource_TESQuestInitEvent_eventSource;
}
}   // namespace ns_QSource_TESQuestInitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443770  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESQuestStageEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESQuestStageEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESQuestStageEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESQuestStageEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESQuestStageEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESQuestStageEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESQuestStageEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESQuestStageEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESQuestStageEvent);
    }
    return &anonymous_namespace_QSource_TESQuestStageEvent_eventSource;
}
}   // namespace ns_QSource_TESQuestStageEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443810  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESQuestStageItemDoneEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESQuestStageItemDoneEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESQuestStageItemDoneEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESQuestStageItemDoneEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESQuestStageItemDoneEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESQuestStageItemDoneEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESQuestStageItemDoneEvent |= initialized;
        anonymous_namespace_QSource_TESQuestStageItemDoneEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESQuestStageItemDoneEvent);
    }
    return &anonymous_namespace_QSource_TESQuestStageItemDoneEvent_eventSource;
}
}   // namespace ns_QSource_TESQuestStageItemDoneEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404438b0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESQuestStartStopEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESQuestStartStopEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESQuestStartStopEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESQuestStartStopEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESQuestStartStopEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESQuestStartStopEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESQuestStartStopEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESQuestStartStopEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESQuestStartStopEvent);
    }
    return &anonymous_namespace_QSource_TESQuestStartStopEvent_eventSource;
}
}   // namespace ns_QSource_TESQuestStartStopEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443950  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESResetEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESResetEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESResetEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESResetEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESResetEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESResetEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESResetEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESResetEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESResetEvent);
    }
    return &anonymous_namespace_QSource_TESResetEvent_eventSource;
}
}   // namespace ns_QSource_TESResetEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404439f0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESResolveNPCTemplatesEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESResolveNPCTemplatesEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESResolveNPCTemplatesEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESResolveNPCTemplatesEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESResolveNPCTemplatesEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESResolveNPCTemplatesEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESResolveNPCTemplatesEvent |= initialized;
        anonymous_namespace_QSource_TESResolveNPCTemplatesEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESResolveNPCTemplatesEvent);
    }
    return &anonymous_namespace_QSource_TESResolveNPCTemplatesEvent_eventSource;
}
}   // namespace ns_QSource_TESResolveNPCTemplatesEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443a90  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSceneActionEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSceneActionEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSceneActionEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESSceneActionEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSceneActionEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSceneActionEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSceneActionEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSceneActionEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESSceneActionEvent);
    }
    return &anonymous_namespace_QSource_TESSceneActionEvent_eventSource;
}
}   // namespace ns_QSource_TESSceneActionEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443b30  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSceneEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSceneEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSceneEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESSceneEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSceneEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSceneEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSceneEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSceneEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESSceneEvent);
    }
    return &anonymous_namespace_QSource_TESSceneEvent_eventSource;
}
}   // namespace ns_QSource_TESSceneEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443bd0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESScenePhaseEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESScenePhaseEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESScenePhaseEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESScenePhaseEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESScenePhaseEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESScenePhaseEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESScenePhaseEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESScenePhaseEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESScenePhaseEvent);
    }
    return &anonymous_namespace_QSource_TESScenePhaseEvent_eventSource;
}
}   // namespace ns_QSource_TESScenePhaseEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443c70  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSellEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSellEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSellEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESSellEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSellEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSellEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSellEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSellEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESSellEvent);
    }
    return &anonymous_namespace_QSource_TESSellEvent_eventSource;
}
}   // namespace ns_QSource_TESSellEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443d10  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSleepStartEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSleepStartEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSleepStartEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESSleepStartEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSleepStartEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSleepStartEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSleepStartEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSleepStartEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESSleepStartEvent);
    }
    return &anonymous_namespace_QSource_TESSleepStartEvent_eventSource;
}
}   // namespace ns_QSource_TESSleepStartEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443db0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSleepStopEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSleepStopEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSleepStopEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESSleepStopEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSleepStopEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSleepStopEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSleepStopEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSleepStopEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESSleepStopEvent);
    }
    return &anonymous_namespace_QSource_TESSleepStopEvent_eventSource;
}
}   // namespace ns_QSource_TESSleepStopEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443e50  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSpellCastEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSpellCastEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESSpellCastEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESSpellCastEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSpellCastEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESSpellCastEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESSpellCastEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESSpellCastEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESSpellCastEvent);
    }
    return &anonymous_namespace_QSource_TESSpellCastEvent_eventSource;
}
}   // namespace ns_QSource_TESSpellCastEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443ef0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESSwitchRaceCompleteEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESSwitchRaceCompleteEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_local_static_guard_TESSwitchRaceCompleteEvent;
extern void atexit_anonymous_namespace_QSource_eventSource_TESSwitchRaceCompleteEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESSwitchRaceCompleteEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_local_static_guard_TESSwitchRaceCompleteEvent & initialized) == 0) {
        anonymous_namespace_QSource_local_static_guard_TESSwitchRaceCompleteEvent |= initialized;
        anonymous_namespace_QSource_TESSwitchRaceCompleteEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESSwitchRaceCompleteEvent);
    }
    return &anonymous_namespace_QSource_TESSwitchRaceCompleteEvent_eventSource;
}
}   // namespace ns_QSource_TESSwitchRaceCompleteEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443f90  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTopicInfoEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTopicInfoEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTopicInfoEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESTopicInfoEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTopicInfoEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTopicInfoEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTopicInfoEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTopicInfoEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESTopicInfoEvent);
    }
    return &anonymous_namespace_QSource_TESTopicInfoEvent_eventSource;
}
}   // namespace ns_QSource_TESTopicInfoEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444030  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTrackedStatsEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTrackedStatsEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTrackedStatsEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESTrackedStatsEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTrackedStatsEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTrackedStatsEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTrackedStatsEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTrackedStatsEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESTrackedStatsEvent);
    }
    return &anonymous_namespace_QSource_TESTrackedStatsEvent_eventSource;
}
}   // namespace ns_QSource_TESTrackedStatsEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404440d0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTrapHitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTrapHitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTrapHitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESTrapHitEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTrapHitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTrapHitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTrapHitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTrapHitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESTrapHitEvent);
    }
    return &anonymous_namespace_QSource_TESTrapHitEvent_eventSource;
}
}   // namespace ns_QSource_TESTrapHitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444170  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTriggerEnterEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTriggerEnterEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTriggerEnterEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESTriggerEnterEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTriggerEnterEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTriggerEnterEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTriggerEnterEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTriggerEnterEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESTriggerEnterEvent);
    }
    return &anonymous_namespace_QSource_TESTriggerEnterEvent_eventSource;
}
}   // namespace ns_QSource_TESTriggerEnterEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444210  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTriggerEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTriggerEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTriggerEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESTriggerEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTriggerEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTriggerEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTriggerEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTriggerEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESTriggerEvent);
    }
    return &anonymous_namespace_QSource_TESTriggerEvent_eventSource;
}
}   // namespace ns_QSource_TESTriggerEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404442b0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESTriggerLeaveEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESTriggerLeaveEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESTriggerLeaveEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESTriggerLeaveEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESTriggerLeaveEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESTriggerLeaveEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESTriggerLeaveEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESTriggerLeaveEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESTriggerLeaveEvent);
    }
    return &anonymous_namespace_QSource_TESTriggerLeaveEvent_eventSource;
}
}   // namespace ns_QSource_TESTriggerLeaveEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444350  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESUniqueIDChangeEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESUniqueIDChangeEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESUniqueIDChangeEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESUniqueIDChangeEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESUniqueIDChangeEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESUniqueIDChangeEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESUniqueIDChangeEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESUniqueIDChangeEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESUniqueIDChangeEvent);
    }
    return &anonymous_namespace_QSource_TESUniqueIDChangeEvent_eventSource;
}
}   // namespace ns_QSource_TESUniqueIDChangeEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404443f0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESWaitStartEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESWaitStartEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESWaitStartEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESWaitStartEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESWaitStartEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESWaitStartEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESWaitStartEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESWaitStartEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESWaitStartEvent);
    }
    return &anonymous_namespace_QSource_TESWaitStartEvent_eventSource;
}
}   // namespace ns_QSource_TESWaitStartEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444490  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESWaitStopEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESWaitStopEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESWaitStopEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESWaitStopEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESWaitStopEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESWaitStopEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESWaitStopEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESWaitStopEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESWaitStopEvent);
    }
    return &anonymous_namespace_QSource_TESWaitStopEvent_eventSource;
}
}   // namespace ns_QSource_TESWaitStopEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444530  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TerminalMenuItemRunEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TerminalMenuItemRunEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TerminalMenuItemRunEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TerminalMenuItemRunEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TerminalMenuItemRunEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TerminalMenuItemRunEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TerminalMenuItemRunEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TerminalMenuItemRunEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TerminalMenuItemRunEvent);
    }
    return &anonymous_namespace_QSource_TerminalMenuItemRunEvent_eventSource;
}
}   // namespace ns_QSource_TerminalMenuItemRunEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404445d0  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_WorkshopNPCTransferEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_WorkshopNPCTransferEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_WorkshopNPCTransferEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_WorkshopNPCTransferEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_WorkshopNPCTransferEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_WorkshopNPCTransferEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_WorkshopNPCTransferEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_WorkshopNPCTransferEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_WorkshopNPCTransferEvent);
    }
    return &anonymous_namespace_QSource_WorkshopNPCTransferEvent_eventSource;
}
}   // namespace ns_QSource_WorkshopNPCTransferEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444670  shared/tesforms/world/TESObjectREFR_Events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_QSource_TESHitEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState anonymous_namespace_QSource_TESHitEvent_eventSource;
extern uint32_t anonymous_namespace_QSource_TESHitEvent_local_static_guard;
extern void atexit_anonymous_namespace_QSource_eventSource_TESHitEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* QSource_TESHitEvent()
{
    const uint32_t initialized = 1;
    if ((anonymous_namespace_QSource_TESHitEvent_local_static_guard & initialized) == 0) {
        anonymous_namespace_QSource_TESHitEvent_local_static_guard |= initialized;
        anonymous_namespace_QSource_TESHitEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_anonymous_namespace_QSource_eventSource_TESHitEvent);
    }
    return &anonymous_namespace_QSource_TESHitEvent_eventSource;
}
}   // namespace ns_QSource_TESHitEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444710  bssystem/BSStorage.h:177
// A source object whose virtual reader fills a caller-supplied buffer and
// returns zero on success.
struct DataSource {
    virtual int first() = 0;
    virtual int second() = 0;
    virtual int third() = 0;
    virtual int fourth() = 0;
    virtual int read(uint32_t count, void* out) = 0;
};

// BSStorage_Read_unsigned_short: read a 16-bit value from the source into *out.
int BSStorage_Read_unsigned_short(DataSource* source, uint16_t* out) {
    uint16_t value;
    int result = source->read(2, &value);
    if (result == 0)
        *out = value;
    return result;
}

// @f4 0x140444740  bssystem/BSStorage.h:177
// A vtable-shaped interface whose fifth virtual slot is queried below.
struct IValueSource {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual int ReadValue(uint32_t index, uint32_t* value) = 0;
};

// BSStorage_Read_unsigned_int: ask the source for value 4 and, when the query fails,
// return the value it wrote into the local out-parameter.
int BSStorage_Read_unsigned_int(IValueSource* source, uint32_t* result)
{
    uint32_t value;
    int ok = source->ReadValue(4, &value);
    if (!ok) {
        *result = value;
    }
    return ok;
}

// @f4 0x140444770  bssystem/BSStorage.h:244
namespace ns_BSStorage_Write_unsigned_short {
// src: PC_PDB_2019 0x140444770
namespace BSStorageDefs {
enum ErrorCode { kErrorNone = 0 };

struct StreamBuffer {
    char pad_00[0x10];
    unsigned char* cursor;
};
}  // namespace BSStorageDefs

class BSStorage {
public:
    virtual void Slot0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned int size, const void* data);

    template <typename T>
    BSStorageDefs::ErrorCode Write(T akValue);

    char pad_08[8];
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* self, unsigned int size);

template <>
BSStorageDefs::ErrorCode BSStorage::Write<unsigned short>(unsigned short akValue) {
    if (UseStreamBuffer && upStreamBuffer) {
        BSStorageDefs::ErrorCode err = BSStorage_PrepareStreamBuffer(this, 2);
        if (err == BSStorageDefs::kErrorNone) {
            BSStorageDefs::StreamBuffer* buf = upStreamBuffer.get();
            *reinterpret_cast<unsigned short*>(buf->cursor) = akValue;
            buf->cursor += 2;
        }
        return err;
    }
    return WriteBytes(2, &akValue);
}
}   // namespace ns_BSStorage_Write_unsigned_short

// @f4 0x1404447e0  bssystem/BSStorage.h:244
namespace ns_BSStorage_Write_unsigned_int {
namespace BSStorageDefs
{
    enum ErrorCode { kNone = 0, kFail = 1 };
    struct StreamBuffer
    {
        unsigned long long unk00;
        unsigned long long unk08;
        char* pCursor;
    };
}
class BSStorage
{
public:
    virtual void v00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode WriteImpl(unsigned long long aulSize, const void* apData);
    unsigned long long unk08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    template <class T> BSStorageDefs::ErrorCode Write(T akValue);
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned long long aulSize) throw();
};
// src: PC_PDB_2019 0x1404447e0
template <>
BSStorageDefs::ErrorCode BSStorage::Write<unsigned int>(unsigned int akValue)
{
    if (UseStreamBuffer && upStreamBuffer)
    {
        BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(4);
        if (eResult == BSStorageDefs::kNone)
        {
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            *(unsigned int*)pBuffer->pCursor = akValue;
            pBuffer->pCursor += 4;
        }
        return eResult;
    }
    return WriteImpl(4, &akValue);
}
}   // namespace ns_BSStorage_Write_unsigned_int

// @f4 0x140444860  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSEventProcessedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444880  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSLocationLoadedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404448a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerCompanionDismiss {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerCompanionDismiss(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerCompanionDismiss

// @f4 0x1404448c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerCreateRobotEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerCreateRobotEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerCreateRobotEvent

// @f4 0x1404448e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerEnterVertibirdEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerEnterVertibirdEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerEnterVertibirdEvent

// @f4 0x140444900  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerFallLongDistances {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerFallLongDistances(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerFallLongDistances

// @f4 0x140444920  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerFireWeaponEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerFireWeaponEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerFireWeaponEvent

// @f4 0x140444940  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerHealTeammateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerHealTeammateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerHealTeammateEvent

// @f4 0x140444960  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerModArmorWeaponEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerModArmorWeaponEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerModArmorWeaponEvent

// @f4 0x140444980  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerModRobotEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerModRobotEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerModRobotEvent

// @f4 0x1404449a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerSwimmingEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerSwimmingEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerSwimmingEvent

// @f4 0x1404449c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnPlayerUseWorkBenchEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnPlayerUseWorkBenchEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnPlayerUseWorkBenchEvent

// @f4 0x1404449e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSOnSpeechChallengeAvailable {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSOnSpeechChallengeAvailable(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSOnSpeechChallengeAvailable

// @f4 0x140444a00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSRadiationDamageEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444a20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HolotapeChatterEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444a40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HolotapePlayEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444a60  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESActivateEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444a80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESActiveEffectApplyRemoveEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESActiveEffectApplyRemoveEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESActiveEffectApplyRemoveEvent

// @f4 0x140444aa0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESActorLocationChangeEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESActorLocationChangeEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESActorLocationChangeEvent

// @f4 0x140444ac0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESBookReadEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ae0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESCellAttachDetachEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESCellAttachDetachEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESCellAttachDetachEvent

// @f4 0x140444b00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCellFullyLoadedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444b20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESCellReadyToApplyDecalsEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESCellReadyToApplyDecalsEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESCellReadyToApplyDecalsEvent

// @f4 0x140444b40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCombatEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444b60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESCommandModeCompleteCommandEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESCommandModeCompleteCommandEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESCommandModeCompleteCommandEvent

// @f4 0x140444b80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESCommandModeEnterEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESCommandModeEnterEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESCommandModeEnterEvent

// @f4 0x140444ba0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESCommandModeExitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444bc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESCommandModeGiveCommandEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESCommandModeGiveCommandEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESCommandModeGiveCommandEvent

// @f4 0x140444be0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESConsciousnessEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444c00  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESContainerChangedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESContainerChangedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESContainerChangedEvent

// @f4 0x140444c20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESDeathEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444c40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESDeferredKillEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444c60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESDestructionStageChangedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESDestructionStageChangedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESDestructionStageChangedEvent

// @f4 0x140444c80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEnterBleedoutEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ca0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEnterSneakingEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444cc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEquipEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ce0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEscortWaitStartEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESEscortWaitStopEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESExitFurnitureEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESFormDeleteEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d60  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESFormIDRemapEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444d80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESFurnitureEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444da0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESGrabReleaseEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444dc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESInitScriptEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444de0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLimbCrippleEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444e00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLoadGameEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444e20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLocationClearedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444e40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESLockChangedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444e60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESMagicEffectApplyEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESMagicEffectApplyEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESMagicEffectApplyEvent

// @f4 0x140444e80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESMagicWardHitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ea0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESObjectLoadedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444ec0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESObjectREFRTranslationEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFRTranslationEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFRTranslationEvent

// @f4 0x140444ee0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESOnPCDialogueTargetEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESOnPCDialogueTargetEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESOnPCDialogueTargetEvent

// @f4 0x140444f00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESOpenCloseEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444f20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPackageEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444f40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPerkEntryRunEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444f60  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESPickNewIdleEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444f80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESPickpocketFailedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESPickpocketFailedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESPickpocketFailedEvent

// @f4 0x140444fa0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestInitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444fc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestStageEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140444fe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESQuestStageItemDoneEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESQuestStageItemDoneEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESQuestStageItemDoneEvent

// @f4 0x140445000  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestStartStopEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445020  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESResetEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445040  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESResolveNPCTemplatesEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESResolveNPCTemplatesEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESResolveNPCTemplatesEvent

// @f4 0x140445060  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSceneActionEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445080  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSceneEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404450a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESScenePhaseEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404450c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSellEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404450e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSleepStartEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445100  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSleepStopEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445120  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESSpellCastEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445140  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESSwitchRaceCompleteEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESSwitchRaceCompleteEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESSwitchRaceCompleteEvent

// @f4 0x140445160  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTopicInfoEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445180  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTrackedStatsEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404451a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTrapHitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404451c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerEnterEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1404451e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445200  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESTriggerLeaveEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445220  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESUniqueIDChangeEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445240  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESWaitStartEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445260  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESWaitStopEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445280  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TerminalMenuItemRunEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TerminalMenuItemRunEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TerminalMenuItemRunEvent

// @f4 0x1404452a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_WorkshopNPCTransferEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_WorkshopNPCTransferEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_WorkshopNPCTransferEvent

// @f4 0x1404452c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESHitEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140445d60  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSEventProcessedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSEventProcessedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSEventProcessedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140445dd0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSLocationLoadedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSLocationLoadedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSLocationLoadedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140445e40  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerCompanionDismiss_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerCompanionDismiss_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerCompanionDismiss_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140445eb0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerCreateRobotEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerCreateRobotEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerCreateRobotEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140445f20  bscore/bstevent.h:126
namespace ns_BSTEventSource_BGSOnPlayerEnterVertibirdEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_BGSOnPlayerEnterVertibirdEvent_ctor

// @f4 0x140445f90  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerFallLongDistances_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerFallLongDistances_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerFallLongDistances_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446000  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerFireWeaponEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerFireWeaponEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerFireWeaponEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446070  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerHealTeammateEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerHealTeammateEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerHealTeammateEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404460e0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerModArmorWeaponEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerModArmorWeaponEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerModArmorWeaponEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446150  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerModRobotEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerModRobotEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerModRobotEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404461c0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerSwimmingEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerSwimmingEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerSwimmingEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446230  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnPlayerUseWorkBenchEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnPlayerUseWorkBenchEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnPlayerUseWorkBenchEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404462a0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSOnSpeechChallengeAvailable_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSOnSpeechChallengeAvailable_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSOnSpeechChallengeAvailable_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446310  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSRadiationDamageEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSRadiationDamageEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSRadiationDamageEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446380  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_HolotapeChatterEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_HolotapeChatterEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_HolotapeChatterEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404463f0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_HolotapePlayEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_HolotapePlayEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_HolotapePlayEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446460  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESActivateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists();
};

// Starts unlocked with empty lists.
LockedLists::LockedLists() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESActivateEvent_ctor

// @f4 0x1404464d0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESActiveEffectApplyRemoveEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESActiveEffectApplyRemoveEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESActiveEffectApplyRemoveEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446540  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESActorLocationChangeEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESActorLocationChangeEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESActorLocationChangeEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404465b0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESBookReadEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESBookReadEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESBookReadEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446620  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESCellAttachDetachEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESCellAttachDetachEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESCellAttachDetachEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446690  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESCellFullyLoadedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESCellFullyLoadedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESCellFullyLoadedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446700  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESCellReadyToApplyDecalsEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Thread-safe event source constructor initializing lock state and three sink arrays.
// src: reasoned name
struct SpinLockState {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    SpinLockState() : owningThread(0), lockCount(0) {}
};

struct EventSinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    SpinLockState lock;
    EventSinkArray sinks;
    EventSinkArray addBuffer;
    EventSinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESCellReadyToApplyDecalsEvent_ctor

// @f4 0x140446770  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESCombatEvent_ctor {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct BSSpinLock
{
    uint32_t owner;
    volatile uint32_t depth;

    BSSpinLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    BSSpinLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* BSTEventSource_TESCombatEvent_ctor(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace ns_BSTEventSource_TESCombatEvent_ctor

// @f4 0x1404467e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESCommandModeCompleteCommandEvent_ctor {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct BSSpinLock
{
    uint32_t owner;
    volatile uint32_t depth;

    BSSpinLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    BSSpinLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* BSTEventSource_TESCommandModeCompleteCommandEvent_ctor(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace ns_BSTEventSource_TESCommandModeCompleteCommandEvent_ctor

// @f4 0x140446850  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESCommandModeEnterEvent_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage) throw();
ArrayCount* BSTArrayBase_ctor(ArrayCount* count) throw();

struct GuardedArrays
{
    struct Lock
    {
        struct State
        {
            uint32_t owner;
            uint32_t depth;
        };

        union
        {
            volatile State state;
            volatile uint64_t status;
        };

        Lock()
        {
            state.owner = 0;
            state.depth = 0;
            (void)status;
        }
    };

    struct Array
    {
        ArrayStorage storage;
        ArrayCount count;

        Array() throw()
        {
            BSTArrayHeapAllocator_ctor(&storage);
            BSTArrayBase_ctor(&count);
        }
    };

    Lock lock;
    Array pending;
    Array active;
    Array completed;
    bool processing;

    __forceinline GuardedArrays() throw() : processing(false) {}
    GuardedArrays* BSTEventSource_TESCommandModeEnterEvent_ctor();
};

GuardedArrays* GuardedArrays::BSTEventSource_TESCommandModeEnterEvent_ctor()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace ns_BSTEventSource_TESCommandModeEnterEvent_ctor

// @f4 0x1404468c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESCommandModeExitEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_TESCommandModeExitEvent_ctor

// @f4 0x140446930  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESCommandModeGiveCommandEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESCommandModeGiveCommandEvent_ctor

// @f4 0x1404469a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESConsciousnessEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1404469A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404469A0();
};

// Starts unlocked with empty lists.
LockedLists1404469A0::LockedLists1404469A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESConsciousnessEvent_ctor

// @f4 0x140446a10  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESContainerChangedEvent_ctor {
struct ArrayStorage {
    void* entries;
    uint32_t capacity;
};

struct ArraySize {
    uint32_t count;
};

extern "C" {
    void BSTArrayHeapAllocator_ctor(ArrayStorage*);
    void BSTArrayBase_ctor(ArraySize*);
}

struct WorkArray {
    ArrayStorage storage;
    ArraySize size;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

union BSSpinLock {
    struct {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } counters;
    uint64_t state;

    uint64_t Read() const volatile { return state; }

    void Initialize()
    {
        counters.owner = 0;
        counters.depth = 0;
        (void)Read();
    }
};

struct WorkQueues {
    BSSpinLock lock;
    WorkArray pending;
    WorkArray active;
    WorkArray completed;
    bool stopped;
};

WorkQueues* BSTEventSource_TESContainerChangedEvent_ctor(WorkQueues* queues)
{
    queues->lock.Initialize();
    queues->pending.Initialize();
    queues->active.Initialize();
    queues->completed.Initialize();
    queues->stopped = false;
    return queues;
}
}   // namespace ns_BSTEventSource_TESContainerChangedEvent_ctor

// @f4 0x140446a80  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESDeathEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESDeathEvent_ctor

// @f4 0x140446af0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESDeferredKillEvent_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage) throw();
ArrayCount* BSTArrayBase_ctor(ArrayCount* count) throw();

struct GuardedArrays
{
    struct Lock
    {
        struct State
        {
            uint32_t owner;
            uint32_t depth;
        };

        union
        {
            volatile State state;
            volatile uint64_t status;
        };

        Lock()
        {
            state.owner = 0;
            state.depth = 0;
            (void)status;
        }
    };

    struct Array
    {
        ArrayStorage storage;
        ArrayCount count;

        Array() throw()
        {
            BSTArrayHeapAllocator_ctor(&storage);
            BSTArrayBase_ctor(&count);
        }
    };

    Lock lock;
    Array pending;
    Array active;
    Array completed;
    bool processing;

    __forceinline GuardedArrays() throw() : processing(false) {}
    GuardedArrays* BSTEventSource_TESDeferredKillEvent_ctor();
};

GuardedArrays* GuardedArrays::BSTEventSource_TESDeferredKillEvent_ctor()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace ns_BSTEventSource_TESDeferredKillEvent_ctor

// @f4 0x140446b60  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESDestructionStageChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140446B60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446B60();
};

// Starts unlocked with empty lists.
LockedLists140446B60::LockedLists140446B60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESDestructionStageChangedEvent_ctor

// @f4 0x140446bd0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESEnterBleedoutEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESEnterBleedoutEvent_ctor

// @f4 0x140446c40  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESEnterSneakingEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140446C40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446C40();
};

// Starts unlocked with empty lists.
LockedLists140446C40::LockedLists140446C40() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESEnterSneakingEvent_ctor

// @f4 0x140446cb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESEquipEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_TESEquipEvent_ctor

// @f4 0x140446d20  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESEscortWaitStartEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_TESEscortWaitStartEvent_ctor

// @f4 0x140446d90  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESEscortWaitStopEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140446D90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446D90();
};

// Starts unlocked with empty lists.
LockedLists140446D90::LockedLists140446D90() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESEscortWaitStopEvent_ctor
