// Functions of bnet/OneToManyObserver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <algorithm>
#include <assert.h>
#include <windows.h>
#include <atomic>
#include <vector>

// @f4 0x1425eaa60
namespace ns_bnet_impl_OneToManyObserver_OnObservableDestruction {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
};

extern "C" void bnet_impl_OneToManyObserver_OnObservableDestruction(Cls* self)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    self->ptr08 = nullptr;
    if (p != nullptr) {
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
}
}   // namespace ns_bnet_impl_OneToManyObserver_OnObservableDestruction

// @f4 0x1425f0c10
namespace ns_bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_ctor {
struct ObserverCounter
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct ConfigurationEntry
{
    uint8_t unk00[0x78];
    ObserverCounter* counter;
};

struct OneToManyObserver
{
    const void* const* vtable;
    ConfigurationEntry* source;
    ObserverCounter* counter;
};

extern const void* const bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_vftable[];

void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver(ConfigurationEntry* source, OneToManyObserver* observer);

OneToManyObserver* bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_ctor(OneToManyObserver* self, ConfigurationEntry* source)
{
    self->source = source;
    self->vtable = bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_vftable;
    self->counter = source->counter;

    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_AddObserver(source, self);
    _InterlockedExchangeAdd(&self->counter->refCount, 1);
    return self;
}
}   // namespace ns_bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_ctor

// @f4 0x1425f1f30
namespace ns_bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
void bnet_impl_Mutex_lock(void* lock);
void bnet_impl_Mutex_unlock(void* lock);
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_RemoveObserver(void* observable, void* observer);

namespace bnet {
class ConfigurationEntry;
namespace _impl {

struct SharedState {
    virtual void Destroy(int flags) = 0;
    volatile long refCount;
    int unk0C;
    void* lock;
};

struct LockGuard {
    SharedState* state;
    LockGuard(SharedState* s) : state(s) {
        bnet_impl_Mutex_lock(&state->lock);
    }
    ~LockGuard() {
        bnet_impl_Mutex_unlock(&state->lock);
    }
};

// src: RTTI 0x1425f1f30
template <typename T>
class OneToManyObserver {
public:
    virtual ~OneToManyObserver() {
        if (state) {
            {
                LockGuard guard(state);
                bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_RemoveObserver(observable, this);
            }
            SharedState* s = state;
            if (_InterlockedDecrement(&s->refCount) <= 0 && s) {
                s->Destroy(0);
                bnet_impl_detail_ToValue_ctor_helper_address(s);
            }
        }
    }

    void* observable;
    SharedState* state;
};

template class OneToManyObserver<ConfigurationEntry>;

} // namespace _impl
} // namespace bnet
}   // namespace ns_bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_dtor
