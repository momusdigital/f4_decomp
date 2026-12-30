// Functions of bssystemmonitor/BSSystemMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>
#include "shared/BSEventFlag.h"
#include "BSTSingletonSDM.h"
#include "types/BSSystemMonitorMessage.h"
#include "types/BSSocketError.h"

// @f4 0x142926930  bssystemmonitor/BSSystemMonitor.cpp:212
namespace ns_BSSystemMonitor_SendScreenshot {
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) void __stdcall Sleep(unsigned long);
}
struct BSSystemMonitorMessage {
  unsigned version, size, type;
  BSSystemMonitorMessage(unsigned bytes, unsigned kind) {
    size = bytes;
    type = kind;
    version = 1;
  }
};
struct ScreenshotMessage : BSSystemMonitorMessage {
  unsigned width, height;
  ScreenshotMessage(unsigned w, unsigned h)
      : BSSystemMonitorMessage(sizeof(*this), 0x29) {
    width = w;
    height = h;
  }
};
struct ScreenshotDataMessage : BSSystemMonitorMessage {
  unsigned __int64 offset, bytes;
  char data[0x1000];
  ScreenshotDataMessage(unsigned __int64 off, unsigned __int64 n)
      : BSSystemMonitorMessage(sizeof(*this), 0x2a) {
    offset = off;
    bytes = n;
  }
};
struct BSSocketServer {
  virtual void Send(unsigned &written, const void *data, unsigned size);
  char state[0x10];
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
inline void lockSend(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long *)&lock.lockCount;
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
class BSSystemMonitor {
public:
  void *singletonPad;
  void *ClientMemOpMessageEvent;
  void *MessageAvailEvent;
  char ThreadSocket[0x58];
  BSSocketServer Socket;
  BSSpinLock SocketSendLock;
  void SendScreenshot(unsigned aWidth, unsigned aHeight, void *apData);
};
// src: PC_PDB_2019 0x142926930
void BSSystemMonitor::SendScreenshot(unsigned aWidth, unsigned aHeight,
                                     void *apData) {
  ScreenshotMessage header(aWidth, aHeight);
  {
    BSAutoLock<BSSpinLock> lock(SocketSendLock);
    unsigned written;
    Socket.Send(written, &header, header.size);
  }
  unsigned __int64 msgSize = aWidth * aHeight * 4;
  unsigned __int64 offset = 0;
  while (msgSize) {
    unsigned __int64 chunk = msgSize > 0x1000 ? 0x1000 : msgSize;
    ScreenshotDataMessage msg(offset, chunk);
    memcpy_s(msg.data, 0x1000, (char *)apData + offset, chunk);
    lockSend(SocketSendLock);
    unsigned written;
    Socket.Send(written, &msg, msg.size);
    SocketSendLock.Unlock();
    offset += chunk;
    msgSize -= chunk;
  }
}
}   // namespace ns_BSSystemMonitor_SendScreenshot

// @f4 0x142926b30  bssystemmonitor/BSSystemMonitor.cpp:285
namespace ns_BSSystemMonitor_SendClientMessage {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct BSSystemMonitorMessage
{
    uint32_t uiEndianFlag;
    uint32_t value;     // 0x04
};

struct Result
{
    void* data;
};

class BSSocketServer
{
public:
    virtual void Handle(Result* result, const BSSystemMonitorMessage* event, uint32_t value) throw();
};

struct BSSystemMonitor
{
    void BSSystemMonitor_SendClientMessage(const BSSystemMonitorMessage& event);

    char pad00[0x70];
    BSSocketServer Socket;      // 0x70
    char pad78[0x88 - 0x78];
    BSSpinLock lock;                // 0x88
};

void BSSystemMonitor::BSSystemMonitor_SendClientMessage(const BSSystemMonitorMessage& arMsgC)
{
    BSAutoLock guard(&lock);
    Result result;
    Socket.Handle(&result, &arMsgC, arMsgC.value);
}
}   // namespace ns_BSSystemMonitor_SendClientMessage

// @f4 0x142926cf0  bssystemmonitor/BSSystemMonitor.cpp:716
namespace ns_BSSystemMonitor_SendMemoryCapture {
class BSSystemMonitorMessage {
public:
    uint32_t uiVersion;  // +0x0
    uint32_t uiSize;     // +0x4
    uint32_t eType;      // +0x8
};

class BSSocketResult {
public:
    BSSocketResult();
    int32_t iValue;
};

class BSSocketServer {
public:
    virtual BSSocketResult Send(const void* apData, uint32_t auiSize);
};

// src: PC_PDB_2019 0x142926cf0 (class BSSystemMonitor, 591,232 bytes)
class BSSystemMonitor {
public:
    void SendMemoryCapture();

    char pad0[0x70];
    BSSocketServer Socket;       // +0x70
    char pad78[0x10];
    BSSpinLock SocketSendLock;   // +0x88
};

// src: PC_PDB_2019 0x142926cf0
void BSSystemMonitor::SendMemoryCapture()
{
    BSSystemMonitorMessage endMsg;
    endMsg.uiSize = sizeof(endMsg);
    endMsg.eType = ::BSSystemMonitorMessage::TYPE_REPLY_MEMORY_CAPTURE_END;
    endMsg.uiVersion = 1;
    BSAutoLock<BSSpinLock> kLock(SocketSendLock);
    Socket.Send(&endMsg, endMsg.uiSize);
}
}   // namespace ns_BSSystemMonitor_SendMemoryCapture

// @f4 0x1429270c0  bssystemmonitor/BSSystemMonitor.cpp:414
namespace ns_BSSystemMonitor_ProcessClientMessage {
// src: PC_PDB_2019 0x1429270c0

extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int strncpy_s(char*, size_t, const char*, size_t);
extern "C" void* memset(void*, int, size_t);

template<size_t N> inline int StrNCpy(char (&d)[N], const char* src, size_t c) { return strncpy_s(d, N, src, c); }
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

namespace BSResource {
struct FileID { uint32_t uiFile, uiExt; FileID& operator=(const FileID& o){ uint64_t v=((uint64_t)o.uiExt<<32)|o.uiFile; uiFile=(uint32_t)v; uiExt=(uint32_t)(v>>32); return *this;} };
struct ID : FileID {
    uint32_t uiDir;
    ID() {}
    ID& operator=(const ID& o) { uiDir = o.uiDir; FileID::operator=(o); return *this; }
    ID(const char* name);
};
}
namespace BSTextureDB {
bool ExistsIn(const BSResource::ID& id);
class NameContext {
public:
    NameContext(const char* name);
    ~NameContext();
    char cBuff[260];
    uint32_t pad;
    const char* pName;
};
}

struct NiTexture {
    const char* GetFormatString() const;
    void GetDimensions(uint32_t& a, uint32_t& b, uint32_t& c, uint32_t& d) const;
    uint16_t GetMinLOD() const;
    char pad0[8];
    uint32_t refCount;
    char pad1[4];
    BSFixedString name;
    char pad2[0x10];
    NiTexture* next;
    char pad3[8];
    void* renderer;
};
uint32_t NiTexture_GetMemorySize(const NiTexture*);
uint32_t NiTexture_GetTotalSize(const NiTexture*);
extern NiTexture* NiTexture_ms_pkHead;
extern char NiTexture_ms_kTextureListCriticalSection[];

struct MsgBool : BSSystemMonitorMessage { bool flag; };

class BSSystemMonitorMessageModelInfoSendBegin : public BSSystemMonitorMessage {};
class BSSystemMonitorMessageModelInfoSendEnd : public BSSystemMonitorMessage {};
class BSSystemMonitorMessageTextureInfoSendBegin : public BSSystemMonitorMessage {};
class BSSystemMonitorMessageTextureInfoSendEnd : public BSSystemMonitorMessage {};

class BSSystemMonitorMessageModelInfoSendPacket : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageModelInfoSendPacket();
    uint32_t NumInfo;
    char InfoA[0x4c00];
};

class BSSystemMonitorMessageTextureInfoSendPacket : public BSSystemMonitorMessage {
public:
    struct TextureInfo {
        char name[256];
        char format[8];
        BSResource::ID id;
        uint32_t pad;
        uint64_t memSize;
        uint64_t totalSize;
        uint32_t dimA, dimB, dimC, dimD;
        uint16_t minLOD;
        uint64_t refCount;
        TextureInfo() {
            id.uiFile = 0; id.uiExt = 0; id.uiDir = 0;
            memSize = 0; totalSize = 0;
            dimA = 0; dimB = 0; dimC = 0; dimD = 0;
            minLOD = 0; refCount = 0;
            memset(format, 0, sizeof(format));
            memset(name, 0, sizeof(name));
        }
        const TextureInfo& operator=(const TextureInfo&);
    };
    BSSystemMonitorMessageTextureInfoSendPacket();
    uint32_t NumInfo;
    TextureInfo InfoA[64];
};

struct SendModelInfoFunctor {
    void* monitor;
    BSSystemMonitorMessageModelInfoSendPacket* packet;
};
void BSResource_EntryDBBase_CachedForEach_BSModelDB(void* db, SendModelInfoFunctor* f);
extern char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern __declspec(thread) uint32_t etMemContextS;

struct TlsTagScope {
    explicit TlsTagScope(uint32_t tag) : saved(etMemContextS) { etMemContextS = tag; }
    ~TlsTagScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct BSSocket {
    virtual BSSocketError Send(const unsigned char*, size_t);
};

class BSThread {
public:
    void SetThreadPriority(int p);
    char pad[0x58];
};

class BSSystemMonitor {
public:
    void SendMemoryCapture();
    void SendClientMessage(const BSSystemMonitorMessage& m);
private:
    void ProcessClientMessage(const BSSystemMonitorMessage& arMsgC);
public:
    char pad0[8];
    void* ClientMemOpMessageEvent;
    void* MessageAvailEvent;
    char pad1[0x58];
    BSSocket Socket;
    char pad2[0x10];
    BSSpinLock SocketSendLock;
    char pad3[8];
    BSThread ThreadMemOps;
    char pad4[0x90410];
    bool bSendMemOpMessages;
    bool SendCellInfoMessages;
    char pad5[6];
    void (*pScreenshotCallback)();
};

void BSSystemMonitor::ProcessClientMessage(const BSSystemMonitorMessage& arMsgC) {
    switch (arMsgC.eType) {
    case BSSystemMonitorMessage::TYPE_REQUEST_MEMORY_CAPTURE:
        SendMemoryCapture();
        break;
    case BSSystemMonitorMessage::TYPE_FILE_OP_CAPTURE_BEGIN:
    case BSSystemMonitorMessage::TYPE_FILE_OP_CAPTURE_END:
        break;
    case BSSystemMonitorMessage::TYPE_TOGGLE_MEM_OPS: {
        bool old = bSendMemOpMessages;
        bSendMemOpMessages = static_cast<const MsgBool&>(arMsgC).flag;
        if (old && !bSendMemOpMessages) SetEvent(MessageAvailEvent);
        SetEvent(ClientMemOpMessageEvent);
        ThreadMemOps.SetThreadPriority(bSendMemOpMessages ? 2 : -1);
        break;
    }
    case BSSystemMonitorMessage::TYPE_TEXTURE_INFO_REQUEST: {
        BSSystemMonitorMessageTextureInfoSendBegin beginMsg;
        beginMsg.uiMsgSize = 12; beginMsg.eType = BSSystemMonitorMessage::TYPE_TEXTURE_INFO_SEND_BEGIN; beginMsg.uiEndianFlag = 1;
        SendClientMessage(beginMsg);
        BSSystemMonitorMessageTextureInfoSendPacket packetMsg;
        BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo info;
        EnterCriticalSection(NiTexture_ms_kTextureListCriticalSection);
        for (NiTexture* t = NiTexture_ms_pkHead; t; t = t->next) {
            if (!t->renderer) continue;
            StrNCpy(info.name, t->name.QString(), 255);
            info.name[255] = 0;
            info.memSize = NiTexture_GetMemorySize(t);
            info.totalSize = NiTexture_GetTotalSize(t);
            StrNCpy(info.format, t->GetFormatString(), 7);
            info.format[7] = 0;
            t->GetDimensions(info.dimB, info.dimA, info.dimD, info.dimC);
            info.minLOD = t->GetMinLOD();
            info.refCount = t->refCount;
            BSTextureDB::NameContext nameCtx(t->name.QString());
            info.id = BSResource::ID(nameCtx.pName);
            if (!BSTextureDB::ExistsIn(info.id)) { info.id.uiExt = 0; info.id.uiDir = 0; info.id.uiFile = 0; }
            packetMsg.InfoA[packetMsg.NumInfo] = info;
            packetMsg.NumInfo++;
            if (packetMsg.NumInfo == 64) {
                {
                    LockGuard guard(&SocketSendLock);
                    BSSocketError e = Socket.Send(reinterpret_cast<const unsigned char*>(&packetMsg), packetMsg.uiMsgSize);
                }
                packetMsg.NumInfo = 0;
            }
        }
        if (packetMsg.NumInfo > 0) SendClientMessage(packetMsg);
        LeaveCriticalSection(NiTexture_ms_kTextureListCriticalSection);
        BSSystemMonitorMessageTextureInfoSendEnd endMsg;
        endMsg.uiMsgSize = 12; endMsg.eType = BSSystemMonitorMessage::TYPE_TEXTURE_INFO_SEND_END; endMsg.uiEndianFlag = 1;
        SendClientMessage(endMsg);
        break;
    }
    case BSSystemMonitorMessage::TYPE_MODEL_INFO_REQUEST: {
        BSSystemMonitorMessageModelInfoSendBegin beginMsg;
        beginMsg.uiMsgSize = 12; beginMsg.eType = BSSystemMonitorMessage::TYPE_MODEL_INFO_SEND_BEGIN; beginMsg.uiEndianFlag = 1;
        SendClientMessage(beginMsg);
        BSSystemMonitorMessageModelInfoSendPacket packetMsg;
        SendModelInfoFunctor functor;
        functor.monitor = this;
        functor.packet = &packetMsg;
        BSResource_EntryDBBase_CachedForEach_BSModelDB(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x100, &functor);
        if (packetMsg.NumInfo > 0) SendClientMessage(packetMsg);
        BSSystemMonitorMessageModelInfoSendEnd endMsg;
        endMsg.uiMsgSize = 12; endMsg.eType = BSSystemMonitorMessage::TYPE_MODEL_INFO_SEND_END; endMsg.uiEndianFlag = 1;
        SendClientMessage(endMsg);
        break;
    }
    case BSSystemMonitorMessage::TYPE_SCREENSHOT_REQUEST: {
        TlsTagScope tagScope(0x59);
        if (pScreenshotCallback) pScreenshotCallback();
        break;
    }
    case BSSystemMonitorMessage::TYPE_FORCE_CRASH: {
        int* bad = 0;
        *bad = 0;
        break;
    }
    case BSSystemMonitorMessage::TYPE_TOGGLE_CELL_INFO:
        SendCellInfoMessages = static_cast<const MsgBool&>(arMsgC).flag;
        break;
    default:
        return;
    }
}
}   // namespace ns_BSSystemMonitor_ProcessClientMessage

// @f4 0x142927590  bssystemmonitor/BSSystemMonitor.cpp:609
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace ns_BSSystemMonitor_DoSocketThreadProc {
#define WIN32_LEAN_AND_MEAN

class BSSocketError {
public:
    BSSocketError() {}
    bool operator==(const BSSocketError& other) const {
        return errorCode == other.errorCode;
    }

    uint32_t errorCode;
};

extern BSSocketError BSSocketError_NONE;
extern bool OnConnectedAppFlag;

class BSSocket {
public:
    virtual BSSocketError Send(const unsigned char* data, uint64_t size);
    virtual BSSocketError Receive(unsigned char* data, uint64_t size, uint64_t& bytesReceived);

    void Close();

    uint64_t socketHandle;
};

class BSSocketServer : public BSSocket {
public:
    void Connect(unsigned int port);

    uint64_t listenSocketHandle;
};

class BSSystemMonitorMessage {
public:
    uint32_t uiVersion;
    uint32_t uiSize;
    uint32_t uiType;
};

class BSSystemMonitorMessageNewSession : public BSSystemMonitorMessage {
public:
    BSSystemMonitorMessageNewSession();
};

class BSThread {
public:
    virtual ~BSThread();

    CRITICAL_SECTION criticalSection;
    HANDLE threadHandle;
    uint64_t m_ParentHandle;
    uint64_t unknown40;
    volatile bool bInitialized;
};




class BSSystemMonitor : public BSTSingletonSDM<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer> {
public:
    class SocketThread : public BSThread {
    public:
        BSSystemMonitor* pMonitor;
    };

private:
    void ProcessClientMessage(const BSSystemMonitorMessage& msg);
    uint64_t ProcessSocketBuffer(const unsigned char* buffer, uint64_t size);
    void DoSocketThreadProc();

    BSEventFlag ClientMemOpMessageEvent;
    BSEventFlag MessageAvailEvent;
    SocketThread ThreadSocket;
    BSSocketServer Socket;
    BSSpinLock SocketSendLock;
    BSFixedString VersionString;
};

static inline void AcquireSpinLock(BSSpinLock& lock) {
    uint32_t threadId = GetCurrentThreadId();
    if (lock.owningThread == threadId) {
        // BSSpinLock.h:26
        _InterlockedIncrement(&lock.lockCount);
    } else {
        uint32_t spinCount = 0;
        // BSSpinLock.h:24
        while (_InterlockedCompareExchange(&lock.lockCount, 1, 0) != 0) {
            if (spinCount < 10000) {
                ++spinCount;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        lock.owningThread = threadId;
        _mm_mfence();
    }
}

// src: PC_PDB_2019 0x142927590
void BSSystemMonitor::DoSocketThreadProc() {
    while (ThreadSocket.bInitialized) {
        Socket.Connect(9990);
        MemoryManager::AutoScrapBuffer socketBuff(0x40000, 8);
        unsigned char* pSocketBuff = static_cast<unsigned char*>(socketBuff.pPtr);
        uint64_t bytesBuffered = 0;
        bool bContinue = true;

        if (!OnConnectedAppFlag) {
            BSSystemMonitorMessageNewSession msg;
            AcquireSpinLock(SocketSendLock);
            Socket.Send(reinterpret_cast<const unsigned char*>(&msg), msg.uiSize);
            SocketSendLock.Unlock();
            OnConnectedAppFlag = true;
        }

        while (ThreadSocket.bInitialized && bContinue) {
            uint64_t uibytesReceived = 0;
            BSSocketError socketError = Socket.Receive(
                pSocketBuff + bytesBuffered,
                0x40000,
                uibytesReceived);
            if (BSSocketError_NONE == socketError && uibytesReceived != 0) {
                bytesBuffered += uibytesReceived;
                bContinue = true;

                const unsigned char* ptr = pSocketBuff;
                uint64_t remaining = bytesBuffered;
                if (remaining >= sizeof(BSSystemMonitorMessage)) {
                    bool hasMore;
                    do {
                        const BSSystemMonitorMessage* clientMsg = reinterpret_cast<const BSSystemMonitorMessage*>(ptr);
                        hasMore = remaining >= clientMsg->uiSize;
                        if (hasMore) {
                            ProcessClientMessage(*clientMsg);
                            ptr += clientMsg->uiSize;
                            remaining -= clientMsg->uiSize;
                            hasMore = remaining >= sizeof(BSSystemMonitorMessage);
                        }
                    } while (hasMore);
                }
                uint64_t bytesProcessed = bytesBuffered - remaining;
                bytesBuffered -= bytesProcessed;
                if (bytesBuffered != 0) {
                    MemoryManager::AutoScrapBuffer buff(bytesBuffered, 8);
                    void* pTempBuff = buff.pPtr;
                    memcpy_s(pTempBuff, bytesBuffered,
                             pSocketBuff + bytesProcessed,
                             bytesBuffered);
                    memcpy_s(pSocketBuff, 0x40000, pTempBuff, bytesBuffered);
                }
            } else {
                bContinue = false;
            }
        }

        Socket.Close();
    }
}
}   // namespace ns_BSSystemMonitor_DoSocketThreadProc
#pragma pop_macro("WIN32_LEAN_AND_MEAN")
