// Functions of bnet/UserProcessor/SessionProcessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <algorithm>
#include <assert.h>
#include <string.h>

// @f4 0x14264a9e0
uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* apText); // bnet::_impl::StringUtil::CodePointLength(const char*)

namespace bnet
{

enum BNetError
{
};

namespace _impl
{

class AsyncOperation
{
};

class SharedMutex;

template <class TOperation, class TError>
class Observable;

template <class TObservable>
class Observer
{
public:
    ~Observer() { Release(); }
    void Release();

private:
    TObservable*   m_observable;
    BNetError      m_terminationState;
    SharedMutex*   m_mutex;
};

template <class TChar>
class StdAllocator
{
};

namespace _detail
{

template <class TChar, int Capacity, int UnknownA, int UnknownB, class TAllocator>
class FixedString
{
public:
    class FakeVector
    {
    };

    FixedString() : m_length(0) { m_buffer[0] = '\0'; }
    void append(const char* apText) { Append(apText, bnet_impl_StringUtil_CodePointLength_char(apText)); }

private:
    void Append(const char* apText, uint64_t auLength);

public:
    FakeVector m_dynamicBuffer;
    uint64_t   m_length;
    char       m_buffer[Capacity];
};

} // namespace _detail
} // namespace _impl

typedef _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > AsyncOperationProxy;

class SessionAuthResult
{
public:
    ~SessionAuthResult() { bnet_SessionAuthResult_dtor(); }
    void bnet_SessionAuthResult_dtor(); // bnet::SessionAuthResult::~SessionAuthResult

    uint8_t unknown000[0xa28];
};

class HttpResponseInfo
{
public:
    uint8_t unknown000[0x430];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    uint8_t unknown008[0x10];
};

template <class TResult, class TInfo>
class Callback : public BaseCallback
{
public:
    ~Callback() {}

    TResult m_result;
    TInfo   m_responseInfo;
};

template <class TCallback, class TLambda>
class CallbackWrapper : public TCallback
{
public:
    TLambda m_lambda;
};

class BNetErrorResult
{
public:
    uint64_t m_errorCode;
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;
};

class OnInternalError
{
public:
    void bnet_OnInternalError_operator_call(const BNetErrorResult& arResult) const; // bnet::OnInternalError::operator()(const bnet::BNetErrorResult&) const

    void* unknown000;
};

class InternalUser
{
public:
    uint8_t unknown000[0x590];
    uint64_t m_sessionId;
    uint8_t unknown598[0x7d8];
    std::chrono::time_point<std::chrono::system_clock> m_expiryTime;
};

class UserProcessor
{
public:
    class SessionProcessor
    {
    public:
        void OnPump(UserProcessor& arUserProcessor, InternalUser& arInternalUser, std::chrono::time_point<std::chrono::system_clock> aNow);

        std::chrono::time_point<std::chrono::system_clock> m_nextRefreshTime;
        bool m_errorReported;
    };

    uint8_t unknown000[0x1a8];
    OnInternalError m_onInternalError;
    union
    {
        uint32_t m_flags;
        struct
        {
            uint8_t m_refreshInProgress;
            uint8_t unknown001[3];
        } m_refreshBits;
    };
};

} // namespace bnet

extern const char str_Session_was_expired_before_it_could_refr[]; // "Session was expired before it could refresh"

class lambda_588386b9a62f46a0d077492bf9f69e10
{
public:
    lambda_588386b9a62f46a0d077492bf9f69e10(bnet::UserProcessor::SessionProcessor* aSessionProcessor, bnet::UserProcessor* aUserProcessor, bnet::InternalUser* aInternalUser) : sessionProcessor(aSessionProcessor), userProcessor(aUserProcessor), internalUser(aInternalUser) {}

    bnet::UserProcessor::SessionProcessor* sessionProcessor;
    bnet::UserProcessor*                   userProcessor;
    bnet::InternalUser*                    internalUser;
};

bnet::CallbackWrapper<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, lambda_588386b9a62f46a0d077492bf9f69e10> bnet_MakeCallback_lambda_588386b9(const lambda_588386b9a62f46a0d077492bf9f69e10& arLambda); // bnet::MakeCallback<...>(const lambda&)

bnet::AsyncOperationProxy bnet_Session_Refresh(const bnet::InternalUser& arInternalUser, const bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>& arCallback); // bnet::Session::Refresh(const bnet::InternalUser&, const bnet::Callback<...>&)

// src: PDB 1.10.155 0x14264a9e0
void bnet::UserProcessor::SessionProcessor::OnPump(UserProcessor& arUserProcessor, InternalUser& arInternalUser, std::chrono::time_point<std::chrono::system_clock> aNow)
{
    if (arInternalUser.m_sessionId <= 0)
        return;
    if (m_errorReported)
        return;
    if (m_nextRefreshTime == std::chrono::time_point<std::chrono::system_clock>())
    {
        if (arInternalUser.m_expiryTime < aNow)
        {
            BNetErrorResult errorResult = { 0x2000000000004ULL };
            errorResult.m_message.append(str_Session_was_expired_before_it_could_refr);
            arUserProcessor.m_onInternalError.bnet_OnInternalError_operator_call(errorResult);
            m_errorReported = true;
        }
        else
        {
            m_nextRefreshTime = arInternalUser.m_expiryTime;
        }
    }
    if (m_errorReported)
        return;
    if ((arUserProcessor.m_refreshBits.m_refreshInProgress & 1) != 0)
        return;
    if (aNow < m_nextRefreshTime)
        return;
    arUserProcessor.m_flags |= 1;
    bnet_Session_Refresh(arInternalUser, bnet_MakeCallback_lambda_588386b9(lambda_588386b9a62f46a0d077492bf9f69e10(this, &arUserProcessor, &arInternalUser)));
}
