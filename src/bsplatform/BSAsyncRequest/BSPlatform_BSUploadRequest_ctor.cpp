#include "f4_common.h"

extern const unsigned char BSPlatform_BSAsyncRequestBase_vftable[];
extern const unsigned char BSPlatform_BSAsyncRequest_vftable[];
extern const unsigned char BSPlatform_BSUploadRequest_vftable[];

extern "C" void bnet_AsyncOperationProxy_ctor(void* aDest, void* aSrc);
extern "C" __declspec(dllimport) __int64 _Xtime_get_ticks(void);

namespace BSPlatform {
enum BNetResult { eNone };
}

struct AsyncRequest;

namespace std {
struct _Nil {};
template <class R, class A1, class A2, class N1, class N2, class N3, class N4, class N5, class N6, class N7, class N8, class N9, class N10>
class _Func_class {
    friend struct ::AsyncRequest;
public:
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& rhs);
private:
    unsigned char storage[0x20];
};
}

typedef std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64,
    std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil,
    std::_Nil, std::_Nil, std::_Nil, std::_Nil> FuncBase;

struct CallbackFunc : FuncBase {
    CallbackFunc(CallbackFunc&& rhs) { this->_Resetm(static_cast<CallbackFunc&&>(rhs)); }
    ~CallbackFunc() {}
};

struct BSFixedString {
    unsigned char bytes[8];
    BSFixedString();
    ~BSFixedString();
};

struct AsyncProxyStorage {
    unsigned char bytes[0x20];
    __forceinline AsyncProxyStorage(AsyncProxyStorage&& src) { bnet_AsyncOperationProxy_ctor(this, &src); }
    ~AsyncProxyStorage();
};

struct AsyncRequestBase {
    const void* vftable;
    AsyncProxyStorage asyncProxy;
    __int64 iCreateTime;
    BSFixedString sName;
    unsigned int uNameCrc32;
    unsigned char reserved[4];

    __forceinline AsyncRequestBase(AsyncProxyStorage&& proxy)
        : vftable(BSPlatform_BSAsyncRequestBase_vftable), asyncProxy(static_cast<AsyncProxyStorage&&>(proxy)),
          iCreateTime(0), sName(), uNameCrc32(0)
    {
        iCreateTime = _Xtime_get_ticks() / 10000;
    }
};

struct AsyncRequest : AsyncRequestBase {
    CallbackFunc callback;

    CallbackFunc& SetTable(CallbackFunc& cb) { vftable = BSPlatform_BSAsyncRequest_vftable; return cb; }

    __forceinline AsyncRequest(AsyncProxyStorage&& proxy, CallbackFunc&& cb)
        : AsyncRequestBase(static_cast<AsyncProxyStorage&&>(proxy)),
          callback(static_cast<CallbackFunc&&>(SetTable(cb)))
    {
    }
};

struct UploadRequest : AsyncRequest {
    void* upSource;
    unsigned __int64 uiUploadDataSize;
    void* upChunkBuffer;
    unsigned __int64 uiCurrentChunkSize;
    unsigned __int64 uiTotalChunks;
    unsigned __int64 uiTotalBytesUploaded;
    unsigned __int64 uiTotalChunksUploaded;

    UploadRequest(AsyncProxyStorage&& proxy, CallbackFunc&& cb);
};

// src: PC_PDB_2019 0x1425e5e70
UploadRequest::UploadRequest(AsyncProxyStorage&& aAsyncProxy, CallbackFunc&& aCallback)
    : AsyncRequest(static_cast<AsyncProxyStorage&&>(aAsyncProxy), static_cast<CallbackFunc&&>(aCallback))
{
    vftable = BSPlatform_BSUploadRequest_vftable;
    upSource = nullptr;
    uiUploadDataSize = 0;
    upChunkBuffer = nullptr;
    uiCurrentChunkSize = 0;
    uiTotalChunks = 0;
    uiTotalBytesUploaded = 0;
    uiTotalChunksUploaded = 0;
}
