#include "f4_common.h"

// src: PC_PDB_2019 0x14258fb70
// BSPlatform::BSAsyncRequestBase::BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
// 115 bytes.

// bnet::AsyncOperationProxy's move constructor is not in the shared symbol map yet.
extern "C" void bnet_AsyncOperationProxy_ctor(void* pThis, void* pOther);

// src: msvcr110 __imp__Xtime_get_ticks 0x142c17808
extern "C" __declspec(dllimport) __int64 __cdecl _Xtime_get_ticks(void);

// The kit has no BSFixedString header.
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        AsyncOperationProxy(AsyncOperationProxy&& aOther) { bnet_AsyncOperationProxy_ctor(this, &aOther); }
        ~AsyncOperationProxy();

        char m_kUnknown[0x20];
    };
}

namespace BSPlatform
{
    class BSAsyncRequestBase
    {
    public:
        BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy);

        virtual ~BSAsyncRequestBase();

        // +0x08
        bnet::AsyncOperationProxy asyncProxy;
        // +0x28
        __int64 iCreateTime;
        // +0x30
        ::BSFixedString sName;
        // +0x38
        unsigned int uNameCrc32;
    };
}

BSPlatform::BSAsyncRequestBase::BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
    : asyncProxy(static_cast<bnet::AsyncOperationProxy&&>(aAsyncProxy))
    , iCreateTime(0)
    , sName()
    , uNameCrc32(0)
{
    iCreateTime = _Xtime_get_ticks() / 10000;
}
