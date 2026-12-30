// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <float.h>
#include "AIProcess.h"
#include "shared/ActorHandle.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/Calendar.h"
#include "types/VATS.h"

// @f4 0x140f04b50  game/ai/ProcessLists.cpp:993
namespace ns_ProcessLists_UpdateMiddleLowList {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Calendar;
extern float LowListIndex_Hour;
extern float LowListIndex_Delta;
extern unsigned char LowListIndex_bSleeping;
extern bool LowListIndex_bTimeout;
extern __int64 LowListIndex_Timer;
extern __int64 LowListIndex_Timer_iTargetTime;

extern "C" {
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const void* handle, void* out);
float Calendar_GetTimeScale(unsigned __int64 calendar);
void Actor_InitLastTimeProcessed(void* actor);
int Actor_GetCurrentProcessType(void* actor);
void Actor_Process(void* actor, float delta);
bool AIProcess_CheckCombatDelayTimer(void* process);
void ProcessLists_AddActorToTempChangeList(void* self, void* actor);
__int64 BSPrecisionTimer_GetTimer();
}

struct Actor;

// NiPointer<Actor> holds a single strong reference.  // src: PDB 1.10.155
struct NiPointerActor {
    Actor* m_pObject;
};

// BSHandleRefObject: the vtable pointer at +0 and the intrusive refcount at +8.  // src: PDB 1.10.155
struct BSHandleRefObject {
    virtual void niRefObjectDtor();
    virtual void deleteThis();
    volatile long m_uiRefCount;  // manipulated atomically  // src: PDB 1.10.155
};


// Actor fields touched by this function.  // src: PDB 1.10.155
struct Actor {
    char pad0[0x10];
    unsigned int iFormFlags;
    char pad1[0xc];
    BSHandleRefObject handleRefObject;
    char pad2[0x134 - 0x30];
    unsigned int actorStateFlags;
    char pad3[0x2d0 - 0x138];
    unsigned int flags;
    char pad4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
};


// BSPointerHandle<Actor> array.  // src: PDB 1.10.155
struct ActorHandleArray {
    ActorHandle* pBuffer;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

// ProcessLists fields touched by this function.  // src: PDB 1.10.155
struct ProcessLists {
    char pad0[0x88];
    ActorHandleArray MiddleLowActorHandleArray;
    char pad1[0x210 - 0xa0];
    unsigned int iCurrentMiddleLowActor;

    void UpdateMiddleLowList(bool abCheckTime);  // src: PC_PDB_2019 0x140f04b50
};

void ProcessLists::UpdateMiddleLowList(bool abCheckTime)  // src: PC_PDB_2019 0x140f04b50
{
    unsigned int iSize = MiddleLowActorHandleArray.size;
    NiPointerActor spactor;
    spactor.m_pObject = nullptr;

    if (iCurrentMiddleLowActor >= iSize || LowListIndex_bSleeping)
        iCurrentMiddleLowActor = 0;

    unsigned int v5 = 0;
    if (iSize != 0) {
        Actor* m_pObject;
        do {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&MiddleLowActorHandleArray.pBuffer[iCurrentMiddleLowActor], &spactor);
            m_pObject = spactor.m_pObject;
            if (m_pObject != nullptr) {
                unsigned int Flags = m_pObject->flags;
                if (((unsigned char)(Flags >> 9) & 1) == 0) {
                    unsigned int iFormFlags = m_pObject->iFormFlags;
                    if (((unsigned char)(iFormFlags >> 21) & 1) == 0 && ((unsigned char)(Flags >> 1) & 1) != 0 && m_pObject->pCurrentProcess != nullptr) {
                        if (((unsigned char)(iFormFlags >> 11) & 1) != 0 || ((unsigned char)(iFormFlags >> 5) & 1) != 0 || Actor_GetCurrentProcessType(m_pObject) != 2) {
                            m_pObject->actorStateFlags |= 0x400;
                            ProcessLists_AddActorToTempChangeList(this, m_pObject);
                        } else {
                            float fHourLastProcessed = m_pObject->pCurrentProcess->fHourLastProcessed;
                            if (fHourLastProcessed == -1.0f) {
                                Actor_InitLastTimeProcessed(m_pObject);
                            } else {
                                float delta = LowListIndex_Delta;
                                if ((LowListIndex_Delta != 0.0f
                                     || LowListIndex_Hour - fHourLastProcessed >= 0.15f / Calendar_GetTimeScale(BSTSingletonSDMBase_pinstanceS_Calendar)
                                     || fHourLastProcessed > LowListIndex_Hour)
                                    && AIProcess_CheckCombatDelayTimer(m_pObject->pCurrentProcess)) {
                                    Actor_Process(m_pObject, delta);
                                }
                            }
                        }
                    }
                }
            }

            ++iCurrentMiddleLowActor;
            if (iCurrentMiddleLowActor >= MiddleLowActorHandleArray.size)
                iCurrentMiddleLowActor = 0;

            bool timedOut;
            if (abCheckTime) {
                timedOut = BSPrecisionTimer_GetTimer() - LowListIndex_Timer > LowListIndex_Timer_iTargetTime;
                LowListIndex_bTimeout = timedOut;
            } else {
                timedOut = LowListIndex_bTimeout;
            }
            if (timedOut)
                break;
            ++v5;
        } while (v5 < MiddleLowActorHandleArray.size);

        if (m_pObject != nullptr) {
            BSHandleRefObject* ref = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->deleteThis();
        }
    }
}
}   // namespace ns_ProcessLists_UpdateMiddleLowList

// @f4 0x140f04dc0  game/ai/ProcessLists.cpp:1049
namespace ns_ProcessLists_UpdateMiddleHighList {
class Actor;
struct AIProcess;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Actor *AsActor();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(entry.object);
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class Actor : public TESObjectREFR {
public:
  char referenceData[0x134 - 0x30];
  unsigned changeFlags;
  char pad2[0x2d0 - 0x138];
  unsigned stateFlags;
  char stateData[0x300 - 0x2d4];
  AIProcess *process;
  static bool flagged(unsigned value, unsigned bit) {
    return ((value >> bit) & 1) != 0;
  }
};

struct AIProcess {
  char pad[0x48];
  float fLastUpdate;
};

struct ProcessLists;
extern int Actor_GetCurrentProcessType(Actor const *self) throw();
extern float Calendar_GetTimeScale(Calendar const *self) throw();
extern bool AIProcess_CheckCombatDelayTimer(AIProcess const *self) throw();
extern void Actor_Process(Actor *self, float afDelta) throw();
extern void ProcessLists_AddActorToTempChangeList(ProcessLists *self, Actor *apActor) throw();
extern __int64 BSPrecisionTimer_GetTimer() throw();

extern void Actor_InitLastTimeProcessed(Actor *) throw();
extern bool LowListIndex_bSleeping, LowListIndex_bTimeout;
extern float LowListIndex_Delta, LowListIndex_Hour;
extern __int64 LowListIndex_Timer, LowListIndex_Timer_iTargetTime;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;

struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct ProcessLists {
  char earlierLists[0x70];
  HandleArray MiddleHighActorHandleArray;
  char processingState[0x20c - 0x88];
  unsigned iCurrentMiddleHighActor;
  void UpdateMiddleHighList(bool abCheckTime);
};

// src: PC_PDB_2019 0x140f04dc0
void ProcessLists::UpdateMiddleHighList(bool abCheckTime) {
  typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
  NiPointer<Actor> spactor;
  if (iCurrentMiddleHighActor >= MiddleHighActorHandleArray.size ||
      LowListIndex_bSleeping)
    iCurrentMiddleHighActor = 0;
  for (unsigned i = 0; i < MiddleHighActorHandleArray.size; ++i) {
    if (abCheckTime)
      LowListIndex_bTimeout = BSPrecisionTimer_GetTimer() - LowListIndex_Timer > LowListIndex_Timer_iTargetTime;
    if (LowListIndex_bTimeout)
      break;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        static_cast<const ActorHandle *>(
            MiddleHighActorHandleArray.data)[iCurrentMiddleHighActor],
        spactor);
    Actor *actor = spactor.ptr;
    if (actor && !Actor::flagged(actor->stateFlags, 9) &&
        !Actor::flagged(actor->iFormFlags, 21) &&
        Actor::flagged(actor->stateFlags, 1) && actor->process) {
      if (!Actor::flagged(actor->iFormFlags, 11) &&
          !Actor::flagged(actor->iFormFlags, 5) && Actor_GetCurrentProcessType(actor) == 1) {
        float last = actor->process->fLastUpdate;
        if (last == -1.0f)
          Actor_InitLastTimeProcessed(actor);
        else {
          float delta = LowListIndex_Delta;
          if ((delta != 0.0f ||
               LowListIndex_Hour - last >= 0.05f / Calendar_GetTimeScale(BSTSingletonSDMBase_pinstanceS_Calendar) ||
               last > LowListIndex_Hour) &&
              AIProcess_CheckCombatDelayTimer(actor->process))
            Actor_Process(actor, delta);
        }
      } else {
        actor->changeFlags |= 0x400;
        ProcessLists_AddActorToTempChangeList(this, actor);
      }
    }
    ++iCurrentMiddleHighActor;
    if (iCurrentMiddleHighActor >= MiddleHighActorHandleArray.size)
      iCurrentMiddleHighActor = 0;
  }
}
}   // namespace ns_ProcessLists_UpdateMiddleHighList

// @f4 0x140f093d0  game/ai/ProcessLists.cpp:2213
typedef uint64_t code_t(...);


extern float fSystemTimeClock;

void ProcessLists_SetSystemTimeClock(uint64_t self,float afvalue)
{
  int i1;

  fSystemTimeClock = afvalue;
  if (100000.0 < afvalue) {
    fSystemTimeClock = 0.0;
  }
  i1 = _isnan((double)fSystemTimeClock);
  if ((i1 == 0) && (i1 = _finite((double)fSystemTimeClock), i1 != 0)) {
    return;
  }
  fSystemTimeClock = 0.0;
  return;
}

// @f4 0x140f11310  game/ai/ProcessLists.cpp:6589
namespace ns_ProcessLists_ActorAndProcess_ctor_BSPointerHandleSmartPointer {




template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        T* p = rhs.m_pObject;
        if (p)
            p->IncRefCount();
        m_pObject = p;
    }
};


template <class I>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
};


class VATS
{
public:
    uint8_t pad0[0x40];
    int eMode;
    uint8_t pad44[0x90 - 0x44];
    Actor* pTarget;
    float GetUpdateMult(const TESObjectREFR* apRef) const;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;

namespace ProcessLists
{
struct ActorAndProcess
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor;
    AIProcess* pProcess;
    float fDelta;

    ActorAndProcess(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspActor, AIProcess* apProcess, float afDelta);
};

// src: PC_PDB_2019 0x140f11310
ActorAndProcess::ActorAndProcess(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspActor, AIProcess* apProcess, float afDelta)
    : spActor(aspActor), pProcess(apProcess), fDelta(afDelta)
{
    if (afDelta == 0.0f)
    {
        fDelta = appTimer_fDelta;
        VATS* pVATS = BSTSingletonSDMBase_pinstanceS_VATS;
        if (pVATS->eMode == ::VATS::VATS_PLAYBACK && spActor.m_pObject == pVATS->pTarget)
            fDelta *= pVATS->GetUpdateMult(spActor.m_pObject);
    }
}
}
}   // namespace ns_ProcessLists_ActorAndProcess_ctor_BSPointerHandleSmartPointer

// @f4 0x140f11650  game/ai/ProcessLists.cpp:837
namespace ns_ProcessLists_DoUpdateLowList {
class Actor;


// Movement and animation state of an actor.  src: CommonLibF4
struct ActorState
{
    uint32_t pad00[2];                 // 0x00 vtable
    uint32_t moveMode : 14;            // 0x08:00
    uint32_t flyState : 3;             // 0x08:14
    uint32_t lifeState : 4;            // 0x08:17
    uint32_t knockState : 4;           // 0x08:21
    uint32_t meleeAttackState : 3;     // 0x08:25
    uint32_t talkingToPlayer : 1;      // 0x08:28
    uint32_t forceRun : 1;             // 0x08:29
    uint32_t forceSneak : 1;           // 0x08:30
    uint32_t headTracking : 1;         // 0x08:31
    uint32_t reanimating : 1;          // 0x0C:00
    uint32_t weaponState : 3;          // 0x0C:01
    uint32_t wantBlocking : 1;         // 0x0C:04
    uint32_t flightBlocked : 1;        // 0x0C:05
    uint32_t recoil : 2;               // 0x0C:06
    uint32_t allowFlying : 1;          // 0x0C:08
    uint32_t staggered : 1;            // 0x0C:09
    uint32_t inWrongProcessLevel : 1;  // 0x0C:10
    uint32_t stance : 3;               // 0x0C:11
    uint32_t gunState : 4;             // 0x0C:14
    uint32_t interactingState : 2;     // 0x0C:18
    uint32_t headTrackRotation : 1;    // 0x0C:20
    uint32_t inSyncAnim : 1;           // 0x0C:21
};

//  src: PDB 1.10.155
class Actor
{
public:
    void DecRef() { handleRefObject.DecRefCount(); }
    void Process(float afDelta);  // src: PC_PDB_2019

    char pad000[0x10];                  // 0x000 vtable, form id, ...
    uint32_t formFlags;                 // 0x010  src: CommonLibF4
    char pad014[0x0C];                  // 0x014
    BSHandleRefObject handleRefObject;  // 0x020  src: F4SE
    char pad030[0xF8];                  // 0x030
    ActorState actorState;              // 0x128  src: CommonLibF4
    char pad138[0x198];                 // 0x138
    uint32_t niFlags;                   // 0x2D0  src: CommonLibF4
    char pad2D4[0x2C];                  // 0x2D4
    AIProcess* currentProcess;          // 0x300  src: CommonLibF4
};


// A handle to an actor, stored in the process lists.  src: PDB 1.10.155
struct BSPointerHandle
{
    uint32_t m_handle;  // 0x00
};

//  src: CommonLibF4
template <class T>
class NiPointer
{
public:
    NiPointer() :
        m_pObject(nullptr)
    {}

    T* get() const { return m_pObject; }

    T* m_pObject;  // 0x00
};

// Drops the reference a handle handed out.  src: CommonLibF4
inline void ReleaseActor(Actor* apActor)
{
    if (apActor != nullptr) {
        apActor->DecRef();
    }
}


// The rotating index of a process list.  src: PDB 1.10.155
struct LowListIndexWrapper
{
    // Hands out the next slot of this pass and says whether it is a real one.
    bool Advance(uint32_t& aiIndex)
    {
        aiIndex = static_cast<uint32_t>(_InterlockedIncrement(&iIndex));
        return aiIndex <= iCount;
    }

    volatile long iIndex;  // 0x00
    uint32_t iStart;       // 0x04
    uint32_t iCount;       // 0x08
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle& ahHandle, NiPointer<Actor>& apActor);
int Actor_GetProcessLevel(Actor* apActor);

extern const float real_3e99999a;       // 0.3 hours
extern LowListIndexWrapper LowListIndex_Wrapper;
extern float LowListIndex_Hour;             // the current game hour
extern float LowListIndex_Delta;             // the time step of this pass
extern bool LowListIndex_bTimeout;              // the pass ran out of time
extern __int64 LowListIndex_Timer;           // start of the pass
extern __int64 LowListIndex_Timer_iTargetTime;           // time budget of the pass
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;         // the calendar singleton

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();  // src: PC_PDB_2019
};

//  src: PDB 1.10.155
class ProcessLists
{
public:
    void AddActorToTempChangeList(Actor* apActor);  // src: PC_PDB_2019

protected:
    void DoUpdateLowList(bool abCheckTime);  // src: PC_PDB_2019 0x140f11650

private:
    struct HandleArray
    {
        BSTArrayHeapAllocator allocator;  // 0x00
        BSTArrayBase base;                // 0x10
    };

    char pad000[0x58];           // 0x000
    HandleArray LowActorHandleArray;  // 0x058  src: PDB 1.10.155
};

// Gives every actor of the low process list its turn, a slice of the list per
// call, and stops when the time budget of the pass is used up.
// Hands out the next slot of this pass. False when the pass is out of time or
// has gone once round the list (the index is then put back).
inline bool NextLowIndex(uint32_t& aiIndex)
{
    if (LowListIndex_bTimeout) {
        return false;
    }
    aiIndex = static_cast<uint32_t>(_InterlockedIncrement(&LowListIndex_Wrapper.iIndex));
    bool bValid = aiIndex <= LowListIndex_Wrapper.iCount;
    if (!bValid) {
        _InterlockedDecrement(&LowListIndex_Wrapper.iIndex);
    }
    return bValid;
}

void ProcessLists::DoUpdateLowList(bool abCheckTime)
{
    const float fMinElapsed = real_3e99999a;

    uint32_t index;
    while (NextLowIndex(index)) {
        uint32_t slot = (LowListIndex_Wrapper.iStart - 1 + index) % LowListIndex_Wrapper.iCount;
        if (slot >= LowActorHandleArray.base.size) {
            return;
        }

        Actor* actor = nullptr;
        {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(reinterpret_cast<const BSPointerHandle*>(LowActorHandleArray.allocator.data)[slot], spactor);
            actor = spactor.get();
        }
        if (actor != nullptr) {
            uint32_t niFlags = actor->niFlags;
            uint8_t uiBit9 = static_cast<uint8_t>(niFlags >> 9);
            if ((uiBit9 & 1) == 0) {
                uint32_t formFlags = actor->formFlags;
                uint8_t uiBit21 = static_cast<uint8_t>(formFlags >> 21);
                if ((uiBit21 & 1) == 0) {
                    uint8_t uiBit1 = static_cast<uint8_t>(niFlags >> 1);
                    if ((uiBit1 & 1) != 0) {
                        AIProcess* process = actor->currentProcess;
                        if (process != nullptr) {
                            if (((static_cast<uint8_t>(formFlags >> 11) & 1) != 0)
                                || ((static_cast<uint8_t>(formFlags >> 5) & 1) != 0)
                                || Actor_GetProcessLevel(actor) != 3) {
                                actor->actorState.inWrongProcessLevel = true;
                                AddActorToTempChangeList(actor);
                            } else {
                                float delta = LowListIndex_Delta;
                                float hourLastProcessed;
                                float elapsed;
                                if (delta != 0.0f
                                    || (hourLastProcessed = process->fHourLastProcessed,
                                        (elapsed = LowListIndex_Hour - hourLastProcessed) >= fMinElapsed / BSTSingletonSDMBase_pinstanceS_Calendar->GetTimeScale())
                                    || elapsed < 0.0f
                                    || hourLastProcessed < 0.0f) {
                                    if (process->CheckCombatDelayTimer()) {
                                        actor->Process(delta);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        if (abCheckTime) {
            LowListIndex_bTimeout = BSPrecisionTimer::GetTimer() - LowListIndex_Timer > LowListIndex_Timer_iTargetTime;
        }
        if (LowListIndex_bTimeout) {
            ReleaseActor(actor);
            return;
        }
        ReleaseActor(actor);
    }
}
}   // namespace ns_ProcessLists_DoUpdateLowList

// @f4 0x140f12080  game/ai/ProcessLists.cpp:534
namespace ns_ActorRelativeToPlayer_Add {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;

    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arRhs)
    {
        iBits = arRhs.iBits;
        return *this;
    }
};



class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class PlayerCharacter : public Actor
{
};

struct NearbyActor
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fDistanceSq;
};

extern PlayerCharacter* pPlayer_2;
extern unsigned int ActorRelativeToPlayer_uiFront;
extern unsigned int ActorRelativeToPlayer_uiCount[];
extern NearbyActor ActorRelativeToPlayer_ActorsA[][64];

namespace ActorRelativeToPlayer
{
    // src: PC_PDB_2019 0x140f12080
    void Add(Actor* apActor);
}

void ActorRelativeToPlayer::Add(Actor* apActor)
{
    unsigned int uiCount = ActorRelativeToPlayer_uiCount[1 - ActorRelativeToPlayer_uiFront];
    if (apActor && apActor != pPlayer_2 && uiCount < 64)
    {
        float fDistanceSq = apActor->GetDistanceSqFromReference(pPlayer_2, false, false, true);
        NearbyActor* pEntry = ActorRelativeToPlayer_ActorsA[1 - ActorRelativeToPlayer_uiFront];
        unsigned int i = 0;
        for (; i < uiCount; ++i, ++pEntry)
        {
            if (fDistanceSq < pEntry->fDistanceSq)
                break;
        }
        if (i < uiCount)
        {
            unsigned int uiBytes = (uiCount - i) * sizeof(NearbyActor);
            memmove_s(pEntry + 1, uiBytes, pEntry, uiBytes);
        }
        pEntry->hActor = apActor->GetActorHandle();
        pEntry->fDistanceSq = fDistanceSq;
        ++ActorRelativeToPlayer_uiCount[1 - ActorRelativeToPlayer_uiFront];
    }
}
}   // namespace ns_ActorRelativeToPlayer_Add
