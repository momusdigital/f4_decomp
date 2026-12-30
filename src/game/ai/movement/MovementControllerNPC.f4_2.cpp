// Functions of game/ai/movement/MovementControllerNPC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/MovementMessage.h"
#include "types/IMovementMessageInterface.h"
#include "types/IMovementMotionDrivenControl.h"
#include "types/IMovementSelectIdle.h"
#include "types/IMovementDirectControl.h"
#include "types/IMovementPlannerDirectControl.h"
#include "types/IMovementQueryAnimDeltas.h"
#include "types/OptWarpToMessage.h"

// @f4 0x140f27500  game/ai/movement/MovementControllerNPC.cpp:106
namespace ns_MovementControllerNPC_ctor {
void BSTArrayBase_ctor(BSTArrayBase* p);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* p);

class MovementControllerAI {
public:
    MovementControllerAI(unsigned int a);
    virtual ~MovementControllerAI() {}
    unsigned char pad[0x118];
};


struct InitSpinLock : BSSpinLock {
    InitSpinLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct MovementMessagePlayIdle {};

template <class T, class Allocator>
struct BSTArray {
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    Allocator allocator;
    BSTArrayBase base;
};

enum MOVEMENT_TYPE { MOVEMENT_TYPE_DEFAULT = 2 };
enum QUEUED_MOVEMENT_TYPE_CHANGE { QUEUED_NONE = 0 };

class MovementControllerNPC : public MovementControllerAI,
    public IMovementMessageInterface,
    public IMovementMotionDrivenControl,
    public IMovementSelectIdle,
    public IMovementDirectControl,
    public IMovementPlannerDirectControl,
    public IMovementQueryAnimDeltas
{
public:
    MovementControllerNPC(Actor* apControlledActor); // src: PC_PDB_2019 0x140f27500

private:
    InitSpinLock MessageLock;
    BSTArray<MovementMessage*, BSTArrayHeapAllocator> spMessagesA;
    BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
    MovementMessagePlayIdle* spIdleMessage;
    Actor* pActor;
    MOVEMENT_TYPE eMovementType;
    QUEUED_MOVEMENT_TYPE_CHANGE eQueuedChange;
    bool bFlying;
    bool bControlsDriven;
    bool bDirectControl;
    bool bPlannerDirectControl;
    bool bSetLoaded;
    bool bFullSetLoaded;
    bool bStaticPath;
    bool bCurrentlyInSmallDeltaUpdate;
};

MovementControllerNPC::MovementControllerNPC(Actor* apControlledActor)
    : MovementControllerAI(apControlledActor ? apControlledActor->iFormID : 0),
      MessageLock(),
      spMessagesA(),
      WarpToMessagesA(),
      spIdleMessage(nullptr),
      pActor(apControlledActor),
      eMovementType(MOVEMENT_TYPE_DEFAULT),
      eQueuedChange(QUEUED_NONE),
      bFlying(false),
      bControlsDriven(false),
      bDirectControl(false),
      bPlannerDirectControl(false),
      bSetLoaded(false),
      bFullSetLoaded(false),
      bStaticPath(false),
      bCurrentlyInSmallDeltaUpdate(false)
{
}
}   // namespace ns_MovementControllerNPC_ctor

// @f4 0x140f298f0  game/ai/movement/MovementControllerNPC.cpp:1666
namespace ns_MovementControllerNPC_ProcessMessages {
class MovementMessage {
public:
  virtual ~MovementMessage();
  long refCount;
};
struct MessagePtr {
  MovementMessage *ptr;
  MessagePtr(const MessagePtr &m) {
    if (m.ptr) {
      MovementMessage *p = m.ptr;
      _InterlockedIncrement(&p->refCount);
      ptr = p;
    } else
      ptr = 0;
  }
  ~MessagePtr() {
    MovementMessage *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BSPathingLocation {
  char pathData[0x30];

public:
  ~BSPathingLocation();
};
struct OptWarpToMessage {
  BSPathingLocation location;
  NiPoint3 rotation;
  unsigned index;
};
class MovementMessageWarpToLocation : public MovementMessage {
public:
  char warpData[0x50 - sizeof(MovementMessage)];
  MovementMessageWarpToLocation(const BSPathingLocation &, const NiPoint3 &);
  virtual ~MovementMessageWarpToLocation();
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
template <class T, class A> struct MessageArray : A, BSTArrayBase {
  void clear() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      size = 0;
    }
  }
};
template <class T>
struct ScrapMessages : MessageArray<T, BSScrapArrayAllocator> {
  ScrapMessages() { BSTArrayBase_ctor(this); }
  ~ScrapMessages() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      if (this->size) {
        size_t n = this->size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      this->Deallocate();
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
extern bool BSTArray_CopyTo_MovementMessage(void *, void *);
extern bool BSTArray_CopyTo_OptWarpToMessage(void *, void *);
extern int Actor_GetProcessLevel(const Actor *);
extern int Actor_ProcessMessage(Actor *, const MovementMessage &);
extern int Actor_GetDesiredProcessLevel(const Actor *);
class MovementControllerNPC {
public:
  char movementState[0x150];
  BSSpinLock MessageLock;
  MessageArray<MessagePtr, BSTArrayHeapAllocator> spMessagesA;
  MessageArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
  MovementMessage *spIdleMessage;
  Actor *pActor;
  int dispatch(const MovementMessage &message, int level) {
    int result = Actor_ProcessMessage(pActor, message);
    if (Actor_GetDesiredProcessLevel(pActor) != level ||
        (static_cast<unsigned char>(pActor->iFormFlags >> 11) & 1) ||
        (static_cast<unsigned char>(pActor->iFormFlags >> 5) & 1))
      result = 0;
    return result;
  }
  void ProcessMessages();
};
// src: PC_PDB_2019 0x140f298f0
void MovementControllerNPC::ProcessMessages() {
  ScrapMessages<MessagePtr> messages;
  ScrapMessages<OptWarpToMessage> warpToMessages;
  {
    BSAutoLock<BSSpinLock> guard(MessageLock);
    BSTArray_CopyTo_MovementMessage(&spMessagesA, &messages);
    spMessagesA.clear();
    BSTArray_CopyTo_OptWarpToMessage(&WarpToMessagesA, &warpToMessages);
    WarpToMessagesA.clear();
  }
  if (pActor) {
    int level = Actor_GetProcessLevel(pActor);
    int result = 1;
    unsigned warp = 0;
    for (unsigned i = 0; i < messages.size && result == 1; ++i) {
      for (; warp < warpToMessages.size && warpToMessages[warp].index <= i &&
             result == 1;
           ++warp) {
        OptWarpToMessage &item = warpToMessages[warp];
        result = dispatch(
            MovementMessageWarpToLocation(item.location, item.rotation), level);
      }
      if (result == 1) {
        MessagePtr message = messages[i];
        if (message.ptr)
          result = dispatch(*message.ptr, level);
      }
    }
    for (; warp < warpToMessages.size && result == 1; ++warp) {
      OptWarpToMessage &item = warpToMessages[warp];
      result = dispatch(
          MovementMessageWarpToLocation(item.location, item.rotation), level);
    }
  }
}
}   // namespace ns_MovementControllerNPC_ProcessMessages
