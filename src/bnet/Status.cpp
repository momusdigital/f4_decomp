// Functions of bnet/Status in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <type_traits>
#include <cstdint>
#include <utility>
#include "shared/JsonBuilder.h"

// @f4 0x1426141b0
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace bnet_Status_GetExtServerStatusRequest_ctor
    {
        struct Request
        {
            Request(Tag akTag, int aiType, const void* apData);

            char data[0x22668];
        };
    }
    using bnet_Status_GetExtServerStatusRequest_ctor::Request;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_Status_GetExtServerStatusRequest
    {
        struct RequestPtr
        {
            RequestPtr(Request* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
                pRequest = 0;
            }

            Request* pRequest;
            void (*pDeleter)(Request*);
        };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_Status_GetExtServerStatusRequest::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Status_GetExtServerStatus(int aiType, const void* apData)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (bnet_impl_Memory_s_allocator(sizeof(Request))) Request(Tag(), aiType, apData))));
}
}

// @f4 0x1426142c0
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare(const char*, const char*);

extern const char str_Up[];

struct Optional {
    int value;
    uint8_t hasValue;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* bnet_Status_StatusEntryValueStringToEnum(void* self, const char* ref)
{
    Optional* result = (Optional*)self;
    Scratch s;
    s.v = 0;
    int cmp;

    cmp = bnet_impl_StringUtil_AsciiCaseCompare(ref, str_Up);
    if (cmp == 0) {
        result->hasValue = 1;
        int v = cmp;
        (&result->value)[0] = v;
        return result;
    }

    cmp = bnet_impl_StringUtil_AsciiCaseCompare(ref, "Down");
    if (cmp == 0) {
        result->hasValue = 1;
        int v = 1;
        (&result->value)[0] = v;
        return result;
    }

    cmp = bnet_impl_StringUtil_AsciiCaseCompare(ref, "Unknown");
    if (cmp == 0) {
        result->hasValue = 1;
        int v = 2;
        (&result->value)[0] = v;
        return result;
    }

    result->hasValue = 0;
    return result;
}

// @f4 0x142695b90
void bnet_impl_FixedVector_dtor_Status(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_Status_ExtServerStatusResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_impl_FixedVector_dtor_Status(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142695bc0

extern "C" void operator_delete_BGSAIWorldLocation(void* p);

struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};


struct HttpRequest : HttpRequestBase {
    virtual ~HttpRequest()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};

// src: PDB 1.10.155
void* bnet_Status_GetExtServerStatusRequest_scalar_deleting_dtor(HttpRequest* p, unsigned int flags)
{
    p->HttpRequest::~HttpRequest();
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(p);
    return p;
}

