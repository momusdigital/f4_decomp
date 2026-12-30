// Functions of bnet/UgcChunkUploadResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <memory>
#include <new>

// @f4 0x1425e03b0
struct Mutex
{
	void bnet_impl_Mutex_lock();  // lock
	void bnet_impl_Mutex_unlock();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

typedef void (*FreeFunc)(void* a_memory);
extern FreeFunc bnet_impl_detail_ToValue_ctor_helper;

struct ScopedLock
{
	explicit ScopedLock(SharedLock* a_lock) : lock(a_lock)
	{
		if (lock)
			lock->mutex.bnet_impl_Mutex_lock();
	}
	~ScopedLock()
	{
		if (lock)
			lock->mutex.bnet_impl_Mutex_unlock();
	}
	SharedLock* lock;
};

struct Node;
class Owner
{
public:
	virtual void Unk00();
	virtual void Remove(Node* a_node);
};

struct Node
{
	Owner* owner;      // 00
	uint64_t unk08;    // 08
	uint64_t unk10;    // 10
	uint64_t unk18;    // 18
	SharedLock* lock;  // 20

	void bnet_UgcChunkUploadResult_dtor();
};

void Node::bnet_UgcChunkUploadResult_dtor()
{
	{
		ScopedLock guard(lock);
		if (owner)
			owner->Remove(this);
	}
	SharedLock* l = lock;
	if (_InterlockedDecrement(&l->refCount) <= 0 && l)
	{
		l->Destroy(0);
		bnet_impl_detail_ToValue_ctor_helper(l);
	}
}

// @f4 0x1425e0430
namespace ns_bnet_UgcChunkUploadResult_UploadNextChunk {
struct Lockable
{
    uint8_t pad00[0x10];
    uint8_t lock[0x10];         // 0x10
};

void bnet_impl_Mutex_lock(void* lock);
void bnet_impl_Mutex_unlock(void* lock);

struct Guard
{
    Lockable* owner;
    explicit Guard(Lockable* o) : owner(o) { if (owner) bnet_impl_Mutex_lock(owner->lock); }
    ~Guard() { if (owner) bnet_impl_Mutex_unlock(owner->lock); }
};

struct Target
{
    virtual uint64_t Invoke(uint64_t a, uint64_t b);
};

struct Obj
{
    Target* target;   // 0x00
    uint8_t pad08[0x18];
    Lockable* owner;  // 0x20

    uint64_t bnet_UgcChunkUploadResult_UploadNextChunk(uint64_t a, uint64_t b);
};

uint64_t Obj::bnet_UgcChunkUploadResult_UploadNextChunk(uint64_t a, uint64_t b)
{
    Guard guard(owner);
    if (target)
        return target->Invoke(a, b);
    return 0x17000000000002ull;
}
}   // namespace ns_bnet_UgcChunkUploadResult_UploadNextChunk
