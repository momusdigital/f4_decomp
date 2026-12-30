// Functions of bnet/InternalUser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1425dfcd0
// src: PC_PDB_2019 0x1425dfcd0
// Target: bnet::InternalUser::Logout(class bnet::User const &)  [bnet_InternalUser_Logout]

namespace bnet_std { struct void_t; }

namespace bnet {

class HttpResponseInfo;
class User;
enum BNetError {};

template <typename T1, typename T2> class Callback {
public:
    virtual ~Callback() {}
    char _pad[0x8];
};

template <typename C, typename F> class CallbackWrapper : public C {
public:
    char _pad[0x440];
};

namespace _impl {
class AsyncOperation;
template <typename A, typename E> class Observable { char _pad[0x20]; };
template <typename O> class Observer {
public:
    ~Observer() { Release(); }
    void Release();
    void* _pad[4];
};
}

class AsyncOperationProxy : public _impl::Observer< _impl::Observable<_impl::AsyncOperation, BNetError> > {
public:
    AsyncOperationProxy() {}
    AsyncOperationProxy(const AsyncOperationProxy& r) : _impl::Observer< _impl::Observable<_impl::AsyncOperation, BNetError> >(r) {}
};

class InternalUser {
public:
    AsyncOperationProxy Logout(const User& user, const Callback<bnet_std::void_t, HttpResponseInfo>& callback);
};

}

struct LogoutFunctor {
    LogoutFunctor() {}
};
bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, LogoutFunctor> bnet_MakeCallback_lambda_bcae189c(LogoutFunctor&& functor);

void __cdecl bnet_InternalUser_Logout(bnet::InternalUser* pthis, const bnet::User& user)
{
    pthis->Logout(user, bnet_MakeCallback_lambda_bcae189c(LogoutFunctor()));
}
