// Functions of bnet/UserProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>
#include <stdexcept>
#include <new>

// @f4 0x142616e70
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[4];
    long refCount;
};

struct Holder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void bnet_UserProvider_dtor(Holder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
}

// @f4 0x14264ab40
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void bnet_UserProvider_Release(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}

// @f4 0x14264bf70
struct Object;
struct Localm18;
class Type2_8;
struct Result0;
struct Type4_8;
class Type5_8;

struct Object
{
	unsigned __int64 u0;
	Type2_8* p8;
};

struct Localm18
{
	char pad00[0x8];
	Type5_8* p8;
};

class Type2_8
{

public:
	virtual void V0();
	virtual void V1();
	char pad08[0x4];
	volatile long uc;
};

struct Result0
{
	unsigned __int64 u0;
	Type4_8* p8;
};

struct Type4_8
{
	char pad00[0xc];
	volatile long uc;
};

class Type5_8
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
	volatile long uc;
};

Result0* std_enable_shared_from_this_bnet_InternalUser_shared_from_this(unsigned __int64, void*);

Object* bnet_UserProvider_ctor_InternalUser(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	Result0* r0 = std_enable_shared_from_this_bnet_InternalUser_shared_from_this(auiArg1, &kLocalm18);
	apThis->u0 = 0;
	apThis->p8 = 0;
	Type4_8* v0 = r0->p8;
	unsigned __int64 v1 = r0->u0;
	if (v0)
	{
	_InterlockedIncrement(&v0->uc);
	}
	Type2_8* v2 = apThis->p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->uc))
	{
	v2->V1();
	}
	}
	apThis->p8 = (Type2_8*)v0;
	Type5_8* v3 = kLocalm18.p8;
	apThis->u0 = v1;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0();
	if (!_InterlockedDecrement(&v3->uc))
	{
	v3->V1();
	}
	}
	}
	return apThis;
}

// @f4 0x14264c010
void bnet_GetWeakUser(void* apThis);

void* bnet_UserProvider_ctor_User(void* apThis)
{
	bnet_GetWeakUser(apThis);
	return apThis;
}

// @f4 0x14264c040
void std_weak_ptr_bnet_InternalUser_lock(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 bnet_UserProvider_GetUser(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	std_weak_ptr_bnet_InternalUser_lock(auiArg0, auiArg1, auiArg2, auiArg3, 0);
	return auiArg1;
}
