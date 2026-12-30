// Functions of crt/src/locale0 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1429367e4  VC/crt_bld/self_64_amd64/crt/src/locale0.cpp:21
class StubPair {
public:
    StubPair* std_Fac_node_ctor(void* apFirst, void* apSecond);
    void* pFirst;
    void* pSecond;
};

StubPair* StubPair::std_Fac_node_ctor(void* _Nextarg, void* _Facptrarg)
{
    pFirst = _Nextarg;
    pSecond = _Facptrarg;
    return this;
}

// @f4 0x1429367f0  VC/crt_bld/self_64_amd64/crt/src/locale0.cpp:25
struct Tag {};

struct Resource
{
    virtual void Release(int flags);
    virtual void _Incref();
    virtual Resource* GetOwned();
};

struct Holder
{
    uint8_t pad0[0x8];
    Resource* inner;
};

void std_Fac_node_dtor(Holder* apHolder, Tag)
{
    Resource* owned = apHolder->inner->GetOwned();
    if (owned != nullptr)
    {
        owned->Release(1);
    }
}

// @f4 0x142936864
class Object {
public:
    virtual ~Object();
};
class _Facet_base {
public:
    virtual void Unk00();
    virtual void _Incref();
    virtual Object* Detach();  // slot 2
};
struct _Fac_node {
    void* _Next;               // 00
    _Facet_base* _Facptr;   // 08
};
void operator_delete_BGSAIWorldLocation(void* memory);

// Destroys the node: its owner gives up its object (slot 2), which is deleted; frees the node when flags bit 0 is set.
_Fac_node* std_Fac_node_scalar_deleting_dtor(_Fac_node* node, uint32_t flags)
{
    Object* object = node->_Facptr->Detach();
    if (object) {
        delete object;
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(node);
    }
    return node;
}

// @f4 0x1429368ac  VC/crt_bld/self_64_amd64/crt/src/locale0.cpp:55
struct Node {
    Node* next;  // 00
    void* value;           // 08
};
extern Node* Fac_head;
void* operator_new(size_t size);

// Pushes value onto the list at 0x1467347a8 (the head becomes null when the allocation fails).
void std_Facet_Register(void* _This)
{
    Node* node = static_cast<Node*>(operator_new(0x10));
    if (node) {
        node->next = Fac_head;
        node->value = _This;
    }
    Fac_head = node;
}

// @f4 0x142b511bc  VC/crt_bld/self_64_amd64/crt/src/locale0.cpp:48
void atexit_std_Fac_tidy_reg();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Fac_tidy_reg()
{
    atexit_atonexit(atexit_std_Fac_tidy_reg);
}
