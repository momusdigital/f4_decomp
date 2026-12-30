// Functions of crt/src/locale0 in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142936818  VC/crt_bld/self_64_amd64/crt/src/locale0.cpp:38
namespace ns_std_Fac_tidy_reg_t_dtor {
struct FacetVTable
{
    void* destroy;
    void* incref;
    void* (*decref)(void*);
};

struct FacetResultVTable
{
    void (*destroy)(void*, int);
};

struct FacetResult
{
    FacetResultVTable* vtbl;
};

struct _Facet_base
{
    FacetVTable* volatile vtbl;
};

struct _Fac_node
{
    _Fac_node* volatile _Next;
    _Facet_base* volatile _Facptr;
};

struct _Fac_tidy_reg_t
{
    void std_Fac_tidy_reg_t_dtor();
};

extern _Fac_node* Fac_head;
void operator_delete_BGSAIWorldLocation(void*);

static __forceinline void DestroyNode(_Fac_node* nodeptr, _Facet_base* facet)
{
    FacetResult* result = static_cast<FacetResult*>(facet->vtbl->decref(facet));
    if (result != nullptr)
        (&result->vtbl)[0]->destroy(result, 1);

    operator_delete_BGSAIWorldLocation(nodeptr);
}

void _Fac_tidy_reg_t::std_Fac_tidy_reg_t_dtor()
{
    _Fac_node* nodeptr;
    goto check;

process:
    {
        _Fac_node* next = (&nodeptr->_Next)[0];
        _Facet_base* facet = (&nodeptr->_Facptr)[0];
        (&Fac_head)[0] = next;
        DestroyNode(nodeptr, facet);
    }

check:
    nodeptr = Fac_head;
    if (nodeptr != nullptr)
        goto process;
}
}   // namespace ns_std_Fac_tidy_reg_t_dtor

// @f4 0x142c0bf10
namespace ns_atexit_std_Fac_tidy_reg {
struct FacetVTable
{
    void* destroy;
    void* incref;
    void* (*decref)(void*);
};

struct FacetResultVTable
{
    void (*destroy)(void*, int);
};

struct FacetResult
{
    FacetResultVTable* vtbl;
};

struct _Facet_base
{
    FacetVTable* volatile vtbl;
};

struct _Fac_node
{
    _Fac_node* volatile _Next;
    _Facet_base* volatile _Facptr;
};

struct _Fac_tidy_reg_t
{
    void atexit_std_Fac_tidy_reg();
};

extern _Fac_node* Fac_head;
void operator_delete_BGSAIWorldLocation(void*);

static __forceinline void DestroyNode(_Fac_node* nodeptr, _Facet_base* facet)
{
    FacetResult* result = static_cast<FacetResult*>(facet->vtbl->decref(facet));
    if (result != nullptr)
        (&result->vtbl)[0]->destroy(result, 1);

    operator_delete_BGSAIWorldLocation(nodeptr);
}

void _Fac_tidy_reg_t::atexit_std_Fac_tidy_reg()
{
    _Fac_node* nodeptr;
    goto check;

process:
    {
        _Fac_node* next = (&nodeptr->_Next)[0];
        _Facet_base* facet = (&nodeptr->_Facptr)[0];
        (&Fac_head)[0] = next;
        DestroyNode(nodeptr, facet);
    }

check:
    nodeptr = Fac_head;
    if (nodeptr != nullptr)
        goto process;
}
}   // namespace ns_atexit_std_Fac_tidy_reg
