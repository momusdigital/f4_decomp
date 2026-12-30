// Functions of game/ai/ActorPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e21760  game/ai/ActorPackage.cpp:61
namespace ns_ActorPackage_dtor {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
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

class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    virtual void GetPackageType();
    virtual void GetProcedureExecState();
    virtual void SetProcedureExecState();
    virtual void FUN_Slot4();
};

struct ActorPackage
{
    BSSpinLock lock;            // 0x00
    char pad08[8];
    ActorPackageData* child;     // 0x10

    void ActorPackage_dtor();
};

void ActorPackage::ActorPackage_dtor()
{
    {
        BSAutoLock guard(&lock);
        ActorPackageData* old = child;
        if (old)
        {
            child = 0;
            delete old;
        }
    }
    if (child)
        child->FUN_Slot4();
}
}   // namespace ns_ActorPackage_dtor
