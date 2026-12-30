// src: PC_PDB_2019 0x14257e6e0
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <chrono>
#include <new>
#include <memory>
#include "types/BSStorage.h"

inline void operator delete[](void* apMemory) {
  MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

class UgcChunkUploadResult;

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_bnet_AsyncOperationProxy_ctor
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_bnet_AsyncOperationProxy_ctor(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_bnet_AsyncOperationProxy_ctor bnet_Ugc_UploadContentByChunks(void* apAccount, const char* apContentId, const char* apFileName,
                                       uint64_t auiChunkCount, uint8_t* apBuffer, uint64_t auiChunkSize,
                                       uint64_t auiSize, bnet::BaseCallback& aCallback);


namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_bnet_AsyncOperationProxy_ctor operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSModsManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  void* pUnk00;    // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10
};

typedef std::function<void(BNetResult, uint64_t)> UploadCallback;

class BSPlatform_BSUploadRequest_ctor_bnet_ : public BSAsyncRequestBase {
public:
  BSPlatform_BSUploadRequest_ctor_bnet_(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOperation, UploadCallback& aCallback);

  static void* operator new(size_t aSize) { return ::operator new(aSize); }

  char pad40[0x20];                       // 0x40
  std::unique_ptr<BSStorage> upSource;    // 0x60
  uint64_t uiSize;                        // 0x68
  std::unique_ptr<uint8_t[]> upBuffer;    // 0x70
  uint64_t uiChunkSize;                   // 0x78
  uint64_t uiChunkCount;                  // 0x80
  char pad88[0x10];                       // 0x88
};

class BSModsManager {
public:
  typedef bnet::UniquePtr<bnet::UgcChunkUploadResult> ResultPtr;

  uint64_t UploadBinaryDataAsync(const char* apContentId, std::unique_ptr<BSStorage> aupSource,
                                 UploadCallback aCallback);

  BSBethesdaPlatform* pPlatform;         // 0x00
  BSBNetAccountManager* pAccountManager; // 0x08
  uint64_t uiChunkSize;                  // 0x10

private:
  void OnUploadBinaryData(uint64_t auiId, ResultPtr&& aResult, bnet::BNetError aeError,
                          const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSModsManager::UploadBinaryDataAsync(const char* apContentId, std::unique_ptr<BSStorage> aupSource,
                                              UploadCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (pPlatform && pPlatform->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true) && apContentId &&
      *apContentId && aupSource.get() && aupSource->GetSize()) {
    uint64_t uiSize = aupSource->GetSize();
    uint64_t uiChunk = uiChunkSize;
    uint64_t uiChunkCount = (uiChunk - 1 + uiSize) / uiChunk;
    if (uiChunkCount == 1)
      uiChunk = uiSize;

    std::unique_ptr<uint8_t[]> upbuffer(new uint8_t[uiChunk]);
    aupSource->Read(uiChunk, upbuffer.get());

    AsyncProxy_bnet_AsyncOperationProxy_ctor asyncProxy = bnet_Ugc_UploadContentByChunks(
        pAccountManager->GetAccount(), apContentId, "Mod.ckm", uiChunkCount, upbuffer.get(), uiChunk, uiSize,
        bnet::CallbackBind<bnet::Callback<ResultPtr, bnet::HttpResponseInfo>, BSModsManager>(
            this, &BSModsManager::OnUploadBinaryData));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      std::unique_ptr<BSPlatform_BSUploadRequest_ctor_bnet_> upuploadRequest(
          new BSPlatform_BSUploadRequest_ctor_bnet_(asyncProxy, aCallback));
      upuploadRequest->upSource = std::move(aupSource);
      upuploadRequest->uiSize = uiSize;
      upuploadRequest->upBuffer = std::move(upbuffer);
      upuploadRequest->uiChunkSize = uiChunk;
      upuploadRequest->uiChunkCount = uiChunkCount;
      pPlatform->AddRequest(uiRequest, upuploadRequest.release());
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Ugc::UploadContentByChunks");
    }
  }
  return uiRequest;
}

}
