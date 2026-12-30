// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <windows.h>
#include "TESObjectREFR.h"
#include <stdarg.h>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>
#include "Actor.h"
#include <emmintrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiColor.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "NiAVObject.h"
#include "shared/RefCountedObject.h"
#include "shared/RefCounted.h"
#include "TESForm.h"
#include "shared/BGSEquipIndex.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "shared/RefStub.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "types/BSPackedTaskQueue.h"
#include "types/NiNode.h"
#include "types/BSPackedTask.h"
#include "shared/TESObjectWEAP.h"
#include "types/bhkNPCollisionObject.h"
#include "types/EffectItem.h"
#include "types/TBO_InstanceData.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x140d57f00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TaskQueueInterface_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TaskQueueInterface_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TaskQueueInterface_lambda_3917b636_operator_call

// @f4 0x140d57f50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TaskQueueInterface_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_TaskQueueInterface_lambda_4b841932_operator_call

// @f4 0x140d57fa0  game/misc/TaskQueueInterface.cpp:197
namespace ns_TaskQueueInterface_ProcessQueues {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

class BSPrecisionTimer {
public:
  static __int64 GetTimer();
};

struct BSPackedTask {
  unsigned __int64 data[16];
};

class BSPackedTaskQueue {
public:
  virtual ~BSPackedTaskQueue();
  virtual bool QueueTask(const BSPackedTask &arTask);
  virtual void Unused2();
  virtual void Unused3();
  virtual bool GetNextTask(BSPackedTask &arTask);
  char queueData[0x10];
  unsigned __int64 uiQueuedBytes;
  char queueData2[0x8];
  void (*pUnpackFunc)(const BSPackedTask &arTask);
};

extern float BSPrecisionTimer_fFrequencyMS;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
  BSPackedTaskQueue *pQueue;
  BSPackedTaskQueue *pSecondaryQueue;
  BSPackedTaskQueue *pActiveQueue;
  bool ProcessQueues(float afBudgetMS, unsigned int auiMaxIterations);
};

// src: PC_PDB_2019 0x140d57fa0
bool TaskQueueInterface::ProcessQueues(float afBudgetMS, unsigned int auiMaxIterations) {
  unsigned int uiEmptyQueues = 0;
  __int64 iStartTime = BSPrecisionTimer::GetTimer();
  unsigned int uiIterations = 0;
  __int64 iBudget = (__int64)(BSPrecisionTimer_fFrequencyMS * afBudgetMS);
  do {
    unsigned thread = GetCurrentThreadId();
    long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&ActiveQueueLock.lockCount));
    if (ActiveQueueLock.owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      SafeSleep backoff;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        backoff.Wait();
      }
      ActiveQueueLock.owningThread = thread;
      _mm_mfence();
    }
    TaskQueueInterface_ThreadID = GetCurrentThreadId();
    BSPackedTaskQueue *pqueue = pActiveQueue;
    pActiveQueue = pqueue == pQueue ? pSecondaryQueue : pQueue;
    ActiveQueueLock.Unlock();
    if (!pqueue->uiQueuedBytes) {
      ++uiEmptyQueues;
    } else {
      BSPackedTask task;
      memset(&task, 0, sizeof(task));
      bool bmore;
      do {
        bmore = pqueue->GetNextTask(task);
        if (bmore)
          pqueue->pUnpackFunc(task);
      } while (bmore);
      uiEmptyQueues = 1;
    }
  } while (uiEmptyQueues < 2 && ++uiIterations < auiMaxIterations &&
           BSPrecisionTimer::GetTimer() - iStartTime <= iBudget);
  TaskQueueInterface_ThreadID = 0;
  return uiEmptyQueues >= 2;
}
}   // namespace ns_TaskQueueInterface_ProcessQueues

// @f4 0x140d58140  game/misc/TaskQueueInterface.cpp:253
void TaskQueueInterface_ProcessQueues(void*, float, int);

void TaskQueueInterface_FlushQueues(void* apArg1)
{
    TaskQueueInterface_ProcessQueues(apArg1, 2e+03f, 0x80);
}

// @f4 0x140d58160  game/misc/TaskQueueInterface.cpp:263
namespace ns_TaskQueueInterface_ForceFlushQueues {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

class BSPrecisionTimer {
public:
  static __int64 GetTimer();
};

extern float BSPrecisionTimer_fFrequencyMS;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;


class BSPackedTaskQueue {
public:
  virtual ~BSPackedTaskQueue();
  virtual void Unk1();
  virtual void Unk2();
  virtual void Unk3();
  virtual bool GetNextTask(BSPackedTask &arTask);
  char pad8[0x10];
  void *pTaskBuffer;
  char pad20[8];
  void (*pUnpackFunc)(const BSPackedTask &arTask);
};

class TaskQueueInterface {
public:
  BSPackedTaskQueue *pQueue;
  BSPackedTaskQueue *pSecondaryQueue;
  BSPackedTaskQueue *pActiveQueue;
  void ForceFlushQueues();
};

// src: PC_PDB_2019 0x140d58160
void TaskQueueInterface::ForceFlushQueues() {
  unsigned int uiEmptyCount;
  do {
    uiEmptyCount = 0;
    __int64 iStart = BSPrecisionTimer::GetTimer();
    unsigned int uiPass = 0;
    __int64 iMaxTicks = (__int64)(BSPrecisionTimer_fFrequencyMS * 2000.0f);
    do {
      unsigned thread = GetCurrentThreadId();
      long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&ActiveQueueLock.lockCount));
      if (ActiveQueueLock.owningThread == thread) {
        _InterlockedIncrement(count);
      } else {
        SafeSleep backoff;
        while (_InterlockedCompareExchange(count, 1, 0)) {
          backoff.Wait();
        }
        ActiveQueueLock.owningThread = thread;
        _mm_mfence();
      }
      TaskQueueInterface_ThreadID = GetCurrentThreadId();
      BSPackedTaskQueue *pFlushQueue = pActiveQueue;
      pActiveQueue = pFlushQueue == pQueue ? pSecondaryQueue : pQueue;
      ActiveQueueLock.Unlock();
      if (!pFlushQueue->pTaskBuffer) {
        if (++uiEmptyCount >= 2)
          break;
      } else {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        bool bMore = true;
        while (bMore) {
          bMore = pFlushQueue->GetNextTask(task);
          if (bMore)
            pFlushQueue->pUnpackFunc(task);
        }
        uiEmptyCount = 1;
      }
    } while (++uiPass < 128 && BSPrecisionTimer::GetTimer() - iStart <= iMaxTicks);
    TaskQueueInterface_ThreadID = 0;
  } while (uiEmptyCount < 2);
}
}   // namespace ns_TaskQueueInterface_ForceFlushQueues

// @f4 0x140d58300  game/misc/TaskQueueInterface.cpp:342
namespace ns_TaskQueueInterface_QueueSkyEmittanceUpdate {

class NiNode : public NiAVObject {};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiNode* pNode;
    float fRed;
    uint32_t uiPad14;
    float fGreen;
    uint32_t uiPad1c;
    float fBlue;
    uint8_t ucData[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueSkyEmittanceUpdate(NiNode* __restrict apNode, NiColor* __restrict apEmitColor);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the update of the sky's emittance color.
// src: PC_PDB_2019 0x140d58300
void TaskQueueInterface::QueueSkyEmittanceUpdate(NiNode* __restrict apNode, NiColor* __restrict apEmitColor) {
    BSPackedTask task;
    task.eType = 2;
    task.pNode = apNode;
    task.fRed = apEmitColor->r;
    task.fGreen = apEmitColor->g;
    task.fBlue = apEmitColor->b;
    QueueTask(task);
}
}   // namespace ns_TaskQueueInterface_QueueSkyEmittanceUpdate

// @f4 0x140d583f0  game/misc/TaskQueueInterface.cpp:268
namespace ns_TaskQueueInterface_QueueScriptFunctionCall {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct SCRIPT_PARAMETER {
  const char *paramName;
  unsigned int paramType;
  bool optional;
};

struct SCRIPT_FUNCTION {
  const char *functionName;
  const char *shortName;
  unsigned int output;
  const char *helpString;
  bool referenceFunction;
  unsigned short paramCount;
  SCRIPT_PARAMETER *parameters;
  char rest[0x50 - 0x30];
};

extern SCRIPT_FUNCTION scriptFunctions_2[];
extern bool TaskQueueInterface_bActive;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

union PackedTaskVariantData {
  unsigned int uiValue;
  int iValue;
  float fValue;
  void *pValue;
  TESObjectREFR *pRef;
};

struct BSPackedTask {
  PackedTaskVariantData data[16];
};

class BSPackedTaskQueue {
public:
  virtual ~BSPackedTaskQueue();
  virtual bool QueueTask(const BSPackedTask &arTask);
};

class TaskQueueInterface {
public:
  BSPackedTaskQueue *pQueue;
  BSPackedTaskQueue *pSecondaryQueue;
  BSPackedTaskQueue *pActiveQueue;
  static void TaskUnpackFunc(const BSPackedTask &arTask);
  void QueueScriptFunctionCall(unsigned int aeFunc, TESObjectREFR *apRefObject, ...);
};

// src: PC_PDB_2019 0x140d583f0
void TaskQueueInterface::QueueScriptFunctionCall(unsigned int aeFunc, TESObjectREFR *apRefObject, ...) {
  BSPackedTask task;
  memset(&task, 0, sizeof(task));
  task.data[0].uiValue = 0x1b;
  task.data[1].uiValue = aeFunc;
  task.data[2].pRef = apRefObject;
  if (apRefObject)
    _InterlockedIncrement(&apRefObject->m_uiRefCount);
  va_list argList;
  va_start(argList, apRefObject);
  int iSlot = 3;
  int iCount = scriptFunctions_2[aeFunc - 0x1000].paramCount;
  for (int i = 0; i < iCount; ++i) {
    if (iSlot < 16) {
      switch (scriptFunctions_2[aeFunc - 0x1000].parameters[i].paramType) {
      case 1:
      case 8:
        task.data[iSlot++].iValue = va_arg(argList, int);
        break;
      case 2:
        task.data[iSlot++].fValue = (float)va_arg(argList, double);
        break;
      case 4:
      case 6: {
        TESObjectREFR *pRef = va_arg(argList, TESObjectREFR *);
        task.data[iSlot].pRef = pRef;
        if (pRef)
          _InterlockedIncrement(&pRef->m_uiRefCount);
        ++iSlot;
        break;
      }
      }
    }
  }
  va_end(argList);
  if (TaskQueueInterface_bActive) {
    unsigned int uiMainThread = TaskQueueInterface_ThreadID;
    if (uiMainThread != GetCurrentThreadId()) {
    unsigned thread = GetCurrentThreadId();
    long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&ActiveQueueLock.lockCount));
    if (ActiveQueueLock.owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      SafeSleep backoff;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        backoff.Wait();
      }
      ActiveQueueLock.owningThread = thread;
      _mm_mfence();
    }
    bool bQueued = pActiveQueue->QueueTask(task);
    ActiveQueueLock.Unlock();
    if (bQueued)
      return;
    }
  }
  TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueScriptFunctionCall

// @f4 0x140d585d0  game/misc/TaskQueueInterface.cpp:330
namespace ns_TaskQueueInterface_QueueWeaponFire {
class TESAmmo;
// src: PC_PDB_2019 0x140d585d0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct RefStub {
    uint8_t u0[0x28];
    uint32_t formFlags;
};

struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct BGSEquipIndex {
    uint32_t index;
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    void* weapon;
    uint32_t refHandle;
    uint32_t u14;
    BGSEquipIndex equipIdx;
    uint32_t u1C;
    void* ammo;
    uint8_t u28[0x80 - 0x28];
};
}  // namespace

extern "C" {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, RefStub* ref);
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);
}

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueWeaponFire(TESObjectWEAP* apWeapon, RefStub* apRefObject, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo);
};

void TaskQueueInterface::QueueWeaponFire(TESObjectWEAP* apWeapon, RefStub* apRefObject, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo) {
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    task.type = 0x1C;
    task.weapon = apWeapon;
    uint32_t handle;
    if (apRefObject && (apRefObject->formFlags & 0x3FFu) == 0) {
        handle = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apRefObject);
    }
    task.refHandle = handle;
    task.ammo = apAmmo;
    task.equipIdx = aEquipIndex;
    if (TaskQueueInterface_bActive) {
        uint32_t tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueWeaponFire

// @f4 0x140d589f0  game/misc/TaskQueueInterface.cpp:378
namespace ns_TaskQueueInterface_QueueNodeAttach {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Object
{
    char pad00[8];
    volatile long refCount;
};

struct Request
{
    uint32_t type;
    uint32_t pad04;
    Object* first;
    Object* second;
    uint8_t flagA;
    char pad19[7];
    uint8_t flagB;
    char rest[0x80 - 0x21];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();
struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueNodeAttach(Object* a, Object* b, bool flagA, bool flagB);
};

void TaskQueueInterface::TaskQueueInterface_QueueNodeAttach(Object* apChildNode, Object* apNewParetNode, bool abFirstAvailable, bool abUpdateProperties)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 3;
    task.first = apChildNode;
    task.second = apNewParetNode;
    task.flagB = abUpdateProperties;
    task.flagA = abFirstAvailable;
    _InterlockedIncrement(&apChildNode->refCount);
    _InterlockedIncrement(&apNewParetNode->refCount);
    if (TaskQueueInterface_bActive)
    {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId())
        {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            bool handled = handler->Handle(&task);
            uint32_t expected = ActiveQueueLock_uiLockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                ActiveQueueLock.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueNodeAttach

// @f4 0x140d58ae0  game/misc/TaskQueueInterface.cpp:398
namespace ns_TaskQueueInterface_QueueNodeDetach {
class NiAVObject;
extern "C" {
extern unsigned char TaskQueueInterface_bActive;
extern unsigned TaskQueueInterface_ThreadID;
extern unsigned ActiveQueueLock;
extern unsigned ActiveQueueLock_uiLockCount;
void memset_2(void*, int, int);
void BSSpinLock_Lock(BSSpinLock*, const char*);
void TaskQueueInterface_TaskUnpackFunc(void*);
extern __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
}


// TaskQueueInterface  // src: PDB 1.10.155
class BSPackedTaskQueue;
struct TaskQueueInterface
{
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
    void QueueNodeDetach(NiAVObject* apObject);
};

// BSPackedTask: 0x80 bytes; first TaskData holds an int type code, second holds a pointer.  // src: PDB 1.10.155
struct BSPackedTask
{
    union TaskData
    {
        int iData;
        void* pData;
    };
    TaskData data[16];
};

// TaskQueueInterface::QueueNodeDetach  // src: PDB 1.10.155
void TaskQueueInterface::QueueNodeDetach(NiAVObject* apObject)
{
    if (apObject != nullptr)
    {
        BSPackedTask task;
        memset_2(&task, 0, 0x80);
        task.data[0].iData = 4;
        task.data[1].pData = apObject;
        _InterlockedIncrement(&((RefCountedObject*)apObject)->refCount);

        if (!TaskQueueInterface_bActive)
            goto LABEL_8;
        unsigned int threadId = TaskQueueInterface_ThreadID;
        if (threadId == GetCurrentThreadId())
            goto LABEL_8;

        BSSpinLock* lock = (BSSpinLock*)&ActiveQueueLock;
        BSSpinLock_Lock(lock, nullptr);

        void* queue = pActiveQueue;
        void** vtable = *(void***)queue;
        typedef bool (*PushFn)(void*, BSPackedTask*);
        bool pushed = ((PushFn)vtable[1])(queue, &task);

        unsigned int old = ActiveQueueLock_uiLockCount;
        unsigned int next = old - 1;
        if (next == 0)
        {
            ActiveQueueLock = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, (long)next, (long)old);
        }
        else
        {
            _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
        }

        if (!pushed)
            goto LABEL_8;
        return;

    LABEL_8:
        TaskQueueInterface_TaskUnpackFunc(&task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueNodeDetach

// @f4 0x140d58bb0  game/misc/TaskQueueInterface.cpp:414
namespace ns_TaskQueueInterface_QueueNodeRemoveAllChildren {
struct Message;

struct Msg {
	uint32_t type;
	uint32_t unk04;
	void* payload;
	uint32_t unk10;
	uint32_t unk14;
	uint8_t rest[0x80 - 0x18];
};


struct BSPackedTaskQueue {
	virtual void unk00();
	virtual bool unk08(Msg* msg);
};

struct TaskQueueInterface {
	uint64_t pQueue;
	uint64_t pSecondaryQueue;
	BSPackedTaskQueue* target;
    void QueueNodeRemoveAllChildren(RefCounted* payload);
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;
void TaskQueueInterface_TaskUnpackFunc(Message*);

void TaskQueueInterface::QueueNodeRemoveAllChildren(RefCounted* apNode)
{
	if (apNode == 0)
		return;

	Msg task;
	memset(&task, 0, 0x80);
	task.type = 0x33;
	task.payload = apNode;
	_InterlockedIncrement(&apNode->refCount);

	if (TaskQueueInterface_bActive != 0) {
		uint32_t ownerThread = TaskQueueInterface_ThreadID;
		if (ownerThread != GetCurrentThreadId()) {
			ActiveQueueLock.Lock(0);
			bool handled = target->unk08(&task);
			ActiveQueueLock.Unlock();
			if (handled)
				return;
		}
	}

	TaskQueueInterface_TaskUnpackFunc((Message*)&task);
}
}   // namespace ns_TaskQueueInterface_QueueNodeRemoveAllChildren

// @f4 0x140d58c80  game/misc/TaskQueueInterface.cpp:434
namespace ns_TaskQueueInterface_QueueBiped3DDetach {


// The bits of a handle: an index into the handle table and an age.
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

// A typed handle to an object in the handle table.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : hHandle(arHandle.hHandle) {}

    Handle hHandle;
};

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    uint32_t uiPad04;
    BSUntypedPointerHandle<21, 5> hOwner;
    uint32_t uiPad0c;
    NiAVObject* pObject;
    bool bShouldRetarget3D;
    uint8_t ucData[0x67];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* __restrict apObject,
                            bool abShouldRetarget3D);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the detachment of a biped object from its owner.
// src: PC_PDB_2019 0x140d58c80
void TaskQueueInterface::QueueBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* __restrict apObject,
                                            bool abShouldRetarget3D) {
    if (apObject) {
        BSPackedTask task;
        task.eType = 0x2e;
        task.hOwner = ahOwner.hHandle;
        task.pObject = apObject;
        task.bShouldRetarget3D = abShouldRetarget3D;
        apObject->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueBiped3DDetach

// @f4 0x140d58d70  game/misc/TaskQueueInterface.cpp:452
namespace ns_TaskQueueInterface_QueueSSNRemoveObject {


// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* pObject;
    int32_t iIndex;
    uint8_t ucData[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueSSNRemoveObject(NiAVObject* __restrict apObject, int aiIndex);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the removal of an object from its shadow scene node.
// src: PC_PDB_2019 0x140d58d70
void TaskQueueInterface::QueueSSNRemoveObject(NiAVObject* __restrict apObject, int aiIndex) {
    if (apObject) {
        BSPackedTask task;
        task.eType = 5;
        task.pObject = apObject;
        task.iIndex = aiIndex;
        apObject->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueSSNRemoveObject

// @f4 0x140d59100  game/misc/TaskQueueInterface.cpp:505
namespace ns_TaskQueueInterface_QueueMHEInstantiateHitEffects {

class ActiveEffect;

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    ActiveEffect* pTarget;
    uint8_t ucData[0x70];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueMHEInstantiateHitEffects(ActiveEffect* __restrict apTarget);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the creation of the hit effects of a magic effect.
// src: PC_PDB_2019 0x140d59100
void TaskQueueInterface::QueueMHEInstantiateHitEffects(ActiveEffect* __restrict apTarget) {
    if (apTarget) {
        BSPackedTask task;
        task.eType = 0xf;
        task.pTarget = apTarget;
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueMHEInstantiateHitEffects

// @f4 0x140d591d0  game/misc/TaskQueueInterface.cpp:517
namespace ns_TaskQueueInterface_QueueActiveEffectStart {
class ActiveEffect;
struct Message;

struct Event
{
    uint32_t type;
    uint32_t unk04;
    void* payload;
    uint8_t unk10[0x70];
};

class BSPackedTaskQueue;
struct TaskQueueInterface
{
    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
    void QueueActiveEffectStart(ActiveEffect* payload);
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void memset_2(void* dest, int value, size_t size);
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(Message*);

void TaskQueueInterface::QueueActiveEffectStart(ActiveEffect* apActiveEffect)
{
    if (apActiveEffect == 0)
        return;

    Event task;
    memset_2(&task, 0, 0x80);
    task.type = 0x3b;
    task.payload = apActiveEffect;

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t threadId = TaskQueueInterface_ThreadID;
        if (threadId != GetCurrentThreadId())
        {
            ActiveQueueLock.Lock(0);
            void* target = pActiveQueue;
            bool handled = (*(bool (__fastcall**)(void*, Event*))(*(uint64_t*)target + 8))(target, &task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc((Message*)&task);
}
}   // namespace ns_TaskQueueInterface_QueueActiveEffectStart

// @f4 0x140d592a0  game/misc/TaskQueueInterface.cpp:530
namespace ns_TaskQueueInterface_QueueUpdateDestructibleObject {



class ActorValueInfo;

// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    TESObjectREFR* pObject;
    float fDamage;
    uint32_t uiPad14;
    const ActorValueInfo* pResistance;
    bool bSelfDamage;
    uint8_t ucData[0x5f];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apObject, float afDamage,
                                       const ActorValueInfo* apResistance, bool abSelfDamage);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the update of a destructible reference after it took damage.
// src: PC_PDB_2019 0x140d592a0
void TaskQueueInterface::QueueUpdateDestructibleObject(TESObjectREFR* __restrict apObject, float afDamage,
                                                       const ActorValueInfo* apResistance, bool abSelfDamage) {
    if (apObject) {
        BSPackedTask task;
        task.eType = 7;
        task.pObject = apObject;
        task.fDamage = afDamage;
        task.pResistance = apResistance;
        task.bSelfDamage = abSelfDamage;
        apObject->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueUpdateDestructibleObject

// @f4 0x140d593a0  game/misc/TaskQueueInterface.cpp:547
namespace ns_TaskQueueInterface_QueuePickedUpObjectRemoval {
extern "C" unsigned char TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
extern "C" uint32_t ActiveQueueLock;
extern "C" uint32_t ActiveQueueLock_uiLockCount;
extern "C" void BSSpinLock_Lock(void*, uint32_t);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void*);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

typedef volatile long LockCounter;

// A message block posted to a sink; the engine clears the whole 128-byte block.
struct Message {
    uint32_t kind;
    uint32_t unk04;
    void* source;
    uint8_t flag;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// Reference-counted source object; the counter lives at offset 0x28.
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    volatile long refs;
};

// The sink interface: the second virtual slot handles a message.
struct BSPackedTaskQueue {
    virtual void unk00();
    virtual bool handle(Message* msg);
};

// The owner keeps its sink at offset 0x10.
struct TaskQueueInterface {
    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Posts a message for a source object, retaining the source.  When the calling
// thread already owns the processing lock the message is dispatched directly.
extern "C" void TaskQueueInterface_QueuePickedUpObjectRemoval(TaskQueueInterface* self, TESObjectREFR* apPickUpRef, bool abDelete)
{
    if (!apPickUpRef)
        return;

    Message task;
    memset(&task, 0, sizeof(task));
    task.kind = 0x31;
    task.source = apPickUpRef;
    task.flag = abDelete;
    _InterlockedIncrement(&apPickUpRef->refs);

    bool handled = false;
    if (TaskQueueInterface_bActive) {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            handled = self->pActiveQueue->handle(&task);
            uint32_t count = ActiveQueueLock_uiLockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                ActiveQueueLock = next;
                _mm_mfence();
                _InterlockedCompareExchange(&ActiveQueueLock_uiLockCount,
                                            static_cast<long>(next), static_cast<long>(count));
            } else {
                _InterlockedDecrement(&ActiveQueueLock_uiLockCount);
            }
        }
    }
    if (!handled)
        TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueuePickedUpObjectRemoval

// @f4 0x140d59600  game/misc/TaskQueueInterface.cpp:591
namespace ns_TaskQueueInterface_QueueActorKillAll {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request
{
    uint32_t type;
    uint32_t pad04;
    uint32_t first;
    uint32_t pad0c;
    uint32_t second;
    uint32_t pad14;
    uint8_t flag;
    char rest[0x80 - 0x19];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueActorKillAll();
};

void TaskQueueInterface::TaskQueueInterface_QueueActorKillAll()
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x4b;
    if (TaskQueueInterface_bActive)
    {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId())
        {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            bool handled = handler->Handle(&task);
            uint32_t expected = ActiveQueueLock_uiLockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                ActiveQueueLock.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueActorKillAll

// @f4 0x140d596c0  game/misc/TaskQueueInterface.cpp:599
namespace ns_TaskQueueInterface_QueueActorMeleeAttack {
// addr: 0x140d596c0
// src: PC_PDB_2019 0x140d596c0
// src: public symbol name, PC_PDB_2019 0x140d596c0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern unsigned char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

struct Actor {
    unsigned char beforeHandle[0x28];
    uint32_t m_uiRefCount;
};


struct ActorHandle {
    uint32_t value;
    ActorHandle() {}
    explicit ActorHandle(uint32_t v) : value(v) {}
};

struct HandleManagerInterface {
    // BSPointerHandleManagerInterface<Actor>::CreateHandle
    static ActorHandle BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor* apObject);
};

struct BSPackedTask {
    uint32_t taskType;
    uint32_t reserved0;
    uint32_t actorHandle;
    uint32_t reserved1;
    BGSEquipIndex equipIndex;
    uint32_t reserved2;
    bool inCombatAttack;
    unsigned char reserved3[0x67];
};

struct BSPackedTaskQueue {
    virtual void UnpackTask(BSPackedTask& task);
    virtual bool Push(const BSPackedTask& task);
};

struct TaskQueueInterface {
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    // TaskQueueInterface::TaskUnpackFunc
    static void TaskQueueInterface_TaskUnpackFunc(const BSPackedTask& task);

    void TaskQueueInterface_QueueActorMeleeAttack(Actor* apActor, BGSEquipIndex aEquipIndex, bool abInCombatAttack);
};

static ActorHandle GetHandle(Actor* a)
{
    if ((a->m_uiRefCount & 0x3ff) == 0)
        return ActorHandle(BSUntypedPointerHandle_21_5_hNull);
    return HandleManagerInterface::BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(a);
}

void TaskQueueInterface::TaskQueueInterface_QueueActorMeleeAttack(Actor* apActor, BGSEquipIndex aEquipIndex, bool abInCombatAttack)
{
    if (!apActor)
        return;

    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.taskType = 9;
    task.actorHandle = GetHandle(apActor).value;
    task.equipIndex = aEquipIndex;
    task.inCombatAttack = abInCombatAttack;

    bool pushed = false;
    if (TaskQueueInterface_bActive) {
        const uint32_t ownerThreadId = TaskQueueInterface_ThreadID;
        if (ownerThreadId != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            pushed = pActiveQueue->Push(task);
            ActiveQueueLock.Unlock();
        }
    }
    if (!pushed)
        TaskQueueInterface_TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorMeleeAttack

// @f4 0x140d598b0  game/misc/TaskQueueInterface.cpp:613
namespace ns_TaskQueueInterface_QueueActorKnockExplosion {
struct BSPackedTask;
extern "C" unsigned char TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
extern "C" BSSpinLock ActiveQueueLock;
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

class BSPackedTaskQueue {
public:
    virtual void slot0();
    virtual bool Push(const struct BSPackedTask& task);
};

struct BSPackedTask {
    uint32_t type;                      // +0x00
    uint32_t unk04;                     // +0x04
    Actor* pActor;                      // +0x08
    float fLocationZ;                   // +0x10
    uint32_t unk14;                     // +0x14
    float fMagnitude;                   // +0x18
    uint32_t unk1c;                     // +0x1c
    float fLocationX;                   // +0x20
    uint32_t unk24;                     // +0x24
    float fLocationY;                   // +0x28
    char reserved[0x80 - 0x2c];         // +0x2c, total 0x80 bytes
};

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;          // +0x00
    BSPackedTaskQueue* pSecondaryQueue; // +0x08
    BSPackedTaskQueue* pActiveQueue;    // +0x10

    static void TaskUnpackFunc(const BSPackedTask& task);
    void QueueActorKnockExplosion(Actor* __restrict apActor, float afLocationZ, float afMagnitude, float afLocationX, float afLocationY);
};

// src: PC_PDB_2019 0x140d598b0
void TaskQueueInterface::QueueActorKnockExplosion(Actor* __restrict apActor, float afLocationX, float afLocationY, float afLocationZ, float afMagnitude)
{
    if (!apActor)
        return;

    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 10;
    task.pActor = apActor;
    task.fLocationZ = afLocationX;
    task.fLocationX = afLocationZ;
    task.fLocationY = afMagnitude;
    task.fMagnitude = afLocationY;
    _InterlockedIncrement(&apActor->m_uiRefCount);

    bool queued = false;
    if (TaskQueueInterface_bActive) {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            queued = pActiveQueue->Push(task);
            ActiveQueueLock.Unlock();
        }
    }
    if (!queued)
        TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorKnockExplosion

// @f4 0x140d59c60  game/misc/TaskQueueInterface.cpp:1058
namespace ns_TaskQueueInterface_QueueActorStartCombat {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request
{
    uint32_t type;
    uint32_t pad04;
    uint32_t first;
    uint32_t pad0c;
    uint32_t second;
    uint32_t pad14;
    uint8_t flag;
    char rest[0x80 - 0x19];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();
uint32_t* TESObjectREFR_GetHandle(void* object, uint32_t* out);

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueActorStartCombat(void* a, void* b, bool flag);
};

void TaskQueueInterface::TaskQueueInterface_QueueActorStartCombat(void* arActor, void* arTarget, bool flag)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x61;
    uint32_t tmpA;
    uint32_t tmpB;
    task.first = *TESObjectREFR_GetHandle(arActor, &tmpA);
    task.second = *TESObjectREFR_GetHandle(arTarget, &tmpB);
    task.flag = flag;
    if (TaskQueueInterface_bActive)
    {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId())
        {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            bool handled = handler->Handle(&task);
            uint32_t expected = ActiveQueueLock_uiLockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                ActiveQueueLock.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueActorStartCombat

// @f4 0x140d59f00  game/misc/TaskQueueInterface.cpp:671
namespace ns_TaskQueueInterface_QueueGetUpFromKnock {
struct Message;

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(Message*);

struct Event {
    uint32_t type;
    uint32_t unk04;
    void* payload;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct Actor {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    long m_uiRefCount;
};

struct BSPackedTaskQueue {
    virtual bool unk00(Event* event);
    virtual bool unk08(Event* event);
};

struct TaskQueueInterface {
    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
    void QueueGetUpFromKnock(Actor& target);
};

void TaskQueueInterface::QueueGetUpFromKnock(Actor& arActor)
{
    Event task;
    memset(&task, 0, 0x80);
    task.type = 0xd;
    task.payload = &arActor;
    _InterlockedIncrement(&arActor.m_uiRefCount);

    if (TaskQueueInterface_bActive != 0) {
        uint32_t threadId = TaskQueueInterface_ThreadID;
        if (threadId != GetCurrentThreadId()) {
            ActiveQueueLock.Lock(0);
            BSPackedTaskQueue* dispatcher = pActiveQueue;
            bool handled = dispatcher->unk08(&task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc((Message*)&task);
}
}   // namespace ns_TaskQueueInterface_QueueGetUpFromKnock

// @f4 0x140d59fc0  game/misc/TaskQueueInterface.cpp:871
namespace ns_TaskQueueInterface_QueueHavokInit {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;        // ActiveQueueLock
extern uint32_t ActiveQueueLock_uiLockCount;          // its lock count

class BSHandleRefObject
{
public:
    char pad00[0x28];
    volatile long refCount;             // 0x28
};

class TESObjectREFR : public BSHandleRefObject {};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* ref;                 // 0x08
    char rest[0x80 - 0x10];
};

class BSPackedTaskQueue
{
public:
    virtual void Dummy0();
    virtual bool Add(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueHavokInit(TESObjectREFR* apRef);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

// src: PC_PDB_2019 0x140d59fc0
void TaskQueueInterface::QueueHavokInit(TESObjectREFR* apRef)
{
    if (apRef)
    {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.type = 0x2c;
        task.ref = apRef;
        _InterlockedIncrement(&apRef->refCount);
        if (TaskQueueInterface_bActive)
        {
            uint32_t owner = TaskQueueInterface_ThreadID;
            if (owner != GetCurrentThreadId())
            {
                ActiveQueueLock.Lock();
                bool queued = pActiveQueue->Add(task);
                uint32_t expected = ActiveQueueLock_uiLockCount;
                uint32_t count = expected - 1;
                if (0 == count)
                {
                    ActiveQueueLock.owningThread = 0;
                    _mm_mfence();
                    _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
                }
                else
                {
                    _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
                }
                if (queued)
                    return;
            }
        }
        TaskUnpackFunc(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokInit

// @f4 0x140d5a190  game/misc/TaskQueueInterface.cpp:711
namespace ns_TaskQueueInterface_QueueHavokRemove {
class NiAVObject;
struct Message;

struct BSPackedTaskQueue
{
    virtual void unk00();
    virtual bool unk08(void* event);
};

struct TaskQueueInterface
{
    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
    void QueueHavokRemove(NiAVObject* payload);
};

struct Event
{
    uint32_t type;
    uint32_t unk04;
    void* payload;
    uint8_t rest[0x80 - 0x10];
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void memset_2(void* dest, int value, size_t count);
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(Message*);

void TaskQueueInterface::QueueHavokRemove(NiAVObject* ap3D)
{
    if (ap3D == 0)
        return;

    _InterlockedIncrement((long*)((uint8_t*)ap3D + 8));

    Event task;
    memset_2(&task, 0, 0x80);
    task.type = 0x11;
    task.payload = ap3D;

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t threadId = TaskQueueInterface_ThreadID;
        if (threadId != GetCurrentThreadId())
        {
            ActiveQueueLock.Lock(0);
            BSPackedTaskQueue* target = pActiveQueue;
            bool handled = target->unk08(&task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc((Message*)&task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokRemove

// @f4 0x140d5a350  game/misc/TaskQueueInterface.cpp:791
namespace ns_TaskQueueInterface_QueueHavokCollisionLayerChange {


// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* p3D;
    uint32_t uiLayer;
    uint8_t ucData[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueHavokCollisionLayerChange(NiAVObject* __restrict ap3D, uint32_t auiLayer);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues a change of the collision layer of an object's physics.
// src: PC_PDB_2019 0x140d5a350
void TaskQueueInterface::QueueHavokCollisionLayerChange(NiAVObject* __restrict ap3D, uint32_t auiLayer) {
    if (ap3D) {
        ap3D->IncRefCount();
        BSPackedTask task;
        task.eType = 0x20;
        task.p3D = ap3D;
        task.uiLayer = auiLayer;
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokCollisionLayerChange

// @f4 0x140d5a430  game/misc/TaskQueueInterface.cpp:814
namespace ns_TaskQueueInterface_QueueHavokCollisionFilterChange {


// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    bhkNPCollisionObject* pColObj;
    uint32_t uiFilter;
    uint8_t ucData[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject* apColObj, uint32_t auiFilter);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues a change of the collision filter of a physics object.
// src: PC_PDB_2019 0x140d5a430
void TaskQueueInterface::QueueHavokCollisionFilterChange(bhkNPCollisionObject* apColObj, uint32_t auiFilter) {
    if (apColObj) {
        apColObj->IncRefCount();
        BSPackedTask task;
        task.eType = 0x21;
        task.pColObj = apColObj;
        task.uiFilter = auiFilter;
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokCollisionFilterChange

// @f4 0x140d5a510  game/misc/TaskQueueInterface.cpp:833
namespace ns_TaskQueueInterface_QueueHavokCollisionLayerGroupChange {
enum COL_LAYER {
    COL_LAYER_UNIDENTIFIED = 0
};


struct BSPackedTask {
    uint32_t eType;
    uint32_t pad04;
    NiAVObject* pObject;
    COL_LAYER eLayer;
    uint32_t pad14;
    uint32_t uiGroup;
    uint64_t rest[12];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& aTask);
};

extern bool TaskQueueInterface_bActive;
extern volatile uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    static void TaskUnpackFunc(const BSPackedTask& aTask);
    void QueueHavokCollisionLayerGroupChange(NiAVObject* ap3D, COL_LAYER aeLayer, unsigned int aiGroup);
};

// src: PC_PDB_2019 0x140d5a510
void TaskQueueInterface::QueueHavokCollisionLayerGroupChange(NiAVObject* ap3D, COL_LAYER aeLayer, unsigned int aiGroup) {
    if (!ap3D) {
        return;
    }

    _InterlockedIncrement(&ap3D->m_uiRefCount);

    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.eType = 0x22;
    task.pObject = ap3D;
    task.eLayer = aeLayer;
    task.uiGroup = aiGroup;

    if (TaskQueueInterface_bActive) {
        uint32_t mainThread = TaskQueueInterface_ThreadID;
        if (mainThread != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool queued = pActiveQueue->QueueTask(task);
            ActiveQueueLock.Unlock();
            if (queued) {
                return;
            }
        }
    }

    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokCollisionLayerGroupChange

// @f4 0x140d5a600  game/misc/TaskQueueInterface.cpp:855
namespace ns_TaskQueueInterface_QueueHavokScaleDynamicMass {


// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* p3D;
    float fScale;
    uint8_t ucData[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueHavokScaleDynamicMass(NiAVObject* __restrict ap3D, float afScale);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues a change of the dynamic mass scale of an object's physics.
// src: PC_PDB_2019 0x140d5a600
void TaskQueueInterface::QueueHavokScaleDynamicMass(NiAVObject* __restrict ap3D, float afScale) {
    if (ap3D) {
        ap3D->IncRefCount();
        BSPackedTask task;
        task.eType = 0x23;
        task.p3D = ap3D;
        task.fScale = afScale;
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokScaleDynamicMass

// @f4 0x140d5a6e0  game/misc/TaskQueueInterface.cpp:886
namespace ns_TaskQueueInterface_QueueHavokMove {



// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    TESObjectREFR* pRef;
    uint8_t ucData[0x70];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueHavokMove(TESObjectREFR* apRef);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the update of a reference's physics after it moved.
// src: PC_PDB_2019 0x140d5a6e0
void TaskQueueInterface::QueueHavokMove(TESObjectREFR* apRef) {
    if (apRef) {
        BSPackedTask task;
        task.eType = 0x28;
        task.pRef = apRef;
        apRef->IncRefCount();
        QueueTask(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokMove

// @f4 0x140d5a7b0  game/misc/TaskQueueInterface.cpp:900
namespace ns_TaskQueueInterface_QueueHavokDetach {
class TESObjectREFR;
class TESObjectCELL;
class TESBoundObject;
class TESWaterForm;
class TESFileArray;


struct LOADED_REF_DATA {
    const void* HandleList;
    NiAVObject* m_spData3D;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    uint16_t iFlags;
};

enum LOADED_DATA_FLAGS {
    LOADED_DATA_HAVOK_INITED = 1
};

struct TESObjectREFRVTable {
    const void* precedingSlots[140];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

struct ActorValueChangedEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock mLock;
    SinkArray pSinksA;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    unsigned char cNotifying;
};


class TESObjectREFR {
public:
    const TESObjectREFRVTable* vtable;
    const TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    unsigned char cFormType;

    const void* handleRefVTable;
    long m_uiRefCount;
    const void* activeGraphEventSinkVTable;
    const void* animationGraphEventSinkVTable;
    const void* inventoryEventSinkVTable;
    const void* animationGraphManagerVTable;
    const void* keywordFormVTable;
    const void* actorValueOwnerVTable;
    ActorValueChangedEventSource actorValueChangedEvents;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
};

struct BSPackedTask {
    union PackedTaskVariantData {
        int iData;
        void* pData;
    };

    PackedTaskVariantData pTaskDataA[16];
};

class BSPackedTaskQueue {
public:
    class MessageQueue {
    public:
        virtual ~MessageQueue();
        virtual bool Push(const BSPackedTask& task);
    };

    MessageQueue Queue;
};

class TaskQueueInterface {
public:
    enum PACKED_TASK_TYPES {
        TASK_HAVOKDETACH = 41
    };

    void QueueHavokDetach(TESObjectREFR* apRef);
    static void TaskUnpackFunc(const BSPackedTask& task);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// src: PC_PDB_2019 0x140d5a7b0
void TaskQueueInterface::QueueHavokDetach(TESObjectREFR* apRef)
{
    if (!apRef) {
        return;
    }

    const bool havokInitialized = apRef->pLoadedData
        ? (apRef->pLoadedData->iFlags & LOADED_DATA_HAVOK_INITED) != 0
        : false;
    if (!havokInitialized) {
        return;
    }

    NiAVObject* node = apRef->vtable->Get3D(apRef);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.pTaskDataA[0].iData = TASK_HAVOKDETACH;
    task.pTaskDataA[1].pData = apRef;
    task.pTaskDataA[2].pData = node;
    _InterlockedIncrement(&apRef->m_uiRefCount);
    if (node) {
        _InterlockedIncrement(&node->m_uiRefCount);
    }
    bool queued = false;
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            queued = pActiveQueue->Queue.Push(task);
            ActiveQueueLock.Unlock();
        }
    }
    if (!queued) {
        TaskUnpackFunc(task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueHavokDetach

// @f4 0x140d5a9a0  game/misc/TaskQueueInterface.cpp:1706
namespace ns_TaskQueueInterface_QueueHavokConstrainObjectsAndAdd {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class TESObjectREFR {
public:
    void IncRef() {
        _InterlockedIncrement((long*)(this + 0x28));
    }
};

class NiAVObject {
public:
    void IncRef() {
        _InterlockedIncrement((long*)(this + 8));
    }
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    int32_t i08;
    uint32_t pad0C;
    TESObjectREFR* ref1;
    TESObjectREFR* ref2;
    NiAVObject* obj1;
    NiAVObject* obj2;
    float p1x;
    uint32_t pad34;
    float p1y;
    uint32_t pad3C;
    float p1z;
    uint32_t pad44;
    float p2x;
    uint32_t pad4C;
    float p2y;
    uint32_t pad54;
    float p2z;
    uint32_t pad5C;
    uint32_t u60;
    uint32_t pad64;
    float f68;
    uint32_t pad6C;
    bool b70;
    uint8_t pad71, pad72, pad73;
    uint32_t pad74;
    uint64_t pad78;
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& task);
};

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    uint64_t m00, m08;
    BSPackedTaskQueue* queue;

    static void TaskUnpackFunc(const BSPackedTask& task);
    void QueueHavokConstrainObjectsAndAdd(int32_t a, TESObjectREFR* r1, TESObjectREFR* r2, NiAVObject* o1, NiAVObject* o2, const NiPoint3& p1, const NiPoint3& p2, uint32_t u, float f, bool b);
};

void TaskQueueInterface::QueueHavokConstrainObjectsAndAdd(int32_t aiConstraintType, TESObjectREFR* apRefA, TESObjectREFR* apRefB, NiAVObject* apAttachObjectA, NiAVObject* apAttachObjectB, const NiPoint3& arLocalOffsetA, const NiPoint3& arLocalOffsetB, uint32_t auiOriginalCollisionGroupB, float afDynamicMassScaleB, bool abAdd) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x47;
    task.i08 = aiConstraintType;
    task.ref1 = apRefA;
    task.ref2 = apRefB;
    task.obj1 = apAttachObjectA;
    task.obj2 = apAttachObjectB;
    task.p1x = arLocalOffsetA.x;
    task.p1y = arLocalOffsetA.y;
    task.p1z = arLocalOffsetA.z;
    task.p2x = arLocalOffsetB.x;
    task.p2y = arLocalOffsetB.y;
    task.p2z = arLocalOffsetB.z;
    task.u60 = auiOriginalCollisionGroupB;
    task.f68 = afDynamicMassScaleB;
    task.b70 = abAdd;
    if (apRefA) apRefA->IncRef();
    if (apRefB) apRefB->IncRef();
    if (apAttachObjectA) apAttachObjectA->IncRef();
    if (apAttachObjectB) apAttachObjectB->IncRef();

    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = queue->QueueTask(task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokConstrainObjectsAndAdd

// @f4 0x140d5ac10  game/misc/TaskQueueInterface.cpp:1904
namespace ns_TaskQueueInterface_QueueKillHavok {


// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    NiAVObject* p3D;
    uint8_t ucData[0x70];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueKillHavok(NiAVObject* ap3D);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the removal of an object's physics.
// src: PC_PDB_2019 0x140d5ac10
void TaskQueueInterface::QueueKillHavok(NiAVObject* ap3D) {
    BSPackedTask task;
    task.eType = 0x58;
    task.p3D = ap3D;
    if (ap3D) {
        ap3D->IncRefCount();
    }
    QueueTask(task);
}
}   // namespace ns_TaskQueueInterface_QueueKillHavok

// @f4 0x140d5adb0  game/misc/TaskQueueInterface.cpp:921
namespace ns_TaskQueueInterface_QueueAttachEnchantmentVisuals {



// One queued task: its type and the packed arguments.
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(BSPackedTask)); }

    uint32_t eType;
    TESObjectREFR* pRef;
    uint8_t ucData[0x70];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

// True when the calling thread is the given one.
inline bool IsCurrentThread(uint32_t auiThreadID) {
    return auiThreadID == GetCurrentThreadId();
}

// Set when tasks from other threads go through the queue.
extern bool TaskQueueInterface_bActive;
// The id of the thread that runs the queued tasks.
extern uint32_t TaskQueueInterface_ThreadID;
// Guards the active queue.
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface {
public:
    void QueueAttachEnchantmentVisuals(TESObjectREFR* apRef);
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    inline void QueueTask(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Hands the task to the queue from a worker thread, or runs it at once.
inline void TaskQueueInterface::QueueTask(const BSPackedTask& arTask) {
    if (TaskQueueInterface_bActive && !IsCurrentThread(TaskQueueInterface_ThreadID)) {
        ActiveQueueLock.Lock();
        bool bQueued = pActiveQueue->Push(arTask);
        ActiveQueueLock.Unlock();
        if (bQueued) {
            return;
        }
    }
    TaskUnpackFunc(arTask);
}

// Queues the attachment of a reference's enchantment visuals.
// src: PC_PDB_2019 0x140d5adb0
void TaskQueueInterface::QueueAttachEnchantmentVisuals(TESObjectREFR* apRef) {
    BSPackedTask task;
    task.eType = 0x40;
    task.pRef = apRef;
    if (apRef) {
        apRef->IncRefCount();
    }
    QueueTask(task);
}
}   // namespace ns_TaskQueueInterface_QueueAttachEnchantmentVisuals

// @f4 0x140d5af30  game/misc/TaskQueueInterface.cpp:953
namespace ns_TaskQueueInterface_QueueAttachWeapon {
// An object with an atomic reference count at +0x28.  src: reasoned (lock inc at +0x28)
struct Actor {
    char unk00[0x28];
    volatile long refCount;
};

// An object with an atomic reference count at +8.  src: reasoned (NiRefObject layout)
struct TBO_InstanceData {
    void* vtable;
    volatile long refCount;
};

// A 16-byte value: a key and a reference-counted object.  src: reasoned (copied as two qwords)
struct EventTarget {
    uint64_t key;
    TBO_InstanceData* object;
};

// A 128-byte queued event.  src: reasoned (memset 0x80, type 0x12)
struct QueuedEvent {
    uint32_t type;
    Actor* source;
    EventTarget target;
    uint32_t value;
    char unk24[0x80 - 0x24];
};

// Receives events directly when the queue lock is free.  src: reasoned (vtable slot 1 takes the event)
struct BSPackedTaskQueue {
    virtual void Unk00();
    virtual bool Handle(QueuedEvent* event);
};

// The dispatcher: a sink at +0x10.  src: reasoned
struct TaskQueueInterface {
    char unk00[0x10];
    BSPackedTaskQueue* pActiveQueue;
    void QueueAttachWeapon(Actor* source, const EventTarget& target, uint32_t value);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void TaskQueueInterface_TaskUnpackFunc(QueuedEvent* event);

// Builds an event of type 0x12 and hands it to the sink, or queues it.  src: reasoned
void TaskQueueInterface::QueueAttachWeapon(Actor* apActor, const EventTarget& arWeapon, uint32_t aEquipIndex)
{
    QueuedEvent task;
    memset(&task, 0, sizeof(task));
    task.type = 0x12;
    task.source = apActor;
    task.target.key = arWeapon.key;
    task.target.object = arWeapon.object;
    task.value = aEquipIndex;
    if (apActor)
        _InterlockedIncrement(&apActor->refCount);
    if (arWeapon.object)
        _InterlockedIncrement(&arWeapon.object->refCount);

    if (TaskQueueInterface_bActive) {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            bool handled = pActiveQueue->Handle(&task);
            uint32_t count = ActiveQueueLock.lockCount;
            uint32_t newCount = count - 1;
            if (newCount == 0) {
                ActiveQueueLock.owningThread = newCount;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock.lockCount, newCount, count);
            } else {
                _InterlockedDecrement((long*)&ActiveQueueLock.lockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueAttachWeapon

// @f4 0x140d5b030  game/misc/TaskQueueInterface.cpp:1094
namespace ns_TaskQueueInterface_QueueRemoveWeapon {
// src: PC_PDB_2019 0x140d5b030

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct ActorStub {
    uint8_t u0[0x28];
    volatile long refCount;
};

struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct BGSEquipIndex {
    uint32_t index;
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    ActorStub* actor;
    void* weapon;
    BGSEquipIndex equipIdx;
    uint8_t u1C[0x80 - 0x1C];
};
}  // namespace

extern "C" {
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);
}

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueRemoveWeapon(ActorStub* apActor, TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex);
};

void TaskQueueInterface::QueueRemoveWeapon(ActorStub* apActor, TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex) {
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    task.type = 0x13;
    task.actor = apActor;
    task.weapon = apWeapon;
    task.equipIdx = aEquipIndex;
    if (apActor) {
        _InterlockedIncrement(&apActor->refCount);
    }
    if (TaskQueueInterface_bActive) {
        uint32_t tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveWeapon

// @f4 0x140d5b120  game/misc/TaskQueueInterface.cpp:976
namespace ns_TaskQueueInterface_QueueReparentWeapon {
class TESObjectWEAP;
// src: PC_PDB_2019 0x140d5b120

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct ActorStub {
    uint8_t u0[0x28];
    volatile long refCount;
};

struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct BGSEquipIndex {
    uint32_t index;
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    ActorStub* actor;
    const void* weapon;
    BGSEquipIndex equipIdx;
    uint32_t u1C;
    bool drawn;
    uint8_t u21[0x80 - 0x21];
};
}  // namespace

extern "C" {
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);
}

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueReparentWeapon(ActorStub* apActor, const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abDrawn);
};

void TaskQueueInterface::QueueReparentWeapon(ActorStub* apActor, const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abDrawn) {
    if (!apActor || !apWeapon) {
        return;
    }
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    task.type = 0x14;
    task.drawn = abDrawn;
    task.actor = apActor;
    task.weapon = apWeapon;
    task.equipIdx = aEquipIndex;
    _InterlockedIncrement(&apActor->refCount);
    if (TaskQueueInterface_bActive) {
        uint32_t tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueReparentWeapon

// @f4 0x140d5b220  game/misc/TaskQueueInterface.cpp:997
namespace ns_TaskQueueInterface_QueueAttachTorch {
class TESObjectLIGH;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A four-byte value passed and stored by value.
struct BGSEquipIndex
{
	uint32_t uiIndex;
};

// A queued script event, 0x80 bytes: the kind at +0, the source's handle at +8, the target at +0x10 and a value at
// +0x18; the rest is zero here.
struct QueuedEvent
{
	uint32_t m_kind;
	uint32_t m_unk04;
	uint32_t m_handle;
	uint32_t m_unk0C;
	void* m_target;
	BGSEquipIndex m_value;
	uint32_t m_unk1C;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	void* m_unk68;
	void* m_unk70;
	void* m_unk78;
};

// The handler that may take the event at once (its second virtual).
class BSPackedTaskQueue
{
public:
	virtual void Unk00();
	virtual bool HandleEvent(QueuedEvent* a_event);
};

struct EventSource;

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

const uint32_t* TESObjectREFR_GetHandle(EventSource* a_source, uint32_t* a_handle);
void BSSpinLock_Lock(BSSpinLock* a_lock, int a_unused);
void TaskQueueInterface_TaskUnpackFunc(QueuedEvent* a_event);

inline bool IsOtherThread()
{
	uint32_t owner = TaskQueueInterface_ThreadID;
	return owner != GetCurrentThreadId();
}

struct TaskQueueInterface
{
	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* m_handler;

	void TaskQueueInterface_QueueAttachTorch(EventSource* a_source, TESObjectLIGH* a_target, BGSEquipIndex a_value);
};

// Builds an event of kind 0x30 for a source and a target; when events are handled at once and this is not the
// thread that owns the queue, the handler is offered it under the global lock; otherwise, or when the handler
// declines it, it is queued.
void TaskQueueInterface::TaskQueueInterface_QueueAttachTorch(EventSource* a_source, TESObjectLIGH* apTorch, BGSEquipIndex aEquipIndex)
{
	if (!a_source || !apTorch)
		return;

	QueuedEvent task;
	memset(&task, 0, sizeof(task));
	task.m_kind = 0x30;
	uint32_t handle;
	task.m_handle = *TESObjectREFR_GetHandle(a_source, &handle);
	task.m_target = apTorch;
	task.m_value = aEquipIndex;

	if (TaskQueueInterface_bActive && IsOtherThread())
	{
		BSSpinLock_Lock(&ActiveQueueLock, 0);
		bool handled = m_handler->HandleEvent(&task);
		uint32_t count = ActiveQueueLock.lockCount;
		uint32_t next = count - 1;
		if (next == 0)
		{
			ActiveQueueLock.owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&ActiveQueueLock.lockCount, next, count);
		}
		else
		{
			_InterlockedDecrement((long*)&ActiveQueueLock.lockCount);
		}
		if (handled)
			return;
	}
	TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueAttachTorch

// @f4 0x140d5b320  game/misc/TaskQueueInterface.cpp:1014
namespace ns_TaskQueueInterface_QueueAttachAmmo {
class TESAmmo;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A four-byte value passed and stored by value.
struct BGSEquipIndex
{
	uint32_t uiIndex;
};

// A queued script event, 0x80 bytes: the kind at +0, the source's handle at +8, the target at +0x10 and a value at
// +0x18; the rest is zero here.
struct QueuedEvent
{
	uint32_t m_kind;
	uint32_t m_unk04;
	uint32_t m_handle;
	uint32_t m_unk0C;
	void* m_target;
	BGSEquipIndex m_value;
	uint32_t m_unk1C;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	void* m_unk68;
	void* m_unk70;
	void* m_unk78;
};

// The handler that may take the event at once (its second virtual).
class BSPackedTaskQueue
{
public:
	virtual void Unk00();
	virtual bool HandleEvent(QueuedEvent* a_event);
};

struct EventSource;

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

const uint32_t* TESObjectREFR_GetHandle(EventSource* a_source, uint32_t* a_handle);
void BSSpinLock_Lock(BSSpinLock* a_lock, int a_unused);
void TaskQueueInterface_TaskUnpackFunc(QueuedEvent* a_event);

inline bool IsOtherThread()
{
	uint32_t owner = TaskQueueInterface_ThreadID;
	return owner != GetCurrentThreadId();
}

struct TaskQueueInterface
{
	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* m_handler;

	void TaskQueueInterface_QueueAttachAmmo(EventSource* a_source, TESAmmo* a_target, BGSEquipIndex a_value);
};

// Builds an event of kind 0x2f for a source and a target; when events are handled at once and this is not the
// thread that owns the queue, the handler is offered it under the global lock; otherwise, or when the handler
// declines it, it is queued.
void TaskQueueInterface::TaskQueueInterface_QueueAttachAmmo(EventSource* a_source, TESAmmo* apAmmo, BGSEquipIndex aEquipIndex)
{
	if (!a_source || !apAmmo)
		return;

	QueuedEvent task;
	memset(&task, 0, sizeof(task));
	task.m_kind = 0x2f;
	uint32_t handle;
	task.m_handle = *TESObjectREFR_GetHandle(a_source, &handle);
	task.m_target = apAmmo;
	task.m_value = aEquipIndex;

	if (TaskQueueInterface_bActive && IsOtherThread())
	{
		BSSpinLock_Lock(&ActiveQueueLock, 0);
		bool handled = m_handler->HandleEvent(&task);
		uint32_t count = ActiveQueueLock.lockCount;
		uint32_t next = count - 1;
		if (next == 0)
		{
			ActiveQueueLock.owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&ActiveQueueLock.lockCount, next, count);
		}
		else
		{
			_InterlockedDecrement((long*)&ActiveQueueLock.lockCount);
		}
		if (handled)
			return;
	}
	TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueAttachAmmo

// @f4 0x140d5b500  game/misc/TaskQueueInterface.cpp:1131
namespace ns_TaskQueueInterface_QueueUpdate3D {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

// The dispatch-enabled flag and the cached main-thread id.  src: reasoned name
extern "C" uint8_t TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;

// The event dispatch lock.  src: reasoned name
struct EventLock
{
    uint32_t m_uOwningThread;   // 0x00
    volatile long m_uLockCount; // 0x04
};
extern "C" EventLock ActiveQueueLock;

extern "C" void BSSpinLock_Lock(EventLock* lock, uint32_t spin);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* event);
extern "C" void memset_2(void* destination, int32_t value, size_t size);

// The object that raises the event.  src: reasoned name
struct EventObjectVtbl
{
    void* m_apSlots[0x8c];          // 0x000
    void* (*m_pfnResolve)(void* self);  // 0x460
};

struct TESObjectREFR
{
    EventObjectVtbl* m_pVtable;  // 0x00
    uint8_t m_auGap08[0x20];
    volatile long m_uRefCount;   // 0x28
};

// The event record passed to the handlers.  src: reasoned name
struct DispatchEvent
{
    uint32_t m_uType;      // 0x00
    uint32_t m_uField04;   // 0x04
    void* m_pObject;       // 0x08
    uint32_t m_uArgument;  // 0x10
    uint32_t m_uField14;   // 0x14
    uint8_t m_auRest[0x68];  // 0x18
};

// The object that receives the event.  src: reasoned name
struct DispatchVtbl
{
    void* m_pSlot0;
    bool (*m_pfnDispatch)(void* self, DispatchEvent* event);
};

struct BSPackedTaskQueue
{
    DispatchVtbl* m_pVtable;
};

struct TaskQueueInterface
{
    uint8_t m_auGap00[0x10];
    BSPackedTaskQueue* pActiveQueue;  // 0x10
    void QueueUpdate3D(TESObjectREFR* object, uint32_t argument);
};

// src: reasoned name — raises the object's event, dispatching it under the lock.
void TaskQueueInterface::QueueUpdate3D(TESObjectREFR* apRef, uint32_t aiFlags)
{
    if (!apRef)
        return;
    if (!apRef->m_pVtable->m_pfnResolve(apRef))
        return;

    DispatchEvent task;
    memset_2(&task, 0, sizeof(task));
    task.m_uType = 0x16;
    task.m_pObject = apRef;
    task.m_uArgument = aiFlags;
    _InterlockedIncrement(&apRef->m_uRefCount);

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t mainThread = TaskQueueInterface_ThreadID;
        if (mainThread == GetCurrentThreadId())
            goto dispatch_done;

        BSSpinLock_Lock(&ActiveQueueLock, 0);

        bool handled = pActiveQueue->m_pVtable->m_pfnDispatch(pActiveQueue, &task);

        uint32_t count = ActiveQueueLock.m_uLockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            ActiveQueueLock.m_uOwningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange(&ActiveQueueLock.m_uLockCount, next, count);
        }
        else
        {
            _InterlockedDecrement(&ActiveQueueLock.m_uLockCount);
        }

        if (handled)
            return;
    }

dispatch_done:
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueUpdate3D

// @f4 0x140d5b7b0  game/misc/TaskQueueInterface.cpp:1185
namespace ns_TaskQueueInterface_QueueCharacterReset3D {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class Actor
{
public:
    char pad000[0x28];
    volatile long refCount;             // 0x28
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    Actor* actor;                       // 0x08
    uint8_t reloadAll;                  // 0x10
    uint8_t pad11[7];
    uint32_t additionalFlags;           // 0x18
    uint32_t pad1c;
    uint32_t excludeFlags;              // 0x20
    char rest[0x80 - 0x24];
};

class BSPackedTaskQueue
{
public:
    virtual void v0();
    virtual bool Process(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueCharacterReset3D(Actor* apActor, bool abReloadAll, unsigned int auiAdditionalFlags, unsigned int auiExcludeFlags);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// src: PC_PDB_2019 0x140d5b7b0
void TaskQueueInterface::QueueCharacterReset3D(Actor* apActor, bool abReloadAll, unsigned int auiAdditionalFlags, unsigned int auiExcludeFlags)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x19;
    task.actor = apActor;
    task.reloadAll = abReloadAll;
    task.additionalFlags = auiAdditionalFlags;
    task.excludeFlags = auiExcludeFlags;
    if (apActor)
        _InterlockedIncrement(&apActor->refCount);
    if (TaskQueueInterface_bActive)
    {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId())
        {
            ActiveQueueLock.Lock();
            bool handled = pActiveQueue->Process(task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueCharacterReset3D

// @f4 0x140d5b990  game/misc/TaskQueueInterface.cpp:1255
namespace ns_TaskQueueInterface_QueueActorSetPosition {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

struct Actor {
    unsigned char unk0[0x28];
    long refCount28;
};

struct BSPackedTask {
    int type;
    unsigned int unk04;
    Actor* actor;
    float x;
    unsigned int unk14;
    float y;
    unsigned int unk1C;
    float z;
    unsigned int unk24;
    float f48;
    unsigned int unk2C;
    bool b50;
    unsigned char unk31[7];
    bool b58;
    unsigned char unk39[7];
    void* p60;
    unsigned char unk48[0x38];
};

struct BSPackedTaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    BSPackedTaskQueue* queue;

    void QueueActorSetPosition(Actor* actor, TESObjectCELL* p60, const NiPoint3& pos, float f48, bool b50, bool b58);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5b990
void TaskQueueInterface::QueueActorSetPosition(Actor* apActor, TESObjectCELL* apCell, const NiPoint3& aLocation, float afHeading, bool abUpdatePitchRoll, bool aUpdate3dPosition) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1D;
    task.actor = apActor;
    task.x = aLocation.x;
    task.y = aLocation.y;
    task.z = aLocation.z;
    task.f48 = afHeading;
    task.b50 = abUpdatePitchRoll;
    task.b58 = aUpdate3dPosition;
    task.p60 = apCell;
    if (apActor) {
        _InterlockedIncrement(&apActor->refCount28);
    }
    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = queue->Enqueue(task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorSetPosition

// @f4 0x140d5bac0  game/misc/TaskQueueInterface.cpp:1278
namespace ns_TaskQueueInterface_QueueActorSetRotation {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

struct Actor
{
    char pad00[0x28];
    volatile long refCount;
};

struct NiPoint3 { float x, y, z; };

struct Request
{
    uint32_t type;
    uint32_t pad04;
    Actor* target;      // 0x08
    float x;                        // 0x10
    float pad14;
    float y;                        // 0x18
    float pad1c;
    float z;                        // 0x20
    char rest[0x80 - 0x24];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueActorSetRotation(Actor* target, const NiPoint3& position);
};

void TaskQueueInterface::TaskQueueInterface_QueueActorSetRotation(Actor* arActor, const NiPoint3& arRotation)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1e;
    task.target = arActor;
    task.x = arRotation.x;
    task.y = arRotation.y;
    task.z = arRotation.z;
    _InterlockedIncrement(&arActor->refCount);
    if (TaskQueueInterface_bActive)
    {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId())
        {
            ActiveQueueLock.Lock();
            bool handled = handler->Handle(&task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueActorSetRotation

// @f4 0x140d5bd90  game/misc/TaskQueueInterface.cpp:1317
namespace ns_TaskQueueInterface_QueueActorTriggerPain {
// TaskQueueInterface_QueueActorTriggerPain: stage a state-change message and hand it to the sink on the
// owning thread; otherwise take the global lock and let the sink decide whether
// the slow path is still required.  // src: reasoned name

struct Actor {
    uint8_t pad[0x28];
    volatile long refCount;             // 0x28
};

struct BSPackedTaskQueue {
    virtual void unusedVirtual() = 0;
    virtual bool submit(void* msg) = 0; // second vtable entry
};

struct TaskQueueInterface {
    uint8_t pad[0x10];
    BSPackedTaskQueue* pActiveQueue;                      // 0x10
    void QueueActorTriggerPain(Actor* target, bool valueA, bool valueB);
};

struct Msg {
    uint32_t code;                      // 0x00
    uint8_t pad0[4];                    // 0x04
    Actor* target;              // 0x08
    uint8_t valueA;                     // 0x10
    uint8_t pad1[7];                    // 0x11
    uint8_t valueB;                     // 0x18
    uint8_t pad2[0x67];                 // 0x19
};

extern "C" {
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
    void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
    void TaskQueueInterface_TaskUnpackFunc(Msg* msg);
}

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void TaskQueueInterface::QueueActorTriggerPain(Actor* apActor, bool abVoice, bool abBlur)
{
    Msg task;
    memset(&task, 0, sizeof(task));
    task.code = 0x26;
    task.target = apActor;
    task.valueA = abVoice;
    task.valueB = abBlur;

    if (apActor)
        _InterlockedIncrement(&apActor->refCount);

    if (TaskQueueInterface_bActive) {
        uint32_t mainThreadId = TaskQueueInterface_ThreadID;
        uint32_t currentThreadId = GetCurrentThreadId();
        if (mainThreadId != currentThreadId) {
            BSSpinLock* lock = &ActiveQueueLock;
            BSSpinLock_Lock(lock, 0);
            bool handled = pActiveQueue->submit(&task);
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueActorTriggerPain

// @f4 0x140d5be80  game/misc/TaskQueueInterface.cpp:1331
namespace ns_TaskQueueInterface_QueueActorApplyCriticalStage {
struct BSPackedTask {
    uint32_t taskKind;
    uint32_t field_4;
    Actor* actor;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
    uint64_t field_70;
    uint64_t field_78;
};

struct BSPackedTaskQueue {
    virtual void Reserved0() = 0;
    virtual bool Push(const BSPackedTask& task) = 0;
};

struct TaskQueueInterface {
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* activeQueue;
    void QueueActorApplyCriticalStage(Actor* actor);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void TaskQueueInterface_TaskUnpackFunc(BSPackedTask* task);

// Queues a critical-stage task for the actor when the queue lock can be taken, otherwise runs it here.
void TaskQueueInterface::QueueActorApplyCriticalStage(Actor* apActor) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.taskKind = 0x27;
    task.actor = apActor;
    if (apActor) {
        _InterlockedIncrement(&apActor->m_uiRefCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owningThread = TaskQueueInterface_ThreadID;
        if (owningThread != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            const bool queued = activeQueue->Push(task);
            ActiveQueueLock.Unlock();
            if (queued) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueActorApplyCriticalStage

// @f4 0x140d5c2a0  game/misc/TaskQueueInterface.cpp:1370
namespace ns_TaskQueueInterface_QueueDispelSpell {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A 32-bit handle to an object.
struct ObjectHandle {
    uint32_t value;
};

struct TaskArguments;

// A task for the main thread: what to do, on which object, with which arguments.
struct QueuedTask {
    uint32_t operation;
    uint32_t flags;
    ObjectHandle target;
    uint32_t options;
    TaskArguments* arguments;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// Takes tasks for later.
struct BSPackedTaskQueue {
    virtual ~BSPackedTaskQueue();
    virtual bool Enqueue(const QueuedTask& task);
};

struct TaskQueueInterface {
    void TaskQueueInterface_QueueDispelSpell(const ObjectHandle& target, TaskArguments* arguments);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* queue;
};

// Whether tasks from other threads are queued.
extern bool TaskQueueInterface_bActive;
// The id of the main thread.
extern unsigned long TaskQueueInterface_ThreadID;
// The lock of the task queue.
extern BSSpinLock ActiveQueueLock;

void BSSpinLock_Lock(BSSpinLock* lock, int32_t spinCount);
void TaskQueueInterface_TaskUnpackFunc(QueuedTask* task);

// Gives up one hold on the lock; the last hold clears the owner first.
inline void ReleaseLock(BSSpinLock* lock)
{
    long* lockCount = (long*)&lock->lockCount;
    const uint32_t count = *lockCount;
    const uint32_t remaining = count - 1;
    if (remaining == 0) {
        lock->owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(lockCount, remaining, count);
    } else {
        _InterlockedDecrement(lockCount);
    }
}

// Sends task 0x56 for the target: from another thread it is queued under the queue's lock when queueing is on, and
// run directly when it could not be queued or the caller is the main thread.
void TaskQueueInterface::TaskQueueInterface_QueueDispelSpell(const ObjectHandle& ahTargetActor, TaskArguments* apSpell)
{
    QueuedTask task;
    memset(&task, 0, sizeof(task));
    task.operation = 0x56;
    task.target = ahTargetActor;
    task.arguments = apSpell;

    if (TaskQueueInterface_bActive) {
        const unsigned long mainThread = TaskQueueInterface_ThreadID;
        if (mainThread != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            const bool queued = queue->Enqueue(task);
            ReleaseLock(&ActiveQueueLock);
            if (queued) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueDispelSpell

// @f4 0x140d5c590  game/misc/TaskQueueInterface.cpp:1421
namespace ns_TaskQueueInterface_QueueQuickRelease {
extern "C" void* memset(void* dst, int val, size_t n);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct Handle {
    uint32_t id;
    Handle() {}
    Handle(const Handle& o) : id(o.id) {}
};


struct QuickReleaseParameters {
    void* spell;
    RefStub* pTarget;
    void* source;
    void (*callback)(void*, RefStub*, uint32_t);
    uint32_t payload;
    bool loadCast;
};

struct PackedTask {
    uint32_t type;
    uint32_t pad_04;
    uint32_t casterHandle;
    uint32_t pad_0c;
    void* spell;
    uint32_t targetHandle;
    uint32_t pad_1c;
    void* source;
    uint8_t loadCast;
    char pad_29[7];
    void (*callback)(void*, RefStub*, uint32_t);
    uint32_t payload;
    char rest[0x80 - 0x3C];
};

struct BSPackedTaskQueue {
    virtual void v00();
    virtual bool Push(const PackedTask& task);
};

struct TaskQueueInterface {
    char pad_00[0x10];
    BSPackedTaskQueue* queue;
    void TaskQueueInterface_QueueQuickRelease(RefStub* caster, const QuickReleaseParameters& params);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern Handle BSUntypedPointerHandle_21_5_hNull;
Handle* TESObjectREFR_GetHandle(RefStub* ref, Handle* out);
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);

void TaskQueueInterface::TaskQueueInterface_QueueQuickRelease(RefStub* apCaster, const QuickReleaseParameters& arParams)
{
    if (apCaster) {
        if (arParams.spell) {
            PackedTask task;
            memset(&task, 0, sizeof(task));
            task.type = 0x7e;
            Handle casterTmp;
            task.casterHandle = TESObjectREFR_GetHandle(apCaster, &casterTmp)->id;
            task.spell = arParams.spell;
            Handle targetTmp;
            task.targetHandle = (arParams.pTarget ? Handle(*TESObjectREFR_GetHandle(arParams.pTarget, &targetTmp)) : Handle(BSUntypedPointerHandle_21_5_hNull)).id;
            task.source = arParams.source;
            task.loadCast = arParams.loadCast;
            task.callback = arParams.callback;
            task.payload = arParams.payload;
            bool queued = false;
            if (TaskQueueInterface_bActive) {
                uint32_t owner = TaskQueueInterface_ThreadID;
                if (owner != GetCurrentThreadId()) {
                    ActiveQueueLock.Lock();
                    queued = queue->Push(task);
                    ActiveQueueLock.Unlock();
                }
            }
            if (!queued) {
                TaskQueueInterface_TaskUnpackFunc(&task);
            }
        }
    }
}
}   // namespace ns_TaskQueueInterface_QueueQuickRelease

// @f4 0x140d5cb70  game/misc/TaskQueueInterface.cpp:1518
namespace ns_TaskQueueInterface_QueueAttachHazardLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int A, int B> class BSUntypedPointerHandle {};

template <class T, class U> class BSPointerHandle
{
public:
    BSPointerHandle() throw() : handle(0) {}
    explicit BSPointerHandle(uint32_t h) throw() : handle(h) {}
    uint32_t handle;
};

class Hazard;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

class Hazard
{
public:
    char pad00[0x28];
    uint32_t uiHandleFlags;             // 0x28
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    uint32_t hHazard;                   // 0x08
    char rest[0x80 - 12];
};

class BSPackedTaskQueue
{
public:
    virtual void v0();
    virtual bool Process(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueAttachHazardLight(Hazard* apHazard);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

inline BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > GetHazardHandle(Hazard* apHazard)
{
    if (apHazard && !(apHazard->uiHandleFlags & 0x3ff))
        return BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(apHazard);
}

// src: PC_PDB_2019 0x140d5cb70
void TaskQueueInterface::QueueAttachHazardLight(Hazard* apHazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x38;
    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > handle = GetHazardHandle(apHazard);
    task.hHazard = handle.handle;
    if (TaskQueueInterface_bActive)
    {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId())
        {
            ActiveQueueLock.Lock();
            bool handled = pActiveQueue->Process(task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAttachHazardLight

// @f4 0x140d5d0c0  game/misc/TaskQueueInterface.cpp:1596
namespace ns_TaskQueueInterface_QueueAddDecalEmitter {
class BGSDecalEmitter;
// Game globals and helper routines used by this function.
extern "C" unsigned char TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
extern "C" uint32_t ActiveQueueLock;
extern "C" uint32_t ActiveQueueLock_uiLockCount;
extern "C" void memset_2(void*, int, size_t);
extern "C" void BSSpinLock_Lock(void*, uint32_t);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void*);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

typedef volatile long LockCounter;

// A script message passed to the sink; the engine zeroes the whole block first.
struct ScriptMessage {
    uint32_t kind;
    uint32_t unk04;
    void* source;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// The sink interface: the second virtual slot handles a message.
struct BSPackedTaskQueue {
    virtual void unk00();
    virtual bool handle(ScriptMessage* msg);
};

// The owner keeps its sink at offset 0x10.
struct TaskQueueInterface {
    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// Delivers a message, dispatching it directly when the calling thread already
// owns the processing lock and through the sink otherwise.
extern "C" void TaskQueueInterface_QueueAddDecalEmitter(TaskQueueInterface* self, BGSDecalEmitter* apEmitter)
{
    ScriptMessage task;
    memset_2(&task, 0, sizeof(task));
    task.kind = 0x3f;
    task.source = apEmitter;

    bool handled = false;
    if (TaskQueueInterface_bActive) {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            handled = self->pActiveQueue->handle(&task);
            uint32_t count = ActiveQueueLock_uiLockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                ActiveQueueLock = next;
                _mm_mfence();
                _InterlockedCompareExchange(&ActiveQueueLock_uiLockCount,
                                            static_cast<long>(next), static_cast<long>(count));
            } else {
                _InterlockedDecrement(&ActiveQueueLock_uiLockCount);
            }
        }
    }
    if (!handled)
        TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueAddDecalEmitter

// @f4 0x140d5d180  game/misc/TaskQueueInterface.cpp:1609
namespace ns_TaskQueueInterface_QueueMenuTextureDegrade {
struct LocalMessage;

struct Message
{
    uint32_t type;
    uint32_t unk04;
    uint32_t arg0;
    uint32_t unk0C;
    uint32_t arg1;
    uint32_t unk14;
    uint8_t  rest[0x80 - 0x18];
};

struct BSPackedTaskQueue
{
    virtual bool unk00(Message* msg);
    virtual bool unk08(Message* msg);
};

struct TaskQueueInterface
{
    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* dispatcher;
    void QueueMenuTextureDegrade(uint32_t auiMaxPriority, uint32_t auiAmountToFree);
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(LocalMessage*);

void TaskQueueInterface::QueueMenuTextureDegrade(uint32_t auiMaxPriority, uint32_t auiAmountToFree)
{
    Message task;
    memset(&task, 0, 0x80);
    task.type = 0x41;
    task.arg0 = auiMaxPriority;
    task.arg1 = auiAmountToFree;

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId())
        {
            ActiveQueueLock.Lock(0);
            bool handled = dispatcher->unk08(&task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc((LocalMessage*)&task);
}
}   // namespace ns_TaskQueueInterface_QueueMenuTextureDegrade

// @f4 0x140d5d4b0  game/misc/TaskQueueInterface.cpp:1742
namespace ns_TaskQueueInterface_QueueAddTempEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class BSTempEffect
{
public:
    void* vtbl;                         // 0x00
    volatile long refCount;             // 0x08
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    BSTempEffect* effect;               // 0x08
    char rest[0x80 - 0x10];
};

class BSPackedTaskQueue
{
public:
    virtual void v0();
    virtual bool Process(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueAddTempEffect(BSTempEffect* apEffect);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// src: PC_PDB_2019 0x140d5d4b0
void TaskQueueInterface::QueueAddTempEffect(BSTempEffect* apEffect)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x48;
    task.effect = apEffect;
    _InterlockedIncrement(&apEffect->refCount);
    if (TaskQueueInterface_bActive)
    {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId())
        {
            ActiveQueueLock.Lock();
            bool handled = pActiveQueue->Process(task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddTempEffect

// @f4 0x140d5d6f0  game/misc/TaskQueueInterface.cpp:1202
namespace ns_TaskQueueInterface_QueueDisableReference {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct TESObjectREFR
{
    char pad00[0x28];
    volatile long refCount;
};

struct Request
{
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* first;
    void* second;
    void* third;
    char rest[0x80 - 0x20];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueDisableReference(TESObjectREFR* a);
};

void TaskQueueInterface::TaskQueueInterface_QueueDisableReference(TESObjectREFR* apReference)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x4a;
    task.first = apReference;
    if (apReference)
        _InterlockedIncrement(&apReference->refCount);
    if (TaskQueueInterface_bActive)
    {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId())
        {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            bool handled = handler->Handle(&task);
            uint32_t expected = ActiveQueueLock_uiLockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                ActiveQueueLock.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueDisableReference

// @f4 0x140d5d7b0  game/misc/TaskQueueInterface.cpp:1218
namespace ns_TaskQueueInterface_QueueMoveRefToNewSpace {
class TESObjectCELL;
class TESWorldSpace;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct TESObjectREFR
{
    char pad00[0x28];
    volatile long refCount;
};

struct Request
{
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* first;
    void* second;
    void* third;
    char rest[0x80 - 0x20];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueMoveRefToNewSpace(TESObjectREFR* a, TESObjectCELL* b, TESWorldSpace* c);
};

void TaskQueueInterface::TaskQueueInterface_QueueMoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apCell, TESWorldSpace* apWorld)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x4c;
    task.first = apRef;
    task.second = apCell;
    task.third = apWorld;
    if (apRef)
        _InterlockedIncrement(&apRef->refCount);
    if (TaskQueueInterface_bActive)
    {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId())
        {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            bool handled = handler->Handle(&task);
            uint32_t expected = ActiveQueueLock_uiLockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                ActiveQueueLock.owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
            }
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueMoveRefToNewSpace

// @f4 0x140d5d8a0  game/misc/TaskQueueInterface.cpp:1781
namespace ns_TaskQueueInterface_QueueTutorialMenu {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request
{
    uint32_t type;
    uint32_t pad04;
    uint32_t value;         // 0x08
    char rest[0x80 - 0x0c];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueTutorialMenu(uint32_t value);
};

void TaskQueueInterface::TaskQueueInterface_QueueTutorialMenu(uint32_t aeMessage)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x4f;
    task.value = aeMessage;
    if (TaskQueueInterface_bActive)
    {
    uint32_t owner = TaskQueueInterface_ThreadID;
    if (owner != GetCurrentThreadId())
    {
        BSSpinLock_Lock(&ActiveQueueLock, 0);
        bool handled = handler->Handle(&task);
        uint32_t expected = ActiveQueueLock_uiLockCount;
        uint32_t count = expected - 1;
        if (0 == count)
        {
            ActiveQueueLock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
        }
        if (handled)
            return;
    }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueTutorialMenu

// @f4 0x140d5da50  game/misc/TaskQueueInterface.cpp:1811
namespace ns_TaskQueueInterface_QueueApplyPerk {
class BGSPerk;
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};


class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > refrHandle;
    unsigned int unk0C;
    void* perk;
    int flag1;
    unsigned int unk1C;
    int flag2;
    unsigned char unk24[0x5C];
};

struct BSPackedTaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    BSPackedTaskQueue* queue;

    void QueueApplyPerk(TESObjectREFR* refr, BGSPerk* perk, unsigned char flag1, unsigned char flag2);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5da50
void TaskQueueInterface::QueueApplyPerk(TESObjectREFR* apOwner, BGSPerk* apPerk, unsigned char acOldRank, unsigned char acNewRank) {
    if (!apOwner || !apPerk) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x57;
    task.refrHandle = apOwner->GetHandle();
    task.perk = apPerk;
    task.flag1 = acOldRank;
    task.flag2 = acNewRank;
    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = queue->Enqueue(task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueApplyPerk

// @f4 0x140d5db60  game/misc/TaskQueueInterface.cpp:1830
namespace ns_TaskQueueInterface_QueueSendRaceSwitchComplete {
struct LocalMessage;

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(LocalMessage*);

struct Actor {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    long m_uiRefCount;
};

struct Message {
    uint32_t type;
    uint32_t unk04;
    Actor* payload;
    uint8_t unk10[0x70];
};

class BSPackedTaskQueue;
struct TaskQueueInterface {
    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
    void QueueSendRaceSwitchComplete(Actor* payload);
};

void TaskQueueInterface::QueueSendRaceSwitchComplete(Actor* apActor)
{
    Message task;
    memset(&task, 0, 0x80);
    task.type = 0x51;
    task.payload = apActor;
    if (apActor != 0)
        _InterlockedIncrement(&apActor->m_uiRefCount);

    if (TaskQueueInterface_bActive != 0) {
        uint32_t threadId = TaskQueueInterface_ThreadID;
        if (threadId != GetCurrentThreadId()) {
            ActiveQueueLock.Lock(0);
            void* target = pActiveQueue;
            bool handled = (*(bool (__fastcall**)(void*, Message*))(*(uint64_t*)target + 8))(target, &task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc((LocalMessage*)&task);
}
}   // namespace ns_TaskQueueInterface_QueueSendRaceSwitchComplete

// @f4 0x140d5dc20  game/misc/TaskQueueInterface.cpp:1845
namespace ns_TaskQueueInterface_QueueUpdateActorInWater {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request
{
    uint32_t type;
    uint32_t pad04;
    uint32_t id;
    uint32_t pad0c;
    uint8_t flag;
    char rest[0x80 - 0x11];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueUpdateActorInWater(const uint32_t* id, bool flag);
};

void TaskQueueInterface::TaskQueueInterface_QueueUpdateActorInWater(const uint32_t* ahActor, bool abAdd)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x52;
    task.id = *ahActor;
    task.flag = abAdd;
    if (TaskQueueInterface_bActive)
    {
    uint32_t owner = TaskQueueInterface_ThreadID;
    if (owner != GetCurrentThreadId())
    {
        BSSpinLock_Lock(&ActiveQueueLock, 0);
        bool handled = handler->Handle(&task);
        uint32_t expected = ActiveQueueLock_uiLockCount;
        uint32_t count = expected - 1;
        if (0 == count)
        {
            ActiveQueueLock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
        }
        if (handled)
            return;
    }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueUpdateActorInWater

// @f4 0x140d5e1f0  game/misc/TaskQueueInterface.cpp:1963
namespace ns_TaskQueueInterface_QueueVATSOcclusionQuery {
struct VatsEffectTarget {
    volatile long refCount;
};

// A counted pointer; the count is at the start of the object.  src: modding community (BSTSmartPointer)
struct TargetPointer {
    VatsEffectTarget* target;
};

// A queued engine message.
struct EngineMessage {
    uint32_t type;
    VatsEffectTarget* target;
    uint8_t unk10[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk00();
    virtual bool Handle(EngineMessage* message);
};

struct TaskQueueInterface {
    uint8_t unk00[0x10];
    BSPackedTaskQueue* pActiveQueue;
    void QueueVATSOcclusionQuery(TargetPointer* target);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void TaskQueueInterface_TaskUnpackFunc(EngineMessage* message);

inline void Unlock(BSSpinLock* lock) {
    lock->Unlock();
}

// Sends a type 0x5d message for target: off the main thread the handler may take it directly, otherwise it is queued.
void TaskQueueInterface::QueueVATSOcclusionQuery(TargetPointer* arspTarget) {
    EngineMessage task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5d;
    if (arspTarget->target) {
        _InterlockedIncrement(&arspTarget->target->refCount);
    }
    task.target = arspTarget->target;
    if (TaskQueueInterface_bActive) {
        uint32_t mainThread = TaskQueueInterface_ThreadID;
        if (mainThread != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            bool handled = pActiveQueue->Handle(&task);
            Unlock(&ActiveQueueLock);
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueVATSOcclusionQuery

// @f4 0x140d5e2c0  game/misc/TaskQueueInterface.cpp:1977
namespace ns_TaskQueueInterface_QueueVATSEffectDisable {
// Stand-in for the packed task: first dword is the task type, the rest is payload.
struct BSPackedTask {
    uint32_t type;
    unsigned char payload[0x7c];
};

// Stand-in for the packed task queue: slot 1 pushes one task and reports whether it was queued.
struct BSPackedTaskQueue {
    virtual void Reserved0();
    virtual bool TryPush(const BSPackedTask& task);
};

// Stand-in for the owning object: only the queue pointer used here, at its real offset.
struct TaskQueueInterface {
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
    void QueueVATSEffectDisable();
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern BSSpinLock ActiveQueueLock;
extern uint32_t TaskQueueInterface_ThreadID;
extern bool TaskQueueInterface_bActive;

void TaskQueueInterface_TaskUnpackFunc(BSPackedTask* task);

// Queues a VATS-disable task on the active queue when the queue is in use by another thread,
// otherwise runs it directly.
void TaskQueueInterface::QueueVATSEffectDisable() {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5e;
    bool queued = false;
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            queued = pActiveQueue->TryPush(task);
            ActiveQueueLock.Unlock();
        }
    }
    if (!queued) {
        TaskQueueInterface_TaskUnpackFunc(&task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueVATSEffectDisable

// @f4 0x140d5e480  game/misc/TaskQueueInterface.cpp:2010
namespace ns_TaskQueueInterface_QueuePlayerPassTime {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct TaskMessage {
    uint32_t type;
    uint32_t unk04;
    uint32_t value;
    uint32_t unk0C;
    bool flag;
    uint8_t payload[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool TryPush(TaskMessage* message);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void TaskQueueInterface_TaskUnpackFunc(TaskMessage* message);

inline bool IsMainThread()
{
    uint32_t mainThread = TaskQueueInterface_ThreadID;
    return mainThread == GetCurrentThreadId();
}

inline void UnlockSpinLock(BSSpinLock& lock)
{
    lock.Unlock();
}

struct TaskQueueInterface {
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* queue;

    void TaskQueueInterface_QueuePlayerPassTime(int value, bool flag);
};

// Builds a type-100 message; off the main thread it is queued when possible, otherwise it is handled at once.
void TaskQueueInterface::TaskQueueInterface_QueuePlayerPassTime(int aiHours, bool abAllowAutoSave)
{
    TaskMessage task;
    memset(&task, 0, sizeof(task));
    task.type = 100;
    task.value = aiHours;
    task.flag = abAllowAutoSave;
    if (TaskQueueInterface_bActive && !IsMainThread()) {
        BSSpinLock_Lock(&ActiveQueueLock, 0);
        bool queued = queue->TryPush(&task);
        UnlockSpinLock(ActiveQueueLock);
        if (queued) {
            return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueuePlayerPassTime

// @f4 0x140d5e610  game/misc/TaskQueueInterface.cpp:2030
namespace ns_TaskQueueInterface_QueueClosePipboy {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A message for the handler: its type and an argument block.
struct HandlerMessage {
    uint32_t type;
    uint32_t arguments[31];
};

// Receives messages posted from other threads.
class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Post(HandlerMessage& message);
};

struct TaskQueueInterface {
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* listener;

    void TaskQueueInterface_QueueClosePipboy();
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);
void TaskQueueInterface_TaskUnpackFunc(HandlerMessage& message);

// Whether the caller runs on the thread that handles messages.
inline bool IsOwningThread()
{
    uint32_t owningThread = TaskQueueInterface_ThreadID;
    return owningThread == GetCurrentThreadId();
}

// Sends message 0x66: posted to the listener when called off the owning thread, otherwise handled at once.
void TaskQueueInterface::TaskQueueInterface_QueueClosePipboy()
{
    HandlerMessage task;
    memset(&task, 0, sizeof(task));
    task.type = 0x66;
    if (TaskQueueInterface_bActive && !IsOwningThread()) {
        BSSpinLock_Lock(&ActiveQueueLock, 0);
        bool posted = listener->Post(task);
        ActiveQueueLock.Unlock();
        if (posted) {
            return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueClosePipboy

// @f4 0x140d5e6d0  game/misc/TaskQueueInterface.cpp:2038
namespace ns_TaskQueueInterface_QueueTogglePipboyLight {
struct Message {
	uint32_t type;
	uint8_t unk04[0x7C];
};

struct BSPackedTaskQueue {
	virtual void unk00();
	virtual bool unk08(Message* message);
};

struct TaskQueueInterface {
	uint64_t pQueue;
	uint64_t pSecondaryQueue;
	BSPackedTaskQueue* handler;
    void QueueTogglePipboyLight();
};

extern uint8_t TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void memset_2(void* dest, int value, size_t size);
void TaskQueueInterface_TaskUnpackFunc(Message* message);

void TaskQueueInterface::QueueTogglePipboyLight()
{
	Message task;
	memset_2(&task, 0, 0x80);
	task.type = 0x67;

	if (TaskQueueInterface_bActive != 0) {
		uint32_t threadId = TaskQueueInterface_ThreadID;
		if (threadId != GetCurrentThreadId()) {
			ActiveQueueLock.Lock(0);
			bool handled = handler->unk08(&task);
			ActiveQueueLock.Unlock();
			if (handled)
				return;
		}
	}

	TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueTogglePipboyLight

// @f4 0x140d5e870  game/misc/TaskQueueInterface.cpp:2076
namespace ns_TaskQueueInterface_QueueLooksMenuPick {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// 0x80-byte message block, zero-filled before use.
struct QueuedMessage {
    uint32_t type;   // 0x00
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Post(QueuedMessage* message);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void TaskQueueInterface_TaskUnpackFunc(QueuedMessage* message);

inline bool IsOwningThread()
{
    uint32_t owningThread = TaskQueueInterface_ThreadID;
    return owningThread == GetCurrentThreadId();
}

struct TaskQueueInterface {
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* sink;   // 0x10

    void TaskQueueInterface_QueueLooksMenuPick();
};

// Sends message 0x69: queued through the sink when called off the owning thread, else handled directly.
void TaskQueueInterface::TaskQueueInterface_QueueLooksMenuPick()
{
    QueuedMessage task;
    memset(&task, 0, sizeof(task));
    task.type = 0x69;
    if (TaskQueueInterface_bActive && !IsOwningThread()) {
        ActiveQueueLock.Lock();
        bool posted = sink->Post(&task);
        ActiveQueueLock.Unlock();
        if (posted)
            return;
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueLooksMenuPick

// @f4 0x140d5eb10  game/misc/TaskQueueInterface.cpp:2123
namespace ns_TaskQueueInterface_QueueActorHeadPostLoad {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSFaceGenPendingHeadData
{
    char pad[0x30];
    volatile long refCount;     // 0x30
};

struct Request
{
    uint32_t type;
    uint32_t pad04;
    BSFaceGenPendingHeadData* target;   // 0x08
    char rest[0x80 - 0x10];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueActorHeadPostLoad(BSFaceGenPendingHeadData* target);
};

void TaskQueueInterface::TaskQueueInterface_QueueActorHeadPostLoad(BSFaceGenPendingHeadData* apPendingHeadData)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6c;
    task.target = apPendingHeadData;
    _InterlockedIncrement(&apPendingHeadData->refCount);
    if (TaskQueueInterface_bActive)
    {
    uint32_t owner = TaskQueueInterface_ThreadID;
    if (owner != GetCurrentThreadId())
    {
        BSSpinLock_Lock(&ActiveQueueLock, 0);
        bool handled = handler->Handle(&task);
        uint32_t expected = ActiveQueueLock_uiLockCount;
        uint32_t count = expected - 1;
        if (0 == count)
        {
            ActiveQueueLock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
        }
        if (handled)
            return;
    }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueActorHeadPostLoad

// @f4 0x140d5ee70  game/misc/TaskQueueInterface.cpp:2191
namespace ns_TaskQueueInterface_QueueTransferActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


template <uint32_t BITS, uint32_t FLAGS>
class BSUntypedPointerHandle
{
public:
    uint32_t m_Index;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle(const BSPointerHandle& other) { this->m_Index = other.m_Index; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class ActiveEffect
{
public:
    bool IsQueued() const { return (uiFlags >> 30) & 1; }

    void* vtbl;                 // 0x00
    volatile long refCount;     // 0x08
    char pad0C[0x84 - 0x0C];
    uint32_t uiFlags;           // 0x84
};

struct BSPackedTask
{
    uint32_t type;
    uint32_t pad04;
    uint32_t from;              // 0x08
    uint32_t pad0C;
    uint32_t to;                // 0x10
    uint32_t pad14;
    ActiveEffect* effect;       // 0x18
    char rest[0x80 - 0x20];
};

class BSPackedTaskQueue
{
public:
    virtual void v0();
    virtual bool Process(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueTransferActiveEffect(RefHandle ahFromTarget, RefHandle ahToTarget, ActiveEffect& arEffect);
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// src: PC_PDB_2019 0x140d5ee70
void TaskQueueInterface::QueueTransferActiveEffect(RefHandle ahFromTarget, RefHandle ahToTarget, ActiveEffect& arEffect)
{
    if (arEffect.IsQueued())
        return;
    arEffect.uiFlags |= 0x40000000;
    BSPackedTask task;
    _InterlockedIncrement(&arEffect.refCount);
    memset(&task, 0, sizeof(task));
    task.type = 0x70;
    task.from = ahFromTarget.m_Index;
    task.to = ahToTarget.m_Index;
    task.effect = &arEffect;
    if (TaskQueueInterface_bActive)
    {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId())
        {
            ActiveQueueLock.Lock();
            bool handled = pActiveQueue->Process(task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueTransferActiveEffect

// @f4 0x140d5ef70  game/misc/TaskQueueInterface.cpp:2213
namespace ns_TaskQueueInterface_QueueBreakableParticleFX {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


struct Message {
    uint32_t type;
    uint32_t pad04;
    uint32_t value;
    uint32_t pad0c;
    RefCounted* object;
    uint8_t rest[0x68];
};

struct BSPackedTaskQueue {
    virtual void Unknown0();
    virtual bool Post(Message* message);
};

struct TaskQueueInterface {
    uint8_t pad00[0x10];
    BSPackedTaskQueue* pActiveQueue;
    void QueueBreakableParticleFX(uint32_t value, RefCounted* object);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void TaskQueueInterface_TaskUnpackFunc(Message* message);

// src: reasoned
void TaskQueueInterface::QueueBreakableParticleFX(uint32_t aMaterial, RefCounted* arTarget) {
    Message task;
    memset(&task, 0, sizeof(task));
    task.type = 0x74;
    task.value = aMaterial;
    _InterlockedIncrement(&arTarget->refCount);
    task.object = arTarget;
    if (TaskQueueInterface_bActive) {
        uint32_t mainThread = TaskQueueInterface_ThreadID;
        if (mainThread == GetCurrentThreadId()) {
            TaskQueueInterface_TaskUnpackFunc(&task);
            return;
        }
        ActiveQueueLock.Lock();
        bool posted = pActiveQueue->Post(&task);
        ActiveQueueLock.Unlock();
        if (posted) return;
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueBreakableParticleFX

// @f4 0x140d5f120  game/misc/TaskQueueInterface.cpp:2249
namespace ns_TaskQueueInterface_QueueRebuildBendableSpline {
class TESObjectREFR;
struct NiRefObject { void* vtbl; long refCount; };
struct BSPackedTask {
    unsigned int type;
    unsigned int pad4;
    unsigned int handle;
    unsigned int pad12;
    unsigned char flag;
    unsigned char pad1[7];
    NiRefObject* node;
    unsigned char rest[0x80 - 0x20];
};
struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool Push(const BSPackedTask& t);
};
class BSPackedTaskQueue;
struct TaskQueueInterface {
    BSPackedTaskQueue* pad0;
    BSPackedTaskQueue* pad8;
    BSPackedTaskQueue* queue;
    void QueueRebuildBendableSpline(TESObjectREFR& ref, bool createPhysics, NiRefObject* child);
};

extern bool TESObjectREFR_IsSpline(TESObjectREFR* r);
extern unsigned int* TESObjectREFR_GetHandle(TESObjectREFR* r, unsigned int* tmp);
extern void TaskQueueInterface_TaskUnpackFunc(BSPackedTask* t);
extern bool TaskQueueInterface_bActive;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void TaskQueueInterface::QueueRebuildBendableSpline(TESObjectREFR& arRef, bool aCreatePhysics, NiRefObject* apChildNode)
{
    if (TESObjectREFR_IsSpline(&arRef)) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.type = 0x76;
        unsigned int tmp;
        task.handle = *TESObjectREFR_GetHandle(&arRef, &tmp);
        task.flag = aCreatePhysics;
        task.node = apChildNode;
        if (apChildNode) _InterlockedIncrement(&apChildNode->refCount);
        if (TaskQueueInterface_bActive) {
          unsigned int owner = TaskQueueInterface_ThreadID;
          if (owner != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = queue->Push(task);
            ActiveQueueLock.Unlock();
            if (ok) return;
          }
        }
        TaskQueueInterface_TaskUnpackFunc(&task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueRebuildBendableSpline

// @f4 0x140d5f230  game/misc/TaskQueueInterface.cpp:2272
namespace ns_TaskQueueInterface_QueueRepairWorkshopObject {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace Workshop {
bool IsWorkshopItem(const TESObjectREFR& arRef);
}

// One queued task: its type, then the type's arguments.
struct BSPackedTask {
    uint32_t eType;                        // +0x00
    uint32_t pad04;
    BSPointerHandle<TESObjectREFR> hRef;   // +0x08
    uint8_t data[0x80 - 0x0c];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& arTask);
};

// The lock of the active queue, and the thread that runs the queued tasks.
extern BSSpinLock ActiveQueueLock;
extern uint32_t TaskQueueInterface_ThreadID;
extern bool TaskQueueInterface_bActive;

class TaskQueueInterface {
public:
    void QueueRepairWorkshopObject(TESObjectREFR& arRef);
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    // Whether the caller is the thread that runs the queued tasks.
    static bool IsTaskThread() {
        const uint32_t taskThread = TaskQueueInterface_ThreadID;
        return taskThread == GetCurrentThreadId();
    }

    // Queues the task on the active queue when tasks are queued and the caller is not the task thread.
    bool QueueTask(const BSPackedTask& arTask) {
        bool bQueued = false;
        if (TaskQueueInterface_bActive && !IsTaskThread()) {
            ActiveQueueLock.Lock();
            bQueued = pActiveQueue->QueueTask(arTask);
            ActiveQueueLock.Unlock();
        }
        return bQueued;
    }

    BSPackedTaskQueue* pQueue;            // +0x00
    BSPackedTaskQueue* pSecondaryQueue;   // +0x08
    BSPackedTaskQueue* pActiveQueue;      // +0x10
};

// Repairs a workshop object on the task thread (task type 0x7d), or right away when tasks are not queued.
// src: PC_PDB_2019 0x140d5f230
void TaskQueueInterface::QueueRepairWorkshopObject(TESObjectREFR& arRef) {
    if (Workshop::IsWorkshopItem(arRef)) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.eType = 0x7d;
        task.hRef = arRef.GetHandle();
        if (!QueueTask(task)) {
            TaskUnpackFunc(task);
        }
    }
}
}   // namespace ns_TaskQueueInterface_QueueRepairWorkshopObject

// @f4 0x140d5f310  game/misc/TaskQueueInterface.cpp:2290
namespace ns_TaskQueueInterface_QueueProcessWorkshopSwitchEvent {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};


class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

namespace Workshop {
    bool IsWorkshopActi(const TESObjectREFR& r);
    bool IsWorkshopItem(const TESObjectREFR& r);
}

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h1;
    unsigned int unk0C;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h2;
    unsigned int unk14;
    bool flag;
    unsigned char unk19[0x67];
};

struct BSPackedTaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    BSPackedTaskQueue* queue;

    void QueueProcessWorkshopSwitchEvent(TESObjectREFR& a1, TESObjectREFR& a2, bool flag);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5f310
void TaskQueueInterface::QueueProcessWorkshopSwitchEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arRef, bool aOpen) {
    if (!Workshop::IsWorkshopActi(arWorkshop) || !Workshop::IsWorkshopItem(arRef)) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7F;
    task.h1 = arWorkshop.GetHandle();
    task.h2 = arRef.GetHandle();
    task.flag = aOpen;
    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = queue->Enqueue(task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueProcessWorkshopSwitchEvent

// @f4 0x140d5f430  game/misc/TaskQueueInterface.cpp:2311
namespace ns_TaskQueueInterface_QueueProcessWorkshopDestructionEvent {
class TESObjectREFR;
struct BSPackedTask {
    unsigned int type;
    unsigned int pad4;
    unsigned int handleA;
    unsigned int pad12;
    unsigned int handleB;
    unsigned int pad20;
    unsigned char flagA;
    unsigned char pad25[7];
    unsigned char flagB;
    unsigned char rest[0x80 - 0x21];
};
struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool Push(const BSPackedTask& t);
};
struct TaskQueueInterface {
    BSPackedTaskQueue* pad0;
    BSPackedTaskQueue* pad8;
    BSPackedTaskQueue* queue;
    void QueueProcessWorkshopDestructionEvent(TESObjectREFR& a, TESObjectREFR& b, bool flagA, bool flagB);
};

extern bool Workshop_IsWorkshopActi(TESObjectREFR* r);
extern bool Workshop_IsWorkshopItem(TESObjectREFR* r);
extern unsigned int* TESObjectREFR_GetHandle(TESObjectREFR* r, unsigned int* tmp);
extern void TaskQueueInterface_TaskUnpackFunc(BSPackedTask* t);
extern bool TaskQueueInterface_bActive;
extern unsigned int TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void TaskQueueInterface::QueueProcessWorkshopDestructionEvent(TESObjectREFR& arWorkshop, TESObjectREFR& arRef, bool aDestroyed, bool aRepaired)
{
    if (Workshop_IsWorkshopActi(&arWorkshop) && Workshop_IsWorkshopItem(&arRef)) {
        BSPackedTask task;
        memset(&task, 0, sizeof(task));
        task.type = 0x80;
        unsigned int tmpA;
        unsigned int tmpB;
        task.handleA = *TESObjectREFR_GetHandle(&arWorkshop, &tmpB);
        task.handleB = *TESObjectREFR_GetHandle(&arRef, &tmpA);
        task.flagA = aDestroyed;
        task.flagB = aRepaired;
        if (TaskQueueInterface_bActive) {
          unsigned int owner = TaskQueueInterface_ThreadID;
          if (owner != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = queue->Push(task);
            ActiveQueueLock.Unlock();
            if (ok) return;
          }
        }
        TaskQueueInterface_TaskUnpackFunc(&task);
    }
}
}   // namespace ns_TaskQueueInterface_QueueProcessWorkshopDestructionEvent

// @f4 0x140d5f560  game/misc/TaskQueueInterface.cpp:2330
namespace ns_TaskQueueInterface_QueueRefillSharedWorkshopContainer {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask
{
    uint32_t type;
    char pad04[0x7c];
};

class BSPackedTaskQueue
{
public:
    virtual void v0();
    virtual bool Process(const BSPackedTask& task);
};

class TaskQueueInterface
{
public:
    void QueueRefillSharedWorkshopContainer();
    static void TaskUnpackFunc(const BSPackedTask& task) throw();

    BSPackedTaskQueue* pQueue;          // 0x00
    BSPackedTaskQueue* pSecondaryQueue; // 0x08
    BSPackedTaskQueue* pActiveQueue;    // 0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// src: PC_PDB_2019 0x140d5f560
void TaskQueueInterface::QueueRefillSharedWorkshopContainer()
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x81;
    if (TaskQueueInterface_bActive)
    {
        uint32_t ownerThread = TaskQueueInterface_ThreadID;
        if (ownerThread != GetCurrentThreadId())
        {
            ActiveQueueLock.Lock();
            bool handled = pActiveQueue->Process(task);
            ActiveQueueLock.Unlock();
            if (handled)
                return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRefillSharedWorkshopContainer

// @f4 0x140d5f620  game/misc/TaskQueueInterface.cpp:2344
namespace ns_TaskQueueInterface_QueueGetWorkshopBudgetCounts {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        uint32_t lockCount = lock->lockCount;
        uint32_t remaining = lockCount - 1;
        if (remaining == 0) {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    BSSpinLock* lock;
};

union TaskArg {
    uint32_t u;
    void* p;
};

struct TaskMessage {
    uint32_t type;              // 00
    TaskArg args[15];  // 08
};

class TaskQueue
{
public:
    virtual void Unk00() = 0;
    virtual bool Push(TaskMessage* message) throw() = 0;
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

void TaskQueueInterface_TaskUnpackFunc(TaskMessage* message) throw();

inline bool IsMainThread()
{
    uint32_t mainThread = TaskQueueInterface_ThreadID;
    return mainThread == GetCurrentThreadId();
}

class TaskPoster
{
public:
    void QueueOrRunTask(uint32_t a, uint32_t b, uint32_t c, uint32_t d) throw();

    void* vtable;                // 00
    void* unk08;                 // 08
    TaskQueue* queue;   // 10
};

// src: reasoned name (builds a task message and queues it from worker threads, otherwise runs it at once)
void TaskPoster::QueueOrRunTask(uint32_t aDrawsBefore, uint32_t aTrianglesBefore, uint32_t aScrapped, uint32_t aStored) throw()
{
    TaskMessage task;
    memset(&task, 0, sizeof(task));
    task.type = 0x77;
    task.args[0].u = aDrawsBefore;
    task.args[1].u = aTrianglesBefore;
    task.args[2].u = aScrapped;
    task.args[3].u = aStored;
    if (TaskQueueInterface_bActive && !IsMainThread()) {
        bool queued;
        {
            BSAutoLock guard(&ActiveQueueLock);
            queued = queue->Push(&task);
        }
        if (queued)
            return;
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueGetWorkshopBudgetCounts

// @f4 0x140d5f700  game/misc/TaskQueueInterface.cpp:2360
namespace ns_TaskQueueInterface_QueueAttackedBy {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};


class Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};


struct Arg3Obj {
    unsigned char unk0[8];
    TBO_InstanceData* inner;
};

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > h1;
    unsigned int unk0C;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > h2;
    unsigned int unk14;
    Arg3Obj* p1;
    void* p2;
    unsigned char unk28[0x58];
};

struct BSPackedTaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    BSPackedTaskQueue* queue;

    void QueueAttackedBy(Actor& a1, Actor& a2, Arg3Obj* a3, EffectItem* a4);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5f700
void TaskQueueInterface::QueueAttackedBy(Actor& arAttacked, Actor& arAttacker, Arg3Obj* apWeapon, EffectItem* apEffectItem) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x78;
    task.h1 = arAttacked.GetActorHandle();
    task.h2 = arAttacker.GetActorHandle();
    task.p1 = apWeapon;
    task.p2 = apEffectItem;
    if (apWeapon && apWeapon->inner) {
        _InterlockedIncrement(&apWeapon->inner->uiRefCount);
    }
    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = queue->Enqueue(task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAttackedBy

// @f4 0x140d5fbc0  game/misc/TaskQueueInterface.cpp:2449
namespace ns_TaskQueueInterface_QueueStartAnimatedCamera {
// src: PC_PDB_2019 0x140d5fbc0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct BSPackedTaskQueue {
    virtual void v0();
    virtual bool AddTask(void* task);
};

struct PackedTask {
    uint32_t type;
    uint32_t u04;
    char* payload;
    bool applyOffsets;
    uint8_t u11[0x80 - 0x11];
};
}  // namespace

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
uint32_t BSFixedString_QLength(const void* bsFixedString);
void MemoryManager_UpdateInitState(void* mem, uint32_t* state);
char* MemoryManager_Allocate(void* mem, size_t size, uint32_t align, uint32_t zero);
const char* BSFixedString_QString(const void* bsFixedString);
void TaskQueueInterface_TaskUnpackFunc(PackedTask* task);
}

class TaskQueueInterface {
public:
    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;

    void QueueStartAnimatedCamera(const void* arPayload, bool abApplyOffsets);
};

void TaskQueueInterface::QueueStartAnimatedCamera(const void* arPayload, bool abApplyOffsets) {
    PackedTask task;
    std::memset(&task, 0, sizeof(task));
    size_t len = BSFixedString_QLength(arPayload) + 1;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* buf = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, len, 0, 0);
    const char* src = BSFixedString_QString(arPayload);
    char* dst = buf;
    char ch;
    do {
        ch = src[dst - buf];
        *dst++ = ch;
    } while (ch);
    task.type = 0x82;
    task.payload = buf;
    task.applyOffsets = abApplyOffsets;
    if (TaskQueueInterface_bActive) {
        uint32_t tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = pActiveQueue->AddTask(&task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueStartAnimatedCamera

// @f4 0x140d5fcf0  game/misc/TaskQueueInterface.cpp:2467
namespace ns_TaskQueueInterface_QueueStopInteractingQuick {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request
{
    uint32_t type;
    uint32_t pad04;
    uint32_t id;            // 0x08
    uint32_t pad0c;
    uint8_t flagA;          // 0x10
    char pad11[7];
    uint8_t flagB;          // 0x18
    char rest[0x80 - 0x19];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueStopInteractingQuick(const uint32_t* id, bool flagA, bool flagB);
};

void TaskQueueInterface::TaskQueueInterface_QueueStopInteractingQuick(const uint32_t* ahActor, bool abInstant, bool abMoveActor)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x83;
    task.id = *ahActor;
    task.flagA = abInstant;
    task.flagB = abMoveActor;
    if (TaskQueueInterface_bActive)
    {
    uint32_t owner = TaskQueueInterface_ThreadID;
    if (owner != GetCurrentThreadId())
    {
        BSSpinLock_Lock(&ActiveQueueLock, 0);
        bool handled = handler->Handle(&task);
        uint32_t expected = ActiveQueueLock_uiLockCount;
        uint32_t count = expected - 1;
        if (0 == count)
        {
            ActiveQueueLock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
        }
        if (handled)
            return;
    }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueStopInteractingQuick

// @f4 0x140d5fe90  game/misc/TaskQueueInterface.cpp:2491
namespace ns_TaskQueueInterface_QueueAlertActorsToDoorOpen {
// The object that owns the receiver.  src: reasoned name
struct MessageTarget {
    uint8_t pad00[0x10];
    void* receiver; // +0x10
};

// A reference-counted engine object carried by a message.  src: reasoned name
struct RefObject {
    uint8_t pad00[0x28];
    volatile long refCount; // +0x28
};

// A message handed to the engine's dispatcher: a type word, then the payload.
// src: reasoned name
struct EngineMessage {
    uint32_t type;     // +0x00
    uint32_t pad04;
    RefObject* ref;    // +0x08
    uint8_t pad10[0x80 - 0x10];
};

// Set while messages are moved to the owner thread.  src: reasoned name
extern "C" uint8_t TaskQueueInterface_bActive;

// The thread that owns the message queue.  src: reasoned name
extern "C" uint32_t TaskQueueInterface_ThreadID;

// The queue's message lock.  src: reasoned name
extern "C" BSSpinLock ActiveQueueLock;

// Takes the lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

// Processes a message on the calling thread.  src: reasoned name
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* message);

extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId();

typedef bool (*ReceiveFn)(void* receiver, void* message);

// Hands a reference to the receiver on the owning thread, or processes it here
// when the queue is off or the caller already is the owning thread.
// src: reasoned name
void SendReference(void* holder, RefObject* arRef)
{
    EngineMessage task;
    memset(&task, 0, sizeof(task));
    task.type = 0x84;
    task.ref = arRef;
    _InterlockedIncrement(&arRef->refCount);

    if (TaskQueueInterface_bActive != 0) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock, 0);

            void* receiver = ((MessageTarget*)holder)->receiver;
            bool handled = ((ReceiveFn)(*(void***)receiver)[1])(receiver, &task);

            uint32_t count = ActiveQueueLock.lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                ActiveQueueLock.owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock.lockCount,
                                            (long)remaining, (long)count);
            } else {
                _InterlockedDecrement((long*)&ActiveQueueLock.lockCount);
            }

            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueAlertActorsToDoorOpen

// @f4 0x140d5ff50  game/misc/TaskQueueInterface.cpp:2508
namespace ns_TaskQueueInterface_QueueEquipItem {
class TESBoundObject;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

extern char TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
extern uint32_t ActiveQueueLock_uiLockCount;       // its lock count

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Request
{
    uint32_t type;
    uint32_t pad04;
    uint32_t id;            // 0x08
    uint32_t pad0c;
    void* target;           // 0x10
    uint8_t flagA;          // 0x18
    char pad19[7];
    uint8_t flagB;          // 0x20
    char rest[0x80 - 0x21];
};

void TaskQueueInterface_TaskUnpackFunc(Request* request) throw();

struct BSPackedTaskQueue
{
    virtual void Unk00();
    virtual bool Handle(Request* request);
};

struct TaskQueueInterface
{
    char pad00[0x10];
    BSPackedTaskQueue* handler;

    void TaskQueueInterface_QueueEquipItem(const uint32_t* id, TESBoundObject* target, bool flagA, bool flagB);
};

void TaskQueueInterface::TaskQueueInterface_QueueEquipItem(const uint32_t* ahEquipper, TESBoundObject* apObj, bool abEquipLockState, bool abSilent)
{
    Request task;
    memset(&task, 0, sizeof(task));
    task.type = 0x85;
    task.id = *ahEquipper;
    task.target = apObj;
    task.flagA = abEquipLockState;
    task.flagB = abSilent;
    if (TaskQueueInterface_bActive)
    {
    uint32_t owner = TaskQueueInterface_ThreadID;
    if (owner != GetCurrentThreadId())
    {
        BSSpinLock_Lock(&ActiveQueueLock, 0);
        bool handled = handler->Handle(&task);
        uint32_t expected = ActiveQueueLock_uiLockCount;
        uint32_t count = expected - 1;
        if (0 == count)
        {
            ActiveQueueLock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ActiveQueueLock_uiLockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&ActiveQueueLock_uiLockCount);
        }
        if (handled)
            return;
    }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueEquipItem

// @f4 0x140d60120  game/misc/TaskQueueInterface.cpp:2537
namespace ns_TaskQueueInterface_QueueInventoryItemStackUpdated {
class TESBoundObject;
extern "C" void BSSpinLock_Lock(void* lock, uint32_t spin);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* message);
extern "C" void* memset_2(void* destination, int value, size_t count);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

extern "C" uint8_t TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
// The engine's spin lock.  src: modding community
struct SpinLock
{
    uint32_t m_uOwningThread;    // 0x00
    volatile long m_uLockCount;  // 0x04
};

extern "C" SpinLock ActiveQueueLock;

// The message posted to the target.  src: reasoned name
struct PostMessage
{
    uint32_t m_uType;        // 0x00
    uint32_t m_uField04;     // 0x04
    uint32_t m_uValue;       // 0x08
    uint32_t m_uField0c;     // 0x0c
    void* m_pPayload;        // 0x10
    uint8_t m_auRest[0x68];  // 0x18
};

// The object that receives the message.  src: reasoned name
struct BSPackedTaskQueue
{
    virtual void m_vfunc00();
    virtual bool m_vfunc08(PostMessage* message);
};

// The poster object.  src: reasoned name
struct TaskQueueInterface
{
    uint8_t m_auGap00[0x10];
    BSPackedTaskQueue* pActiveQueue;  // 0x10
    void QueueInventoryItemStackUpdated(const uint32_t* value, TESBoundObject* payload);
};

// src: reasoned name — posts the value and payload to the sink, or queues them.
void TaskQueueInterface::QueueInventoryItemStackUpdated(const uint32_t* ahOwner, TESBoundObject* apObject)
{
    if (!apObject)
        return;

    PostMessage task;
    memset_2(&task, 0, sizeof(task));
    task.m_uType = 0x89;
    task.m_uValue = *ahOwner;
    task.m_pPayload = apObject;

    if (TaskQueueInterface_bActive != 0)
    {
        uint32_t posterThread = TaskQueueInterface_ThreadID;
        if (posterThread != GetCurrentThreadId())
        {
            BSSpinLock_Lock(&ActiveQueueLock, 0);
            bool delivered = pActiveQueue->m_vfunc08(&task);

            long current = ActiveQueueLock.m_uLockCount;
            long next = current - 1;
            if (next == 0)
            {
                ActiveQueueLock.m_uOwningThread = (uint32_t)next;
                _mm_mfence();
                _InterlockedCompareExchange(&ActiveQueueLock.m_uLockCount, next, current);
            }
            else
            {
                _InterlockedDecrement(&ActiveQueueLock.m_uLockCount);
            }

            if (delivered)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueInventoryItemStackUpdated

// @f4 0x140d60200  game/misc/TaskQueueInterface.cpp:2550
namespace ns_TaskQueueInterface_Instantiate {
// src: PC_PDB_2019 0x140d60200
extern __declspec(thread) unsigned int etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    unsigned int previous;
};

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
    static MemoryManager& GetSingleton() throw();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState) throw();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSPackedTaskQueue;

class TaskQueueInterface
{
public:
    TaskQueueInterface(BSPackedTaskQueue& apQueue, BSPackedTaskQueue& apSecondaryQueue)
        : pQueue(&apQueue), pSecondaryQueue(&apSecondaryQueue), pCurrentQueue(&apQueue) {}
    static void* operator new(size_t uiSize) throw() { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void Instantiate(BSPackedTaskQueue& apQueue, BSPackedTaskQueue& apSecondayQueue);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pCurrentQueue;
};

extern TaskQueueInterface* TaskQueueInterface_pInstance; // TaskQueueInterface singleton

void TaskQueueInterface::Instantiate(BSPackedTaskQueue& apQueue, BSPackedTaskQueue& apSecondayQueue)
{
    MemoryContextScope scope(0x57);
    TaskQueueInterface_pInstance = new TaskQueueInterface(apQueue, apSecondayQueue);
}
}   // namespace ns_TaskQueueInterface_Instantiate

// @f4 0x140d63690  game/misc/TaskQueueInterface.cpp:4974
namespace ns_TaskQueueInterface_QueueIfActive {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* self);
extern "C" uint8_t TaskQueueInterface_bActive;
extern "C" uint32_t TaskQueueInterface_ThreadID;
extern "C" uint32_t ActiveQueueLock;
extern "C" volatile long ActiveQueueLock_uiLockCount;

class BSPackedTaskQueue;
struct TaskQueueInterface {
    uint8_t unk00[0x10];
    BSPackedTaskQueue* pActiveQueue;
};

extern "C" void TaskQueueInterface_QueueIfActive(TaskQueueInterface* self, void* arTask)
{
    if (TaskQueueInterface_bActive != 0) {
        uint32_t tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            BSSpinLock_Lock(reinterpret_cast<BSSpinLock*>(&ActiveQueueLock), 0);
            void** vtbl = *reinterpret_cast<void***>(self->pActiveQueue);
            bool r = reinterpret_cast<bool(*)(void*, void*)>(vtbl[1])(self->pActiveQueue, arTask);
            long old = ActiveQueueLock_uiLockCount;
            long next = old - 1;
            if (next == 0) {
                ActiveQueueLock = static_cast<uint32_t>(next);
                _mm_mfence();
                _InterlockedCompareExchange(&ActiveQueueLock_uiLockCount, next, old);
            } else {
                _InterlockedDecrement(&ActiveQueueLock_uiLockCount);
            }
            if (r) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(arTask);
}
}   // namespace ns_TaskQueueInterface_QueueIfActive

// @f4 0x140d63740  game/ai/AIProcess.h:1380
namespace ns_TaskQueueInterface_lambda_d32bb2b5_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TaskQueueInterface_lambda_d32bb2b5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TaskQueueInterface_lambda_d32bb2b5_operator_call

// @f4 0x140d63770  game/ai/AIProcess.h:1395
namespace ns_TaskQueueInterface_lambda_d77ed87e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TaskQueueInterface_lambda_d77ed87e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TaskQueueInterface_lambda_d77ed87e_operator_call

// @f4 0x140d63790  game/misc/TaskQueueInterface.cpp:148
namespace ns_KillHighProcessActor {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int BSUntypedPointerHandle_21_5_hNull;
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(Object*, void*);
void* Actor_Kill(void*, int, float, unsigned char, unsigned char);

bool KillHighProcessActor(Object* apArg1)
{
    void* tmp;
    if (apArg1->m0 != BSUntypedPointerHandle_21_5_hNull)
    {
        tmp = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(apArg1, &tmp);
        void* value7 = tmp;
        if (tmp != 0)
        {
            Object2* value2 = (Object2*)tmp;
            Actor_Kill(tmp, 0, 0.0f, 1, 0);
            NiRefObject* sub = (NiRefObject*)&value2->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->DeleteThis();
            }
            value7 = value2;
        }
    }
    return true;
}
}   // namespace ns_KillHighProcessActor

// @f4 0x140d63810  game/misc/TaskQueueInterface.cpp:2732
namespace ns_QueueDeferredCells {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}



// src: PC_PDB_2019 (RunAnimationsParams, 0x18 bytes: fDeltaTime, fElapsedTime, pAnimJobList, pPostRenderJobList)
struct RunAnimationsParams;

namespace CELLJobs
{
void QueuePostRenderUpdate(NiAVObject* apObject, const RunAnimationsParams& arParams);
}

// src: PC_PDB_2019 (BSTSetKeyValuePolicy: a set entry stores only the key, which is also its value)
template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    static void Deallocate(Entry* apEntries) { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    // src: reasoned (the mirror of ConstructEntry: unlink the slot, then destroy the stored key in place)
    // Q14: the key destroyed by an explicit destructor call on the member (an entry destructor that unlinks, with the
    // key destroyed as part of the entry, stores the link before it reads the key; the game reads the key first)
    static void DestructEntry(Entry* apEntry)
    {
        apEntry->pNext = 0;
        apEntry->key.~Key();
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

// src: PC_PDB_2019 (BSTScatterTableBase: the kernel, then the allocator; begin/end/ForEachImpl as in the kept
// ForEachImpl copy 0x140d644e0)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Entry Entry;

    // the iterator kept in registers (no destructor)
    struct Iterator
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end() const
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (Iterator it = begin(), itEnd = end(); it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->key, it->key);
    }

    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copy for this set 0x140d64660)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        Entry* pEntry = pTable;
        if (pEntry) {
            unsigned int uiCount = this->uiCapacity;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    aFunctor(pEntry->key, pEntry->key);
                    Kernel::DestructEntry(pEntry);
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Traits::AllocatorType::Deallocate(pTable);
                this->uiCapacity = 0;
                pTable = 0;
            }
        } else {
            this->uiCapacity = 0;
        }
        this->uiFree = this->uiCapacity;
        this->uiGood = this->uiCapacity;
    }

    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

// BSTScatterTableKernel<...NiPointer<NiNode>...>::NoOpFunctor: no decorated name in the shared symbol map
void BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy(const NiPointer<NiNode>& arKey, const NiPointer<NiNode>& arValue);

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::NiNodeSetHashPolicy)
template <class Key>
struct NiNodeSetHashPolicy
{
};
}

typedef BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy, NiNodeSetHashPolicy<NiPointer<NiNode> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy> >, 8> NodeSetTraits;
typedef BSTScatterTableBase<NodeSetTraits> NodeTable;

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<...>>::ForEach<F> 0x140d641e0 and SetForEachConstShimFunctor<F>::operator()
// 0x140d65020 for this very set and lambda: the shim calls the functor and continues)
template <class Table>
class BSTSetBase
{
public:
    typedef typename Table::Key Key;

    template <class F>
    struct SetForEachConstShimFunctor
    {
        SetForEachConstShimFunctor(const F& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(const Key& arKey, const Key&) const
        {
            rFunctor(arKey);
            return BSContainer::kContinue;
        }
        const F& rFunctor;
    };

    template <class F>
    void ForEach(const F& aFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim(aFunctor);
        kTable.ForEachImpl(kShim);
    }

    void Clear(bool abFreeMemory = true) { kTable.KillTable(BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy, abFreeMemory); }

    void* pPad00;       // 0x00 (8 bytes in front of the table: the ForEach kept copy 0x140d641e0 reads it at +0x8)
    Table kTable;       // 0x08
};


// the deferred node set (a file static of TaskQueueInterface.cpp; no map name)
extern BSTSetBase<NodeTable> ForcedDeferredCellNodes;

// src: PC_PDB_2019 (<lambda_68e8c22766065a9d7732705e38264945>: queues one node; captures arParams by reference)
struct lambda_68e8c22766065a9d7732705e38264945
{
    void operator()(const NiPointer<NiNode>& aspNode) const { CELLJobs::QueuePostRenderUpdate(aspNode, arParams); }
    const RunAnimationsParams& arParams;
};

// src: PC_PDB_2019 0x140d63810
void QueueDeferredCells(const RunAnimationsParams& arParams)
{
    lambda_68e8c22766065a9d7732705e38264945 kQueue = {arParams};
    ForcedDeferredCellNodes.ForEach(kQueue);
    ForcedDeferredCellNodes.Clear(false);
}
}   // namespace ns_QueueDeferredCells

// @f4 0x140d63950  game/misc/TaskQueueInterface.cpp:2736
namespace ns_TaskQueueInterface_lambda_68e8c227_operator_call {
struct Owner;
struct Item;
void CELLJobs_QueuePostRenderUpdate(Item* item, Owner* owner);

// Hands each item to the captured owner; always continues.
int TaskQueueInterface_lambda_68e8c227_operator_call(Owner** capture, Item** aspNode)
{
    CELLJobs_QueuePostRenderUpdate(*aspNode, *capture);
    return BSContainer::Continue;
}
}   // namespace ns_TaskQueueInterface_lambda_68e8c227_operator_call

// @f4 0x140d63980  game/misc/TaskQueueInterface.cpp:2910
namespace ns_TaskQueueInterface_lambda_20997ad3_operator_call {
uint64_t NiObjectGarbage_Add(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint32_t TaskQueueInterface_lambda_20997ad3_operator_call(uint64_t self, uint64_t pobj)
{
    uint64_t outputValue1;
    outputValue1 = pobj;
    if (!(pobj == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(pobj)->value);
    }
    NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (!(value281 == 0)) {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue381 != 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<NiRefObject*>(value281)->DeleteThis();
        }
    }
    return BSVisit::SkipChildren;
}
}   // namespace ns_TaskQueueInterface_lambda_20997ad3_operator_call

// @f4 0x140d639d0  game/misc/TaskQueueInterface.cpp:2910
namespace ns_TaskQueueInterface_lambda_20997ad3_helper_func_cdecl {
uint64_t NiObjectGarbage_Add(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint32_t TaskQueueInterface_lambda_20997ad3_helper_func_cdecl(uint64_t pobj)
{
    uint64_t outputValue1;
    outputValue1 = pobj;
    if (!(pobj == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(pobj)->value);
    }
    NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (!(value281 == 0)) {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue381 != 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<NiRefObject*>(value281)->DeleteThis();
        }
    }
    return BSVisit::SkipChildren;
}
}   // namespace ns_TaskQueueInterface_lambda_20997ad3_helper_func_cdecl

// @f4 0x140d63a30  game/misc/TaskQueueInterface.cpp:3342
namespace ns_TaskQueueInterface_lambda_49578dbc_operator_call {
class NiAVObject
{
public:
    virtual void V0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void V3();
    virtual void V4();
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
    virtual void* GetTarget();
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
    virtual void Apply(bool flag);
};

int TaskQueueInterface_lambda_49578dbc_operator_call(void* unused, NiAVObject* apObj)
{
    if (apObj->GetTarget())
        apObj->Apply(true);
    return BSVisit::Continue;
}
}   // namespace ns_TaskQueueInterface_lambda_49578dbc_operator_call

// @f4 0x140d63a70  game/misc/TaskQueueInterface.cpp:3347
namespace ns_TaskQueueInterface_lambda_49578dbc_helper_func_cdecl {
struct NiAVObject;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0xa0 / 8];
    void* (*acquire)(NiAVObject*);          // +0xa0
    void* pad0a8[(0x168 - 0xa8) / 8];
    void (*setActive)(NiAVObject*, bool);   // +0x168
};

struct NiAVObject {
    ObjectVTable* vtable;  // 0x00
};

// Makes sure the object's resource is acquired; marks the object active when it is.
// Returns 0.  src: reasoned name
int TaskQueueInterface_lambda_49578dbc_helper_func_cdecl(NiAVObject* apObj)
{
    if (apObj->vtable->acquire(apObj) != NULL)
        apObj->vtable->setActive(apObj, true);

    return BSVisit::Continue;
}
}   // namespace ns_TaskQueueInterface_lambda_49578dbc_helper_func_cdecl

// @f4 0x140d63ac0  game/misc/TaskQueueInterface.cpp:3359
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TaskQueueInterface_lambda_93b8699e_operator_call(char* self, char* apObj)
{
    char* value1 = *reinterpret_cast<char**>(apObj);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(apObj))[20](apObj);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(apObj);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(apObj))[45](apObj, 0);
    }
    return 0;
}

// @f4 0x140d63b00  game/misc/TaskQueueInterface.cpp:3364
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TaskQueueInterface_lambda_93b8699e_helper_func_cdecl(char* apObj)
{
    char* value1 = *reinterpret_cast<char**>(apObj);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(apObj))[20](apObj);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(apObj);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(apObj))[45](apObj, 0);
    }
    return 0;
}

// @f4 0x140d63b60  game/misc/TaskQueueInterface.cpp:4491
namespace ns_TaskQueueInterface_lambda_046e47ec_operator_call {
char* NiObjectNET_GetExtraData(char*, char*);
void BSClothExtraData_ScaleSkinBones(char*, char*);
extern char BSClothExtraData_ExtraDataStr[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TaskQueueInterface_lambda_046e47ec_operator_call(char* self, char* apObj)
{
    char* result1 = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        BSClothExtraData_ScaleSkinBones(result1, value2);
    }
    return BSVisit::Continue;
}
}   // namespace ns_TaskQueueInterface_lambda_046e47ec_operator_call

// @f4 0x140d63bb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TaskQueueInterface_lambda_d371b116_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool TaskQueueInterface_lambda_d371b116_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_TaskQueueInterface_lambda_d371b116_operator_call

// @f4 0x140d63c30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TaskQueueInterface_lambda_ba0c422b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TaskQueueInterface_lambda_ba0c422b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TaskQueueInterface_lambda_ba0c422b_operator_call

// @f4 0x140d63cb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TaskQueueInterface_lambda_654ee7f8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TaskQueueInterface_lambda_654ee7f8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TaskQueueInterface_lambda_654ee7f8_operator_call

// @f4 0x140d63d30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TaskQueueInterface_lambda_f236cbd4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool TaskQueueInterface_lambda_f236cbd4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TaskQueueInterface_lambda_f236cbd4_operator_call

// @f4 0x140d63db0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TaskQueueInterface_lambda_ab6930e9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool TaskQueueInterface_lambda_ab6930e9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TaskQueueInterface_lambda_ab6930e9_operator_call

// @f4 0x140d63e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_2900124f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TaskQueueInterface_lambda_2900124f_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TaskQueueInterface_lambda_2900124f_operator_call

// @f4 0x140d63eb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_2900124f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TaskQueueInterface_lambda_2900124f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TaskQueueInterface_lambda_2900124f_helper_func_cdecl

// @f4 0x140d63f30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_9e5c1624_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TaskQueueInterface_lambda_9e5c1624_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TaskQueueInterface_lambda_9e5c1624_operator_call

// @f4 0x140d63f50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_9e5c1624_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool TaskQueueInterface_lambda_9e5c1624_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_TaskQueueInterface_lambda_9e5c1624_helper_func_cdecl

// @f4 0x140d63f80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_38709a48_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TaskQueueInterface_lambda_38709a48_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TaskQueueInterface_lambda_38709a48_operator_call

// @f4 0x140d63fd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_38709a48_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TaskQueueInterface_lambda_38709a48_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TaskQueueInterface_lambda_38709a48_helper_func_cdecl

// @f4 0x140d64030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_efa42fa0_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TaskQueueInterface_lambda_efa42fa0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TaskQueueInterface_lambda_efa42fa0_operator_call

// @f4 0x140d64050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_efa42fa0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool TaskQueueInterface_lambda_efa42fa0_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_TaskQueueInterface_lambda_efa42fa0_helper_func_cdecl

// @f4 0x140d64080  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TaskQueueInterface_lambda_139e19a0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}

// @f4 0x140d640a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TaskQueueInterface_lambda_139e19a0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool TaskQueueInterface_lambda_139e19a0_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
	return true;
}
}   // namespace ns_TaskQueueInterface_lambda_139e19a0_helper_func_cdecl

// @f4 0x140d64130  game/ai/AIProcess.h:1441
namespace ns_TaskQueueInterface_lambda_6efa06ed_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TaskQueueInterface_lambda_6efa06ed_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TaskQueueInterface_lambda_6efa06ed_operator_call

// @f4 0x140d64170  game/ai/AIProcess.h:1453
namespace ns_TaskQueueInterface_lambda_3bdb9d06_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TaskQueueInterface_lambda_3bdb9d06_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TaskQueueInterface_lambda_3bdb9d06_operator_call

// @f4 0x140d641b0  game/ai/AIProcess.h:1441
namespace ns_TaskQueueInterface_lambda_45be05ef_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t TaskQueueInterface_lambda_45be05ef_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_TaskQueueInterface_lambda_45be05ef_operator_call

// @f4 0x140d641e0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_NiNode {
extern "C" void CELLJobs_QueuePostRenderUpdate(uint64_t key, void* ctx);
struct Entry {
    uint64_t key;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140d641e0
void TraverseEntries(Table* table, void** arFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        CELLJobs_QueuePostRenderUpdate(it.cur->key, *arFunctor);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_NiNode

// @f4 0x140d64360  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_AddRagdollToWorldFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_AddRagdollToWorldFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_AddRagdollToWorldFunctor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_AddRagdollToWorldFunctor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_AddRagdollToWorldFunctor

// @f4 0x140d643b0  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SetPhysicsWorldFunctor {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

// Holds a spin lock for a scope.
struct Locker
{
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    ~Locker()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Item;
struct Visitor;

uint32_t RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call(Visitor* visitor, Item** item) throw(); // 1 to continue

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray
{
    Item** Data() { return (capacity & 0x80000000) ? reinterpret_cast<Item**>(&heap) : heap; }

    uint32_t         capacity; // 0x00
    uint32_t         unk04;
    Item** heap;     // 0x08
    uint32_t         size;     // 0x10
};

struct BSAnimationGraphManager
{
    void BSAnimationGraphManager_ForEachAnimationGraph_SetPhysicsWorldFunctor(Visitor* visitor);

    uint8_t              unk00[0x40];
    SmallArray items; // 0x40
    uint8_t              unk58[0x70];
    BSSpinLock           lock;  // 0xC8
};

// Visits every item under the lock, in memory context 0x73, until the visitor stops.
void BSAnimationGraphManager::BSAnimationGraphManager_ForEachAnimationGraph_SetPhysicsWorldFunctor(Visitor* arFunctor)
{
    MemoryContextScope scope(0x73);
    Locker locker(&lock);
    uint32_t result = 1;
    for (uint32_t i = 0; i < items.size && result == 1; ++i)
    {
        result = RagdollSystemUtils_SetPhysicsWorldFunctor_operator_call(arFunctor, &items.Data()[i]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SetPhysicsWorldFunctor

// @f4 0x140d64490  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SetPhysicsWorldFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_SetPhysicsWorldFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_SetPhysicsWorldFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_SetPhysicsWorldFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_SetPhysicsWorldFunctor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_SetPhysicsWorldFunctor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_SetPhysicsWorldFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SetPhysicsWorldFunctor

// @f4 0x140d644e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_NiNodeSetHashPolicy {
class NiNode;  // src: CommonLibF4

// One slot of BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>:
// a set entry holds the node plus the chain pointer; an empty slot has pNext == nullptr.
// src: PDB 1.10.155
struct NiNodeSetEntry {
    NiNode* m_pObject;          // Item.m_pObject  // src: CommonLibF4
    NiNodeSetEntry* pNext;
};

// Header of the node hash set's scatter table (BSTScatterTableBase<...NiNodeSet...>).
// src: PDB 1.10.155
struct NiNodeSetTable {
    uint32_t unusedHeader0;
    uint32_t uiSize;            // slot count
    uint64_t unusedHeader8;
    uint64_t unusedHeader10;
    uint64_t unusedHeader18;
    NiNodeSetEntry* pTable;
};

// <lambda_68e8c22766065a9d7732705e38264945>: carries the post-render-update arguments.
// src: PDB 1.10.155
struct SetForEachLambda {
    void* arParams;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: wraps the caller's lambda for ForEach.
// src: PDB 1.10.155
struct SetForEachConstShimFunctor {
    const SetForEachLambda* rFunctor;
};

// CELLJobs::QueuePostRenderUpdate
void CELLJobs_QueuePostRenderUpdate(NiNode* object, void* arParams);

// BSTScatterTableBase<...>::ForEachImpl: queues a post-render update for every node in the set.
// Real name (// src: PDB 1.10.155):
//   BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy,
//   NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<...>, 8>>::ForEachImpl<
//   BSTSetBase<...>::SetForEachConstShimFunctor<<lambda_68e8c22766065a9d7732705e38264945>>>
void BSTScatterTableBase_ForEachImpl_NiNodeSetHashPolicy(NiNodeSetTable* set, const SetForEachConstShimFunctor* aFunctor) {
    NiNodeSetEntry* pTable = set->pTable;
    NiNodeSetEntry* end = nullptr;
    NiNodeSetEntry* current = nullptr;
    NiNodeSetEntry* scanEnd = nullptr;
    if (pTable != nullptr) {
        current = set->pTable;
        scanEnd = &pTable[set->uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (set->pTable != nullptr)
        end = &pTable[set->uiSize];
    while (current != end) {
        CELLJobs_QueuePostRenderUpdate(current->m_pObject, aFunctor->rFunctor->arParams);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_NiNodeSetHashPolicy

// @f4 0x140d64580  game/ai/ProcessLists.h:423
namespace ns_ProcessLists_ForHighProcessArray_bool {
struct IndexedBuffer {
    char unk00[0x40];
    uint32_t* items;
    char unk48[0x08];
    uint32_t count;
};

void ProcessLists_ForHighProcessArray_bool(IndexedBuffer* buffer, bool (*aVisitor)(uint32_t*))
{
    uint32_t index = 0;
    bool keepGoing = true;
    if (buffer->count > index) {
        do {
            if (!keepGoing)
                break;
            uint32_t* items = buffer->items;
            keepGoing = aVisitor(&items[index]);
            ++index;
        } while (index < buffer->count);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_bool

// @f4 0x140d645d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_NiNodeSetHashPolicy {
struct NiNode
{
    void** vtable;
    long refCount;
};

struct NiPointer
{
    NiNode* ptr;
};

struct BSTScatterTableEntry
{
    NiPointer key;
    BSTScatterTableEntry* next;
    NiPointer value;
};

struct BSTScatterTableKernel
{
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry* pTerminator;

    bool GetAt(const BSTScatterTableEntry* apTable, uint32_t auiHashValue, const NiPointer& aKey, NiPointer& aValue) const;
};

bool BSTScatterTableKernel::GetAt(const BSTScatterTableEntry* apTable, uint32_t auiHashValue, const NiPointer& aKey, NiPointer& aValue) const
{
    BSTScatterTableEntry* found = 0;
    if (apTable)
    {
        BSTScatterTableEntry* entry = (BSTScatterTableEntry*)((uint8_t*)apTable + ((uint64_t)(uiSize - 1) & (uint64_t)auiHashValue) * 16);
        if (entry)
        {
            if (entry->next)
            {
                NiNode* keyNode = aKey.ptr;
                do
                {
                    if (entry->key.ptr == keyNode)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        NiNode* oldValue = aValue.ptr;
        NiNode* newValue = found->key.ptr;
        if (oldValue != newValue)
        {
            if (newValue)
            {
                _InterlockedIncrement(&newValue->refCount);
            }
            aValue.ptr = newValue;
            if (oldValue)
            {
                if (_InterlockedDecrement(&oldValue->refCount) == 0)
                {
                    void** vtable = oldValue->vtable;
                    void (*destroy)(NiNode*) = (void (*)(NiNode*))vtable[1];
                    destroy(oldValue);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NiNodeSetHashPolicy

// @f4 0x140d64660  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiNodeSetHashPolicy {
// A reference-counted scene-graph object: the vtable pointer first, the reference count at 0x08.
// src: CommonLibF4
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long refCount;
};

// src: CommonLibF4
class NiNode : public NiRefObject {
};

// Owning pointer to a node.
struct NiPointer {
	NiNode* m_pObject;
};

// One slot of the node hash set: the item (for a set the key is the value) and its chain link.
// src: PDB 1.10.155
struct NiNodeSetEntry {
	NiPointer Item;
	NiNodeSetEntry* pNext;
};

// Header of the node hash set's scatter table.
// src: PDB 1.10.155
struct NiNodeSetTable {
	uint32_t unusedHeader0;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	uint64_t unusedHeader10;
	uint64_t unusedHeader18;
	NiNodeSetEntry* pTable;
};

extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);        // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* block, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155
}

// BSTScatterTableBase<...NiNode...>::KillTable: visits every used slot through the functor, releases the
// node each slot holds and, when asked, returns the storage to the memory manager.
// src: PC_PDB_2019 0x140d64660
void BSTScatterTableBase_KillTable_NiNodeSetHashPolicy(NiNodeSetTable* aTable, void (&aFunctor)(const NiPointer&, const NiPointer&), bool abFreeMemory)
{
	NiNodeSetEntry* entry = aTable->pTable;
	if (entry != nullptr) {
		for (uint32_t i = aTable->uiSize; i != 0; ++entry) {
			--i;
			if (entry->pNext != nullptr) {
				aFunctor(entry->Item, entry->Item);
				NiNode* object = entry->Item.m_pObject;
				entry->pNext = nullptr;
				if (object != nullptr) {
					uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
					if (newRefCount == 0)
						object->DeleteThis();
				}
			}
		}
		if (abFreeMemory) {
			NiNodeSetEntry* entries = aTable->pTable;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entries, false);
			aTable->uiSize = 0;
			aTable->pTable = nullptr;
		}
	} else {
		aTable->uiSize = 0;
	}
	aTable->uiFree = aTable->uiSize;
	aTable->uiLastFree = aTable->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiNodeSetHashPolicy

// @f4 0x140d64730  bscore/BSTScatterTable.h:438
extern "C" {
void* __fastcall BSTScatterTableKernel_GetNewEntry_NiNodeSetHashPolicy(void* table, void* entries);
}

struct RefObj {
    uint64_t pad00;
    volatile long refCount;
};

struct SmartPtr {
    RefObj* p;
    __forceinline SmartPtr(const SmartPtr& o) : p(o.p) {
        RefObj* q = o.p;
        if (q) {
            _InterlockedIncrement(&q->refCount);
        }
        p = q;
    }
};

struct ScatterEntry {
    SmartPtr key;
    ScatterEntry* next;
    __forceinline ScatterEntry(const SmartPtr& k, ScatterEntry* n) : key(k), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // Inserts a ref-counted smart pointer key into the scatter set, resolving bucket collisions.
    // src: PC_PDB_2019 0x140d64730
    bool SetAt(ScatterEntry* entries, uint32_t hash, const SmartPtr& key, void* const& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const SmartPtr& key, void* const& val, void* functor) {
    (void)val;
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            RefObj* k = key.p;
            bool found = false;
            do {
                if (cur->key.p == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(BSTScatterTableKernel_GetNewEntry_NiNodeSetHashPolicy(this, entries));
                if (spare) {
                    uint32_t homeHash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slot->key.p) >> 4);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

// @f4 0x140d64890  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface {
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_NiNodeSetHashPolicy(void* table);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface(void* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*aKey >> 4);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface(table, *reinterpret_cast<void**>(base + 0x20), hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_NiNodeSetHashPolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface

// @f4 0x140d64930  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec {
extern uint8_t BSClothExtraData_ExtraDataStr;
void* NiObjectNET_GetExtraData(void* obj, void* rtti);
void BSClothExtraData_ScaleSkinBones(void* casted, void* target);

struct NiAVObject;

struct NiPointer {
    NiAVObject* ptr;
    operator NiAVObject*() const { return ptr; }
};

struct NiTArray {
    void* vtbl;
    NiPointer* data;
    uint16_t size;
    uint16_t esize;
};

struct Node {
    uint64_t pad[0x24];
    NiTArray children;
};

struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual Node* v4();
};

int BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec(NiAVObject* apAVObject, void** visitor)
{
    int result = 0;
    if (apAVObject) {
        void* casted = NiObjectNET_GetExtraData(apAVObject, &BSClothExtraData_ExtraDataStr);
        if (casted) {
            BSClothExtraData_ScaleSkinBones(casted, *visitor);
        }
        Node* node = apAVObject->v4();
        if (node) {
            uint32_t count = node->children.esize;
            for (uint32_t i = 0; i < count && result != 1; ++i) {
                result = BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec(node->children.data[i], visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_046e47ec

// @f4 0x140d649f0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_20997ad3 {
// src: PC_PDB_2019 0x140d649f0 (declaration types; members are read and written at byte offsets)

bool NiObjectGarbage_Add(uint8_t*);

uint32_t BSVisit_TraverseScenegraphAVObjects_lambda_20997ad3(uint8_t* apAVObject, uint64_t visitor)
{
    uint64_t h18;
    uint64_t t0;
    int32_t interlockedDecrement;
    if (((uint64_t)apAVObject != (uint64_t)0)) {
        h18 = (uint64_t)apAVObject;
        _InterlockedIncrement((long*)(apAVObject + 0x8));
        NiObjectGarbage_Add((uint8_t*)&h18);
        t0 = h18;
        if ((t0 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_20997ad3

// @f4 0x140d64a30  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc {
class NiNode;

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();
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
    virtual void* IsLight();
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
    virtual void SetAppCulled(bool a_flag);
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    NiAVObject* GetAt(uint32_t a_index) const { return data[a_index]; }
    uint16_t GetSize() const { return size; }

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk008;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    NiTObjectArray children;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (apAVObject->IsLight()) {
            apAVObject->SetAppCulled(true);
        }
        NiNode* node = apAVObject->GetAsNiNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                result = BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc(node->children.GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_49578dbc

// @f4 0x140d64b00  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e {
class NiNode;
struct SceneVisitor;

class NiAVObject {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual NiNode* IsNode();                 // 0x20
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
    virtual void* GetCollisionObject();       // 0xA0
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
    virtual void SetCollisionActive(bool active);  // 0x168
};

// Array of child objects: data, capacity, count.
struct NiChildArray {
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;

    uint16_t GetSize() const { return size; }
    NiAVObject* GetAt(uint32_t index) const { return data[index]; }
};

// The child array of a scene node.
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiNode {
public:
    void* unk000;
    void* unk008;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    NiChildArray children;   // 0x128
};

// Visits object and its subtree; stops when a visit returns 1.
int BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e(NiAVObject* apAVObject, SceneVisitor& visitor)
{
    int result = 0;
    if (apAVObject) {
        if (apAVObject->GetCollisionObject())
            apAVObject->SetCollisionActive(false);
        NiNode* node = apAVObject->IsNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                result = BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e(node->children.GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_93b8699e

// @f4 0x140d64be0  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_NiNodeSetHashPolicy {
void BSTScatterTableBase_ctor_NiNodeSetHashPolicy(void* apThis);

void* BSTScatterTable_ctor_NiNodeSetHashPolicy(void* apThis)
{
	BSTScatterTableBase_ctor_NiNodeSetHashPolicy(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_NiNodeSetHashPolicy

// @f4 0x140d64c00  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_NiNodeSetHashPolicy {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char BSTScatterTableKernel_deadbeef_NiNodeSetHashPolicy;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_NiNodeSetHashPolicy(HashTable* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < auiSize) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&BSTScatterTableKernel_deadbeef_NiNodeSetHashPolicy);
    HashEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_NiNodeSetHashPolicy

// @f4 0x140d64d60  bscore/bstset.h:192
namespace ns_BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_ctor {
void BSTScatterTableBase_ctor_NiNodeSetHashPolicy(void*);

void* BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiNodeSetHashPolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_ctor

// @f4 0x140d64d80  bscore/bstset.h:60
namespace ns_BSTSetBase_ctor_NiPointer {
void BSTScatterTableBase_ctor_NiNodeSetHashPolicy(void*);

void* BSTSetBase_ctor_NiPointer(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiNodeSetHashPolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTSetBase_ctor_NiPointer

// @f4 0x140d64e40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiNodeSetHashPolicy {
struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object2
{
    NiRefObject* m0;
    void* m8;
};

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x4];
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy(void*, void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_dtor_NiNodeSetHashPolicy(Object* apArg1)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy(pTable, pTable);
                    NiRefObject* value = pTable->m0;
                    pTable->m8 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m_uiRefCount);
                        if (refCount == 0)
                        {
                            value->DeleteThis();
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->m20;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->m20 = zero;
        apArg1->mc = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->mc = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_NiNodeSetHashPolicy

// @f4 0x140d64f40  bscore/BSTScatterTable.h:753
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_NiNode()
{
}

// @f4 0x140d64f50
namespace ns_BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_NiNodeSetHashPolicy(void*);

void BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor_NiNodeSetHashPolicy(&apArg1->m8);
}
}   // namespace ns_BSTSet_NiPointer_NiNode_NiNodeSetHashPolicy_dtor

// @f4 0x140d64f60  bscore/bstset.h:62
namespace ns_BSTSetBase_dtor_NiPointer {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_NiNodeSetHashPolicy(void*);

void BSTSetBase_dtor_NiPointer(Object* apArg1)
{
    BSTScatterTableBase_dtor_NiNodeSetHashPolicy(&apArg1->m8);
}
}   // namespace ns_BSTSetBase_dtor_NiPointer

// @f4 0x140d64f70  bscore/bstset.h:31
namespace ns_BSTSetKeyValuePolicy_NiPointer_NiNode_NiPointer_NiNode_dtor {
// Reference-counted engine object (NiRefObject layout): slot 1 deletes the object.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// Counted pointer (NiPointer).
struct RefPointer
{
    NiRefObject* object;

    void BSTSetKeyValuePolicy_NiPointer_NiNode_NiPointer_NiNode_dtor();
};

// Destructor: drops the reference, deleting the object on the last release.
void RefPointer::BSTSetKeyValuePolicy_NiPointer_NiNode_NiPointer_NiNode_dtor()
{
    NiRefObject* held = object;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis();
}
}   // namespace ns_BSTSetKeyValuePolicy_NiPointer_NiNode_NiPointer_NiNode_dtor

// @f4 0x140d64f90  bscore/BSTScatterTable.h:807
// Does nothing (an empty override or callback).
void BSTScatterTableBase_ConstIterator_dtor_NiPointer()
{
}

// @f4 0x140d64fa0  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_BSTextureSet_operator_assign_TaskQueueInterface(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x140d65020  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_68e8c227_operator_call {
void CELLJobs_QueuePostRenderUpdate(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_68e8c227_operator_call(char* self, char* akKey)
{
    char* value1 = *reinterpret_cast<char**>(self);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>(akKey);
    CELLJobs_QueuePostRenderUpdate(value3, value2);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_68e8c227_operator_call

// @f4 0x140d65040
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_NiNode_BSTSetKeyValuePolicy {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	unsigned __int64 u8;
};


Object* BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_NiNode_BSTSetKeyValuePolicy(Object* apThis, unsigned int auiFlags)
{
	apThis->u8 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_NiNode_BSTSetKeyValuePolicy

// @f4 0x140d650b0
namespace ns_HitData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HitData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HitData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HitData_dtor(apArg1, apArg2);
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
}   // namespace ns_HitData_scalar_deleting_dtor

// @f4 0x140d65110
namespace ns_BSJobs_JobList_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSJobs_JobList_dtor(void*, int);

void* BSJobs_JobList_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSJobs_JobList_dtor(apArg1, apArg2);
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
}   // namespace ns_BSJobs_JobList_scalar_deleting_dtor

// @f4 0x140d65170
namespace ns_TaskQueueInterface_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TaskQueueInterface_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_TaskQueueInterface_scalar_deleting_dtor

// @f4 0x140d651e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPointer_NiNode_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiPointer_NiNode_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPointer_NiNode_BSTSetKeyValuePolicy

// @f4 0x140d652d0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_NiNode_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiPointer_NiNode_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_NiNode_BSTSetKeyValuePolicy

// @f4 0x140d653d0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiNodeSetHashPolicy {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void BSTScatterTableKernel_GetAt_NiNodeSetHashPolicy(Object*, unsigned __int64, unsigned int, Arg1*, unsigned __int64);

void BSTScatterTableBase_GetAtImpl_NiNodeSetHashPolicy(Object* apThis, Arg1* aKey, unsigned __int64 aValue)
{
	unsigned __int64 v0 = aKey->u0 >> 4;
	BSTScatterTableKernel_GetAt_NiNodeSetHashPolicy(apThis, apThis->u20, (unsigned int)(v0), aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiNodeSetHashPolicy

// @f4 0x140d65420  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_NiNode {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct PointerMapNode
{
    uint64_t key;
    PointerMapNode* next;
};

struct PointerMap
{
    uint64_t unk00;
    uint32_t field08;
    uint32_t bucketMask;
    uint64_t unk10;
    PointerMapNode* end;
    uint64_t unk20;
    PointerMapNode* buckets;
};

bool BSTSetBase_GetIsElement_NiPointer(PointerMap* map, const uint64_t* arElem)
{
    PointerMapNode* found = nullptr;
    PointerMapNode* bucket = map->buckets;
    if (bucket != nullptr)
    {
        uint64_t index = ((uint32_t)(*arElem >> 4)) & (map->bucketMask - 1);
        PointerMapNode* node = &bucket[index];
        if (node != nullptr && node->next != nullptr)
        {
            do
            {
                if (node->key == *arElem)
                {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr)
                    break;
            } while (node != map->end);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        NiRefObject* object = (NiRefObject*)found->key;
        if (object != nullptr)
        {
            _InterlockedIncrement((long*)&object->m_uiRefCount);
            if (_InterlockedDecrement((long*)&object->m_uiRefCount) == 0)
                object->DeleteThis();
        }
    }
    return result;
}
}   // namespace ns_BSTSetBase_GetIsElement_NiNode

// @f4 0x140d654a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiNodeSetHashPolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_NiNodeSetHashPolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiNodeSetHashPolicy

// @f4 0x140d654f0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_NiNodeSetHashPolicy {
// BSTScatterTableKernel_GetOccupied_NiNodeSetHashPolicy: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_NiNodeSetHashPolicy(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_NiNodeSetHashPolicy

// @f4 0x140d65510  bssystem/BSTSmartPointer.h:76
// Returns the pointer stored at the start of the object it is given.
void* BSTSmartPointer_VatsEffectTarget_BSTSmartPointerIntrusiveRefCount_GetPtr(void* const* holder)
{
    return *holder;
}

// @f4 0x140d65520  game/misc/TaskQueueInterface.cpp:140
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t ShiftRightQwordAt0By4(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) >> 0x4;
}

// @f4 0x140d65530  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x140d65550  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x140d65570  bscore/BSTScatterTable.h:213
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_NiNode(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_NiNode(uint32_t mask) const
{
    return (count - 1) & mask;
}

// @f4 0x140d65580  bscore/BSTScatterTable.h:701
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}

// @f4 0x140d655a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy

// @f4 0x140d655b0  bssystem/BSPackedTaskQueue.h:161
namespace ns_BSPackedTaskQueue_Process {
// The object's virtual table; slot 4 is the buffer predicate.  src: reasoned name
struct ObjectVTable {
    void* m_pad000[4];
    bool (*m_pMethod4)(void* self, void* buf);   // +0x20
};

// The object.  src: reasoned name
struct BSPackedTaskQueue {
    ObjectVTable* m_pVTable;          // +0x00
    uint8_t m_pad008[0x20];
    void (*m_pMethod5)(void* buf);    // +0x28
    bool Process();
};

// Drains the buffer until the predicate returns false.  src: reasoned name
bool BSPackedTaskQueue::Process()
{
    uint8_t task[0x80];
    memset(task, 0, 0x80);

    bool more = true;
    while (more)
    {
        more = m_pVTable->m_pMethod4(this, task);
        if (more)
            m_pMethod5(task);
    }

    return false;
}
}   // namespace ns_BSPackedTaskQueue_Process

// @f4 0x140d65680  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiNodeSetHashPolicy {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): hash chain cells; the entry word carries the
// key tagged in its upper bits.
struct Cell16D {
    unsigned long long entry;    // 0x00
    Cell16D* next;               // 0x08
};

// Private stand-in (Q5 debt): hash table header.
struct Hash16D {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    Cell16D* buckets;           // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface_2(Hash16D* self, Cell16D* table, unsigned long long key,
                    Cell16D* cell);

// Doubles the bucket table (minimum 8 cells), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked cells of the old
// table under their untagged key, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_NiNodeSetHashPolicy(Hash16D* self)
{
    unsigned int oldCount = self->bucketCount;
    Cell16D* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    Cell16D* newTable = (Cell16D*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        Cell16D* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        Cell16D* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface_2(self, self->buckets, s->entry >> 4, s);
                }
                ++s;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiNodeSetHashPolicy

// @f4 0x140d657e0  bscore/BSTScatterTable.h:370
// src: reasoned names for a pointer-key hash table and its collision chains.
struct PointerHashEntry {
    uintptr_t key;
    PointerHashEntry* next;
};

struct PointerHashTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    PointerHashEntry* sentinel;
};

// src: reasoned name for insertion into a pointer-key hash table.
bool InsertPointerHashEntry(PointerHashTable* table, PointerHashEntry* entries,
                            uint32_t hash, const PointerHashEntry* value)
{
    if (entries) {
    uint32_t mask = table->capacity - 1;
    PointerHashEntry* bucket = &entries[hash & static_cast<uint64_t>(mask)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(PointerHashEntry), value, sizeof(PointerHashEntry));
        bucket->next = table->sentinel;
        --table->freeCount;
        return true;
    }

    PointerHashEntry* freeEntry = 0;
    if (table->freeCount) {
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            PointerHashEntry* entry = &entries[table->freeIndex];
            if (!entry->next)
                freeEntry = entry;
        } while (!freeEntry);
        --table->freeCount;
    }

    PointerHashEntry* owner = &entries[static_cast<uint32_t>(bucket->key >> 4) & static_cast<uint64_t>(mask)];
    if (bucket == owner) {
        memcpy_s(freeEntry, sizeof(PointerHashEntry), value, sizeof(PointerHashEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {

    while (owner->next != bucket)
        owner = owner->next;
    memcpy_s(freeEntry, sizeof(PointerHashEntry), bucket, sizeof(PointerHashEntry));
    owner->next = freeEntry;
    memcpy_s(bucket, sizeof(PointerHashEntry), value, sizeof(PointerHashEntry));
    bucket->next = table->sentinel;
    }
    return true;
    }
    return false;
}

// @f4 0x140d65970  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface_2 {
extern uint32_t BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
extern void BSTScatterTableBase_Rehash_NiNodeSetHashPolicy(uint64_t);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface_2(int64_t self,uint64_t *aKey,uint64_t aValue)
{
  uint64_t value1;
  char taskQueueInterface;
  uint8_t buffer8 [8];

  value1 = *aKey;
  taskQueueInterface = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface((uint64_t)(self), (uint64_t)(*(uint64_t *)(self + 0x20)), (uint32_t)(value1 >> 4 & 0xffffffff), (uint64_t)(aKey), (uint64_t)(aValue), (uint64_t)(buffer8));
  while (taskQueueInterface == '\0') {
    BSTScatterTableBase_Rehash_NiNodeSetHashPolicy((uint64_t)(self));
    taskQueueInterface = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface((uint64_t)(self), (uint64_t)(*(uint64_t *)(self + 0x20)), (uint32_t)(value1 >> 4 & 0xffffffff), (uint64_t)(aKey), (uint64_t)(aValue), (uint64_t)(buffer8));
  }
  return;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiPointer_NiNode_TaskQueueInterface_2

// @f4 0x140d65a50  game/misc/TaskQueueInterface.cpp:2750
char* bhkNPCollisionObject_GetCollisionFilterInfo(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FilterBipedPartOnAdd_ShouldAddToWorld(char* self, char* apColObj)
{
    uint64_t out1;
    char* result1 = bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>(result1);
    uint32_t value3 = value2 >> 8;
    uint32_t value4 = value3 & 0x1f;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((self + 0x8));
    bool value6 = value4 != value5;
    return value6;
}

// @f4 0x142aa3d70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TaskQueueInterface

// @f4 0x142aa3da0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TaskQueueInterface()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa3db0  bscore/bstsingleton.h:138
struct FloatPair
{
    union
    {
        uint64_t bits;
        float components[2];
    };
};

extern FloatPair Scaleform_Render_Matrix3x4_float_Identity;
extern FloatPair Scaleform_Render_Matrix3x4_float_Identity_M_1_0;
extern FloatPair Scaleform_Render_Matrix3x4_float_Identity_M_2_2;
extern uint64_t Scaleform_Render_Matrix3x4_float_Identity_M_0_2;
extern uint64_t Scaleform_Render_Matrix3x4_float_Identity_M_1_2;
extern uint64_t Scaleform_Render_Matrix3x4_float_Identity_M_2_0;

void init_Scaleform_Render_Matrix3x4_float_Identity_TaskQueueInterface()
{
    Scaleform_Render_Matrix3x4_float_Identity.bits = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.bits = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_2.bits = 0;

    Scaleform_Render_Matrix3x4_float_Identity.components[0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.components[1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_2.components[0] = 1.0f;

    Scaleform_Render_Matrix3x4_float_Identity_M_0_2 = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_2 = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_0 = 0;
}

// @f4 0x142aa3e00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TaskQueueInterface {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TaskQueueInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TaskQueueInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TaskQueueInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TaskQueueInterface

// @f4 0x142aa3e10  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TaskQueueInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TaskQueueInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TaskQueueInterface);
}

// @f4 0x142aa3e20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TaskQueueInterface {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TaskQueueInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TaskQueueInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TaskQueueInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TaskQueueInterface

// @f4 0x142aa3e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TaskQueueInterface {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TaskQueueInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TaskQueueInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TaskQueueInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TaskQueueInterface

// @f4 0x142aa3e40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TaskQueueInterface {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TaskQueueInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TaskQueueInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TaskQueueInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TaskQueueInterface

// @f4 0x142aa3e50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TaskQueueInterface {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TaskQueueInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TaskQueueInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TaskQueueInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TaskQueueInterface

// @f4 0x142aa3e60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TaskQueueInterface {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TaskQueueInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TaskQueueInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TaskQueueInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TaskQueueInterface

// @f4 0x142aa3e70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TaskQueueInterface {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TaskQueueInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TaskQueueInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TaskQueueInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TaskQueueInterface

// @f4 0x142aa3e80  game/misc/TaskQueueInterface.cpp:159
namespace ns_init_ActiveQueueLock {
extern int ActiveQueueLock_uiLockCount;

void init_ActiveQueueLock()
{
    ActiveQueueLock_uiLockCount = 0;
}
}   // namespace ns_init_ActiveQueueLock

// @f4 0x142aa3e90  bscore/bscoremath.h:47
extern float DEG_1_TaskQueueInterface;
extern float real_41700000;
extern float DEG_15_TaskQueueInterface;

void init_DEG_15_TaskQueueInterface()
{
	DEG_15_TaskQueueInterface = real_41700000 * DEG_1_TaskQueueInterface;
}

// @f4 0x142aa3eb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TaskQueueInterface {
extern float DEG_TO_RAD_TaskQueueInterface;
extern float DEG_1_TaskQueueInterface;

void init_DEG_1_TaskQueueInterface()
{
    DEG_1_TaskQueueInterface = DEG_TO_RAD_TaskQueueInterface;
}
}   // namespace ns_init_DEG_1_TaskQueueInterface

// @f4 0x142aa3ed0  game/misc/TaskQueueInterface.cpp:143
extern int DeferredCellNodeLock_uiLockCount;

void init_DeferredCellNodeLock()
{
    DeferredCellNodeLock_uiLockCount = 0;
}

// @f4 0x142aa3ee0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TaskQueueInterface[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TaskQueueInterface()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TaskQueueInterface, 0);
}

// @f4 0x142aa3ef0  game/misc/TaskQueueInterface.cpp:145
namespace ns_init_ForcedDeferredCellNodes {
struct DeferredCellNodeEntry
{
    uint64_t cell;
    DeferredCellNodeEntry* next;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t ForcedDeferredCellNodes_uiSize;
extern uint32_t ForcedDeferredCellNodes_uiFree;
extern uint32_t ForcedDeferredCellNodes_uiLastFree;
extern DeferredCellNodeEntry* ForcedDeferredCellNodes_pTable;

void MemoryManager_UpdateInitState(MemoryManager* heap, unsigned int* state);
void atexit_ForcedDeferredCellNodes();
void atexit_atonexit(void (*destroy)());

// src: PC_PDB_2019 0x142aa3ef0
void InitForcedDeferredCellNodes()
{
    uint32_t capacity = 1;
    uint32_t shifts = 31;
    do
    {
        if (shifts-- == 0)
            break;
        capacity *= 2;
    } while (capacity < 64);

    const bool heapInitialized = MemoryManager_Instance_uiinitFence == 2;
    ForcedDeferredCellNodes_uiSize = capacity;
    ForcedDeferredCellNodes_uiFree = capacity;
    ForcedDeferredCellNodes_uiLastFree = capacity;
    if (!heapInitialized)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    DeferredCellNodeEntry* entries = static_cast<DeferredCellNodeEntry*>(
        MemoryManager_Instance_cbuffer.Allocate(static_cast<size_t>(capacity) * sizeof(*entries), 0, false));
    ForcedDeferredCellNodes_pTable = entries;

    if (entries != nullptr)
    {
        uint32_t remaining = ForcedDeferredCellNodes_uiSize;
        if (remaining != 0)
        {
            do
            {
                entries->next = nullptr;
                ++entries;
            } while (--remaining != 0);
        }
    }

    atexit_atonexit(atexit_ForcedDeferredCellNodes);
}
}   // namespace ns_init_ForcedDeferredCellNodes

// @f4 0x142aa3f90  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TaskQueueInterface {
extern float fHk2BSScaleSC_TaskQueueInterface;
extern float fBS2HkScaleSC_TaskQueueInterface;

float init_bhkConvert_fBS2HkScaleSC_TaskQueueInterface()
{
    fBS2HkScaleSC_TaskQueueInterface = 1.0f / fHk2BSScaleSC_TaskQueueInterface;
    return 1.0f / fHk2BSScaleSC_TaskQueueInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TaskQueueInterface

// @f4 0x142aa3fb0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TaskQueueInterface {
extern float DEG_15_TaskQueueInterface;
extern float fMaxAngleToConsiderForwardC_TaskQueueInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TaskQueueInterface()
{
    fMaxAngleToConsiderForwardC_TaskQueueInterface = DEG_15_TaskQueueInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TaskQueueInterface

// @f4 0x142aa3fd0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface {
extern float DEG_15_TaskQueueInterface;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface = DEG_15_TaskQueueInterface;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TaskQueueInterface

// @f4 0x142aa3ff0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TaskQueueInterface {
extern float DEG_1_TaskQueueInterface;
extern float fSmallAngleS_TaskQueueInterface;

void init_Movement_Constants_fSmallAngleS_TaskQueueInterface()
{
    fSmallAngleS_TaskQueueInterface = DEG_1_TaskQueueInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TaskQueueInterface

// @f4 0x142aa4010  bspathfinding/MovementDefines.h:208
extern float DEG_1_TaskQueueInterface;
extern float fSmallAngleSpeedS_TaskQueueInterface;

void init_Movement_Constants_fSmallAngleSpeedS_TaskQueueInterface()
{
    fSmallAngleSpeedS_TaskQueueInterface = DEG_1_TaskQueueInterface;
}

// @f4 0x142aa4030  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TaskQueueInterface {
extern float fBS2HkScaleSC_TaskQueueInterface;
extern float vBS2HkScaleSC_TaskQueueInterface;
extern float vBS2HkScaleSC_m128_f32_1_TaskQueueInterface;
extern float vBS2HkScaleSC_m128_f32_2_TaskQueueInterface;

void init_bhkConvert_vBS2HkScaleSC_TaskQueueInterface()
{
	vBS2HkScaleSC_TaskQueueInterface = fBS2HkScaleSC_TaskQueueInterface;
	vBS2HkScaleSC_m128_f32_1_TaskQueueInterface = fBS2HkScaleSC_TaskQueueInterface;
	vBS2HkScaleSC_m128_f32_2_TaskQueueInterface = fBS2HkScaleSC_TaskQueueInterface;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TaskQueueInterface

// @f4 0x142aa4060  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TaskQueueInterface {
extern float fHk2BSScaleSC_TaskQueueInterface;
extern float vHk2BSScaleSC_TaskQueueInterface;
extern float vHk2BSScaleSC_m128_f32_1_TaskQueueInterface;
extern float vHk2BSScaleSC_m128_f32_2_TaskQueueInterface;

void init_bhkConvert_vHk2BSScaleSC_TaskQueueInterface()
{
	vHk2BSScaleSC_TaskQueueInterface = fHk2BSScaleSC_TaskQueueInterface;
	vHk2BSScaleSC_m128_f32_1_TaskQueueInterface = fHk2BSScaleSC_TaskQueueInterface;
	vHk2BSScaleSC_m128_f32_2_TaskQueueInterface = fHk2BSScaleSC_TaskQueueInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TaskQueueInterface

// @f4 0x142bdc6f0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bdc750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TaskQueueInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TaskQueueInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TaskQueueInterface

// @f4 0x142bdc760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TaskQueueInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TaskQueueInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TaskQueueInterface

// @f4 0x142bdc770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TaskQueueInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TaskQueueInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TaskQueueInterface

// @f4 0x142bdc780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TaskQueueInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TaskQueueInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TaskQueueInterface

// @f4 0x142bdc790
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TaskQueueInterface()
{
}

// @f4 0x142bdc7a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TaskQueueInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TaskQueueInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TaskQueueInterface

// @f4 0x142bdc7b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TaskQueueInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TaskQueueInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TaskQueueInterface

// @f4 0x142bdc7c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TaskQueueInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TaskQueueInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TaskQueueInterface

// @f4 0x142bdc7d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DynamicNodeName;
void BSFixedString_dtor(void *object);

void atexit_TaskQueueInterface_QueueCellTransformChildTask_DynamicNodeName() { BSFixedString_dtor(&DynamicNodeName); }

// @f4 0x142bdc7e0
namespace ns_atexit_ForcedDeferredCellNodes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ForcedDeferredCellNodes_at_8;
void BSTScatterTableBase_dtor_NiNodeSetHashPolicy(void *object);

void atexit_ForcedDeferredCellNodes() { BSTScatterTableBase_dtor_NiNodeSetHashPolicy(&ForcedDeferredCellNodes_at_8); }
}   // namespace ns_atexit_ForcedDeferredCellNodes
