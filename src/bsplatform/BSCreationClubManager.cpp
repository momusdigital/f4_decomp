// Functions of bsplatform/BSCreationClubManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include <chrono>
#include <stdarg.h>
#include <stdlib.h>
#include <type_traits>
#include "BSTArray.h"
#include <functional>
#include <utility>
#include <new>
#include <vector>
#include "BSTArray_inst.h"
#include <xutility>
#include <atomic>
#include <cstring>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <xmemory>
#include <cstdint>
#include "shared/CallbackBase.h"
#include "shared/CallbackCapture.h"
#include "shared/CallbackImpl.h"
#include "shared/CallbackMove.h"
#include "shared/CallbackOwner.h"
#include "shared/CallbackSlot.h"
#include "shared/CallbackStub.h"
#include "shared/CopyableBlock.h"
#include "shared/CountedList.h"
#include "shared/DeleterPtrStub.h"
#include "shared/MovePair.h"
#include "shared/RefStub.h"
#include "shared/SortedRange.h"
#include "shared/bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "enums/BSPlatform.h"

// @f4 0x1425c3fb0  bsplatform/BSCreationClubManager.cpp:69
namespace ns_BSPlatform_BSCreationClubManager_dtor {
struct BSCreationClubManager;

struct BSCreationClubManager
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* BSTArray_dtor_CreationClubMenu(void*);

void BSPlatform_BSCreationClubManager_dtor(BSCreationClubManager* apArg1)
{
    BSTArray_dtor_CreationClubMenu(&apArg1->m10);
}
}   // namespace ns_BSPlatform_BSCreationClubManager_dtor

// @f4 0x1425c3fc0  bsplatform/BSCreationClubManager.cpp:77
// Does nothing (an empty override or callback).
void BSPlatform_BSCreationClubManager_Initialize()
{
}

// @f4 0x1425c3fd0  bsplatform/BSCreationClubManager.cpp:85
void BSPlatform_BSCreationClubManager_Shutdown()
{
}

// @f4 0x1425c3fe0  bsplatform/BSCreationClubManager.cpp:93
// Does nothing (an empty override or callback).
void BSPlatform_BSCreationClubManager_Update()
{
}

// @f4 0x1425c3ff0  bsplatform/BSCreationClubManager.cpp:102
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool BSPlatform_BSCreationClubManager_IsPlatformInitialized(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}

// @f4 0x1425c8490  bsplatform/BSCreationClubManager.cpp:2033
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCreationClubManager_GetAuthoredCreationsListAsync {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
struct Setting { void* vtbl; int32_t iValue; };
extern Setting uiDefaultNumSearchResults;
extern Setting uiEditorNumSearchResults;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSTArray_BSCreation[];
extern const char str_bnet_Ugc_ListAuthoredContent[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern int32_t BSPlatform_GetBDKSortOrder(int32_t order);
extern int32_t BSPlatform_GetBDKSortType(int32_t order);
extern int32_t bnet_GetCurrentPlatform();
extern const char* bnet_PlatformEnumToString(int32_t platform);
extern void bnet_impl_detail_FixedString_Append_char_10(void* fixedStr, const char* s);
extern const char* BSPlatform_GetProductName();
extern void bnet_impl_detail_FixedString_Append_char_128(void* fixedStr, const char* s);
extern void BSPlatform_BSCreationClubManager_OnGetAuthoredCreationsList();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);


template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;
    ~BSStringT();
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};


namespace bnet {

struct BNetVec {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec() {
        if (pBegin) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
    __forceinline void Clear() {
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        pEnd = pBegin;
    }
};

template <int N>
struct FixedStringBuf {
    BNetVec vec;
    size_t len;
    char buf[N];

    __forceinline FixedStringBuf() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }

    __forceinline void Clear() {
        len = 0;
        buf[0] = '\0';
        vec.Clear();
    }
};

namespace detail {
template <class T> class Optional;
template <> class Optional<bool> {
public:
    bool m_value;
    bool m_bSet;
    __forceinline Optional& operator=(const bool& v) {
        if (m_bSet) {
            GetRefData() = v;
        } else {
            m_value = v;
            m_bSet = true;
        }
        return *this;
    }
private:
    bool& GetRefData();
};
}

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf<10> platformStr;
    FixedStringBuf<128> productStr;
    detail::Optional<bool> bFilterFlag;

    UgcFilterInfo();
protected:
    ~UgcFilterInfo();
};

} // namespace _detail

struct UgcPagedFilter : public _detail::UgcFilterInfo {
    int32_t iSortType;
    int32_t iSortOrder;
    int32_t iPage;
    int32_t iCount;

    __forceinline UgcPagedFilter(int32_t aSortType, int32_t aSortOrder, int32_t aPage, int32_t aCount)
        : _detail::UgcFilterInfo(), iSortType(aSortType), iSortOrder(aSortOrder), iPage(aPage), iCount(aCount) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSCreation;

struct BSSearchParams {
    int32_t iPage;
    int32_t iCount;
    int32_t eSearchOrder;
    uint32_t pad0c;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchText;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchAuthor;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;

    BSSearchParams()
        : iPage(1), iCount(500), eSearchOrder(0), sSearchText(), sSearchAuthor(), Categories() {}
    ~BSSearchParams();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSTArray_BSCreation; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t bEditor;
};

struct AccountMgr {
    uint8_t pad00[0x10];
    void* pSession;
    void* GetSession() const { return pSession; }
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_ListAuthoredContent_UgcBrowseSelfInfo(
    void* pSession,
    const bnet::UgcPagedFilter& arFilter,
    const BSPlatform::BaseCallback& arCallback);

namespace BSPlatform {

struct BSCreationClubManager {
    Platform* pParent;
    AccountMgr* pAccountManager;
    uint64_t GetAuthoredCreationsListAsync(LocalFn aCallback);
};

// Submits the GetAuthoredCreationsListAsync request and registers its completion callback.
uint64_t BSCreationClubManager::GetAuthoredCreationsListAsync(LocalFn aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pParent && pParent->bInitialized && pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountManager, true)) {
        BSSearchParams searchParams;
        int32_t iMax = (pParent->bEditor ? uiEditorNumSearchResults : uiDefaultNumSearchResults).iValue;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter browseInfo(
            BSPlatform_GetBDKSortType(order),
            BSPlatform_GetBDKSortOrder(order),
            page,
            searchParams.iCount);

        const char* pProduct = BSPlatform_GetProductName();
        browseInfo.productStr.Clear();
        bnet_impl_detail_FixedString_Append_char_128(&browseInfo.productStr, pProduct);
        browseInfo.bFilterFlag = true;

        if (!pParent->bEditor) {
            const char* pParentStr = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
            browseInfo.platformStr.Clear();
            bnet_impl_detail_FixedString_Append_char_10(&browseInfo.platformStr, pParentStr);
        }

        AsyncOp asyncProxy = bnet_Ugc_ListAuthoredContent_UgcBrowseSelfInfo(
            pAccountManager->GetSession(),
            browseInfo,
            CallbackBind(this, (void(*)())BSPlatform_BSCreationClubManager_OnGetAuthoredCreationsList));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pParent, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_ListAuthoredContent);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreationClubManager_GetAuthoredCreationsListAsync
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c8d20  bsplatform/BSCreationClubManager.cpp:903
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSCreationClubManager_OnGetPurchasedCreationsList {
// src: PC_PDB_2019 0x1425c8d20
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fb];
  } storage;
  bool flag;
  bool pad1;
  uint16_t pad2;
  uint32_t pad3;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace bnet {
class UgcPagedContentListResult {
public:
  UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > > items;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  uint32_t Add(T&& arValue);

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetPurchasedCreationsList(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetPurchasedCreationsList(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get() && aupResult.get()->items.get()) {
        for (bnet::UgcContent* it = aupResult.get()->items.get()->begin(); it != aupResult.get()->items.get()->end(); ++it)
        {
          if (!it->flag)
            creationsList.Add(BSCreation(*it));
        }
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnGetPurchasedCreationsList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c8f10  bsplatform/BSCreationClubManager.cpp:1012
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSCreationClubManager_OnGetFeaturedCreationsList {
// src: PC_PDB_2019 0x1425c8f10
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetFeaturedCreationsList(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetFeaturedCreationsList(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get()) {
        for (bnet::UgcContent* it = aupResult.get()->begin(); it != aupResult.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnGetFeaturedCreationsList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c9160  bsplatform/BSCreationClubManager.cpp:1142
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSCreationClubManager_OnSearchCreations {
// src: PC_PDB_2019 0x1425c9160
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace bnet {
class UgcPagedContentListResult {
public:
  UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > > items;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnSearchCreations(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnSearchCreations(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get() && aupResult.get()->items.get()) {
        for (bnet::UgcContent* it = aupResult.get()->items.get()->begin(); it != aupResult.get()->items.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnSearchCreations
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c93c0  bsplatform/BSCreationClubManager.cpp:1256
namespace ns_BSPlatform_BSCreationClubManager_OnGetCategoriesList {
namespace bnet {


enum BNetError : __int64
{
    SystemInactive = 0x1LL,
    InvalidArgument = 0x2LL,
    Internal = 0x3LL,
    InternalJsonParserError = 0x4LL,
    InProgress = 0x6LL,
    IntegerOverflow = 0x7LL,
    CannotUseWithBeamAuth = 0x8LL,
    ResponseStatusParseError = 0x9LL,
    ResponseHeaderParseError = 0xALL
};

class HttpResponseInfo;

template <class T>
class UniquePtr
{
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

class UgcCategory
{
public:
    std::vector<char> vec;
    unsigned __int64 len;
    char inlineBuf[0x40];

    char const* c_str() const
    {
        return vec.capacity() ? vec.data() : inlineBuf;
    }
};

class UgcListCategoriesResult
{
public:
    std::vector<UgcCategory> vec;
    unsigned int count;
    unsigned int pad1c;
    UgcCategory inlineBuf[1];

    UgcCategory const* Begin() const
    {
        return vec.empty() ? inlineBuf : vec.data();
    }
};

}


template <class T, int N, class Policy>
class BSStringT;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data() { return (T*)this->QBuffer(); }
    template <class U>
    unsigned int Add(U val);
};

namespace BSPlatform {


enum BNetResult : __int32
{
    BNET_SUCCESS = 0x0,
    BNET_IN_PROGRESS = 0x1,
    BNET_INVALID_REQUEST_ID = 0x2,
    BNET_INVALID_ARGUMENT = 0x3,
    BNET_UNKNOWN_ERROR = 0x4,
    BNET_NOT_ENABLED = 0x5
};

typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CategoryArray;


typedef std::function<void(BNetResult, unsigned __int64, CategoryArray const&)> BNetStringListCallback;


class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();
    unsigned char m_pad[0x38];
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();
    T callback;
};

class BSBethesdaPlatform;

class BSBNetAccountManager;

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    CategoryArray CachedCategories;

private:
    void OnGetCategoriesList(unsigned __int64 aOperationId,
        bnet::UniquePtr<bnet::UgcListCategoriesResult>&& aupResult,
        bnet::BNetError aeErrorCode, bnet::HttpResponseInfo const& arHttpResponseInfo);
};

}

extern unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];

void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
    bnet::HttpResponseInfo const& arHttpResponseInfo);
BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(BSPlatform::BSBethesdaPlatform* pPlatform, unsigned __int64 aOperationId);
void* RTDynamicCast(void* pObject, int vfDelta, void* pSrcType, void* pTargetType, int isReference);
BSPlatform::BNetResult BSPlatform_GetBNetResult(bnet::BNetError aeErrorCode);
void BSTArray_Clear_CreationClubMenu(BSPlatform::CategoryArray* pArray, bool abDeallocate);
unsigned int BSTArray_SetAllocSize_BSStringT(BSPlatform::CategoryArray* pArray, unsigned int aSize);
bnet::UgcCategory* bnet_impl_FixedVector_cend_64_40(const bnet::UgcListCategoriesResult* resp);
void BSTArray_Add_BSUserContent(BSPlatform::CategoryArray* pArray, char const* apString);
int ArrayPartitionRecursive_lambda_4aaef91c(BSPlatform::CategoryArray* pArray, void* pLess, unsigned int aFirst, unsigned int aLast);
void ArrayQuickSortRecursive_lambda_4aaef91c(BSPlatform::CategoryArray* pArray, void* pLess, unsigned int aFirst, unsigned int aLast);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(BSPlatform::BSBethesdaPlatform* pPlatform, unsigned __int64 aOperationId);

struct CategoryLess
{
};

static inline void SortCachedCategories(BSPlatform::CategoryArray& arr, CategoryLess const& less)
{
    if (arr.size > 1)
    {
        unsigned int high = arr.size - 1;
        if (high != 0)
        {
            unsigned int pivot = ArrayPartitionRecursive_lambda_4aaef91c(&arr, (void*)&less, 0, high);
            if (pivot > 0)
                ArrayQuickSortRecursive_lambda_4aaef91c(&arr, (void*)&less, 0, pivot - 1);
            if (pivot < arr.size - 1)
                ArrayQuickSortRecursive_lambda_4aaef91c(&arr, (void*)&less, pivot + 1, high);
        }
    }
}

// src: PC_PDB_2019 0x1425c93c0
void BSPlatform::BSCreationClubManager::OnGetCategoriesList(unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::UgcListCategoriesResult>&& aupResult, bnet::BNetError aeErrorCode,
    bnet::HttpResponseInfo const& arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase* pRequest = BSPlatform_BSBethesdaPlatform_GetRequest(this->pParent, aOperationId);
    if (pRequest == nullptr)
        return;

    BSAsyncRequest<BNetStringListCallback>* pTyped =
        dynamic_cast<BSAsyncRequest<BNetStringListCallback>*>(pRequest);
    if (pTyped != nullptr)
    {
        BNetResult eResult = BSPlatform_GetBNetResult(aeErrorCode);
        if (eResult == BNET_SUCCESS)
        {
            bnet::UgcListCategoriesResult* pResult = aupResult.m_ptr;
            if (pResult != nullptr)
            {
                BSTArray_Clear_CreationClubMenu(&this->CachedCategories, true);
                BSTArray_SetAllocSize_BSStringT(&this->CachedCategories, (unsigned int)pResult->count);

                for (bnet::UgcCategory const* pCategory = pResult->Begin();
                     pCategory != bnet_impl_FixedVector_cend_64_40(pResult); ++pCategory)
                {
                    this->CachedCategories.Add<char const*>(pCategory->c_str());
                }

                SortCachedCategories(this->CachedCategories, CategoryLess());
            }
        }
        if (pTyped->callback)
            pTyped->callback(eResult, aOperationId, this->CachedCategories);
    }
    BSPlatform_BSBethesdaPlatform_DeleteRequest(this->pParent, aOperationId);
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnGetCategoriesList

// @f4 0x1425c9580  bsplatform/BSCreationClubManager.cpp:1421
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSCreationClubManager_OnGetCreationsListFromVccsEntitlements {
// src: PC_PDB_2019 0x1425c9580
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetCreationsListFromVccsEntitlements(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetCreationsListFromVccsEntitlements(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get()) {
        for (bnet::UgcContent* it = aupResult.get()->begin(); it != aupResult.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnGetCreationsListFromVccsEntitlements
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c97d0  bsplatform/BSCreationClubManager.cpp:1531
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSCreationClubManager_OnGetVccsCatalogItemEntitlementList {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

typedef BSTArray<unsigned, BSTArrayHeapAllocator> ItemIds;
class EntitlementIds : public ItemIds {
public:
  ~EntitlementIds() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void Add(const unsigned &item) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(unsigned));
    new (static_cast<unsigned *>(data) + index) unsigned(item);
  }
};
namespace bnet {
enum BNetError : __int64 {};
class HttpResponseInfo;
template <class T> class UniquePtr {
public:
  T *pObject;
};
namespace VCCS {
namespace Catalog {
struct EntitlementId {
  const char *pBegin;
  const char *pEnd;
  const char *pCapacity;
  size_t length;
  char local[0x248];
  const char *c_str() const { return size_t(pCapacity) - size_t(pBegin) ? pBegin : local; }
};
struct Entitlement {
  char recordHeader[8];
  EntitlementId identifier;
  unsigned type;
  char metadata[0x24];
};
template <class T> struct FixedVector {
  const T *pBegin;
  const T *pInline;
  size_t capacity;
  size_t size;
  T local[1];
  const T *begin() const { return pBegin != pInline ? pBegin : local; }
  const T *end() const { return size + begin(); }
};
class Item {
public:
  char catalogData[0x3bf0];
  FixedVector<Entitlement> entitlements;
};
}
}
}
namespace BSPlatform {
enum BNetResult { BNET_RESULT_OK = 0 };

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();

  char pad08[0x38];
};

template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
};

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                       const bnet::HttpResponseInfo &arHttpResponseInfo);
};

class BSBethesdaPlatform {
public:
  bool DeleteRequest(unsigned __int64 auiRequestId);

private:
  friend class BSCreationClubManager;
  BSAsyncRequestBase *GetRequest(unsigned __int64 auiRequestId) const;
};

class BSCreationClubManager {
private:
  typedef std::function<void(BNetResult, uint64_t, const ItemIds &)> EntitlementCallback;
  void OnGetVccsCatalogItemEntitlementList(uint64_t, bnet::UniquePtr<bnet::VCCS::Catalog::Item> &&,
                                           bnet::BNetError, const bnet::HttpResponseInfo &);
  BSBethesdaPlatform *pParent;
};
}

void BSPlatform::BSCreationClubManager::OnGetVccsCatalogItemEntitlementList(
    uint64_t aOperationId, bnet::UniquePtr<bnet::VCCS::Catalog::Item> &&aupResult,
    bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo &arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
  if (BSAsyncRequestBase *base = pParent->GetRequest(aOperationId)) {
    if (BSAsyncRequest<EntitlementCallback> *request =
            dynamic_cast<BSAsyncRequest<EntitlementCallback> *>(base)) {
      BNetResult result = GetBNetResult(aeErrorCode);
      EntitlementIds entitlementIdList;
      if (result == BNET_RESULT_OK && aupResult.pObject) {
        const bnet::VCCS::Catalog::Item &item = *aupResult.pObject;
        const size_t count = item.entitlements.size;
        const bnet::VCCS::Catalog::Entitlement *begin = item.entitlements.begin();
        for (const bnet::VCCS::Catalog::Entitlement *it = begin; it != begin + count; ++it) {
          if (!it->type) {
            unsigned id = atoi(it->identifier.c_str());
            if (id)
              entitlementIdList.Add(id);
          }
        }
      }
      if (request->callback)
        request->callback(result, aOperationId, entitlementIdList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnGetVccsCatalogItemEntitlementList
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425c99f0  bsplatform/BSCreationClubManager.cpp:1755
namespace ns_BSPlatform_BSCreationClubManager_OnCreateCreation {
// Target is a completion callback for BSPlatform async requests; the name is a
// placeholder.  Types and RTTI come from the executable's own RTTI records.
extern "C" {
void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(void* a, void* b, void* c);
void* BSPlatform_BSBethesdaPlatform_GetRequest(void* a, void* b);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* a, void* b);
int BSPlatform_GetBNetResult(void* a);
void std_Func_class_operator_call_BSModsManager(void* out, void* zero, void* owner, void* data);
extern const char str_empty[];
}

namespace BSPlatform {

enum class BNetResult : int {
    Success = 0,
    Failure = 1
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
};

typedef std::function<void(BNetResult, uint64_t, const char*)> CompletionCallback;

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    char reserved[0x40 - sizeof(void*)];
    T callback;
};

} // namespace BSPlatform

struct BSCreationClubManager {
    void* request;
};

struct StringRange {
    char reserved0[8];
    char* end;
    char reserved10[8];
    void* inlineEnd;
    char reserved20[8];
    char inlineData[0x10];
};

void BSPlatform_BSCreationClubManager_OnCreateCreation(BSCreationClubManager* holder, uint64_t aOperationId, StringRange** aupResult,
                   void* aeErrorCode, void* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(reinterpret_cast<void*>(aOperationId), aeErrorCode, arHttpResponseInfo);

    BSPlatform::BSAsyncRequestBase* base = static_cast<BSPlatform::BSAsyncRequestBase*>(
        BSPlatform_BSBethesdaPlatform_GetRequest(holder->request, reinterpret_cast<void*>(aOperationId)));
    if (!base)
        return;

    BSPlatform::BSAsyncRequest<BSPlatform::CompletionCallback>* request =
        dynamic_cast<BSPlatform::BSAsyncRequest<BSPlatform::CompletionCallback>*>(base);
    if (!request)
        goto done;

    BSPlatform::BNetResult result = static_cast<BSPlatform::BNetResult>(BSPlatform_GetBNetResult(aeErrorCode));
    if (!request->callback)
        goto done;

    if (result == BSPlatform::BNetResult::Success) {
        StringRange* strings = *aupResult;
        if (strings) {
            char* text = strings->end;
            if (strings->inlineEnd == text)
                text = strings->inlineData;
            std_Func_class_operator_call_BSModsManager(&request->callback, 0, reinterpret_cast<void*>(aOperationId), text);
            goto done;
        }
    }

    request->callback(result, aOperationId, str_empty);

done:
    BSPlatform_BSBethesdaPlatform_DeleteRequest(holder->request, reinterpret_cast<void*>(aOperationId));
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnCreateCreation

// @f4 0x1425c9b00  bsplatform/BSCreationClubManager.cpp:1866
namespace ns_BSPlatform_BSCreationClubManager_OnUpdateCreation {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequestBase();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct LocalBSAsyncRequest : LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequest();
    Callback callback;
};

typedef LocalBSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned long long id, void* response, void* extra);
extern "C" LocalBSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct BSCreationClubManager
{
    void* manager;
    void OnUpdateCreation(unsigned long long a_id, void* a_unused, void* a_response, void* a_extra);
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSCreationClubManager::OnUpdateCreation(unsigned long long aOperationId, void* aVoid,
                 void* aeErrorCode, void* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    LocalBSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(manager, aOperationId);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(aeErrorCode);
            if (request->callback) {
                request->callback(result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(manager, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnUpdateCreation

// @f4 0x1425c9bd0  bsplatform/BSCreationClubManager.cpp:1961
namespace ns_BSPlatform_BSCreationClubManager_OnDeleteCreation {
namespace BSPlatform {
    enum BNetResult { Success = 0 };

    class BSAsyncRequestBase {
    public:
        virtual ~BSAsyncRequestBase();

    private:
        unsigned char requestState[0x38];
    };

    template<class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase {
    public:
        Callback callback;
    };
}

typedef uint64_t RequestId;
typedef BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, RequestId)> > CompletionRequest;

struct RequestRegistry;
struct ResultPayload;
struct RequestEvent;
struct RequestStatus;

struct RequestManager {
    RequestRegistry* registry;
};

void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(RequestId request, const ResultPayload* payload, const RequestStatus* status);
BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(RequestRegistry* registry, RequestId request);
BSPlatform::BNetResult BSPlatform_GetBNetResult(const ResultPayload* payload);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(RequestRegistry* registry, RequestId request);

void BSPlatform_BSCreationClubManager_OnDeleteCreation(RequestManager* manager, RequestId aOperationId, const RequestEvent*,
    const ResultPayload* aeErrorCode, const RequestStatus* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSPlatform::BSAsyncRequestBase* pendingRequest = BSPlatform_BSBethesdaPlatform_GetRequest(manager->registry, aOperationId);
    if (pendingRequest) {
        CompletionRequest* completion = dynamic_cast<CompletionRequest*>(pendingRequest);
        if (completion) {
            const BSPlatform::BNetResult result = BSPlatform_GetBNetResult(aeErrorCode);
            if (completion->callback)
                completion->callback(result, aOperationId);
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(manager->registry, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnDeleteCreation

// @f4 0x1425c9ca0  bsplatform/BSCreationClubManager.cpp:2071
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSCreationClubManager_OnGetAuthoredCreationsList {
// src: PC_PDB_2019 0x1425c9ca0
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class UgcContent {
public:
  struct Storage {
    uint64_t q[0x17fc];
  } storage;
};

namespace _impl {
template <class T>
class StdAllocator {};

template <class T, int N, int M, class A>
class FixedVector {
public:
  T* data() { return m_data != m_inline ? m_data : reinterpret_cast<T*>(&m_first); }
  T* begin() { return data(); }
  T* end() { return m_data != m_inline ? m_data + m_size : reinterpret_cast<T*>(&m_first) + m_size; }

  T* m_data;
  T* m_inline;
  uint64_t unk10;
  size_t m_size;
  uint64_t m_first;
};
}

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};
}

namespace bnet {
class UgcPagedContentListResult {
public:
  UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > > items;
};
}

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSCreation {
public:
  BSCreation(const bnet::UgcContent& arContent);
  BSCreation(const BSCreation& arOther);
  ~BSCreation();
  uint64_t q[0x21];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(); }

  void Clear() {
    T* pData = static_cast<T*>(this->data);
    if (pData) {
      T* pElement = pData;
      if (size) {
        size_t i = size;
        do {
          pElement->~T();
          ++pElement;
        } while (--i);
      }
      this->Deallocate();
      size = 0;
    }
  }

  void push_back(const T& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(arValue);
  }
};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSCreationClubManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSCreationClubManager {
private:
  void OnGetAuthoredCreationsList(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSCreationClubManager::OnGetAuthoredCreationsList(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aupResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSCreation, BSTArrayHeapAllocator> creationsList;
      if (result == BNETRESULT_OK && aupResult.get() && aupResult.get()->items.get()) {
        for (bnet::UgcContent* it = aupResult.get()->items.get()->begin(); it != aupResult.get()->items.get()->end(); ++it)
          creationsList.push_back(BSCreation(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, creationsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace ns_BSPlatform_BSCreationClubManager_OnGetAuthoredCreationsList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425ca250  bsplatform/BSCreationClubManager.cpp:1658
namespace ns_BSCreationClubManager_lambda_f0b55f18_ctor {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(void *aHeader, const Inner &src) : header(aHeader), inner(src) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *BSCreationClubManager_lambda_f0b55f18_ctor(Outer *dst, void *_This, Inner *_ACallback)
{
    dst->Outer::Outer(_This, *_ACallback);
    return dst;
}
}   // namespace ns_BSCreationClubManager_lambda_f0b55f18_ctor

// @f4 0x1425ca430  bsplatform/BSCreationClubManager.cpp:1628
namespace ns_BSCreationClubManager_lambda_0fb5607c_ctor {

struct FunctionImpl
{
    virtual FunctionImpl* Clone(void* space);
};

// The stored call; its base is what gets destroyed when a clone throws.
struct FunctionBase
{
    FunctionBase() {}
    ~FunctionBase();

    char space[0x18];
    FunctionImpl* impl;
};

struct Function : FunctionBase
{
    __forceinline Function(const Function& other)
    {
        if (!other.impl)
            impl = 0;
        else if (other.impl == (FunctionImpl*)&other)
            impl = other.impl->Clone(this);
        else
            impl = other.impl->Clone(0);
    }
};

struct Holder
{
    Function function;
    void* tail;

    __forceinline Holder(const Function& aFunction, void* const& aTail) : function(aFunction), tail(aTail) {}
};

// src: reasoned (copy constructor of an object holding a cloned pointer member)
Holder* BSCreationClubManager_lambda_0fb5607c_ctor(Holder* dst, Holder* _ACallback, void* const* _AuiOriginalRequestId)
{
    dst->Holder::Holder(_ACallback->function, *_AuiOriginalRequestId);
    return dst;
}

}   // namespace ns_BSCreationClubManager_lambda_0fb5607c_ctor

// @f4 0x1425ca490  bsplatform/BSCreationClubManager.cpp:1628
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSCreationClubManager_lambda_0fb5607c_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
    class BSCreation {
    public:
        ~BSCreation();

        uint8_t unk00[2];
        uint8_t ucFlag02;
        uint8_t unk03[0x105];
    };
}

struct BSCreationConstIter {
    const BSPlatform::BSCreation* p;
    BSCreationConstIter() {}
};

struct LocalIter {
    const BSPlatform::BSCreation* p;
    LocalIter(const BSCreationConstIter& it) : p(it.p) {}
    bool operator!=(const BSCreationConstIter* o) const { bool r = (p != o->p); return r; }
    LocalIter& operator++() { ++p; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class U>
    void ConstructItems(uint32_t firstIndex, uint32_t count, const U& source);

public:
    BSCreationConstIter BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu_2() const;
    BSCreationConstIter* BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu_2(BSCreationConstIter* out) const;

    BSCreationConstIter begin() const { return BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_begin_CreationClubMenu_2(); }
    BSCreationConstIter* end(BSCreationConstIter* out) const { return BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_end_CreationClubMenu_2(out); }

    ~BSTArray()
    {
        T* items = static_cast<T*>(Allocator::data);
        if (items)
        {
            uint32_t count = BSTArrayBase::size;
            for (uint32_t i = 0; i < count; ++i)
            {
                items[i].~T();
            }
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            ConstructItems<const T&>(idx, 1, item);
        }
    }
};

struct CallbackImpl {
    virtual void _Copy() = 0;
    virtual void _Move() = 0;
    virtual void DoCall(uint32_t&& aeResult, void*&& apData, const BSTArray<BSPlatform::BSCreation>& arCreations) = 0;
};

struct LambdaCapture {
    uint64_t storage00;
    uint64_t storage08;
    uint64_t storage10;
    CallbackImpl* pCallbackImpl;
    void* pUserData;

    void BSCreationClubManager_lambda_0fb5607c_operator_call(uint32_t aeResult, uint32_t auiRequestId, const BSTArray<BSPlatform::BSCreation>& arCreations) const;
};

void LambdaCapture::BSCreationClubManager_lambda_0fb5607c_operator_call(
    uint32_t aeResult,
    uint32_t,
    const BSTArray<BSPlatform::BSCreation>& arCreations) const
{
    BSTArray<BSPlatform::BSCreation> creations;

    if (aeResult == ::BSPlatform::BNET_SUCCESS)
    {
        BSCreationConstIter startIt = arCreations.begin();
        BSCreationConstIter endBuf;
        if (LocalIter(startIt) != arCreations.end(&endBuf))
        {
            LocalIter it(startIt);
            do
            {
                if (it.p->ucFlag02 == 0)
                {
                    creations.PushBack(*it.p);
                }
                ++it;
            } while (it != arCreations.end(&endBuf));
        }
    }

    if (pCallbackImpl)
    {
        void* userData = pUserData;
        uint32_t res = aeResult;
        pCallbackImpl->DoCall(static_cast<uint32_t&&>(res), static_cast<void*&&>(userData), creations);
    }
}
}   // namespace ns_BSCreationClubManager_lambda_0fb5607c_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425ca730  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager {

namespace BSPlatform {
enum BNetResult {
    kBNetResult_Ok = 0
};
struct BSCreation;
}

struct CreationCallbackBase {
    CreationCallbackBase() {}
    virtual ~CreationCallbackBase();
};

struct CreationCallbackCapture {
    std::function<void()> callback;
    uint64_t context;

    CreationCallbackCapture(const CreationCallbackCapture& other)
        : callback(other.callback), context(other.context) {}
};

template <class Callable>
struct CallableWrapper {
    Callable obj;
    CallableWrapper(Callable&& val) : obj(std::forward<Callable>(val)) {}
};

// src: PC_PDB_2019 0x1425d2b00
struct std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2 : public CreationCallbackBase {
    CallableWrapper<CreationCallbackCapture> callee;

    std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2(CreationCallbackCapture&& val, const void* alloc);
    virtual ~std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2();
};

std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2::std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2(CreationCallbackCapture&& _Val, const void* _Ax)
    : CreationCallbackBase()
    , callee(std::forward<CreationCallbackCapture>(_Val)) {
    (void)_Ax;
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager

// @f4 0x1425ca970  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: PC_PDB_2019 0x1425ca970

extern "C" const void* const std_Func_impl_vftable_lambda_f0b55f18;

struct _Func_base {
    ~_Func_base();
};

struct Lambda_f0b55f18912cae1fd1caa24112611e2d {
    void* m_this;
    std::function<void(int, unsigned long long, const void*)> m_callback;
};

struct Func_impl : _Func_base {
    const void* _Vptr;
    Lambda_f0b55f18912cae1fd1caa24112611e2d _Callee;

    Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc);
};

Func_impl::Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& _Val, void* _Ax)
    : _Vptr(&std_Func_impl_vftable_lambda_f0b55f18), _Callee(_Val)
{
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2

// @f4 0x1425caa40  VC/xrefwrap:317
namespace ns_std_Callable_base_lambda_0fb5607c_0_ctor_BSCreationClubManager {
struct Base
{
    virtual Base *clone(void *outer);
};
struct FuncBase
{
    char pad0[0x18];
    Base *member;     // +0x18
    ~FuncBase();
};
struct Func : FuncBase
{
    Func(const Func &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone(this);
            else
                member = m->clone(0);
        }
    }
};
struct Holder
{
    Func func;
    void *tail;       // +0x20
    Holder(const Holder &src);
};
Holder::Holder(const Holder &_Val) : func(_Val.func), tail(_Val.tail)
{
}
}   // namespace ns_std_Callable_base_lambda_0fb5607c_0_ctor_BSCreationClubManager

// @f4 0x1425cac00  VC/xrefwrap:317
namespace ns_std_Callable_base_lambda_f0b55f18_0_ctor_BSCreationClubManager {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(const Outer &src) : header(src.header), inner(src.inner) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *std_Callable_base_lambda_f0b55f18_0_ctor(Outer *dst, Outer *_Val)
{
    dst->Outer::Outer(*_Val);
    return dst;
}
}   // namespace ns_std_Callable_base_lambda_f0b55f18_0_ctor_BSCreationClubManager

// @f4 0x1425cace0  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_3 {

namespace BSPlatform {
enum BNetResult {
    kBNetResult_Ok = 0
};
struct BSCreation;
}

struct CreationCallbackBase {
    CreationCallbackBase() {}
    virtual ~CreationCallbackBase();
};

struct CreationCallbackCapture {
    std::function<void()> callback;
    uint64_t context;

    CreationCallbackCapture(const CreationCallbackCapture& other)
        : callback(other.callback), context(other.context) {}
};

template <class Callable>
struct CallableWrapper {
    Callable obj;
    CallableWrapper(Callable&& val) : obj(std::forward<Callable>(val)) {}
};

// src: PC_PDB_2019 0x1425d2b00
struct std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager : public CreationCallbackBase {
    CallableWrapper<CreationCallbackCapture> callee;

    std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager(CreationCallbackCapture&& val, const void* alloc);
    virtual ~std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager();
};

std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager::std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager(CreationCallbackCapture&& _Val, const void* _Ax)
    : CreationCallbackBase()
    , callee(std::forward<CreationCallbackCapture>(_Val)) {
    (void)_Ax;
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_3

// @f4 0x1425caf20  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_4 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1425caf20

extern "C" const void* const std_Func_impl_vftable_lambda_f0b55f18;

struct _Func_base {
    ~_Func_base();
};

struct Lambda_f0b55f18912cae1fd1caa24112611e2d {
    void* m_this;
    std::function<void(int, unsigned long long, const void*)> m_callback;
};

struct Func_impl : _Func_base {
    const void* _Vptr;
    Lambda_f0b55f18912cae1fd1caa24112611e2d _Callee;

    Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc);
};

Func_impl::Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& _Val, void* _Ax)
    : _Vptr(&std_Func_impl_vftable_lambda_f0b55f18), _Callee(_Val)
{
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_4

// @f4 0x1425caff0  VC/functional:673
namespace ns_std_function_ctor_lambda_0334f482 {
// std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)> built from a lambda
// of BSPlatform/BSCreationClubManager.cpp (lambda_0334f482...): the VS2012 <functional> constructor allocates the
// _Func_impl<_Callable_obj<lambda>, std::allocator<...>> with the game's operator new, constructs it from the
// lambda and stores it as the function's implementation.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    static char MemoryManager_Instance_cbuffer;            // the singleton's storage (cbuffer)
    static unsigned int MemoryManager_Instance_uiinitFence;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// std::allocator::allocate with the game's operator new inlined
template <class T>
struct GameAllocator
{
    T* allocate(size_t count)
    {
        void* ptr = 0;
        if (count != 0
            && (((size_t)(-1) / sizeof(T) < count)
                || (ptr = MemoryManager::GetSingleton().Allocate(count * sizeof(T), 0, false)) == 0))
            std::_Xbad_alloc();
        return (T*)ptr;
    }
};

// the _Func_impl vtable
extern const void* const std_Func_impl_vftable_lambda_0334f482[];

// the lambda's captures
struct CreationResultLambda0334f482
{
    void* capture00;
    void* capture08;
};

struct CreationResultLambda0334f482FuncImpl
{
    CreationResultLambda0334f482FuncImpl(const CreationResultLambda0334f482& func) : vftable(std_Func_impl_vftable_lambda_0334f482), callee(func) {}

    const void* const* vftable;
    CreationResultLambda0334f482 callee;
    char allocator;   // the empty std::allocator
};

// _Func_class<void, BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&>
struct CreationResultFunctionBase
{
    CreationResultFunctionBase() {}
    ~CreationResultFunctionBase();

    void* space[3];                                // small-object storage
    CreationResultLambda0334f482FuncImpl* impl;    // 18
};

// std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation&)>
struct CreationResultFunction : CreationResultFunctionBase
{
    CreationResultFunction(CreationResultLambda0334f482&& func);
};

// src: PC_PDB_2019 0x1425caff0
CreationResultFunction::CreationResultFunction(CreationResultLambda0334f482&& _Func)
{
    GameAllocator<CreationResultLambda0334f482FuncImpl> al;
    CreationResultLambda0334f482FuncImpl* ptr = al.allocate(1);
    impl = ::new (ptr) CreationResultLambda0334f482FuncImpl(_Func);
}
}   // namespace ns_std_function_ctor_lambda_0334f482

// @f4 0x1425cb0a0  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_07bd1a2a {
extern char std_Func_impl_vftable_lambda_07bd1a2a[];

struct Lambda {
    void* capture;
};

struct FuncImpl {
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

FuncImpl* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_07bd1a2a(FuncImpl* obj, Lambda* _Func)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = std_Func_impl_vftable_lambda_07bd1a2a;
            obj->capture = _Func->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_07bd1a2a

// @f4 0x1425cb100  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_0bac696f {
extern char std_Func_impl_vftable_lambda_0bac696f[];

struct Lambda
{
    void* capture;
};

struct FuncImpl
{
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

// src: PC_PDB_2019 0x1425cb100
FuncImpl* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_0bac696f(FuncImpl* obj, Lambda* _Func)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = std_Func_impl_vftable_lambda_0bac696f;
            obj->capture = _Func->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_0bac696f

// @f4 0x1425cb140  VC/xrefwrap:317
namespace ns_std_Callable_base_lambda_0fb5607c_0_ctor_BSCreationClubManager_2 {

struct FunctionImpl
{
    virtual FunctionImpl* Clone(void* space);
};

// The stored call; its base is what gets destroyed when a clone throws.
struct FunctionBase
{
    FunctionBase() {}
    ~FunctionBase();

    char space[0x18];
    FunctionImpl* impl;
};

struct Function : FunctionBase
{
    __forceinline Function(const Function& other)
    {
        if (!other.impl)
            impl = 0;
        else if (other.impl == (FunctionImpl*)&other)
            impl = other.impl->Clone(this);
        else
            impl = other.impl->Clone(0);
    }
};

struct Holder
{
    Function function;
    void* tail;

    __forceinline Holder(const Function& aFunction, void* const& aTail) : function(aFunction), tail(aTail) {}
};

// src: reasoned (copy constructor of an object holding a cloned pointer)
Holder* std_Callable_base_lambda_0fb5607c_0_ctor_BSCreationClubManager_2(Holder* dst, Holder* _Val)
{
    dst->Holder::Holder(_Val->function, _Val->tail);
    return dst;
}

}   // namespace ns_std_Callable_base_lambda_0fb5607c_0_ctor_BSCreationClubManager_2

// @f4 0x1425cb1a0  VC/xrefwrap:415
namespace ns_std_Callable_obj_lambda_0fb5607c_0_ctor_BSCreationClubManager {

struct FunctionImpl
{
    virtual FunctionImpl* Clone(void* space);
};

// The stored call; its base is what gets destroyed when a clone throws.
struct FunctionBase
{
    FunctionBase() {}
    ~FunctionBase();

    char space[0x18];
    FunctionImpl* impl;
};

struct Function : FunctionBase
{
    __forceinline Function(const Function& other)
    {
        if (!other.impl)
            impl = 0;
        else if (other.impl == (FunctionImpl*)&other)
            impl = other.impl->Clone(this);
        else
            impl = other.impl->Clone(0);
    }
};

struct Holder
{
    Function function;
    void* tail;

    __forceinline Holder(const Function& aFunction, void* const& aTail) : function(aFunction), tail(aTail) {}
};

// src: reasoned (copy constructor of an object holding a cloned pointer member)
Holder* std_Callable_base_lambda_0fb5607c_0_ctor_BSCreationClubManager(Holder* dst, Holder* _Val)
{
    dst->Holder::Holder(_Val->function, _Val->tail);
    return dst;
}

}   // namespace ns_std_Callable_obj_lambda_0fb5607c_0_ctor_BSCreationClubManager

// @f4 0x1425cb200  VC/functional:673
namespace ns_std_function_ctor_lambda_0fb5607c {
extern void std_Func_class_Do_alloc_lambda_0fb5607c(void*, void*, void*);

struct FunctionBase {
    int64_t state;
    ~FunctionBase() { state = 0; }
};

struct std_function_ctor_BSCreation : FunctionBase {
    std_function_ctor_BSCreation(void*& callable);
};

std_function_ctor_BSCreation::std_function_ctor_BSCreation(void*& _Func)
{
    int64_t status;
    std_Func_class_Do_alloc_lambda_0fb5607c(this, &_Func, &status);
}
}   // namespace ns_std_function_ctor_lambda_0fb5607c

// @f4 0x1425cb270  VC/functional:673
namespace ns_std_function_ctor_lambda_19d063ef {
// src: PC_PDB_2019 0x1425cb270
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_19d063ef[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_19d063ef;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct(Func* self, const void* _Func) {
    self->Func::Func(_Func);
    return self;
}
}   // namespace ns_std_function_ctor_lambda_19d063ef

// @f4 0x1425cb340  VC/functional:673
namespace ns_std_function_ctor_lambda_4af6dde3 {
// src: PC_PDB_2019 0x1425cb340
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_4af6dde3[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* _Func) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_4af6dde3;
    p->a = *(const uint64_t*)_Func;
    p->b = *(const uint64_t*)((const uint8_t*)_Func + 8);
    impl = p;
}
}   // namespace ns_std_function_ctor_lambda_4af6dde3

// @f4 0x1425cb410  VC/functional:673
namespace ns_std_function_ctor_lambda_5168267b {
// src: PC_PDB_2019 0x1425cb410
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_5168267b[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* _Func) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_5168267b;
    p->a = *(const uint64_t*)_Func;
    p->b = *(const uint64_t*)((const uint8_t*)_Func + 8);
    impl = p;
}
}   // namespace ns_std_function_ctor_lambda_5168267b

// @f4 0x1425cb4e0  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_lambda_5e1d7808 {
// src: PC_PDB_2019 0x1425cb4e0
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_5e1d7808[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* _Func) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_5e1d7808;
    p->a = *(const uint64_t*)_Func;
    p->b = *(const uint64_t*)((const uint8_t*)_Func + 8);
    impl = p;
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_lambda_5e1d7808

// @f4 0x1425cb590  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_686312c7 {

extern char std_Func_impl_vftable_lambda_686312c7[]; // the table of the stored call

// A std::function whose target fits in its own buffer.
struct FuncTarget {
    const void* vtable;
    void* capture;

    FuncTarget(void* const& apCapture) : vtable(std_Func_impl_vftable_lambda_686312c7), capture(apCapture) {}
};

struct FuncBase {
    static FuncTarget* AllocateLarge(size_t aSize);
    ~FuncBase();

    char space[0x18];
    FuncTarget* self;
};

struct FuncImpl : FuncBase {
    __forceinline FuncImpl(void* const& apCapture)
    {
        if (sizeof(FuncTarget) <= sizeof(space))
            self = ::new (space) FuncTarget(apCapture);
        else
            self = AllocateLarge(sizeof(FuncTarget));
    }
};

FuncImpl* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_686312c7(FuncImpl* obj, void* _Func)
{
    obj->FuncImpl::FuncImpl(*(void**)_Func);
    return obj;
}

}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_686312c7

// @f4 0x1425cb610  VC/functional:673
namespace ns_std_function_ctor_lambda_72b2a867 {
// src: PC_PDB_2019 0x1425cb610
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_72b2a867[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* _Func) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_72b2a867;
    p->a = *(const uint64_t*)_Func;
    p->b = *(const uint64_t*)((const uint8_t*)_Func + 8);
    impl = p;
}
}   // namespace ns_std_function_ctor_lambda_72b2a867

// @f4 0x1425cb6c0  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_7f629fda {

extern char std_Func_impl_vftable_lambda_7f629fda[]; // the table of the stored call

// A std::function whose target fits in its own buffer.
struct FuncTarget {
    const void* vtable;
    void* capture;

    FuncTarget(void* const& apCapture) : vtable(std_Func_impl_vftable_lambda_7f629fda), capture(apCapture) {}
};

struct FuncBase {
    static FuncTarget* AllocateLarge(size_t aSize);
    ~FuncBase();

    char space[0x18];
    FuncTarget* self;
};

struct FuncImpl : FuncBase {
    __forceinline FuncImpl(void* const& apCapture)
    {
        if (sizeof(FuncTarget) <= sizeof(space))
            self = ::new (space) FuncTarget(apCapture);
        else
            self = AllocateLarge(sizeof(FuncTarget));
    }
};

FuncImpl* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_7f629fda(FuncImpl* obj, void* _Func)
{
    obj->FuncImpl::FuncImpl(*(void**)_Func);
    return obj;
}

}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_7f629fda

// @f4 0x1425cb720  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_95f5adb3 {

extern char std_Func_impl_vftable_lambda_95f5adb3[]; // the table of the stored call

// A std::function whose target fits in its own buffer.
struct FuncTarget {
    const void* vtable;
    void* capture;

    FuncTarget(void* const& apCapture) : vtable(std_Func_impl_vftable_lambda_95f5adb3), capture(apCapture) {}
};

struct FuncBase {
    static FuncTarget* AllocateLarge(size_t aSize);
    ~FuncBase();

    char space[0x18];
    FuncTarget* self;
};

struct FuncImpl : FuncBase {
    __forceinline FuncImpl(void* const& apCapture)
    {
        if (sizeof(FuncTarget) <= sizeof(space))
            self = ::new (space) FuncTarget(apCapture);
        else
            self = AllocateLarge(sizeof(FuncTarget));
    }
};

FuncImpl* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_95f5adb3(FuncImpl* obj, void* _Func)
{
    obj->FuncImpl::FuncImpl(*(void**)_Func);
    return obj;
}

}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_95f5adb3

// @f4 0x1425cb780  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_a48f425a {
extern char std_Func_impl_vftable_lambda_a48f425a[];

struct Lambda {
    void* capture;
};

struct FuncImpl {
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

FuncImpl* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_a48f425a(FuncImpl* obj, Lambda* _Func)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = std_Func_impl_vftable_lambda_a48f425a;
            obj->capture = _Func->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_a48f425a

// @f4 0x1425cb7e0  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_a4dff8ae {
extern char std_Func_impl_vftable_lambda_a4dff8ae[];

struct Lambda
{
    void* capture;
};

struct FuncImpl
{
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

// src: PC_PDB_2019 0x1425cb7e0
FuncImpl* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_a4dff8ae(FuncImpl* obj, Lambda* _Func)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = std_Func_impl_vftable_lambda_a4dff8ae;
            obj->capture = _Func->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_a4dff8ae

// @f4 0x1425cb840  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_a9ebd384 {
extern char std_Func_impl_vftable_lambda_a9ebd384[];

struct Lambda {
    void* capture;
};

struct FuncImpl {
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

FuncImpl* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_a9ebd384(FuncImpl* obj, Lambda* _Func)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = std_Func_impl_vftable_lambda_a9ebd384;
            obj->capture = _Func->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_a9ebd384

// @f4 0x1425cb8c0  VC/functional:673
namespace ns_std_function_ctor_lambda_ac270bf7 {
// src: PC_PDB_2019 0x1425cb8c0
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_ac270bf7[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* _Func) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_ac270bf7;
    p->a = *(const uint64_t*)_Func;
    p->b = *(const uint64_t*)((const uint8_t*)_Func + 8);
    impl = p;
}
}   // namespace ns_std_function_ctor_lambda_ac270bf7

// @f4 0x1425cb990  VC/functional:673
namespace ns_std_function_ctor_lambda_d0a2a575 {
// src: PC_PDB_2019 0x1425cb990
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_d0a2a575[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* _Func) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_d0a2a575;
    p->a = *(const uint64_t*)_Func;
    p->b = *(const uint64_t*)((const uint8_t*)_Func + 8);
    impl = p;
}
}   // namespace ns_std_function_ctor_lambda_d0a2a575

// @f4 0x1425cba60  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_ctor_lambda_e3889e3f {
// src: PC_PDB_2019 0x1425cba60
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_e3889e3f[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* _Func) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_e3889e3f;
    p->a = *(const uint64_t*)_Func;
    p->b = *(const uint64_t*)((const uint8_t*)_Func + 8);
    impl = p;
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_ctor_lambda_e3889e3f

// @f4 0x1425cbaf0  VC/xrefwrap:317
namespace ns_std_Callable_base_lambda_f0b55f18_0_ctor_BSCreationClubManager_2 {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(const Outer &src) : header(src.header), inner(src.inner) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *std_Callable_base_lambda_f0b55f18_0_ctor(Outer *dst, Outer *_Val)
{
    dst->Outer::Outer(*_Val);
    return dst;
}
}   // namespace ns_std_Callable_base_lambda_f0b55f18_0_ctor_BSCreationClubManager_2

// @f4 0x1425cbb50  VC/xrefwrap:415
namespace ns_std_Callable_obj_lambda_f0b55f18_0_ctor_BSCreationClubManager {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(const Outer &src) : header(src.header), inner(src.inner) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *std_Callable_obj_lambda_f0b55f18_0_ctor_BSCreationClubManager(Outer *dst, Outer *_Val)
{
    dst->Outer::Outer(*_Val);
    return dst;
}
}   // namespace ns_std_Callable_obj_lambda_f0b55f18_0_ctor_BSCreationClubManager

// @f4 0x1425cbbb0  VC/functional:673
namespace ns_std_function_ctor_lambda_f0b55f18 {
extern void std_Func_class_Do_alloc_lambda_f0b55f18(void*, void*, void*);

struct FunctionBase {
    int64_t state;
    ~FunctionBase() { state = 0; }
};

struct std_function_ctor_uint : FunctionBase {
    std_function_ctor_uint(void*& callable);
};

std_function_ctor_uint::std_function_ctor_uint(void*& _Func)
{
    int64_t status;
    std_Func_class_Do_alloc_lambda_f0b55f18(this, &_Func, &status);
}
}   // namespace ns_std_function_ctor_lambda_f0b55f18

// @f4 0x1425cbc20  VC/functional:673
namespace ns_std_function_ctor_lambda_fe01bf3e {
// src: PC_PDB_2019 0x1425cbc20
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_fe01bf3e[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* _Func) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_fe01bf3e;
    p->a = *(const uint64_t*)_Func;
    p->b = *(const uint64_t*)((const uint8_t*)_Func + 8);
    impl = p;
}
}   // namespace ns_std_function_ctor_lambda_fe01bf3e

// @f4 0x1425cbe50  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:514
namespace ns_bnet_Optional_bool_1_operator_assign {
extern "C" void* bnet_detail_Optional_bool_GetRefData_BSModsManager(void* self);

struct bnet_Optional_bool_1_operator_assign_Struct {
    uint8_t unk00;
    uint8_t unk01;
};

extern "C" bnet_Optional_bool_1_operator_assign_Struct* bnet_Optional_bool_1_operator_assign(bnet_Optional_bool_1_operator_assign_Struct* self, uint8_t* data)
{
    if (self->unk01 != 0) {
        uint8_t* p = static_cast<uint8_t*>(bnet_detail_Optional_bool_GetRefData_BSModsManager(self));
        *p = *data;
    } else {
        uint8_t v = *data;
        self->unk00 = v;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk01 = 1;
    }
    return self;
}
}   // namespace ns_bnet_Optional_bool_1_operator_assign

// @f4 0x1425cbea0  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:154
// Reasoned: an optional byte (value, then an "engaged" flag).
struct bnet_detail_Optional_bool_operator_assign_OptionalByte
{
    uint8_t* bnet_detail_Optional_bool_GetRefData_BSModsManager(); // the stored value
    bnet_detail_Optional_bool_operator_assign_OptionalByte* bnet_detail_Optional_bool_operator_assign(const uint8_t& value);

    uint8_t value;   // 0x00
    bool    engaged; // 0x01
};

// Assignment from a value.
bnet_detail_Optional_bool_operator_assign_OptionalByte* bnet_detail_Optional_bool_operator_assign_OptionalByte::bnet_detail_Optional_bool_operator_assign(const uint8_t& v)
{
    if (engaged)
        *bnet_detail_Optional_bool_GetRefData_BSModsManager() = v;
    else
    {
        new (&value) uint8_t(v);
        engaged = true;
    }
    return this;
}

// @f4 0x1425cbf80  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_4aaef91c {
struct BSString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad;

    const char* c_str() const {
        return pString ? pString : "";
    }
};

namespace BSTArrayInternal {
void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiSize);
}

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) {
        return static_cast<T*>(this->data)[index];
    }

    void Swap(uint32_t a, uint32_t b) {
        char temp[sizeof(T)];
        BSTArrayInternal::SwapElements(&(*this)[a], &(*this)[b], temp, sizeof(T));
    }
};

struct CompareStrings {
    bool operator()(const BSString& a, const BSString& b) const {
        return std::strcmp(a.c_str(), b.c_str()) > 0;
    }
};

uint32_t ArrayPartitionRecursive_lambda_4aaef91c(BSTArray<BSString>& arArray, const CompareStrings& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex) {
    uint32_t iLeft = aiLowIndex;
    uint32_t iRight = aiHighIndex;
    BSString* pPivot = &arArray[aiLowIndex];
    while (iLeft < iRight) {
        while (iLeft < iRight && arFunctor(arArray[iRight], *pPivot)) {
            --iRight;
        }
        while (iLeft < iRight && !arFunctor(arArray[iLeft], *pPivot)) {
            ++iLeft;
        }
        if (iLeft < iRight) {
            arArray.Swap(iLeft, iRight);
        }
    }
    arArray.Swap(aiLowIndex, iRight);
    return iRight;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_4aaef91c

// @f4 0x1425cc0e0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_4aaef91c {
unsigned int ArrayPartitionRecursive_lambda_4aaef91c(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_4aaef91c(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_4aaef91c(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_4aaef91c(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_4aaef91c

// @f4 0x1425cc2f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_BSCreationClubManager {
extern "C" {
    void bnet_impl_Memory_Deleter_bnet_std_BSCreationClubManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_bnet_std_BSCreationClubManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_bnet_std_BSCreationClubManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_BSCreationClubManager

// @f4 0x1425cc350  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSCreationClubManager {
// bnet callback helpers: copy a bound callback into bnet's heap (and wrap it in an owning pointer).

// bnet's allocation function.
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {

class HttpResponseInfo;

// A completion callback for a request returning R with details A.
template <class R, class A>
class Callback
{
public:
    typedef R ResultType;
    typedef A InfoType;

    Callback(const Callback& other);
    virtual ~Callback();
    virtual void Invoke(ResultType& result, const InfoType& info);

    unsigned char unk008[0x440];
};

// A callback bound to a member function of an object.
template <class CB, class T>
class CallbackBind : public CB
{
public:
    virtual void Invoke(typename CB::ResultType& result, const typename CB::InfoType& info);

    T* object;
    void* method;
};

// Owning pointer that deletes through bnet's allocator.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr();

    T* ptr;
};

namespace _impl {
class Memory
{
public:
    template <class T, class A1>
    static __forceinline T* New(A1 a1) { return new (bnet_impl_Memory_s_allocator(sizeof(T))) T(a1); }
};

class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* p);
};
}

class CallbackFactory
{
public:
    template <class T, class A1>
    static UniquePtr<T> Create(A1 a1);
};

}

namespace bnet { class HttpResponseInfo; }
namespace BSPlatform { class BSCreationClubManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSCreationClubManager> Bind;

// src: PC_PDB_2019 0x1425cc350
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSCreationClubManager

// @f4 0x1425cc3f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSCreationClubManager_2 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet_std {
struct void_t {};
}

namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class HttpResponseInfo {};

template <class T>
class UniquePtr {
public:
    ~UniquePtr();
    T* m_ptr;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

struct CallbackString {
    uint64_t unk00;
    char buf[0x208];

    CallbackString() : unk00(0) {
        buf[0] = 0;
    }
};

struct CallbackStringShort {
    uint64_t unk00;
    char buf[0x200];

    CallbackStringShort() : unk00(0) {
        buf[0] = 0;
    }
};

struct CallbackHandle {
    uint64_t value;
    uint64_t pad;

    CallbackHandle() : value(~uint64_t(0)) {}
};

template <class TResult, class TArg>
class Callback {
public:
    virtual ~Callback() {}

    Callback(const Callback& other)
        : unk08(other.unk08),
          unk10(other.unk10),
          unk18(other.unk18),
          handle20(),
          str30(),
          str240() {}

    uint64_t unk08;
    uint8_t unk10;
    uint8_t pad11[7];
    uint64_t unk18;
    CallbackHandle handle20;
    CallbackString str30;
    CallbackStringShort str240;
};

template <class TCallback, class TListener>
class CallbackBind : public TCallback {
public:
    CallbackBind(const CallbackBind& other)
        : TCallback(other),
          m_listener(other.m_listener),
          m_fct(other.m_fct) {}

    TListener* m_listener;
    void* m_fct;
};

class CallbackFactory {
public:
    template <class TResult, class TArg>
    static UniquePtr<TResult> Create(TArg&& arg1);
};

// src: PC_PDB_2019 0x1425cc3f0
template <>
UniquePtr<CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager> >
CallbackFactory::Create<
    CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager>,
    CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager> >(
    CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager>&& arg1) {
    typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager> BindType;
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BindType));
    BindType* obj = mem ? new (mem) BindType(arg1) : nullptr;
    return _impl::UniquePtrFactory::Create<BindType>(obj);
}

}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSCreationClubManager_2

// @f4 0x1425cc4b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSCreationClubManager {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcContent_25_BSCreationClubManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSCreationClubManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcContent_25_BSCreationClubManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSCreationClubManager

// @f4 0x1425cc510  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager {
// src: PC_PDB_2019 0x1425cc510
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager;
void bnet_Callback_ctor_UgcContent(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcContent(this, &source);
		vtable = &bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSCreationClubManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSCreationClubManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager

// @f4 0x1425cc5b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_2 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSCreationClubManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_2(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_2(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSCreationClubManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_2

// @f4 0x1425cc5e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_Balance {
extern "C" {
    void bnet_impl_Memory_Deleter_VCCS_Wallet_Balance_BSCreationClubManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_Balance(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_VCCS_Wallet_Balance_BSCreationClubManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Balance

// @f4 0x1425cc640  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_3 {
// src: PC_PDB_2019 0x1425cc640
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Balance;
void bnet_Callback_ctor_Balance(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_Balance(this, &source);
		vtable = &bnet_CallbackBind_vftable_Balance;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_Balance(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_3(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_Balance(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_3

// @f4 0x1425cc6e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_4 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_4(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_Balance(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_4(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_4(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_Balance(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_4

// @f4 0x1425cc710  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_Catalog_Item {
extern "C" {
    void bnet_impl_Memory_Deleter_VCCS_Catalog_Item_BSCreationClubManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_Catalog_Item(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_VCCS_Catalog_Item_BSCreationClubManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Catalog_Item

// @f4 0x1425cc770  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_5 {
// src: PC_PDB_2019 0x1425cc770
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Catalog;
void bnet_Callback_ctor_Catalog(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_Catalog(this, &source);
		vtable = &bnet_CallbackBind_vftable_Catalog;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_Catalog_Item(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_5(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_Catalog_Item(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_5

// @f4 0x1425cc810  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_6 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_6(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_Catalog_Item(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_6(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_6(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_Catalog_Item(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_6

// @f4 0x1425cc840  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_Wallet_PurchaseResult {
extern "C" {
    void bnet_impl_Memory_Deleter_VCCS_Wallet_PurchaseResult_BSCreationClubManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_Wallet_PurchaseResult(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_VCCS_Wallet_PurchaseResult_BSCreationClubManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Wallet_PurchaseResult

// @f4 0x1425cc8a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_7 {
// src: PC_PDB_2019 0x1425cc8a0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Wallet_PurchaseResult;
void bnet_Callback_ctor_PurchaseResult(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_PurchaseResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_Wallet_PurchaseResult;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_Wallet_PurchaseResult(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_7(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_Wallet_PurchaseResult(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_7

// @f4 0x1425cc940  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_Wallet_PurchaseResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_Wallet_PurchaseResult(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8

// @f4 0x1425cc970  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcContent_BSCreationClubManager {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcContent_BSCreationClubManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcContent_BSCreationClubManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcContent_BSCreationClubManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcContent_BSCreationClubManager

// @f4 0x1425cc9d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_9 {
// src: PC_PDB_2019 0x1425cc9d0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcContent_BSCreationClubManager;
void bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcContent_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcContent_BSCreationClubManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_9(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcContent_BSCreationClubManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_9

// @f4 0x1425cca70  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_10 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_10(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcContent_BSCreationClubManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_10(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_10(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcContent_BSCreationClubManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_10

// @f4 0x1425ccaa0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSCreationClubManager {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcCreationResult_BSCreationClubManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSCreationClubManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcCreationResult_BSCreationClubManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSCreationClubManager

// @f4 0x1425ccb00  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_11 {
// src: PC_PDB_2019 0x1425ccb00
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcCreationResult_BSCreationClubManager;
void bnet_Callback_ctor_UgcCreationResult(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcCreationResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcCreationResult_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSCreationClubManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_11(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSCreationClubManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_11

// @f4 0x1425ccba0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_12 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_12(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSCreationClubManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_12(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_12(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSCreationClubManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_12

// @f4 0x1425ccbd0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSCreationClubManager {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSCreationClubManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSCreationClubManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSCreationClubManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425ccc30  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_13 {
// src: PC_PDB_2019 0x1425ccc30
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcListCategoriesResult_BSCreationClubManager;
void bnet_Callback_ctor_UgcListCategoriesResult(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcListCategoriesResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcListCategoriesResult_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSCreationClubManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_13(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSCreationClubManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_13

// @f4 0x1425cccd0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_14 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_14(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSCreationClubManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_14(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_14(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSCreationClubManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_14

// @f4 0x1425ccd00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSCreationClubManager {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSCreationClubManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSCreationClubManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSCreationClubManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425ccd60  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_15 {
// src: PC_PDB_2019 0x1425ccd60
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcPagedContentListResult_BSCreationClubManager;
void bnet_Callback_ctor_UgcPagedContentListResult(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcPagedContentListResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcPagedContentListResult_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSCreationClubManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_15(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSCreationClubManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_15

// @f4 0x1425cce00  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_16 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_16(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSCreationClubManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_16(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_16(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSCreationClubManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_16

// @f4 0x1425ccef0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_Balance {
template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

void bnet_Callback_DefaultData_Balance(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_Balance

// @f4 0x1425ccf40  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_Catalog {
// src: PC_PDB_2019 0x1425ccf40
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_Catalog(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_Catalog

// @f4 0x1425ccf90  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_PurchaseResult {
// src: PC_PDB_2019 0x1425ccf90
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_PurchaseResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_PurchaseResult

// @f4 0x1425ccfe0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_VCCS_Wallet_Balance {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_VCCS_Wallet_Balance(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_VCCS_Wallet_Balance

// @f4 0x1425cd010  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_VCCS_Catalog_Item {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_VCCS_Catalog_Item(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_VCCS_Catalog_Item

// @f4 0x1425cd040  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_VCCS_Wallet_PurchaseResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_VCCS_Wallet_PurchaseResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_VCCS_Wallet_PurchaseResult

// @f4 0x1425cd070  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_bnet_std_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_std_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_std_BSCreationClubManager

// @f4 0x1425cd0a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcContent_25_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcContent_25_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcContent_25_BSCreationClubManager

// @f4 0x1425cd0d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_VCCS_Wallet_Balance_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_VCCS_Wallet_Balance_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_VCCS_Wallet_Balance_BSCreationClubManager

// @f4 0x1425cd100  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_VCCS_Catalog_Item_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_VCCS_Catalog_Item_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_VCCS_Catalog_Item_BSCreationClubManager

// @f4 0x1425cd130  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_VCCS_Wallet_PurchaseResult_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_VCCS_Wallet_PurchaseResult_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_VCCS_Wallet_PurchaseResult_BSCreationClubManager

// @f4 0x1425cd160  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcContent_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcContent_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcContent_BSCreationClubManager

// @f4 0x1425cd190  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcCreationResult_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcCreationResult_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcCreationResult_BSCreationClubManager

// @f4 0x1425cd1c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcListCategoriesResult_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcListCategoriesResult_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425cd1f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcPagedContentListResult_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcPagedContentListResult_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425cd220  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_Balance {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_Balance(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_Balance

// @f4 0x1425cd250  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_VCCS_Catalog_Item {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_VCCS_Catalog_Item(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_VCCS_Catalog_Item

// @f4 0x1425cd280  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_PurchaseResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_PurchaseResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_PurchaseResult

// @f4 0x1425cd2b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_bnet_std_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_std_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_std_BSCreationClubManager

// @f4 0x1425cd2e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcContent_25_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcContent_25_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcContent_25_BSCreationClubManager

// @f4 0x1425cd310  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_VCCS_Wallet_Balance_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_VCCS_Wallet_Balance_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_VCCS_Wallet_Balance_BSCreationClubManager

// @f4 0x1425cd340  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_VCCS_Catalog_Item_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_VCCS_Catalog_Item_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_VCCS_Catalog_Item_BSCreationClubManager

// @f4 0x1425cd370  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_VCCS_Wallet_PurchaseResult_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_VCCS_Wallet_PurchaseResult_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_VCCS_Wallet_PurchaseResult_BSCreationClubManager

// @f4 0x1425cd3a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcContent_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcContent_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcContent_BSCreationClubManager

// @f4 0x1425cd3d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcCreationResult_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcCreationResult_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcCreationResult_BSCreationClubManager

// @f4 0x1425cd400  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425cd430  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSCreationClubManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSCreationClubManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425cd490  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSCreationClubManager {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
void operator delete(void*, void*) {}
namespace bnet_std { struct void_t {}; }
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet {
class HttpResponseInfo;
template<class Result, class Response> class Callback {
public:
    virtual ~Callback();
    Callback(const Callback&);
    char responseState[0x440];
};
template<class Base, class Receiver> class CallbackBind : public Base {
    Receiver* receiver;
    void* method;
public:
    virtual ~CallbackBind();
    CallbackBind(const CallbackBind& source) : Base(source), receiver(source.receiver), method(source.method) {}
    static void* operator new(size_t, void* storage) { return storage; }
};
typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager> ClubCallback;
}
// src: PC_PDB_2019 0x1425cd490
bnet::ClubCallback* bnet_impl_Memory_New_BSPlatform_BSCreationClubManager(const bnet::ClubCallback& arg1) {
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet::ClubCallback))) bnet::ClubCallback(arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSCreationClubManager

// @f4 0x1425cd510  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSCreationClubManager_2 {
namespace BSPlatform
{
class BSCreationClubManager;
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char> > m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char> > m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;
typedef CallbackBind<VoidCallback, BSPlatform::BSCreationClubManager> BoundCreationCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425cd510
template <>
BoundCreationCallback* Memory::New<BoundCreationCallback, BoundCreationCallback>(BoundCreationCallback&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundCreationCallback));
    return ::new (ptr) BoundCreationCallback(static_cast<BoundCreationCallback&&>(arg1));
}
}
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSCreationClubManager_2

// @f4 0x1425cd5b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager {
// src: placeholder name bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager (the real member is a CallbackBind<...>::Clone of a large template)
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager;
void bnet_Callback_ctor_UgcContent(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcContent(this, &source);
		vtable = &bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager

// @f4 0x1425cd630  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_2 {
namespace BSPlatform
{
class BSCreationClubManager;
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class UgcContent;

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <class T, size_t N, size_t A, class Alloc>
class FixedVector;
}

template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter)
    {
        other.m_ptr = nullptr;
        other.m_deleter = nullptr;
    }

private:
    T* m_ptr;
    void (*m_deleter)(T*);
};

namespace _impl
{
template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char> > m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char> > m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef _impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > ContentVector;
typedef Callback<UniquePtr<ContentVector>, HttpResponseInfo> ContentCallback;
typedef CallbackBind<ContentCallback, BSPlatform::BSCreationClubManager> BoundContentCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425cd630
template <>
BoundContentCallback* Memory::New<BoundContentCallback, BoundContentCallback>(BoundContentCallback&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundContentCallback));
    return ::new (ptr) BoundContentCallback(static_cast<BoundContentCallback&&>(arg1));
}
}
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_2

// @f4 0x1425cd6e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_3 {
// src: PC_PDB_2019 0x1425cd6e0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Balance;
void bnet_Callback_ctor_Balance(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_Balance(this, &source);
		vtable = &bnet_CallbackBind_vftable_Balance;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_3(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_3

// @f4 0x1425cd760  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_4 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_Balance[];
    extern void* bnet_CallbackBind_vftable_Balance[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_Balance), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct Tail {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackWrapper : public Base {
    Tail tail;

    CallbackWrapper(CallbackWrapper& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_Balance;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_4

// @f4 0x1425cd810  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_5 {
// src: PC_PDB_2019 0x1425cd810
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Catalog;
void bnet_Callback_ctor_Catalog(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_Catalog(this, &source);
		vtable = &bnet_CallbackBind_vftable_Catalog;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_5(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_5

// @f4 0x1425cd890  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_6 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_Catalog[];
    extern void* bnet_CallbackBind_vftable_Catalog[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_Catalog), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct Tail {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackWrapper : public Base {
    Tail tail;

    CallbackWrapper(CallbackWrapper& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_Catalog;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_6

// @f4 0x1425cd940  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_7 {
// src: PC_PDB_2019 0x1425cd940
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Wallet_PurchaseResult;
void bnet_Callback_ctor_PurchaseResult(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_PurchaseResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_Wallet_PurchaseResult;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_7(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_7

// @f4 0x1425cd9c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {
class VCCS {
public:
    class Wallet {
    public:
        class PurchaseResult;
    };
};

template<class Object>
class UniquePtr;

struct CallbackContext {
    void* value;
    void (*release)(void*);

    CallbackContext(CallbackContext& source) : value(source.value), release(source.release) {
        source.value = 0;
        source.release = 0;
    }
};

struct ResponseText {
    size_t length;
    char data[512];

    ResponseText() : length(0) { data[0] = '\0'; }
};

class HttpResponseInfo {
public:
    int64_t status;
    size_t receivedBytes;
    ResponseText headers;
    size_t bodyBytes;
    ResponseText body;

    HttpResponseInfo() : status(-1) {}
};

template<class Result, class Response>
class Callback {
public:
    virtual ~Callback();
    virtual Callback* Clone() = 0;

    void* scheduler;
    bool enabled;
    CallbackContext context;
    void* request;
    Response response;

    Callback(Callback& source)
        : scheduler(source.scheduler), enabled(source.enabled), context(source.context),
          request(source.request) {}
};

template<class Base, class Receiver>
class CallbackBind : public Base {
public:
    Receiver* receiver;
    void* method;

    CallbackBind(CallbackBind& source)
        : Base(source), receiver(source.receiver), method(source.method) {}

    virtual Base* Clone();

    static void* operator new(size_t bytes, const std::nothrow_t&) throw() {
        return bnet_impl_Memory_s_allocator(bytes);
    }
    static void operator delete(void* memory, const std::nothrow_t&) throw();
};

typedef Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo> PurchaseCallback;
typedef CallbackBind<PurchaseCallback, BSPlatform::BSCreationClubManager> BoundPurchaseCallback;
}

bnet::BoundPurchaseCallback* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8(bnet::BoundPurchaseCallback* arg1) {
    return new (std::nothrow) bnet::BoundPurchaseCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8

// @f4 0x1425cda70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_9 {
// src: PC_PDB_2019 0x1425cda70
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcContent_BSCreationClubManager;
void bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcContent_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_9(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_9

// @f4 0x1425cdaf0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_10 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_UniquePtr_UgcContent[];
    extern void* bnet_CallbackBind_vftable_UgcContent_BSCreationClubManager[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_UniquePtr_UgcContent), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct Tail {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackWrapper : public Base {
    Tail tail;

    CallbackWrapper(CallbackWrapper& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_UgcContent_BSCreationClubManager;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_10

// @f4 0x1425cdba0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_11 {
// src: PC_PDB_2019 0x1425cdba0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcCreationResult_BSCreationClubManager;
void bnet_Callback_ctor_UgcCreationResult(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcCreationResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcCreationResult_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_11(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_11

// @f4 0x1425cdc20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_12 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_UgcCreationResult[];
    extern void* bnet_CallbackBind_vftable_UgcCreationResult_BSCreationClubManager[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_UgcCreationResult), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct Tail {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackWrapper : public Base {
    Tail tail;

    CallbackWrapper(CallbackWrapper& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_UgcCreationResult_BSCreationClubManager;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_12

// @f4 0x1425cdcd0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_13 {
// src: PC_PDB_2019 0x1425cdcd0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcListCategoriesResult_BSCreationClubManager;
void bnet_Callback_ctor_UgcListCategoriesResult(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcListCategoriesResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcListCategoriesResult_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_13(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_13

// @f4 0x1425cdd50  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_14 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_UgcListCategoriesResult[];
    extern void* bnet_CallbackBind_vftable_UgcListCategoriesResult_BSCreationClubManager[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_UgcListCategoriesResult), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct Tail {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackWrapper : public Base {
    Tail tail;

    CallbackWrapper(CallbackWrapper& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_UgcListCategoriesResult_BSCreationClubManager;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_14

// @f4 0x1425cde00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_15 {
// src: PC_PDB_2019 0x1425cde00
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcPagedContentListResult_BSCreationClubManager;
void bnet_Callback_ctor_UgcPagedContentListResult(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcPagedContentListResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcPagedContentListResult_BSCreationClubManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_15(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_15

// @f4 0x1425cde80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_16 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_UgcPagedContentListResult[];
    extern void* bnet_CallbackBind_vftable_UgcPagedContentListResult_BSCreationClubManager[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_UgcPagedContentListResult), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct Tail {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackWrapper : public Base {
    Tail tail;

    CallbackWrapper(CallbackWrapper& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_UgcPagedContentListResult_BSCreationClubManager;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCreationClubManager_16

// @f4 0x1425cdf50  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_lambda_4aaef91c {
uint32_t ArrayPartitionRecursive_lambda_4aaef91c(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_4aaef91c(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_lambda_4aaef91c(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_4aaef91c(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_4aaef91c(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_4aaef91c(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_lambda_4aaef91c

// @f4 0x1425cdfd0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_BSCreationClubManager {
// src: PC_PDB_2019 0x1425cdfd0
namespace bnet_std {
struct void_t {};
}

namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidHttpResponseCallback;
typedef CallbackBind<VoidHttpResponseCallback, BSPlatform::BSCreationClubManager> VoidHttpResponseCallbackBind;

template UniquePtr<VoidHttpResponseCallback> UniquePtr<VoidHttpResponseCallbackBind>::StaticCast<VoidHttpResponseCallback, VoidHttpResponseCallbackBind>(
    UniquePtr<VoidHttpResponseCallbackBind>&& ptr,
    void (*newDeleter)(VoidHttpResponseCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_BSCreationClubManager

// @f4 0x1425ce000  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSCreationClubManager {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_bnet_std_BSCreationClubManager(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSCreationClubManager(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSCreationClubManager(void* ptr, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_bnet_std_BSCreationClubManager(this, ptr, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSCreationClubManager

// @f4 0x1425ce030  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcContent_25_BSCreationClubManager {
// src: PC_PDB_2019 0x1425ce030
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

class UgcContent;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > UgcContentVector;
typedef Callback<UniquePtr<UgcContentVector>, HttpResponseInfo> UgcContentCallback;
typedef CallbackBind<UgcContentCallback, BSPlatform::BSCreationClubManager> UgcContentCallbackBind;

template UniquePtr<UgcContentCallback> UniquePtr<UgcContentCallbackBind>::StaticCast<UgcContentCallback, UgcContentCallbackBind>(
    UniquePtr<UgcContentCallbackBind>&& ptr,
    void (*newDeleter)(UgcContentCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcContent_25_BSCreationClubManager

// @f4 0x1425ce060  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSCreationClubManager {
extern const char bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_UgcContent[];
void bnet_UniquePtr_StaticCast_UgcContent_25_BSCreationClubManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSCreationClubManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcContent_25_BSCreationClubManager(self, ptr, bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_UgcContent, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSCreationClubManager

// @f4 0x1425ce090  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager {
// src: PC_PDB_2019 0x1425ce090
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

namespace VCCS {
namespace Wallet {
class Balance;
} // namespace Wallet
} // namespace VCCS

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<VCCS::Wallet::Balance>, HttpResponseInfo> BalanceCallback;
typedef CallbackBind<BalanceCallback, BSPlatform::BSCreationClubManager> BalanceCallbackBind;

template UniquePtr<BalanceCallback> UniquePtr<BalanceCallbackBind>::StaticCast<BalanceCallback, BalanceCallbackBind>(
    UniquePtr<BalanceCallbackBind>&& ptr,
    void (*newDeleter)(BalanceCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager

// @f4 0x1425ce0c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager {
extern const char bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_Balance[];
void bnet_UniquePtr_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager(self, ptr, bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_Balance, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager

// @f4 0x1425ce0f0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_VCCS_Catalog_Item_BSCreationClubManager {
// src: PC_PDB_2019 0x1425ce0f0
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

namespace VCCS {
namespace Catalog {
class Item;
} // namespace Catalog
} // namespace VCCS

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<VCCS::Catalog::Item>, HttpResponseInfo> ItemCallback;
typedef CallbackBind<ItemCallback, BSPlatform::BSCreationClubManager> ItemCallbackBind;

template UniquePtr<ItemCallback> UniquePtr<ItemCallbackBind>::StaticCast<ItemCallback, ItemCallbackBind>(
    UniquePtr<ItemCallbackBind>&& ptr,
    void (*newDeleter)(ItemCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_VCCS_Catalog_Item_BSCreationClubManager

// @f4 0x1425ce120  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_VCCS_Catalog_Item_BSCreationClubManager {
void bnet_impl_Memory_Deleter_UniquePtr_VCCS_Catalog_Item();
void bnet_UniquePtr_StaticCast_VCCS_Catalog_Item_BSCreationClubManager(void *object, void *argument, void (*callback)(), void *context, int flags);

void *bnet_impl_UniquePtrFactory_StaticCast_VCCS_Catalog_Item_BSCreationClubManager(void *object, void *ptr, void *, void *context)
{
    bnet_UniquePtr_StaticCast_VCCS_Catalog_Item_BSCreationClubManager(object, ptr, bnet_impl_Memory_Deleter_UniquePtr_VCCS_Catalog_Item, context, 0);
    return object;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_VCCS_Catalog_Item_BSCreationClubManager

// @f4 0x1425ce150  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager {
// src: PC_PDB_2019 0x1425ce150
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

namespace VCCS {
namespace Wallet {
class PurchaseResult;
} // namespace Wallet
} // namespace VCCS

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo> PurchaseResultCallback;
typedef CallbackBind<PurchaseResultCallback, BSPlatform::BSCreationClubManager> PurchaseResultCallbackBind;

template UniquePtr<PurchaseResultCallback> UniquePtr<PurchaseResultCallbackBind>::StaticCast<PurchaseResultCallback, PurchaseResultCallbackBind>(
    UniquePtr<PurchaseResultCallbackBind>&& ptr,
    void (*newDeleter)(PurchaseResultCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager

// @f4 0x1425ce180  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager {
extern const char bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_PurchaseResult[];
void bnet_UniquePtr_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager(self, ptr, bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_PurchaseResult, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager

// @f4 0x1425ce1b0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcContent_BSCreationClubManager {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet {
class UgcContent;
class HttpResponseInfo;
template <class A, class B> class Callback {};
template <class A, class B> class CallbackBind : public A {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }
protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));
public:
    T* m_ptr;
    DeleterFn m_deleter;
};

typedef Callback<UniquePtr<UgcContent>, HttpResponseInfo> CbT;
typedef CallbackBind<CbT, BSPlatform::BSCreationClubManager> BindT;

// src: PC_PDB_2019 0x1425ce1b0
template <>
template <>
UniquePtr<CbT> UniquePtr<BindT>::StaticCast<CbT, BindT>(UniquePtr<BindT>&& ptr, void (*newDeleter)(CbT*))
{
    UniquePtr<BindT> tmp(static_cast<UniquePtr<BindT>&&>(ptr));
    return UniquePtr<CbT>(static_cast<CbT*>(tmp.Release()), newDeleter);
}
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcContent_BSCreationClubManager

// @f4 0x1425ce1e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
extern const char bnet_impl_Memory_Deleter_UniquePtr_UgcContent[];
void bnet_UniquePtr_StaticCast_UgcContent_BSCreationClubManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcContent_BSCreationClubManager(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcContent_BSCreationClubManager(self, input, bnet_impl_Memory_Deleter_UniquePtr_UgcContent, key, 0);
    return self;
}

// @f4 0x1425ce210  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcCreationResult_BSCreationClubManager {
// src: PC_PDB_2019 0x1425ce210
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> UgcCreationCallback;
typedef CallbackBind<UgcCreationCallback, BSPlatform::BSCreationClubManager> UgcCreationCallbackBind;

template UniquePtr<UgcCreationCallback> UniquePtr<UgcCreationCallbackBind>::StaticCast<UgcCreationCallback, UgcCreationCallbackBind>(
    UniquePtr<UgcCreationCallbackBind>&& ptr,
    void (*newDeleter)(UgcCreationCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcCreationResult_BSCreationClubManager

// @f4 0x1425ce240  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
extern const char bnet_impl_Memory_Deleter_UniquePtr_UgcCreationResult[];
void bnet_UniquePtr_StaticCast_UgcCreationResult_BSCreationClubManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcCreationResult_BSCreationClubManager(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcCreationResult_BSCreationClubManager(self, input, bnet_impl_Memory_Deleter_UniquePtr_UgcCreationResult, key, 0);
    return self;
}

// @f4 0x1425ce270  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BSCreationClubManager {
// src: PC_PDB_2019 0x1425ce270
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcListCategoriesResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcListCategoriesResult>, HttpResponseInfo> UgcListCategoriesCallback;
typedef CallbackBind<UgcListCategoriesCallback, BSPlatform::BSCreationClubManager> UgcListCategoriesCallbackBind;

template UniquePtr<UgcListCategoriesCallback> UniquePtr<UgcListCategoriesCallbackBind>::StaticCast<UgcListCategoriesCallback, UgcListCategoriesCallbackBind>(
    UniquePtr<UgcListCategoriesCallbackBind>&& ptr,
    void (*newDeleter)(UgcListCategoriesCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425ce2a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSCreationClubManager {
extern const char bnet_impl_Memory_Deleter_UniquePtr_UgcListCategoriesResult[];
void bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BSCreationClubManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSCreationClubManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BSCreationClubManager(self, ptr, bnet_impl_Memory_Deleter_UniquePtr_UgcListCategoriesResult, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425ce2d0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BSCreationClubManager {
// src: PC_PDB_2019 0x1425ce2d0
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcPagedContentListResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo> UgcPagedContentListCallback;
typedef CallbackBind<UgcPagedContentListCallback, BSPlatform::BSCreationClubManager> UgcPagedContentListCallbackBind;

template UniquePtr<UgcPagedContentListCallback> UniquePtr<UgcPagedContentListCallbackBind>::StaticCast<UgcPagedContentListCallback, UgcPagedContentListCallbackBind>(
    UniquePtr<UgcPagedContentListCallbackBind>&& ptr,
    void (*newDeleter)(UgcPagedContentListCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425ce300  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSCreationClubManager {
extern const char bnet_impl_Memory_Deleter_UniquePtr_UgcPagedContentListResult[];
void bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BSCreationClubManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSCreationClubManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BSCreationClubManager(self, ptr, bnet_impl_Memory_Deleter_UniquePtr_UgcPagedContentListResult, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425ce330  VC/xmemory0:22
namespace ns_std_Allocate_lambda_0334f482 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element
{
    char data[32];
};

Element* std_Allocate_lambda_0334f482(size_t _Count)
{
    Element* result = 0;
    if (_Count != 0)
    {
        if (_Count <= 0x7ffffffffffffffULL)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            result = (Element*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * sizeof(Element), 0, false);
        }
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace ns_std_Allocate_lambda_0334f482

// @f4 0x1425ce3a0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_07bd1a2a {
// std_Allocate_lambda_07bd1a2a: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_07bd1a2a(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_07bd1a2a

// @f4 0x1425ce410  VC/xmemory0:22
namespace ns_std_Allocate_lambda_0bac696f {
// std_Allocate_lambda_0bac696f: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_0bac696f(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_0bac696f

// @f4 0x1425ce480  VC/xmemory0:22
namespace ns_std_Allocate_lambda_0fb5607c {
struct MemoryManager;
struct AllocatedEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* Allocate(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}

AllocatedEntry* std_Allocate_lambda_0fb5607c(size_t _Count)
{
    const size_t entrySize = 0x38;
    AllocatedEntry* entries = 0;
    if (_Count != 0)
    {
        if (_Count > SIZE_MAX / entrySize
            || !(entries = static_cast<AllocatedEntry*>(Allocate(_Count * entrySize))))
        {
            std::_Xbad_alloc();
        }
    }
    return entries;
}
}   // namespace ns_std_Allocate_lambda_0fb5607c

// @f4 0x1425ce4f0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_19d063ef {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_19d063ef(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_19d063ef

// @f4 0x1425ce560  VC/xmemory0:22
namespace ns_std_Allocate_lambda_4af6dde3 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_4af6dde3(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_4af6dde3

// @f4 0x1425ce5d0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_5168267b {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_5168267b(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_5168267b

// @f4 0x1425ce640  VC/xmemory0:22
namespace ns_std_Allocate_lambda_5e1d7808 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_5e1d7808(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_5e1d7808

// @f4 0x1425ce6b0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_686312c7 {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
    void* MemoryManager_Allocate(void* heap, size_t bytes, uint32_t alignment, bool aligned);
}

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// A 24-byte item in the global engine heap.
struct HeapItem {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
};

// src: reasoned name — allocates an array of 24-byte items from the global heap.
void* std_Allocate_lambda_686312c7(size_t _Count)
{
    void* block = 0;
    if (_Count) {
        if (_Count > (size_t)-1 / sizeof(HeapItem))
            goto bad_alloc;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, _Count * sizeof(HeapItem), 0, false);
        if (!block)
            goto bad_alloc;
    }
    return block;

bad_alloc:
    std::_Xbad_alloc();
}
}   // namespace ns_std_Allocate_lambda_686312c7

// @f4 0x1425ce720  VC/xmemory0:22
namespace ns_std_Allocate_lambda_72b2a867 {
struct MemoryManager;
struct CallableStorage
{
    void* inlineWords[3];
    void* callable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCallableStorage(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(CallableStorage), 0, false);
}

CallableStorage* std_Allocate_lambda_72b2a867(size_t _Count)
{
    void* storage = 0;
    if (_Count)
    {
        if (_Count > SIZE_MAX / sizeof(CallableStorage) ||
            !(storage = AllocateCallableStorage(_Count)))
        {
            std::_Xbad_alloc();
        }
    }
    return static_cast<CallableStorage*>(storage);
}
}   // namespace ns_std_Allocate_lambda_72b2a867

// @f4 0x1425ce790  VC/xmemory0:22
namespace ns_std_Allocate_lambda_7f629fda {
// std_Allocate_lambda_7f629fda: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_7f629fda(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_7f629fda

// @f4 0x1425ce800  VC/xmemory0:22
namespace ns_std_Allocate_lambda_95f5adb3 {
// std_Allocate_lambda_95f5adb3: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_95f5adb3(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_95f5adb3

// @f4 0x1425ce870  VC/xmemory0:22
namespace ns_std_Allocate_lambda_a48f425a {
// std_Allocate_lambda_a48f425a: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_a48f425a(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_a48f425a

// @f4 0x1425ce8e0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_a4dff8ae {
// std_Allocate_lambda_a4dff8ae: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_a4dff8ae(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_a4dff8ae

// @f4 0x1425ce950  VC/xmemory0:22
namespace ns_std_Allocate_lambda_a9ebd384 {
// std_Allocate_lambda_a9ebd384: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_a9ebd384(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_a9ebd384

// @f4 0x1425ce9c0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_ac270bf7 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_ac270bf7(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_ac270bf7

// @f4 0x1425cea30  VC/xmemory0:22
namespace ns_std_Allocate_lambda_d0a2a575 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_d0a2a575(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_d0a2a575

// @f4 0x1425ceaa0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_e3889e3f {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_e3889e3f(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_e3889e3f

// @f4 0x1425ceb10  VC/xmemory0:22
namespace ns_std_Allocate_lambda_f0b55f18 {
// std_Allocate_lambda_f0b55f18: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_f0b55f18(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_f0b55f18

// @f4 0x1425ceb80  VC/xmemory0:22
namespace ns_std_Allocate_lambda_fe01bf3e {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_fe01bf3e(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_fe01bf3e

// @f4 0x1425cede0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_0334f482 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_0334f482;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_0334f482(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_0334f482;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_0334f482

// @f4 0x1425ceec0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_0fb5607c {
namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;
}

class BSTArrayHeapAllocator;

template <class T, class A>
class BSTArray;

typedef BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> BSCreationArray;

// std::_Func_base<void, BNetResult, uint64_t, const BSTArray<BSCreation>&>
class __declspec(novtable) CreationListFunctionImplBase
{
public:
    virtual CreationListFunctionImplBase* _Copy(void* apWhere);
    virtual CreationListFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const BSCreationArray& arCreations);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    CreationListFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// std::_Func_class<void, BNetResult, uint64_t, const BSTArray<BSCreation>&>: storage of the callback
class CreationListCallbackBase
{
public:
    CreationListCallbackBase() {}
    ~CreationListCallbackBase() { _Tidy(); }

    bool _Local() const { return _Impl == (const void*)&_Space; }
    void _Tidy()
    {
        if (_Impl != 0)
        {
            _Impl->_Delete_this(!_Local());
            _Impl = 0;
        }
    }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    CreationListFunctionImplBase* _Impl;
};

// std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation>&)>: the callback the lambda captures
class CreationListCallback : public CreationListCallbackBase
{
public:
    CreationListCallback(const CreationListCallback& arRight)
    {
        _Reset(arRight);
    }

    void _Reset(const CreationListCallback& arRight)
    {
        if (arRight._Impl == 0)
            _Impl = 0;
        else if (arRight._Local())
            _Impl = arRight._Impl->_Copy(&_Space);
        else
            _Impl = arRight._Impl->_Copy(0);
    }
};

// the lambda: captures the caller's callback and a value by copy
struct CreationListLambda
{
    CreationListCallback fCallback;
    uint64_t uiValue;
};

// vftable of the _Func_impl holding the lambda
extern const void* const std_Func_impl_vftable_lambda_0fb5607c[];

class CreationListLambdaImpl;

// std::allocator<_Func_class<...>>: the game's operator new
template <class T>
struct CreationListAllocator
{
    CreationListAllocator() {}
    template <class U>
    CreationListAllocator(const CreationListAllocator<U>&)
    {
    }

    T* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * sizeof(T), 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return (T*)pMemory;
    }
};

// the _Func_impl holding the lambda
class __declspec(novtable) CreationListLambdaImpl : public CreationListFunctionImplBase
{
public:
    CreationListLambdaImpl(CreationListLambda&& arLambda, const CreationListAllocator<CreationListLambdaImpl>& arAllocator)
        : CreationListFunctionImplBase(std_Func_impl_vftable_lambda_0fb5607c), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    CreationListLambda kLambda;
    CreationListAllocator<CreationListLambdaImpl> kAllocator;
};

// std::_Func_class<void, BNetResult, uint64_t, const BSTArray<BSCreation>&>
class CreationListFuncClass
{
public:
    void std_Func_class_Do_alloc_lambda_0fb5607c(CreationListLambda&& _Val, CreationListAllocator<CreationListFuncClass> _Ax);

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    CreationListFunctionImplBase* _Impl;
};

// _Do_alloc: stores a copy of the lambda on the heap
void CreationListFuncClass::std_Func_class_Do_alloc_lambda_0fb5607c(CreationListLambda&& _Val, CreationListAllocator<CreationListFuncClass> _Ax)
{
    CreationListLambdaImpl* _Vptr = 0;
    CreationListAllocator<CreationListLambdaImpl> _Al = _Ax;
    _Vptr = _Al.allocate(1);
    ::new (_Vptr) CreationListLambdaImpl(std::forward<CreationListLambda>(_Val), _Al);
    _Impl = _Vptr;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_0fb5607c

// @f4 0x1425cef90  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_19d063ef {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_19d063ef;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_19d063ef(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_19d063ef;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_19d063ef

// @f4 0x1425cf010  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_4af6dde3 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_4af6dde3;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_4af6dde3(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_4af6dde3;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_4af6dde3

// @f4 0x1425cf090  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_5168267b {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_5168267b;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_5168267b(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_5168267b;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_5168267b

// @f4 0x1425cf110  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_5e1d7808 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);


struct CallbackImplementation
{
    const void* dispatch;
    CallbackCapture capture;
    void* allocatorState;
};

struct Callback
{
    unsigned char inlineStorage[24];
    CallbackImplementation* implementation;
};

extern const void* std_Func_impl_vftable_lambda_5e1d7808[];

void std_Func_class_Do_alloc_lambda_5e1d7808(Callback* callback, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CallbackImplementation* implementation = static_cast<CallbackImplementation*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImplementation), 0, false));
    if (!implementation)
        std::_Xbad_alloc();

    implementation->dispatch = std_Func_impl_vftable_lambda_5e1d7808;
    implementation->capture = *_Val;
    callback->implementation = implementation;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_5e1d7808

// @f4 0x1425cf1c0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_72b2a867 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_72b2a867;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_72b2a867(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_72b2a867;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_72b2a867

// @f4 0x1425cf330  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_ac270bf7 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_ac270bf7;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_ac270bf7(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_ac270bf7;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_ac270bf7

// @f4 0x1425cf3b0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_d0a2a575 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_d0a2a575;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_d0a2a575(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_d0a2a575;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_d0a2a575

// @f4 0x1425cf430  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_e3889e3f {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_e3889e3f;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_e3889e3f(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_e3889e3f;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_e3889e3f

// @f4 0x1425cf4b0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_f0b55f18 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);


namespace BSPlatform {
enum BNetResult;
}

typedef std::function<void(BSPlatform::BNetResult, unsigned __int64, const BSTArray<unsigned int, BSTArrayHeapAllocator>&)>
    EntitlementCallback;

// What the stored callable captures: its owner and the caller's completion callback.
struct EntitlementCapture
{
    void* owner;
    EntitlementCallback completion;
};

extern const void* std_Func_impl_vftable_lambda_f0b55f18[];

// Allocates raw storage from the game heap, as the standard allocator does for one object.
template <class T>
struct HeapAllocator
{
    T* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(T), 0, false);
        if (!memory)
            std::_Xbad_alloc();
        return static_cast<T*>(memory);
    }
};

// The dispatch table every stored callable starts with.
struct CallbackBase
{
    CallbackBase() : dispatch(std_Func_impl_vftable_lambda_f0b55f18) {}

    const void* dispatch;
};

// Holds the callable object itself.
template <class Callable>
struct CallableObject
{
    template <class Other>
    CallableObject(Other&& value) : object(std::forward<Other>(value)) {}

    Callable object;
};

// Heap-stored implementation of the callable.
template <class Callable, class Allocator>
struct CallbackImplementation : CallbackBase
{
    CallbackImplementation(Callable&& value, const Allocator& allocatorValue)
        : callee(std::forward<Callable>(value)), allocator(allocatorValue)
    {
    }

    CallableObject<Callable> callee;
    Allocator allocator;
};

struct Callback
{
    void Set(CallbackBase* value) { implementation = value; }

    unsigned char inlineStorage[24];
    CallbackBase* implementation;
};

typedef CallbackImplementation<EntitlementCapture, HeapAllocator<Callback> > EntitlementImplementation;

void std_Func_class_Do_alloc_lambda_f0b55f18(Callback* callback, EntitlementCapture&& _Val, HeapAllocator<Callback> _Ax)
{
    HeapAllocator<EntitlementImplementation> implementationAllocator;
    void* _Vptr = implementationAllocator.allocate(1);
    EntitlementImplementation* implementation =
        ::new (_Vptr) EntitlementImplementation(std::forward<EntitlementCapture>(_Val), _Ax);
    callback->Set(implementation);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_f0b55f18

// @f4 0x1425cf570  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_fe01bf3e {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_fe01bf3e;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_fe01bf3e(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_fe01bf3e;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_fe01bf3e

// @f4 0x1425cf5f0  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_0334f482 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_0334f482;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_0334f482(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_0334f482;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_0334f482

// @f4 0x1425cf6e0  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_19d063ef {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_19d063ef;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_19d063ef(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_19d063ef;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_19d063ef

// @f4 0x1425cf760  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_4af6dde3 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_4af6dde3;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_4af6dde3(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_4af6dde3;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_4af6dde3

// @f4 0x1425cf7e0  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_5168267b {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_5168267b;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_5168267b(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_5168267b;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_5168267b

// @f4 0x1425cf860  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_5e1d7808 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_5e1d7808;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_5e1d7808(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_5e1d7808;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_5e1d7808

// @f4 0x1425cf910  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_72b2a867 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_72b2a867[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct QueryContext;
struct CreationReceiver;

struct CreationCallback
{
    QueryContext* query;
    CreationReceiver* receiver;
};

struct CallbackImplementation
{
    const void* dispatch;
    CreationCallback callback;
    void* allocatorState;
};

struct CreationCallbackFunction
{
    void* inlineStorage[3];
    CallbackImplementation* implementation;

    void std_Func_class_Reset_lambda_72b2a867(const CreationCallback& callback);
};

void CreationCallbackFunction::std_Func_class_Reset_lambda_72b2a867(const CreationCallback& _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImplementation* callable = static_cast<CallbackImplementation*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImplementation), 0, false));
    if (!callable)
        std::_Xbad_alloc();

    callable->dispatch = std_Func_impl_vftable_lambda_72b2a867;
    callable->callback = _Val;
    implementation = callable;
}
}   // namespace ns_std_Func_class_Reset_lambda_72b2a867

// @f4 0x1425cfa80  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_ac270bf7 {
struct ContentRequest;
struct ResultReceiver;
struct RequestContext;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_ac270bf7[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct CallbackCapture
{
    ResultReceiver* receiver;
    RequestContext* context;
};

struct ResultCallback
{
    const void* dispatch;
    CallbackCapture capture;
    void* allocatorState;
};

struct CallbackStorage
{
    void* inlineStorage[3];
    ResultCallback* callback;
};

void std_Func_class_Reset_lambda_ac270bf7(CallbackStorage* storage, const CallbackCapture& _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ResultCallback* callback = static_cast<ResultCallback*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ResultCallback), 0, false));
    if (!callback)
        std::_Xbad_alloc();

    callback->dispatch = std_Func_impl_vftable_lambda_ac270bf7;
    callback->capture.receiver = _Val.receiver;
    callback->capture.context = _Val.context;
    storage->callback = callback;
}
}   // namespace ns_std_Func_class_Reset_lambda_ac270bf7

// @f4 0x1425cfb00  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_d0a2a575 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_d0a2a575;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_d0a2a575(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_d0a2a575;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_d0a2a575

// @f4 0x1425cfb80  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_e3889e3f {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_e3889e3f;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_e3889e3f(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_e3889e3f;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_e3889e3f

// @f4 0x1425cfc10  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_fe01bf3e {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_fe01bf3e;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_fe01bf3e(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_fe01bf3e;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_fe01bf3e

// @f4 0x1425cfc90  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_0334f482 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_0334f482;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_0334f482(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_0334f482;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_0334f482

// @f4 0x1425cfd80  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_19d063ef {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_19d063ef;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_19d063ef(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_19d063ef;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_19d063ef

// @f4 0x1425cfe00  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_4af6dde3 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const void* const std_Func_impl_vftable_lambda_4af6dde3;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initFlag);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// The captures of the creation-list callback lambda.
struct CreationListCallback {
    void* owner;
    void* context;
};

// The heap-allocated holder std::function keeps for that lambda.
struct CreationListCallbackImpl {
    const void* vtable;
    CreationListCallback callback;
};

struct CreationListFunction {
    char storage[0x18];
    CreationListCallbackImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation>&)>
// holding a lambda): stores a heap copy of the lambda in the function object.
void ResetCreationListFunction(CreationListFunction* function, const CreationListCallback* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CreationListCallbackImpl* impl = static_cast<CreationListCallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_4af6dde3;
    impl->callback = *_Val;
    function->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_4af6dde3

// @f4 0x1425cfe80  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_5168267b {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_5168267b;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_5168267b(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_5168267b;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_5168267b

// @f4 0x1425cff00  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_5e1d7808 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_5e1d7808;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_5e1d7808(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_5e1d7808;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_5e1d7808

// @f4 0x1425cffb0  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_72b2a867 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_72b2a867;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_72b2a867(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_72b2a867;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_72b2a867

// @f4 0x1425d0120  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_ac270bf7 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_ac270bf7;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_ac270bf7(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_ac270bf7;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_ac270bf7

// @f4 0x1425d01a0  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_d0a2a575 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_d0a2a575;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_d0a2a575(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_d0a2a575;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_d0a2a575

// @f4 0x1425d0220  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_e3889e3f {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_e3889e3f;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_e3889e3f(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_e3889e3f;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_e3889e3f

// @f4 0x1425d02b0  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_fe01bf3e {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Lock-ceremony globals (claim 115 family).
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Giant std lambda Func_impl vtable via the DAT address form.
extern char std_Func_impl_vftable_lambda_fe01bf3e;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void* MemoryManager_Allocate(void*, int, int, int);

// Allocated functor: vtable + two captured qwords.
struct F180 {
    void* vtbl;             // +0x00
    uint64_t a;             // +0x08 capture 1
    uint64_t b;             // +0x10 capture 2
};

// Param2: the two captured values.
struct P2_180 {
    uint64_t a;             // +0x00
    uint64_t b;             // +0x08
};

// Holder: functor pointer at +0x18.
struct H180 {
    char pad1[0x18];        // Q4 debt
    F180* f18;              // +0x18
};

void std_Func_class_Reset_alloc_lambda_fe01bf3e(H180* self, P2_180* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (!mem) {
        std::_Xbad_alloc();
    }
    F180* f = (F180*)mem;
    f->vtbl = &std_Func_impl_vftable_lambda_fe01bf3e;
    f->a = _Val->a;
    f->b = _Val->b;
    self->f18 = f;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_fe01bf3e

// @f4 0x1425d0e90
namespace ns_BSCreationClubManager_lambda_0fb5607c_ctor_2 {
struct Base
{
    virtual Base *clone(void *outer);
};
struct FuncBase
{
    char pad0[0x18];
    Base *member;     // +0x18
    ~FuncBase();
};
struct Func : FuncBase
{
    Func(const Func &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone(this);
            else
                member = m->clone(0);
        }
    }
};
struct Holder
{
    Func func;
    void *tail;       // +0x20
    Holder(const Holder &src);
};
Holder::Holder(const Holder &src) : func(src.func), tail(src.tail)
{
}
}   // namespace ns_BSCreationClubManager_lambda_0fb5607c_ctor_2

// @f4 0x1425d0ef0
namespace ns_BSCreationClubManager_lambda_f0b55f18_ctor_2 {
class BSCreationClubManager;

// Closure captured by value: the owning manager and the completion callback.
struct CreationClubCallbackClosure
{
    BSCreationClubManager* pManager;
    std::function<void(bool)> fnCallback;

    CreationClubCallbackClosure(const CreationClubCallbackClosure& __that);
};

// src: PC_PDB_2019 0x1425d0ef0
CreationClubCallbackClosure::CreationClubCallbackClosure(const CreationClubCallbackClosure& __that)
    : pManager(__that.pManager), fnCallback(__that.fnCallback)
{
}
}   // namespace ns_BSCreationClubManager_lambda_f0b55f18_ctor_2

// @f4 0x1425d0f80  bsplatform/BSAsyncRequest.h:167
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSAsyncRequest_ctor_uint {
#define _VARIADIC_MAX 10

extern "C" __declspec(dllimport) __int64 __cdecl _Xtime_get_ticks();


class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();

	const char* pData;
};

namespace bnet
{
	class AsyncOperationProxy
	{
	public:
		unsigned char m_observer[0x18];
		unsigned __int64 m_operationId;
	};
}

namespace BSPlatform
{
	enum BNetResult
	{
	};

	// The request's async proxy, moved in by the SDK's move constructor (no symbol yet).
	class AsyncProxyHolder
	{
	public:
		explicit AsyncProxyHolder(bnet::AsyncOperationProxy&& arProxy) { bnet_AsyncOperationProxy_ctor(static_cast<bnet::AsyncOperationProxy&&>(arProxy)); }
		~AsyncProxyHolder();

		void bnet_AsyncOperationProxy_ctor(bnet::AsyncOperationProxy&& arProxy);

		bnet::AsyncOperationProxy Proxy;
	};

	class BSAsyncRequestBase
	{
	public:
		__forceinline explicit BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy) :
			AsyncProxy(static_cast<bnet::AsyncOperationProxy&&>(aAsyncProxy)),
			uiStartTime(0),
			uiStatus(0)
		{
			uiStartTime = _Xtime_get_ticks() / 10000;
		}
		virtual ~BSAsyncRequestBase();

		AsyncProxyHolder AsyncProxy;
		unsigned __int64 uiStartTime;
		BSFixedString sName;
		unsigned int uiStatus;
	};

	template <class Callback>
	class BSAsyncRequest : public BSAsyncRequestBase
	{
	public:
		BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
		virtual ~BSAsyncRequest() {}

		Callback fCallback;
	};
}

// src: PC_PDB_2019 0x1425d0f80
template <class Callback>
BSPlatform::BSAsyncRequest<Callback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback) :
	BSAsyncRequestBase(static_cast<bnet::AsyncOperationProxy&&>(aAsyncProxy)),
	fCallback(static_cast<Callback&&>(aCallback))
{
}

template class BSPlatform::BSAsyncRequest<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<unsigned int, BSTArrayHeapAllocator>&)> >;
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_uint
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425d2120  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_UgcPagedContentListResult_BSCreationClubManager {
extern "C" extern const void* bnet_CallbackBind_vftable_UgcPagedContentListResult_BSCreationClubManager[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_UgcPagedContentListResult(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_UgcPagedContentListResult_BSCreationClubManager(Obj* self, Obj* other) {
    bnet_Callback_ctor_UgcPagedContentListResult(self, other);
    self->vptr = bnet_CallbackBind_vftable_UgcPagedContentListResult_BSCreationClubManager;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425d2200  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_bnet_std_void_t_BSCreationClubManager {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_bnet_std_void_t_BSCreationClubManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_bnet_std_void_t_BSCreationClubManager

// @f4 0x1425d2250  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_CallbackBind_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_CallbackBind_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_CallbackBind_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager

// @f4 0x1425d22a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_Balance {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_Balance(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_Balance

// @f4 0x1425d22f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_Catalog {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_Catalog(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_Catalog

// @f4 0x1425d2340  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_PurchaseResult {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_PurchaseResult(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_PurchaseResult

// @f4 0x1425d2390  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_UgcContent_BSCreationClubManager {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_UgcContent_BSCreationClubManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_UgcContent_BSCreationClubManager

// @f4 0x1425d23e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_UgcCreationResult_BSCreationClubManager {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_UgcCreationResult_BSCreationClubManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_UgcCreationResult_BSCreationClubManager

// @f4 0x1425d2430  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_UgcListCategoriesResult_BSCreationClubManager {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_UgcListCategoriesResult_BSCreationClubManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425d2480  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_UgcPagedContentListResult_BSCreationClubManager {
// bnet_UniquePtr_ctor_UgcPagedContentListResult_BSCreationClubManager: initialises a unique pointer holder from a pointer and its deleter, asserting
// (and breaking into the debugger when the assert handler asks) that a non-null pointer comes
// with a deleter.

bool bnet_impl_OnAssertFail(const char* a_expression, const char* a_message, const char* a_file, int a_line);

struct UniquePtrHolder
{
    UniquePtrHolder* bnet_UniquePtr_ctor_UgcPagedContentListResult_BSCreationClubManager(void* a_ptr, void* a_deleter);

    void* ptr;
    void* deleter;
};

UniquePtrHolder* UniquePtrHolder::bnet_UniquePtr_ctor_UgcPagedContentListResult_BSCreationClubManager(void* a_ptr, void* a_deleter)
{
    ptr = a_ptr;
    deleter = a_deleter;
    if (a_ptr && !a_deleter &&
        bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer",
                      "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\impl/memory/UniquePtrFactory.h",
                      0x5a)) {
        __debugbreak();
    }
    return this;
}
}   // namespace ns_bnet_UniquePtr_ctor_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425d25e0  VC/xrefwrap:409
namespace ns_std_Callable_obj_lambda_0fb5607c_0_ctor_Callable_obj_BSCreationClubManager {
struct Base
{
    virtual Base *clone(void *outer);
};
struct FuncBase
{
    char pad0[0x18];
    Base *member;     // +0x18
    ~FuncBase();
};
struct Func : FuncBase
{
    Func(const Func &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone(this);
            else
                member = m->clone(0);
        }
    }
};
struct Holder
{
    Func func;
    void *tail;       // +0x20
    Holder(const Holder &src);
};
Holder::Holder(const Holder &_Right) : func(_Right.func), tail(_Right.tail)
{
}
}   // namespace ns_std_Callable_obj_lambda_0fb5607c_0_ctor_Callable_obj_BSCreationClubManager

// @f4 0x1425d2640  VC/xrefwrap:404
namespace ns_std_Callable_obj_lambda_0fb5607c_0_ctor_Callable_obj_BSCreationClubManager_2 {

struct FunctionImpl
{
    virtual FunctionImpl* Clone(void* space);
};

// The stored call; its base is what gets destroyed when a clone throws.
struct FunctionBase
{
    FunctionBase() {}
    ~FunctionBase();

    char space[0x18];
    FunctionImpl* impl;
};

struct Function : FunctionBase
{
    __forceinline Function(const Function& other)
    {
        if (!other.impl)
            impl = 0;
        else if (other.impl == (FunctionImpl*)&other)
            impl = other.impl->Clone(this);
        else
            impl = other.impl->Clone(0);
    }
};

struct Holder
{
    Function function;
    void* tail;

    __forceinline Holder(const Function& aFunction, void* const& aTail) : function(aFunction), tail(aTail) {}
};

// src: reasoned (copy constructor of an object holding a cloned pointer member)
Holder* std_Callable_base_lambda_0fb5607c_0_ctor_BSCreationClubManager(Holder* dst, Holder* _Right)
{
    dst->Holder::Holder(_Right->function, _Right->tail);
    return dst;
}

}   // namespace ns_std_Callable_obj_lambda_0fb5607c_0_ctor_Callable_obj_BSCreationClubManager_2

// @f4 0x1425d2960  VC/xrefwrap:409
namespace ns_std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(const Outer &src) : header(src.header), inner(src.inner) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager(Outer *dst, Outer *_Right)
{
    dst->Outer::Outer(*_Right);
    return dst;
}
}   // namespace ns_std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager

// @f4 0x1425d29c0  VC/xrefwrap:404
// src: PC_PDB_2019 0x1425d29c0
// BSPlatform/BSCreationClubManager.cpp: copy constructor of the std::function wrapper
// (std::_Callable_obj) around a lambda that captures a pointer and a std::function.

// The wrapped lambda's captures.
struct std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager_2_Lambda
{
    void*                 pCapture;  // 0x00
    std::function<void()> callback;  // 0x08
};

// std::_Callable_obj<lambda, 0>
class std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager_2
{
public:
    std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager_2(std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager_2& _Right);

    std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager_2_Lambda _Object;
};

std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager_2::std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager_2(std_Callable_obj_lambda_f0b55f18_0_ctor_Callable_obj_BSCreationClubManager_2& _Right)
    : _Object(_Right._Object)
{
}

// @f4 0x1425d2b00  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_5 {

namespace BSPlatform {
enum BNetResult {
    kBNetResult_Ok = 0
};
struct BSCreation;
}

struct CreationCallbackBase {
    CreationCallbackBase() {}
    virtual ~CreationCallbackBase();
};

struct CreationCallbackCapture {
    std::function<void()> callback;
    uint64_t context;

    CreationCallbackCapture(const CreationCallbackCapture& other)
        : callback(other.callback), context(other.context) {}
};

template <class Callable>
struct CallableWrapper {
    Callable obj;
    CallableWrapper(Callable&& val) : obj(std::forward<Callable>(val)) {}
};

// src: PC_PDB_2019 0x1425d2b00
struct std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2 : public CreationCallbackBase {
    CallableWrapper<CreationCallbackCapture> callee;

    std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2(CreationCallbackCapture&& val, const void* alloc);
    virtual ~std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2();
};

std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2::std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_2(CreationCallbackCapture&& _Val, const void* _Ax)
    : CreationCallbackBase()
    , callee(std::forward<CreationCallbackCapture>(_Val)) {
    (void)_Ax;
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_5

// @f4 0x1425d2d40  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_6 {
// src: PC_PDB_2019 0x1425d2d40

extern "C" const void* const std_Func_impl_vftable_lambda_f0b55f18;

struct _Func_base {
    ~_Func_base();
};

struct Lambda_f0b55f18912cae1fd1caa24112611e2d {
    void* m_this;
    std::function<void(int, unsigned long long, const void*)> m_callback;
};

struct _Func_impl : _Func_base {
    const void* _Vptr;
    Lambda_f0b55f18912cae1fd1caa24112611e2d _Callee;

    _Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc);
};

_Func_impl::_Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& _Val, void* _Ax)
    : _Vptr(&std_Func_impl_vftable_lambda_f0b55f18), _Callee(_Val)
{
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_BSCreationClubManager_6

// @f4 0x1425d31e0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcCreationInfo.h:161
namespace ns_bnet_UgcCreationInfo_ctor_BSCreationClubManager {
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void *);
extern const char *bnet_LanguageEnumToString(int language);

namespace bnet {
enum Platform : int;
namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  void deallocate(T *, size_t);
  T *allocate(size_t);
};
namespace _detail {
template <class T, int Capacity, int Dynamic, int Validate, class Alloc>
class FixedString {
  std::vector<T, Alloc> m_dynamicBuffer;
  size_t m_length;
  T m_buffer[Capacity];
  void Append(const T *);

public:
  FixedString() : m_length(0) {
    m_buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(&m_dynamicBuffer);
    m_dynamicBuffer.clear();
  }
  FixedString(const T *value) : m_length(0) {
    m_buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(&m_dynamicBuffer);
    m_dynamicBuffer.clear();
    Append(value);
  }
};
} // namespace _detail
template <int N, int D = 1, int V = 1, class A = StdAllocator<char>>
class FixedString : public _detail::FixedString<char, N, D, V, A> {
  typedef _detail::FixedString<char, N, D, V, A> Base;

public:
  FixedString() {}
  FixedString(const char *s) : Base(s) {}
};
template <class T, int N, int Dynamic = 1, class A = StdAllocator<T>>
class FixedVector : private std::vector<T, A> {
  size_t m_size;
  unsigned char m_buffer[sizeof(T) * N];
  void CopyStaticToDynamic(size_t newSize);

public:
  FixedVector() : m_size(0) {}
  ~FixedVector();
  void PushBack(const T &value) {
    if (!this->empty()) {
      this->std::vector<T, A>::push_back(value);
      m_size = this->size();
    } else {
      size_t n = m_size + 1;
      if (n > N) {
        CopyStaticToDynamic(n);
        this->std::vector<T, A>::push_back(value);
        m_size = this->size();
      } else {
        ::new (m_buffer + (n - 1) * sizeof(T)) T(value);
        ++m_size;
      }
    }
  }
};
} // namespace _impl
template <class T, int> struct Optional {
  T m_value;
  bool m_set;
  Optional() : m_set(false) {}
  ~Optional();
};
class UgcCreationInfo {
  _impl::FixedString<128> m_title;
  _impl::FixedString<512, 1, 0> m_description;
  bool m_notesSet;
  _impl::FixedString<256> m_notes;
  _impl::FixedVector<_impl::FixedString<64>, 40> m_categories;
  bool m_langSet;
  _impl::FixedString<50> m_lang;
  bool m_productNameSet;
  _impl::FixedString<128> m_productName;
  _impl::FixedVector<Platform, 10> m_platforms;
  _impl::FixedVector<_impl::FixedString<10>, 16> m_requiredMods;
  _impl::FixedVector<_impl::FixedString<32>, 16> m_requiredDlcs;
  Optional<bool, 1> m_wip, m_cc_isCreationClubContent, m_isBundle;
  _impl::FixedString<96> m_cc_authorEmail;

public:
  UgcCreationInfo(const char *, const char *, Platform);
};

// src: PC_PDB_2019 0x1425d31e0
UgcCreationInfo::UgcCreationInfo(const char *title, const char *description,
                                 Platform platform)
    : m_title(title), m_description(description), m_notesSet(false),
      m_langSet(false), m_lang(bnet_LanguageEnumToString(2)), m_productNameSet(false) {
  m_platforms.PushBack(platform);
}
} // namespace bnet
}   // namespace ns_bnet_UgcCreationInfo_ctor_BSCreationClubManager

// @f4 0x1425d3450
namespace ns_BSCreationClubManager_lambda_0fb5607c_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSCreationClubManager_lambda_0fb5607c_dtor();
};

void ObjectStub::BSCreationClubManager_lambda_0fb5607c_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSCreationClubManager_lambda_0fb5607c_dtor

// @f4 0x1425d34a0
extern "C" void BSCreationClubManager_lambda_f0b55f18_dtor(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}

// @f4 0x1425d34f0
namespace ns_BSPlatform_BSAsyncRequest_dtor_uint {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_uint (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d34f0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void bnet_impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { bnet_impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_uint(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_uint

// @f4 0x1425d3570
namespace ns_BSPlatform_BSAsyncRequest_dtor_BSTArray_BSCreation {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_BSTArray_BSCreation (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d3570)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void bnet_impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { bnet_impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_BSTArray_BSCreation(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_BSTArray_BSCreation

// @f4 0x1425d35f0
namespace ns_BSPlatform_BSAsyncRequest_dtor_BSCreation {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_BSCreation (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d35f0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void bnet_impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { bnet_impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_BSCreation(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_BSCreation

// @f4 0x1425d3670
namespace ns_BSPlatform_BSAsyncRequest_dtor_int {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_int (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d3670)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void bnet_impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { bnet_impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_int(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_int

// @f4 0x1425d36f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_bnet_VCCS_Fulfillment_EntitlementId_BSTArrayHeapAllocator_dtor {
namespace bnet { namespace VCCS { namespace Fulfillment { enum EntitlementId { EntitlementId_dummy }; } } }

struct BSTArrayHeapAllocator_dtor_ : BSTArrayHeapAllocator
{
    ~BSTArrayHeapAllocator_dtor_();
};

struct BSTArrayBase_dtor_ : BSTArrayBase
{
    ~BSTArrayBase_dtor_();
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~BSTArray();
};

// src: PC_PDB_2019 0x1425d36f0
template <>
BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::~BSTArray()
{
    if (data)
    {
        Deallocate();
        size = 0;
    }
}

template class BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_bnet_VCCS_Fulfillment_EntitlementId_BSTArrayHeapAllocator_dtor

// @f4 0x1425d3730  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_Balance {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d3730
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_Balance

// @f4 0x1425d3780  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_Catalog {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d3780
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_Catalog

// @f4 0x1425d37d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_PurchaseResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d37d0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_PurchaseResult

// @f4 0x1425d3820  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_BSCreationClubManager(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425d3830  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d3830
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager

// @f4 0x1425d3880  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_Balance {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d3880
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_Balance

// @f4 0x1425d38d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_Catalog {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d38d0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_Catalog

// @f4 0x1425d3920  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_Wallet_PurchaseResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d3920
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_Wallet_PurchaseResult

// @f4 0x1425d3970  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UgcContent_BSCreationClubManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d3970
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UgcContent_BSCreationClubManager

// @f4 0x1425d39c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UgcCreationResult_BSCreationClubManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d39c0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UgcCreationResult_BSCreationClubManager

// @f4 0x1425d3a10  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UgcListCategoriesResult_BSCreationClubManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d3a10
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425d3a60  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UgcPagedContentListResult_BSCreationClubManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425d3a60
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425d3ab0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo {
void bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo

// @f4 0x1425d3af0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo {
struct CallbackResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo();
};

void CallbackResource::bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo

// @f4 0x1425d3b30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo {
void bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo

// @f4 0x1425d3b70  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_bnet_std_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3bb0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcContent_25_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3bf0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_VCCS_Wallet_Balance_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3c30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_VCCS_Catalog_Item_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3c70  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3cb0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcContent_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3cf0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcCreationResult_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3d30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcListCategoriesResult_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3d70  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcPagedContentListResult_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3db0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_VCCS_Wallet_Balance_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3df0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_VCCS_Catalog_Item_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3e30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d3e70
namespace ns_std_Callable_base_lambda_0fb5607c_0_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_Callable_base_lambda_0fb5607c_0_dtor();
};

void ObjectStub::std_Callable_base_lambda_0fb5607c_0_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_Callable_base_lambda_0fb5607c_0_dtor

// @f4 0x1425d3ec0
extern "C" void std_Callable_base_lambda_f0b55f18_0_dtor(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}

// @f4 0x1425d3f10
namespace ns_std_Callable_obj_lambda_0fb5607c_0_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_Callable_obj_lambda_0fb5607c_0_dtor();
};

void ObjectStub::std_Callable_obj_lambda_0fb5607c_0_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_Callable_obj_lambda_0fb5607c_0_dtor

// @f4 0x1425d3f60
extern "C" void std_Callable_obj_lambda_f0b55f18_0_dtor(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}

// @f4 0x1425d3fb0  VC/functional:148
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char std_Func_base_vftable_BSTArray_uint[];
}

void std_Func_base_dtor_uint(void* self)
{
    *(void**)self = std_Func_base_vftable_BSTArray_uint;
}

// @f4 0x1425d3fc0  VC/functional:148
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char std_Func_base_vftable_BSPlatform_BNetResult_uint64_20[];
}

void std_Func_base_dtor_BSTArray_BSCreation(void* self)
{
    *(void**)self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;
}

// @f4 0x1425d3fd0  VC/functional:148
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char std_Func_base_vftable_BSPlatform_BNetResult_uint64_18[];
}

void std_Func_base_dtor_BSPlatform_BSCreation(void* self)
{
    *(void**)self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_18;
}

// @f4 0x1425d3fe0  VC/functional:148
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char std_Func_base_vftable_BSPlatform_BNetResult_uint64_19[];
}

void std_Func_base_dtor_BSPlatform_int(void* self)
{
    *(void**)self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_19;
}

// @f4 0x1425d3ff0  VC/functional:239
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char std_Func_base_vftable_BSPlatform_BNetResult_uint64_18[];
}

void std_Func_impl_dtor_lambda_0334f482(void* self)
{
    *(void**)self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_18;
}

// @f4 0x1425d4000  VC/functional:239
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
}

void std_Func_impl_dtor_lambda_07bd1a2a(void* self)
{
    *(void**)self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
}

// @f4 0x1425d4010  VC/functional:239
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
}

void std_Func_impl_dtor_lambda_0bac696f(void* self)
{
    *(void**)self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
}

// @f4 0x1425d4020  VC/functional:239
namespace ns_std_Func_impl_dtor_lambda_0fb5607c {
extern "C" void* std_Func_impl_vftable_lambda_0fb5607c;
extern "C" void* std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;

struct Cls {
    void* vtable;
    uint8_t unk08[0x18];
    void* unk20;
};

extern "C" void std_Func_impl_dtor_lambda_0fb5607c(Cls* self)
{
    void** rbx = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &std_Func_impl_vftable_lambda_0fb5607c;
    void* rcx = rbx[3];
    if (rcx != nullptr) {
        void** rax = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(__fastcall*)(void*, bool)>(rax[4])(rcx, dl);
        rbx[3] = nullptr;
    }
    rcx = rbx[3];
    if (rcx != nullptr) {
        void** rax = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(__fastcall*)(void*, bool)>(rax[4])(rcx, dl);
        rbx[3] = nullptr;
    }
    self->vtable = &std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;
}
}   // namespace ns_std_Func_impl_dtor_lambda_0fb5607c

// @f4 0x1425d4170  VC/functional:239
namespace ns_std_Func_impl_dtor_uint {
extern "C" void* std_Func_impl_vftable_lambda_f0b55f18;
extern "C" void* std_Func_base_vftable_BSTArray_uint;

struct Cls {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
};

extern "C" void std_Func_impl_dtor_uint(Cls* self)
{
    void* rbx = reinterpret_cast<uint8_t*>(self) + 0x10;
    self->vtable = &std_Func_impl_vftable_lambda_f0b55f18;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(rcx, dl);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18) = nullptr;
    }
    rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        bool dl = (rcx != rbx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(rcx, dl);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x18) = nullptr;
    }
    self->vtable = &std_Func_base_vftable_BSTArray_uint;
}
}   // namespace ns_std_Func_impl_dtor_uint

// @f4 0x1425d41f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:78
namespace ns_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_operator_assign {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer& bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_operator_assign(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_96(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_96); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_operator_assign(const char* ptr)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_96(ptr);
	return *this;
}
}   // namespace ns_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x1425d4240  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:146
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_96 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer& bnet_impl_detail_FixedString_operator_assign_char_96(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_96(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_96); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_detail_FixedString_operator_assign_char_96(const char* other)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_96(other);
	return *this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_96

// @f4 0x1425d4290  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_Balance_operator_assign {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* other)
{
    const CallbackOwnedPointer::Release sourceRelease = other->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = other->object;
    other->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = other->release;
    other->object = previous;
    if (release) {
        release(previous);
    }
    other->object = nullptr;
    return destination;
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_Balance_operator_assign

// @f4 0x1425d4300  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
struct Resource;
typedef void (*ResourceRelease)(Resource*);

struct OwnedResource
{
    Resource* resource;
    ResourceRelease release;

    OwnedResource& bnet_UniquePtr_bnet_VCCS_Catalog_Item_operator_assign(OwnedResource&& replacement);
};

OwnedResource& OwnedResource::bnet_UniquePtr_bnet_VCCS_Catalog_Item_operator_assign(OwnedResource&& replacement)
{
    ResourceRelease incomingRelease = replacement.release;
    ResourceRelease oldRelease = release;
    release = incomingRelease;
    replacement.release = oldRelease;

    Resource* incomingResource = replacement.resource;
    Resource* previous = resource;
    resource = incomingResource;
    ResourceRelease releasePrevious = replacement.release;
    replacement.resource = previous;
    if (releasePrevious)
        releasePrevious(previous);
    replacement.resource = 0;
    return *this;
}

// @f4 0x1425d4370  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_operator_assign {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* other)
{
    const CallbackOwnedPointer::Release sourceRelease = other->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = other->object;
    other->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = other->release;
    other->object = previous;
    if (release) {
        release(previous);
    }
    other->object = nullptr;
    return destination;
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_operator_assign

// @f4 0x1425d4470  VC/functional:516
namespace ns_std_Func_class_operator_call_BSTArray_uint {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call(); }

struct FuncImpl {
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call(uint32_t* a, void** b);
};

struct Holder {
    char pad[0x18];
    FuncImpl* impl;
};

void std_Func_class_operator_call_BSTArray_uint(Holder* self, uint32_t _Vx0, void* _Vx1) {
    if (!self->impl)
        std::_Xbad_function_call();
    self->impl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSTArray_uint

// @f4 0x1425d44b0  VC/functional:516
namespace ns_std_Func_class_operator_call_BSTArray_BSCreation {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call(void* apA, void* apB);
};

void std_Func_class_operator_call_BSTArray_BSCreation(char* apThis, int _Vx0, void* _Vx1)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSTArray_BSCreation

// @f4 0x1425d44f0  VC/functional:516
namespace ns_std_Func_class_operator_call_BSPlatform_BSCreation {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call(void* apA, void* apB);
};

void std_Func_class_operator_call_BSPlatform_BSCreation(char* apThis, int _Vx0, void* _Vx1)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSPlatform_BSCreation

// @f4 0x1425d4530  VC/functional:516
namespace ns_std_Func_class_operator_call_BSPlatform_int {
// The callable behind a std::function: slot 2 invokes it with each argument by reference.
struct Callable
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call(uint32_t& a, void*& b, uint32_t& c); // slot 2
};

struct Function
{
    void std_Func_class_operator_call_BSPlatform_int(uint32_t a, void* b, uint32_t c);

    uint8_t             _Copy[0x18];
    Callable* impl; // 0x18
};

// std::function call operator: throws bad_function_call when empty.
void Function::std_Func_class_operator_call_BSPlatform_int(uint32_t _Vx0, void* _Vx1, uint32_t _Vx2)
{
    if (!impl)
    {
        std::_Xbad_function_call();
    }
    impl->_Do_call(_Vx0, _Vx1, _Vx2);
}
}   // namespace ns_std_Func_class_operator_call_BSPlatform_int

// @f4 0x1425d4570
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ManagedObject;
void BSPlatform_BSAsyncRequest_dtor_uint(ManagedObject* function);

struct ManagedObject
{
    ManagedObject* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray(uint32_t deletionFlags);
};

ManagedObject* ManagedObject::BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray(uint32_t deletionFlags)
{
    BSPlatform_BSAsyncRequest_dtor_uint(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray

// @f4 0x1425d45d0
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray_BSCreation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSTArray_BSCreation(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray_BSCreation(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSTArray_BSCreation(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray_BSCreation

// @f4 0x1425d4630
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSCreation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSCreation(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSCreation(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSCreation(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSCreation

// @f4 0x1425d4690
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_int(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_int(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_int(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_int

// @f4 0x1425d46f0
namespace ns_bnet_Callback_scalar_deleting_dtor_Balance {
// src: PC_PDB_2019 0x1425d46f0

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool flag);

// src: modding community (bnet callback layout)
struct Callback {
    void* vtable;
    uint8_t pad[0x10];
    void* result;
    void* destructor;
};

extern "C" uint8_t bnet_Callback_vftable_Balance[];
extern "C" uint8_t bnet_BaseCallback_vftable[];

Callback* Destroy(Callback* self, uint32_t doDelete) try {
        self->vtable = bnet_Callback_vftable_Balance;
        void (*dtor)(void*) = (void (*)(void*))self->destructor;
        if (dtor) dtor(self->result);
        self->result = 0;
        self->vtable = bnet_BaseCallback_vftable;
        if (doDelete & 1) {
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
        }
    return self;
} catch (...) { self->result = 0; throw; }
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_Balance

// @f4 0x1425d4780
namespace ns_bnet_Callback_scalar_deleting_dtor_Catalog {
// src: PC_PDB_2019 0x1425d4780

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool flag);

// src: modding community (bnet callback layout)
struct Callback {
    void* vtable;
    uint8_t pad[0x10];
    void* result;
    void* destructor;
};

extern "C" uint8_t bnet_Callback_vftable_Catalog[];
extern "C" uint8_t bnet_BaseCallback_vftable[];

Callback* bnet_Callback_scalar_deleting_dtor_Catalog(Callback* self, uint32_t doDelete) try {
        self->vtable = bnet_Callback_vftable_Catalog;
        void (*dtor)(void*) = (void (*)(void*))self->destructor;
        if (dtor) dtor(self->result);
        self->result = 0;
        self->vtable = bnet_BaseCallback_vftable;
        if (doDelete & 1) {
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
        }
    return self;
} catch (...) { self->result = 0; throw; }
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_Catalog

// @f4 0x1425d4810
namespace ns_bnet_Callback_scalar_deleting_dtor_PurchaseResult {
// src: PC_PDB_2019 0x1425d4810

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool flag);

// src: modding community (bnet callback layout)
struct Callback {
    void* vtable;
    uint8_t pad[0x10];
    void* result;
    void* destructor;
};

extern "C" uint8_t bnet_Callback_vftable_PurchaseResult[];
extern "C" uint8_t bnet_BaseCallback_vftable[];

Callback* bnet_Callback_scalar_deleting_dtor_Wallet(Callback* self, uint32_t doDelete) try {
        self->vtable = bnet_Callback_vftable_PurchaseResult;
        void (*dtor)(void*) = (void (*)(void*))self->destructor;
        if (dtor) dtor(self->result);
        self->result = 0;
        self->vtable = bnet_BaseCallback_vftable;
        if (doDelete & 1) {
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
        }
    return self;
} catch (...) { self->result = 0; throw; }
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_PurchaseResult

// @f4 0x1425d48a0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_BSCreationClubManager {
// The event sink's virtual table.
extern const void* const bnet_BaseCallback_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* bnet_CallbackBind_scalar_deleting_dtor_BSCreationClubManager(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = bnet_BaseCallback_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_BSCreationClubManager

// @f4 0x1425d48f0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BSCreationClubManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d48f0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BSCreationClubManager

// @f4 0x1425d4980
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Balance {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4980
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Balance

// @f4 0x1425d4a10
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Catalog {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4a10
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Catalog

// @f4 0x1425d4aa0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Wallet_PurchaseResult {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4aa0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Wallet_PurchaseResult

// @f4 0x1425d4b30
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcContent_BSCreationClubManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4b30
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcContent_BSCreationClubManager

// @f4 0x1425d4bc0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcCreationResult_BSCreationClubManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4bc0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcCreationResult_BSCreationClubManager

// @f4 0x1425d4c50
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcListCategoriesResult_BSCreationClubManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4c50
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425d4ce0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcPagedContentListResult_BSCreationClubManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425d4ce0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425d4d70
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BSTArray {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSTArray_uint[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BSTArray(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSTArray_uint;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BSTArray

// @f4 0x1425d4dc0
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreationClubManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_20[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreationClubManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreationClubManager

// @f4 0x1425d4e10
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSCreation_BSCreationClubManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_18[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSCreation_BSCreationClubManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_18;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSCreation_BSCreationClubManager

// @f4 0x1425d4e60
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_int_BSCreationClubManager {
struct MemoryManager;

struct PlatformResultCallbackBase
{
    const void* vtable;
};

extern const void* std_Func_base_vftable_BSPlatform_BNetResult_uint64_19[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

PlatformResultCallbackBase* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_int_BSCreationClubManager(PlatformResultCallbackBase* handler, uint32_t destructionFlags)
{
    handler->vtable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_19;
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, handler, false);
    }
    return handler;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_int_BSCreationClubManager

// @f4 0x1425d4eb0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0334f482 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_18[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_0334f482(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_18;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0334f482

// @f4 0x1425d4f00
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_07bd1a2a {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_07bd1a2a(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_07bd1a2a

// @f4 0x1425d4f50
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0bac696f {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_0bac696f(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0bac696f

// @f4 0x1425d4fa0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0fb5607c {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// The stored callable of a std::function, as far as this function uses it.
struct FunctionImpl
{
    void  std_Func_impl_dtor_lambda_0fb5607c(); // destructor
    void* std_Func_impl_scalar_deleting_dtor_lambda_0fb5607c(uint32_t flags);
};

// The deleting destructor, written out by hand.
void* FunctionImpl::std_Func_impl_scalar_deleting_dtor_lambda_0fb5607c(uint32_t flags)
{
    std_Func_impl_dtor_lambda_0fb5607c();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0fb5607c

// @f4 0x1425d5000
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_19d063ef {
struct MemoryManager;
struct CallbackDispatch;

struct CreationResultsCallback
{
    const CallbackDispatch* dispatch;
};

extern const CallbackDispatch std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CreationResultsCallback* std_Func_impl_scalar_deleting_dtor_lambda_19d063ef(CreationResultsCallback* callback, uint32_t flags)
{
    callback->dispatch = &std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callback, false);
    }
    return callback;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_19d063ef

// @f4 0x1425d5050
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4af6dde3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_20[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_4af6dde3(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4af6dde3

// @f4 0x1425d50a0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_5168267b {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSPlatform_BNetResult_uint64_20[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_5168267b(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_5168267b(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_5168267b

// @f4 0x1425d50f0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_5e1d7808 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_12[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_5e1d7808(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_12;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_5e1d7808

// @f4 0x1425d5140
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_686312c7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_686312c7(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_686312c7

// @f4 0x1425d5190
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_72b2a867 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_20[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_72b2a867(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_72b2a867

// @f4 0x1425d51e0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_7f629fda {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_7f629fda(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_7f629fda(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_7f629fda

// @f4 0x1425d5230
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_95f5adb3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_95f5adb3(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_95f5adb3

// @f4 0x1425d5280
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a48f425a {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_a48f425a(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a48f425a

// @f4 0x1425d52d0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a4dff8ae {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_a4dff8ae(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a4dff8ae

// @f4 0x1425d5320
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a9ebd384 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_a9ebd384(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a9ebd384

// @f4 0x1425d5370
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ac270bf7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_15[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_ac270bf7(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_15;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ac270bf7

// @f4 0x1425d53c0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d0a2a575 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_20[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_d0a2a575(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_20;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d0a2a575

// @f4 0x1425d5410
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_e3889e3f {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSPlatform_BNetResult_uint64_19[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_e3889e3f(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_e3889e3f(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_19;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_e3889e3f

// @f4 0x1425d5460
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f0b55f18 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void std_Func_impl_dtor_uint(void*, int);

void* std_Func_impl_scalar_deleting_dtor_lambda_f0b55f18(void* apArg1, int apArg2)
{
    std_Func_impl_dtor_uint(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f0b55f18

// @f4 0x1425d54c0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fe01bf3e {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSTArray_uint[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_fe01bf3e(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSTArray_uint;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fe01bf3e

// @f4 0x1425d5510  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Add_BSCreationClubManager {
template <class T, int N, class Policy>
class BSStringT {
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSPlatform {
    typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

    class BNetImage {
        String uiUnknown00;
        uint64_t uiUnknown10;
    };

    enum BNetPlatform : int;

    class BSCreation {
    public:
        BSCreation(const BSCreation&);
    private:
        bool bIsBrief;
        bool bIsOwned;
        bool bIsBundle;
        String sTitle;
        String sDescription;
        String sAuthorName;
        String sAuthorEmail;
        BNetImage PreviewImage;
        uint8_t pad_DetailedImages[0x18];
        BNetPlatform Platform;
        uint8_t pad_Categories[0x18];
        String sContentId;
        int iContentId;
        int iEntitlementId;
        String sCatalogItemId;
        bool bIsPublished;
        bool bIsPublic;
        String sLastUpdated;
        int iProjectId;
        int iBranchId;
        int iVersion;
        uint64_t uiFileSize;
        bool bOnSale;
        unsigned int uiPriceId;
        uint64_t uiOriginalPrice;
        uint64_t uiCurrentPrice;
    };
}

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// Hands the array's allocator to the untyped base for the length of one call.
struct HeapFunctor {
    HeapFunctor(BSTArrayHeapAllocator* apAllocator) : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(apAllocator) {}
    ~HeapFunctor() { vtable = BSTArrayBase_IAllocatorFunctor_vftable; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


unsigned int BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Add_BSCreationClubManager(BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>* array, BSPlatform::BSCreation&& amValue)
{
    unsigned int index;
    {
        HeapFunctor functor(array);
        index = array->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), array->capacity, sizeof(BSPlatform::BSCreation));
    }
    BSPlatform::BSCreation* ploc = static_cast<BSPlatform::BSCreation*>(array->data) + index;
    new (ploc) BSPlatform::BSCreation(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSPlatform_BSCreation_BSTArrayHeapAllocator_Add_BSCreationClubManager

// @f4 0x1425d55a0  bscore/BSTArray.inl:602
namespace ns_BSTArray_bnet_VCCS_Fulfillment_EntitlementId_BSTArrayHeapAllocator_Add {
// src: PDB 1.10.155

namespace bnet { namespace VCCS { namespace Fulfillment { enum EntitlementId : uint64_t { kNone = 0 }; }}}

extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct LocalFunctor {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor(BSTArrayHeapAllocator* a) : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(bnet::VCCS::Fulfillment::EntitlementId&& item);
};

template <>
uint32_t BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::Add(bnet::VCCS::Fulfillment::EntitlementId&& amValue) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(bnet::VCCS::Fulfillment::EntitlementId));
    }
    ::new (static_cast<bnet::VCCS::Fulfillment::EntitlementId*>(data) + idx) bnet::VCCS::Fulfillment::EntitlementId(amValue);
    return idx;
}
}   // namespace ns_BSTArray_bnet_VCCS_Fulfillment_EntitlementId_BSTArrayHeapAllocator_Add

// @f4 0x1425d5610  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_bnet {
// unsigned int BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::AddUninitialized()
// src: PC_PDB_2019 0x1425d5610

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor() { functor.allocator = 0; }
};

struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t BSTArray_AddUninitialized_bnet();
};

uint32_t Array::BSTArray_AddUninitialized_bnet()
{
    Functor f(&allocator);
    return base.AddUninitialized(f.functor, allocator.capacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_bnet

// @f4 0x1425d5650  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_Balance {
// src: PC_PDB_2019 0x1425d5650

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_Balance

// @f4 0x1425d56c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_Catalog {
// src: PC_PDB_2019 0x1425d56c0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_Catalog

// @f4 0x1425d5730  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_PurchaseResult {
// src: PC_PDB_2019 0x1425d5730

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_PurchaseResult

// @f4 0x1425d57a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_bnet_std_BSCreationClubManager {
// The assertion dispatcher.  src: reasoned name
extern "C" bool bnet_impl_OnAssertFail(const char* aExpression, const char* aMessage,
                              const char* aFile, unsigned int aLine);

// Assertion strings and the source file name.
// src: strings in the executable
extern "C" char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];  // file path
extern "C" char str_OperationId_not_set[];  // "OperationId not set."
extern "C" char str_this_GetOperationId_INVALID_OPERATION_ID[];  // "this->GetOperationId() != INVALID_OPERATION_ID"

// The callback signature.  src: reasoned name
typedef int (*DispatchFn)(void* aContext, void* aOperationId, void* aRequest,
                          void* aCallback, void* aState);

// The network operation record.
// src: reasoned name
struct NetObject
{
    char pad0[0x08];
    void* m_pOperationId;   // +0x08
    char pad10[0x01];
    char m_request[0x07];   // +0x11
    void* m_pCallback;      // +0x18
    char m_state[0x08];     // +0x20
    char pad28[0x420];
    void* m_pContext;       // +0x448
    DispatchFn m_pfnDispatch;  // +0x450
};

// Fails the operation-id assertion and dispatches the request.
// src: reasoned name
void bnet_CallbackBind_Call_BSCreationClubManager(NetObject* self)
{
    if (self->m_pOperationId == (void*)-1)
    {
        if (bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3C))
            __debugbreak();
    }

    self->m_pfnDispatch(self->m_pContext, self->m_pOperationId, self->m_request,
                        self->m_pCallback, self->m_state);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_BSCreationClubManager

// @f4 0x1425d5800  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}


struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425d5800
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager

// @f4 0x1425d58c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_Balance {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425d58c0
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_Balance

// @f4 0x1425d5980  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_Catalog {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425d5980
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_Catalog

// @f4 0x1425d5a40  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_Wallet_PurchaseResult {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425d5a40
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_Wallet_PurchaseResult

// @f4 0x1425d5b00  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UgcContent_BSCreationClubManager {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425d5b00
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_UgcContent_BSCreationClubManager

// @f4 0x1425d5bc0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UgcCreationResult_BSCreationClubManager {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425d5bc0
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_UgcCreationResult_BSCreationClubManager

// @f4 0x1425d5c80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UgcListCategoriesResult_BSCreationClubManager {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425d5c80
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425d5d40  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UgcPagedContentListResult_BSCreationClubManager {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425d5d40
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425d5e00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bnet_VCCS_Fulfillment_EntitlementId_BSTArrayHeapAllocator_Clear {
struct Bnet_VCCS_Fulfillment_EntitlementId;  // bnet::VCCS::Fulfillment::EntitlementId

// BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>
struct Bnet_VCCS_Fulfillment_EntitlementIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Bnet_VCCS_Fulfillment_EntitlementIdArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_bnet_VCCS_Fulfillment_EntitlementId_BSTArrayHeapAllocator_Clear

// @f4 0x1425d5e30  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_bnet_std_BSCreationClubManager {
class LocalCallbackBind;

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_bnet_std_BSCreationClubManager(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5e30.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PC_PDB_2019 0x1425d5e30
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSCreationClubManager(bnet_CallbackFactory_Create_bnet_std_BSCreationClubManager(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_BSCreationClubManager

// @f4 0x1425d5e90  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5e90.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent Clone() const;
};

// src: PC_PDB_2019 0x1425d5e90
bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager

// @f4 0x1425d5ef0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_Balance {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_3(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5ef0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x1425d5ef0
bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_3(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_Balance

// @f4 0x1425d5f50  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_Catalog {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_5(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_VCCS_Catalog_Item_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5f50.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x1425d5f50
bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_VCCS_Catalog_Item_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_5(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_Catalog

// @f4 0x1425d5fb0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_Wallet_PurchaseResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_7(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d5fb0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x1425d5fb0
bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_7(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_Wallet_PurchaseResult

// @f4 0x1425d6010  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UgcContent_BSCreationClubManager {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x1425d6010
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::Clone() const;

}
}   // namespace ns_bnet_CallbackBind_Clone_UgcContent_BSCreationClubManager

// @f4 0x1425d6070  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UgcCreationResult_BSCreationClubManager {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x1425d6070
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::Clone() const;

}
}   // namespace ns_bnet_CallbackBind_Clone_UgcCreationResult_BSCreationClubManager

// @f4 0x1425d60d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UgcListCategoriesResult_BSCreationClubManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_13(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d60d0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x1425d60d0
bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_13(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425d6130  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UgcPagedContentListResult_BSCreationClubManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_15(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d6130.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x1425d6130
bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_15(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425d61c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockN {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* bnet_Callback_GetError_Balance(OwnedBlockN* self)
{
    return self->unk28;
}

// @f4 0x1425d61d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockO {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* bnet_Callback_GetError_Catalog(OwnedBlockO* self)
{
    return self->unk28;
}

// @f4 0x1425d61e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
struct CallbackView
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

void *bnet_Callback_GetError_PurchaseResult(const CallbackView *callback)
{
    return callback->value;
}

// @f4 0x1425d61f0  bscore/BSTArray.inl:519
namespace ns_BSTArray_GetFirst_bnet {
struct Holder {
    void *unk000;   // +0x00
};

void *BSTArray_GetFirst_bnet(Holder *self)
{
    return self->unk000;
}
}   // namespace ns_BSTArray_GetFirst_bnet

// @f4 0x1425d6200  sdk/bethesdanet/bnet-sdk-cpp/include/vccs/catalog/catalogtype.h:131
// A two-pointer cursor handed back to the caller.
struct Cursor
{
    void* first;
    void* second;
};

// A large owner object: a current entry pointer at 0x3BF0, a limit at 0x3BF8,
// a value pointer at 0x3C08 and an inline sentinel at 0x3C10.
class CursorOwner;

// Builds a cursor: the first field is the current entry, or the inline
// sentinel when the current entry is the end marker.
Cursor* bnet_VCCS_Catalog_Item_GetFulfillments(CursorOwner* self, Cursor* out)
{
    unsigned char* base = (unsigned char*)self;
    void* current = *(void**)(base + 0x3BF0);
    void* value = *(void**)(base + 0x3C08);
    if (current == *(void**)(base + 0x3BF8))
        current = base + 0x3C10;
    out->first = current;
    out->second = value;
    return out;
}

// @f4 0x1425d6230  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_Balance(void** block)
{
    return block[1];
}

// @f4 0x1425d6240  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_Catalog_Item(void** block)
{
    return block[1];
}

// @f4 0x1425d6250  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_PurchaseResult(void** block)
{
    return block[1];
}

// @f4 0x1425d6260  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:621
namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_BSCreationClubManager {
struct Holder;

Holder *bnet_impl_FixedVector_GetRefDynamicBuffer_BSCreationClubManager(Holder *self)
{
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_GetRefDynamicBuffer_BSCreationClubManager

// @f4 0x1425d6270  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:182
namespace ns_bnet_Callback_GetStatus_Balance {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_Balance(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_Balance

// @f4 0x1425d6280  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:182
namespace ns_bnet_Callback_GetStatus_Item {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_Item(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_Item

// @f4 0x1425d6290  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:182
// Returns the address of the member block at +0x30 of an object whose type is not known yet.
void* bnet_Callback_GetStatus_PurchaseResult(void* object)
{
    return static_cast<uint8_t*>(object) + 0x30;
}

// @f4 0x1425d62a0  sdk/bethesdanet/bnet-sdk-cpp/include/vccs/fulfillment/fulfillmenttype.h:119
namespace ns_bnet_VCCS_Fulfillment_Details_GetType {
struct Details {
    char m_pad_0x0[0x238];
    int m_type;
    int GetType();
};

int Details::GetType() { return m_type; }
}   // namespace ns_bnet_VCCS_Fulfillment_Details_GetType

// @f4 0x1425d62b0  sdk/bethesdanet/bnet-sdk-cpp/include/vccs/fulfillment/fulfillmenttype.h:180
namespace ns_bnet_VCCS_Fulfillment_Item_GetType {
struct Item {
    char m_pad_0x0[0x270];
    int m_details_m_type;
    int GetType();
};

int Item::GetType() { return m_details_m_type; }
}   // namespace ns_bnet_VCCS_Fulfillment_Item_GetType

// @f4 0x1425d62c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_bnet {
// bool BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::InitialReserve(unsigned int aiReserveSize)
// src: PC_PDB_2019 0x1425d62c0
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t reserveSize, uint32_t itemSize); // BSTArrayBase::InitialReserve

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor() { functor.allocator = 0; }
};

struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool BSTArray_InitialReserve_bnet(uint32_t reserveSize);
};

bool Array::BSTArray_InitialReserve_bnet(uint32_t aiReserveSize)
{
    Functor f(&allocator);
    return BSTArrayBase_InitialReserve(&base, f.functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_bnet

// @f4 0x1425d6320  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_Balance {
// bnet_Callback_MakePtr_Balance: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Call();
    virtual void BaseClone();
    virtual void GetError();
    virtual Result Clone(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_Balance(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_Balance(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_Balance

// @f4 0x1425d6340  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_Catalog {
// bnet_Callback_MakePtr_Catalog: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Call();
    virtual void BaseClone();
    virtual void GetError();
    virtual Result Clone(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_Catalog(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_Catalog(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_Catalog

// @f4 0x1425d6360  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_PurchaseResult {
// bnet_Callback_MakePtr_PurchaseResult: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Call();
    virtual void BaseClone();
    virtual void GetError();
    virtual Result Clone(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_PurchaseResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_PurchaseResult(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_PurchaseResult

// @f4 0x1425d6380  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_BSCreationClubManager {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet_std { struct void_t {}; }
namespace bnet {
class HttpResponseInfo;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSCreationClubManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425d6380
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::MakePtr() {
    return bnet::_impl::UniquePtrFactory::StaticCast<LegalCallback>(bnet::CallbackFactory::Create<LegalCallbackBind, LegalCallbackBind>(std::move(*this)));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_BSCreationClubManager

// @f4 0x1425d63e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet_std { struct void_t {}; }
namespace bnet {
class HttpResponseInfo;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

namespace bnet { class UgcContent; }
typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSCreationClubManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425d63e0
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::MakePtr() {
    return bnet::_impl::UniquePtrFactory::StaticCast<LegalCallback>(bnet::CallbackFactory::Create<LegalCallbackBind, LegalCallbackBind>(std::move(*this)));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager

// @f4 0x1425d6440  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_Balance {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_4(LocalCallbackBind& source);
bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d6440.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x1425d6440
bnet_UniquePtr_dtor_VCCS_Wallet_Balance_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_Balance_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_4(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_Balance

// @f4 0x1425d64a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_Catalog {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_6(LocalCallbackBind& source);
bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_VCCS_Catalog_Item_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d64a0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x1425d64a0
bnet_UniquePtr_dtor_VCCS_Catalog_Item_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_VCCS_Catalog_Item_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_6(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_Catalog

// @f4 0x1425d6500  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_Wallet_PurchaseResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8(LocalCallbackBind& source);
bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d6500.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x1425d6500
bnet_UniquePtr_dtor_VCCS_Wallet_PurchaseResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_VCCS_Wallet_PurchaseResult_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_8(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_Wallet_PurchaseResult

// @f4 0x1425d6560  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UgcContent_BSCreationClubManager {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x1425d6560
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::MakePtr();

}
}   // namespace ns_bnet_CallbackBind_MakePtr_UgcContent_BSCreationClubManager

// @f4 0x1425d65c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UgcCreationResult_BSCreationClubManager {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x1425d65c0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::MakePtr();

}
}   // namespace ns_bnet_CallbackBind_MakePtr_UgcCreationResult_BSCreationClubManager

// @f4 0x1425d6620  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UgcListCategoriesResult_BSCreationClubManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_14(LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d6620.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x1425d6620
bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_14(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425d6680  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UgcPagedContentListResult_BSCreationClubManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_16(LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSCreationClubManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d6680.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x1425d6680
bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSCreationClubManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCreationClubManager_16(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425d66e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_Balance {
namespace bnet
{
namespace VCCS { namespace Wallet { struct Balance; } }

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    T* Release() { T* p = m_ptr; m_ptr = 0; return p; }
    Deleter ReleaseDeleter() { Deleter d = m_deleter; m_deleter = 0; return d; }
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class T, class S>
class Callback : public BaseCallback
{
public:
    T&& MoveData();

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

// src: PC_PDB_2019 0x1425d66e0
template <>
UniquePtr<VCCS::Wallet::Balance>&& Callback<UniquePtr<VCCS::Wallet::Balance>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<VCCS::Wallet::Balance> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace ns_bnet_Callback_MoveData_Balance

// @f4 0x1425d6740  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_Catalog {
// src: PC_PDB_2019 0x1425d6740
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_Catalog(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_Catalog

// @f4 0x1425d67a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_PurchaseResult {
// src: PC_PDB_2019 0x1425d67a0
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_Wallet(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_PurchaseResult

// @f4 0x1425d6840  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcCreationInfo.h:117
namespace ns_bnet_UgcCreationInfo_SetCreationClubAuthorEmail {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void bnet_impl_detail_FixedString_Append_char_96(void* self, void* ptr);

struct Cls {
    void* data;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void bnet_UgcCreationInfo_SetCreationClubAuthorEmail(uint8_t* self, void* email)
{
    Cls* sub = reinterpret_cast<Cls*>(self + 0x1ba0);
    void* p = email;
    sub->unk18 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    sub->unk20 = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(sub);
    void* d = sub->data;
    sub->unk08 = d;
    bnet_impl_detail_FixedString_Append_char_96(sub, p);
}
}   // namespace ns_bnet_UgcCreationInfo_SetCreationClubAuthorEmail

// @f4 0x1425d6890  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcCreationInfo.h:114
namespace ns_bnet_UgcCreationInfo_SetCreationClubContent {
// bnet_UgcCreationInfo_SetCreationClubContent: 47 bytes.
// Lazy byte slot setter: the object carries a two-byte slot (value
// plus an initialized flag) at offset 0x1b9a. Once the slot has been
// initialized, the byte is written through the pointer the resolver
// bnet_detail_Optional_bool_GetRefData_BSModsManager returns for the slot; on first use the value and
// the flag are stored directly. Only the slot is modelled; the
// shared headers do not define the enclosing class yet.

struct UgcCreationInfo
{
    char reserved[0x1b9a];
    unsigned char m_cc_isCreationClubContent_m_data;
    unsigned char m_cc_isCreationClubContent_m_hasData;
    void SetCreationClubContent(bool value);
};

unsigned char* bnet_detail_Optional_bool_GetRefData_BSModsManager(unsigned char* slot);

void UgcCreationInfo::SetCreationClubContent(bool value)
{
    unsigned char* slot = &m_cc_isCreationClubContent_m_data;
    if (slot[1])
    {
        *bnet_detail_Optional_bool_GetRefData_BSModsManager(slot) = value;
    }
    else
    {
        slot[0] = value;
        slot[1] = 1;
    }
}
}   // namespace ns_bnet_UgcCreationInfo_SetCreationClubContent

// @f4 0x1425d68c0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcFilterInfo.h:97
namespace ns_bnet_detail_UgcFilterInfo_SetCreationClubContent {
// bnet_detail_UgcFilterInfo_SetCreationClubContent: 47 bytes.
// Lazy byte slot setter: the object carries a two-byte slot (value
// plus an initialized flag) at offset 0x1250. Once the slot has been
// initialized, the byte is written through the pointer the resolver
// bnet_detail_Optional_bool_GetRefData_BSModsManager returns for the slot; on first use the value and
// the flag are stored directly. Only the slot is modelled; the
// shared headers do not define the enclosing class yet.

struct UgcFilterInfo
{
    char reserved[0x1250];
    unsigned char m_creationClubContent_m_data;
    unsigned char m_creationClubContent_m_hasData;
    void SetCreationClubContent(bool value);
};

unsigned char* bnet_detail_Optional_bool_GetRefData_BSModsManager(unsigned char* slot);

void UgcFilterInfo::SetCreationClubContent(bool creationClubContent)
{
    unsigned char* slot = &m_creationClubContent_m_data;
    if (slot[1])
    {
        *bnet_detail_Optional_bool_GetRefData_BSModsManager(slot) = creationClubContent;
    }
    else
    {
        slot[0] = creationClubContent;
        slot[1] = 1;
    }
}
}   // namespace ns_bnet_detail_UgcFilterInfo_SetCreationClubContent

// @f4 0x1425d68f0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcCreationInfo.h:120
namespace ns_bnet_UgcCreationInfo_SetIsBundle {
// bnet_UgcCreationInfo_SetIsBundle: 47 bytes.
// Lazy byte slot setter: the object carries a two-byte slot (value
// plus an initialized flag) at offset 0x1b9c. Once the slot has been
// initialized, the byte is written through the pointer the resolver
// bnet_detail_Optional_bool_GetRefData_BSModsManager returns for the slot; on first use the value and
// the flag are stored directly. Only the slot is modelled; the
// shared headers do not define the enclosing class yet.

struct UgcCreationInfo
{
    char reserved[0x1b9c];
    unsigned char m_isBundle_m_data;
    unsigned char m_isBundle_m_hasData;
    void SetIsBundle(bool value);
};

unsigned char* bnet_detail_Optional_bool_GetRefData_BSModsManager(unsigned char* slot);

void UgcCreationInfo::SetIsBundle(bool isBundle)
{
    unsigned char* slot = &m_isBundle_m_data;
    if (slot[1])
    {
        *bnet_detail_Optional_bool_GetRefData_BSModsManager(slot) = isBundle;
    }
    else
    {
        slot[0] = isBundle;
        slot[1] = 1;
    }
}
}   // namespace ns_bnet_UgcCreationInfo_SetIsBundle

// @f4 0x1425d6920  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_0334f482 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_0334f482;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_0334f482(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_0334f482(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_0334f482;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_0334f482

// @f4 0x1425d69a0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_07bd1a2a {
extern char std_Func_impl_vftable_lambda_07bd1a2a;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_07bd1a2a(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_07bd1a2a;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_07bd1a2a

// @f4 0x1425d6a10  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_0bac696f {
extern char std_Func_impl_vftable_lambda_0bac696f;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_0bac696f(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_0bac696f;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_0bac696f

// @f4 0x1425d6a80  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_0fb5607c {
// src: PC_PDB_2019 0x1425d6a80

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);   // 0x141b0efd0
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (MemoryManager*)MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);                 // 0x141b0f450
};

namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

// std::function storage as VC2012 lays it out: the local space, then the pointer to the implementation.
struct FuncBase {
    virtual FuncBase* Copy(void* where) = 0;
    virtual void Delete(bool deallocate) = 0;
};

struct FunctionBase {
    FunctionBase() {}
    ~FunctionBase()
    {
        if (impl != 0) {
            impl->Delete(!Local());
            impl = 0;
        }
    }

    void Set(FuncBase* value)
    {
        impl = value;
    }
    bool Local() const
    {
        return impl == (void*)&space;
    }
    void Reset(const FunctionBase& right)
    {
        if (right.impl == 0)
            Set(0);
        else if (right.Local())
            Set(right.impl->Copy((void*)&space));
        else
            Set(right.impl->Copy(0));
    }

    void* space[3];
    FuncBase* impl;
};

struct Function : FunctionBase {
    Function(const Function& right)
    {
        Reset(right);
    }
};

struct Lambda {
    Function next;
    unsigned __int64 value;
};


struct Callable {
    Lambda callee;
};

struct Allocator {
    void* allocate(unsigned __int64 count)
    {
        void* ptr = MemoryManager::GetInstance()->Allocate(count * 0x38, 0, false);
        if (ptr == 0)
            std::_Xbad_alloc();
        return ptr;
    }
};

struct ImplBase {
    ImplBase() {}
    virtual ~ImplBase();
};

struct FuncImpl : ImplBase {
    FuncImpl(Callable&& value, const Allocator& al = Allocator()) : callee(value), alloc(al) {}

    virtual ~FuncImpl();

    Callable callee;
    Allocator alloc;
};

void* std_Func_impl_Copy_lambda_0fb5607c(FuncImpl* self, void* _Where)
{
    if (_Where == 0)
        _Where = self->alloc.allocate(1);
    ::new (_Where) FuncImpl(static_cast<Callable&&>(self->callee));
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_0fb5607c

// @f4 0x1425d6b40  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_19d063ef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_19d063ef;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_19d063ef(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_19d063ef(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_19d063ef;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_19d063ef

// @f4 0x1425d6bc0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_4af6dde3 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_4af6dde3;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_4af6dde3(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_4af6dde3(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_4af6dde3;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_4af6dde3

// @f4 0x1425d6c40  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_5168267b {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_5168267b;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_5168267b(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_5168267b(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_5168267b;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_5168267b

// @f4 0x1425d6cc0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_5e1d7808 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_5e1d7808;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_5e1d7808(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_5e1d7808(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_5e1d7808;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_5e1d7808

// @f4 0x1425d6d40  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_686312c7 {
extern char std_Func_impl_vftable_lambda_686312c7;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_686312c7(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_686312c7;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_686312c7

// @f4 0x1425d6db0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_72b2a867 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_72b2a867;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_72b2a867(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_72b2a867(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_72b2a867;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_72b2a867

// @f4 0x1425d6e30  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_7f629fda {
extern char std_Func_impl_vftable_lambda_7f629fda;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_7f629fda(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_7f629fda;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_7f629fda

// @f4 0x1425d6ea0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_95f5adb3 {
extern char std_Func_impl_vftable_lambda_95f5adb3;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_95f5adb3(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_95f5adb3;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_95f5adb3

// @f4 0x1425d6f10  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_a48f425a {
extern char std_Func_impl_vftable_lambda_a48f425a;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_a48f425a(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_a48f425a;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_a48f425a

// @f4 0x1425d6f80  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_a4dff8ae {
extern char std_Func_impl_vftable_lambda_a4dff8ae;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_a4dff8ae(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_a4dff8ae;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_a4dff8ae

// @f4 0x1425d6ff0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_a9ebd384 {
extern char std_Func_impl_vftable_lambda_a9ebd384;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_a9ebd384(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_a9ebd384;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_a9ebd384

// @f4 0x1425d7060  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ac270bf7 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_ac270bf7;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_ac270bf7(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_ac270bf7(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_ac270bf7;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ac270bf7

// @f4 0x1425d70e0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_d0a2a575 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_d0a2a575;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_d0a2a575(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_d0a2a575(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_d0a2a575;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_d0a2a575

// @f4 0x1425d7160  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_e3889e3f {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char std_Func_impl_vftable_lambda_e3889e3f[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

__int64 MemoryManager_Allocate(__int64, int, int, int);  // MemoryManager::Allocate
void MemoryManager_UpdateInitState(__int64, __int64);  // MemoryManager::UpdateInitState

// A bound functor holds its vftable followed by the captured call arguments.
struct BoundFunctor
{
    __int64 vftable;
    __int64 result;
    __int64 balance;
};

void* std_Func_impl_Copy_lambda_e3889e3f(BoundFunctor* source, void* _Where)
{
    void* dest = _Where;
    if (!dest)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((__int64)(void*)MemoryManager_Instance_cbuffer, (__int64)(void*)&MemoryManager_Instance_uiinitFence);
        dest = (void*)MemoryManager_Allocate((__int64)(void*)MemoryManager_Instance_cbuffer, 0x20, 0, 0);
        if (!dest)
            std::_Xbad_alloc();
    }
    // The vftable identifies this functor implementation.
    *(void**)dest = (void*)std_Func_impl_vftable_lambda_e3889e3f;
    BoundFunctor* target = (BoundFunctor*)dest;
    target->result = source->result;
    target->balance = source->balance;
    return dest;
}
}   // namespace ns_std_Func_impl_Copy_lambda_e3889e3f

// @f4 0x1425d71e0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_f0b55f18 {
// src: RTTI
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
class BSCreationClubManager;
}

template <class T, class Allocator>
class BSTArray;

typedef BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> CreationList;
typedef std::function<void(BSPlatform::BNetResult, uint64_t, const CreationList&)> CreationListCallback;

// src: reasoned name, the type-erased callable and its captures.
struct CallbackImplBase {
    CallbackImplBase() {}
    virtual ~CallbackImplBase();
};

struct CreationClubCallbackImpl : CallbackImplBase {
    virtual ~CreationClubCallbackImpl();

    BSPlatform::BSCreationClubManager* receiver;
    CreationListCallback continuation;
    std::allocator<CreationClubCallbackImpl> allocator;

    inline CreationClubCallbackImpl(const CreationClubCallbackImpl& source,
        const std::allocator<CreationClubCallbackImpl>& allocator)
        : receiver(source.receiver), continuation(source.continuation),
          allocator(allocator)
    {
    }
};

// src: reasoned name, the engine allocation path used by the callback allocator.
inline void* AllocateCallback(size_t size)
{
    void* memory = MemoryManager::Instance().Allocate(size, 0, false);
    if (!memory)
        std::_Xbad_alloc();
    return memory;
}

// src: PC_PDB_2019 0x1425d71e0
CreationClubCallbackImpl* std_Func_impl_Copy_lambda_f0b55f18(const CreationClubCallbackImpl* source, void* _Where)
{
    std::allocator<CreationClubCallbackImpl> allocator(source->allocator);
    if (!_Where)
        _Where = AllocateCallback(sizeof(CreationClubCallbackImpl));

    allocator.construct(static_cast<CreationClubCallbackImpl*>(_Where), *source, allocator);
    return static_cast<CreationClubCallbackImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_f0b55f18

// @f4 0x1425d72b0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_fe01bf3e {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_fe01bf3e;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_fe01bf3e(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_fe01bf3e(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_fe01bf3e;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_fe01bf3e

// @f4 0x1425d7330  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_0334f482 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0334f482...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda0334f482FuncImpl
{
    virtual Lambda0334f482FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0334f482FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0334f482FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0334f482FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_0334f482

// @f4 0x1425d7390  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_07bd1a2a {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_07bd1a2a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda07bd1a2aFuncImpl
{
    virtual Lambda07bd1a2aFuncImpl* _Copy(void* where) = 0;
    virtual Lambda07bd1a2aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda07bd1a2aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda07bd1a2aFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_07bd1a2a

// @f4 0x1425d73f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_0bac696f {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0bac696f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda0bac696fFuncImpl
{
    virtual Lambda0bac696fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0bac696fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0bac696fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0bac696fFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_0bac696f

// @f4 0x1425d7450  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_0fb5607c {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0fb5607c...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda0fb5607cFuncImpl
{
    virtual Lambda0fb5607cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0fb5607cFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0fb5607cFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0fb5607cFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_0fb5607c

// @f4 0x1425d74b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_19d063ef {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_19d063ef...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda19d063efFuncImpl
{
    virtual Lambda19d063efFuncImpl* _Copy(void* where) = 0;
    virtual Lambda19d063efFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda19d063efFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda19d063efFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_19d063ef

// @f4 0x1425d7510  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_4af6dde3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4af6dde3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda4af6dde3FuncImpl
{
    virtual Lambda4af6dde3FuncImpl* _Copy(void* where) = 0;
    virtual Lambda4af6dde3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4af6dde3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda4af6dde3FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_4af6dde3

// @f4 0x1425d7570  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_5168267b {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5168267b...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda5168267bFuncImpl
{
    virtual Lambda5168267bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda5168267bFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5168267bFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda5168267bFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_5168267b

// @f4 0x1425d75d0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_5e1d7808 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5e1d7808...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda5e1d7808FuncImpl
{
    virtual Lambda5e1d7808FuncImpl* _Copy(void* where) = 0;
    virtual Lambda5e1d7808FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5e1d7808FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda5e1d7808FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_5e1d7808

// @f4 0x1425d7630  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_686312c7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_686312c7...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda686312c7FuncImpl
{
    virtual Lambda686312c7FuncImpl* _Copy(void* where) = 0;
    virtual Lambda686312c7FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda686312c7FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda686312c7FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_686312c7
