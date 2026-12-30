// Functions of bnet/UserLock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"
#include <stdexcept>
#include <bitset>
#include <memory>

// @f4 0x1425fc110
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void bnet_UserLock_dtor(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}

// @f4 0x1425fcc00
class NiObject {
public:
    bool IsValid();

    void* vtable;
};

bool NiObject::IsValid()
{
    return vtable != 0;
}

// @f4 0x14264bf50
void std_weak_ptr_bnet_InternalUser_lock(void*, void*);

void* bnet_UserLock_ctor(void* object, void* object2)
{
    std_weak_ptr_bnet_InternalUser_lock(object2, object);
    return object;
}
