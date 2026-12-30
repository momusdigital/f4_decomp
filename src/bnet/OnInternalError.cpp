// Functions of bnet/OnInternalError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <assert.h>
#include <new>

// @f4 0x142645d70
struct bnet_OnInternalError_operator_call_Object;
void bnet_Network_PushInternalError(bnet_OnInternalError_operator_call_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct bnet_OnInternalError_operator_call_Ptr
{
    bnet_OnInternalError_operator_call_Object* object;
    void bnet_OnInternalError_operator_call();
};

void bnet_OnInternalError_operator_call_Ptr::bnet_OnInternalError_operator_call()
{
    if (object)
        bnet_Network_PushInternalError(object);
}
