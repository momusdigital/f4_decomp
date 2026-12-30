#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <memory>
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BSStorage.h"

extern void *AllocateDefaultAlignedBytes(size_t);
inline void operator delete[](void *p) { MemoryManager::Instance().Deallocate(p, false); }

class BSSystemFile {
  public:
    enum ErrorCode {};
    static ErrorCode DeleteFileA(const char *);
    unsigned uiFlags;
    void *hFile;
};
class BSSystemFileStorage : public BSStorage {
  public:
    static void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
    BSSystemFileStorage(const char *, unsigned, unsigned);
    bool IsGood() const;
    BSSystemFile TheFile;
    const bool ReadSupported, WriteSupported;
    bool FileIsGood;
};

template <class T, int Limit, class Policy> class BSStringT {
  public:
    T *pString;
    unsigned short sLen, sMaxLen;
    bool Set(const T *, size_t);
};

namespace bnet {
enum BNetError : uint64_t {};
class HttpResponseInfo;
class User;
class FileChunk;
template <class T> class UniquePtr {
  public:
    T *m_ptr;
    void (*m_deleter)(T *);
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};

namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable;
template <class T> class Observer {
  public:
    void *state[3];
    void Release();
};
} // namespace _impl
class AsyncOperationProxy {
  public:
    _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError>> m_observer;
    uint64_t m_operationId;
    ~AsyncOperationProxy() { m_observer.Release(); }
};
} // namespace bnet

struct DownloadCallback;
namespace BSPlatform {
enum BNetResult {};
typedef std::function<void(BNetResult, uint64_t, const char *)> Completion;

class BSAsyncRequestBase {
  public:
    static void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
    virtual ~BSAsyncRequestBase();
    bnet::AsyncOperationProxy asyncProxy;
    int64_t iCreateTime;
    BSFixedString sName;
    unsigned uNameCrc32;
};
class BSDownloadRequest : public BSAsyncRequestBase {
  public:
    BSDownloadRequest(bnet::AsyncOperationProxy &&, Completion &&);
    Completion callback;
    std::unique_ptr<unsigned char[]> upBuffer;
    uint64_t uiBufferSize;
    uint64_t uiDownloadSize;
    std::unique_ptr<BSStorage> upStorageOut;
    BSStringT<char, -1, DynamicMemoryManagementPol> sFileName;
};
class BSBNetLogger {
  public:
    static void SubmitRequestForLogging(uint64_t, const char *);
};
class BSBethesdaPlatform {
    friend class BSModsManager;
    bool AddRequest(uint64_t, BSAsyncRequestBase *);

  public:
    char singletonState[9];
    bool bEnablePlatform, bInitialized, bEditor;
};
class BSBNetAccountManager {
  public:
    BSBethesdaPlatform *pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
    bnet::User *GetUser() const { return upUser.m_ptr; }
    bool IsLoggedIn(bool) const;
};
class BSModsManager {
    BSBethesdaPlatform *pParent;
    BSBNetAccountManager *pAccountManager;
    uint64_t uiUploadBufferSize, uiDownloadBufferSize;
    friend struct ::DownloadCallback;
    void OnDownloadBinaryData(uint64_t, bnet::UniquePtr<bnet::FileChunk> &&, bnet::BNetError,
                              const bnet::HttpResponseInfo &);

  public:
    uint64_t DownloadBinaryDataAsync(const char *, int, int, const char *, uint64_t, Completion);
};
} // namespace BSPlatform
using namespace BSPlatform;
namespace bnet {
struct ResponseText {
    struct FakeVector {
        size_t reserved;
    } m_dynamicBuffer;
    size_t m_length;
    char m_buffer[512];
    ResponseText() : m_length(0) { m_buffer[0] = 0; }
};
class HttpResponseInfo {
  public:
    int m_status, m_code;
    ResponseText m_serverMessage, m_additionalInformation;
    HttpResponseInfo() : m_status(-1), m_code(-1) {}
};
} // namespace bnet
struct RootCallback {
  virtual ~RootCallback() {}
};
struct CallbackBase : RootCallback {
    uint64_t m_operationId;
    bool m_dataSet;
    bnet::UniquePtr<bnet::FileChunk> m_data;
    bnet::BNetError m_error;
    bnet::HttpResponseInfo m_status;
    CallbackBase() : m_operationId(-1), m_dataSet(false), m_data(), m_error() {}
    virtual ~CallbackBase() {}
};
struct DownloadCallback : CallbackBase {
    BSModsManager *m_listener;
    void (BSModsManager::*m_fct)(uint64_t, bnet::UniquePtr<bnet::FileChunk> &&, bnet::BNetError,
                                 const bnet::HttpResponseInfo &);
    DownloadCallback(BSModsManager *self) {
        m_listener = self;
        m_fct = &BSModsManager::OnDownloadBinaryData;
    }
};

extern bnet::AsyncOperationProxy bnet_Ugc_DownloadContent(bnet::User *, const char *, int, int, uint64_t,
                                               unsigned char *, uint64_t, const DownloadCallback &);

// src: PC_PDB_2019 0x14257eb20
uint64_t BSModsManager::DownloadBinaryDataAsync(const char *apContentId, int aiProjectId, int aiBranchId,
                                                const char *apFileName, uint64_t auiFileSize,
                                                Completion aCallback) {
    uint64_t id = uint64_t(-1);
    if (pParent && pParent->bInitialized && pAccountManager && pAccountManager->IsLoggedIn(true) &&
        apContentId && *apContentId && aiProjectId != -1 && aiBranchId != -1 && apFileName && *apFileName &&
        auiFileSize > 0) {
        std::unique_ptr<BSSystemFileStorage> upstorage(new BSSystemFileStorage(apFileName, 2, 2));
        if (upstorage && upstorage->IsGood()) {
            std::unique_ptr<unsigned char[]> upbuffer(new unsigned char[uiDownloadBufferSize]);
            bnet::AsyncOperationProxy asyncProxy =
                bnet_Ugc_DownloadContent(pAccountManager->GetUser(), apContentId, aiProjectId, aiBranchId, auiFileSize,
                              upbuffer.get(), uiDownloadBufferSize, DownloadCallback(this));
            id = asyncProxy.m_operationId;
            if (id != uint64_t(-1)) {
                std::unique_ptr<BSDownloadRequest> updownloadRequest(
                    new BSDownloadRequest(std::move(asyncProxy), std::move(aCallback)));
                updownloadRequest->upBuffer = std::move(upbuffer);
                updownloadRequest->uiBufferSize = uiDownloadBufferSize;
                updownloadRequest->uiDownloadSize = auiFileSize;
                updownloadRequest->upStorageOut = std::move(upstorage);
                updownloadRequest->sFileName.Set(apFileName, 0);
                pParent->AddRequest(id, updownloadRequest.release());
                BSBNetLogger::SubmitRequestForLogging(id, "bnet::Ugc::DownloadContent");
            } else {
                BSSystemFile::DeleteFileA(apFileName);
            }
        }
    }
    return id;
}
