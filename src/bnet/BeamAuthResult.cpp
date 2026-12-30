// Functions of bnet/BeamAuthResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include <cstdint>

// @f4 0x1426526b0
typedef void (*ReleaseFn)(void*);

struct Handle
{
    Handle(Handle&& other)
        : object(other.object), release(other.release)
    {
        other.object = 0;
        other.release = 0;
    }
    ~Handle()
    {
        if (release)
            release(object);
        object = 0;
    }

    void* object;                   // 0x00
    ReleaseFn release;    // 0x08
};

struct HandlePair
{
    HandlePair(Handle a, Handle b);

    Handle first;         // 0x00
    Handle second;        // 0x10
};

HandlePair::HandlePair(Handle a, Handle b)
    : first(std::move(a)), second(std::move(b))
{
}

// @f4 0x142652b90
struct CB
{
    void* ctx;
    void (*fn)(void*);
    ~CB()
    {
        if (fn)
            fn(ctx);
        ctx = 0;
    }
};

struct CBPair
{
    CB a;
    CB b;
    void bnet_BeamAuthResult_dtor();
};

void CBPair::bnet_BeamAuthResult_dtor()
{
    this->~CBPair();
}

// @f4 0x1426c03e0
struct Result
{
    void* unknown000;
    void* unknown008;

    ~Result();
};

struct Object
{
    uint8_t unknown000[0x10];
    Result unknown010;

    Result bnet_BeamAuthResult_MoveUnacceptedDocs();
};

Result Object::bnet_BeamAuthResult_MoveUnacceptedDocs()
{
    Result result;
    result.unknown000 = unknown010.unknown000;
    result.unknown008 = unknown010.unknown008;
    unknown010.unknown000 = 0;
    unknown010.unknown008 = 0;
    return result;
}

// @f4 0x1426c0410
struct Pair { void* a; void* b; };
struct Flag { volatile unsigned int value; unsigned long long pad; };
Pair* bnet_BeamAuthResult_MoveUserData(Pair* src, Pair* dst)
{
    Flag flag;
    dst->a = src->a;
    flag.value = 0;
    dst->b = src->b;
    src->a = nullptr;
    src->b = nullptr;
    return dst;
}
