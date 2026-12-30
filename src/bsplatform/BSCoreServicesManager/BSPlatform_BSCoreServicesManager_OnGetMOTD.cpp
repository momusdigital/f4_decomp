#include "f4_common.h"
#include <functional>

// src: PC_PDB_2019 0x1425da870

namespace bnet {
enum class BNetError : unsigned __int64 { BNET_ERROR_OK = 0 };
namespace _impl {
template <class T> class StdAllocator { public: int dummy; };
class FixedString {
public:
    char* m_begin;
    char* m_capacity;
    char* m_end;
    char pad[8];
    char m_inline[0x100];
    char* Get() const { return m_end == m_begin ? (char*)m_inline : m_begin; }
};
}
namespace CMS {
class Message {
public:
    char pad[0x70];
    _impl::FixedString m_serverMessage;
    _impl::FixedString m_additionalInformation;
};
}
class HttpResponseInfo {
public:
    int m_status;
    int m_code;
    char m_serverMessage[0x210];
    char m_additionalInformation[0x210];
};
template <class T> class UniquePtr {
public:
    T* m_ptr;
    std::function<void (T*)> m_deleter;
};
}

namespace BSPlatform {
enum class BNetResult : int { BNET_RESULT_OK = 0 };
class BSCoreServicesManager;
class BSBethesdaPlatform {};
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    char pad[0x38];
};
template <class T> class BSAsyncRequest : public BSAsyncRequestBase {
public:
    T m_callback;
};
class BSBNetLogger {
public:
    static void SubmitResponseForLogging(unsigned __int64, bnet::BNetError, bnet::HttpResponseInfo const&);
};
BNetResult GetBNetResult(bnet::BNetError);
}

class BSStringT {
public:
    bool Set(char const*, size_t);
    char* m_data;
    size_t m_len;
    size_t m_capacity;
};

namespace bnet {
namespace _impl {
template <class T, unsigned int N, unsigned int M, class A> class FixedVector {
public:
    T* m_begin;
    T* m_end;
    T* m_capacity;
    unsigned __int64 m_count;
    T m_inline[N];
    unsigned int Size() const { return (unsigned int)m_count; }
    T* Data() const { return m_begin == m_end ? (T*)m_inline : m_begin; }
};
}
}

extern "C" bool BSStringT_char_1_DynamicMemoryManagementPol_Set(char*, char const*, size_t);
extern "C" char str_empty[];
extern "C" BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void*, unsigned __int64);
extern "C" bool BSPlatform_BSBethesdaPlatform_DeleteRequest(void*, unsigned __int64);

namespace BSPlatform {

class BSCoreServicesManager {
public:
    BSCoreServicesManager* pParent;
    int iMotdProductId;
    BSStringT sCachedMotdMessage;

private:
    void OnGetMOTD(unsigned __int64 aOperationId,
        bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > >&& aupResult,
        bnet::BNetError aeErrorCode, bnet::HttpResponseInfo const& arHttpResponseInfo);
};

void BSCoreServicesManager::OnGetMOTD(unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > >&& aupResult,
    bnet::BNetError aeErrorCode, bnet::HttpResponseInfo const& arHttpResponseInfo)
{
    ::BSPlatform::BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(pParent, aOperationId);
    if (!base) return;
    BSAsyncRequest<std::function<void (BNetResult, unsigned __int64, char const*)> >* request = dynamic_cast<BSAsyncRequest<std::function<void (BNetResult, unsigned __int64, char const*)> >*>(base);
    if (request) {
        BNetResult result = GetBNetResult(aeErrorCode);
        bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> >* vec = aupResult.m_ptr;
        if (vec && result == BNetResult::BNET_RESULT_OK && vec->m_count > 0) {
            char* text = vec->Data()->m_serverMessage.Get();
            BSStringT_char_1_DynamicMemoryManagementPol_Set((char*)&sCachedMotdMessage, text, 0);
        }
        if (request->m_callback) {
            request->m_callback(result, aOperationId, sCachedMotdMessage.m_data ? sCachedMotdMessage.m_data : str_empty);
        }
    }
    BSPlatform_BSBethesdaPlatform_DeleteRequest(pParent, aOperationId);
}

}
