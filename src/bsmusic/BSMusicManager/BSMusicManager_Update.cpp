#include "BSSpinLock.h"
#include "BSTArray.h"
#include "types/BSIMusicTrack.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
inline bool BSSpinLock::TryLock() {
  unsigned thread = GetCurrentThreadId();
  if (owningThread == thread) {
    _InterlockedIncrement((long *)&lockCount);
    return true;
  }
  bool acquired = _InterlockedCompareExchange((long *)&lockCount, 1, 0) == 0;
  if (acquired) {
    owningThread = thread;
    _mm_mfence();
  }
  return acquired;
}
class BSIMusicType {
public:
  virtual void DoUpdate();
  virtual void DoPlay();
  virtual void DoPause();
  virtual void DoFinish(bool);
  virtual void Duck(unsigned short);
  virtual void ClearDucking();
  virtual void DoPrepare();
  unsigned uiFlags;
  unsigned char ucPriority, ucPadding;
  unsigned short usDucksOtherMusicBy;
  float fFadeTime;
  unsigned uiCurrentTrackIndex;
  struct TrackArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
  } TrackHistoryA, TracksA;
  unsigned eTypeStatus;
  bool IsFlagSet(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
extern BSIMusicType *pCurrent_2;
extern BSIMusicType NoMusicType;
extern BSSpinLock MusicLock;
extern unsigned BSTBinaryHeap_MoveDown_BSIMusicType(void *, unsigned);
struct MusicHeap {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  void RemoveAt(unsigned i) {
    if (i == count.size - 1)
      --count.size;
    else {
      BSIMusicType *&item = Items()[i];
      BSIMusicType *&last = Items()[count.size - 1];
      BSIMusicType *tmp = item;
      item = last;
      last = tmp;
      --count.size;
      BSTBinaryHeap_MoveDown_BSIMusicType(this, i);
    }
  }
  BSIMusicType **Items() const {
    return static_cast<BSIMusicType **>(allocator.data);
  }
};
extern MusicHeap MusicQueue;
namespace BSMusicManager {
// src: PC_PDB_2019 0x142486f30
void Update() {
  if (!MusicLock.TryLock())
    return;
  if (pCurrent_2) {
    BSIMusicType *next = 0;
    if (MusicQueue.count.size)
      next = MusicQueue.Items()[0];
    if (next != pCurrent_2) {
      bool bduckCurrent = pCurrent_2->eTypeStatus == BSIMusicTrack::MS_PAUSED;
      bool duck = next->IsFlagSet(5);
      if (duck)
        pCurrent_2->Duck(next->usDucksOtherMusicBy);
      else {
        if (pCurrent_2->eTypeStatus != BSIMusicTrack::MS_FINISHING && pCurrent_2->eTypeStatus != BSIMusicTrack::MS_FINISHED)
          pCurrent_2->DoFinish(next->IsFlagSet(1));
      }
      if (!duck && pCurrent_2->eTypeStatus != BSIMusicTrack::MS_FINISHED)
        goto update;
      if (pCurrent_2->IsFlagSet(4)) {
        pCurrent_2->uiFlags &= ~16u;
        for (unsigned i = 0; i < MusicQueue.count.size; ++i) {
          if (MusicQueue.Items()[i] == pCurrent_2) {
            MusicQueue.RemoveAt(i);
            i = MusicQueue.count.size;
          }
        }
      }
      pCurrent_2 = next;
      if (pCurrent_2->eTypeStatus != BSIMusicTrack::MS_PLAYING) {
        pCurrent_2->DoPrepare();
        pCurrent_2->DoPlay();
      }
      pCurrent_2->ClearDucking();
      if (bduckCurrent)
        pCurrent_2->DoPause();
    } else if (pCurrent_2->eTypeStatus == BSIMusicTrack::MS_FINISHED && pCurrent_2->IsFlagSet(4)) {
      pCurrent_2->uiFlags &= ~16u;
      for (unsigned i = 0; i < MusicQueue.count.size; ++i) {
        if (MusicQueue.Items()[i] == pCurrent_2) {
          MusicQueue.RemoveAt(i);
          i = MusicQueue.count.size;
        }
      }
      pCurrent_2 = &NoMusicType;
    } else if (pCurrent_2->eTypeStatus == BSIMusicTrack::MS_INACTIVE)
      pCurrent_2->DoPlay();
  update:
    pCurrent_2->DoUpdate();
  }
  MusicLock.Unlock();
}
} // namespace BSMusicManager
