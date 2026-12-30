#include "f4_common.h"
#include "BSSpinLock.h"

namespace BSStringPool { class Entry; }
class GameVM;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};
#include <stddef.h>


namespace BSScript {
    class IVirtualMachine {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void SetOverstressed(bool abOverstressed);
    };

    class SimpleAllocMemoryPagePolicy {
    public:
        char pad0[24];
        bool bOutOfMemory;
        char pad19[23];
    };

    class ICachedErrorMessage;
}

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* apThis);   // BSScript::ICachedErrorMessage::ICachedErrorMessage
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* apThis);   // BSScript::ICachedErrorMessage::~ICachedErrorMessage
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_vftable;                      // vftable of CachedErrorMessageImpl<lambda>

namespace BSScript {
    class ICachedErrorMessage {
    public:
        ICachedErrorMessage(const void* apVtbl) { BSScript_ICachedErrorMessage_ctor(this); pVtbl = apVtbl; }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
        const void* pVtbl;
    };

    namespace Internal {
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage {
        public:
            CachedErrorMessageImpl(const F& aFunc) : ICachedErrorMessage(&BSScript_Internal_CachedErrorMessageImpl_lambda_c44894a3_vftable), m_func(aFunc) {}

            const F& m_func;
            BSFixedString m_cachedMsg;
        };
    }

    class ErrorLogger {
    public:
        enum Severity {
            Info = 0,
            Warning = 1,
            Error = 2
        };

        template <class T>
        void PostError(const T& arMessage, Severity aeSeverity);

    private:
        friend class ::GameVM;
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

namespace GameScript {
    class Logger : public BSScript::ErrorLogger {
    public:
        char pad[0xb0];
    };
}

class GameVM {
private:
    void HandleOverflows();
public:
    void DumpRunningStacksToLog();

    char pad0[0xb0];
    BSScript::IVirtualMachine* pImpl;
    char padB8[0x10];
    BSScript::SimpleAllocMemoryPagePolicy kMemoryPagePolicy;
    char padF8[0x38];
    GameScript::Logger kLogger;
    char pad1E0[0x604 - 0x1e0];
    BSSpinLock kVMTimeLock;
    uint32_t uiCurrentTime;
    uint32_t uiCurrentMenuModeTime;
    uint32_t uiCurrentGameTime;
    char pad618[0x8788 - 0x618];
    BSSpinLock kStatsWarningLock;
    uint32_t uiInitialSuspendOverageTime;
    uint32_t uiInitialRunningOverageTime;
    uint32_t uiInitialStackMemoryOverageTime;
    uint32_t uiLastWarningTime;
    uint32_t uiOverflowFlags;
};

struct HandleOverflowsMsgFn {
    const char*& rsstacks;
    HandleOverflowsMsgFn(const char*& a) : rsstacks(a) {}
    void operator()(BSFixedString& arMsg) const { (void)arMsg; }
};

struct OverageCheck {
    GameVM* pVM;
    uint32_t uiTime;
    bool& rbissueWarning;
    OverageCheck(GameVM* p, uint32_t& t, bool& b) : pVM(p), uiTime(t), rbissueWarning(b) {}
    __forceinline bool operator()(uint32_t auiFlag, uint32_t& ruiInitial) const {
        bool bOver;
        if (pVM->uiOverflowFlags & auiFlag) {
            bOver = true;
            if (ruiInitial == 0) {
                ruiInitial = uiTime;
            } else if (ruiInitial + 5000 < uiTime) {
                if (pVM->uiLastWarningTime + 60000 < uiTime || pVM->uiLastWarningTime == 0) {
                    rbissueWarning = true;
                    pVM->uiLastWarningTime = uiTime;
                }
            }
        } else {
            bOver = false;
            ruiInitial = 0;
        }
        return bOver;
    }
};

// src: PC_PDB_2019 0x1413776c0
void GameVM::HandleOverflows() {
    uint32_t currentTime;
    {
        BSAutoLock<BSSpinLock> lock(kVMTimeLock);
        currentTime = uiCurrentMenuModeTime;
    }

    bool bissueWarning = false;
    bool bSuspended;
    bool bRunning;
    bool bStackMem;
    {
        BSAutoLock<BSSpinLock> lock(kStatsWarningLock);
        OverageCheck check(this, currentTime, bissueWarning);
        bSuspended = check(2, uiInitialSuspendOverageTime);
        bRunning = check(4, uiInitialRunningOverageTime);
        bStackMem = check(8, uiInitialStackMemoryOverageTime);
    }

    if (!bSuspended && !bRunning && !bStackMem) {
        kMemoryPagePolicy.bOutOfMemory = false;
        pImpl->SetOverstressed(false);
        return;
    }

    kMemoryPagePolicy.bOutOfMemory = true;
    pImpl->SetOverstressed(true);

    if (bissueWarning) {
        const char* sstacks = bRunning ? (bSuspended ? "running and suspended" : "running") : "suspended";
        if (!bSuspended && !bRunning) {
            kLogger.PostError("Out of stack memory, dumping stacks:", BSScript::ErrorLogger::Error);
        } else {
            HandleOverflowsMsgFn msgFn(sstacks);
            BSScript::Internal::CachedErrorMessageImpl<HandleOverflowsMsgFn> msg(msgFn);
            kLogger.PostCachedError(msg, BSScript::ErrorLogger::Info);
        }
        DumpRunningStacksToLog();
    }
}
