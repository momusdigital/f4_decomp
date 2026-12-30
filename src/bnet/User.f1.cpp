// Functions of bnet/User in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1425dfd90
extern uint8_t* bnet_g_bnet;
extern uint64_t bnet_impl_StringUtil_CodePointLength_char(const char*);

// The text the request is made from. Its destructor has nothing to do.
struct RequestText
{
    virtual ~RequestText() {}

    uint8_t data[1096];
};

extern RequestText bnet_MakeCallback_lambda_c211967a(void*);

struct Request;
extern void bnet_impl_Observer_Release(Request*);

// Sent as soon as it is made.
struct Request
{
    Request(int64_t* a1, int kind, const RequestText& text);
    ~Request() { bnet_impl_Observer_Release(this); }

    uint8_t data[32];
};

extern void bnet_InternalUser_Logout(void*, void*);

void bnet_User_Logout(int64_t* a1)
{
    uint64_t s498;
    long n = _InterlockedOr((long*)((uint8_t*)(uintptr_t)a1[0] + 0x15d0), 0);
    if (n == 0 &&
        bnet_g_bnet != 0 &&
        *(char*)(bnet_g_bnet + 0x1b11c) != 0 &&
        bnet_impl_StringUtil_CodePointLength_char((const char*)(bnet_g_bnet + 0x1b090)) != 0)
    {
        Request(a1, 0, bnet_MakeCallback_lambda_c211967a(&s498));
    }
    bnet_InternalUser_Logout((void*)(uintptr_t)a1[0], a1);
}
