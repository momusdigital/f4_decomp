#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "types/BGSSoundCategory.h"
#include "types/BGSSoundCategorySnapshot.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);



// src: PDB 1.10.155  TESAudio::SnapTransitionData
struct SnapTransitionData
{
	float fTransitionQuantum;  // +0x00
	float fDesiredMult;        // +0x04
};

// src: PDB 1.10.155  BSTScatterTableEntry<BGSSoundCategory *,TESAudio::SnapTransitionData>
struct SnapTransitionEntry
{
	BGSSoundCategory* pCategory;  // +0x00
	SnapTransitionData Data;      // +0x08
	SnapTransitionEntry* pNext;   // +0x10
};

// src: reasoned name (an empty slot below the end)
static bool IsUnoccupied(const SnapTransitionEntry* apEntry, const SnapTransitionEntry* apEnd)
{
	return apEntry < apEnd && !apEntry->pNext;
}

// The first occupied slot at or after apEntry.
// Q14: the condition in an inline call keeps the game's top-tested loop
static SnapTransitionEntry* GetOccupied(SnapTransitionEntry* apEntry, const SnapTransitionEntry* apEnd)
{
	while (IsUnoccupied(apEntry, apEnd))
		++apEntry;
	return apEntry;
}

// src: PDB 1.10.155  BSTScatterTableBase<...>::Iterator (the current slot and the end of the table)
struct SnapTransitionIterator
{
	SnapTransitionIterator(SnapTransitionEntry* apEntry, SnapTransitionEntry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

	SnapTransitionIterator& operator++()
	{
		do
		{
			++pEntry;
		} while (pEntry < pEnd && !pEntry->pNext);
		return *this;
	}
	bool operator!=(const SnapTransitionIterator& arOther) const { return pEntry != arOther.pEntry; }
	SnapTransitionEntry& operator*() const { return *pEntry; }

	SnapTransitionEntry* pEntry;
	SnapTransitionEntry* pEnd;
};

// src: PDB 1.10.155  BSTHashMap<BGSSoundCategory *,TESAudio::SnapTransitionData>
struct SnapTransitionTable
{
	char gap00;                        // +0x00
	unsigned int uiSize;               // +0x04
	unsigned int uiFree;               // +0x08
	unsigned int uiLastFree;           // +0x0C
	SnapTransitionEntry* pTerminator;  // +0x10
	char gap18[8];                     // +0x18
	SnapTransitionEntry* pTable;       // +0x20

	SnapTransitionIterator begin()
	{
		SnapTransitionEntry* pEntry = 0;
		SnapTransitionEntry* pEnd = 0;
		if (pTable)
		{
			pEntry = pTable;
			pEnd = pTable + uiSize;
			pEntry = GetOccupied(pEntry, pEnd);
		}
		return SnapTransitionIterator(pEntry, pEnd);
	}
	SnapTransitionIterator end()
	{
		SnapTransitionEntry* pEnd = pTable ? pTable + uiSize : 0;
		return SnapTransitionIterator(pEnd, pEnd);
	}
};

// One snapshot waiting to become the active one, with the length of its transition.  src: PDB 1.10.155
struct SnapQueueItem
{
	const BGSSoundCategorySnapshot* pSnapshot;  // +0x00
	float fTransitionTime;                      // +0x08
	char pad0C[4];
};

// src: PDB 1.10.155  BSTArray<SnapQueueItem,BSTArrayHeapAllocator>
struct SnapQueueArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern BSSpinLock TESAudio_SnapshotLock;                         // SnapshotLock
extern SnapQueueArray TESAudio_SnapQueue;                     // SnapQueue
extern const BGSSoundCategorySnapshot* TESAudio_pCurrentSnapshot;    // pCurrentSnapshot
extern unsigned __int64 TESAudio_uiSnapTransitionLastUpdate;                   // uiSnapTransitionLastUpdate
extern unsigned __int64 TESAudio_uiSnapTransitionEnd;                   // uiSnapTransitionEnd
extern float TESAudio_UpdateActiveSnapshot_data;                              // default snapshot transition time
extern SnapTransitionTable lambda_b8533e12_operator_call_data;                // the category transitions in progress

void TESAudio_TransitionActiveSnapshot(const BGSSoundCategorySnapshot*, float);  // src: PDB 1.10.155  TESAudio::TransitionActiveSnapshot
class BSAudioManager
{
public:
	static BSAudioManager* QInstance();   // src: PDB 1.10.155  BSAudioManager::QPlatformInstance
	void VolumeChanged();
};

// BSSpinLock::TryLock, inline in the engine's header: this function inlines it, other callers call its kept copy
// 0x1407e61b0 (the same body); the shared header declares it only.
inline bool BSSpinLock::TryLock()
{
	const unsigned long currentThreadId = GetCurrentThreadId();
	if (owningThread == currentThreadId) {
		_InterlockedIncrement((long*)&lockCount);
		return true;
	}
	const bool bLocked = _InterlockedCompareExchange((long*)&lockCount, 1, 0) == 0;
	if (bLocked) {
		owningThread = currentThreadId;
		_mm_mfence();
	}
	return bLocked;
}

namespace TESAudio
{
// src: PC_PDB_2019 0x140c90990
void UpdateActiveSnapshot()
{
	if (!TESAudio_SnapshotLock.TryLock())
		return;

	const unsigned __int64 now = GetTickCount64();

	SnapQueueItem highestPrioritySnap;
	bool bHasHighestPriority;
	if (TESAudio_SnapQueue.size == 0) {
		bHasHighestPriority = false;
	} else {
		highestPrioritySnap = ((const SnapQueueItem*)TESAudio_SnapQueue.data)[0];
		bHasHighestPriority = true;
	}
	const bool bIsEmpty = !bHasHighestPriority;
	const BGSSoundCategorySnapshot* highestPrioritySnapshot = bIsEmpty ? 0 : highestPrioritySnap.pSnapshot;
	float fTransitionTime = bIsEmpty ? TESAudio_UpdateActiveSnapshot_data : highestPrioritySnap.fTransitionTime;

	if (TESAudio_pCurrentSnapshot != highestPrioritySnapshot)
		TESAudio_TransitionActiveSnapshot(highestPrioritySnapshot, fTransitionTime);

	if (TESAudio_uiSnapTransitionEnd != 0 && now > TESAudio_uiSnapTransitionLastUpdate) {
		if (now >= TESAudio_uiSnapTransitionEnd) {
			for (SnapTransitionIterator it = lambda_b8533e12_operator_call_data.begin(), itEnd = lambda_b8533e12_operator_call_data.end(); it != itEnd; ++it)
			{
				SnapTransitionEntry& entry = *it;
				entry.pCategory->fSnapshotMult = entry.Data.fDesiredMult;
			}
			TESAudio_uiSnapTransitionEnd = 0;
		} else {
			const float fticks = (float)(now - TESAudio_uiSnapTransitionLastUpdate);
			auto tick = [&fticks](SnapTransitionEntry& arEntry) {
				arEntry.pCategory->fSnapshotMult += fticks * arEntry.Data.fTransitionQuantum;
			};
			for (SnapTransitionIterator it = lambda_b8533e12_operator_call_data.begin(), itEnd = lambda_b8533e12_operator_call_data.end(); it != itEnd; ++it)
				tick(*it);
			TESAudio_uiSnapTransitionLastUpdate = now;
		}
		BSAudioManager::QInstance()->VolumeChanged();
	}

	TESAudio_SnapshotLock.Unlock();
}
}

