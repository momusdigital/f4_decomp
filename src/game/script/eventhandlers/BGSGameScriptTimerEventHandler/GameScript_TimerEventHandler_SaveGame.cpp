#include "BSSpinLock.h"
#include "BSTSingletonSDM.h"
#include "BSTArray_inst.h"
#include "BSScript_IVirtualMachine.h"

class GameVM {
public:
    unsigned GetCurrentVMTime() const;
    unsigned GetCurrentVMMenuModeTime() const;
    unsigned GetCurrentVMGameTime() const;
};

namespace BSScript {
class IVMSaveLoadInterface;
}

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual int Seek(unsigned __int64, int) const = 0;
    virtual int Read(unsigned __int64, unsigned char*) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 aSize, const unsigned char* apData) = 0;
    struct Buffer {
        char* start;
        char* end;
        char* cursor;
    };
    unsigned references;
    unsigned char streamFlags[4];
    Buffer* buffer;
    bool buffered;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
    // Only the last count uses the out-of-line Write<unsigned> call.
    template <class T> BSStorageDefs::ErrorCode Write(T akValue);
    template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aValue) {
        BSStorageDefs::ErrorCode error;
        if (buffered && buffer) {
            error = PrepareStreamBuffer(sizeof(T));
            if (!error) {
                Buffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = aValue;
                active->cursor += sizeof(T);
            }
        } else {
            error = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return error;
    }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned auiContext) : previous(etMemContextS) {
        etMemContextS = auiContext;
    }
    ~MemoryContext() { etMemContextS = previous; }
};

template<class T>
struct BSTPriorityQueue : BSTArray<T, BSTArrayHeapAllocator> {
    bool empty() const { return size == 0; }
    typedef const T* pointer;
    struct iterator {
        pointer current;
        iterator(pointer p) : current(p) {}
        bool operator!=(const iterator& rhs) const { return current != rhs.current; }
        iterator& operator++() { ++current; return *this; }
        const T& operator*() const { return *current; }
    };
    iterator begin() const { return empty() ? 0 : static_cast<const T*>(data); }
    iterator end() const { return empty() ? 0 : static_cast<const T*>(data) + size; }
};

namespace GameScript {
namespace Internal {
class ScriptTimer;
}

class TimerEventHandler : public BSTSingletonSDM<TimerEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~TimerEventHandler();
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, BSStorage& arStorage) const;
    struct WaitingTimer;
    GameVM& rGameVM;
    // Only the size of the VM smart pointer matters for the lock offset.
    BSScript::IVirtualMachine* pVM;
    mutable BSSpinLock WaitTimerLock;
    BSTPriorityQueue<WaitingTimer> WaitingTimers;
    BSTPriorityQueue<WaitingTimer> MenuModeWaitingTimers;
    BSTPriorityQueue<WaitingTimer> GameTimeWaitingTimers;
    mutable BSSpinLock TimerLock;
    // The visitor receives the address of each smart pointer without copying it.
    BSTPriorityQueue<Internal::ScriptTimer*> TimerQueue;
    BSTPriorityQueue<Internal::ScriptTimer*> TimerGameTimeQueue;
};

// Each waiting entry occupies 16 bytes. The visitor owns its contents.
struct TimerEventHandler::WaitingTimer {
    unsigned char entry[16];
};

struct WaitSave {
    bool& result;
    const TimerEventHandler* handler;
    BSStorage& storage;
};
struct TimerSave {
    bool& result;
    const TimerEventHandler* handler;
    BSStorage& storage;
    const BSScript::IVMSaveLoadInterface& interfaceRef;
};

extern int BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(const WaitSave*, const TimerEventHandler::WaitingTimer*, unsigned, unsigned);
extern int BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call(const TimerSave*, Internal::ScriptTimer* const*, unsigned, unsigned);

// src: PC_PDB_2019 0x14146cdf0
bool TimerEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, BSStorage& arStorage) const
{
    MemoryContext context(0x12);
    bool bretVal = true;
    // Q14: the clock snapshots have separate homes across the two locks.
    const unsigned& uicurTime = rGameVM.GetCurrentVMTime();
    const unsigned& uicurNonMenuModeTime = rGameVM.GetCurrentVMMenuModeTime();
    const unsigned& uicurGameTime = rGameVM.GetCurrentVMGameTime();
    const unsigned millisecondsPerDay = 86400000;

    WaitSave waitSaveFunctor = { bretVal, this, arStorage };
    {
        BSAutoLock<BSSpinLock> lock(WaitTimerLock);
        bretVal = arStorage.WriteData(WaitingTimers.size) == BSStorageDefs::kNone;
        if (bretVal) {
            for (auto& timer : WaitingTimers) {
                if (BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(&waitSaveFunctor, &timer, uicurTime, millisecondsPerDay) != BSContainer::kContinue)
                    break;
            }
        }

        bretVal = bretVal && arStorage.WriteData(MenuModeWaitingTimers.size) == BSStorageDefs::kNone;
        if (bretVal) {
            for (auto& timer : MenuModeWaitingTimers) {
                if (BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(&waitSaveFunctor, &timer, uicurNonMenuModeTime, millisecondsPerDay) != BSContainer::kContinue)
                    break;
            }
        }

        bretVal = bretVal && arStorage.WriteData(GameTimeWaitingTimers.size) == BSStorageDefs::kNone;
        if (bretVal) {
            for (auto& timer : GameTimeWaitingTimers) {
                if (BGSGameScriptTimerEventHandler_lambda_a06b4dd0_operator_call(&waitSaveFunctor, &timer, uicurGameTime, 0) != BSContainer::kContinue)
                    break;
            }
        }
    }

    if (bretVal) {
        TimerSave timerSaveFunctor = { bretVal, this, arStorage, aSaveLoadInterface };
        BSAutoLock<BSSpinLock> lock(TimerLock);
        bretVal = arStorage.WriteData(TimerQueue.size) == BSStorageDefs::kNone;
        if (bretVal) {
            for (auto& timer : TimerQueue) {
                if (BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call(&timerSaveFunctor, &timer, uicurTime, millisecondsPerDay) != BSContainer::kContinue)
                    break;
            }
        }

        bretVal = bretVal && arStorage.Write(TimerGameTimeQueue.size) == BSStorageDefs::kNone;
        if (bretVal) {
            for (auto& timer : TimerGameTimeQueue) {
                if (BGSGameScriptTimerEventHandler_lambda_90e93878_operator_call(&timerSaveFunctor, &timer, uicurGameTime, 0) != BSContainer::kContinue)
                    break;
            }
        }
    }
    return bretVal;
}
}
