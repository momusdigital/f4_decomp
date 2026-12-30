#pragma once
#include "f4_common.h"

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_SessionAuthResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};
