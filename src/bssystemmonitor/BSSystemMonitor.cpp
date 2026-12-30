// Functions of bssystemmonitor/BSSystemMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <Windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/Bucket.h"
#include "shared/ConstructedObject.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "NiPointer.h"
#include "types/BSSystemMonitorMessage.h"

// @f4 0x142924b50
struct Bounds {
    int min[4];
};

Bounds* IntersectScreenBounds(Bounds* result, const Bounds* left, const Bounds* right)
{
    const int* a3 = right->min + 3;
    const int* a2 = right->min + 2;
    int first = right->min[0];
    const int* a0 = right->min;
    const int* b0 = left->min;
    const int* a1 = right->min + 1;
    const int* b1 = left->min + 1;
    const int* b2 = left->min + 2;
    const int* b3 = left->min + 3;

    if (*b0 >= first)
        a0 = b0;
    result->min[0] = *a0;

    first = *a1;
    if (*b1 >= first)
        a1 = b1;
    result->min[1] = *a1;

    first = *a2;
    if (*b2 <= first)
        a2 = b2;
    result->min[2] = *a2;

    first = *a3;
    if (*b3 <= first)
        a3 = b3;
    result->min[3] = *a3;

    return result;
}

// @f4 0x142924bd0
namespace ns_UnionScreenBounds {
// src: modding community (NiRect<int>)
struct NiRectI
{
    NiRectI(int32_t l, int32_t r, int32_t t, int32_t b) : left(l), right(r), top(t), bottom(b) {}

    int32_t left;
    int32_t right;
    int32_t top;
    int32_t bottom;
};

template <class T> inline const T& Min(const T& x, const T& y) { return x <= y ? x : y; }
template <class T> inline const T& Max(const T& x, const T& y) { return x >= y ? x : y; }

// The bounding rectangle of the two rectangles.
NiRectI UnionScreenBounds(const NiRectI& a, const NiRectI& b)
{
    return NiRectI(Min(a.left, b.left), Min(a.right, b.right), Max(a.top, b.top), Max(a.bottom, b.bottom));
}
}   // namespace ns_UnionScreenBounds

// @f4 0x142924da0
// Sets the bits [start, end) of a bit array.
void SetBitRange(uint32_t* bits, int32_t start, int32_t end) {
    uint32_t* word = bits + (start >> 5);
    int32_t remaining = end - start;
    uint32_t offset = start & 0x1f;
    uint32_t mask = ~((1u << offset) - 1);
    if (mask != 0xffffffff && ((start ^ end) & ~0x1f) != 0) {
        *word |= mask;
        remaining -= 32 - offset;
        ++word;
        mask = 0xffffffff;
    }
    uint32_t words = remaining >> 5;
    memset(word, 0xff, words * 4);
    if (remaining & 0x1f) {
        word[words] |= ((1u << (end & 0x1f)) - 1) & mask;
    }
}

// @f4 0x1429268d0  bssystemmonitor/BSSystemMonitor.cpp:179
namespace ns_BSSystemMonitor_Destroy {
uint64_t BSThread_Close(uint64_t);
uint64_t BSSocket_Disconnect(uint64_t);

uint64_t BSSystemMonitor_Destroy(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value1)));
    BSThread_Close(self + 0x98);
    BSThread_Close(self + 0x18);
    return BSSocket_Disconnect(self + 0x70);
}
}   // namespace ns_BSSystemMonitor_Destroy

// @f4 0x142926af0  bssystemmonitor/BSSystemMonitor.cpp:276
namespace ns_BSSystemMonitor_SetVersionString {
struct BSSystemMonitor {
    char pad00[0x90];
    char name[1];  // 90
    void SetVersionString();
};
struct Name {
    void* data;
};
void* BSFixedString_ctor_char(Name* name);
void BSFixedString_operator_assign_2(void* to, void* from);
void BSFixedString_dtor(Name* name);

// Assigns a freshly built name to the member at +0x90.
void BSSystemMonitor::SetVersionString()
{
    Name name;
    BSFixedString_operator_assign_2(this->name, BSFixedString_ctor_char(&name));
    BSFixedString_dtor(&name);
}
}   // namespace ns_BSSystemMonitor_SetVersionString

// @f4 0x142926bb0  bssystemmonitor/BSSystemMonitor.cpp:298
namespace ns_BSSystemMonitor_SendClientMemOpMessage {
typedef bool* volatile SendPtr;

enum MEM_CONTEXT
{
    MC_INVALID = 0
};

namespace BSSystemMonitorMessageMemOps
{
    class MemOp
    {
    public:
        enum TYPE
        {
            TYPE_ALLOC = 0
        };
        MemOp(TYPE aeType, unsigned __int64 auiAddress, unsigned __int64 auiSize, MEM_CONTEXT aeContext) throw();
    };
}

namespace BSTLocklessQueue
{
    template <class T, int N, int Z>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();

        unsigned int Count()
        {
            int iTail = uiTail & (N - 1);
            int iHead = uiHead & (N - 1);
            if (iTail >= iHead)
                return iTail - iHead;
            return iTail - iHead + N;
        }

    private:
        T* entries[N];
    public:
        volatile unsigned int uiHead;
        char padHead[0x100 - sizeof(unsigned int)];
        volatile unsigned int uiTail;
        char padTail[0x4200 - 0x4100 - sizeof(unsigned int)];
    };
}

class BSSystemMonitor
{
public:
    void SendClientMemOpMessage(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, const void* apAddressC, unsigned __int64 auiSize, MEM_CONTEXT aeContext);

private:
    char pad00[8];
    HANDLE ClientMemOpMessageEvent;
    HANDLE MessageAvailEvent;
    char pad18[0x880E8];
    BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> ptrQueue;
    BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> popQueue;
    bool bSendMemOpMessages;
};

// src: PC_PDB_2019 0x142926bb0
void BSSystemMonitor::SendClientMemOpMessage(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, const void* apAddressC, unsigned __int64 auiSize, MEM_CONTEXT aeContext)
{
    const bool* pbsend = &bSendMemOpMessages;
    if (*pbsend)
    {
        BSSystemMonitorMessageMemOps::MemOp* pMemOp =
            popQueue.Next();
        SendPtr pbsendVolatile = const_cast<bool*>(pbsend);
        while (pMemOp == nullptr)
        {
            if (!*pbsendVolatile)
                break;
            SetEvent(ClientMemOpMessageEvent);
            WaitForSingleObjectEx(MessageAvailEvent, 100, FALSE);
            pMemOp =
                popQueue.Next();
        }

        if (pMemOp)
        {
            if (*pbsendVolatile)
            {
                ptrQueue.Add(new (pMemOp) BSSystemMonitorMessageMemOps::MemOp(aeType, (unsigned __int64)apAddressC, auiSize, aeContext));

                if (ptrQueue.Count() > 0x400)
                    SetEvent(ClientMemOpMessageEvent);
            }
            else
            {
                popQueue.Add(pMemOp);
                SetEvent(MessageAvailEvent);
            }
        }
    }
}
}   // namespace ns_BSSystemMonitor_SendClientMemOpMessage

// @f4 0x142926d80  bssystemmonitor/BSSystemMonitor.cpp:340
namespace ns_BSSystemMonitor_StartTimer {
struct TimerSlot {
    void* unk00;
    int64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern TimerSlot TimerAS[];
extern float BSPrecisionTimer_fFrequencyMS;

void* BSPrecisionTimer_GetTimer();

void BSSystemMonitor_StartTimer(int aeTimerC)
{
    TimerSlot* slot = &TimerAS[aeTimerC];
    uint32_t previous = slot->unk10;
    slot->unk10 = 0;
    slot->unk14 = previous;
    slot->unk00 = BSPrecisionTimer_GetTimer();
    float scaled = BSPrecisionTimer_fFrequencyMS * 0.0f;
    slot->unk08 = (int64_t)scaled;
}
}   // namespace ns_BSSystemMonitor_StartTimer

// @f4 0x142926de0  bssystemmonitor/BSSystemMonitor.cpp:352
namespace ns_BSSystemMonitor_StopTimer {
struct TimerSlot {
    void* unk00;
    int64_t unk08;
    float unk10;
    uint32_t unk14;
};

extern TimerSlot TimerAS[];
extern float BSPrecisionTimer_fFrequencyMSRecip;
extern uint8_t FrameCapturedEventSource;

void* BSPrecisionTimer_GetTimer();
void BSTEventSource_BSSysMonFrameCaptured_Notify(void* target, float* value);

void BSSystemMonitor_StopTimer(int index)
{
    TimerSlot* slot = &TimerAS[index];
    int64_t elapsed = (int64_t)BSPrecisionTimer_GetTimer() - (int64_t)slot->unk00;
    float delta = (float)elapsed * BSPrecisionTimer_fFrequencyMSRecip;
    float accumulated = delta + slot->unk10;
    slot->unk10 = accumulated;
    if (index == 0) {
        float local = accumulated;
        BSTEventSource_BSSysMonFrameCaptured_Notify(&FrameCapturedEventSource, &local);
    }
}
}   // namespace ns_BSSystemMonitor_StopTimer

// @f4 0x142926e60  bssystemmonitor/BSSystemMonitor.cpp:365
namespace ns_BSSystemMonitor_PauseTimer {
struct Timer {
    int64_t start;   // 00
    char pad08[8];
    float total;     // 10
    char pad14[4];
};
extern Timer TimerAS[];
extern float BSPrecisionTimer_fFrequencyMSRecip;
int64_t BSPrecisionTimer_GetTimer();

// Adds the time since timer index started (in seconds, scale at 0x143845854) to its total.
void BSSystemMonitor_PauseTimer(int aeTimerC)
{
    Timer* timers = TimerAS;
    timers[aeTimerC].total += static_cast<float>(BSPrecisionTimer_GetTimer() - timers[aeTimerC].start) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace ns_BSSystemMonitor_PauseTimer

// @f4 0x142926eb0  bssystemmonitor/BSSystemMonitor.cpp:375
namespace ns_BSSystemMonitor_ResumeTimer {
struct PerformanceTimerRecord {
    int64_t counterStart;
    int64_t elapsed;
    int64_t unknown10;
};

extern PerformanceTimerRecord TimerAS[];
extern float BSPrecisionTimer_fFrequencyMS;

int64_t BSPrecisionTimer_GetTimer();

// src: reasoned name from taking a performance-counter sample and resetting elapsed time.
void StartIndexedPerformanceTimer(int aeTimerC)
{
    PerformanceTimerRecord& timer = TimerAS[aeTimerC];
    timer.counterStart = BSPrecisionTimer_GetTimer();
    timer.elapsed = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * 0.0f);
}
}   // namespace ns_BSSystemMonitor_ResumeTimer

// @f4 0x142926f70  bssystemmonitor/BSSystemMonitor.cpp:243
namespace ns_BSSystemMonitor_CreateThreads {
extern uint8_t SocketThreadNameC[];
extern uint8_t MemOpsThreadNameC[];
extern void BSThread_Initialize(uint64_t, uint64_t, uint64_t);
extern void BSThread_SetThreadPriority(uint64_t, uint32_t);
extern uint64_t BSFixedString_QString(uint64_t);

void BSSystemMonitor_CreateThreads(int64_t self)
{
  uint64_t string;

  string = BSFixedString_QString((uint64_t)(SocketThreadNameC));
  BSThread_Initialize((uint64_t)(self + 0x18), (uint64_t)(0x10000), (uint64_t)(string));
  BSThread_SetThreadPriority((uint64_t)(self + 0x18), (uint32_t)(0xffffffff));
  string = BSFixedString_QString((uint64_t)(MemOpsThreadNameC));
  BSThread_Initialize((uint64_t)(self + 0x98), (uint64_t)(0x10000), (uint64_t)(string));
  BSThread_SetThreadPriority((uint64_t)(self + 0x98), (uint32_t)(0xffffffff));
  return;
}
}   // namespace ns_BSSystemMonitor_CreateThreads

// @f4 0x142926ff0  bssystemmonitor/BSSystemMonitor.cpp:264
namespace ns_BSSystemMonitor_TerminateThreads {
struct BSSystemMonitor {
    char pad00[8];
    HANDLE event;          // 08
    char pad10[8];
    char first[0x80];      // 18
    char second[1];        // 98
    void TerminateThreads();
};
void BSThread_Close(void* member);

// Signals the worker's event, then runs BSThread_Close on its members at +0x98 and +0x18.
void BSSystemMonitor::TerminateThreads()
{
    SetEvent(event);
    BSThread_Close(second);
    BSThread_Close(first);
}
}   // namespace ns_BSSystemMonitor_TerminateThreads

// @f4 0x142927030  bssystemmonitor/BSSystemMonitor.cpp:576
namespace ns_BSSystemMonitor_ProcessSocketBuffer {

class BSSystemMonitor
{
    unsigned __int64 ProcessSocketBuffer(const unsigned char* apSocketBufferC, unsigned __int64 auiSocketBufferSize);
    void ProcessClientMessage(const BSSystemMonitorMessage& arMsgC);
};

// src: PC_PDB_2019 0x142927030
unsigned __int64 BSSystemMonitor::ProcessSocketBuffer(const unsigned char* apSocketBufferC, unsigned __int64 auiSocketBufferSize)
{
    unsigned __int64 uiOriginalSize = auiSocketBufferSize;
    bool bMore = auiSocketBufferSize >= sizeof(BSSystemMonitorMessage);
    while (bMore)
    {
        const BSSystemMonitorMessage* pMessage = reinterpret_cast<const BSSystemMonitorMessage*>(apSocketBufferC);
        bMore = auiSocketBufferSize >= pMessage->uiMsgSize;
        if (bMore)
        {
            ProcessClientMessage(*pMessage);
            apSocketBufferC += pMessage->uiMsgSize;
            auiSocketBufferSize -= pMessage->uiMsgSize;
            bMore = auiSocketBufferSize >= sizeof(BSSystemMonitorMessage);
        }
    }
    return uiOriginalSize - auiSocketBufferSize;
}
}   // namespace ns_BSSystemMonitor_ProcessSocketBuffer

// @f4 0x142927840  bssystemmonitor/BSSystemMonitor.cpp:668
namespace ns_BSSystemMonitor_DoMemOpsThreadProc {
extern "C" {
__declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(void *, unsigned long, int);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
}
struct MemoryOperation {
  unsigned type;
  char payload[0x204];
  unsigned __int64 address, size;
  unsigned flags, status;
  MemoryOperation() : type(0), address(0), size(0), flags(0), status(2) {}
};
struct PacketHeader {
  unsigned version, size, kind, count;
  PacketHeader(unsigned bytes) {
    size = bytes;
    count = 0;
    kind = 31;
    version = 1;
  }
};
struct MemoryOperationPacket : PacketHeader {
  MemoryOperation records[256];
  MemoryOperationPacket() : PacketHeader(sizeof(*this)) {}
};
struct ScratchBuffer {
  void *data;
};
extern void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchBuffer *, size_t, size_t);
extern void MemoryManager_AutoScrapBuffer_dtor(ScratchBuffer *);
struct RecordQueue {
  MemoryOperation *entries[2048];
  char cursors[0x200];
  MemoryOperation *BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemMonitorMessageMemOps();
  void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps(MemoryOperation *);
};
struct BSSocketServer {
  virtual void send(unsigned &written, const void *data, unsigned size);
  char streamState[0x10];
};
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
inline void lockPacketWriter(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    SpinWait wait;
    while (_InterlockedCompareExchange(count, 1, 0) != 0)
      wait.wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}
inline void unlockPacketWriter(BSSpinLock &lock) {
  long depth = lock.lockCount;
  long *count = (long*)&lock.lockCount;
  if (depth - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, depth);
  } else {
    _InterlockedDecrement(count);
  }
}
struct BSSystemMonitor {
  void *thread;
  void *available, *returned;
  char workerState[0x58];
  BSSocketServer writer;
  BSSpinLock writerLock;
  char control[0x50];
  volatile bool running;
  char eventState[0x1f];
  MemoryOperation pool[1024];
  RecordQueue pending, recycled;
  bool timedWait;
    void DoMemOpsThreadProc();
};
// src: BSSystemMonitor::MemOpsThread calls this routine on its monitor.
void BSSystemMonitor::DoMemOpsThreadProc() {
  ScratchBuffer msgBuffer;
  MemoryManager_AutoScrapBuffer_ctor_uint64(&msgBuffer, sizeof(MemoryOperationPacket), 8);
  MemoryOperationPacket *packet = new (msgBuffer.data) MemoryOperationPacket;
  while (running) {
    WaitForSingleObjectEx(available, timedWait ? 1000 : ~0ul,
                          false);
    while (MemoryOperation *record = pending.BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemMonitorMessageMemOps()) {
      packet->records[packet->count] = *record;
      ++packet->count;
      recycled.BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps(record);
      SetEvent(returned);
      if (packet->count == 256) {
        unsigned written;
        lockPacketWriter(writerLock);
        writer.send(written, packet, packet->size);
        unlockPacketWriter(writerLock);
        new (packet) MemoryOperationPacket;
      }
    }
    if (packet->count) {
      unsigned written;
      lockPacketWriter(writerLock);
      writer.send(written, packet, packet->size);
      unlockPacketWriter(writerLock);
      new (packet) MemoryOperationPacket;
    }
  }
  MemoryManager_AutoScrapBuffer_dtor(&msgBuffer);
}
}   // namespace ns_BSSystemMonitor_DoMemOpsThreadProc

// @f4 0x142927c10  bssystemmonitor/BSSystemMonitor.cpp:819
namespace ns_BSSystemMonitor_SocketThread_ThreadProc {
struct SocketThread {
    char pad00[0x50];
    void* pMonitor;  // 50
};
void ScrapHeap_SetMaxMemory(uint32_t size);
void BSSystemMonitor_DoSocketThreadProc(void* worker);

// Reserves 1 MB through ScrapHeap_SetMaxMemory, then runs BSSystemMonitor_DoSocketThreadProc on the worker at +0x50; answers 0.
uint32_t BSSystemMonitor_SocketThread_ThreadProc(SocketThread* object)
{
    ScrapHeap_SetMaxMemory(0x100000);
    BSSystemMonitor_DoSocketThreadProc(object->pMonitor);
    return 0;
}
}   // namespace ns_BSSystemMonitor_SocketThread_ThreadProc

// @f4 0x142927c40  bssystemmonitor/BSSystemMonitor.cpp:831
namespace ns_BSSystemMonitor_MemOpsThread_ThreadProc {
void ScrapHeap_SetMaxMemory(uint32_t size);
void BSSystemMonitor_DoMemOpsThreadProc(void* arg);

// src: RTTI (BSSystemMonitor::MemOpsThread)
namespace BSSystemMonitor {
class MemOpsThread
{
public:
    virtual void v0();
    virtual int ThreadProc();

    char pad08[0x50 - 0x8];
    void* data;
};

int MemOpsThread::ThreadProc()
{
    ScrapHeap_SetMaxMemory(0x100000);
    BSSystemMonitor_DoMemOpsThreadProc(data);
    return 0;
}
}
}   // namespace ns_BSSystemMonitor_MemOpsThread_ThreadProc

// @f4 0x142927ce0  bssystemmonitor/BSSystemMonitor.cpp:121
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t BSSystemMonitor_lambda_1e10ab1c_operator_call(uint64_t self, uint64_t apGeometry)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_f*>(apGeometry)->Invoke();
    if (!(callResult1 == 0)) {
        const uint16_t value3 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x164);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
        *reinterpret_cast<uint64_t*>(value4 + 0x110) = (*reinterpret_cast<const uint64_t*>(value4 + 0x110) + static_cast<uint64_t>(static_cast<uint32_t>(value3)));
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x160);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self);
        *reinterpret_cast<uint64_t*>(value7 + 0x118) = (*reinterpret_cast<const uint64_t*>(value7 + 0x118) + static_cast<uint64_t>(value6));
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self);
        *reinterpret_cast<uint32_t*>(value9 + 0x120) = (*reinterpret_cast<const uint32_t*>(value9 + 0x120) + 1);
        return 0;
    }
    return 0;
}

// @f4 0x142927d40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSSystemMonitor_lambda_ca053472_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSSystemMonitor_lambda_ca053472_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSSystemMonitor_lambda_ca053472_operator_call

// @f4 0x142927dc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSSystemMonitor_lambda_5dfa2f82_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BSSystemMonitor_lambda_5dfa2f82_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSSystemMonitor_lambda_5dfa2f82_operator_call

// @f4 0x142927e50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSSystemMonitor_lambda_38293202_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSSystemMonitor_lambda_38293202_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSSystemMonitor_lambda_38293202_operator_call

// @f4 0x142927e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSSystemMonitor_lambda_38293202_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSSystemMonitor_lambda_38293202_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSSystemMonitor_lambda_38293202_helper_func_cdecl

// @f4 0x142927ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSSystemMonitor_lambda_87249459_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSSystemMonitor_lambda_87249459_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSSystemMonitor_lambda_87249459_operator_call

// @f4 0x142927f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSSystemMonitor_lambda_87249459_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSSystemMonitor_lambda_87249459_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSSystemMonitor_lambda_87249459_helper_func_cdecl

// @f4 0x142927f90  bsresource/BSResourceEntryDB.h:1160
namespace ns_BSSystemMonitor_lambda_363cf12c_operator_call {
void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void* apA, void* apB);
void SendModelInfoFunctor_operator_call(void* apA, void* apB, void* apC);

void BSSystemMonitor_lambda_363cf12c_operator_call(void** apThis, void* aKey, void* apEntry)
{
	BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(apThis[1], apEntry);
	SendModelInfoFunctor_operator_call(apThis[0], aKey, apThis[1]);
}
}   // namespace ns_BSSystemMonitor_lambda_363cf12c_operator_call

// @f4 0x142927fd0  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_SendModelInfoFunctor {
// src: PC_PDB_2019 0x142927fd0
//
// Release an entry from inside a read-locked visit: build a {entry, out} query, run it
// under the holder's read lock so the database resolves the entry, then if one came back
// and the release action accepts it, push it onto the tail of the release queue. Buckets
// are 24 bytes each and the live count follows the 512-bucket array, so the bucket is
// chosen from the count and releases cycle through the ring.

struct Entry;
struct Query;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_NiNode(void *apBucket, Entry *apEntry);
extern "C" void BSResource_REntryCache_ForEach_lambda_363cf12c(void *apLock, Query *apQuery);

extern "C" void *BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];        // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88700];
    EntryBucketQueue ReleaseQueue;      // +0x88700
};

struct Query
{
    Entry  *m_pEntry;                   // +0x00
    Entry **m_ppOut;                    // +0x08
};

struct Lock
{
    char m_pad[0x80];
};

struct HolderB
{
    char  m_pad00[0x80];
    Lock  m_lock;                       // +0x80

    void Release(Entry *apEntry);
};

void HolderB::Release(Entry *aFunctor)
{
    Entry *h = 0;

    Query query;
    query.m_pEntry = aFunctor;
    query.m_ppOut  = &h;

    BSResource_REntryCache_ForEach_lambda_363cf12c(&m_lock, &query);

    if (h)
    {
        Entry *entry = h;
        EntryDBBase *db = (EntryDBBase *)BSTSingletonSDMBase_pinstanceS_BSModelDB;

        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 511;

            Bucket *bucket = &queue.m_Buckets[a[0] & 511];
            BSResource_EntryQueue_Push_NiNode(bucket, entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_SendModelInfoFunctor

// @f4 0x142928090  bscore/bstarrayalg.h:197
namespace ns_Find_BSSysMonFrameCaptured_ArrayEqualFunctor {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured>*, BSTEventSink<BSSysMonFrameCaptured>*>: tells whether two items are the same.
struct BSTEventSinkBSSysMonFrameCapturedEqualFunctor {
    bool operator()(const BSTEventSinkBSSysMonFrameCaptured* a, const BSTEventSinkBSSysMonFrameCaptured* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find(BSTEventSinkBSSysMonFrameCapturedPtrArray& arArray, BSTEventSinkBSSysMonFrameCaptured*& arValue, uint32_t aiStartIndex, BSTEventSinkBSSysMonFrameCapturedEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSSysMonFrameCaptured**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSSysMonFrameCaptured_ArrayEqualFunctor

// @f4 0x1429280e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSSysMonFrameCaptured {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSSysMonFrameCapturedPtrArray& arArray, BSTEventSinkBSSysMonFrameCaptured*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSSysMonFrameCaptured**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSSysMonFrameCaptured

// @f4 0x142928130  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_363cf12c {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

// BSResource::REntryCache<...>::ForEach calls the stateful-object visitor with the cache and the functor.
extern "C" void BSResource_REntryCache_ForEachImpl_lambda_363cf12c(void* apCache, const void* apFunctor);

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }
};

class NiNode;


namespace BSModelDB {
struct DBTraits {};
}

namespace BSResource {

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {};

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class TType, class TCArgs>
class Entry;

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor);
};

typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
    DAP,
    64> NodeCacheTraits;

// The visitor's argument: the functor the caller passed.
struct Functor;

// src: PC_PDB_2019 0x142928130
template <>
template <>
void REntryCache<NodeCacheTraits>::ForEach<Functor>(const Functor& arFunctor)
{
    SpinBackoff spinCount;
    uint32_t expected = Ctrl.Value & 0x7fffffffU;
    uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
    while (prev != expected) {
        if (static_cast<int32_t>(prev) < 0) {
            spinCount.Wait();
            expected = Ctrl.Value;
        } else {
            expected = prev;
        }
        expected &= 0x7fffffffU;
        prev = Ctrl.CompareExchange(expected, expected + 1);
    }
    BSResource_REntryCache_ForEachImpl_lambda_363cf12c(this, &arFunctor);
    Ctrl.Decrement();
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_363cf12c

// @f4 0x1429281e0  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_363cf12c {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void* extra, StatefulObject* object);
uint32_t SendModelInfoFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_NiNode;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &BSResource_REntryCache_deadbeef_NiNode && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(arFunctor->extra, current);
            result = SendModelInfoFunctor_operator_call(arFunctor->target, current, arFunctor->extra);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_363cf12c

// @f4 0x1429282d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSSysMonFrameCaptured_ArrayEqualFunctor {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured>*, BSTEventSink<BSSysMonFrameCaptured>*>: tells whether two items are the same.
struct BSTEventSinkBSSysMonFrameCapturedEqualFunctor {
    bool operator()(const BSTEventSinkBSSysMonFrameCaptured* a, const BSTEventSinkBSSysMonFrameCaptured* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSSysMonFrameCapturedPtrArray& arArray, BSTEventSinkBSSysMonFrameCaptured*& arValue, BSTEventSinkBSSysMonFrameCapturedEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSSysMonFrameCaptured**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSSysMonFrameCaptured_ArrayEqualFunctor

// @f4 0x142928330  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSSysMonFrameCaptured {
// Array of object pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void** items() { return (void**)data; }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == item)
                index = i;
        }
        return index;
    }

    bool IsInArray_BSSysMonFrameCaptured(void* const& item);
};

// True when the pointer is in the array.
bool PointerArray::IsInArray_BSSysMonFrameCaptured(void* const& arValue)
{
    return Find(arValue) != 0xffffffff;
}
}   // namespace ns_IsInArray_BSTEventSink_BSSysMonFrameCaptured

// @f4 0x142928390  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c {
namespace BSVisit {
    enum BSVisitControl {
        BSVisitControl_Continue = 0,
        BSVisitControl_Stop = 1
    };
}

struct Block64 {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

struct BSSystemMonitor {
    Block64 b00, b40, b80, bc0;
    uint64_t f100, f108;
    uint64_t uiTriangles;
    uint64_t uiVertices;
    uint32_t uiGeometries;
};

struct BSTriShapeData {
    Block64 b00, b40, b80, bc0, b100;
    uint64_t f140, f148, f150, f158;
    uint32_t uiNumVertices;
    uint16_t usNumTriangles;
};

class NiNode;

class BSGeometry {
public:
    virtual void VFunc00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual BSTriShapeData* IsTriShape();
};

class NiAVObject {
public:
    virtual void VFunc00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiNode : public NiAVObject {
public:
    Block64 b08, b48, b88, bc8;
    uint64_t f108, f110, f118, f120;
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usCount;

    uint16_t GetArrayCount() const { return usCount; }
    NiAVObject* GetAt(uint32_t auiIndex) const { return ppChildren[auiIndex]; }
};

struct GeometryStatsVisitor {
    BSSystemMonitor* pMonitor;

    BSVisit::BSVisitControl operator()(BSGeometry* apGeom) const {
        if (BSTriShapeData* pTri = apGeom->IsTriShape()) {
            pMonitor->uiTriangles += pTri->usNumTriangles;
            pMonitor->uiVertices += pTri->uiNumVertices;
            ++pMonitor->uiGeometries;
        }
        return BSVisit::BSVisitControl_Continue;
    }
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c(NiAVObject* apAVObject, const GeometryStatsVisitor& visitor)
{
    BSVisit::BSVisitControl result = BSVisit::BSVisitControl_Continue;
    if (apAVObject) {
        if (BSGeometry* pGeom = apAVObject->IsGeometry()) {
            result = visitor(pGeom);
        } else if (NiNode* pNode = apAVObject->IsNode()) {
            uint32_t uiCount = pNode->GetArrayCount();
            for (uint32_t i = 0; i < uiCount; ++i) {
                if (result == BSVisit::BSVisitControl_Stop) {
                    break;
                }
                result = BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c(pNode->GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c

// @f4 0x142928470  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_ctor {
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

HeapArray* BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_ctor(HeapArray* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_ctor

// @f4 0x1429284b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSSysMonFrameCaptured_ctor {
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
struct LockedLists1429284B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1429284B0();
};

// Starts unlocked with empty lists.
LockedLists1429284B0::LockedLists1429284B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_ctor

// @f4 0x142928550
void BSTLocklessQueue_ObjQueueBase_ctor_BSSystemMonitorMessageMemOps(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSSystemMonitorMessageMemOps(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSSystemMonitorMessageMemOps(apThis);
	return apThis;
}

// @f4 0x142928570  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSystemMonitorMessageMemOps {
namespace BSCoreUtils {
struct StackTrace {
    unsigned count;
    void* frames[64];
    StackTrace() : count(0) {}
};
}
enum MEM_CONTEXT : int;
class BSSystemMonitorMessageMemOps {
public:
    class MemOp {
        enum TYPE : int;
        BSCoreUtils::StackTrace StackTrace;
        unsigned __int64 uiAddress, uiSize;
        TYPE eType;
        MEM_CONTEXT eContext;
    public:
        MemOp() : uiAddress(0), uiSize(0), eType(TYPE(0)), eContext(MEM_CONTEXT(2)) {}
    };
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    __declspec(align(64)) T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    __declspec(align(128)) Queue Queued;
    Queue Free;
    ObjQueueBase();
};
typedef PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> PointerQueue;

// src: PC_PDB_2019 0x142928570
template <> ObjQueueBase<PointerQueue, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 1024; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps(&Free, &ObjectA[i]);
}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSystemMonitorMessageMemOps

// @f4 0x142928750  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemMonitorMessageMemOps();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemMonitorMessageMemOps()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}

// @f4 0x142928880  bssystemmonitor/BSSystemMonitorMessage.h:1567
namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ctor {
class BSSystemMonitorMessage
{
public:
    BSSystemMonitorMessage(unsigned int auiType, unsigned int auiSize) { Size = auiSize; Type = auiType; Version = 1; }
    unsigned int Version;
    unsigned int Size;
    unsigned int Type;
};

class BSSystemMonitorMessageModelInfoSendPacket : public BSSystemMonitorMessage
{
public:
    struct ModelInfo
    {
        ModelInfo() : uiC(0), uiD(0), uiE(0), uiF(0) { memset(Name, 0, sizeof(Name)); }
        char Name[0x100];
        struct A { A() : a(0) {} unsigned __int64 a; } uiA;
        struct B { B() : b(0) {} unsigned int b; } uiB;
        unsigned __int64 uiC;
        unsigned __int64 uiD;
        unsigned __int64 uiE;
        unsigned int uiF;
    };

    BSSystemMonitorMessageModelInfoSendPacket();

    unsigned int NumInfo;
    ModelInfo InfoA[64];
};

// src: PC_PDB_2019 0x142928880
BSSystemMonitorMessageModelInfoSendPacket::BSSystemMonitorMessageModelInfoSendPacket()
    : BSSystemMonitorMessage(0x27, sizeof(BSSystemMonitorMessageModelInfoSendPacket)), NumInfo(0)
{
}
}   // namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ctor

// @f4 0x142928910  bssystemmonitor/BSSystemMonitorMessage.h:1703
struct Message {
    uint32_t kind;     // 00
    uint32_t flags;    // 04
    uint32_t code;     // 08
    char pad0c[4];
    void* sender;      // 10
    size_t size;       // 18
    char data[0x1000]; // 20
};

// Builds a kind-1 message (flags 0x1020, code 0x2a) from the sender and up to 4 KB of data.
Message* BSSystemMonitorMessageScreenshotData_ctor(Message* message, void* sender, const void* data, size_t size)
{
    message->sender = sender;
    message->flags = 0x1020;
    message->code = 0x2A;
    message->kind = 1;
    message->size = size;
    memcpy_s(message->data, 0x1000, data, size);
    return message;
}

// @f4 0x1429289b0  bssystemmonitor/BSSystemMonitorMessage.h:1419
namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_ctor {
// src: PC_PDB_2019 0x1429289b0 (declaration types; members are read and written at byte offsets)
// BSSystemMonitorMessageTextureInfoSendPacket::BSSystemMonitorMessageTextureInfoSendPacket(void) (symbols file)

// BSSystemMonitorMessage: version, packet size and message type.
struct LocalBSSystemMonitorMessage
{
    uint32_t version;
    uint32_t size;
    uint32_t type;

    LocalBSSystemMonitorMessage(uint32_t a_size, uint32_t a_type) : size(a_size), type(a_type)
    {
        version = 1;
    }
};

template<class T>
struct Zeroed
{
    T value;

    Zeroed() : value(0) {}
};

// src: RTTI
class BSSystemMonitorMessageTextureInfoSendPacket : public LocalBSSystemMonitorMessage
{
public:
    // src: RTTI
    struct TextureInfo
    {
        char name[0x100];           // 0x000
        char format[8];             // 0x100
        uint64_t unk108;            // 0x108
        Zeroed<uint32_t> unk110;   // 0x110
        uint64_t unk118;            // 0x118
        uint64_t unk120;            // 0x120
        uint32_t unk128;            // 0x128
        uint32_t unk12C;            // 0x12C
        uint32_t unk130;            // 0x130
        uint32_t unk134;            // 0x134
        uint16_t unk138;            // 0x138
        uint64_t unk140;            // 0x140

        TextureInfo() :
            unk108(0), unk118(0), unk120(0),
            unk128(0), unk12C(0), unk130(0), unk134(0), unk138(0), unk140(0)
        {
            memset(format, 0, sizeof(format));
            memset(name, 0, sizeof(name));
        }
    };

    BSSystemMonitorMessageTextureInfoSendPacket();

    uint32_t count;                 // 0x0C
    TextureInfo textures[64];       // 0x10
};

BSSystemMonitorMessageTextureInfoSendPacket::BSSystemMonitorMessageTextureInfoSendPacket() :
    LocalBSSystemMonitorMessage((uint32_t)sizeof(BSSystemMonitorMessageTextureInfoSendPacket), 0x23),
    count(0)
{
}
}   // namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_ctor

// @f4 0x142928a50  bssystemmonitor/BSSystemMonitorMessage.h:1304
namespace ns_BSSystemMonitorMessageMemOps_MemOp_ctor {
namespace BSCoreUtils {

// Captured return addresses: the frame count is followed by the frame array.  src: PC_PDB_2019 layout (520 bytes)
struct StackTrace {
    StackTrace() { uiFrameCount = 0; }

    uint32_t uiFrameCount;
    uint32_t uiPadding;
    void* apFrames[64];
};

} // namespace BSCoreUtils

// Execution context recorded with a memory operation.  src: PC_PDB_2019
enum MEM_CONTEXT : int {
    MEM_CONTEXT_None = 0
};

extern "C" {

// Frame count used when capturing a stack trace.  src: data reference in the original
extern uint32_t BSCoreUtils_StackTrace_uiFramesS;

__declspec(dllimport) unsigned short RtlCaptureStackBackTrace(
    unsigned long FramesToSkip,
    unsigned long FramesToCapture,
    void** BackTrace,
    unsigned long* BackTraceHash);

} // extern "C"

namespace BSSystemMonitorMessageMemOps {

// One recorded memory operation.  src: PC_PDB_2019 layout (544 bytes)
class MemOp {
public:
    enum TYPE : int {
        TYPE_None = 0
    };

    MemOp(TYPE aeType, unsigned __int64 auiAddress, unsigned __int64 auiSize, MEM_CONTEXT aeContext);

    BSCoreUtils::StackTrace StackTrace;
    unsigned __int64 uiAddress;
    unsigned __int64 uiSize;
    TYPE eType;
    MEM_CONTEXT eContext;
};

} // namespace BSSystemMonitorMessageMemOps

// src: PC_PDB_2019 0x142928a50
BSSystemMonitorMessageMemOps::MemOp::MemOp(
    TYPE aeType,
    unsigned __int64 auiAddress,
    unsigned __int64 auiSize,
    MEM_CONTEXT aeContext)
{
    uiAddress = auiAddress;
    uiSize = auiSize;
    eType = aeType;
    eContext = aeContext;
    StackTrace.uiFrameCount = RtlCaptureStackBackTrace(4, BSCoreUtils_StackTrace_uiFramesS, StackTrace.apFrames, 0);
}
}   // namespace ns_BSSystemMonitorMessageMemOps_MemOp_ctor

// @f4 0x142928ae0
namespace ns_BSSystemMonitor_MemOpsThread_ctor {
// Base constructor of the object.
void BSThread_ctor(ConstructedObject* object);

extern const char BSSystemMonitor_MemOpsThread_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSSystemMonitor_MemOpsThread_ctor(ConstructedObject* object)
{
    BSThread_ctor(object);
    object->vtable = &BSSystemMonitor_MemOpsThread_vftable;
    return object;
}
}   // namespace ns_BSSystemMonitor_MemOpsThread_ctor

// @f4 0x142928b10  bssystemmonitor/BSSystemMonitorMessage.h:1580
namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_ctor {
struct ModelInfo {
    char data[0x100];  // 000
    void* a;           // 100
    uint32_t ResourceId_uiDir;        // 108
    char pad10c[4];
    void* VertexCount;           // 110
    void* TriangleCount;           // 118
    void* e;           // 120
    uint32_t RefCount;        // 128
};

// Constructs the object: clears the fields after the 256-byte block, then the block.
ModelInfo* BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_ctor(ModelInfo* object)
{
    object->a = 0;
    object->ResourceId_uiDir = 0;
    object->VertexCount = 0;
    object->TriangleCount = 0;
    object->e = 0;
    object->RefCount = 0;
    memset(object->data, 0, sizeof(object->data));
    return object;
}
}   // namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_ctor

// @f4 0x142928b70
namespace ns_BSSystemMonitor_SocketThread_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSSystemMonitor_SocketThread_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSSystemMonitor_SocketThread_ctor();
};
// Base class constructor.
void BSThread_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSSystemMonitor_SocketThread_ctor()
{
    BSThread_ctor(this);
    vftable = BSSystemMonitor_SocketThread_vftable;
    return this;
}
}   // namespace ns_BSSystemMonitor_SocketThread_ctor

// @f4 0x142928bb0  bssystemmonitor/BSSystemMonitorMessage.h:1435
struct ShaderGroup {
    __forceinline ShaderGroup()
        : unk108(0), unk110(0), unk118(0), unk120(0), unk128(0), unk130(0), unk138(0), unk140(0) {}

    uint64_t unk108;
    uint32_t unk110;
    uint32_t pad114;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint16_t unk138;
    uint8_t pad13a[6];
    uint64_t unk140;
};

struct ShaderState {
    __forceinline ShaderState() {
        unk100 = 0;
        memset(buffer, 0, sizeof(buffer));
    }

    ShaderState* BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_ctor();

    uint8_t buffer[0x100];
    uint64_t unk100;
    ShaderGroup group;
};

// Constructs the state in place.
ShaderState* ShaderState::BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_ctor() {
    this->ShaderState::ShaderState();
    return this;
}

// @f4 0x142928c30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSSysMonFrameCapturedPtrArray::BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_dtor

// @f4 0x142928c90
namespace ns_BSTEventSource_BSSysMonFrameCaptured_dtor {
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
void BSTEventSource_BSSysMonFrameCaptured_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_dtor

// @f4 0x142928d90  bssystemmonitor/BSSystemMonitorMessage.h:1588
namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign {
// BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign: copies a fixed-size named record into another instance and returns the destination.
// The 256-byte name buffer is copied with strcpy_s; the remaining scalar fields are copied by value.

struct NamedRecord {
    char name[0x100];
    uint32_t idLow;
    uint32_t idHigh;
    int32_t tag;
    uint64_t a;
    uint64_t b;
    int32_t c;
    int32_t d;
    int32_t e;
};

NamedRecord* BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign(NamedRecord* dst, const NamedRecord* arOther) {
    strcpy_s(dst->name, sizeof(dst->name), arOther->name);
    dst->tag = arOther->tag;
    uint64_t id = ((uint64_t)arOther->idHigh << 32) | arOther->idLow;
    dst->idLow = (uint32_t)id;
    dst->idHigh = (uint32_t)(id >> 32);
    dst->a = arOther->a;
    dst->b = arOther->b;
    dst->c = arOther->c;
    dst->d = arOther->d;
    dst->e = arOther->e;
    return dst;
}
}   // namespace ns_BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign

// @f4 0x142928e30  bssystemmonitor/BSSystemMonitorMessage.h:1444
namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_operator_assign {
namespace BSResource
{
    // Hashed file name and extension of a resource path.
    struct FileID
    {
        unsigned int file;
        unsigned int ext;
    };

    // FileID plus the hashed directory. Member names follow the modding community's headers.
    struct ID : FileID
    {
        // The game copies an ID the same way wherever it assigns one: the directory hash first, then file and
        // extension together as one 64-bit value.
        ID& operator=(const ID& aOther)
        {
            dir = aOther.dir;
            // Q14: the 64-bit round trip is written out because the game's code packs and unpacks the two
            // hashes like this; a plain member-wise copy compiles to two 32-bit moves instead.
            unsigned __int64 fileAndExt = (static_cast<unsigned __int64>(aOther.ext) << 32) | aOther.file;
            file = static_cast<unsigned int>(fileAndExt);
            ext = static_cast<unsigned int>(fileAndExt >> 32);
            return *this;
        }

        unsigned int dir;
    };
}

class BSSystemMonitorMessageTextureInfoSendPacket
{
public:
    struct TextureInfo
    {
        const TextureInfo& operator=(const TextureInfo& arOther);

        char Name[256];
        char Format[8];
        BSResource::ID ResourceId;
        __int64 MemorySize;
        __int64 TotalSize;
        unsigned int Height;
        unsigned int Width;
        unsigned int ArrayCount;
        unsigned int MipCount;
        unsigned short MinLOD;
        __int64 RefCount;
    };
};

// src: PC_PDB_2019 0x142928e30
const BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo& BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo::operator=(const TextureInfo& arOther)
{
    strcpy_s(Name, arOther.Name);
    strcpy_s(Format, arOther.Format);
    ResourceId = arOther.ResourceId;
    MemorySize = arOther.MemorySize;
    TotalSize = arOther.TotalSize;
    Height = arOther.Height;
    Width = arOther.Width;
    ArrayCount = arOther.ArrayCount;
    MipCount = arOther.MipCount;
    MinLOD = arOther.MinLOD;
    RefCount = arOther.RefCount;
    return *this;
}
}   // namespace ns_BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_operator_assign

// @f4 0x142928f60  bssystemmonitor/BSSystemMonitor.cpp:108
namespace ns_SendModelInfoFunctor_operator_call {
// src: PC_PDB_2019 0x142928f60

extern "C" const char* BSFixedString_QString(const BSFixedString* pName);
extern "C" void BSSystemMonitor_SendClientMessage(void* pMonitor, void* pPacket);
extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c(void* pNode, void* pFunctor);
extern "C" void memset_2(void* pDest, int iValue, unsigned int uiSize);

struct BSResourceID
{
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
    unsigned int uiDir;    // 0x08
};

struct NiTransform
{
    float m_fRotate[9];      // 0x00
    float m_fTranslate[3];   // 0x24
    float m_fScale;          // 0x30
};

class NiNode
{
public:
    virtual void Unk00();       // 0x00
    virtual void DeleteThis();  // 0x08

    long m_uiRefCount;          // 0x08
    char m_pad0C[4];            // 0x0C
    BSFixedString m_kName;      // 0x10
    char m_pad18[0x24];         // 0x18
    NiTransform m_kLocal;       // 0x3C
};

struct BSModelDBEntry
{
    char m_pad00[0x20];         // 0x00
    NiNode* m_pObject;          // 0x20
};

struct BSModelDBHandle
{
    BSModelDBEntry* pEntry;     // 0x00
};

// src: PDB 1.10.155
struct BSSystemMonitorModelInfo
{
    char Name[0x100];                   // 0x000
    BSResourceID ResourceId;            // 0x100
    unsigned __int64 VertexCount;       // 0x110
    unsigned __int64 TriangleCount;     // 0x118
    unsigned int GeometryCount;         // 0x120
    float Scale;                        // 0x124
    unsigned int RefCount;              // 0x128
};

// src: PDB 1.10.155
struct BSSystemMonitorModelInfoSendPacket
{
    void* pUnk00;                               // 0x00
    unsigned int unk08;                         // 0x08
    unsigned int NumInfo;                       // 0x0C
    BSSystemMonitorModelInfo Info[64];          // 0x10
};

struct ModelInfoFunctor
{
    BSSystemMonitorModelInfo* pInfo;    // 0x00
};

struct SendModelInfoFunctor
{
    void* Monitor;                                  // 0x00
    BSSystemMonitorModelInfoSendPacket* PacketMessage;   // 0x08

    int operator()(const BSResourceID& arId, const BSModelDBHandle& aHandle);
};

int SendModelInfoFunctor::operator()(const BSResourceID& arId, const BSModelDBHandle& aHandle)
{
    NiNode* model = aHandle.pEntry->m_pObject;
    if ( model )
        _InterlockedIncrement(&model->m_uiRefCount);

    BSSystemMonitorModelInfo info;
    info.ResourceId.uiFile = 0;
    info.ResourceId.uiExt = 0;
    info.ResourceId.uiDir = 0;
    info.VertexCount = 0;
    info.TriangleCount = 0;
    info.GeometryCount = 0;
    info.Scale = 0.0f;
    info.RefCount = 0;
    memset_2(info.Name, 0, sizeof(info.Name));

    strcpy_s(info.Name, sizeof(info.Name), BSFixedString_QString(&model->m_kName));

    // the model resource id travels as one 64-bit file id plus its directory
    info.ResourceId.uiDir = arId.uiDir;
    unsigned __int64 fileId = (static_cast<unsigned __int64>(arId.uiExt) << 32) | arId.uiFile;
    info.ResourceId.uiFile = static_cast<unsigned int>(fileId);
    info.ResourceId.uiExt = static_cast<unsigned int>(fileId >> 32);
    info.Scale = model->m_kLocal.m_fScale;
    info.RefCount = model->m_uiRefCount;

    ModelInfoFunctor acc;
    acc.pInfo = &info;
    BSVisit_TraverseScenegraphGeometries_lambda_1e10ab1c(model, &acc);

    BSSystemMonitorModelInfoSendPacket* packet = this->PacketMessage;
    BSSystemMonitorModelInfo* pInfo = &packet->Info[packet->NumInfo];
    strcpy_s(pInfo->Name, sizeof(pInfo->Name), info.Name);
    pInfo->ResourceId.uiDir = info.ResourceId.uiDir;
    unsigned __int64 recordId = (static_cast<unsigned __int64>(info.ResourceId.uiExt) << 32) | info.ResourceId.uiFile;
    pInfo->ResourceId.uiFile = static_cast<unsigned int>(recordId);
    pInfo->ResourceId.uiExt = static_cast<unsigned int>(recordId >> 32);
    pInfo->VertexCount = info.VertexCount;
    pInfo->TriangleCount = info.TriangleCount;
    pInfo->GeometryCount = info.GeometryCount;
    pInfo->Scale = info.Scale;
    pInfo->RefCount = info.RefCount;
    ++packet->NumInfo;

    if ( this->PacketMessage->NumInfo == 64 )
    {
        BSSystemMonitor_SendClientMessage(this->Monitor, this->PacketMessage);
        this->PacketMessage->NumInfo = 0;
    }

    if ( _InterlockedDecrement(&model->m_uiRefCount) == 0 )
        model->DeleteThis();

    return 1;
}
}   // namespace ns_SendModelInfoFunctor_operator_call

// @f4 0x142929100
namespace ns_BSSystemMonitor_MemOpsThread_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThread_dtor(void*, int);

void* BSSystemMonitor_MemOpsThread_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSThread_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSystemMonitor_MemOpsThread_scalar_deleting_dtor

// @f4 0x142929160
namespace ns_BSSystemMonitor_SocketThread_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThread_dtor(void*, int);

void* BSSystemMonitor_SocketThread_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSThread_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSystemMonitor_SocketThread_scalar_deleting_dtor

// @f4 0x1429291c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSSysMonFrameCaptured* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSSysMonFrameCapturedPtrArray::Add(BSTEventSinkBSSysMonFrameCaptured* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSSysMonFrameCaptured*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSSysMonFrameCaptured**>(data)[index]) BSTEventSinkBSSysMonFrameCaptured*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_Add

// @f4 0x142929220  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps {
struct LockFreeQueue {
    void* items[0x800];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7ff] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7ff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSSystemMonitorMessageMemOps

// @f4 0x1429292f0  bssystemmonitor/BSSystemMonitorMessage.h:1635
namespace ns_BSSystemMonitorMessageModelInfoSendPacket_AddInfo {
extern "C" void BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign(void* item);

// One record of the list, 0x130 bytes.
// src: reasoned name
struct Record {
    char data[0x130];
};

// A counted list: the count sits before the inline record storage.
// src: reasoned name
struct RecordList {
    char pad0[0xc];
    uint32_t count;   // +0x0c
    Record records[1]; // +0x10
};

// Constructs a default record at the end of the list and counts it.
// src: reasoned name
void AppendRecord(RecordList* self)
{
    BSSystemMonitorMessageModelInfoSendPacket_ModelInfo_operator_assign(&self->records[self->count]);
    ++self->count;
}
}   // namespace ns_BSSystemMonitorMessageModelInfoSendPacket_AddInfo

// @f4 0x142929320  bssystemmonitor/BSSystemMonitorMessage.h:1502
// A record stored in the table below: a 256-character name, an 8-character extension and the
// per-record data that follows them.
struct TableEntry {
    char name[0x100];
    char extension[8];
    uint32_t field108;
    uint32_t field10c;
    uint32_t field110;
    uint32_t unk114;
    uint64_t field118;
    uint64_t field120;
    uint32_t field128;
    uint32_t field12c;
    uint32_t field130;
    uint32_t field134;
    uint16_t field138;
    uint16_t unk13a;
    uint32_t unk13c;
    uint64_t field140;
};

// Copies one record over another.  Defined elsewhere.
void BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_operator_assign(TableEntry* dest, const TableEntry* source);

// A table whose records live directly behind a small header.
struct EntryTable {
    void* vtable;
    uint32_t unk08;
    uint32_t count;
    TableEntry entries[1];
};

// Appends a copy of the given record to the table and returns nothing.
void BSSystemMonitorMessageTextureInfoSendPacket_AddInfo(EntryTable* table, const TableEntry* entry)
{
    TableEntry* slot = &table->entries[table->count];
    BSSystemMonitorMessageTextureInfoSendPacket_TextureInfo_operator_assign(slot, entry);
    table->count++;
}

// @f4 0x142929350  bssystemmonitor/BSSystemMonitorMessage.h:1360
namespace ns_BSSystemMonitorMessageMemOps_AddMemOp {
// src: reasoned from the target's 0x220-byte element stride and 16-byte alignment
struct __declspec(align(16)) Record {
    __m128 fields[0x220 / sizeof(__m128)];
};

struct RecordArray {
    uint32_t reserved[3];
    uint32_t size;
    Record records[1];
};

// src: reasoned name - appends a record to the array and advances the count
void AppendRecord(RecordArray* array, const Record& arMemOpC)
{
    array->records[array->size] = arMemOpC;
    ++array->size;
}
}   // namespace ns_BSSystemMonitorMessageMemOps_AddMemOp

// @f4 0x142929400  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSSysMonFrameCaptured {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSSysMonFrameCapturedPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSSysMonFrameCaptured*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSSysMonFrameCaptured

// @f4 0x142929450  bscore/win32/bscoreutils_win32.inl:122
namespace ns_BSCaptureStackBackTrace {
extern uint32_t BSCoreUtils_StackTrace_uiFramesS;
struct StackTrace {
    uint32_t uiNumFrames;     // 00
    char pad04[4];
    void* frames[1];    // 08
};

// Captures the call stack (up to the limit at 0x143845970 frames, skipping skip) into the trace.
void BSCaptureStackBackTrace(StackTrace* arStackTrace, uint32_t auiFramesToSkip)
{
    arStackTrace->uiNumFrames = RtlCaptureStackBackTrace(auiFramesToSkip, BSCoreUtils_StackTrace_uiFramesS, arStackTrace->frames, 0);
}
}   // namespace ns_BSCaptureStackBackTrace

// @f4 0x142929480  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSSysMonFrameCapturedPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSSysMonFrameCaptured_BSTArrayHeapAllocator_Clear

// @f4 0x1429294b0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitorMessageMemOps {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitorMessageMemOps: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitorMessageMemOps();

    uint64_t       table[0x800];  // 0
    Bucket buckets[4];    // 4000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitorMessageMemOps()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSystemMonitorMessageMemOps

// @f4 0x1429295b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSSysMonFrameCaptured {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_BSSysMonFrameCaptured(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_BSSysMonFrameCaptured

// @f4 0x1429295e0  bscore/bstlocklessqueue.h:289
struct RingQueueCursor {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor readClaimed;
    RingQueueCursor readCompleted;
    RingQueueCursor writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue(PointerRingQueue* queue)
{
    const uint32_t slotMask = PointerRingQueue::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}

// @f4 0x1429296a0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSSysMonFrameCaptured_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSSysMonFrameCaptured_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSSysMonFrameCaptured_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_Notify

// @f4 0x142929a30  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSSysMonFrameCaptured_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSSysMonFrameCaptured_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_RegisterSink

// @f4 0x142929be0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSSysMonFrameCaptured {
void BSTArray_RemoveFast_BSSysMonFrameCaptured(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSSysMonFrameCaptured

// @f4 0x142929c60  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSSysMonFrameCaptured_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_BSSysMonFrameCaptured(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSSysMonFrameCaptured_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSSysMonFrameCaptured(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSSysMonFrameCaptured_UnregisterSink

// @f4 0x142b503b0
extern __m128i xmm_0000000000000000ffffffffffffffff;
extern __m128 Umbra_Transformer_frustumShrinkBox_data_5;

void init_Umbra_shrinkBoxMask_xy() {
  __m128i value = _mm_load_si128(&xmm_0000000000000000ffffffffffffffff);
  _mm_store_ps(reinterpret_cast<float *>(&Umbra_Transformer_frustumShrinkBox_data_5),
               _mm_castsi128_ps(value));
}

// @f4 0x142b503c0
extern __m128 xmm_34000000340000003400000034000000;
extern __m128 Umbra_RasterizerImpl_edgeSetup_data_4;

// src: REASONED; Copies the static scalar value.
void init_Umbra_edgeSetup_epsilon() {
    Umbra_RasterizerImpl_edgeSetup_data_4 = xmm_34000000340000003400000034000000;
}

// @f4 0x142b503d0
extern __m128 xmm_bf000000bf000000bf000000bf000000;
extern __m128 Umbra_RasterizerImpl_edgeSetup_data;

// src: REASONED; Copies the static scalar value.
void init_Umbra_edgeSetup_minusHalf() {
    Umbra_RasterizerImpl_edgeSetup_data = xmm_bf000000bf000000bf000000bf000000;
}

// @f4 0x142b503e0
extern __m128 xmm_c1fc0000c1fc0000c1fc0000c1fc0000;
extern __m128 Umbra_RasterizerImpl_edgeSetup_data_2;

// src: REASONED; Copies the static scalar value.
void init_Umbra_edgeSetup_minus31_5() {
    Umbra_RasterizerImpl_edgeSetup_data_2 = xmm_c1fc0000c1fc0000c1fc0000c1fc0000;
}

// @f4 0x142b503f0
extern __m128 xmm_3d0000003d0000003d0000003d000000;
extern __m128 Umbra_RasterizerImpl_edgeSetup_data_3;

// src: REASONED; Copies the static scalar value.
void init_Umbra_edgeSetup_oneThirtySecond() {
    Umbra_RasterizerImpl_edgeSetup_data_3 = xmm_3d0000003d0000003d0000003d000000;
}

// @f4 0x142b50400
extern __m128 xmm_40800000408000004080000040800000;
extern __m128 Umbra_RasterizerImpl_iterateTiles_data;

// src: REASONED; Copies the static scalar value.
void init_Umbra_iterateTiles_four() {
    Umbra_RasterizerImpl_iterateTiles_data = xmm_40800000408000004080000040800000;
}

// @f4 0x142b50410
extern __m128 xmm_40400000400000003f80000000000000;
extern __m128 Umbra_RasterizerImpl_processTileBlocks_data;

// src: REASONED; Copies the static scalar value.
void init_Umbra_processTileBlocks_offsets() {
    Umbra_RasterizerImpl_processTileBlocks_data = xmm_40400000400000003f80000000000000;
}

// @f4 0x142b50420
// Static initializer: copies the 16-byte vector constant xmm_41800000418000004180000041800000 into Umbra_RasterizerImpl_rasterize_data.

extern const __m128 xmm_41800000418000004180000041800000;
extern __m128 Umbra_RasterizerImpl_rasterize_data;

void init_Umbra_rasterize_sixteen()
{
	Umbra_RasterizerImpl_rasterize_data = xmm_41800000418000004180000041800000;
}

// @f4 0x142b50430  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSSystemMonitor;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSSystemMonitor()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSSystemMonitor);
}

// @f4 0x142b50440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSSystemMonitor {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSSystemMonitor;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSSystemMonitor()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSSystemMonitor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSSystemMonitor

// @f4 0x142b50450  bssystemmonitor/BSSystemMonitor.cpp:33
namespace ns_init_DefaultVersionStringC {
class BSFixedString;

extern BSFixedString DefaultVersionStringC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_DefaultVersionStringC();

// src: The initializer's string literal supplies the name.
void InitializeNAFixedString()
{
    BSFixedString_ctor_char(&DefaultVersionStringC, "NA");
    atexit_atonexit(atexit_DefaultVersionStringC);
}
}   // namespace ns_init_DefaultVersionStringC

// @f4 0x142b50480  bssystemmonitor/BSSystemMonitor.cpp:98
namespace ns_init_FrameCapturedEventSource {
struct ArrayStorage;
struct ArrayCount;

extern volatile uint64_t FrameCapturedEventSource;
extern volatile uint32_t FrameCapturedEventSource_mLock_uiLockCount;
extern ArrayStorage FrameCapturedEventSource_pSinksA_pBuffer;
extern ArrayCount FrameCapturedEventSource_pSinksA_iSize;
extern ArrayStorage FrameCapturedEventSource_pPendingRegistersA_pBuffer;
extern ArrayCount FrameCapturedEventSource_pPendingRegistersA_iSize;
extern ArrayStorage FrameCapturedEventSource_pPendingUnregistersA_pBuffer;
extern ArrayCount FrameCapturedEventSource_pPendingUnregistersA_iSize;
extern bool FrameCapturedEventSource_cNotifying;

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);
void atexit_FrameCapturedEventSource();
int atexit_atonexit(void (*cleanup)());

void init_FrameCapturedEventSource()
{
    FrameCapturedEventSource_mLock_uiLockCount = 0;
    (void)FrameCapturedEventSource;
    BSTArrayHeapAllocator_ctor(&FrameCapturedEventSource_pSinksA_pBuffer);
    BSTArrayBase_ctor(&FrameCapturedEventSource_pSinksA_iSize);
    BSTArrayHeapAllocator_ctor(&FrameCapturedEventSource_pPendingRegistersA_pBuffer);
    BSTArrayBase_ctor(&FrameCapturedEventSource_pPendingRegistersA_iSize);
    BSTArrayHeapAllocator_ctor(&FrameCapturedEventSource_pPendingUnregistersA_pBuffer);
    BSTArrayBase_ctor(&FrameCapturedEventSource_pPendingUnregistersA_iSize);
    FrameCapturedEventSource_cNotifying = false;
    atexit_atonexit(atexit_FrameCapturedEventSource);
}
}   // namespace ns_init_FrameCapturedEventSource

// @f4 0x142b50550  bssystemmonitor/BSSystemMonitor.cpp:32
namespace ns_init_MemOpsThreadNameC {
class BSFixedString;

extern BSFixedString MemOpsThreadNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_MemOpsThreadNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSSysMonMemOpsFixedString()
{
    BSFixedString_ctor_char(&MemOpsThreadNameC, "BSSysMonMemOps");
    atexit_atonexit(atexit_MemOpsThreadNameC);
}
}   // namespace ns_init_MemOpsThreadNameC

// @f4 0x142b50580  bssystemmonitor/BSSystemMonitor.cpp:31
namespace ns_init_SocketThreadNameC {
class BSFixedString;

extern BSFixedString SocketThreadNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_SocketThreadNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSSysMonSocketFixedString()
{
    BSFixedString_ctor_char(&SocketThreadNameC, "BSSysMonSocket");
    atexit_atonexit(atexit_SocketThreadNameC);
}
}   // namespace ns_init_SocketThreadNameC

// @f4 0x142b505b0  bssystemmonitor/BSSystemMonitor.cpp:95
namespace ns_init_TimerAS {
struct Timer
{
    __m128i start;
    float value10;
    float value14;
    uint64_t value18;
    uint64_t value20;
    uint64_t value28;
    __m128i stop;
    uint64_t value40;
};

extern Timer TimerAS;

// src: PC_PDB_2019 0x142b505b0
void init_TimerAS()
{
    TimerAS.value10 = 0.0f;
    TimerAS.value14 = 0.0f;
    TimerAS.value18 = 0;
    TimerAS.value20 = 0;
    TimerAS.value28 = 0;
    TimerAS.start = _mm_setzero_si128();
    TimerAS.stop = _mm_setzero_si128();
    TimerAS.value40 = 0;
}
}   // namespace ns_init_TimerAS

// @f4 0x142c0bc50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSSystemMonitor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSSystemMonitor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSSystemMonitor

// @f4 0x142c0bc60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSSystemMonitor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSSystemMonitor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSSystemMonitor

// @f4 0x142c0bc70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultVersionStringC;
void BSFixedString_dtor(void *object);

void atexit_DefaultVersionStringC() { BSFixedString_dtor(&DefaultVersionStringC); }

// @f4 0x142c0bc80
namespace ns_atexit_FrameCapturedEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FrameCapturedEventSource;
void BSTEventSource_BSSysMonFrameCaptured_dtor(void *object);

void atexit_FrameCapturedEventSource() { BSTEventSource_BSSysMonFrameCaptured_dtor(&FrameCapturedEventSource); }
}   // namespace ns_atexit_FrameCapturedEventSource

// @f4 0x142c0bc90
namespace ns_atexit_MemOpsThreadNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MemOpsThreadNameC;
void BSFixedString_dtor(void *object);

void atexit_MemOpsThreadNameC() { BSFixedString_dtor(&MemOpsThreadNameC); }
}   // namespace ns_atexit_MemOpsThreadNameC

// @f4 0x142c0bca0
namespace ns_atexit_SocketThreadNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SocketThreadNameC;
void BSFixedString_dtor(void *object);

void atexit_SocketThreadNameC() { BSFixedString_dtor(&SocketThreadNameC); }
}   // namespace ns_atexit_SocketThreadNameC
