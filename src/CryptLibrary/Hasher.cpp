// Functions of CryptLibrary/Hasher in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e6d10
namespace ns_CryptLibrary_Hasher_256_ctor {
struct Object
{
    void* buffer;
};

extern void* (*CryptLibrary_CryptLibrary_sAllocator)(uint64_t size);
extern void sha256_init(void* buffer);

Object* CryptLibrary_Hasher_256_ctor(Object* object)
{
    object->buffer = 0;
    void* buffer = CryptLibrary_CryptLibrary_sAllocator(0x110);
    object->buffer = buffer;
    sha256_init(buffer);
    return object;
}
}   // namespace ns_CryptLibrary_Hasher_256_ctor

// @f4 0x1425e6d40
namespace ns_CryptLibrary_Hasher_160_ctor {
struct Object
{
    void* buffer;
};

extern void* (*CryptLibrary_CryptLibrary_sAllocator)(uint64_t size);
extern void sha1_init(void* buffer);

Object* CryptLibrary_Hasher_160_ctor(Object* object)
{
    object->buffer = 0;
    void* buffer = CryptLibrary_CryptLibrary_sAllocator(0x110);
    object->buffer = buffer;
    sha1_init(buffer);
    return object;
}
}   // namespace ns_CryptLibrary_Hasher_160_ctor

// @f4 0x1425e6d70
namespace ns_CryptLibrary_Hasher_224_ctor {
struct Object
{
    void* buffer;
};

extern void* (*CryptLibrary_CryptLibrary_sAllocator)(uint64_t size);
extern void sha224_init(void* buffer);

Object* CryptLibrary_Hasher_224_ctor(Object* object)
{
    object->buffer = 0;
    void* buffer = CryptLibrary_CryptLibrary_sAllocator(0x110);
    object->buffer = buffer;
    sha224_init(buffer);
    return object;
}
}   // namespace ns_CryptLibrary_Hasher_224_ctor

// @f4 0x1425e6db0
extern void (*CryptLibrary_Hasher_256_dtor_data)(void* object);  // the registered release function

// Releases the object the holder points to through the registered function CryptLibrary_Hasher_256_dtor_data.
void CryptLibrary_Hasher_160_dtor(void** holder)
{
    CryptLibrary_Hasher_256_dtor_data(*holder);
}

// @f4 0x1425e6dc0
extern void (*CryptLibrary_Hasher_256_dtor_data)(void* handle); // an imported function, called through its pointer

// Reasoned: releases the handle this wrapper holds.
struct CryptLibrary_Hasher_224_dtor_Wrapper
{
    void* handle;
    void CryptLibrary_Hasher_224_dtor();
};

void CryptLibrary_Hasher_224_dtor_Wrapper::CryptLibrary_Hasher_224_dtor()
{
    CryptLibrary_Hasher_256_dtor_data(handle);
}

// @f4 0x1425e6dd0
void sha256_process(void*);

void CryptLibrary_Hasher_256_AddData(void* apArg1)
{
    sha256_process(*(void**)apArg1);
}

// @f4 0x1425e6de0
void sha1_process(void*);

void CryptLibrary_Hasher_160_AddData(void* apArg1)
{
    sha1_process(*(void**)apArg1);
}

// @f4 0x1425e6df0
void sha256_process(void*);

void CryptLibrary_Hasher_224_AddData(void* apArg1)
{
    sha256_process(*(void**)apArg1);
}
