// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include <intrin.h>
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "shared/ArrayCount.h"
#include "shared/DFALL.h"
#include "shared/InitializedOwner.h"
#include "shared/OwnedObject.h"
#include "shared/Part.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefBase.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "TESObjectREFR.h"
#include "shared/Visitor.h"
#include "Actor.h"
#include "shared/NiTMapItem.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/HandleManager.h"
#include "shared/CombatTarget.h"
#include "BSHandleRefObject.h"
#include "types/TESObjectCELL.h"
#include "types/TESFaction.h"
#include "types/ScrapHeap.h"
#include "types/TESQuestTarget.h"
#include "types/SayOnceTimeStampStruct.h"
#include "enums/BSContainer.h"

// @f4 0x140ed2b00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerCharacterQuestEvent_Event {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray& arArray, BSTEventSinkPlayerCharacterQuestEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerCharacterQuestEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerCharacterQuestEvent_Event

// @f4 0x140ed2b60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerDifficultySettingChanged_Event_ArrayEqualFunctor {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTEventSink<PlayerDifficultySettingChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerDifficultySettingChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerDifficultySettingChanged_Event* a, const BSTEventSinkPlayerDifficultySettingChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray& arArray, BSTEventSinkPlayerDifficultySettingChanged_Event*& arValue, BSTEventSinkPlayerDifficultySettingChanged_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPlayerDifficultySettingChanged_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerDifficultySettingChanged_Event_ArrayEqualFunctor

// @f4 0x140ed2bc0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerDifficultySettingChanged_Event {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray& arArray, BSTEventSinkPlayerDifficultySettingChanged_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerDifficultySettingChanged_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerDifficultySettingChanged_Event

// @f4 0x140ed2c20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerInDialogueChanged_Event_ArrayEqualFunctor {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTEventSink<PlayerInDialogueChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerInDialogueChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerInDialogueChanged_Event* a, const BSTEventSinkPlayerInDialogueChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerInDialogueChanged_EventPtrArray& arArray, BSTEventSinkPlayerInDialogueChanged_Event*& arValue, BSTEventSinkPlayerInDialogueChanged_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPlayerInDialogueChanged_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerInDialogueChanged_Event_ArrayEqualFunctor

// @f4 0x140ed2c80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerInDialogueChanged_Event {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerInDialogueChanged_EventPtrArray& arArray, BSTEventSinkPlayerInDialogueChanged_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerInDialogueChanged_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerInDialogueChanged_Event

// @f4 0x140ed2ce0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PlayerLifeStateChanged_Event_ArrayEqualFunctor {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTEventSink<PlayerLifeStateChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkPlayerLifeStateChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerLifeStateChanged_Event* a, const BSTEventSinkPlayerLifeStateChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerLifeStateChanged_EventPtrArray& arArray, BSTEventSinkPlayerLifeStateChanged_Event*& arValue, BSTEventSinkPlayerLifeStateChanged_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPlayerLifeStateChanged_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PlayerLifeStateChanged_Event_ArrayEqualFunctor

// @f4 0x140ed2d40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PlayerLifeStateChanged_Event {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerLifeStateChanged_EventPtrArray& arArray, BSTEventSinkPlayerLifeStateChanged_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerLifeStateChanged_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PlayerLifeStateChanged_Event

// @f4 0x140ed2da0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PoisonedWeapon_Event_ArrayEqualFunctor {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PoisonedWeapon::Event>*, BSTEventSink<PoisonedWeapon::Event>*>: tells whether two items are the same.
struct BSTEventSinkPoisonedWeapon_EventEqualFunctor {
    bool operator()(const BSTEventSinkPoisonedWeapon_Event* a, const BSTEventSinkPoisonedWeapon_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPoisonedWeapon_EventPtrArray& arArray, BSTEventSinkPoisonedWeapon_Event*& arValue, BSTEventSinkPoisonedWeapon_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPoisonedWeapon_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PoisonedWeapon_Event_ArrayEqualFunctor

// @f4 0x140ed2e00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PoisonedWeapon_Event {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPoisonedWeapon_EventPtrArray& arArray, BSTEventSinkPoisonedWeapon_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPoisonedWeapon_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PoisonedWeapon_Event

// @f4 0x140ed2e60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_RelationshipChange_Event_ArrayEqualFunctor {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RelationshipChange::Event>*, BSTEventSink<RelationshipChange::Event>*>: tells whether two items are the same.
struct BSTEventSinkRelationshipChange_EventEqualFunctor {
    bool operator()(const BSTEventSinkRelationshipChange_Event* a, const BSTEventSinkRelationshipChange_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRelationshipChange_EventPtrArray& arArray, BSTEventSinkRelationshipChange_Event*& arValue, BSTEventSinkRelationshipChange_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkRelationshipChange_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RelationshipChange_Event_ArrayEqualFunctor

// @f4 0x140ed2ec0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_RelationshipChange_Event {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRelationshipChange_EventPtrArray& arArray, BSTEventSinkRelationshipChange_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRelationshipChange_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_RelationshipChange_Event

// @f4 0x140ed2f20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_RicochetHit_Event_ArrayEqualFunctor {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RicochetHit::Event>*, BSTEventSink<RicochetHit::Event>*>: tells whether two items are the same.
struct BSTEventSinkRicochetHit_EventEqualFunctor {
    bool operator()(const BSTEventSinkRicochetHit_Event* a, const BSTEventSinkRicochetHit_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRicochetHit_EventPtrArray& arArray, BSTEventSinkRicochetHit_Event*& arValue, BSTEventSinkRicochetHit_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkRicochetHit_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RicochetHit_Event_ArrayEqualFunctor

// @f4 0x140ed2f80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_RicochetHit_Event {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRicochetHit_EventPtrArray& arArray, BSTEventSinkRicochetHit_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRicochetHit_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_RicochetHit_Event

// @f4 0x140ed2fe0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_SandmanKill_Event_ArrayEqualFunctor {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SandmanKill::Event>*, BSTEventSink<SandmanKill::Event>*>: tells whether two items are the same.
struct BSTEventSinkSandmanKill_EventEqualFunctor {
    bool operator()(const BSTEventSinkSandmanKill_Event* a, const BSTEventSinkSandmanKill_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSandmanKill_EventPtrArray& arArray, BSTEventSinkSandmanKill_Event*& arValue, BSTEventSinkSandmanKill_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkSandmanKill_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_SandmanKill_Event_ArrayEqualFunctor

// @f4 0x140ed3040  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_SandmanKill_Event {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSandmanKill_EventPtrArray& arArray, BSTEventSinkSandmanKill_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSandmanKill_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_SandmanKill_Event

// @f4 0x140ed30a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_SpeechChallengeSucceeded_Event_ArrayEqualFunctor {
// Private type for IsInArray_SpeechChallengeSucceeded (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_SpeechChallengeSucceeded(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_SpeechChallengeSucceeded_Event_ArrayEqualFunctor

// @f4 0x140ed3100  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_SpeechChallengeSucceeded_Event {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSpeechChallengeSucceeded_EventPtrArray& arArray, BSTEventSinkSpeechChallengeSucceeded_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSpeechChallengeSucceeded_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_SpeechChallengeSucceeded_Event

// @f4 0x140ed3160  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TerminalHacked_Event_ArrayEqualFunctor {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TerminalHacked::Event>*, BSTEventSink<TerminalHacked::Event>*>: tells whether two items are the same.
struct BSTEventSinkTerminalHacked_EventEqualFunctor {
    bool operator()(const BSTEventSinkTerminalHacked_Event* a, const BSTEventSinkTerminalHacked_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTerminalHacked_EventPtrArray& arArray, BSTEventSinkTerminalHacked_Event*& arValue, BSTEventSinkTerminalHacked_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTerminalHacked_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TerminalHacked_Event_ArrayEqualFunctor

// @f4 0x140ed31c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TerminalHacked_Event {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTerminalHacked_EventPtrArray& arArray, BSTEventSinkTerminalHacked_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTerminalHacked_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TerminalHacked_Event

// @f4 0x140ed3220  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TravelMarkerStateChange_Event_ArrayEqualFunctor {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TravelMarkerStateChange::Event>*, BSTEventSink<TravelMarkerStateChange::Event>*>: tells whether two items are the same.
struct BSTEventSinkTravelMarkerStateChange_EventEqualFunctor {
    bool operator()(const BSTEventSinkTravelMarkerStateChange_Event* a, const BSTEventSinkTravelMarkerStateChange_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTravelMarkerStateChange_EventPtrArray& arArray, BSTEventSinkTravelMarkerStateChange_Event*& arValue, BSTEventSinkTravelMarkerStateChange_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTravelMarkerStateChange_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TravelMarkerStateChange_Event_ArrayEqualFunctor

// @f4 0x140ed3280  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TravelMarkerStateChange_Event {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTravelMarkerStateChange_EventPtrArray& arArray, BSTEventSinkTravelMarkerStateChange_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTravelMarkerStateChange_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TravelMarkerStateChange_Event

// @f4 0x140ed32e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_WeaponAttack_Event_ArrayEqualFunctor {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponAttack::Event>*, BSTEventSink<WeaponAttack::Event>*>: tells whether two items are the same.
struct BSTEventSinkWeaponAttack_EventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponAttack_Event* a, const BSTEventSinkWeaponAttack_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkWeaponAttack_EventPtrArray& arArray, BSTEventSinkWeaponAttack_Event*& arValue, BSTEventSinkWeaponAttack_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWeaponAttack_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_WeaponAttack_Event_ArrayEqualFunctor

// @f4 0x140ed3340  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_WeaponAttack_Event {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkWeaponAttack_EventPtrArray& arArray, BSTEventSinkWeaponAttack_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponAttack_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_WeaponAttack_Event

// @f4 0x140ed33a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_float {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride8(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *arValue) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_float

// @f4 0x140ed3400  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_PlayerCharacter {
bool IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_PlayerCharacter(uint8_t* arArray, const uint64_t* arValue)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arArray + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arArray) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arArray + 8)
            : *reinterpret_cast<const uint64_t* const*>(arArray + 8);
        if (buf[i] == *arValue) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_PlayerCharacter

// @f4 0x140ed3470  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_BSTSmallArrayHeapAllocator_PlayerCharacter {
bool IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_BSTSmallArrayHeapAllocator_PlayerCharacter(uint8_t* arArray, const uint64_t* arValue)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arArray + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arArray) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arArray + 8)
            : *reinterpret_cast<const uint64_t* const*>(arArray + 8);
        if (buf[i] == *arValue) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_BSTSmartPointer_TESCameraState_BSTSmartPointerIntrusiveRefCount_BSTSmallArrayHeapAllocator_PlayerCharacter

// @f4 0x140ed34e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SayOnceTimeStampStruct {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_SayOnceTimeStampStruct(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 16) != nullptr) {
                aFunctor(table, table + 4);
                *reinterpret_cast<void**>(table + 16) = nullptr;
            }
            table += 24;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SayOnceTimeStampStruct

// @f4 0x140ed35a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator

// @f4 0x140ed3660  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CrimeGoldStruct {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_CrimeGoldStruct(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                aFunctor(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CrimeGoldStruct

// @f4 0x140ed3720  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_FriendshipFactionsStruct {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_FriendshipFactionsStruct(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_FriendshipFactionsStruct

// @f4 0x140ed37e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_StolenItemValueStruct {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_StolenItemValueStruct(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_StolenItemValueStruct

// @f4 0x140ed38a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PlayerCharacter {
// src: PC_PDB_2019 0x140ed38a0
// BSTScatterTableBase<... BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
// BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> ...>::KillTable
//
// Empty every slot of the player's VATS effect-target table: hand each occupied
// key/value pair to the caller's functor, release the target stored in the slot
// and clear the slot's chain link; optionally give the slot array back to the
// memory manager. Either way the table ends up with no entries left.

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern "C" {
void MemoryManager_Deallocate(void* apManager, void* apBlock, bool abFree);
void MemoryManager_UpdateInitState(void* apManager, unsigned int* apFence);
}


// A reference handle: the 32-bit encoded form of a reference.
class BSPointerHandle
{
public:
    unsigned int uiHandle;   // 0x00
};

// src: PC_PDB_2019
class VatsEffectTarget
{
public:
    volatile long uiRefCount;   // 0x00
    ~VatsEffectTarget();
};

// src: PC_PDB_2019
template <class T>
class BSTSmartPointer
{
public:
    T* pObject;   // 0x00
};

// The memory manager's release path, as the smart pointer and the table use it.
inline void ReleaseBlock(void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apBlock, false);
}

inline void ReleaseTarget(VatsEffectTarget* apTarget)
{
    if (_InterlockedDecrement(&apTarget->uiRefCount) == 0)
    {
        apTarget->~VatsEffectTarget();
        ReleaseBlock(apTarget);
    }
}

typedef void VatsEffectVisitor(BSPointerHandle const&, BSTSmartPointer<VatsEffectTarget> const&);

// One slot of the table: the key, the target it maps to and the link that
// chains the slot to the next one. A null link marks a free slot.
struct VatsEffectTableEntry
{
    BSPointerHandle key;                        // 0x00
    char pad04[4];                              // 0x04
    BSTSmartPointer<VatsEffectTarget> value;    // 0x08
    VatsEffectTableEntry* pNext;                // 0x10
};

// The table: its counters, the end-of-chain sentinel and the slot array.
struct VatsEffectTable
{
    char pad00[4];                     // 0x00
    unsigned int uiSize;               // 0x04
    unsigned int uiFree;               // 0x08
    unsigned int uiLastFree;           // 0x0c
    VatsEffectTableEntry* pChainEnd;   // 0x10
    char pad18[8];                     // 0x18
    VatsEffectTableEntry* pTable;      // 0x20

    void KillTable(VatsEffectVisitor& aFunctor, bool abFreeMemory);
};

void VatsEffectTable::KillTable(VatsEffectVisitor& aFunctor, bool abFreeMemory)
{
    VatsEffectTableEntry* pEntry = this->pTable;
    if (pEntry != 0)
    {
        unsigned int uiSize = this->uiSize;
        if (uiSize != 0)
        {
            do
            {
                --uiSize;
                if (pEntry->pNext != 0)
                {
                    aFunctor(BSPointerHandle(pEntry->key), pEntry->value);
                    pEntry->pNext = 0;
                    VatsEffectTarget* pTarget = pEntry->value.pObject;
                    if (pTarget != 0)
                        ReleaseTarget(pTarget);
                }
                ++pEntry;
            } while (uiSize != 0);
        }
        if (abFreeMemory)
        {
            VatsEffectTableEntry* pBlock = this->pTable;
            ReleaseBlock(pBlock);
            this->uiSize = 0;
            this->pTable = 0;
        }
    }
    else
    {
        this->uiSize = 0;
    }
    unsigned int uiRemaining = this->uiSize;
    this->uiFree = uiRemaining;
    this->uiLastFree = uiRemaining;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PlayerCharacter

// @f4 0x140ed39b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PlayerCharacter_2 {
// Forward declarations
struct VatsEffectTarget;
struct ScrapHeap;

// Scatter table entry: 0x18 bytes total
// Layout from disassembly: [0]=Key(dword), [8]=Value(qword), [0x10]=pNext(qword)
struct ScatterEntry_Vats {
    unsigned int key;       // +0
    char pad[4];
    VatsEffectTarget* value; // +8
    void* pNext;            // +0x10
};

// BSTScatterTableBase for this template instantiation (size 40)
// Kernel base (offset 0): pad[4], uiSize(+4), uiFree(+8), uiLastFree(+0xc)
// ScrapAllocator base (offset 24): pThreadScrapHeap at +0x18
// Fields: pTable at +0x20
struct ScatterTable_Vats {
    char pad[4];            // +0
    unsigned int uiSize;    // +4
    unsigned int uiFree;    // +8
    unsigned int uiLastFree; // +0xc
    char padc[4];           // +0x10
    ScrapHeap* pThreadScrapHeap; // +0x18
    ScatterEntry_Vats* pTable;   // +0x20
};

// Callee declarations
extern "C" {
    void VatsEffectTarget_dtor(VatsEffectTarget* pPtr);
    void MemoryManager_Deallocate(void* cbuffer, void* pPtr, bool arg);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned* uiinitFence);
    void ScrapHeap_Deallocate(ScrapHeap* heap, void* pTable);
}

// Globals — extern "C" for correct RIP-relative relocations
extern "C" {
    extern unsigned char MemoryManager_Instance_cbuffer[];
    extern unsigned MemoryManager_Instance_uiinitFence;
}

typedef void (*KillFunctor_Vats)(unsigned* key, VatsEffectTarget** value);

void BSTScatterTableBase_KillTable_PlayerCharacter_2(
    ScatterTable_Vats* pTableBase,
    KillFunctor_Vats aFunctor,
    bool abFreeMemory)
{
    ScatterEntry_Vats* pEntry = pTableBase->pTable;
    if (pEntry != nullptr) {
        unsigned int i = pTableBase->uiSize;
        for (; i != 0;) {
            --i;
            if (pEntry->pNext != nullptr) {
                unsigned keyCopy = pEntry->key;
                aFunctor(&keyCopy, &pEntry->value);
                VatsEffectTarget* pPtr = pEntry->value;
                pEntry->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement((long*)pPtr) == 0) {
                    VatsEffectTarget_dtor(pPtr);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
                }
            }
            pEntry += 1;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(pTableBase->pThreadScrapHeap, pTableBase->pTable);
            pTableBase->uiSize = 0;
            pTableBase->pTable = nullptr;
        }
    } else {
        pTableBase->uiSize = 0;
    }
    unsigned int uiSize = pTableBase->uiSize;
    pTableBase->uiFree = uiSize;
    pTableBase->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PlayerCharacter_2

// @f4 0x140ed3aa0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESQuest_QuestTargetArray_BSContainer {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct QuestTargetArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    QuestTargetArray* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_TESQuest_QuestTargetArray_BSContainer(Table* table, int aFunctor, bool abFreeMemory) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    QuestTargetArray* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESQuest_QuestTargetArray_BSContainer

// @f4 0x140ed3bc0  game/savegame/buffers/BGSLoadGameBuffer.h:123

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESFaction; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESFaction_PlayerCharacter(Reader* reader, TESFaction** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESFaction*>(TESForm_GetFormByNumericID(formID));
    return result;
}

// @f4 0x140ed3c20  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PerkPointIncreaseEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent;
Owner* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PerkPointIncreaseEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PerkPointIncreaseEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent)
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent = BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_PerkPointIncreaseEvent_Notify(&BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PerkPointIncreaseEvent

// @f4 0x140ed3c70  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_QueueSurvivalBumpDownMessage {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_QueueSurvivalBumpDownMessage;
Owner* BSTGlobalEvent_EventSource_QueueSurvivalBumpDownMessage_ctor(Pool* pool, Part* part);
void BSTEventSource_QueueSurvivalBumpDownMessage_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_QueueSurvivalBumpDownMessage(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage)
        BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage = BSTGlobalEvent_EventSource_QueueSurvivalBumpDownMessage_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_QueueSurvivalBumpDownMessage, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_QueueSurvivalBumpDownMessage_Notify(&BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_QueueSurvivalBumpDownMessage

// @f4 0x140ed3cc0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_RevertPlayerCharacterEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_RevertPlayerCharacterEvent;
Owner* BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_RevertPlayerCharacterEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_RevertPlayerCharacterEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent)
        BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent = BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_RevertPlayerCharacterEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_RevertPlayerCharacterEvent_Notify(&BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_RevertPlayerCharacterEvent

// @f4 0x140ed3d10  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDExperienceUpdateEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent[];
Manager* BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDExperienceUpdateEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDExperienceUpdateEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDExperienceUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDExperienceUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_HUDExperienceUpdateEvent = manager;
    }
    BSTEventSource_HUDExperienceUpdateEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDExperienceUpdateEvent

// @f4 0x140ed3d60  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PlayerAutoAimActorEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAutoAimActorEvent;
Owner* BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PlayerAutoAimActorEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PlayerAutoAimActorEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent = BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerAutoAimActorEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_PlayerAutoAimActorEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerAutoAimActorEvent

// @f4 0x140ed3db0  game/misc/MemoryLevelManager.h:35
namespace ns_MemoryLevelManager_OnMemoryFree_lambda_7cb54840 {
// The object reinitialised here.  src: reasoned name
struct MemoryLevelManager
{
    uint8_t pad000[8];
    void OnMemoryFree(void* unused);
};

// The status block shared by the setup and teardown calls.  src: reasoned name
struct MEM_FREE_DATA
{
    uint8_t bLockedRenderer;
    uint8_t bPausedIOManager;
};

extern "C" void MemoryLevelManager_BeginMemoryFree(MemoryLevelManager* self, MEM_FREE_DATA* status, bool a, bool b);
extern "C" void TES_ClearAllCells(void* object, bool a, bool b);
extern "C" void MemoryLevelManager_FreeReleasedObjects(MemoryLevelManager* self);
extern "C" void MemoryLevelManager_EndMemoryFree(MemoryLevelManager* self, MEM_FREE_DATA* status);

// The global whose subsystem is reinitialised.  src: reasoned name
extern "C" void* tes_2;

// Reinitialises the subsystem and its status block.  src: reasoned name
void MemoryLevelManager::OnMemoryFree(void* arBeforeFreeFun)
{
    MEM_FREE_DATA freedata;
    MemoryLevelManager_BeginMemoryFree(this, &freedata, false, true);
    TES_ClearAllCells(tes_2, false, true);
    MemoryLevelManager_FreeReleasedObjects(this);
    MemoryLevelManager_EndMemoryFree(this, &freedata);
}
}   // namespace ns_MemoryLevelManager_OnMemoryFree_lambda_7cb54840

// @f4 0x140ed3e70  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_PlayerCommandTypeEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_PlayerCommandTypeEvent(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140ed3ec0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BSTTuple_NiPointer_NiLight_bool_ArrayEqualFunctor {
// src: reasoned name (BSTArray<T>::Remove shape): finds the first entry equal to the given {pointer, flag} pair and
// removes it (BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove, one item); returns whether it was found.

struct KeyFlagPair
{
    bool operator==(const KeyFlagPair& rhs) const { return key == rhs.key && flag == rhs.flag; }

    void* key;      // 00
    uint8_t flag;   // 08
};

class KeyFlagPairArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetItemIndex(const KeyFlagPair& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (((KeyFlagPair*)data)[i] == item)
                index = i;
        }
        return index;
    }

    void BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);   // RemoveAt
    bool Remove(const KeyFlagPair& item);
};

bool KeyFlagPairArray::Remove(const KeyFlagPair& arValue)
{
    uint32_t index = GetItemIndex(arValue);
    if (index != (uint32_t)-1)
        BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(index, 1);
    return index != (uint32_t)-1;
}
}   // namespace ns_RemoveFirstEqual_BSTTuple_NiPointer_NiLight_bool_ArrayEqualFunctor

// @f4 0x140ed3f40  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_PlayerCharacter {
extern "C" void BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(void* self, uint32_t index, int flag);

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" bool RemoveFirstEqual_NiLight(Cls* arArray, void* arValue)
{
    uint32_t count = arArray->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        for (; i < count && idx == 0xFFFFFFFF; ++i, offset += 0x10) {
            uint8_t* base = static_cast<uint8_t*>(arArray->data);
            if (*reinterpret_cast<uint64_t*>(base + offset) == *reinterpret_cast<uint64_t*>(arValue)) {
                if (base[offset + 8] == *(static_cast<uint8_t*>(arValue) + 8)) {
                    idx = i;
                }
            }
        }
        if (idx != 0xFFFFFFFF) {
            BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(arArray, idx, 1);
        }
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_PlayerCharacter

// @f4 0x140ed3fc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor {

struct ScatterEntry {
    uint32_t key;
    SayOnceTimeStampStruct value;
    ScatterEntry* next;

    void Set(const uint32_t& newKey, const SayOnceTimeStampStruct& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SayOnceTimeStampStruct(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SayOnceTimeStampStruct* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SayOnceTimeStampStruct* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SayOnceTimeStampStruct(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor

// @f4 0x140ed4130  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_QuestTargetArray(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_QuestTargetArray(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_NoOpPreviousValueFunctor

// @f4 0x140ed47c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter {
struct RefCounted {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void VatsEffectTarget_dtor(RefCounted* obj);
}

struct SmartPtr {
    RefCounted* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefCounted* old = ptr;
        RefCounted* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                VatsEffectTarget_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter

// @f4 0x140ed49a0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_2 {
struct VatsEffectTarget {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void VatsEffectTarget_dtor(VatsEffectTarget* obj);
}

struct SmartPtr {
    VatsEffectTarget* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        VatsEffectTarget* old = ptr;
        VatsEffectTarget* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                VatsEffectTarget_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_2

// @f4 0x140ed4b80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_SayOnceTimeStampStruct_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_SayOnceTimeStampStruct(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_SayOnceTimeStampStruct_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_SayOnceTimeStampStruct(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_SayOnceTimeStampStruct_BSTScatterTableKernel

// @f4 0x140ed4c10  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_QuestTargetArray_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_QuestTargetArray(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESQuest_QuestTargetArray_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_QuestTargetArray(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_QuestTargetArray_BSTScatterTableKernel

// @f4 0x140ed4ca0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_CrimeGoldStruct_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_CrimeGoldStruct(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESFaction_CrimeGoldStruct_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CrimeGoldStruct(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_CrimeGoldStruct_BSTScatterTableKernel

// @f4 0x140ed4d30  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_FriendshipFactionsStruct_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_FriendshipFactionsStruct(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESFaction_FriendshipFactionsStruct_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_FriendshipFactionsStruct(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_FriendshipFactionsStruct_BSTScatterTableKernel

// @f4 0x140ed4dc0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_StolenItemValueStruct_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_StolenItemValueStruct(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESFaction_StolenItemValueStruct_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_StolenItemValueStruct(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_StolenItemValueStruct_BSTScatterTableKernel

// @f4 0x140ed4e50  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_PlayerCharacter(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PlayerCharacter(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_PlayerCharacter(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_PlayerCharacter(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter

// @f4 0x140ed4ee0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PlayerCharacter_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_PlayerCharacter_2(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_2(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_PlayerCharacter_2(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_2

// @f4 0x140ed4f70  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_TESObjectREFR_lambda_2a26719a_BSScrapArrayAllocator {
extern "C" int32_t FindFirstGreaterEqualSorted_TESObjectREFR_BSScrapArrayAllocator_lambda_2a26719a_bool(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void BSTArray_TESObjectREFR_BSScrapArrayAllocator_Insert(void* self, uint32_t index, void* value);

extern "C" int32_t SortedInsert_TESObjectREFR_lambda_2a26719a_BSScrapArrayAllocator(void* arArray, void* arValue, void* arFunctor)
{
    void* local;
    int32_t index = FindFirstGreaterEqualSorted_TESObjectREFR_BSScrapArrayAllocator_lambda_2a26719a_bool(arArray, arValue, arFunctor, &local);
    if (index != -1) {
        BSTArray_TESObjectREFR_BSScrapArrayAllocator_Insert(arArray, (uint32_t)index, arValue);
    }
    return index;
}
}   // namespace ns_SortedInsert_TESObjectREFR_lambda_2a26719a_BSScrapArrayAllocator

// @f4 0x140ed4fc0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997 {
struct Node;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool flag);
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

struct Visitor {
    uint8_t* bytePtr;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997(NiAVObject* apAVObject, Visitor* visitor)
{
    int result = 0;
    if (apAVObject) {
        bool flag = (visitor->bytePtr[0] == 0);
        apAVObject->SetAppCulled(flag);
        Node* node = apAVObject->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997

// @f4 0x140ed5070  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_505fc073 {
// addr: 0x140ed5070
// src: public symbol name, PC_PDB_2019 0x140ed5070

struct bhkNPCollisionObject
{
    virtual void v00();
};

struct Lambda
{
    bhkNPCollisionObject** m_best;
    float* m_mass;
};

struct Node;

struct NiAVObject
{
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual Node* IsNode();
};

struct Node : NiAVObject
{
};

struct Obj
{
    char pad[0x100];
    bhkNPCollisionObject* m_coll;
};

struct Node2
{
    char pad[0x128];
    NiAVObject** m_data;
    char pad2[0x132 - 0x130];
    unsigned short m_count;
};

extern "C" float bhkNPCollisionObject_GetMass(bhkNPCollisionObject* c);

int BSVisit_TraverseScenegraphNPCollision_lambda_505fc073(NiAVObject* apAVObject, const Lambda& visitor)
{
    unsigned int i = 0;
    int r = i;
    if (apAVObject)
    {
        bhkNPCollisionObject* c = ((Obj*)apAVObject)->m_coll;
        if (c)
        {
            if (((void* (*)(bhkNPCollisionObject*))(*(void***)c)[25])(c))
            {
                float m = bhkNPCollisionObject_GetMass(c);
                if (m > *visitor.m_mass)
                {
                    *visitor.m_mass = m;
                    *visitor.m_best = c;
                }
            }
        }
        Node2* n = (Node2*)apAVObject->IsNode();
        if (n)
        {
            unsigned int count = n->m_count;
            if (count)
            {
                unsigned long long off = i;
                do
                {
                    if (r == 1)
                        break;
                    NiAVObject* ch = *(NiAVObject**)(off + (unsigned long long)n->m_data);
                    r = BSVisit_TraverseScenegraphNPCollision_lambda_505fc073(ch, visitor);
                    ++i;
                    off += 8;
                } while (i < count);
            }
        }
    }
    return r;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_505fc073

// @f4 0x140ed5140  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_72a26a41 {
// BSVisit_TraverseScenegraphNodes_lambda_72a26a41: walks a scene graph depth first. Each node is handed to PlayerCharacter_lambda_72a26a41_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};


uint32_t PlayerCharacter_lambda_72a26a41_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_72a26a41(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = PlayerCharacter_lambda_72a26a41_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_72a26a41(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_72a26a41

// @f4 0x140ed5330  shared/animation/IAnimationGraphManagerHolder.h:122
namespace ns_IAnimationGraphManagerHolder_VisitActiveGraph {
// IAnimationGraphManagerHolder_VisitActiveGraph: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_VisitActiveGraph_ResetGraphJigglerModifiersFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_VisitActiveGraph_ResetGraphJigglerModifiersFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_VisitActiveGraph(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_VisitActiveGraph(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_VisitActiveGraph_ResetGraphJigglerModifiersFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_VisitActiveGraph

// @f4 0x140ed53b0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_ctor {
class BSTEventSourceBSMovementDataChangedEvent;  // BSTEventSource<BSMovementDataChangedEvent>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTEventSource<BSMovementDataChangedEvent>*>: a BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>.
class BSTEventSourceBSMovementDataChangedEventPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTEventSourceBSMovementDataChangedEventPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTEventSourceBSMovementDataChangedEventPtrScrapArray* BSTEventSourceBSMovementDataChangedEventPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(BSTEventSourceBSMovementDataChangedEvent*));
    return this;
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_ctor

// @f4 0x140ed5420  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTEventSource_BSTransformDeltaEvent_ctor {
class BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTEventSource<BSTransformDeltaEvent>*>: a BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>.
class BSTEventSourceBSTransformDeltaEventPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTEventSourceBSTransformDeltaEventPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTEventSourceBSTransformDeltaEventPtrScrapArray* BSTEventSourceBSTransformDeltaEventPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(BSTEventSourceBSTransformDeltaEvent*));
    return this;
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSTransformDeltaEvent_ctor

// @f4 0x140ed5490  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_TESQuestTarget_ctor {
class TESQuestTarget;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<TESQuestTarget*>: a BSTArray<TESQuestTarget*, BSScrapArrayAllocator>.
class TESQuestTargetPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    TESQuestTargetPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESQuestTargetPtrScrapArray* TESQuestTargetPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(TESQuestTarget*));
    return this;
}
}   // namespace ns_BSScrapArray_TESQuestTarget_ctor

// @f4 0x140ed5500  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSBehaviorRootData_ctor_PlayerCharacter {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BGSBehaviorRootData_ctor_PlayerCharacter(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BGSBehaviorRootData_ctor_PlayerCharacter

// @f4 0x140ed5530  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerXRawChannel {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerXRawChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerXRawChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerXRawChannel

// @f4 0x140ed5590  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerXSmoothedChannel {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x18];
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_PlayerControllerXSmoothedChannel_BSAnimationGraphChannel[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_PlayerControllerXSmoothedChannel[];
void PlayerControllerXSmoothedChannel_Actor_float_ctor(void*);
void BSFixedString_ctor_2(void*, void*, void*, void*);

void* BSTAnimationGraphDataChannel_ctor_PlayerControllerXSmoothedChannel(Object* arChannelName, void* arObject, void* arInitialVal, Object2* apArg1)
{
    arChannelName->m8 = 0;
    (&arChannelName->m0)[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_ctor_2(&arChannelName->m10, arObject, arInitialVal, apArg1);
    arChannelName->m18 = 0;
    PlayerControllerXSmoothedChannel_Actor_float_ctor(&arChannelName->m20);
    arChannelName->m40 = arInitialVal;
    arChannelName->m0 = BSTAnimationGraphDataChannel_vftable_PlayerControllerXSmoothedChannel_BSAnimationGraphChannel;
    arChannelName->m20 = BSTAnimationGraphDataChannel_vftable_PlayerControllerXSmoothedChannel;
    arChannelName->m18 = apArg1->m0;
    return arChannelName;
}
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerXSmoothedChannel

// @f4 0x140ed5680  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerYRawChannel {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class PlayerControllerYRawChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, PlayerControllerYRawChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerYRawChannel

// @f4 0x140ed56e0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerYSmoothedChannel {
// The smoothed channel constructed inside the data channel.  src: RTTI
struct SmoothedChannel {
    void* vtbl;      // 0x00
    void* field08;   // 0x08
    uint32_t field10;// 0x10
    float field14;   // 0x14
    float field18;   // 0x18
    float field1c;   // 0x1c
};

// A channel of an animation graph: its vtable, the cached name and the smoothed channel.  src: RTTI
struct AnimationGraphDataChannel {
    void* vtbl;                    // 0x00
    uint32_t field08;              // 0x08
    void* name;                    // 0x10  BSFixedString
    uint32_t field18;              // 0x18
    SmoothedChannel smoothed;      // 0x20
    void* owner;                   // 0x40
};

extern "C" void* BSAnimationGraphChannel_vftable;  // ??_7BSAnimationGraphChannel@@6B@
extern "C" void* BSTAnimationGraphDataChannel_vftable_PlayerControllerYSmoothedChannel_BSAnimationGraphChannel;  // ??_7?$BSTAnimationGraphDataChannel@VActor@@MVPlayerControllerYSmoothedChannel@@@@6B@
extern "C" void* BSTAnimationGraphDataChannel_vftable_PlayerControllerYSmoothedChannel;  // ??_7?$BSTAnimationGraphDataChannel@...+...@@6B?$PlayerControllerYSmoothedChannel...
extern "C" void BSFixedString_ctor_2(void* dst, const void* src);   // BSFixedString copy constructor
extern "C" void PlayerControllerYSmoothedChannel_Actor_float_ctor(SmoothedChannel* channel);      // PlayerControllerYSmoothedChannel constructor

// Builds a smoothed animation graph data channel.  src: RTTI
AnimationGraphDataChannel* BSTAnimationGraphDataChannel_ctor_PlayerControllerYSmoothedChannel(AnimationGraphDataChannel* self, const void* arChannelName,
                                         void* arObject, const uint32_t* arInitialVal)
{
    void** vt = &self->vtbl;
    self->field08 = 0;
    *vt = &BSAnimationGraphChannel_vftable;
    BSFixedString_ctor_2(&self->name, arChannelName);
    self->field18 = 0;
    PlayerControllerYSmoothedChannel_Actor_float_ctor(&self->smoothed);
    self->owner = arObject;
    self->vtbl = &BSTAnimationGraphDataChannel_vftable_PlayerControllerYSmoothedChannel_BSAnimationGraphChannel;
    self->smoothed.vtbl = &BSTAnimationGraphDataChannel_vftable_PlayerControllerYSmoothedChannel;
    self->field18 = *arInitialVal;
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerControllerYSmoothedChannel

// @f4 0x140ed5840  bsanimation/BSAnimationGraphChannel.h:109
#pragma push_macro("BSTAnimationGraphDataChannel_ctor_PlayerFirstSpeedSmoothedChannel")
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerFirstSpeedSmoothedChannel {
// addr: 0x140ed5840
// src: PC_PDB_2019 0x140ed5840
// src: public symbol name, PC_PDB_2019 0x140ed5840


class BSFixedString // size 0x8
{
public:
    BSFixedString(const BSFixedString& arOther) throw();
    ~BSFixedString() throw();

    void* pData;
};

// BSIntrusiveRefCounted
struct LocalBSIntrusiveRefCounted
{
    LocalBSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

class BSAnimationGraphChannel : public LocalBSIntrusiveRefCounted
{
public:
    BSAnimationGraphChannel(const BSFixedString& arChannelName) : ChannelName(arChannelName), iValue(0) {}
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(bool abForce) = 0;
    virtual void ResetImpl() = 0;

    BSFixedString ChannelName;
    int32_t iValue;
};

template <class T, class Val>
class PlayerFirstSpeedSmoothedChannel // size 0x28
{
public:
    PlayerFirstSpeedSmoothedChannel() throw();
    virtual ~PlayerFirstSpeedSmoothedChannel();

    uint8_t pad08[0x20];
};

template <class T, class Val, template <class, class> class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public Channel<T, Val>
{
public:
    BSTAnimationGraphDataChannel(const BSFixedString& arChannelName, const T& arObject, const Val& arInitialVal);
    virtual ~BSTAnimationGraphDataChannel();
    virtual void PollChannelUpdateImpl(bool abForce);
    virtual void ResetImpl();

    const T& rotObject;
};

typedef BSTAnimationGraphDataChannel<Actor, float, PlayerFirstSpeedSmoothedChannel> PlayerFirstSpeedChannel;

#define BSTAnimationGraphDataChannel_ctor_PlayerFirstSpeedSmoothedChannel BSTAnimationGraphDataChannel

template <>
PlayerFirstSpeedChannel::BSTAnimationGraphDataChannel_ctor_PlayerFirstSpeedSmoothedChannel(const BSFixedString& arChannelName, const Actor& arObject, const float& arInitialVal)
    : BSAnimationGraphChannel(arChannelName), rotObject(arObject)
{
    iValue = *(const int32_t*)&arInitialVal;
}
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerFirstSpeedSmoothedChannel
#pragma pop_macro("BSTAnimationGraphDataChannel_ctor_PlayerFirstSpeedSmoothedChannel")

// @f4 0x140ed58c0  bsanimation/BSAnimationGraphChannel.h:109
namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerPitchDeltaSmoothedChannel {
// src: RTTI (vtable symbol names these classes)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& copy);
    void* data;
};


// src: RTTI
struct BSAnimationGraphChannelData {
    BSAnimationGraphChannelData() : field8(0) {}
    uint32_t field8;
};

// src: RTTI
class BSAnimationGraphChannel : public BSAnimationGraphChannelData {
public:
    BSAnimationGraphChannel(const BSFixedString& name) : name(name), iValue(0) {}
    virtual void ChannelVirtual() {}
    virtual void SmoothedVirtual() {}

    BSFixedString name;
    uint32_t iValue;
};

// src: RTTI
template <class T, class U>
class PlayerPitchDeltaSmoothedChannel {
public:
    PlayerPitchDeltaSmoothedChannel();
    virtual void SmoothedVirtual() {}
    void* data[3];
};

// src: RTTI
template <class T1, class T2, template <class, class> class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public Channel<T1, T2> {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, void* field40, const uint32_t* value);
    virtual void ChannelVirtual() {}
    virtual void SmoothedVirtual() {}

    void* field40;
};

// src: RTTI
template <class T1, class T2, template <class, class> class Channel>
BSTAnimationGraphDataChannel<T1, T2, Channel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, void* a_field40, const uint32_t* a_value)
    : BSAnimationGraphChannel(name),
      Channel<T1, T2>(),
      field40(a_field40)
{
    this->iValue = *a_value;
}

template class BSTAnimationGraphDataChannel<Actor, float, PlayerPitchDeltaSmoothedChannel>;
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_PlayerPitchDeltaSmoothedChannel

// @f4 0x140ed5940  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5960  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5980  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BobbleheadCollected {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BobbleheadCollected(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BobbleheadCollected

// @f4 0x140ed59a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed59c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed59e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5a00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5a20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CustomMarkerUpdate {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_CustomMarkerUpdate(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_CustomMarkerUpdate

// @f4 0x140ed5a40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5a60  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5a80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5aa0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_FirstThirdPersonSwitch {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_FirstThirdPersonSwitch(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_FirstThirdPersonSwitch

// @f4 0x140ed5ac0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_FusionCoreConsumed {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_FusionCoreConsumed(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_FusionCoreConsumed

// @f4 0x140ed5ae0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5b00  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HolotapeStateChanged {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
};


ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);

struct Array
{
    ArrayStorage storage;
    ArrayCount count;

    Array* BSTArray_ctor_HolotapeStateChanged();
};

Array* Array::BSTArray_ctor_HolotapeStateChanged()
{
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&count);
    return this;
}
}   // namespace ns_BSTArray_ctor_HolotapeStateChanged

// @f4 0x140ed5b20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5b40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5b60  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5b80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5ba0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5bc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5be0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5c00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5c20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_LocationMarkerArrayUpdate {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_LocationMarkerArrayUpdate(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_LocationMarkerArrayUpdate

// @f4 0x140ed5c40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5c60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_MysteriousStrangerVisits {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_MysteriousStrangerVisits(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_MysteriousStrangerVisits

// @f4 0x140ed5c80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlayerActiveEffectChanged {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerActiveEffectChanged(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerActiveEffectChanged

// @f4 0x140ed5ca0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5cc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlayerCharacterQuestEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacterQuestEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacterQuestEvent

// @f4 0x140ed5ce0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlayerDifficultySettingChanged {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerDifficultySettingChanged(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerDifficultySettingChanged

// @f4 0x140ed5d00  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlayerInDialogueChanged {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerInDialogueChanged(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerInDialogueChanged

// @f4 0x140ed5d20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlayerLifeStateChanged {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerLifeStateChanged(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerLifeStateChanged

// @f4 0x140ed5d40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5d60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_RelationshipChange {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_RelationshipChange(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_RelationshipChange

// @f4 0x140ed5d80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5da0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5dc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_SpeechChallengeSucceeded {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_SpeechChallengeSucceeded(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_SpeechChallengeSucceeded

// @f4 0x140ed5de0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5e00  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TravelMarkerStateChange {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TravelMarkerStateChange(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TravelMarkerStateChange

// @f4 0x140ed5e20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5e40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5e60  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSTEventSource {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSTArray_ctor_BSTEventSource(ScrapArray* array, uint32_t aiReserveSize)
{
    array->allocator.pScrapHeap = 0;
    array->allocator.pBuffer = 0;
    array->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTEventSource

// @f4 0x140ed5ed0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_ctor {
class BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>
class BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray* BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(BSTEventSourceBSTransformDeltaEvent*));
    return this;
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_ctor

// @f4 0x140ed5f40  bscore/BSTArray.inl:43
namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5f60  bscore/BSTArray.inl:43
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_ctor

// @f4 0x140ed5f90  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5fb0  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_ctor {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSTArray_TESQuestTarget_BSScrapArrayAllocator_ctor(ScrapArray* array, uint32_t aiReserveSize)
{
    array->allocator.pScrapHeap = 0;
    array->allocator.pBuffer = 0;
    array->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_ctor

// @f4 0x140ed6020  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_ctor

// @f4 0x140ed6040  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlayerCharacter {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter

// @f4 0x140ed6060  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_ctor

// @f4 0x140ed6080  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_ctor

// @f4 0x140ed60a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_ctor_PlayerCharacter {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_ctor_PlayerCharacter(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_ctor_PlayerCharacter

// @f4 0x140ed60d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSPointerHandle_Projectile {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSPointerHandle_Projectile(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSPointerHandle_Projectile

// @f4 0x140ed60f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_ctor

// @f4 0x140ed6860  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_VatsEffectTarget {
void BSTScatterTableBase_ctor_VatsEffectTarget(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_VatsEffectTarget(void* apThis)
{
	BSTScatterTableBase_ctor_VatsEffectTarget(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_VatsEffectTarget

// @f4 0x140ed68b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BGSActorCellEvent_ctor {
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
struct LockedLists140ED68B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED68B0();
};

// Starts unlocked with empty lists.
LockedLists140ED68B0::LockedLists140ED68B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BGSActorCellEvent_ctor

// @f4 0x140ed6920  bscore/bstevent.h:126
namespace ns_BSTEventSource_BGSActorDeathEvent_ctor {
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
struct LockedLists140ED6920 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6920();
};

// Starts unlocked with empty lists.
LockedLists140ED6920::LockedLists140ED6920() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BGSActorDeathEvent_ctor

// @f4 0x140ed6990  bscore/bstevent.h:126
namespace ns_BSTEventSource_BobbleheadCollected_Event_ctor {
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
struct LockedLists140ED6990 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6990();
};

// Starts unlocked with empty lists.
LockedLists140ED6990::LockedLists140ED6990() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BobbleheadCollected_Event_ctor

// @f4 0x140ed6a00  bscore/bstevent.h:126
namespace ns_BSTEventSource_Bounty_Event_ctor {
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
struct LockedLists140ED6A00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6A00();
};

// Starts unlocked with empty lists.
LockedLists140ED6A00::LockedLists140ED6A00() : flag(false)
{
}
}   // namespace ns_BSTEventSource_Bounty_Event_ctor

// @f4 0x140ed6a70  bscore/bstevent.h:126
namespace ns_BSTEventSource_ChestLooted_Event_ctor {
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
struct LockedLists140ED6A70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6A70();
};

// Starts unlocked with empty lists.
LockedLists140ED6A70::LockedLists140ED6A70() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ChestLooted_Event_ctor

// @f4 0x140ed6ae0  bscore/bstevent.h:126
namespace ns_BSTEventSource_CorpseEaten_Event_ctor {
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
struct LockedLists140ED6AE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6AE0();
};

// Starts unlocked with empty lists.
LockedLists140ED6AE0::LockedLists140ED6AE0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_CorpseEaten_Event_ctor

// @f4 0x140ed6b50  bscore/bstevent.h:126
namespace ns_BSTEventSource_CriticalHitEvent_Event_ctor {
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
struct LockedLists140ED6B50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6B50();
};

// Starts unlocked with empty lists.
LockedLists140ED6B50::LockedLists140ED6B50() : flag(false)
{
}
}   // namespace ns_BSTEventSource_CriticalHitEvent_Event_ctor

// @f4 0x140ed6bc0  bscore/bstevent.h:126
namespace ns_BSTEventSource_CustomMarkerUpdate_Event_ctor {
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
struct LockedLists140ED6BC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6BC0();
};

// Starts unlocked with empty lists.
LockedLists140ED6BC0::LockedLists140ED6BC0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_CustomMarkerUpdate_Event_ctor

// @f4 0x140ed6c30  bscore/bstevent.h:126
namespace ns_BSTEventSource_DaysJailed_Event_ctor {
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
struct LockedLists140ED6C30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6C30();
};

// Starts unlocked with empty lists.
LockedLists140ED6C30::LockedLists140ED6C30() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DaysJailed_Event_ctor

// @f4 0x140ed6ca0  bscore/bstevent.h:126
namespace ns_BSTEventSource_FatmanDeaths_Event_ctor {
// BSTEventSource_FatmanDeaths_Event_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_FatmanDeaths_Event_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_FatmanDeaths_Event_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_FatmanDeaths_Event_ctor

// @f4 0x140ed6d10  bscore/bstevent.h:126
namespace ns_BSTEventSource_FinePaid_Event_ctor {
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
struct LockedLists140ED6D10 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6D10();
};

// Starts unlocked with empty lists.
LockedLists140ED6D10::LockedLists140ED6D10() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FinePaid_Event_ctor

// @f4 0x140ed6d80  bscore/bstevent.h:126
namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_ctor {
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
struct LockedLists140ED6D80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6D80();
};

// Starts unlocked with empty lists.
LockedLists140ED6D80::LockedLists140ED6D80() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_ctor

// @f4 0x140ed6df0  bscore/bstevent.h:126
namespace ns_BSTEventSource_FusionCoreConsumed_Event_ctor {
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
struct LockedLists140ED6DF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6DF0();
};

// Starts unlocked with empty lists.
LockedLists140ED6DF0::LockedLists140ED6DF0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FusionCoreConsumed_Event_ctor

// @f4 0x140ed6e60  bscore/bstevent.h:126
namespace ns_BSTEventSource_FusionCoreEjected_Event_ctor {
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
struct LockedLists140ED6E60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6E60();
};

// Starts unlocked with empty lists.
LockedLists140ED6E60::LockedLists140ED6E60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FusionCoreEjected_Event_ctor

// @f4 0x140ed6ed0  bscore/bstevent.h:126
namespace ns_BSTEventSource_HolotapeStateChanged_Event_ctor {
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
struct LockedLists140ED6ED0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6ED0();
};

// Starts unlocked with empty lists.
LockedLists140ED6ED0::LockedLists140ED6ED0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HolotapeStateChanged_Event_ctor

// @f4 0x140ed6f40  bscore/bstevent.h:126
namespace ns_BSTEventSource_InvestmentMade_Event_ctor {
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
struct LockedLists140ED6F40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6F40();
};

// Starts unlocked with empty lists.
LockedLists140ED6F40::LockedLists140ED6F40() : flag(false)
{
}
}   // namespace ns_BSTEventSource_InvestmentMade_Event_ctor

// @f4 0x140ed6fb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ItemCrafted_Event_ctor {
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
struct LockedLists140ED6FB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6FB0();
};

// Starts unlocked with empty lists.
LockedLists140ED6FB0::LockedLists140ED6FB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ItemCrafted_Event_ctor

// @f4 0x140ed7020  bscore/bstevent.h:126
namespace ns_BSTEventSource_ItemPickpocketed_Event_ctor {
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
struct LockedLists140ED7020 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7020();
};

// Starts unlocked with empty lists.
LockedLists140ED7020::LockedLists140ED7020() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ItemPickpocketed_Event_ctor

// @f4 0x140ed7090  bscore/bstevent.h:126
namespace ns_BSTEventSource_ItemSteal_Event_ctor {
// BSTEventSource_ItemSteal_Event_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_ItemSteal_Event_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_ItemSteal_Event_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_ItemSteal_Event_ctor

// @f4 0x140ed7100  bscore/bstevent.h:126
namespace ns_BSTEventSource_JailEscape_Event_ctor {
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
struct LockedLists140ED7100 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7100();
};

// Starts unlocked with empty lists.
LockedLists140ED7100::LockedLists140ED7100() : flag(false)
{
}
}   // namespace ns_BSTEventSource_JailEscape_Event_ctor

// @f4 0x140ed7170  bscore/bstevent.h:126
namespace ns_BSTEventSource_Jailing_Event_ctor {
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
struct LockedLists140ED7170 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7170();
};

// Starts unlocked with empty lists.
LockedLists140ED7170::LockedLists140ED7170() : flag(false)
{
}
}   // namespace ns_BSTEventSource_Jailing_Event_ctor

// @f4 0x140ed71e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_JunkItemFound_Event_ctor {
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
struct LockedLists140ED71E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED71E0();
};

// Starts unlocked with empty lists.
LockedLists140ED71E0::LockedLists140ED71E0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_JunkItemFound_Event_ctor

// @f4 0x140ed7250  bscore/bstevent.h:126
namespace ns_BSTEventSource_LevelIncrease_Event_ctor {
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
struct LockedLists140ED7250 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7250();
};

// Starts unlocked with empty lists.
LockedLists140ED7250::LockedLists140ED7250() : flag(false)
{
}
}   // namespace ns_BSTEventSource_LevelIncrease_Event_ctor

// @f4 0x140ed72c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_ctor {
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
struct LockedLists140ED72C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED72C0();
};

// Starts unlocked with empty lists.
LockedLists140ED72C0::LockedLists140ED72C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_ctor

// @f4 0x140ed7330  bscore/bstevent.h:126
namespace ns_BSTEventSource_MineDisarmed_Event_ctor {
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
struct LockedLists140ED7330 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7330();
};

// Starts unlocked with empty lists.
LockedLists140ED7330::LockedLists140ED7330() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MineDisarmed_Event_ctor

// @f4 0x140ed73a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_ctor {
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
struct LockedLists140ED73A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED73A0();
};

// Starts unlocked with empty lists.
LockedLists140ED73A0::LockedLists140ED73A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_ctor

// @f4 0x140ed7410  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_ctor {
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
struct LockedLists140ED7410 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7410();
};

// Starts unlocked with empty lists.
LockedLists140ED7410::LockedLists140ED7410() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_ctor

// @f4 0x140ed7480  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerAddicted_Event_ctor {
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
struct LockedLists140ED7480 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7480();
};

// Starts unlocked with empty lists.
LockedLists140ED7480::LockedLists140ED7480() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerAddicted_Event_ctor

// @f4 0x140ed74f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_ctor {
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
struct LockedLists140ED74F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED74F0();
};

// Starts unlocked with empty lists.
LockedLists140ED74F0::LockedLists140ED74F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_ctor

// @f4 0x140ed7560  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_ctor {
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
struct LockedLists140ED7560 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7560();
};

// Starts unlocked with empty lists.
LockedLists140ED7560::LockedLists140ED7560() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_ctor

// @f4 0x140ed75d0  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_ctor {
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
struct LockedLists140ED75D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED75D0();
};

// Starts unlocked with empty lists.
LockedLists140ED75D0::LockedLists140ED75D0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_ctor

// @f4 0x140ed7640  bscore/bstevent.h:126
namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_ctor {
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
struct LockedLists140ED7640 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7640();
};

// Starts unlocked with empty lists.
LockedLists140ED7640::LockedLists140ED7640() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_ctor

// @f4 0x140ed76b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_PoisonedWeapon_Event_ctor {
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
struct LockedLists140ED76B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED76B0();
};

// Starts unlocked with empty lists.
LockedLists140ED76B0::LockedLists140ED76B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PoisonedWeapon_Event_ctor

// @f4 0x140ed7720  bscore/bstevent.h:126
namespace ns_BSTEventSource_RelationshipChange_Event_ctor {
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
struct LockedLists140ED7720 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7720();
};

// Starts unlocked with empty lists.
LockedLists140ED7720::LockedLists140ED7720() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RelationshipChange_Event_ctor

// @f4 0x140ed7790  bscore/bstevent.h:126
namespace ns_BSTEventSource_RicochetHit_Event_ctor {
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
struct LockedLists140ED7790 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7790();
};

// Starts unlocked with empty lists.
LockedLists140ED7790::LockedLists140ED7790() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RicochetHit_Event_ctor

// @f4 0x140ed7800  bscore/bstevent.h:126
namespace ns_BSTEventSource_SandmanKill_Event_ctor {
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
struct LockedLists140ED7800 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7800();
};

// Starts unlocked with empty lists.
LockedLists140ED7800::LockedLists140ED7800() : flag(false)
{
}
}   // namespace ns_BSTEventSource_SandmanKill_Event_ctor

// @f4 0x140ed7870  bscore/bstevent.h:126
namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_ctor {
// BSTEventSource_SpeechChallengeSucceeded_Event_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_SpeechChallengeSucceeded_Event_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_SpeechChallengeSucceeded_Event_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_ctor

// @f4 0x140ed78e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_TerminalHacked_Event_ctor {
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
struct LockedLists140ED78E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED78E0();
};

// Starts unlocked with empty lists.
LockedLists140ED78E0::LockedLists140ED78E0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TerminalHacked_Event_ctor

// @f4 0x140ed7950  bscore/bstevent.h:126
namespace ns_BSTEventSource_TravelMarkerStateChange_Event_ctor {
// BSTEventSource_TravelMarkerStateChange_Event_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_TravelMarkerStateChange_Event_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_TravelMarkerStateChange_Event_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_TravelMarkerStateChange_Event_ctor

// @f4 0x140ed79c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_WeaponAttack_Event_ctor {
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
struct LockedLists140ED79C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED79C0();
};

// Starts unlocked with empty lists.
LockedLists140ED79C0::LockedLists140ED79C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_WeaponAttack_Event_ctor

// @f4 0x140ed7a30  bscore/bstevent.h:126
namespace ns_BSTEventSource_PositionPlayerEvent_ctor {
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
struct LockedLists140ED7A30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7A30();
};

// Starts unlocked with empty lists.
LockedLists140ED7A30::LockedLists140ED7A30() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PositionPlayerEvent_ctor

// @f4 0x140ed7c20  bscore/bsthashmap.h:153
void BSTScatterTableBase_ctor_VatsEffectTarget(void*);

void* BSTHashMapBase_ctor_VatsEffectTarget(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_VatsEffectTarget(ptr);
    return apArg1;
}

// @f4 0x140ed7de0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_VatsEffectTarget {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_6;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_6),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_VatsEffectTarget

// @f4 0x140ed8210  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_VatsEffectTarget {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_VatsEffectTarget(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_VatsEffectTarget

// @f4 0x140ed8250  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_ctor_VatsEffectTarget {
void BSTScatterTableBase_ctor_VatsEffectTarget(void*);

void* BSTScrapHashMap_ctor_VatsEffectTarget(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_VatsEffectTarget(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_VatsEffectTarget

// @f4 0x140ed8270  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_MagicItem_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_MagicItem_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_MagicItem_4_ctor

// @f4 0x140ed8380  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ctor {
// addr: 0x140ed8400
// src: public symbol PC_PDB_2019 0x140ed8400
// BSTValueEventSource<PlayerCommandTypeEvent>::BSTValueEventSource<PlayerCommandTypeEvent>(arValue)

struct LocalEventSource;

extern "C" {
extern LocalEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAutoAimActorEvent[];
extern void* BSTValueEventSource_PlayerAutoAimActorEvent_vftable[];
}

// BSTGlobalEvent::EventSource ctor, BSTEventSource::RegisterSink, BSTValueEventSource::BroadcastEvent
extern LocalEventSource* BSTGlobalEvent_EventSource_ctor_PlayerAutoAimActorEvent(void* self, void* arg);
extern void BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent_RegisterSink(void* source, void* sink);
extern void BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(void* self);

enum COMMAND_TYPE {
    COMMAND_TYPE_NONE = 0
};

template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

struct LocalBSTValueEventSource {
    void** vtable;
    BSTOptional<COMMAND_TYPE> Option;
    BSSpinLock DataLock;
};

LocalBSTValueEventSource* BSTValueEventSource_PlayerAutoAimActorEvent_ctor(LocalBSTValueEventSource* self, const COMMAND_TYPE& arValue) {
    self->vtable = BSTValueEventSource_PlayerAutoAimActorEvent_vftable;
    BSTOptional<COMMAND_TYPE>& option = self->Option;
    option.hasValue = false;
    option.value = arValue;
    option.hasValue = true;
    self->DataLock.owningThread = 0;
    self->DataLock.lockCount = 0;
    self->DataLock;
    LocalEventSource* source = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_PlayerAutoAimActorEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAutoAimActorEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent = source;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent_RegisterSink((char*)source + 0x10, self);
    BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(self);
    return self;
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ctor

// @f4 0x140ed8400  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ctor {
// addr: 0x140ed8400
// src: public symbol PC_PDB_2019 0x140ed8400
// BSTValueEventSource<PlayerCommandTypeEvent>::BSTValueEventSource<PlayerCommandTypeEvent>(arValue)

struct LocalEventSource;

extern "C" {
extern LocalEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent[];
extern void* BSTValueEventSource_PlayerCommandTypeEvent_vftable[];
}

// BSTGlobalEvent::EventSource ctor, BSTEventSource::RegisterSink, BSTValueEventSource::BroadcastEvent
extern LocalEventSource* BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(void* self, void* arg);
extern void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink(void* source, void* sink);
extern void BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(void* self);

enum COMMAND_TYPE {
    COMMAND_TYPE_NONE = 0
};

template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

struct LocalBSTValueEventSource {
    void** vtable;
    BSTOptional<COMMAND_TYPE> Option;
    BSSpinLock DataLock;
};

LocalBSTValueEventSource* BSTValueEventSource_PlayerCommandTypeEvent_ctor(LocalBSTValueEventSource* self, const COMMAND_TYPE& arValue) {
    self->vtable = BSTValueEventSource_PlayerCommandTypeEvent_vftable;
    BSTOptional<COMMAND_TYPE>& option = self->Option;
    option.hasValue = false;
    option.value = arValue;
    option.hasValue = true;
    self->DataLock.owningThread = 0;
    self->DataLock.lockCount = 0;
    self->DataLock;
    LocalEventSource* source = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = source;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink((char*)source + 0x10, self);
    BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(self);
    return self;
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ctor

// @f4 0x140ed84f0  gamebryo/corelibs/nimain/nitmap.h:66
namespace ns_NiTMap_unsigned_int_unsigned_char_ctor {
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@IE@@6B@)
template <>
NiTMap<unsigned int, unsigned char>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char> >, unsigned int, unsigned char>(hashSize)
{
}
}   // namespace ns_NiTMap_unsigned_int_unsigned_char_ctor

// @f4 0x140ed8550  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_ctor_uchar {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_uchar;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_uchar(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_uchar(unsigned int uiHashSize)
{
    this->bucketCount = uiHashSize;
    this->vtable = &NiTMapBase_vftable_uchar;
    this->size = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_uchar

// @f4 0x140ed8660  game/ai/PlayerCharacter.cpp:7426
namespace ns_CheckForQuestTargetsUpdateFunctor_ctor {
class TESObjectREFR;
void ConditionCheckParams_ctor_TESCondition(void* self) throw();

struct CheckForQuestTargetsUpdateFunctor
{
    void* pMovingRef;       // 0x00
    uint32_t eResult;     // 0x08
    uint32_t pad0c;
    char member[0x20];  // 0x10
};

CheckForQuestTargetsUpdateFunctor* CheckForQuestTargetsUpdateFunctor_ctor(CheckForQuestTargetsUpdateFunctor* self, TESObjectREFR* apCheckRef)
{
    self->pMovingRef = apCheckRef;
    ConditionCheckParams_ctor_TESCondition(&self->member);
    self->eResult = self->pMovingRef != 0;
    return self;
}
}   // namespace ns_CheckForQuestTargetsUpdateFunctor_ctor

// @f4 0x140ed8d00  shared/misc/handletypes.h:126
namespace ns_HandleDetail_AsKeyStorage_dtor_VatsEffectTarget {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct VatsEffectTarget {
    volatile long refCount;
};

void VatsEffectTarget_dtor(VatsEffectTarget* data);

struct RefHolder {
    uint64_t unk00;
    VatsEffectTarget* data;
};

void HandleDetail_AsKeyStorage_dtor_VatsEffectTarget(RefHolder* holder)
{
    VatsEffectTarget* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        VatsEffectTarget_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_VatsEffectTarget

// @f4 0x140ed8d60
namespace ns_BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_dtor

// @f4 0x140ed8d90
namespace ns_BSScrapArray_BSTEventSource_BSTransformDeltaEvent_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTEventSource_BSTransformDeltaEvent_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTEventSource_BSTransformDeltaEvent_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSTransformDeltaEvent_dtor

// @f4 0x140ed8dc0
namespace ns_BSScrapArray_TESQuestTarget_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_TESQuestTarget_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_TESQuestTarget_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_TESQuestTarget_dtor

// @f4 0x140ed8e10
namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerControllerXSmoothedChannel {
extern "C" {
    void PlayerControllerXSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_dtor_PlayerControllerXSmoothedChannel(void* param) {
    PlayerControllerXSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerControllerXSmoothedChannel

// @f4 0x140ed8e80
namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerControllerYSmoothedChannel {
extern "C" {
    void PlayerControllerYSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_dtor_PlayerControllerYSmoothedChannel(void* param) {
    PlayerControllerYSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerControllerYSmoothedChannel

// @f4 0x140ed8ef0
namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerFirstSpeedSmoothedChannel {
extern "C" {
    void PlayerFirstSpeedSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_dtor_PlayerFirstSpeedSmoothedChannel(void* param) {
    PlayerFirstSpeedSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerFirstSpeedSmoothedChannel

// @f4 0x140ed8f20
namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerPitchDeltaSmoothedChannel {
extern const unsigned char BSAnimationGraphChannel_vftable[];

extern "C" void PlayerPitchDeltaSmoothedChannel_Actor_float_dtor(void* pChannel);
extern "C" void BSFixedString_dtor(void* pString);

struct PlayerPitchDeltaChannel {
	char data[8];
};

struct AnimGraphDataChannel {
	void* vftable;
	char reserved08[8];
	BSFixedString channelName;
	char reserved18[8];
	PlayerPitchDeltaChannel pitchDelta;
};

// BSTAnimationGraphDataChannel<Actor,float,PlayerPitchDeltaSmoothedChannel>::~BSTAnimationGraphDataChannel
// src: PDB 1.10.155
void BSTAnimationGraphDataChannel_dtor_PlayerPitchDeltaSmoothedChannel(AnimGraphDataChannel* thisChannel)
{
	PlayerPitchDeltaSmoothedChannel_Actor_float_dtor(&thisChannel->pitchDelta);
	thisChannel->vftable = (void*)BSAnimationGraphChannel_vftable;
	BSFixedString_dtor(&thisChannel->channelName);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerPitchDeltaSmoothedChannel

// @f4 0x140ed8f50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSActorCellEventPtrArray::BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ed8f90  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSActorDeathEventPtrArray::BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ed8fd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BobbleheadCollected {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BobbleheadCollected();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBobbleheadCollected_EventPtrArray::BSTArray_dtor_BobbleheadCollected()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BobbleheadCollected

// @f4 0x140ed9010  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBounty_EventPtrArray::BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9050  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkChestLooted_EventPtrArray::BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9090  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCorpseEaten_EventPtrArray::BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed90d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCriticalHitEvent_EventPtrArray::BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9110  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CustomMarkerUpdate {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_CustomMarkerUpdate();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCustomMarkerUpdate_EventPtrArray::BSTArray_dtor_CustomMarkerUpdate()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_CustomMarkerUpdate

// @f4 0x140ed9150  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDaysJailed_EventPtrArray::BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9190  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFatmanDeaths_EventPtrArray::BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed91d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFinePaid_EventPtrArray::BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9210  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_FirstThirdPersonSwitch {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_FirstThirdPersonSwitch();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::BSTArray_dtor_FirstThirdPersonSwitch()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_FirstThirdPersonSwitch

// @f4 0x140ed9250  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_FusionCoreConsumed {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_FusionCoreConsumed();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFusionCoreConsumed_EventPtrArray::BSTArray_dtor_FusionCoreConsumed()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_FusionCoreConsumed

// @f4 0x140ed9290  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFusionCoreEjected_EventPtrArray::BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed92d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HolotapeStateChanged {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HolotapeStateChanged();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHolotapeStateChanged_EventPtrArray::BSTArray_dtor_HolotapeStateChanged()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HolotapeStateChanged

// @f4 0x140ed9310  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInvestmentMade_EventPtrArray::BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9350  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkItemCrafted_EventPtrArray::BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9390  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkItemPickpocketed_EventPtrArray::BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed93d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkItemSteal_EventPtrArray::BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9410  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkJailEscape_EventPtrArray::BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9450  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkJailing_EventPtrArray::BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9490  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkJunkItemFound_EventPtrArray::BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed94d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLevelIncrease_EventPtrArray::BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9510  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_LocationMarkerArrayUpdate {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_LocationMarkerArrayUpdate();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::BSTArray_dtor_LocationMarkerArrayUpdate()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_LocationMarkerArrayUpdate

// @f4 0x140ed9550  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMineDisarmed_EventPtrArray::BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9590  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MysteriousStrangerVisits {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_MysteriousStrangerVisits();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMysteriousStrangerVisits_EventPtrArray::BSTArray_dtor_MysteriousStrangerVisits()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MysteriousStrangerVisits

// @f4 0x140ed95d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PlayerActiveEffectChanged {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerActiveEffectChanged();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::BSTArray_dtor_PlayerActiveEffectChanged()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerActiveEffectChanged

// @f4 0x140ed9610  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerAddicted_EventPtrArray::BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9650  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PlayerCharacterQuestEvent {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacterQuestEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::BSTArray_dtor_PlayerCharacterQuestEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacterQuestEvent

// @f4 0x140ed9690  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PlayerDifficultySettingChanged {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerDifficultySettingChanged();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::BSTArray_dtor_PlayerDifficultySettingChanged()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerDifficultySettingChanged

// @f4 0x140ed96d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PlayerInDialogueChanged {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerInDialogueChanged();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerInDialogueChanged_EventPtrArray::BSTArray_dtor_PlayerInDialogueChanged()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerInDialogueChanged

// @f4 0x140ed9710  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PlayerLifeStateChanged {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerLifeStateChanged();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerLifeStateChanged_EventPtrArray::BSTArray_dtor_PlayerLifeStateChanged()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerLifeStateChanged

// @f4 0x140ed9750  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPoisonedWeapon_EventPtrArray::BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9790  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_RelationshipChange {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_RelationshipChange();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRelationshipChange_EventPtrArray::BSTArray_dtor_RelationshipChange()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_RelationshipChange

// @f4 0x140ed97d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRicochetHit_EventPtrArray::BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9810  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSandmanKill_EventPtrArray::BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9850  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_SpeechChallengeSucceeded {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_SpeechChallengeSucceeded();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::BSTArray_dtor_SpeechChallengeSucceeded()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_SpeechChallengeSucceeded

// @f4 0x140ed9890  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTerminalHacked_EventPtrArray::BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed98d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TravelMarkerStateChange {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TravelMarkerStateChange();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTravelMarkerStateChange_EventPtrArray::BSTArray_dtor_TravelMarkerStateChange()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TravelMarkerStateChange

// @f4 0x140ed9910  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWeaponAttack_EventPtrArray::BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9950  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPositionPlayerEventPtrArray::BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9990  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSource {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSTEventSource();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSTEventSource()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSTEventSource

// @f4 0x140ed99c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_dtor

// @f4 0x140ed99f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_dtor {
struct ImageSpaceModifierInstanceForm;  // ImageSpaceModifierInstanceForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ImageSpaceModifierInstanceForm*, BSTArrayHeapAllocator>
struct ImageSpaceModifierInstanceFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ImageSpaceModifierInstanceFormPtrArray::BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9a30  bscore/BSTArray.inl:155
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor {
// BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x140ed9a70  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_dtor {
struct TESImageSpaceModifier;  // TESImageSpaceModifier
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESImageSpaceModifier*, BSTArrayHeapAllocator>
struct TESImageSpaceModifierPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESImageSpaceModifierPtrArray::BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9ab0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESQuestTarget_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESQuestTarget_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_dtor

// @f4 0x140ed9ae0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleIntInt;  // BSTTuple<int,int>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>
struct BSTTupleIntIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleIntIntArray::BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9b20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PlayerCharacter {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray::BSTArray_dtor_PlayerCharacter()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter

// @f4 0x140ed9b60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; uint64_t unk08; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9bd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_dtor {
struct BSTTupleNiPoint3AITimeStamp;  // BSTTuple<NiPoint3,AITimeStamp>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<NiPoint3,AITimeStamp>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleNiPoint3AITimeStampArray::BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9c10  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSPointerHandle_Projectile {
struct BSPointerHandleProjectileBSUntypedPointerHandle215;  // BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleProjectileBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSPointerHandle_Projectile();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleProjectileBSUntypedPointerHandle215Array::BSTArray_dtor_BSPointerHandle_Projectile()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSPointerHandle_Projectile

// @f4 0x140ed9c50  bscore/BSTArray.inl:155
namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_dtor {
void BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9c80  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_dtor {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSBezierCurve_SampleArray::BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_dtor

// @f4 0x140eda3a0
namespace ns_BSTEventSource_BGSActorCellEvent_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// A heap array whose elements need no destruction.
struct Array
{
    // Destructor body: frees the storage.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Lists
{
    void BSTEventSource_BGSActorCellEvent_dtor();

    uint64_t        unk00;
    Array first;  // 0x08
    Array second; // 0x20
    Array third;  // 0x38
};

// Destructor: frees the three arrays.
void Lists::BSTEventSource_BGSActorCellEvent_dtor()
{
    third.Destroy();
    second.Destroy();
    first.Destroy();
}
}   // namespace ns_BSTEventSource_BGSActorCellEvent_dtor

// @f4 0x140eda440
namespace ns_BSTEventSource_BGSActorDeathEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BGSActorDeathEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BGSActorDeathEvent_dtor

// @f4 0x140eda4e0
namespace ns_BSTEventSource_BobbleheadCollected_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BobbleheadCollected_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BobbleheadCollected_Event_dtor

// @f4 0x140eda580
namespace ns_BSTEventSource_Bounty_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_Bounty_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_Bounty_Event_dtor

// @f4 0x140eda620
namespace ns_BSTEventSource_ChestLooted_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ChestLooted_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ChestLooted_Event_dtor

// @f4 0x140eda6c0
namespace ns_BSTEventSource_CorpseEaten_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_CorpseEaten_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_CorpseEaten_Event_dtor

// @f4 0x140eda760
namespace ns_BSTEventSource_CriticalHitEvent_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_CriticalHitEvent_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_CriticalHitEvent_Event_dtor

// @f4 0x140eda800
namespace ns_BSTEventSource_CustomMarkerUpdate_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_CustomMarkerUpdate_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_CustomMarkerUpdate_Event_dtor

// @f4 0x140eda8a0
namespace ns_BSTEventSource_DaysJailed_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_DaysJailed_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_DaysJailed_Event_dtor

// @f4 0x140eda940
namespace ns_BSTEventSource_FatmanDeaths_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FatmanDeaths_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_FatmanDeaths_Event_dtor

// @f4 0x140eda9e0
namespace ns_BSTEventSource_FinePaid_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FinePaid_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_FinePaid_Event_dtor

// @f4 0x140edaa80
namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FirstThirdPersonSwitch_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_dtor

// @f4 0x140edab20
namespace ns_BSTEventSource_FusionCoreConsumed_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FusionCoreConsumed_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_FusionCoreConsumed_Event_dtor

// @f4 0x140edabc0
namespace ns_BSTEventSource_FusionCoreEjected_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FusionCoreEjected_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_FusionCoreEjected_Event_dtor

// @f4 0x140edac60
namespace ns_BSTEventSource_HolotapeStateChanged_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HolotapeStateChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_HolotapeStateChanged_Event_dtor

// @f4 0x140edad00
namespace ns_BSTEventSource_InvestmentMade_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InvestmentMade_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_InvestmentMade_Event_dtor

// @f4 0x140edada0
namespace ns_BSTEventSource_ItemCrafted_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ItemCrafted_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_ItemCrafted_Event_dtor

// @f4 0x140edae40
namespace ns_BSTEventSource_ItemPickpocketed_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ItemPickpocketed_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_ItemPickpocketed_Event_dtor

// @f4 0x140edaee0
namespace ns_BSTEventSource_ItemSteal_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ItemSteal_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_ItemSteal_Event_dtor

// @f4 0x140edaf80
namespace ns_BSTEventSource_JailEscape_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_JailEscape_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_JailEscape_Event_dtor

// @f4 0x140edb020
namespace ns_BSTEventSource_Jailing_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_Jailing_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_Jailing_Event_dtor

// @f4 0x140edb0c0
namespace ns_BSTEventSource_JunkItemFound_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_JunkItemFound_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_JunkItemFound_Event_dtor

// @f4 0x140edb160
namespace ns_BSTEventSource_LevelIncrease_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_LevelIncrease_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_LevelIncrease_Event_dtor

// @f4 0x140edb200
namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_LocationMarkerArrayUpdate_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_dtor

// @f4 0x140edb2a0
namespace ns_BSTEventSource_MineDisarmed_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MineDisarmed_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MineDisarmed_Event_dtor

// @f4 0x140edb340
namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MysteriousStrangerVisits_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_dtor

// @f4 0x140edb3e0
namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerActiveEffectChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_dtor

// @f4 0x140edb480
namespace ns_BSTEventSource_PlayerAddicted_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerAddicted_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerAddicted_Event_dtor

// @f4 0x140edb520
namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerCharacterQuestEvent_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_dtor

// @f4 0x140edb5c0
namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerDifficultySettingChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_dtor

// @f4 0x140edb660
namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerInDialogueChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_dtor

// @f4 0x140edb700
namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerLifeStateChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_dtor

// @f4 0x140edb7a0
namespace ns_BSTEventSource_PoisonedWeapon_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PoisonedWeapon_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PoisonedWeapon_Event_dtor

// @f4 0x140edb840
namespace ns_BSTEventSource_RelationshipChange_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_RelationshipChange_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_RelationshipChange_Event_dtor

// @f4 0x140edb8e0
namespace ns_BSTEventSource_RicochetHit_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_RicochetHit_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_RicochetHit_Event_dtor

// @f4 0x140edb980
namespace ns_BSTEventSource_SandmanKill_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_SandmanKill_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_SandmanKill_Event_dtor

// @f4 0x140edba20
namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_SpeechChallengeSucceeded_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_dtor

// @f4 0x140edbac0
namespace ns_BSTEventSource_TerminalHacked_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_TerminalHacked_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_TerminalHacked_Event_dtor

// @f4 0x140edbb60
namespace ns_BSTEventSource_TravelMarkerStateChange_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_TravelMarkerStateChange_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_TravelMarkerStateChange_Event_dtor

// @f4 0x140edbc00
namespace ns_BSTEventSource_WeaponAttack_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_WeaponAttack_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_WeaponAttack_Event_dtor

// @f4 0x140edbca0
namespace ns_BSTEventSource_PositionPlayerEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PositionPlayerEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PositionPlayerEvent_dtor

// @f4 0x140edbea0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SayOnceTimeStampStruct {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_SayOnceTimeStampStruct(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_SayOnceTimeStampStruct(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor_SayOnceTimeStampStruct(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_SayOnceTimeStampStruct

// @f4 0x140edbf60  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_QuestTargetArray {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_QuestTargetArray(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_QuestTargetArray(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_QuestTargetArray(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_QuestTargetArray

// @f4 0x140edc020  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CrimeGoldStruct {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_CrimeGoldStruct(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_CrimeGoldStruct(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_CrimeGoldStruct(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CrimeGoldStruct

// @f4 0x140edc0e0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_FriendshipFactionsStruct {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_FriendshipFactionsStruct(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_FriendshipFactionsStruct(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_FriendshipFactionsStruct(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_FriendshipFactionsStruct

// @f4 0x140edc1a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_StolenItemValueStruct {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_StolenItemValueStruct(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_StolenItemValueStruct(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_StolenItemValueStruct(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_StolenItemValueStruct

// @f4 0x140edc290  shared/misc/handletypes.h:144
namespace ns_BSTScatterTableDefaultKVStorage_dtor_VatsEffectTarget {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct VatsEffectTarget {
    volatile long refCount;
};

void VatsEffectTarget_dtor(VatsEffectTarget* data);

struct RefHolder {
    uint64_t unk00;
    VatsEffectTarget* data;
};

void BSTScatterTableDefaultKVStorage_dtor_VatsEffectTarget(RefHolder* holder)
{
    VatsEffectTarget* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        VatsEffectTarget_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_VatsEffectTarget

// @f4 0x140edc340  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_VatsEffectTarget {
struct VatsEffectTarget
{
    long uiRefCount;
};

struct Reference
{
    uint8_t unknown000[8];
    VatsEffectTarget* object;
    uint64_t unknown010;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedDecrement(long* addend);

void VatsEffectTarget_dtor(VatsEffectTarget* object);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_VatsEffectTarget(Reference* reference)
{
    VatsEffectTarget* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
        {
            VatsEffectTarget_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_VatsEffectTarget

// @f4 0x140edc450  bscore/BSTScatterTable.h:753
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSPointerHandle_VatsEffectTarget()
{
}

// @f4 0x140edc460  bscore/BSTScatterTable.h:753
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSTScatterTableScrapAllocator()
{
}

// @f4 0x140edc470  bscore/bstscraphashmap.h:33
namespace ns_BSTScatterTableScrapAllocator_dtor_BSTSmartPointer {
// Does nothing (an empty override or callback).
void BSTScatterTableScrapAllocator_dtor_BSTSmartPointer()
{
}
}   // namespace ns_BSTScatterTableScrapAllocator_dtor_BSTSmartPointer

// @f4 0x140edc480  bscore/bstscraphashmap.h:88
namespace ns_BSTScrapHashMap_dtor_BSTSmartPointer {
struct List
{
    void BSTScatterTableBase_KillTable_PlayerCharacter_2(void (*function)(), bool flag);
};

void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2();

struct Owner
{
    void BSTScrapHashMap_dtor_BSTSmartPointer();

    uint64_t       unk00;
    List items; // 0x08
};

// Runs the handler over the owner's items.
void Owner::BSTScrapHashMap_dtor_BSTSmartPointer()
{
    items.BSTScatterTableBase_KillTable_PlayerCharacter_2(BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2, true);
}
}   // namespace ns_BSTScrapHashMap_dtor_BSTSmartPointer

// @f4 0x140edc4a0
namespace ns_BSTSmallArray_MagicItem_4_dtor {
// The storage of a small array: inline while the top capacity bit is set, otherwise on the heap.
struct SmallArrayAllocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[0x20];
    };

    void* GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct SmallArray {
    SmallArrayAllocator allocator;
    BSTArrayBase count;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* array);

// src: reasoned name (destroys a small array of trivially destructible items)
void BSTSmallArray_MagicItem_4_dtor(SmallArray* array)
{
    if (array->allocator.GetData()) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array->allocator);
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
}
}   // namespace ns_BSTSmallArray_MagicItem_4_dtor

// @f4 0x140edc520  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_dtor {
extern "C" void* BSTValueEventSource_PlayerAutoAimActorEvent_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_PlayerAutoAimActorEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent;
extern "C" void BSTEventSource_UnregisterSink_PlayerAutoAimActorEvent(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_PlayerAutoAimActorEvent_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x4];
    FlagWrap flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VPlayerAutoAimActorEvent value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_PlayerAutoAimActorEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent) {
        BSTEventSource_UnregisterSink_PlayerAutoAimActorEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_dtor

// @f4 0x140edc5b0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_dtor {
extern "C" void* BSTValueEventSource_PlayerCommandTypeEvent_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
extern "C" void BSTEventSource_UnregisterSink_PlayerCommandTypeEvent(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x4];
    FlagWrap flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VPlayerCommandTypeEvent value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_PlayerCommandTypeEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent) {
        BSTEventSource_UnregisterSink_PlayerCommandTypeEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_dtor

// @f4 0x140edc680  gamebryo/corelibs/nimain/nitmap.inl:17
namespace ns_NiTMap_unsigned_int_unsigned_char_dtor {
// NiTMap<unsigned int, unsigned char> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_unsignedint_unsignedchar {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_unsigned_int_unsigned_char_vftable[];
extern const void* const NiTMapBase_vftable_uchar[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_uchar(NiTMap_unsignedint_unsignedchar* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTMap<unsigned int, unsigned char> (NiTMapBase destructor inlined)
void DestroyNiTMap_unsignedint_unsignedchar(NiTMap_unsignedint_unsignedchar* map)
{
    map->vtable = NiTMap_unsigned_int_unsigned_char_vftable;
    NiTMapBase_RemoveAll_uchar(map);
    map->vtable = NiTMapBase_vftable_uchar;
    NiTMapBase_RemoveAll_uchar(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_unsigned_int_unsigned_char_dtor

// @f4 0x140edc6c0  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_dtor_uchar {
void NiFree(void* p);
void NiTMapBase_RemoveAll_uchar(void* self);


template <class Alloc, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

template <class Alloc, class K, class V>
NiTMapBase<Alloc, K, V>::~NiTMapBase()
{
    NiTMapBase_RemoveAll_uchar(this);
    NiFree(m_ppkHashTable);
}

template class NiTMapBase<DFALL<NiTMapItem<uint32_t, unsigned char> >, uint32_t, unsigned char>;
}   // namespace ns_NiTMapBase_dtor_uchar

// @f4 0x140edc6f0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpBSMouseSpringAction_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBSMouseSpringAction_dtor

// @f4 0x140edc750
namespace ns_BSStreamer_BGSFormStreamer_dtor {
// BSStreamer_BGSFormStreamer_dtor: runs TESFileCollection_dtor on its part at +0x20, then BSStreamer_ScrapAllocator_Free on itself.
// src: reasoned (name unknown)
struct TESFileCollection {
    uint64_t FileA_pBuffer;  // 00

    void TESFileCollection_dtor();
};

struct BGSFormStreamer {
    uint64_t Streamer_BufferA;  // 00
    uint64_t unk08;  // 08
    uint64_t Streamer_pLoc;  // 10
    uint64_t unk18;  // 18
    TESFileCollection part;  // 20

    void BSStreamer_ScrapAllocator_Free();
    void BSStreamer_BGSFormStreamer_dtor();
};

void BGSFormStreamer::BSStreamer_BGSFormStreamer_dtor()
{
    part.TESFileCollection_dtor();
    BSStreamer_ScrapAllocator_Free();
}
}   // namespace ns_BSStreamer_BGSFormStreamer_dtor

// @f4 0x140edc770
namespace ns_BSBezierCurve_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct BSBezierCurve_dtor_Array {
    ~BSBezierCurve_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Two BSTArrays side by side.
struct BSBezierCurve {
    BSBezierCurve_dtor_Array PointsA;
    BSBezierCurve_dtor_Array SamplesA;
};

void BSBezierCurve_dtor(BSBezierCurve* pair)
{
    pair->SamplesA.~BSBezierCurve_dtor_Array();
    pair->PointsA.~BSBezierCurve_dtor_Array();
}
}   // namespace ns_BSBezierCurve_dtor

// @f4 0x140edc8c0
namespace ns_QuestTargetArray_dtor {
struct QuestTargetArray : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(QuestTargetArray* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void QuestTargetArray_dtor(QuestTargetArray* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_QuestTargetArray_dtor

// @f4 0x140edc920  bshavok/hknpBSMouseSpringAction.h:59
namespace ns_hknpBSMouseSpringAction_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSMouseSpringAction_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSMouseSpringAction_operator_new

// @f4 0x140edc960  game/ai/PlayerCharacter.h:488
namespace ns_PlayerCharacter_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void PlayerCharacter_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_PlayerCharacter_operator_delete

// @f4 0x140edc9f0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_ShaderReferenceEffect_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140edcac0
namespace ns_PLAYER_TARGET_LOC_operator_assign {
struct Data
{
    uint64_t a0, a8, a10;
    uint32_t d18, d1c, d20, d24, d28, d2c;
    uint64_t q30, q38, q40;
    uint32_t d48, d4c, d50;
    uint8_t b54, b55, b56, b57, b58;

    Data& PLAYER_TARGET_LOC_operator_assign(const Data& o);
};

Data& Data::PLAYER_TARGET_LOC_operator_assign(const Data& o)
{
    a0 = o.a0;
    a8 = o.a8;
    a10 = o.a10;
    d18 = o.d18;
    d1c = o.d1c;
    d20 = o.d20;
    d24 = o.d24;
    d28 = o.d28;
    d2c = o.d2c;
    q30 = o.q30;
    q38 = o.q38;
    q40 = o.q40;
    d48 = o.d48;
    d4c = o.d4c;
    d50 = o.d50;
    b54 = o.b54;
    b55 = o.b55;
    b56 = o.b56;
    b57 = o.b57;
    b58 = o.b58;
    return *this;
}
}   // namespace ns_PLAYER_TARGET_LOC_operator_assign

// @f4 0x140edcb50  bscore/bsstring.h:563
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_eq {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

class BSStringT_260
{
public:
    char buffer[0x108];
    char* pString;

    const char* c_str() const { return pString ? pString : ""; }
    int Compare(const char* apString) const
    {
        if (!apString)
            return pString ? 1 : 0;
        return _stricmp(c_str(), apString);
    }

    bool operator==(const BSStringT_260& arString) const;
};

bool BSStringT_260::operator==(const BSStringT_260& arString) const
{
    const char* pOther = arString.c_str();
    const char* pMine = c_str();
    int iResult;
    if (pOther)
        iResult = _stricmp(pMine, pOther);
    else
        iResult = (pString != 0);
    return iResult == 0;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_eq

// @f4 0x140edcbe0  bscore/bsstring.h:569
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_ne {
extern const char str_empty[];
template<class T,int Limit>class FixedLengthMemoryManagementPol {public:T pMemberString[Limit];};
template<class T,int Limit,template<class,int>class Policy>class BSStringT:public Policy<T,Limit> {
public:
 T* pString;unsigned short sLen,sMaxLen;
 const T* c_str()const{return pString?pString:str_empty;}
  static int CompareValues(const T* safe,const T* text,const T* current) {
  int result=0;if(text)result=_stricmp(safe,text);else result=current!=0;return result;
 }
 int Compare(const T* text)const {return CompareValues(c_str(),text,pString);}
 bool operator!=(const BSStringT&)const;
};
// src: PC_PDB_2019 0x140edcbe0
template<>
bool BSStringT<char,260,FixedLengthMemoryManagementPol>::operator!=(const BSStringT& arString)const {
 return Compare(arString.c_str())!=0;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_ne

// @f4 0x140eddd80  bscore/bsthashmap.h:435
namespace ns_BSTHashMapBase_CopyKV_operator_call_BSPointerHandle {
void BSTScatterTableBase_SetAtImpl_PlayerCharacter_4(void*);

int BSTHashMapBase_CopyKV_operator_call_BSPointerHandle(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_PlayerCharacter_4(v1);
    return BSContainer::Continue;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_BSPointerHandle

// @f4 0x140eddda0  shared/animation/animationsystemmanagerutils.h:42
namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_BSMovementDataChangedEvent {
// The object that owns the scrap array and the dirty flag.  src: reasoned name
struct ScrapOwner
{
    void* m_pScrapArray;  // 0x00
    uint8_t m_bDirty;     // 0x08
};

// The scrap entry being added.  src: reasoned name
struct ScrapEntry;

extern "C" void BSTArray_Add_BSTEventSource_BSMovementDataChangedEvent(void* scrapArray, ScrapEntry* entry);

// Adds the entry to the owner's scrap array when one was given.
// src: reasoned name
int32_t AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_BSMovementDataChangedEvent(ScrapOwner* self, ScrapEntry** aspGraph)
{
    ScrapEntry* value = *aspGraph;

    if (value != NULL)
    {
        BSTArray_Add_BSTEventSource_BSMovementDataChangedEvent(self->m_pScrapArray, value);
        self->m_bDirty = 1;
    }

    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_BSMovementDataChangedEvent

// @f4 0x140edddd0  shared/animation/animationsystemmanagerutils.h:42
namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_BSTransformDeltaEvent {
uint64_t BSTArray_Add_BSTransformDeltaEvent(uint64_t, uint64_t);

uint32_t AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_BSTransformDeltaEvent(uint64_t self, uint64_t aspGraph)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aspGraph);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    BSTArray_Add_BSTransformDeltaEvent(value2, value1);
    *reinterpret_cast<uint8_t*>(self + 0x8) = 1;
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_BSTransformDeltaEvent

// @f4 0x140edde00  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_TESQuest_QuestTargetArray_operator_call {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_TESQuest_QuestTargetArray_operator_call(Alloc* self, void* unused, Alloc* apItem)
{
    if (apItem != nullptr) {
        if (apItem->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(apItem));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apItem) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(apItem) + 0x10);
        BSTArrayHeapAllocator_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_TESQuest_QuestTargetArray_operator_call

// @f4 0x140edde70  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ResetGraphJigglerModifiersFunctor {
extern "C" void* ResetJigglerWSModifiersFunctor_vftable;
extern "C" void* BShkbAnimationGraph_GraphTypeName;
extern "C" void* BShkbAnimationGraph_GetGraphTypeImpl(void* obj);
extern "C" void BShkbUtils_GraphInspection(void* a, void* b, void* functor);

struct Cls {
    void* unk00;
};

extern "C" int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ResetGraphJigglerModifiersFunctor(Cls* self, void** other)
{
    void* p = *other;
    if (p != nullptr) {
        void* r = BShkbAnimationGraph_GetGraphTypeImpl(p);
        if (*static_cast<void**>(r) == BShkbAnimationGraph_GraphTypeName) {
            void* a = *other;
            void* b = self->unk00;
            struct {
                void* vtable;
            } functor;
            functor.vtable = &ResetJigglerWSModifiersFunctor_vftable;
            BShkbUtils_GraphInspection(b, static_cast<uint8_t*>(a) + 0x1C8, &functor);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_ResetGraphJigglerModifiersFunctor

// @f4 0x140edded0  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SetIsFirstPersonActiveVarFunctor {

class hkbFootIkDriver {
public:
    void setDisabled(hkBool disable);
};

struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

struct BShkbAnimationGraph {
    char pad0[0x220];
    hkbFootIkDriver* footIkDriver;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct FootIkDisableFunctor {
    bool* disable;
};

extern BSFixedString BShkbAnimationGraph_GraphTypeName;
const BSFixedString& BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* graph);

BSContainer::ForEachResult AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SetIsFirstPersonActiveVarFunctor(FootIkDisableFunctor* functor, BShkbAnimationGraph** aspGraph)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (*aspGraph && BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph) == BShkbAnimationGraph_GraphTypeName) {
        if ((*aspGraph)->footIkDriver)
            (*aspGraph)->footIkDriver->setDisabled(*functor->disable);
        result = BSContainer::kStop;
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SetIsFirstPersonActiveVarFunctor

// @f4 0x140eddf40  game/ai/PlayerCharacter.cpp:13524
void ActorMagicCaster_AdjustLight(void*, void*);

bool AdjustFirstPersonLightMagicCasterVisitor_operator_call(void* object, void* object2)
{
    if (object2 != 0) {
        ActorMagicCaster_AdjustLight(object2, object);
    }
    return true;
}

// @f4 0x140eddfa0  game/ai/PlayerCharacter.cpp:7432
namespace ns_CheckForQuestTargetsUpdateFunctor_operator_call {

struct ItemArray_CheckForQuestTargetsUpdateFunctor_operator_call {
    TESQuestTarget** begin() { return size == 0 ? 0 : data; }
    TESQuestTarget** end() { return size == 0 ? 0 : data + size; }

    TESQuestTarget** data;  // +0x00
    uint64_t capacity;
    uint32_t size;              // +0x10
};

struct Owner_CheckForQuestTargetsUpdateFunctor_operator_call {
    void* context;     // +0x00
    uint32_t result;   // +0x08
    uint32_t pad0c;
    uint8_t part[8];   // +0x10
};

void ConditionCheckParams_InitFromForm(void* part);
void TESQuestTarget_UpdateTargetRef(TESQuestTarget* item, void* context);

uint32_t CheckForQuestTargetsUpdateFunctor_operator_call(Owner_CheckForQuestTargetsUpdateFunctor_operator_call* owner, void* apQuest, ItemArray_CheckForQuestTargetsUpdateFunctor_operator_call* apTargetList)
{
    ConditionCheckParams_InitFromForm(owner->part);
    TESQuestTarget** it = apTargetList->begin();
    TESQuestTarget** last = apTargetList->end();
    for (; it != last; ++it) {
        TESQuestTarget* item = *it;
        if (item)
            TESQuestTarget_UpdateTargetRef(item, owner->context);
    }
    return owner->result;
}
}   // namespace ns_CheckForQuestTargetsUpdateFunctor_operator_call

// @f4 0x140ede020  game/ai/PlayerCharacter.cpp:6502
namespace ns_CheckGetMatchesPCLevelVisitor_operator_call {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

// src: reasoned
struct Extra
{
    bool NeedsUpdate() const { return (flags >> 7) & 1; }

    uint8_t  unk00[0x70];
    uint32_t flags; // 0x70
};

// src: reasoned
struct Reference
{
    Extra* Actor_GetNPC();
    void             Actor_HandleUpdatePlayerLevel();

    uint8_t           unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, Reference** reference); // looks a handle up

// src: reasoned
struct Visitor
{
    int32_t CheckGetMatchesPCLevelVisitor_operator_call(const uint32_t* handle);
};

// Updates the handle's reference when its flag 0x80 is set. Always continues.
int32_t Visitor::CheckGetMatchesPCLevelVisitor_operator_call(const uint32_t* arHandle)
{
    Reference* spactor = NULL;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, &spactor);
    Reference* reference = spactor;
    if (reference)
    {
        Extra* extra = reference->Actor_GetNPC();
        if (extra && extra->NeedsUpdate())
        {
            reference->Actor_HandleUpdatePlayerLevel();
        }
        BSHandleRefObject* counted = &reference->handleRef;
        if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
        {
            counted->DeleteThis();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CheckGetMatchesPCLevelVisitor_operator_call

// @f4 0x140ede090  game/ai/PlayerCharacter.cpp:10362
namespace ns_CombatingAGuardFunctor_operator_call {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t pPendingUnregistersA_pBuffer;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t pSinksA_pBuffer;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t pPendingRegistersA_pBuffer;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

    // src: reasoned name (bit 30 of the actor's flags, the one this file's guard search tests)
    bool IsGuard() const { return (m_uFlags >> 30) & 1; }
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (CombatMember, the element of CombatGroup::MemberArray)
// src: reasoned layout (0x18 bytes by the stride of the array, the member's actor handle first)
class CombatMember
{
public:
    // src: reasoned name (the handle of the member actor, handed out as a copy)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    BSPointerHandle<Actor> hActor;          // 00
    uint32_t fWeightedDPS;                         // 04
    uint64_t unk08;                         // 08
    uint64_t spCluster_m_pObject;                         // 10
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members before and after MemberArray are not used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
    BSTArray<CombatMember> MemberArray;     // 20
};

namespace
{
    // src: PC_PDB_2019 (a for-each callback over combat groups in Game/AI/PlayerCharacter.cpp)
    struct CombatingAGuardFunctor
    {
        bool bCombatingAGuard;              // 00

        BSContainer::ForEachResult operator()(CombatGroup* apGroup);
    };

    // src: PC_PDB_2019 0x140ede090
    BSContainer::ForEachResult CombatingAGuardFunctor::operator()(CombatGroup* apGroup)
    {
        // Go on with the next group unless a guard is found in this one.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        // Look at every member of the group; stop at the first one that is a guard.
        for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i) {
            // Q14: the member is bound to a reference first; looking the handle up straight from the indexed
            // element compiles to different code (the pointer is zeroed after the handle is read, not before).
            const CombatMember& member = apGroup->MemberArray[i];
            // Look up the member's actor; the reference is dropped at the end of the pass.
            // Q14: the handle is handed over as a copy from the getter; passing the member itself compiles to
            // different code (a pointer to the element is passed instead of a copy on the stack).
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(member.GetActorHandle()));
            if (spactor && spactor->IsGuard()) {
                // Note the guard, end the loop and stop the walk over the groups.
                // Q14: the loop is ended by moving the index to the end; a break, or returning kStop here,
                // compiles to different code (longer, with its own exit).
                bCombatingAGuard = true;
                i = apGroup->MemberArray.GetSize();
                eResult = BSContainer::kStop;
            }
        }
        return eResult;
    }
}
}   // namespace ns_CombatingAGuardFunctor_operator_call

// @f4 0x140ede1d0  game/ai/PlayerCharacter.cpp:1414
namespace ns_ResetGraphJigglerModifiersFunctor_operator_call {
// `anonymous namespace'::ResetGraphJigglerModifiersFunctor::operator()
// src: PC_PDB_2019 0x140ede1d0
extern void* ResetJigglerWSModifiersFunctor_vftable;
struct hkbAnimationGraph { char beforeModifiers[0x1c8]; char jigglerModifiers; };
struct WSJigglerFunctor { void* vptr; };
extern bool BShkbUtils_GraphInspection(void* self, void* modifiers, void* functor);
struct ResetGraphJigglerModifiersFunctor { int ResetGraphJigglerModifiersFunctor_operator_call(hkbAnimationGraph& graph); };
struct Holder { void* value; };
int ResetGraphJigglerModifiersFunctor::ResetGraphJigglerModifiersFunctor_operator_call(hkbAnimationGraph& arhkbGraph)
{
    Holder h;
    h.value = this;
    WSJigglerFunctor resetWSJiggleFunctor;
    resetWSJiggleFunctor.vptr = &ResetJigglerWSModifiersFunctor_vftable;
    BShkbUtils_GraphInspection(h.value, &arhkbGraph.jigglerModifiers, &resetWSJiggleFunctor);
    return BSContainer::Continue;
}
}   // namespace ns_ResetGraphJigglerModifiersFunctor_operator_call

// @f4 0x140ede200  game/ai/PlayerCharacter.cpp:1394
// `anonymous namespace'::ResetJigglerWSModifiersFunctor, virtual slot 2.
// Clears a pending modifier flag when the workspace is in the expected state.
struct JigglerWSModifiers {
    char unk00[0x43];
    char unk43;
    char unk44[0x68 - 0x44];
    char unk68;
    char unk69[0x94 - 0x69];
    char unk94;
};

bool ResetJigglerWSModifiersFunctor_Invoke(void* a1, void* a2, JigglerWSModifiers* ws)  // src: RTTI virtual slot 2
{
    if (ws->unk43 == 0x60 && ws->unk68 == 0)
        ws->unk94 = true;
    return true;
}

// @f4 0x140ede220  game/ai/PlayerCharacter.cpp:5542
namespace ns_SetIsFirstPersonActiveVarFunctor_operator_call {
uint64_t hkbFootIkDriver_setDisabled(uint64_t, uint32_t);

uint32_t SetIsFirstPersonActiveVarFunctor_operator_call(uint64_t arg1, uint64_t arhkbGraph)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arhkbGraph + 0x220);
    if (value1 == 0) {
        return BSContainer::Stop;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1);
    hkbFootIkDriver_setDisabled(value1, static_cast<uint32_t>(value2));
    return BSContainer::Stop;
}
}   // namespace ns_SetIsFirstPersonActiveVarFunctor_operator_call

// @f4 0x140ede250  game/ai/PlayerCharacter.cpp:6922
void ActorMagicCaster_SwitchCastingNode(void*);

bool Show1stPersonMagicCasterVisitor_operator_call(void*, void* object)
{
    if (object != 0) {
        ActorMagicCaster_SwitchCastingNode(object);
    }
    return true;
}

// @f4 0x140ede270  game/ai/PlayerCharacter.cpp:16346
uint64_t InventoryInterface_Handle_ctor_TESBoundObject(uint64_t, uint64_t, uint64_t);
uint64_t BGSInventoryItem_SumStackCounts(uint64_t);
uint64_t BSTEventSource_InventoryInterface_CountChangedEvent_Notify(uint64_t, uint64_t);
uint64_t InventoryInterface_Handle_dtor(uint64_t);

extern uint32_t hPlayer_2;
extern uint64_t pPlayer_2;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

uint32_t StatInventoryVisitor_operator_call(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
        uint32_t value4;
    };
    LocalHelperState1 localState1;
    uint32_t localState2;
    uint32_t localState3;
    const uint32_t value1 = hPlayer_2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    localState3 = value1;
    InventoryInterface_Handle_ctor_TESBoundObject(reinterpret_cast<uintptr_t>(&localState2), reinterpret_cast<uintptr_t>(&localState3), value2);
    const uint64_t value5 = pPlayer_2;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x14);
    const uint64_t callResult2 = BGSInventoryItem_SumStackCounts(arg2);
    const uint32_t value8 = localState2;
    localState1.value2 = value8;
    const uint64_t value10 = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
    localState1.value1 = value6;
    localState1.value3 = static_cast<uint32_t>(callResult2);
    localState1.value4 = 0;
    BSTEventSource_InventoryInterface_CountChangedEvent_Notify((value10 + 8), reinterpret_cast<uintptr_t>(&localState1));
    InventoryInterface_Handle_dtor(reinterpret_cast<uintptr_t>(&localState2));
    return 1;
}

// @f4 0x140ede440
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerXRawChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerXRawChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerXRawChannel

// @f4 0x140ede4b0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerXSmoothedChannel {
extern "C" void PlayerControllerXSmoothedChannel_Actor_float_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSAnimationGraphChannel_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct BSAnimationGraphChannel {
    void* vtable;
    uint64_t unk08;
    uint64_t ChannelName_pData;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerXSmoothedChannel(BSAnimationGraphChannel* self, uint32_t flags)
{
    PlayerControllerXSmoothedChannel_Actor_float_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerXSmoothedChannel

// @f4 0x140ede520
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerXSumChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerXSumChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerXSumChannel

// @f4 0x140ede590
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYRawChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYRawChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYRawChannel

// @f4 0x140ede600
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYSmoothedChannel {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The vtable of BSAnimationGraphChannel, the base this object is left as.
extern const void* BSAnimationGraphChannel_vftable;

// The member at +0x20 (torn down by its own routine).
struct ChannelMember20
{
	void* m_unk00;
};

void PlayerControllerYSmoothedChannel_Actor_float_dtor(ChannelMember20* a_member);

// An animation graph channel: BSAnimationGraphChannel (vtable, a field at +8, its name at +0x10) and a member at
// +0x20 of the derived channel.
struct AnimationGraphChannelLayout
{
	const void* m_vtable;
	void* m_unk08;
	BSFixedString m_name;
	void* m_unk18;
	ChannelMember20 m_member20;

	AnimationGraphChannelLayout* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYSmoothedChannel(unsigned int a_flags);
};

// The channel's deleting destructor, written out because the target must carry the FUN_ name: tears down the
// derived member, then the BSAnimationGraphChannel part (its name), and with bit 0 of the flags the object goes back
// to the game's memory manager, set up first if needed.
AnimationGraphChannelLayout* AnimationGraphChannelLayout::BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYSmoothedChannel(unsigned int a_flags)
{
	PlayerControllerYSmoothedChannel_Actor_float_dtor(&m_member20);
	m_vtable = &BSAnimationGraphChannel_vftable;
	m_name.~BSFixedString();
	if (a_flags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYSmoothedChannel

// @f4 0x140ede670
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYSumChannel {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYSumChannel(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerControllerYSumChannel

// @f4 0x140ede6e0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerDirectionSmoothedChannel {
// DECLS (from DECLS.txt)
extern const unsigned char BSAnimationGraphChannel_vftable[]; // BSAnimationGraphChannel::vftable
extern unsigned char MemoryManager_Instance_cbuffer[];       // MemoryManager heap state
extern unsigned MemoryManager_Instance_uiinitFence;              // memory-system init fence

 // src: PDB 1.10.155

// BSTAnimationGraphDataChannel<Actor,float,PlayerDirectionSmoothedChannel>
// Layout: base vtable (+0x00), padding (+0x08), BSFixedString ChannelName (+0x10).
class BSTAnimationGraphDataChannel {
public:
  void* vfptr;
  void* unk8;               // 0x08
  BSFixedString ChannelName; // src: PDB 1.10.155
};

// Callees
extern "C" void BSFixedString_dtor(BSFixedString* s);                         // BSFixedString::~BSFixedString
extern "C" void MemoryManager_UpdateInitState(unsigned char* heap, unsigned* fence);     // MemoryManager::UpdateInitState
extern "C" void MemoryManager_Deallocate(unsigned char* heap, void* mem, unsigned zero); // MemoryManager::Deallocate

void* __fastcall BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerDirectionSmoothedChannel(BSTAnimationGraphDataChannel* aThis, unsigned int aFlags)
{
  BSFixedString* p_ChannelName = &aThis->ChannelName;
  aThis->vfptr = (void*)BSAnimationGraphChannel_vftable;
  BSFixedString_dtor(p_ChannelName);
  if ((aFlags & 1u) != 0u) {
    if (MemoryManager_Instance_uiinitFence != 2u)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, aThis, 0u);
  }
  return aThis;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerDirectionSmoothedChannel

// @f4 0x140ede750
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerFirstSpeedSmoothedChannel {
extern "C" void PlayerFirstSpeedSmoothedChannel_Actor_float_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSAnimationGraphChannel_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct BSAnimationGraphChannel {
    void* vtable;
    uint64_t unk08;
    uint64_t ChannelName_pData;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerFirstSpeedSmoothedChannel(BSAnimationGraphChannel* self, uint32_t flags)
{
    PlayerFirstSpeedSmoothedChannel_Actor_float_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerFirstSpeedSmoothedChannel

// @f4 0x140ede7c0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerPitchDeltaSmoothedChannel {
extern "C" void PlayerPitchDeltaSmoothedChannel_Actor_float_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSAnimationGraphChannel_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct BSAnimationGraphChannel {
    void* vtable;
    uint64_t unk08;
    uint64_t ChannelName_pData;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerPitchDeltaSmoothedChannel(BSAnimationGraphChannel* self, uint32_t flags)
{
    PlayerPitchDeltaSmoothedChannel_Actor_float_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerPitchDeltaSmoothedChannel

// @f4 0x140ede830
namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerAutoAimActorEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerAutoAimActorEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VPlayerAutoAimActorEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerAutoAimActorEvent

// @f4 0x140ede880
namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerCommandTypeEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerCommandTypeEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VPlayerCommandTypeEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerCommandTypeEvent

// @f4 0x140ede8d0
namespace ns_BSTEventSink_OtherEventEnabledEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class OtherEventEnabledEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VOtherEventEnabledEvent@@@@)
template <>
class BSTEventSink<OtherEventEnabledEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<OtherEventEnabledEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<OtherEventEnabledEvent>* object, unsigned int flags)
{
    object->BSTEventSink<OtherEventEnabledEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_OtherEventEnabledEvent_scalar_deleting_dtor

// @f4 0x140ede920
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SayOnceTimeStampStruct {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_SayOnceTimeStampStruct(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SayOnceTimeStampStruct

// @f4 0x140ede970
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QuestTargetArray {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_QuestTargetArray(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_QuestTargetArray

// @f4 0x140ede9c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CrimeGoldStruct {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_CrimeGoldStruct(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CrimeGoldStruct

// @f4 0x140edea10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_FriendshipFactionsStruct {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_FriendshipFactionsStruct(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_FriendshipFactionsStruct

// @f4 0x140edea60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StolenItemValueStruct {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_StolenItemValueStruct(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_StolenItemValueStruct

// @f4 0x140edeab0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectTarget {
class MemoryManager;

struct SharedScriptStorage {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner {
    void* unknown00;
    SharedScriptStorage* storage;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void VatsEffectTarget_dtor(SharedScriptStorage* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner* DestroySharedScriptStorageOwner(SharedScriptStorageOwner* owner, uint32_t flags)
{
    SharedScriptStorage* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        VatsEffectTarget_dtor(storage);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_VatsEffectTarget

// @f4 0x140edeb60
namespace ns_BSTTuple_NiPointer_NiLight_bool_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTTuple_NiPointer_NiLight_bool_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTTuple_NiPointer_NiLight_bool_scalar_deleting_dtor

// @f4 0x140edebd0
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerAutoAimActorEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_PlayerAutoAimActorEvent_dtor(BSTValueEventSource<PlayerAutoAimActorEvent>* object);  // BSTValueEventSource<PlayerAutoAimActorEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<PlayerAutoAimActorEvent>'s vtable, .?AV?$BSTValueEventSource@VPlayerAutoAimActorEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<PlayerAutoAimActorEvent>* object, unsigned int flags)
{
    BSTValueEventSource_PlayerAutoAimActorEvent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_scalar_deleting_dtor

// @f4 0x140edec30
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerCommandTypeEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_PlayerCommandTypeEvent_dtor(BSTValueEventSource<PlayerCommandTypeEvent>* object);  // BSTValueEventSource<PlayerCommandTypeEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<PlayerCommandTypeEvent>'s vtable, .?AV?$BSTValueEventSource@VPlayerCommandTypeEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<PlayerCommandTypeEvent>* object, unsigned int flags)
{
    BSTValueEventSource_PlayerCommandTypeEvent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_scalar_deleting_dtor

// @f4 0x140edec90
namespace ns_NiTMap_unsigned_int_unsigned_char_scalar_deleting_dtor {
void NiTMapBase_RemoveAll_uchar(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMap_unsigned_int_unsigned_char_vftable[];
extern const void* const NiTMapBase_vftable_uchar[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapUnsignedIntUnsignedChar; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapUnsignedIntUnsignedChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_unsigned_int_unsigned_char_vftable;
    NiTMapBase_RemoveAll_uchar(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_uchar;
    NiTMapBase_RemoveAll_uchar(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_unsigned_int_unsigned_char_scalar_deleting_dtor

// @f4 0x140eded10
namespace ns_NiTMapBase_scalar_deleting_dtor_uchar {
void NiTMapBase_RemoveAll_uchar(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMapBase_vftable_uchar[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemUnsignedIntUnsignedCharUnsignedIntUnsignedChar; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemUnsignedIntUnsignedCharUnsignedIntUnsignedChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_uchar;
    NiTMapBase_RemoveAll_uchar(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_uchar

// @f4 0x140eded80
namespace ns_hkRefPtr_hknpBSMouseSpringAction_scalar_deleting_dtor {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
LocalHkRefPtr& LocalHkRefPtr::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hknpBSMouseSpringAction_scalar_deleting_dtor

// @f4 0x140ededf0
namespace ns_BShkbUtils_GraphInspectionFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}

        void* ScalarDeletingDestructor(unsigned int flags);
    };
}

// src: RTTI (slot 0 of BShkbUtils::GraphInspectionFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BShkbUtils::GraphInspectionFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->BShkbUtils::GraphInspectionFunctor::~GraphInspectionFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_scalar_deleting_dtor

// @f4 0x140edee40
namespace ns_IMovementPlayerControlsFilter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct IMovementPlayerControlsFilter;

void IMovementInterface_dtor(IMovementPlayerControlsFilter* object);  // IMovementPlayerControlsFilter's destructor

// src: RTTI (slot 0 of IMovementPlayerControlsFilter's vtable, .?AUIMovementPlayerControlsFilter@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMovementPlayerControlsFilter* object, unsigned int flags)
{
    IMovementInterface_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IMovementPlayerControlsFilter_scalar_deleting_dtor

// @f4 0x140edeea0
namespace ns_PlayerCharacter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerCharacter;

void PlayerCharacter_dtor(PlayerCharacter* object);  // PlayerCharacter's destructor

// src: RTTI (slot 0 of PlayerCharacter's vtable, .?AVPlayerCharacter@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerCharacter* object, unsigned int flags)
{
    PlayerCharacter_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_PlayerCharacter_scalar_deleting_dtor

// @f4 0x140edef00
namespace ns_QuestTargetArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct QuestTargetArray {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* QuestTargetArray_scalar_deleting_dtor(QuestTargetArray* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_QuestTargetArray_scalar_deleting_dtor

// @f4 0x140edef80
namespace ns_ResetJigglerWSModifiersFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVResetJigglerWSModifiersFunctor@?A0x29092335@@; in an anonymous namespace in the original)
class ResetJigglerWSModifiersFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~ResetJigglerWSModifiersFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ResetJigglerWSModifiersFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ResetJigglerWSModifiersFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->ResetJigglerWSModifiersFunctor::~ResetJigglerWSModifiersFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_ResetJigglerWSModifiersFunctor_scalar_deleting_dtor

// @f4 0x140edefd0
namespace ns_TeleportPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TeleportPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TeleportPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TeleportPath_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_TeleportPath_scalar_deleting_dtor

// @f4 0x140edf030
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ViewCaster_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ViewCaster_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ViewCaster_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x140edf130  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BobbleheadCollected {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BobbleheadCollected(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BobbleheadCollected

// @f4 0x140edf190  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf1f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf250  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkCorpseEaten_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCorpseEaten_EventPtrArray::Add(BSTEventSinkCorpseEaten_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCorpseEaten_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCorpseEaten_Event**>(data)[index]) BSTEventSinkCorpseEaten_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf2b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkCriticalHitEvent_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCriticalHitEvent_EventPtrArray::Add(BSTEventSinkCriticalHitEvent_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCriticalHitEvent_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCriticalHitEvent_Event**>(data)[index]) BSTEventSinkCriticalHitEvent_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf310  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_CustomMarkerUpdate_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkCustomMarkerUpdate_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCustomMarkerUpdate_EventPtrArray::Add(BSTEventSinkCustomMarkerUpdate_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCustomMarkerUpdate_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCustomMarkerUpdate_Event**>(data)[index]) BSTEventSinkCustomMarkerUpdate_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_CustomMarkerUpdate_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf370  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkDaysJailed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkDaysJailed_EventPtrArray::Add(BSTEventSinkDaysJailed_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkDaysJailed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkDaysJailed_Event**>(data)[index]) BSTEventSinkDaysJailed_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf3d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFatmanDeaths_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFatmanDeaths_EventPtrArray::Add(BSTEventSinkFatmanDeaths_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFatmanDeaths_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFatmanDeaths_Event**>(data)[index]) BSTEventSinkFatmanDeaths_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf430  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFinePaid_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFinePaid_EventPtrArray::Add(BSTEventSinkFinePaid_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFinePaid_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFinePaid_Event**>(data)[index]) BSTEventSinkFinePaid_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf490  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_FirstThirdPersonSwitch {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFirstThirdPersonSwitch_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::Add(BSTEventSinkFirstThirdPersonSwitch_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFirstThirdPersonSwitch_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFirstThirdPersonSwitch_Event**>(data)[index]) BSTEventSinkFirstThirdPersonSwitch_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_FirstThirdPersonSwitch

// @f4 0x140edf4f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_FusionCoreConsumed_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFusionCoreConsumed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFusionCoreConsumed_EventPtrArray::Add(BSTEventSinkFusionCoreConsumed_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFusionCoreConsumed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFusionCoreConsumed_Event**>(data)[index]) BSTEventSinkFusionCoreConsumed_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreConsumed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf550  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFusionCoreEjected_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFusionCoreEjected_EventPtrArray::Add(BSTEventSinkFusionCoreEjected_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFusionCoreEjected_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFusionCoreEjected_Event**>(data)[index]) BSTEventSinkFusionCoreEjected_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf5b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HolotapeStateChanged {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkHolotapeStateChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkHolotapeStateChanged_EventPtrArray::Add(BSTEventSinkHolotapeStateChanged_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkHolotapeStateChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkHolotapeStateChanged_Event**>(data)[index]) BSTEventSinkHolotapeStateChanged_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HolotapeStateChanged

// @f4 0x140edf610  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkInvestmentMade_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInvestmentMade_EventPtrArray::Add(BSTEventSinkInvestmentMade_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInvestmentMade_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInvestmentMade_Event**>(data)[index]) BSTEventSinkInvestmentMade_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf670  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkItemCrafted_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkItemCrafted_EventPtrArray::Add(BSTEventSinkItemCrafted_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkItemCrafted_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkItemCrafted_Event**>(data)[index]) BSTEventSinkItemCrafted_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf6d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkItemPickpocketed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkItemPickpocketed_EventPtrArray::Add(BSTEventSinkItemPickpocketed_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkItemPickpocketed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkItemPickpocketed_Event**>(data)[index]) BSTEventSinkItemPickpocketed_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf730  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkItemSteal_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkItemSteal_EventPtrArray::Add(BSTEventSinkItemSteal_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkItemSteal_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkItemSteal_Event**>(data)[index]) BSTEventSinkItemSteal_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf790  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkJailEscape_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkJailEscape_EventPtrArray::Add(BSTEventSinkJailEscape_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkJailEscape_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkJailEscape_Event**>(data)[index]) BSTEventSinkJailEscape_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf7f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkJailing_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkJailing_EventPtrArray::Add(BSTEventSinkJailing_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkJailing_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkJailing_Event**>(data)[index]) BSTEventSinkJailing_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf850  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkJunkItemFound_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkJunkItemFound_EventPtrArray::Add(BSTEventSinkJunkItemFound_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkJunkItemFound_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkJunkItemFound_Event**>(data)[index]) BSTEventSinkJunkItemFound_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf8b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkLevelIncrease_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLevelIncrease_EventPtrArray::Add(BSTEventSinkLevelIncrease_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLevelIncrease_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLevelIncrease_Event**>(data)[index]) BSTEventSinkLevelIncrease_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf910  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_LocationMarkerArrayUpdate {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkLocationMarkerArrayUpdate_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::Add(BSTEventSinkLocationMarkerArrayUpdate_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLocationMarkerArrayUpdate_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLocationMarkerArrayUpdate_Event**>(data)[index]) BSTEventSinkLocationMarkerArrayUpdate_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_LocationMarkerArrayUpdate

// @f4 0x140edf970  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkMineDisarmed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkMineDisarmed_EventPtrArray::Add(BSTEventSinkMineDisarmed_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkMineDisarmed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkMineDisarmed_Event**>(data)[index]) BSTEventSinkMineDisarmed_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf9d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_MysteriousStrangerVisits {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkMysteriousStrangerVisits_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkMysteriousStrangerVisits_EventPtrArray::Add(BSTEventSinkMysteriousStrangerVisits_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkMysteriousStrangerVisits_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkMysteriousStrangerVisits_Event**>(data)[index]) BSTEventSinkMysteriousStrangerVisits_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_MysteriousStrangerVisits

// @f4 0x140edfa30  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PlayerActiveEffectChanged {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerActiveEffectChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::Add(BSTEventSinkPlayerActiveEffectChanged_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerActiveEffectChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerActiveEffectChanged_Event**>(data)[index]) BSTEventSinkPlayerActiveEffectChanged_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerActiveEffectChanged

// @f4 0x140edfa90  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerAddicted_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerAddicted_EventPtrArray::Add(BSTEventSinkPlayerAddicted_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerAddicted_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerAddicted_Event**>(data)[index]) BSTEventSinkPlayerAddicted_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfaf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PlayerCharacterQuestEvent {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerCharacterQuestEvent_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::Add(BSTEventSinkPlayerCharacterQuestEvent_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerCharacterQuestEvent_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerCharacterQuestEvent_Event**>(data)[index]) BSTEventSinkPlayerCharacterQuestEvent_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerCharacterQuestEvent

// @f4 0x140edfb50  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PlayerDifficultySettingChanged {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerDifficultySettingChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::Add(BSTEventSinkPlayerDifficultySettingChanged_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerDifficultySettingChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerDifficultySettingChanged_Event**>(data)[index]) BSTEventSinkPlayerDifficultySettingChanged_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerDifficultySettingChanged

// @f4 0x140edfbb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PlayerInDialogueChanged {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerInDialogueChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerInDialogueChanged_EventPtrArray::Add(BSTEventSinkPlayerInDialogueChanged_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerInDialogueChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerInDialogueChanged_Event**>(data)[index]) BSTEventSinkPlayerInDialogueChanged_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerInDialogueChanged

// @f4 0x140edfc10  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PlayerLifeStateChanged {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerLifeStateChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerLifeStateChanged_EventPtrArray::Add(BSTEventSinkPlayerLifeStateChanged_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerLifeStateChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerLifeStateChanged_Event**>(data)[index]) BSTEventSinkPlayerLifeStateChanged_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerLifeStateChanged

// @f4 0x140edfc70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPoisonedWeapon_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPoisonedWeapon_EventPtrArray::Add(BSTEventSinkPoisonedWeapon_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPoisonedWeapon_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPoisonedWeapon_Event**>(data)[index]) BSTEventSinkPoisonedWeapon_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfcd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_RelationshipChange_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkRelationshipChange_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkRelationshipChange_EventPtrArray::Add(BSTEventSinkRelationshipChange_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkRelationshipChange_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkRelationshipChange_Event**>(data)[index]) BSTEventSinkRelationshipChange_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_RelationshipChange_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfd30  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkRicochetHit_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkRicochetHit_EventPtrArray::Add(BSTEventSinkRicochetHit_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkRicochetHit_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkRicochetHit_Event**>(data)[index]) BSTEventSinkRicochetHit_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfd90  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkSandmanKill_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkSandmanKill_EventPtrArray::Add(BSTEventSinkSandmanKill_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkSandmanKill_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkSandmanKill_Event**>(data)[index]) BSTEventSinkSandmanKill_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfdf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_SpeechChallengeSucceeded {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkSpeechChallengeSucceeded_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::Add(BSTEventSinkSpeechChallengeSucceeded_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkSpeechChallengeSucceeded_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkSpeechChallengeSucceeded_Event**>(data)[index]) BSTEventSinkSpeechChallengeSucceeded_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_SpeechChallengeSucceeded

// @f4 0x140edfe50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkTerminalHacked_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTerminalHacked_EventPtrArray::Add(BSTEventSinkTerminalHacked_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTerminalHacked_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTerminalHacked_Event**>(data)[index]) BSTEventSinkTerminalHacked_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfeb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TravelMarkerStateChange {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkTravelMarkerStateChange_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTravelMarkerStateChange_EventPtrArray::Add(BSTEventSinkTravelMarkerStateChange_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTravelMarkerStateChange_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTravelMarkerStateChange_Event**>(data)[index]) BSTEventSinkTravelMarkerStateChange_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TravelMarkerStateChange

// @f4 0x140edff10  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkWeaponAttack_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWeaponAttack_EventPtrArray::Add(BSTEventSinkWeaponAttack_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWeaponAttack_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWeaponAttack_Event**>(data)[index]) BSTEventSinkWeaponAttack_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edff70  bscore/BSTArray.inl:584
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x140edfff0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_Add {
// BSTTuple<int,int>
struct BSTTupleIntInt {
    BSTTupleIntInt(const BSTTupleIntInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>
struct BSTTupleIntIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleIntInt&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleIntIntArray::Add(BSTTupleIntInt&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleIntInt));
    new (&static_cast<BSTTupleIntInt*>(data)[index]) BSTTupleIntInt(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_Add

// @f4 0x140ee0050  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add {
struct Object;
struct Arg1;
struct Elem2_0;
struct NiLight;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	NiLight* p0;
	unsigned char u8;
};

struct Elem2_0
{
	NiLight* p0;
	unsigned char u8;
	char pad09[0x7];
};

struct NiLight
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add(Object* apThis, Arg1* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = aValue->p0;
	NiLight* v3 = aValue->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned char)aValue->u8;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add

// @f4 0x140ee00d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSPointerHandle_Projectile {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_BSPointerHandle_Projectile(UInt32Array* array, const uint32_t* aValue)
{
	return array->PushBack(*aValue);
}
}   // namespace ns_BSTArray_Add_BSPointerHandle_Projectile

// @f4 0x140ee0130  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BobbleheadCollected {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBobbleheadCollected_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBobbleheadCollected_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_BobbleheadCollected

// @f4 0x140ee0170  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Bounty {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBounty_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBounty_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Bounty

// @f4 0x140ee01b0  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct ArrayEntry;

// A BSTArray of element pointers: the heap block followed by the element count.
struct ArrayEntryPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_ChestLooted(ArrayEntryPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(ArrayEntry*));
}

// @f4 0x140ee01f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CorpseEaten {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCorpseEaten_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCorpseEaten_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_CorpseEaten

// @f4 0x140ee0230  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CriticalHitEvent {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCriticalHitEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCriticalHitEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_CriticalHitEvent

// @f4 0x140ee0270  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CustomMarkerUpdate {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCustomMarkerUpdate_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCustomMarkerUpdate_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_CustomMarkerUpdate

// @f4 0x140ee02b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DaysJailed {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDaysJailed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDaysJailed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_DaysJailed
