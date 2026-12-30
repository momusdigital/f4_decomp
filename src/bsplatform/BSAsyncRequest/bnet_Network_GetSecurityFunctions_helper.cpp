#include "f4_common.h"

#define _Resetp _std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter
#include <memory>
#undef lock
#undef _Resetp

struct SecurityModule
{
};

// bnet::_impl::Mutex (0x28 bytes); lock and unlock are out of line.
struct BnetMutex
{
    unsigned char data[0x28];
};

// Deleter for the security module (empty, passed by value).
struct BnetDeleter
{
    void operator()(SecurityModule* module) const;
};

// The allocator the bnet layer hands to its shared pointers (empty, passed by value).
template<class T>
struct BnetAllocator
{
    typedef T value_type;

    template<class Other>
    struct rebind
    {
        typedef BnetAllocator<Other> other;
    };

    template<class Other>
    operator BnetAllocator<Other>() const
    {
        return BnetAllocator<Other>();
    }

    T* allocate(size_t count);
    void deallocate(T* pointer, size_t count);
    void destroy(T* pointer);
};

extern template void std::shared_ptr<SecurityModule>::_std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter<SecurityModule, BnetDeleter, BnetAllocator<SecurityModule> >(SecurityModule*, BnetDeleter, BnetAllocator<SecurityModule>);

void bnet_impl_Mutex_lock(BnetMutex* mutex);
void bnet_impl_Mutex_unlock(BnetMutex* mutex);

struct BnetNetwork
{
    unsigned char unknown_0000[0x1a820];
    std::weak_ptr<SecurityModule> security;     // 0x1a820
    unsigned char unknown_1a830[0xf0];
    BnetMutex mutex;                         // 0x1a920

    std::shared_ptr<SecurityModule> bnet_Network_LoadSecurity();
};

// Scoped lock on a bnet mutex; a null mutex is not locked.
struct BnetMutexLock
{
    explicit BnetMutexLock(BnetMutex* lockMutex)
    {
        mutex = lockMutex;
        if (mutex)
            bnet_impl_Mutex_lock(mutex);
    }

    ~BnetMutexLock()
    {
        if (mutex)
            bnet_impl_Mutex_unlock(mutex);
    }

    BnetMutex* mutex;
};

struct BnetSecurityLoader
{
    BnetNetwork* network;

    std::shared_ptr<SecurityModule> bnet_Network_GetSecurityFunctions_helper();
};

// src: reasoned
std::shared_ptr<SecurityModule> BnetSecurityLoader::bnet_Network_GetSecurityFunctions_helper()
{
    std::shared_ptr<SecurityModule> security = network->security.lock();
    if (!security)
    {
        BnetMutexLock lock(&network->mutex);

        if (!network->security.expired())
            return network->security.lock();

        security = network->bnet_Network_LoadSecurity();
        if (!security)
            return std::shared_ptr<SecurityModule>(nullptr, BnetDeleter(), BnetAllocator<SecurityModule>());

        network->security = security;
        return security;
    }

    return security;
}
