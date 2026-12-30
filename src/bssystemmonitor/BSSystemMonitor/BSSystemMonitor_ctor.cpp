#include "f4_common.h"
#include "BSSpinLock.h"

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int manualReset, int initiallySignaled, const char*);

class BSThread {
public:
    BSThread() throw();
    virtual ~BSThread() throw();
    unsigned char threadState[0x48];
};

class BSSocketServer {
public:
    BSSocketServer() throw();
    unsigned char state[0x18];
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    const char* data;
};

extern BSFixedString DefaultVersionStringC;     // DefaultVersionString

class BSSystemMonitor;

class BSSystemMonitor;
namespace BSSystemMonitorMessageMemOps { class MemOp; }
namespace BSTLocklessQueue {
template <class T, unsigned A, unsigned B> class PtrMultiProdCons;
template <class Q, class T, unsigned A, unsigned B>
class ObjQueueBase {
    friend class ::BSSystemMonitor;
private:
    ObjQueueBase() throw();
    unsigned char storage[0x90500 - 0x100];
};

}

class BSEventFlag {
public:
    BSEventFlag() : handle(CreateEventA(0, 0, 0, 0)) {}
    void* handle;
};

class BSSystemMonitor;
extern BSSystemMonitor* BSTSingletonSDMBase_pinstanceS_BSSystemMonitor;

struct BSTSingletonSDM_BSSystemMonitor {
    char pad;
    BSTSingletonSDM_BSSystemMonitor(BSSystemMonitor* self) { BSTSingletonSDMBase_pinstanceS_BSSystemMonitor = self; }
};

struct ZeroSpinLock : BSSpinLock {
    ZeroSpinLock() { owningThread = 0; lockCount = 0; }
};

class BSSystemMonitor : public BSTSingletonSDM_BSSystemMonitor {
public:
    BSSystemMonitor() throw();

    class SocketThread : public BSThread {
    public:
                virtual ~SocketThread();
        BSSystemMonitor* owner;         // 0x50
    };
    class MemOpsThread : public BSThread {
    public:
                virtual ~MemOpsThread();
        BSSystemMonitor* owner;
        unsigned char pad58[0x10];         // 0x50
    };

    BSEventFlag ClientMemOpMessageEvent;    // 0x08
    BSEventFlag MessageAvailEvent;          // 0x10
    SocketThread ThreadSocket;              // 0x18
    BSSocketServer Socket;                  // 0x70
    ZeroSpinLock SocketSendLock;              // 0x88
    BSFixedString VersionString;            // 0x90
    MemOpsThread ThreadMemOps;              // 0x98
    BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>, BSSystemMonitorMessageMemOps::MemOp, 1024, 0> MemOpsQueue;   // 0x100
    bool bSendMemOpMessages;                // 0x90500
    bool SendCellInfoMessages;              // 0x90501
    void* pScreenshotCallback;              // 0x90508
};

// src: PC_PDB_2019 0x1429267e0
BSSystemMonitor::BSSystemMonitor() throw()
    : BSTSingletonSDM_BSSystemMonitor(this), VersionString(DefaultVersionStringC)
{
    bSendMemOpMessages = false;
    SendCellInfoMessages = false;
    pScreenshotCallback = 0;
    ThreadSocket.owner = this;
    ThreadMemOps.owner = this;
}
