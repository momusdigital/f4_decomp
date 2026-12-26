// src/f4staging/f4blk_142920000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>

// @f4 0x1429270c0
namespace f4m_1429270c0 {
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
uint32_t FUN_141ba5310(const NiTexture*);
uint32_t FUN_141ba5330(const NiTexture*);
extern NiTexture* DAT_145c08f60;
extern char DAT_145c08f88[];

class BSSystemMonitorMessage {
public:
    uint32_t uiEndianFlag;
    uint32_t uiMsgSize;
    int32_t eType;
};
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
void FUN_142927fd0(void* db, SendModelInfoFunctor* f);
extern char* DAT_1458cd0a0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct TlsTagScope {
    explicit TlsTagScope(uint32_t tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~TlsTagScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct BSSocketError { char b[8]; };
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
    case 6:
        SendMemoryCapture();
        break;
    case 26:
    case 28:
        break;
    case 30: {
        bool old = bSendMemOpMessages;
        bSendMemOpMessages = static_cast<const MsgBool&>(arMsgC).flag;
        if (old && !bSendMemOpMessages) SetEvent(MessageAvailEvent);
        SetEvent(ClientMemOpMessageEvent);
        ThreadMemOps.SetThreadPriority(bSendMemOpMessages ? 2 : -1);
        break;
    }
    case 32: {
        BSSystemMonitorMessageTextureInfoSendBegin beginMsg;
        beginMsg.uiMsgSize = 12; beginMsg.eType = 0x21; beginMsg.uiEndianFlag = 1;
        SendClientMessage(beginMsg);
        BSSystemMonitorMessageTextureInfoSendPacket packetMsg;
        BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo info;
        EnterCriticalSection(DAT_145c08f88);
        for (NiTexture* t = DAT_145c08f60; t; t = t->next) {
            if (!t->renderer) continue;
            StrNCpy(info.name, t->name.QString(), 255);
            info.name[255] = 0;
            info.memSize = FUN_141ba5310(t);
            info.totalSize = FUN_141ba5330(t);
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
        LeaveCriticalSection(DAT_145c08f88);
        BSSystemMonitorMessageTextureInfoSendEnd endMsg;
        endMsg.uiMsgSize = 12; endMsg.eType = 0x22; endMsg.uiEndianFlag = 1;
        SendClientMessage(endMsg);
        break;
    }
    case 36: {
        BSSystemMonitorMessageModelInfoSendBegin beginMsg;
        beginMsg.uiMsgSize = 12; beginMsg.eType = 0x25; beginMsg.uiEndianFlag = 1;
        SendClientMessage(beginMsg);
        BSSystemMonitorMessageModelInfoSendPacket packetMsg;
        SendModelInfoFunctor functor;
        functor.monitor = this;
        functor.packet = &packetMsg;
        FUN_142927fd0(DAT_1458cd0a0 + 0x100, &functor);
        if (packetMsg.NumInfo > 0) SendClientMessage(packetMsg);
        BSSystemMonitorMessageModelInfoSendEnd endMsg;
        endMsg.uiMsgSize = 12; endMsg.eType = 0x26; endMsg.uiEndianFlag = 1;
        SendClientMessage(endMsg);
        break;
    }
    case 40: {
        TlsTagScope tagScope(0x59);
        if (pScreenshotCallback) pScreenshotCallback();
        break;
    }
    case 45: {
        int* bad = 0;
        *bad = 0;
        break;
    }
    case 43:
        SendCellInfoMessages = static_cast<const MsgBool&>(arMsgC).flag;
        break;
    default:
        return;
    }
}
}   // namespace f4m_1429270c0

// @f4 0x142927590
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace f4m_142927590 {
#define WIN32_LEAN_AND_MEAN

class BSSocketError {
public:
    BSSocketError() {}
    bool operator==(const BSSocketError& other) const {
        return errorCode == other.errorCode;
    }

    uint32_t errorCode;
};

extern BSSocketError DAT_145c05e64;
extern bool DAT_146733830;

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
    uint64_t unknown38;
    uint64_t unknown40;
    volatile bool bInitialized;
};

struct BSEventFlag {
    HANDLE eventHandle;
};

template <class T, template <class> class Op>
class BSTSingletonSDM {
    uint8_t dummy;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer {};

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
        _InterlockedIncrement(reinterpret_cast<volatile long*>(&lock.lockCount));
    } else {
        uint32_t spinCount = 0;
        // BSSpinLock.h:24
        while (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&lock.lockCount), 1, 0) != 0) {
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

        if (!DAT_146733830) {
            BSSystemMonitorMessageNewSession msg;
            AcquireSpinLock(SocketSendLock);
            Socket.Send(reinterpret_cast<const unsigned char*>(&msg), msg.uiSize);
            SocketSendLock.Unlock();
            DAT_146733830 = true;
        }

        while (ThreadSocket.bInitialized && bContinue) {
            uint64_t uibytesReceived = 0;
            BSSocketError socketError = Socket.Receive(
                pSocketBuff + bytesBuffered,
                0x40000,
                uibytesReceived);
            if (DAT_145c05e64 == socketError && uibytesReceived != 0) {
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
}   // namespace f4m_142927590
#pragma pop_macro("WIN32_LEAN_AND_MEAN")
