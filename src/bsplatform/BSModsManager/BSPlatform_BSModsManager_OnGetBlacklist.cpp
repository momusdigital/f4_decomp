#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <functional>
#include <vector>

// src: PC_PDB_2019 0x142584660 (declaration and local name)
// src: PDB 1.10.155 (class, member and template names)

template <class TChar, int IMaxLen> class DynamicMemoryManagementPol;

template <class TChar, int IMaxLen, template <class, int> class TPolicy>
class BSStringT;

namespace bnet
{
enum BNetError : unsigned __int64;

class HttpResponseInfo;

namespace _impl
{
template <class T> class StdAllocator : public std::allocator<T>
{
};

namespace _detail
{
template <class TElem, class Alloc>
struct DynamicStringStorage
{
    std::vector<TElem, Alloc> m_dynamicBuffer;
    unsigned __int64 m_length;
};

template <class TElem, size_t N>
struct InlineStringStorage
{
    TElem m_buffer[N];
};

template <class TElem, size_t N, int B1, int B2, class Alloc>
class FixedString : public DynamicStringStorage<TElem, Alloc>, public InlineStringStorage<TElem, N>
{
public:
    typedef InlineStringStorage<TElem, N> InlineStorage;

    const TElem* c_str(const InlineStorage* inlineStorage) const
    {
        return IsUsingDynamicBuffer(inlineStorage) ? this->m_dynamicBuffer.data() : inlineStorage->m_buffer;
    }

private:
    bool IsUsingDynamicBuffer(const InlineStorage* inlineStorage) const
    {
        return GetDynamicCapacity(inlineStorage) != 0;
    }

    size_t GetDynamicCapacity(const InlineStorage* inlineStorage) const
    {
        typedef std::vector<TElem, Alloc> DynamicBuffer;
        DynamicBuffer FixedString::* dynamicBuffer = &FixedString::m_dynamicBuffer;
        DynamicBuffer InlineStorage::* bufferFromInlineStorage =
            static_cast<DynamicBuffer InlineStorage::*>(dynamicBuffer);
        const TElem* dynamicEnd = (inlineStorage->*bufferFromInlineStorage)._Myend;
        return static_cast<size_t>(dynamicEnd - this->m_dynamicBuffer.data());
    }
};
}

template <size_t N, int B1, int B2, class Alloc>
class FixedString : public _detail::FixedString<char, N, B1, B2, Alloc>
{
    typedef typename _detail::FixedString<char, N, B1, B2, Alloc>::InlineStorage InlineStorage;

public:
    const InlineStorage* GetInlineStorage() const
    {
        return reinterpret_cast<const InlineStorage*>(&this->m_buffer);
    }

    // Q14: Keep the inline storage cursor alongside the string iterator.
    static const InlineStorage* NextInlineStorage(const InlineStorage& current)
    {
        const uintptr_t address = reinterpret_cast<uintptr_t>(&current);
        return reinterpret_cast<const InlineStorage*>(address + sizeof(FixedString));
    }

};

template <class T, unsigned __int64 CAPACITY, int B, class Alloc>
class FixedVector : private std::vector<T, Alloc>
{
public:
    const T* begin() const { return this->_Myfirst == this->_Mylast ? m_buffer : this->_Myfirst; }
    const T* end() const { return IsUsingDynamicBuffer() ? this->_Myfirst + m_size : m_buffer + m_size; }

private:
    bool IsUsingDynamicBuffer() const { return this->_Myfirst != this->_Mylast; }

    unsigned __int64 m_size;
    T m_buffer[CAPACITY];
};
}

template <class T>
class UniquePtr
{
public:
    T* get() const { return m_ptr; }
    T* operator->() const { return m_ptr; }

private:
    T* m_ptr;
    void (*m_deleter)(T*);
};
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x14256f840 (string array specialization)
template <>
class BSTArray<BSString, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray();
    template <class U> unsigned int Add(U item);
};

namespace BSPlatform
{
// src: reasoned names for the blacklist entries, response, and completion callback.
typedef bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > BlacklistEntry;
typedef bnet::_impl::FixedVector<BlacklistEntry, 16, 1, bnet::_impl::StdAllocator<BlacklistEntry> > BlacklistEntries;
typedef bnet::UniquePtr<const BlacklistEntries> BlacklistResponse;
typedef BSTArray<BSString, BSTArrayHeapAllocator> Blacklist;


enum BNetResult
{
    BNET_RESULT_SUCCESS = 0
};

class BSAsyncRequestBase;

class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 aOperationId);

private:
    friend class BSModsManager;

    BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(
        unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

typedef std::function<void(BNetResult, unsigned __int64, const Blacklist&)> BlacklistCallback;

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

private:
    // src: reasoned layout from the operation proxy constructor and SetName.
    unsigned __int64 operationProxy;
    char requestName[48];
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    T m_callback;
};

class BSBNetAccountManager;

class BSModsManager
{
private:
    void OnGetBlacklist(unsigned __int64 aOperationId,
        BlacklistResponse&& aspResult,
        bnet::BNetError aeErrorCode, bnet::HttpResponseInfo const& arHttpResponseInfo);
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
    BSTArray<BSString, BSTArrayHeapAllocator> CachedCategories;
};
}

// src: PC_PDB_2019 0x142584660
void BSPlatform::BSModsManager::OnGetBlacklist(unsigned __int64 aOperationId,
    BlacklistResponse&& aspResult,
    bnet::BNetError aeErrorCode, bnet::HttpResponseInfo const& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* request = pParent->GetRequest(aOperationId);
    if (request)
    {
        BSAsyncRequest<BlacklistCallback>* asyncRequest =
            dynamic_cast<BSAsyncRequest<BlacklistCallback>*>(request);
        if (asyncRequest)
        {
            BNetResult result = GetBNetResult(aeErrorCode);
            Blacklist blacklist;
            if (aspResult.get() != nullptr && result == BNET_RESULT_SUCCESS)
            {
                const BlacklistEntry* entry = aspResult->begin();
                const auto* inlineStorage = entry->GetInlineStorage();
                while (entry != aspResult->end())
                {
                    const char* name = entry->c_str(inlineStorage);
                    if (name != nullptr && *name != '\0')
                    {
                        blacklist.Add(entry->c_str(inlineStorage));
                    }
                    ++entry;
                    inlineStorage = BlacklistEntry::NextInlineStorage(*inlineStorage);
                }
            }
            if (asyncRequest->m_callback)
            {
                asyncRequest->m_callback(result, aOperationId, blacklist);
            }
        }
        pParent->DeleteRequest(aOperationId);
    }
}
