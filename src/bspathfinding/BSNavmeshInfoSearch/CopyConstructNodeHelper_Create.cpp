#include "f4_common.h"

inline void* operator new(size_t, void* p) throw() { return p; }

struct Rest
{
    Rest() throw() : a(0), b(0), c(0), d(0), e(0) {}
    uint64_t a, b, c, d, e;
};

struct Node
{
    explicit Node(const uint64_t& v) throw() : next(0), value(v) {}
    void* next;
    uint64_t value;
    Rest rest;
};

struct Pool;
Node* BSTObjectArena_Reserve_BSNavmeshInfo(Pool* pool);

struct Builder
{
    Pool* pool;       // 0x00
    const uint64_t* source;     // 0x08

    Node* CopyConstructNodeHelper_Create_BSNavmeshInfo();
};

Node* Builder::CopyConstructNodeHelper_Create_BSNavmeshInfo()
{
    const uint64_t* src = source;
    Node* node = BSTObjectArena_Reserve_BSNavmeshInfo(pool);
    return node ? new (node) Node(*src) : 0;
}
