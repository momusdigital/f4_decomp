// Functions of bsplatform/BSBNetAccountManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <utility>
#include <new>
#include "BSTArray_inst.h"
#include <memory>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <vector>
#include <type_traits>
#include <typeinfo>
#include <algorithm>
#include <string.h>
#include <cstdint>
#include <stdio.h>
#include <xutility>
#include "shared/CallbackBase.h"
#include "shared/CallbackMove.h"
#include "shared/CallbackSlot.h"
#include "shared/CallbackStub.h"
#include "shared/ConstructedObject.h"
#include "shared/CountedList.h"
#include "shared/DeleterPtrStub.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/Member10_Object.h"
#include "shared/MovePair.h"
#include "shared/NonscalarPtrIteratorTag.h"
#include "shared/RefStub.h"
#include "shared/SortedRange.h"
#include "shared/bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor.h"
#include "shared/BSStringT.h"
#include "enums/BSPlatform.h"

// @f4 0x1425b3760  bsplatform/BSBNetAccountManager.cpp:628
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_CreateQuickAccountAsync {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Account_QuickCreate[];
extern const char str_empty[];
}

extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);



template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() : Alloc(), BSTArrayBase() {}
    __forceinline ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    const T& operator[](uint32_t i) const { return (this->data)[i]; }
};

extern int32_t bnet_CountryStringToEnum(const char* s);
extern int32_t bnet_LanguageStringToEnum(const char* s);
extern void BSPlatform_BSBNetAccountManager_OnQuickCreate();
extern void bnet_impl_detail_FixedString_Append_char_64(void* fixedStr, const char* s);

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

namespace _impl {
template <class T> class StdAllocator;
}

template <class T, int N>
struct FixedVector {
    T* pBegin;
    T* pEnd;
    T* pCap;
    size_t uiSize;
    T aBuffer[N];

    void bnet_impl_FixedVector_CopyStaticToDynamic_int_16(size_t auiCount);
    void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(const T& arValue);

    __forceinline void push_back(T aValue) {
        if (pBegin != pEnd) {
            std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(aValue);
            uiSize = pEnd - pBegin;
        } else {
            size_t uiNew = uiSize + 1;
            if (uiNew > N) {
                bnet_impl_FixedVector_CopyStaticToDynamic_int_16(uiNew);
                std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(aValue);
                uiSize = pEnd - pBegin;
            } else {
                T* p = &aBuffer[uiNew - 1];
                if (p) {
                    new (p) T(aValue);
                }
                ++uiSize;
            }
        }
    }
};

enum Country {};
enum Language {};

class AccountAuthenticationStatus {
public:
    class System {
    public:
        uint8_t data[0x258];
        System();
        ~System();
    };
};

class AccountQuickCreationInfo {
public:
    uint8_t pad00[0x90];
    FixedStringBuf<64> sUsername;
    FixedVector<int, 16> kLegalDocuments;
    uint64_t unk150;
    uint64_t unk158;

    AccountQuickCreationInfo(const char* apEmail, Country aeCountry, Language aeLanguage, bool abNewsOptIn, bool abCoppa);
    ~AccountQuickCreationInfo();
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct BaseCallback {
    virtual ~BaseCallback() {}
};

// The result and the function that frees it.
struct ResultPtr {
    void* m00;
    void (*m08)(void*);

    ResultPtr() : m00(0), m08(0) {}
    ~ResultPtr() {
        if (m08) {
            m08(m00);
        }
        m00 = 0;
    }
};

struct MidCallback : public BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    ResultPtr m18;
    void* m28;
    bnet::AccountAuthenticationStatus::System aSystems[5];

    MidCallback() : m08((uint64_t)-1), m10(0), m18(), m28(0) {}
    virtual ~MidCallback() {}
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
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct LocalBSStringT {
    const char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    const char* c_str() const { return pString ? pString : str_empty; }
};

struct BSBethesdaPlatform {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t pad0b[0x80 - 0x0b];
    LocalBSStringT sLanguage;
    LocalBSStringT sCountry;
};

class BSBNetAccountInfo {
public:
    LocalBSStringT sEmailAddress;
    LocalBSStringT sUsername;
    bool bNewsOptIn;
    bool bCoppaCompliant;
    bool ValidForQuickCreate() const;
    void GetAcceptedLegalDocuments(BSTArray<int, BSTArrayHeapAllocator>& arDocuments) const;
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Account_QuickCreate(
    const bnet::AccountQuickCreationInfo& arInfo,
    const BSPlatform::BaseCallback& arCallback);

namespace BSPlatform {

struct BSBNetAccountManager {
    BSBethesdaPlatform* pParent;
    int32_t iEntitlementsProductId;
    struct UserPtr {
        void* p;
        void (*pfnDelete)(void*);
        void reset() {
            if (pfnDelete) {
                pfnDelete(p);
            }
            p = 0;
        }
    } upUser;
    uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, LocalFn aCallback);
};

// src: PC_PDB_2019 0x1425b3760
// Drops the current user and requests a quick account creation, registering its completion callback.
uint64_t BSBNetAccountManager::CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, LocalFn aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    upUser.reset();
    if (pParent && pParent->bInitialized && arAccountInfo.ValidForQuickCreate()) {
        bool bCoppaCompliant = arAccountInfo.bCoppaCompliant;
        bool bNewsOptIn = arAccountInfo.bNewsOptIn;
        bnet::AccountQuickCreationInfo accountInfo(
            arAccountInfo.sEmailAddress.c_str(),
            (bnet::Country)bnet_CountryStringToEnum(pParent->sLanguage.c_str()),
            (bnet::Language)bnet_LanguageStringToEnum(pParent->sCountry.c_str()),
            bNewsOptIn,
            bCoppaCompliant);

        const char* pUsername = arAccountInfo.sUsername.pString;
        if (pUsername && *pUsername) {
            accountInfo.sUsername.Clear();
            bnet_impl_detail_FixedString_Append_char_64(&accountInfo.sUsername, pUsername);
        }

        BSTArray<int, BSTArrayHeapAllocator> acceptedDocuments;
        arAccountInfo.GetAcceptedLegalDocuments(acceptedDocuments);
        for (uint32_t i = 0; i < acceptedDocuments.size; ++i) {
            accountInfo.kLegalDocuments.push_back(acceptedDocuments[i]);
        }

        AsyncOp asyncProxy = bnet_Account_QuickCreate(
            accountInfo,
            CallbackBind(this, (void(*)())BSPlatform_BSBNetAccountManager_OnQuickCreate));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pParent, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Account_QuickCreate);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_CreateQuickAccountAsync
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b5bc0  bsplatform/BSBNetAccountManager.cpp:1666
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_GetUnacceptedLegalDocumentsListAsync {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSLegalDocument[];
extern const char str_bnet_Legal_ListUnacceptedLegalDocuments[];
extern const char str_TXT[];
extern const char str_empty[];
}

extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);




extern int32_t bnet_CountryStringToEnum(const char* s);
extern int32_t bnet_LanguageStringToEnum(const char* s);
extern void BSPlatform_BSBNetAccountManager_OnListLegalDocuments();

extern size_t bnet_impl_StringUtil_CodePointLength_char(const char* s);
extern void bnet_impl_detail_FixedString_Append_32_uint64(void* fixedStr, const char* s, size_t len);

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
    __forceinline FixedStringBuf(const char* s) : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
        bnet_impl_detail_FixedString_Append_32_uint64(this, s, bnet_impl_StringUtil_CodePointLength_char(s));
    }
};

template <int N>
struct FixedStringArg {
    FixedStringBuf<N> kString;
    __forceinline FixedStringArg(const char* s) : kString(s) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSLegalDocument;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)> LocalFn;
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
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSLegalDocument; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct LocalBSStringT {
    const char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    const char* c_str() const { return pString ? pString : str_empty; }
};

struct BSBethesdaPlatform {
    uint8_t pad00[0x80];
    LocalBSStringT sLanguage;
    LocalBSStringT sCountry;
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Legal_ListUnacceptedLegalDocuments_DocumentFormat(
    void* pUser,
    int32_t iCountry,
    const bnet::FixedStringArg<32>& arFormat,
    int32_t iLanguage,
    bool bUnacceptedOnly,
    const BSPlatform::BaseCallback& arCallback);

namespace BSPlatform {

struct BSBNetAccountManager {
    BSBethesdaPlatform* pParent;
    int32_t iEntitlementsProductId;
    struct UserPtr { void* p; void* get() const { return p; } } upUser;
    bool IsLoggedIn(bool abCheck) const;
    uint64_t GetUnacceptedLegalDocumentsListAsync(LocalFn aCallback);
};

// src: PC_PDB_2019 0x1425b5bc0
// Requests the legal documents the user has not accepted yet and registers its completion callback.
uint64_t BSBNetAccountManager::GetUnacceptedLegalDocumentsListAsync(LocalFn aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (IsLoggedIn(false)) {
        AsyncOp asyncProxy = bnet_Legal_ListUnacceptedLegalDocuments_DocumentFormat(
            upUser.get(),
            bnet_LanguageStringToEnum(pParent->sCountry.c_str()),
            str_TXT,
            bnet_CountryStringToEnum(pParent->sLanguage.c_str()),
            true,
            CallbackBind(this, (void(*)())BSPlatform_BSBNetAccountManager_OnListLegalDocuments));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pParent, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Legal_ListUnacceptedLegalDocuments);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_GetUnacceptedLegalDocumentsListAsync
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b6ed0  bsplatform/BSBNetAccountManager.cpp:1692
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSBNetAccountManager_OnListLegalDocuments {
// src: PC_PDB_2019 0x1425b6ed0
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

class LegalDocument {
public:
  uint64_t q[0x25];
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

class BSLegalDocument {
public:
  BSLegalDocument(const bnet::LegalDocument& arDocument);
  BSLegalDocument(BSLegalDocument&& arOther);
  ~BSLegalDocument();
  uint64_t q[8];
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

  void push_back(T&& arValue) {
    uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
    T* pElement = static_cast<T*>(this->data) + index;
    new (pElement) T(static_cast<T&&>(arValue));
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

struct DocumentLess {
  bool unused;
};
uint32_t ArrayPartitionRecursive_BSPlatform(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arArray, DocumentLess& arCompare, uint32_t aLow, uint32_t aHigh);
void ArrayQuickSortRecursive_BSPlatform(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arArray, DocumentLess& arCompare, uint32_t aLow, uint32_t aHigh);

class BSBethesdaPlatform {
  friend class BSBNetAccountManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSBNetAccountManager {
private:
  void OnListLegalDocuments(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSBNetAccountManager::OnListLegalDocuments(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >&& aspResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSLegalDocument, BSTArrayHeapAllocator> documentList;
      if (aspResult.get() && result == BNETRESULT_OK) {
        for (bnet::LegalDocument* it = aspResult.get()->begin(); it != aspResult.get()->end(); ++it)
          documentList.push_back(BSLegalDocument(*it));
        DocumentLess compare = DocumentLess();
        uint32_t count = documentList.size;
        if (count > 1) {
          uint32_t high = count - 1;
          if (high != 0) {
            uint32_t pivot = ArrayPartitionRecursive_BSPlatform(documentList, compare, 0, high);
            if (pivot != 0)
              ArrayQuickSortRecursive_BSPlatform(documentList, compare, 0, pivot - 1);
            if (pivot < documentList.size - 1)
              ArrayQuickSortRecursive_BSPlatform(documentList, compare, pivot + 1, high);
          }
        }
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, documentList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnListLegalDocuments
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425b7160  bsplatform/BSBNetAccountManager.cpp:1812
namespace ns_BSPlatform_BSBNetAccountManager_OnAcceptLegalDocument {
namespace bnet {
enum BNetError : unsigned __int64 { kNoError = 0 };
class HttpResponseInfo;
class User;
}

namespace BSPlatform {

enum BNetResult { kResultOk = 0 };

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();
    char pad[0x38];
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    F callback;     // 0x58
};

class BSBNetAccountManager;
class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 aId);
private:
    friend class BSBNetAccountManager;
    BSAsyncRequestBase* GetRequest(unsigned __int64 aId) const;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aId, bnet::BNetError aeError, const bnet::HttpResponseInfo& arInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetAccountManager
{
public:
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    void* upUser;
private:
    void OnAcceptLegalDocument(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

// src: PC_PDB_2019 0x1425b7160
void BSBNetAccountManager::OnAcceptLegalDocument(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest)
    {
        BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >* pTyped =
            dynamic_cast<BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >*>(pRequest);
        if (pTyped)
        {
            BNetResult result = kResultOk;
            if (!abResult || aeErrorCode)
                result = GetBNetResult(aeErrorCode);
            if (pTyped->callback)
                pTyped->callback(result, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnAcceptLegalDocument

// @f4 0x1425b7240  bsplatform/BSBNetAccountManager.cpp:1915
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSBNetAccountManager_OnListEntitlements {
// src: PC_PDB_2019 0x1425b7240
#define BSTARRAY_SPECIAL_MEMBERS

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };
class HttpResponseInfo;

namespace Entitlements {
class Item {
public:
  uint64_t q[0xa3];
};
}

namespace _impl {
template <class T>
class Vector {
public:
  T* begin() { return m_begin; }
  T* end() { return m_end; }

  T* m_begin;
  T* m_end;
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

class BSEntitlement {
public:
  BSEntitlement(const bnet::Entitlements::Item& arItem);
  BSEntitlement(const BSEntitlement& arOther);
  ~BSEntitlement();
  uint64_t q[6];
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
  friend class BSBNetAccountManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSBNetAccountManager {
private:
  void OnListEntitlements(uint64_t aOperationId,
                                  bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >&& aupResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSBNetAccountManager::OnListEntitlements(uint64_t aOperationId,
                                                       bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >&& aspResult,
                                                       bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result = GetBNetResult(aeErrorCode);
      BSTArray<BSEntitlement, BSTArrayHeapAllocator> entitlementsList;
      if (aspResult.get() && result == BNETRESULT_OK) {
        for (bnet::Entitlements::Item* it = aspResult.get()->begin(); it != aspResult.get()->end(); ++it)
          entitlementsList.push_back(BSEntitlement(*it));
      }
      if (pTypedRequest->callback)
        pTypedRequest->callback(result, aOperationId, entitlementsList);
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnListEntitlements
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425b7450  bsplatform/BSBNetAccountManager.cpp:431
namespace ns_BSPlatform_BSBNetAccountManager_LoginSyncCallback {
void BSPlatform_BSBNetAccountManager_LoginSyncCallback(void*, unsigned aeResult, void*, unsigned* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_LoginSyncCallback

// @f4 0x1425b7460  bsplatform/BSBNetAccountManager.cpp:713
namespace ns_BSPlatform_BSBNetAccountManager_CreateQuickAccountSyncCallback {
void BSPlatform_BSBNetAccountManager_CreateQuickAccountSyncCallback(void*, unsigned aeResult, void*, unsigned* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_CreateQuickAccountSyncCallback

// @f4 0x1425b7470  bsplatform/BSBNetAccountManager.cpp:822
namespace ns_BSPlatform_BSBNetAccountManager_IsAccountLinkableSyncCallback {
void BSPlatform_BSBNetAccountManager_IsAccountLinkableSyncCallback(void*, unsigned aeResult, void*, unsigned* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_IsAccountLinkableSyncCallback

// @f4 0x1425b7480  bsplatform/BSBNetAccountManager.cpp:1060
namespace ns_BSPlatform_BSBNetAccountManager_LinkSyncCallback {
void BSPlatform_BSBNetAccountManager_LinkSyncCallback(void*, unsigned aeResult, void*, unsigned* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_LinkSyncCallback

// @f4 0x1425b7490  bsplatform/BSBNetAccountManager.cpp:1258
namespace ns_BSPlatform_BSBNetAccountManager_UnlinkSyncCallback {
void BSPlatform_BSBNetAccountManager_UnlinkSyncCallback(void*, unsigned aeResult, void*, unsigned* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_UnlinkSyncCallback

// @f4 0x1425b74a0  bsplatform/BSBNetAccountManager.cpp:1379
namespace ns_BSPlatform_BSBNetAccountManager_VerifyLinkSyncCallback {
void BSPlatform_BSBNetAccountManager_VerifyLinkSyncCallback(void*, unsigned aeResult, void*, unsigned* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_VerifyLinkSyncCallback

// @f4 0x1425b74b0  bsplatform/BSBNetAccountManager.cpp:1473
namespace ns_BSPlatform_BSBNetAccountManager_RequestCodeSyncCallback {
void BSPlatform_BSBNetAccountManager_RequestCodeSyncCallback(void*, unsigned aeResult, void*, unsigned* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_RequestCodeSyncCallback

// @f4 0x1425b74c0  bsplatform/BSBNetAccountManager.cpp:1579
namespace ns_BSPlatform_BSBNetAccountManager_VerifyCodeSyncCallback {
void BSPlatform_BSBNetAccountManager_VerifyCodeSyncCallback(void*, unsigned aeResult, void*, unsigned* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_VerifyCodeSyncCallback

// @f4 0x1425b74d0  bsplatform/BSBNetAccountManager.cpp:1743
namespace ns_BSPlatform_BSBNetAccountManager_GetLegalDocumentsListSyncCallback {
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSLegalDocument;
typedef BSTArray<BSLegalDocument, BSTArrayHeapAllocator> DocumentArray;

class BSBNetAccountManager
{
public:
    void GetLegalDocumentsListSyncCallback(BNetResult result, uint64_t requestId, const DocumentArray& documents,
                       BNetResult* resultOut, DocumentArray* documentsOut);
};

// Completion callback bound by BSBNetAccountManager::GetLegalDocumentsList and GetUnacceptedLegalDocumentsList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSBNetAccountManager::GetLegalDocumentsListSyncCallback(BNetResult aeResult, uint64_t, const DocumentArray& arDocumentList,
                                     BNetResult* apResultOut, DocumentArray* apDocumentListOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
    if (apDocumentListOut && aeResult == kBNetResult_Success)
        arDocumentList.CopyTo(*apDocumentListOut);
}

}
}   // namespace ns_BSPlatform_BSBNetAccountManager_GetLegalDocumentsListSyncCallback

// @f4 0x1425b7500  bsplatform/BSBNetAccountManager.cpp:1851
namespace ns_BSPlatform_BSBNetAccountManager_AcceptLegalDocumentSyncCallback {
void BSPlatform_BSBNetAccountManager_AcceptLegalDocumentSyncCallback(void*, unsigned aeResult, void*, unsigned* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_AcceptLegalDocumentSyncCallback

// @f4 0x1425b7510  bsplatform/BSBNetAccountManager.cpp:1956
namespace ns_BSPlatform_BSBNetAccountManager_GetEntitlementsListSyncCallback {
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSEntitlement;
typedef BSTArray<BSEntitlement, BSTArrayHeapAllocator> EntitlementArray;

class BSBNetAccountManager
{
public:
    void GetEntitlementsListSyncCallback(BNetResult result, uint64_t requestId, const EntitlementArray& entitlements,
                       BNetResult* resultOut, EntitlementArray* entitlementsOut);
};

// Completion callback bound by BSBNetAccountManager::GetEntitlementsList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSBNetAccountManager::GetEntitlementsListSyncCallback(BNetResult aeResult, uint64_t, const EntitlementArray& arEntitlementsList,
                                     BNetResult* apResultOut, EntitlementArray* apEntitlementsListOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
    if (apEntitlementsListOut && aeResult == kBNetResult_Success)
        arEntitlementsList.CopyTo(*apEntitlementsListOut);
}

}
}   // namespace ns_BSPlatform_BSBNetAccountManager_GetEntitlementsListSyncCallback

// @f4 0x1425b7560  bsplatform/BSBNetAccountManager.cpp:471
namespace ns_BSBNetAccountManager_lambda_fb41d256_operator_call {
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void *callback, void *argument, uint32_t mode);

void BSBNetAccountManager_lambda_fb41d256_operator_call(void *object, uint32_t aeResult, void *auiRequestId,
                   void *apEmailAddress, void *apCountryCode) {
  uint32_t *stored = *static_cast<uint32_t **>(object);
  *stored = aeResult;
  if (aeResult == BSPlatform::BNET_SUCCESS) {
    BSStringT_char_1_DynamicMemoryManagementPol_Set(*reinterpret_cast<void **>(static_cast<char *>(object) + 8),
                  apEmailAddress, 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(
        *reinterpret_cast<void **>(static_cast<char *>(object) + 0x10),
        apCountryCode, 0);
  }
}
}   // namespace ns_BSBNetAccountManager_lambda_fb41d256_operator_call

// @f4 0x1425b7b30  VC/functional:673
namespace ns_std_function_ctor_lambda_fb41d256 {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char std_Func_impl_vftable_lambda_fb41d256[];
}
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);

struct Lambda { void* f[3]; };
struct FuncImpl { void* vtbl; void* f[3]; };
struct FuncBase {
    ~FuncBase();

    char pad[0x18];
    FuncImpl* impl;
};

struct FuncClass : FuncBase {
    __forceinline FuncClass(Lambda&& func);
};

// src: PC_PDB_2019 0x1425b7b30
FuncClass::FuncClass(Lambda&& func)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtbl = &std_Func_impl_vftable_lambda_fb41d256;
    impl->f[0] = func.f[0];
    impl->f[1] = func.f[1];
    impl->f[2] = func.f[2];
    this->impl = impl;
}

FuncClass* std_function_ctor_lambda_fb41d256(FuncClass* self, Lambda&& _Func)
{
    self->FuncClass::FuncClass(static_cast<Lambda&&>(_Func));
    return self;
}
}   // namespace ns_std_function_ctor_lambda_fb41d256

// @f4 0x1425b7c70  sdk/bethesdanet/bnet-sdk-cpp/include/ExternalAuthInfo.h:62
namespace ns_bnet_ExternalAuthInfo_ctor_FixedString {
struct ExternalAuthInfo;

struct ExternalAuthInfo
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

extern void* bnet_ExternalAuthInfo_vftable[];
void bnet_impl_detail_FixedString_ctor_char_1024(void*, unsigned __int64);

ExternalAuthInfo* bnet_ExternalAuthInfo_ctor_FixedString(ExternalAuthInfo* apThis, unsigned int scheme, unsigned __int64 payload)
{
	apThis->u8 = (unsigned int)scheme;
	apThis->pVtable = bnet_ExternalAuthInfo_vftable;
	bnet_impl_detail_FixedString_ctor_char_1024(&apThis->k10, payload);
	return apThis;
}
}   // namespace ns_bnet_ExternalAuthInfo_ctor_FixedString

// @f4 0x1425b7fe0  VC/functional:1152
namespace ns_std_Bind_operator_call_BSEntitlement {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_operator_call_BSEntitlement(void** apThis, int* _V0, void** _V1, void* _V2)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *_V0, *_V1, _V2, apThis[2], apThis[1]);
}
}   // namespace ns_std_Bind_operator_call_BSEntitlement

// @f4 0x1425b8010  VC/functional:1152
namespace ns_std_Bind_operator_call_BSLegalDocument {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_operator_call_BSLegalDocument(void** apThis, int* _V0, void** _V1, void* _V2)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *_V0, *_V1, _V2, apThis[2], apThis[1]);
}
}   // namespace ns_std_Bind_operator_call_BSLegalDocument

// @f4 0x1425b80b0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSPlatform {
namespace BSTArrayInternal
{
    // Swaps two elements of auiSize bytes through the caller's scratch buffer.
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiSize);
}

// The string storage policy (empty: the string's fields hold the buffer).  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
template <class CharT, int MaxLen>
struct DynamicMemoryManagementPol
{
};

// The engine's counted string.  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
template <class CharT, int MaxLen, template <class, int> class Policy>
class BSStringT : public Policy<CharT, MaxLen>
{
public:
    CharT* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSPlatform
{
    // One legal document shown at sign-in.  src: PC_PDB_2019 BSPlatform::BSLegalDocument
    class BSLegalDocument
    {
    public:
        enum DocumentType
        {
        };

        int iDocumentId;
        DocumentType eType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
        std::unique_ptr<char[]> upBody;
    };
}

// The sort's ordering of legal documents by type: negative, zero or positive.
// src: reasoned (stands in for the account manager's sort lambda; the code compares eType only)
struct LegalDocumentTypeOrder
{
    int operator()(const BSPlatform::BSLegalDocument& arA, const BSPlatform::BSLegalDocument& arB) const
    {
        if (arA.eType < arB.eType)
            return -1;
        return arA.eType > arB.eType;
    }
};

// Quicksort partition step: the low element is the pivot; elements that order after it move above the
// split point, and the pivot is swapped to its final index, which is returned.
// src: PC_PDB_2019 0x1425b80b0
unsigned int ArrayPartitionRecursive(BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>& arArray,
                                     const LegalDocumentTypeOrder& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char acTemp[sizeof(BSPlatform::BSLegalDocument)];
    const BSPlatform::BSLegalDocument& kPivot = static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[aiLowIndex];
    unsigned int uiLow = aiLowIndex;
    unsigned int uiHigh = aiHighIndex;
    size_t uiStart = aiLowIndex;  // Q14: 64-bit scan start keeps the game's register for it
    while (uiLow < uiHigh)
    {
        // Q14: one element pointer per scan (re-read after each swap) gives the game's block layout
        const BSPlatform::BSLegalDocument* pHigh = static_cast<const BSPlatform::BSLegalDocument*>(arArray.data);
        while (uiLow < uiHigh && arFunctor(pHigh[uiHigh], kPivot) > 0)
            --uiHigh;
        const BSPlatform::BSLegalDocument* pDocuments = static_cast<const BSPlatform::BSLegalDocument*>(arArray.data);
        for (size_t uiScan = uiStart; uiLow < uiHigh && arFunctor(pDocuments[uiScan], kPivot) <= 0; ++uiScan)
            ++uiLow;
        if (uiLow < uiHigh)
        {
            uiStart = uiLow;  // Q14: set before the swap, as the game does
            BSTArrayInternal::SwapElements(&static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[uiLow],
                                           &static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[uiHigh],
                                           acTemp, sizeof(BSPlatform::BSLegalDocument));
        }
    }
    BSTArrayInternal::SwapElements(&static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[aiLowIndex],
                                   &static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[uiHigh],
                                   acTemp, sizeof(BSPlatform::BSLegalDocument));
    return uiHigh;
}
}   // namespace ns_ArrayPartitionRecursive_BSPlatform

// @f4 0x1425b81c0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSPlatform {
unsigned int ArrayPartitionRecursive_BSPlatform(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BSPlatform(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_BSPlatform(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_BSPlatform(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSPlatform

// @f4 0x1425b8250  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSEntitlement {
// src: PC_PDB_2019 0x1425b8250
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::ConstructItems<BSPlatform::BSEntitlement const&>
// (BSPlatform/BSBNetAccountManager.cpp)

template <class T, int N, class Policy>
class BSStringT : public Policy {
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    BSStringT(const BSStringT& o) : pString(0), sLen(0), sMaxLen(0)
    {
        Set(o.pString ? o.pString : "", 0);
    }
    ~BSStringT();
    bool Set(const T* apString, unsigned __int64 auiMaxLen);
};

namespace BSPlatform {
class BSEntitlement {
public:
    enum Status { eNone };
    int iEntitlementId;
    int iMappingId;
    Status eStatus;
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* ploc = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::ConstructItems<const BSPlatform::BSEntitlement&>(unsigned int, unsigned int, const BSPlatform::BSEntitlement&);
}   // namespace ns_BSTArray_ConstructItems_BSEntitlement

// @f4 0x1425b84d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SteamExternalAuthInfo {
extern "C" {
    void bnet_impl_Memory_Deleter_bnet_SteamExternalAuthInfo(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_bnet_SteamExternalAuthInfo(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_bnet_SteamExternalAuthInfo);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SteamExternalAuthInfo

// @f4 0x1425b8530  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_BSBNetAccountManager {
extern "C" {
    void bnet_impl_Memory_Deleter_bnet_std_BSBNetAccountManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_bnet_std_BSBNetAccountManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_bnet_std_BSBNetAccountManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_BSBNetAccountManager

// @f4 0x1425b8590  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSBNetAccountManager {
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
namespace BSPlatform { class BSBNetAccountManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSBNetAccountManager> Bind;

// src: PC_PDB_2019 0x1425b8590
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSBNetAccountManager

// @f4 0x1425b8630  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSBNetAccountManager_2 {
namespace BSPlatform
{
class BSBNetAccountManager;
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

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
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
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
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
typedef CallbackBind<VoidCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8630
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, BoundAccountCallback>(
    BoundAccountCallback&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSBNetAccountManager_2

// @f4 0x1425b86f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_BSBNetAccountManager {
extern "C" {
    void bnet_impl_Memory_Deleter_LegalDocument_BSBNetAccountManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_LegalDocument_BSBNetAccountManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_LegalDocument_BSBNetAccountManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_BSBNetAccountManager

// @f4 0x1425b8750  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425b8750
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_LegalDocument_5;
void bnet_Callback_ctor_LegalDocument(void *dst, const void *src);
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
		bnet_Callback_ctor_LegalDocument(this, &source);
		vtable = &bnet_CallbackBind_vftable_LegalDocument_5;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_LegalDocument_BSBNetAccountManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_LegalDocument_BSBNetAccountManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager

// @f4 0x1425b87f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_2 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_LegalDocument_BSBNetAccountManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_2(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_2(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_LegalDocument_BSBNetAccountManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_2

// @f4 0x1425b8820  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_Vector_Entitlements_Item_BSBNetAccountManager {
extern "C" {
    void bnet_impl_Memory_Deleter_Vector_Entitlements_Item_BSBNetAccountManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_Vector_Entitlements_Item_BSBNetAccountManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_Vector_Entitlements_Item_BSBNetAccountManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Vector_Entitlements_Item_BSBNetAccountManager

// @f4 0x1425b8880  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_3 {
// src: PC_PDB_2019 0x1425b8880
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Vector;
void bnet_Callback_ctor_Vector(void *dst, const void *src);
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
		bnet_Callback_ctor_Vector(this, &source);
		vtable = &bnet_CallbackBind_vftable_Vector;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_Vector_Entitlements_Item_BSBNetAccountManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_3(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_Vector_Entitlements_Item_BSBNetAccountManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_3

// @f4 0x1425b8920  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_Vector_Entitlements_Item_BSBNetAccountManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_Vector_Entitlements_Item_BSBNetAccountManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4

// @f4 0x1425b8950  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_AccountLinkingResult {
extern "C" {
    void bnet_impl_Memory_Deleter_AccountLinkingResult_BSBNetAccountManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_AccountLinkingResult(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_AccountLinkingResult_BSBNetAccountManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_AccountLinkingResult

// @f4 0x1425b89b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_5 {
// src: PC_PDB_2019 0x1425b89b0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_AccountLinkingResult;
void bnet_Callback_ctor_AccountLinkingResult(void *dst, const void *src);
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
		bnet_Callback_ctor_AccountLinkingResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_AccountLinkingResult;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_AccountLinkingResult(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_5(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_AccountLinkingResult(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_5

// @f4 0x1425b8a50  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_6 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_6(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_AccountLinkingResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_6(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_6(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_AccountLinkingResult(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_6

// @f4 0x1425b8a80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_AccountResult {
extern "C" {
    void bnet_impl_Memory_Deleter_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_AccountResult(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_AccountResult

// @f4 0x1425b8ae0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_7 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback
{
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(const CallbackBind& other)
        : Base(other), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8ae0
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, const BoundAccountCallback&>(
    const BoundAccountCallback& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(arg1);
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_7

// @f4 0x1425b8b80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_8 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback
{
public:
    Callback(Callback&& other);
    virtual ~Callback();

private:
    char state[3040];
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

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8b80
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, BoundAccountCallback>(
    BoundAccountCallback&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_8

// @f4 0x1425b8c20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_bool {
extern "C" {
    void bnet_impl_Memory_Deleter_bool(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_bool(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_bool);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bool

// @f4 0x1425b8c80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bool_BSBNetAccountManager {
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
namespace BSPlatform { class BSBNetAccountManager; }

typedef bnet::CallbackBind<bnet::Callback<bool, bnet::HttpResponseInfo>, BSPlatform::BSBNetAccountManager> Bind;

// src: PC_PDB_2019 0x1425b8c80
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bool_BSBNetAccountManager

// @f4 0x1425b8d20  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bool_BSBNetAccountManager_2 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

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

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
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
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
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

typedef Callback<bool, HttpResponseInfo> BoolCallback;
typedef CallbackBind<BoolCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8d20
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, BoundAccountCallback>(
    BoundAccountCallback&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bool_BSBNetAccountManager_2

// @f4 0x1425b8ea0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_LegalDocument {
template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

void bnet_Callback_DefaultData_LegalDocument(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_LegalDocument

// @f4 0x1425b8ef0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_Vector {
// src: PC_PDB_2019 0x1425b8ef0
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

void bnet_Callback_DefaultData_Vector(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_Vector

// @f4 0x1425b8f40  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_AccountLinkingResult {
// src: PC_PDB_2019 0x1425b8f40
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

void bnet_Callback_DefaultData_AccountLinkingResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_AccountLinkingResult

// @f4 0x1425b8f90  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_AccountResult {
namespace bnet {

class AccountResult;
enum AccountAuthenticationStatus { kStatus0 };
enum BNetError { kError0 };

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& rhs)
    {
        auto takenDeleter = rhs.m_deleter;
        rhs.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = rhs.m_ptr;
        rhs.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;           // 0x00
    Deleter m_deleter;  // 0x08
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    template <class T>
    void DefaultData();

    unsigned __int64 m_operationId;     // 0x08
    bool m_dataSet;                     // 0x10
    Data m_data;                        // 0x18
    BNetError m_error;                  // 0x28
    Status m_status;                    // 0x30
};

// src: PC_PDB_2019 0x1425b8f90
template <>
template <>
void Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::DefaultData<UniquePtr<AccountResult> >()
{
    UniquePtr<AccountResult> old;
    old.Take(m_data);
    old.reset();
}

}
}   // namespace ns_bnet_Callback_DefaultData_AccountResult

// @f4 0x1425b8ff0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_bnet_SteamExternalAuthInfo {
class SteamExternalAuthInfo {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_SteamExternalAuthInfo(SteamExternalAuthInfo* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_SteamExternalAuthInfo

// @f4 0x1425b9020  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_LegalDocument {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_LegalDocument(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_LegalDocument

// @f4 0x1425b9050  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_Vector_Entitlements_Item {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_Vector_Entitlements_Item(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_Vector_Entitlements_Item

// @f4 0x1425b9080  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_AccountLinkingResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_AccountLinkingResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_AccountLinkingResult

// @f4 0x1425b90b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_AccountResult_AccountAuthenticationStatus {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_AccountResult_AccountAuthenticationStatus(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_AccountResult_AccountAuthenticationStatus

// @f4 0x1425b90e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_bnet_Callback_bool_bnet_HttpResponseInfo {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_Callback_bool_bnet_HttpResponseInfo(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_Callback_bool_bnet_HttpResponseInfo

// @f4 0x1425b9110  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_bnet_std_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_std_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_std_BSBNetAccountManager

// @f4 0x1425b9140  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_LegalDocument_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_LegalDocument_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_LegalDocument_BSBNetAccountManager

// @f4 0x1425b9170  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_Vector_Entitlements_Item_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_Vector_Entitlements_Item_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_Vector_Entitlements_Item_BSBNetAccountManager

// @f4 0x1425b91a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_AccountLinkingResult_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_AccountLinkingResult_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_AccountLinkingResult_BSBNetAccountManager

// @f4 0x1425b91d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager

// @f4 0x1425b9200  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_bool {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bool(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bool

// @f4 0x1425b9230  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_bnet_SteamExternalAuthInfo {
class SteamExternalAuthInfo {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_SteamExternalAuthInfo(SteamExternalAuthInfo* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_SteamExternalAuthInfo

// @f4 0x1425b9260  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument

// @f4 0x1425b9290  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_Vector_Entitlements_Item {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_Vector_Entitlements_Item(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_Vector_Entitlements_Item

// @f4 0x1425b92c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_AccountLinkingResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_AccountLinkingResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_AccountLinkingResult

// @f4 0x1425b92f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_AccountResult_AccountAuthenticationStatus {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_AccountResult_AccountAuthenticationStatus(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_AccountResult_AccountAuthenticationStatus

// @f4 0x1425b9320  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_bnet_Callback_bool_bnet_HttpResponseInfo {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_Callback_bool_bnet_HttpResponseInfo(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_Callback_bool_bnet_HttpResponseInfo

// @f4 0x1425b9350  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_bnet_std_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_std_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_std_BSBNetAccountManager

// @f4 0x1425b9380  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_LegalDocument_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_LegalDocument_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_LegalDocument_BSBNetAccountManager

// @f4 0x1425b93b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_Vector_Entitlements_Item_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_Vector_Entitlements_Item_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_Vector_Entitlements_Item_BSBNetAccountManager

// @f4 0x1425b93e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_AccountLinkingResult_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_AccountLinkingResult_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_AccountLinkingResult_BSBNetAccountManager

// @f4 0x1425b9410  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager

// @f4 0x1425b9440  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_bool {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bool(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bool

// @f4 0x1425b9470  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_SteamExternalAuthInfo {
// src: PC_PDB_2019 0x1425b9470
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet {

struct ExternalAuthInfo {
    virtual ~ExternalAuthInfo();
protected:
    ExternalAuthInfo(const ExternalAuthInfo& other);
    uint8_t data[0x428];
};

struct SteamExternalAuthInfo : ExternalAuthInfo {
    SteamExternalAuthInfo(const SteamExternalAuthInfo& other) : ExternalAuthInfo(other) {}
    virtual ~SteamExternalAuthInfo();
    static void* operator new(size_t, void* where) throw() { return where; }
    static void operator delete(void*) {}
    static void operator delete(void*, void*) {}
};

namespace _impl {
struct Memory {
    template <class T, class A> static T* New(A arg1);
};

template <>
SteamExternalAuthInfo* Memory::New<SteamExternalAuthInfo, const SteamExternalAuthInfo&>(const SteamExternalAuthInfo& arg1)
{
    SteamExternalAuthInfo* ptr = new (bnet_impl_Memory_s_allocator(0x430)) SteamExternalAuthInfo(arg1);
    return ptr;
}
}
}
}   // namespace ns_bnet_impl_Memory_New_SteamExternalAuthInfo

// @f4 0x1425b94d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSBNetAccountManager {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);  // bnet allocation hook

namespace bnet_std { struct void_t {}; }
namespace BSPlatform { class BSBNetAccountManager; }

namespace bnet
{
	class HttpResponseInfo;

	template <class Result, class Status>
	class Callback
	{
	public:
		Callback(const Callback& other);
		virtual ~Callback();
		uint8_t unk08[0x440];
	};

	template <class Base, class Owner>
	class CallbackBind : public Base
	{
	public:
		virtual ~CallbackBind();
		Owner* m_owner;   // 448
		void* m_method;   // 450
	};

	namespace _impl
	{
		struct Memory
		{
			template <class T, class Arg> static T* New(Arg arg1);
		};

		typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSBNetAccountManager> AccountBind;

		// src: PC_PDB_2019 0x1425b94d0
		template <>
		AccountBind* Memory::New<AccountBind, const AccountBind&>(const AccountBind& arg1)
		{
			void* ptr = bnet_impl_Memory_s_allocator(sizeof(AccountBind));
			return new (ptr) AccountBind(arg1);
		}
	}
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSBNetAccountManager

// @f4 0x1425b9550  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSBNetAccountManager_2 {
namespace BSPlatform
{
class BSBNetAccountManager;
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
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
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
typedef CallbackBind<VoidCallback, BSPlatform::BSBNetAccountManager> BoundModsCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b9550
template <>
BoundModsCallback* Memory::New<BoundModsCallback, BoundModsCallback>(BoundModsCallback&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundModsCallback));
    return ::new (ptr) BoundModsCallback(static_cast<BoundModsCallback&&>(arg1));
}
}
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSBNetAccountManager_2

// @f4 0x1425b95f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425b95f0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_LegalDocument_5;
void bnet_Callback_ctor_LegalDocument(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_LegalDocument(this, &source);
		vtable = &bnet_CallbackBind_vftable_LegalDocument_5;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager

// @f4 0x1425b9670  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_2 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_LegalDocument[];
    extern void* bnet_CallbackBind_vftable_LegalDocument_5[];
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
        : vtbl(bnet_Callback_vftable_LegalDocument), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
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
        vtbl = bnet_CallbackBind_vftable_LegalDocument_5;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_2

// @f4 0x1425b9720  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_3 {
// src: PC_PDB_2019 0x1425b9720
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Vector;
void bnet_Callback_ctor_Vector(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_Vector(this, &source);
		vtable = &bnet_CallbackBind_vftable_Vector;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_3(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_3

// @f4 0x1425b97a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {
namespace Entitlements {
class Item;
}

namespace _impl {
template<class Item>
class Vector;
}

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

typedef Callback<UniquePtr<_impl::Vector<Entitlements::Item> >, HttpResponseInfo> EntitlementCallback;
typedef CallbackBind<EntitlementCallback, BSPlatform::BSBNetAccountManager> BoundEntitlementCallback;
}

bnet::BoundEntitlementCallback* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4(bnet::BoundEntitlementCallback* arg1) {
    return new (std::nothrow) bnet::BoundEntitlementCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4

// @f4 0x1425b9850  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_5 {
// src: PC_PDB_2019 0x1425b9850
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_AccountLinkingResult;
void bnet_Callback_ctor_AccountLinkingResult(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_AccountLinkingResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_AccountLinkingResult;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_5(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_5

// @f4 0x1425b98d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_6 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_AccountLinkingResult[];
    extern void* bnet_CallbackBind_vftable_AccountLinkingResult[];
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
        : vtbl(bnet_Callback_vftable_AccountLinkingResult), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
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
        vtbl = bnet_CallbackBind_vftable_AccountLinkingResult;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_6

// @f4 0x1425b9980  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_7 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr;

template <class Data, class Status>
class Callback
{
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(const CallbackBind& other)
        : Base(other), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b9980
template <>
BoundAccountCallback* Memory::New<BoundAccountCallback, const BoundAccountCallback&>(const BoundAccountCallback& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    return ::new (ptr) BoundAccountCallback(arg1);
}
}
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_7

// @f4 0x1425b9a00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_8 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr;

template <class Data, class Status>
class Callback
{
public:
    Callback(Callback&& other);
    virtual ~Callback();

private:
    char state[3040];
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

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b9a00
template <>
BoundAccountCallback* Memory::New<BoundAccountCallback, BoundAccountCallback>(BoundAccountCallback&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundAccountCallback));
    return ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
}
}
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_8

// @f4 0x1425b9a80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bool_BSBNetAccountManager {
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
    static __forceinline T* New(A1 arg1) { return new (bnet_impl_Memory_s_allocator(sizeof(T))) T(arg1); }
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
namespace BSPlatform { class BSBNetAccountManager; }

typedef bnet::CallbackBind<bnet::Callback<bool, bnet::HttpResponseInfo>, BSPlatform::BSBNetAccountManager> Bind;

// src: PC_PDB_2019 0x1425b9a80
template <>
Bind* bnet::_impl::Memory::New<Bind, const Bind&>(const Bind& a1)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Bind))) Bind(a1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bool_BSBNetAccountManager

// @f4 0x1425b9b00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bool_BSBNetAccountManager_2 {
// src: PC_PDB_2019 0x1425b9b00

extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_bool_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_bool[];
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
    uint8_t m11;
    uint8_t pad12[6];
    uint64_t p18;
    Sub1 s1;
    uint8_t pad28[8];
    Sub2 s2;
    uint8_t pad40[0x200];
    Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_bool_bnet_HttpResponseInfo_vftable), m08(o.m08), m10(o.m10), m11(o.m11), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct Tail {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_bool;
        tail = o.tail;
    }

    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bool_BSBNetAccountManager_2

// @f4 0x1425b9bd0  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_BSPlatform(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BSPlatform(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BSPlatform(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BSPlatform(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BSPlatform(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_BSPlatform(list, key, found + 1, last);
            }
        }
    }
}

// @f4 0x1425b9c50  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425b9c50
namespace bnet_std {
struct void_t {};
}

namespace BSPlatform {
class BSBNetAccountManager;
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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidHttpResponseCallback;
typedef CallbackBind<VoidHttpResponseCallback, BSPlatform::BSBNetAccountManager> VoidHttpResponseCallbackBind;

template UniquePtr<VoidHttpResponseCallback> UniquePtr<VoidHttpResponseCallbackBind>::StaticCast<VoidHttpResponseCallback, VoidHttpResponseCallbackBind>(
    UniquePtr<VoidHttpResponseCallbackBind>&& ptr,
    void (*newDeleter)(VoidHttpResponseCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_BSBNetAccountManager

// @f4 0x1425b9c80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSBNetAccountManager {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_bnet_std_BSBNetAccountManager(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSBNetAccountManager(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSBNetAccountManager(void* ptr, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_bnet_std_BSBNetAccountManager(this, ptr, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSBNetAccountManager

// @f4 0x1425b9cb0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425b9cb0
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

class LegalDocument;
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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > LegalDocumentVector;
typedef Callback<UniquePtr<LegalDocumentVector>, HttpResponseInfo> LegalDocumentCallback;
typedef CallbackBind<LegalDocumentCallback, BSPlatform::BSBNetAccountManager> LegalDocumentCallbackBind;

template UniquePtr<LegalDocumentCallback> UniquePtr<LegalDocumentCallbackBind>::StaticCast<LegalDocumentCallback, LegalDocumentCallbackBind>(
    UniquePtr<LegalDocumentCallbackBind>&& ptr,
    void (*newDeleter)(LegalDocumentCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_LegalDocument_BSBNetAccountManager

// @f4 0x1425b9ce0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_BSBNetAccountManager {
extern const char bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument_address[];
void bnet_UniquePtr_StaticCast_LegalDocument_BSBNetAccountManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_BSBNetAccountManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_LegalDocument_BSBNetAccountManager(self, ptr, bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_BSBNetAccountManager

// @f4 0x1425b9d10  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425b9d10
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

namespace _impl {

template <class T>
class Vector {};

} // namespace _impl

namespace Entitlements {
class Item;
}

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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::Vector<Entitlements::Item> EntitlementItems;
typedef Callback<UniquePtr<EntitlementItems>, HttpResponseInfo> EntitlementsCallback;
typedef CallbackBind<EntitlementsCallback, BSPlatform::BSBNetAccountManager> EntitlementsCallbackBind;

template UniquePtr<EntitlementsCallback> UniquePtr<EntitlementsCallbackBind>::StaticCast<EntitlementsCallback, EntitlementsCallbackBind>(
    UniquePtr<EntitlementsCallbackBind>&& ptr,
    void (*newDeleter)(EntitlementsCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager

// @f4 0x1425b9d40  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager {
extern const char bnet_impl_Memory_Deleter_UniquePtr_Vector_Entitlements_Item_address[];
void bnet_UniquePtr_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager(self, ptr, bnet_impl_Memory_Deleter_UniquePtr_Vector_Entitlements_Item_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager

// @f4 0x1425b9d70  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_AccountLinkingResult_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425b9d70
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class AccountLinkingResult;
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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<AccountLinkingResult>, HttpResponseInfo> AccountLinkingResultCallback;
typedef CallbackBind<AccountLinkingResultCallback, BSPlatform::BSBNetAccountManager> AccountLinkingResultCallbackBind;

template UniquePtr<AccountLinkingResultCallback> UniquePtr<AccountLinkingResultCallbackBind>::StaticCast<AccountLinkingResultCallback, AccountLinkingResultCallbackBind>(
    UniquePtr<AccountLinkingResultCallbackBind>&& ptr,
    void (*newDeleter)(AccountLinkingResultCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_AccountLinkingResult_BSBNetAccountManager

// @f4 0x1425b9da0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_AccountLinkingResult_BSBNetAccountManager {
extern const char bnet_impl_Memory_Deleter_UniquePtr_AccountLinkingResult_address[];
void bnet_UniquePtr_StaticCast_AccountLinkingResult_BSBNetAccountManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_AccountLinkingResult_BSBNetAccountManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_AccountLinkingResult_BSBNetAccountManager(self, ptr, bnet_impl_Memory_Deleter_UniquePtr_AccountLinkingResult_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_AccountLinkingResult_BSBNetAccountManager

// @f4 0x1425b9dd0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425b9dd0
namespace BSPlatform {
class BSBNetAccountManager;
}

namespace bnet {

class AccountResult;
class AccountAuthenticationStatus;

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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountResultCallback;
typedef CallbackBind<AccountResultCallback, BSPlatform::BSBNetAccountManager> AccountResultCallbackBind;

template UniquePtr<AccountResultCallback> UniquePtr<AccountResultCallbackBind>::StaticCast<AccountResultCallback, AccountResultCallbackBind>(
    UniquePtr<AccountResultCallbackBind>&& ptr,
    void (*newDeleter)(AccountResultCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager

// @f4 0x1425b9e00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_AccountResult_AccountAuthenticationStatus(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_AccountResult_AccountAuthenticationStatus as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(void* ptr, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(this, ptr, bnet_impl_Memory_Deleter_UniquePtr_AccountResult_AccountAuthenticationStatus, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager

// @f4 0x1425b9e30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_bool_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425b9e30
namespace BSPlatform {
class BSBNetAccountManager;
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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<bool, HttpResponseInfo> BoolHttpResponseCallback;
typedef CallbackBind<BoolHttpResponseCallback, BSPlatform::BSBNetAccountManager> BoolHttpResponseCallbackBind;

template UniquePtr<BoolHttpResponseCallback> UniquePtr<BoolHttpResponseCallbackBind>::StaticCast<BoolHttpResponseCallback, BoolHttpResponseCallbackBind>(
    UniquePtr<BoolHttpResponseCallbackBind>&& ptr,
    void (*newDeleter)(BoolHttpResponseCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_bool_BSBNetAccountManager

// @f4 0x1425b9e60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bool_BSBNetAccountManager {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bool_bnet_HttpResponseInfo_address[];
void bnet_UniquePtr_StaticCast_bool_BSBNetAccountManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bool_BSBNetAccountManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_bool_BSBNetAccountManager(self, ptr, bnet_impl_Memory_Deleter_bnet_Callback_bool_bnet_HttpResponseInfo_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bool_BSBNetAccountManager

// @f4 0x1425b9e90  VC/xmemory0:22
namespace ns_std_Allocate_lambda_fb41d256 {
// std_Allocate_lambda_fb41d256: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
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
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_fb41d256(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_fb41d256

// @f4 0x1425b9f00  VC/xmemory0:22
namespace ns_std_Allocate_BSEntitlement {
// std_Allocate_BSEntitlement: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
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
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_BSEntitlement(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_BSEntitlement

// @f4 0x1425b9f70  VC/xmemory0:22
namespace ns_std_Allocate_BSBNetAccountManager_BSLegalDocument {
// std_Allocate_BSBNetAccountManager_BSLegalDocument: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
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
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_BSBNetAccountManager_BSLegalDocument(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425b9fe0  VC/xmemory0:22
namespace ns_std_Allocate_Bind_BSBNetAccountManager {
// std_Allocate_Bind_BSBNetAccountManager: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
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

Item* std_Allocate_Bind_BSBNetAccountManager(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Bind_BSBNetAccountManager

// @f4 0x1425ba070  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_BSEntitlement {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Callable_obj_ApplyX_BSEntitlement(void** apThis, int* _V0, void** _V1, void* _V2)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *_V0, *_V1, _V2, apThis[2], apThis[1]);
}
}   // namespace ns_std_Callable_obj_ApplyX_BSEntitlement

// @f4 0x1425ba0a0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_BSBNetAccountManager_BSLegalDocument {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Callable_obj_ApplyX_BSBNetAccountManager_BSLegalDocument(void** apThis, int* _V0, void** _V1, void* _V2)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *_V0, *_V1, _V2, apThis[2], apThis[1]);
}
}   // namespace ns_std_Callable_obj_ApplyX_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425ba0d0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_fb41d256 {
// Completion callback (captured state: where to store the status, and two destinations): records the status and,
// on success (0), copies the two returned values with BSStringT_char_1_DynamicMemoryManagementPol_Set. Real names unknown.

struct Value;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(Value* destination, const char* source, size_t length);

struct Callback
{
    void operator()(const int& status, void* unused, const char* const& first, const char* const& second) const;

    int* result;                  // 00
    Value* firstOut;     // 08
    Value* secondOut;    // 10
};

void Callback::operator()(const int& status, void* unused, const char* const& first,
                                   const char* const& second) const
{
    const char* firstValue = first;
    int code = status;
    const char* secondValue = second;
    *result = code;
    if (code == 0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(firstOut, firstValue, 0);
        BSStringT_char_1_DynamicMemoryManagementPol_Set(secondOut, secondValue, 0);
    }
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_fb41d256

// @f4 0x1425ba1d0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_BSEntitlement {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_BSEntitlement[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Do_alloc_BSEntitlement(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_BSEntitlement;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Do_alloc_BSEntitlement

// @f4 0x1425ba260  VC/functional:516
namespace ns_std_Func_class_Do_alloc_BSLegalDocument {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// MemoryManager::Allocate / MemoryManager::UpdateInitState
void* MemoryManager_Allocate(__int64, int, int, bool);
void MemoryManager_UpdateInitState(__int64, __int64);

// The bound member call: the wrapped pointer to member, the placeholders the
// call is bound with and the legal document array the manager fills.  // src: PDB 1.10.155
struct BoundLegalDocsCall
{
    __int64 pmfOffset;   // byte offset carried by the pointer to member
    __int64 thisAdjust;  // pointer adjustor of the pointer to member
    __int64 target;      // the wrapped member function
    __int64 pad18;
    __int64 pad20;
    __int64 pad28;
    __int64 documents;   // the bound legal document array
};

// The heap copy of the bound call, behind the functor vftable.  // src: reasoned
struct LegalDocsFunctor
{
    void*   vftable;
    __int64 pmfOffset;
    __int64 thisAdjust;
    __int64 target;
    __int64 pad20;
    __int64 pad28;
    __int64 pad30;
    __int64 documents;
};

// The std::function object: small-object storage, then the implementation.  // src: reasoned
struct LegalDocsFunction
{
    char  storage[0x18];
    void* impl;
};

// Builds the callable object <call> and stores it in the function object.
// src: PDB 1.10.155 - std::_Func_class<...>::_Do_alloc
void std_Func_class_Do_alloc_BSLegalDocument(LegalDocsFunction* function, const BoundLegalDocsCall* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((__int64)(void*)MemoryManager_Instance_cbuffer, (__int64)(void*)&MemoryManager_Instance_uiinitFence);

    LegalDocsFunctor* impl = (LegalDocsFunctor*)MemoryManager_Allocate((__int64)(void*)MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (!impl)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    impl->vftable = (void*)std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument;
    impl->pmfOffset = _Val->pmfOffset;
    impl->thisAdjust = _Val->thisAdjust;
    impl->target = _Val->target;
    impl->documents = _Val->documents;
    function->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_BSLegalDocument

// @f4 0x1425ba2f0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_Pmf_wrap_BSBNetAccountManager {
// std_Func_class_Do_alloc_Pmf_wrap_BSBNetAccountManager: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int MemoryManager_Instance_uiinitFence;
extern int MemoryManager_Instance_cbuffer;
extern void* std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct BoundCall {
    void* function;    // +0x00
    void* object;      // +0x08
    void* reserved10;  // +0x10
    void* reserved18;  // +0x18
    void* argument;    // +0x20
};

struct CallImpl {
    void* vtable;      // +0x00
    void* function;    // +0x08
    void* object;      // +0x10
    void* reserved18;  // +0x18
    void* reserved20;  // +0x20
    void* argument;    // +0x28
    void* allocator;   // +0x30
};

struct FunctionObject {
    void* local00;     // +0x00
    void* local08;     // +0x08
    void* local10;     // +0x10
    void* impl;        // +0x18
};

void std_Func_class_Do_alloc_Pmf_wrap_BSBNetAccountManager(FunctionObject* target, BoundCall* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallImpl* impl = (CallImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager;
    impl->function = _Val->function;
    impl->object = _Val->object;
    impl->argument = _Val->argument;
    target->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_Pmf_wrap_BSBNetAccountManager

// @f4 0x1425ba570  VC/functional:516
namespace ns_std_Func_class_Reset_BSEntitlement_BSBNetAccountManager {
struct MemoryManager;
struct EntitlementList;
struct CallbackOperations;
enum class BNetResult : int32_t;

struct BSBNetAccountManager {};

typedef void (BSBNetAccountManager::*EntitlementHandler)(BNetResult, uint64_t, const EntitlementList&,
                                                  BNetResult*, EntitlementList*);

struct EntitlementCallback
{
    EntitlementHandler handler;
    EntitlementList* entitlementOutput;
    BNetResult* resultOutput;
    __declspec(align(8)) std::_Ph<3> entitlements;
    __declspec(align(8)) std::_Ph<2> requestId;
    __declspec(align(8)) std::_Ph<1> result;
    BSBNetAccountManager* accountManager;

    EntitlementCallback(const EntitlementCallback& source) throw()
        : handler(source.handler), entitlementOutput(source.entitlementOutput),
          resultOutput(source.resultOutput), accountManager(source.accountManager) {}
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const CallbackOperations std_Func_impl_vftable_BSEntitlement;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCallback(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    if (!memory)
        std::_Xbad_alloc();
    return memory;
}

struct CallbackImplementation
{
    const CallbackOperations* operations;
    EntitlementCallback callback;
    std::allocator<CallbackImplementation> allocator;

    explicit CallbackImplementation(const EntitlementCallback& source) throw()
        : operations(&std_Func_impl_vftable_BSEntitlement), callback(source) {}
};

struct CallbackFunction
{
    void* inlineStorage[3];
    CallbackImplementation* implementation;

    void std_Func_class_Reset_BSEntitlement_BSBNetAccountManager(const EntitlementCallback& callback);
};

void CallbackFunction::std_Func_class_Reset_BSEntitlement_BSBNetAccountManager(const EntitlementCallback& _Val)
{
    void* memory = AllocateCallback(sizeof(CallbackImplementation));
    implementation = new (memory) CallbackImplementation(_Val);
}
}   // namespace ns_std_Func_class_Reset_BSEntitlement_BSBNetAccountManager

// @f4 0x1425ba600  VC/functional:516
namespace ns_std_Func_class_Reset_BSLegalDocument_BSBNetAccountManager {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// MemoryManager::Allocate / MemoryManager::UpdateInitState
void* MemoryManager_Allocate(__int64, int, int, bool);
void MemoryManager_UpdateInitState(__int64, __int64);

// The bound member function call: the wrapped pointer to member plus the fixed
// account pointer, followed by the bound placeholders of the call.
struct BoundAccountCall  // src: PDB 1.10.155
{
    __int64 offset;    // byte offset carried by the pointer to member
    __int64 thisAdjust; // pointer adjustor of the pointer to member
    __int64 target;    // the wrapped member function
    __int64 pad18;
    __int64 pad20;
    __int64 pad28;
    __int64 account;   // the fixed account the call is bound to
};

// The heap copy of the bound call, behind the functor vftable.  src: reasoned
struct CallFunctor
{
    void*          vftable;   // identifies the bound-call implementation
    __int64        offset;
    __int64        thisAdjust;
    __int64        target;
    __int64        pad20;
    __int64        pad28;
    __int64        pad30;
    __int64        account;
};

// A std::function whose implementation slot sits after the vftable and the
// small-object storage.
struct FuncClass
{
    char  pad[0x18];
    void* impl;
};

// Builds the callable object <_Val> into the function object.  src: PDB 1.10.155
void std_Func_class_Reset_BSLegalDocument_BSBNetAccountManager(FuncClass* function, const BoundAccountCall* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((__int64)(void*)MemoryManager_Instance_cbuffer, (__int64)(void*)&MemoryManager_Instance_uiinitFence);

    CallFunctor* impl = (CallFunctor*)MemoryManager_Allocate((__int64)(void*)MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (!impl)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    impl->vftable = (void*)std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument;
    impl->offset = _Val->offset;
    impl->thisAdjust = _Val->thisAdjust;
    impl->target = _Val->target;
    impl->account = _Val->account;
    function->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_BSLegalDocument_BSBNetAccountManager

// @f4 0x1425ba690  VC/functional:516
namespace ns_std_Func_class_Reset_Bind_BSBNetAccountManager {
// std_Func_class_Reset_Bind_BSBNetAccountManager: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int MemoryManager_Instance_uiinitFence;
extern int MemoryManager_Instance_cbuffer;
extern void* std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager;

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct BoundCall {
    void* function;    // +0x00
    void* object;      // +0x08
    void* reserved10;  // +0x10
    void* reserved18;  // +0x18
    void* argument;    // +0x20
};

struct CallImpl {
    void* vtable;      // +0x00
    void* function;    // +0x08
    void* object;      // +0x10
    void* reserved18;  // +0x18
    void* reserved20;  // +0x20
    void* argument;    // +0x28
    void* allocator;   // +0x30
};

struct FunctionObject {
    void* local00;     // +0x00
    void* local08;     // +0x08
    void* local10;     // +0x10
    void* impl;        // +0x18
};

void std_Func_class_Reset_Bind_BSBNetAccountManager(FunctionObject* target, BoundCall* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallImpl* impl = (CallImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager;
    impl->function = _Val->function;
    impl->object = _Val->object;
    impl->argument = _Val->argument;
    target->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_Bind_BSBNetAccountManager

// @f4 0x1425ba7b0  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_BSEntitlement {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_BSEntitlement[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_alloc_BSEntitlement(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_BSEntitlement;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Reset_alloc_BSEntitlement

// @f4 0x1425ba840  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_BSLegalDocument {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument[];
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void std_Func_class_Reset_alloc_BSLegalDocument(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Reset_alloc_BSLegalDocument

// @f4 0x1425ba8d0  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_Bind_BSBNetAccountManager {
struct MemoryManager;
struct EntitlementList;
struct CallbackOperations;
enum class BNetResult : int32_t;

struct BSBNetAccountManager {};

typedef void (BSBNetAccountManager::*AccountHandler)(BNetResult, uint64_t, BNetResult*);

struct AccountCallback
{
    AccountHandler handler;
    BNetResult* resultOutput;
    __declspec(align(8)) std::_Ph<2> requestId;
    __declspec(align(8)) std::_Ph<1> result;
    BSBNetAccountManager* accountManager;

    AccountCallback(const AccountCallback& source) throw()
        : handler(source.handler),
          resultOutput(source.resultOutput), accountManager(source.accountManager) {}
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const CallbackOperations std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCallback(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    if (!memory)
        std::_Xbad_alloc();
    return memory;
}

struct CallbackImplementation
{
    const CallbackOperations* operations;
    AccountCallback callback;
    std::allocator<CallbackImplementation> allocator;

    explicit CallbackImplementation(const AccountCallback& source) throw()
        : operations(&std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager), callback(source) {}
};

struct CallbackFunction
{
    void* inlineStorage[3];
    CallbackImplementation* implementation;

    void std_Func_class_Reset_alloc_Bind_BSBNetAccountManager(const AccountCallback& callback);
};

void CallbackFunction::std_Func_class_Reset_alloc_Bind_BSBNetAccountManager(const AccountCallback& _Val)
{
    void* memory = AllocateCallback(sizeof(CallbackImplementation));
    implementation = new (memory) CallbackImplementation(_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_Bind_BSBNetAccountManager

// @f4 0x1425ba960  VC/vector:1557
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Umove_int {
struct WrappedAllocator {};

void* std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector::Ucopy(void* _First, void* _Last, void* _Ptr)
{
    WrappedAllocator _Alval;
    return std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int(_First, _Last, _Ptr, &_Alval, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Umove_int

// @f4 0x1425ba990  VC/xmemory:426
namespace ns_std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int_Nonscalar_ptr_iterator_tag {
namespace bnet {
namespace _impl {
template<class T> struct StdAllocator {
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef unsigned __int64 size_type;
    typedef __int64 difference_type;
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U>&) {}
    T* allocate(unsigned __int64 n) { return (T*)::operator new(n * sizeof(T)); }
    void deallocate(T* p, unsigned __int64) { ::operator delete(p); }
    template<class U, class V> void construct(U* p, V&& v) { ::new(p) U((V&&)v); }
    template<class U> void destroy(U* p) { p->~U(); }
};
}
}
// src: PC_PDB_2019 0x1425ba990
template int* std::_Uninit_move<int*, int*, bnet::_impl::StdAllocator<int>, int>(int*, int*, int*, std::_Wrap_alloc<bnet::_impl::StdAllocator<int> >&, int*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int_Nonscalar_ptr_iterator_tag

// @f4 0x1425ba9d0  VC/xmemory:448
namespace ns_std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int_Scalar_ptr_iterator_tag {
void* std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* _First, void* _Last, void* _Dest, void* _Al)
{
    return std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int(_First, _Last, _Dest, _Al, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int_Scalar_ptr_iterator_tag

// @f4 0x1425ba9f0  VC/xmemory:471
namespace ns_std_Uninitialized_move_int_int_std_Wrap_alloc_bnet_impl_StdAllocator_int {
// Selects the scalar (memmove) implementation of the uninitialized move.  // src: PDB 1.10.155
struct ScalarPtrIteratorTag {};

// std::_Uninit_move<int *, int *, bnet::_impl::StdAllocator<int>, int>  // src: PDB 1.10.155
int *std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int(int *first, int *last, int *dest, void *alloc,
    int *valueType, ScalarPtrIteratorTag tag);

// std::_Uninitialized_move<int *, int *, std::_Wrap_alloc<bnet::_impl::StdAllocator<int> > >  // src: PDB 1.10.155
int *std_Uninitialized_move_int_int_std_Wrap_alloc_bnet_impl_StdAllocator_int(int *_First, int *_Last, int *_Dest, void *_Al)
{
    return std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int(_First, _Last, _Dest, _Al, nullptr, ScalarPtrIteratorTag());
}
}   // namespace ns_std_Uninitialized_move_int_int_std_Wrap_alloc_bnet_impl_StdAllocator_int

// @f4 0x1425bb2e0  bsplatform/BSAsyncRequest.h:167
namespace ns_BSPlatform_BSAsyncRequest_ctor_BSEntitlement {
// src: PC_PDB_2019 0x1425bb2e0

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};
class DynamicMemoryManagementPol {};
template <class CharT, int N, class Pol> class BSStringT {};

struct Member08;
void bnet_AsyncOperationProxy_ctor(Member08* self);
struct Member08 {
    uint8_t unk00[0x20];
    Member08() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSEntitlement;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_BSEntitlement

// @f4 0x1425bb380  bsplatform/BSAsyncRequest.h:167
namespace ns_BSPlatform_BSAsyncRequest_ctor_BSLegalDocument {
// src: PC_PDB_2019 0x1425bb380

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};
class DynamicMemoryManagementPol {};
template <class CharT, int N, class Pol> class BSStringT {};

struct Member08;
void bnet_AsyncOperationProxy_ctor(Member08* self);
struct Member08 {
    uint8_t unk00[0x20];
    Member08() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSLegalDocument;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    Member08 m08;
    int64_t timestamp;
    BSFixedString name;
    uint32_t state;
    uint32_t unk3c;

    __forceinline BSAsyncRequestBase() : m08(), timestamp(0), name(), state(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
};
}

namespace std {
struct _Nil {};
template <class Ret, class A1 = _Nil, class A2 = _Nil, class A3 = _Nil, class A4 = _Nil, class A5 = _Nil, class A6 = _Nil, class A7 = _Nil, class A8 = _Nil, class A9 = _Nil, class A10 = _Nil, class A11 = _Nil, class A12 = _Nil>
class _Func_class {
public:
    uint8_t storage[0x28];
    ~_Func_class();
protected:
    void _Resetm(_Func_class&& other);
};
template <class Sig> class function;
template <class Ret, class A1, class A2, class A3>
class function<Ret(A1, A2, A3)> : public _Func_class<Ret, A1, A2, A3> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
}

namespace BSPlatform {
template <class Fn>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Fn callback;
    BSAsyncRequest(int, Fn&& cb);
};
}

template <>
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_BSLegalDocument

// @f4 0x1425bb420  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_ctor {
struct BSTArrayHeapAllocator_ctor_ : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_ctor_();
    ~BSTArrayHeapAllocator_ctor_();
};

struct BSTArrayBase_ctor_ : BSTArrayBase
{
    BSTArrayBase_ctor_();
};

namespace BSPlatform
{
    class BSEntitlement;
}

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    BSTArray();
};

// src: PC_PDB_2019 0x1425bb420
template <>
BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_ctor

// @f4 0x1425bb4c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_LegalDocument {
extern "C" {
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4[];
extern const char str_In_Callback_copy_constructor_Copy_constr[];
extern const char str_m_dataSet[];
}

bool bnet_impl_OnAssertFail(const char* condition, const char* message, const char* file, const char* line);

struct HttpResponseString {
    size_t m_length;
    char m_buffer[1];
};

struct HttpResponseInfo {
    int m_status;
    int m_code;
    char pad0[8];
    HttpResponseString m_serverMessage;
    char pad1[0x200];
    HttpResponseString m_additionalInformation;
};

struct BaseCallback {
    BaseCallback() {}
    virtual ~BaseCallback();
};

struct ResultPtr {
    ResultPtr() : ptr(nullptr), deleter(nullptr) {}
    ~ResultPtr();

    void* ptr;
    void* deleter;
};

struct Callback : BaseCallback {
    __forceinline Callback(const Callback& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;
    bool m_dataSet;
    ResultPtr m_data;
    __int64 m_error;
    HttpResponseInfo m_status;
};

Callback::Callback(const Callback& other) : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    m_status.m_status = -1;
    m_status.m_code = -1;
    m_status.m_serverMessage.m_length = 0;
    m_status.m_serverMessage.m_buffer[0] = 0;
    m_status.m_additionalInformation.m_length = 0;
    m_status.m_additionalInformation.m_buffer[0] = 0;
    bool dataNotSet = (m_dataSet == 0);
    if (!dataNotSet) {
        if (bnet_impl_OnAssertFail(str_m_dataSet, str_In_Callback_copy_constructor_Copy_constr, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4, (const char*)0x48))
            __debugbreak();
    }
}

// bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument,5,1,bnet::_impl::StdAllocator<bnet::LegalDocument> > >,bnet::HttpResponseInfo>::Callback  // src: PC_PDB_2019 0x1425bb4c0
Callback* __fastcall Callback(Callback* aThis, const Callback& other)
{
    aThis->Callback::Callback(other);
    return aThis;
}
}   // namespace ns_bnet_Callback_ctor_LegalDocument

// @f4 0x1425bb610  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_Vector {
// src: PC_PDB_2019 0x1425bb610
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *bnet_Callback_vftable_Vector;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase {
	__forceinline CallbackBase() {}
	virtual ~CallbackBase();
};

struct OwnedPtr {
	void *ptr;
	void *deleter;
	OwnedPtr() : ptr(0), deleter(0) {}
	~OwnedPtr();
};

struct Http {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub : CallbackBase {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr owned;
	void *field_28;
	Http http;

	CallbackStub(const CallbackStub &other);
};

CallbackStub::CallbackStub(const CallbackStub &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace ns_bnet_Callback_ctor_Vector

// @f4 0x1425bb760  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_AccountLinkingResult {
// src: PC_PDB_2019 0x1425bb760
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *bnet_Callback_vftable_AccountLinkingResult;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase {
	__forceinline CallbackBase() {}
	virtual ~CallbackBase();
};

struct OwnedPtr {
	void *ptr;
	void *deleter;
	OwnedPtr() : ptr(0), deleter(0) {}
	~OwnedPtr();
};

struct Http {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub : CallbackBase {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr owned;
	void *field_28;
	Http http;

	CallbackStub(const CallbackStub &other);
};

CallbackStub::CallbackStub(const CallbackStub &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace ns_bnet_Callback_ctor_AccountLinkingResult

// @f4 0x1425bb850  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:81
namespace ns_bnet_Callback_ctor_BSBNetAccountManager {
namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

class AccountResult;

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    ~UniquePtr();
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter)
    {
        other.m_ptr = nullptr;
        other.m_deleter = nullptr;
    }

private:
    T* m_ptr;
    void (*m_deleter)();
};

class AccountAuthenticationStatus
{
public:
    struct System
    {
        System();
        ~System();

        char reserved[600];
    };

private:
    System m_systems[5];
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bb850
template <>
Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::Callback(Callback&& other)
    : m_operationId(other.m_operationId),
      m_dataSet(other.m_dataSet),
      m_data(static_cast<UniquePtr<AccountResult>&&>(other.m_data)),
      m_error(other.m_error),
      m_status()
{
}
}
}   // namespace ns_bnet_Callback_ctor_BSBNetAccountManager

// @f4 0x1425bb8e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_BSBNetAccountManager_2 {
extern const char str_In_Callback_copy_constructor_Copy_constr[];
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4[];
bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* function, unsigned int line);

namespace bnet {

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

class AccountResult
{
};

template <class T>
class UniquePtr
{
public:
    ~UniquePtr();
    UniquePtr()
        : m_pointer(nullptr)
        , m_control(nullptr)
    {
    }

private:
    T* m_pointer;
    void* m_control;
};

enum BNetError : uint64_t { kNoError = 0 };

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        System();
        ~System();

    private:
        unsigned char m_storage[0x258];
    };

    System m_systems[5];
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    uint64_t m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bb8e0
template <>
Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::Callback(const Callback& other)
    : m_operationId(other.m_operationId)
    , m_dataSet(other.m_dataSet)
    , m_error(kNoError)
{
    const bool hasNoData = !m_dataSet;
    if (!hasNoData && bnet_impl_OnAssertFail("!m_dataSet", str_In_Callback_copy_constructor_Copy_constr, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4, 0x48))
    {
        __debugbreak();
    }
}

}
}   // namespace ns_bnet_Callback_ctor_BSBNetAccountManager_2

// @f4 0x1425bb980  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:62
namespace ns_bnet_Callback_ctor_BSBNetAccountManager_3 {
namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

class AccountResult;

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    ~UniquePtr();

private:
    T* m_ptr;
    void (*m_deleter)();
};

class AccountAuthenticationStatus
{
public:
    struct System
    {
        System();
        ~System();

        char reserved[600];
    };

private:
    System m_systems[5];
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bb980
template <>
Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::Callback()
    : m_operationId(0xffffffffffffffffULL), m_dataSet(false), m_data(), m_error(kNoError), m_status()
{
}
}
}   // namespace ns_bnet_Callback_ctor_BSBNetAccountManager_3

// @f4 0x1425bba40  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_ctor {
extern const char str_In_Callback_copy_constructor_Copy_constr[];
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4[];
bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* function, unsigned int line);

namespace bnet {
class BaseCallback {
public:
    virtual ~BaseCallback();
};

enum BNetError : uint64_t { kNoError = 0 };

class ResponseText {
public:
    ResponseText() : allocation(nullptr) { inlineText[0] = '\0'; }

private:
    char* allocation;
    char inlineText[513];
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : responseCode(-1) {}

private:
    int64_t responseCode;
    uint64_t bytesTransferred;
    ResponseText headers;
    ResponseText body;
};

template <class Data, class Status>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    uint64_t m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

// src: PC_PDB_2019 0x1425bba40
template <>
Callback<bool, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(kNoError) {
    const bool hasNoData = !m_dataSet;
    if (!hasNoData && bnet_impl_OnAssertFail("!m_dataSet", str_In_Callback_copy_constructor_Copy_constr, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4, 0x48)) {
        __debugbreak();
    }
}
}
}   // namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_ctor

// @f4 0x1425bbbd0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_bnet_std_void_t_BSBNetAccountManager {
struct bnet_CallbackBind_ctor_bnet_std_void_t_BSBNetAccountManager_Object {
    void** vtable;
    uint8_t base[0x440];
    uint64_t first;
    uint64_t second;
};

void bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_ctor(bnet_CallbackBind_ctor_bnet_std_void_t_BSBNetAccountManager_Object* object, const bnet_CallbackBind_ctor_bnet_std_void_t_BSBNetAccountManager_Object* other);

extern void* bnet_CallbackBind_vftable_bnet_std_BSBNetAccountManager[];

// Copy constructor of the bound callback: copies the base and the two bound values.
bnet_CallbackBind_ctor_bnet_std_void_t_BSBNetAccountManager_Object* bnet_CallbackBind_ctor_bnet_std_void_t_BSBNetAccountManager(bnet_CallbackBind_ctor_bnet_std_void_t_BSBNetAccountManager_Object* object, const bnet_CallbackBind_ctor_bnet_std_void_t_BSBNetAccountManager_Object* other)
{
    bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_ctor(object, other);
    object->vtable = bnet_CallbackBind_vftable_bnet_std_BSBNetAccountManager;
    object->first = other->first;
    object->second = other->second;
    return object;
}
}   // namespace ns_bnet_CallbackBind_ctor_bnet_std_void_t_BSBNetAccountManager

// @f4 0x1425bbd10  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_LegalDocument {
extern "C" extern const void* bnet_CallbackBind_vftable_LegalDocument_5[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_LegalDocument(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_LegalDocument(Obj* self, Obj* other) {
    bnet_Callback_ctor_LegalDocument(self, other);
    self->vptr = bnet_CallbackBind_vftable_LegalDocument_5;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_LegalDocument

// @f4 0x1425bbe50  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_Vector {
extern "C" extern const void* bnet_CallbackBind_vftable_Vector[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_Vector(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_Vector(Obj* self, Obj* other) {
    bnet_Callback_ctor_Vector(self, other);
    self->vptr = bnet_CallbackBind_vftable_Vector;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_Vector

// @f4 0x1425bbf90  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_AccountLinkingResult {
extern "C" extern const void* bnet_CallbackBind_vftable_AccountLinkingResult[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_AccountLinkingResult(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_AccountLinkingResult(Obj* self, Obj* other) {
    bnet_Callback_ctor_AccountLinkingResult(self, other);
    self->vptr = bnet_CallbackBind_vftable_AccountLinkingResult;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_AccountLinkingResult

// @f4 0x1425bbfe0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:48
namespace ns_bnet_CallbackBind_ctor_BSBNetAccountManager {
extern "C" void bnet_Callback_ctor_BSBNetAccountManager(void* self);
extern "C" void* bnet_CallbackBind_vftable_AccountResult;

struct CallbackBind {
    void* vtable;
    uint8_t unk08[0xbe0];
    void* unkbe8;
    void* unkbf0;
};

extern "C" CallbackBind* bnet_CallbackBind_ctor_BSBNetAccountManager(CallbackBind* self, CallbackBind* other)
{
    bnet_Callback_ctor_BSBNetAccountManager(self);
    self->vtable = &bnet_CallbackBind_vftable_AccountResult;
    self->unkbe8 = other->unkbe8;
    self->unkbf0 = other->unkbf0;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSBNetAccountManager

// @f4 0x1425bc030  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:34
namespace ns_bnet_CallbackBind_ctor_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager_uint64 {
namespace bnet
{
    class AccountResult;
    template<class T> class UniquePtr;
    enum AccountAuthenticationStatus : uint32_t;
}

class __single_inheritance AccountManager;
typedef void (AccountManager::*AccountCallback)(bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus);

struct AccountCallbackBinding
{
    const void* dispatch;
    std::aligned_storage<0xbe0, 8>::type callbackState;
    AccountManager* manager;
    AccountCallback callback;
};

extern const void* const bnet_CallbackBind_vftable_AccountResult[];
void bnet_Callback_ctor_BSBNetAccountManager_3(AccountCallbackBinding* binding);

AccountCallbackBinding* bnet_CallbackBind_ctor_uint64_BNetError(AccountCallbackBinding* binding, AccountManager* listener, AccountCallback fct)
{
    bnet_Callback_ctor_BSBNetAccountManager_3(binding);
    binding->manager = listener;
    binding->dispatch = bnet_CallbackBind_vftable_AccountResult;
    binding->callback = fct;
    return binding;
}
}   // namespace ns_bnet_CallbackBind_ctor_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager_uint64

// @f4 0x1425bc080  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_BSBNetAccountManager_2 {
extern "C" void bnet_Callback_ctor_BSBNetAccountManager_2(void* self);
extern "C" void* bnet_CallbackBind_vftable_AccountResult;

struct CallbackBind {
    void* vtable;
    uint8_t unk08[0xbe0];
    void* unkbe8;
    void* unkbf0;
};

extern "C" CallbackBind* bnet_CallbackBind_ctor_BSBNetAccountManager_2(CallbackBind* self, CallbackBind* other)
{
    bnet_Callback_ctor_BSBNetAccountManager_2(self);
    self->vtable = &bnet_CallbackBind_vftable_AccountResult;
    self->unkbe8 = other->unkbe8;
    self->unkbf0 = other->unkbf0;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_BSBNetAccountManager_2

// @f4 0x1425bc190  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_bool {
struct Object
{
	void** pVtable;
	char pad08[0x440];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

struct Source
{
	char pad00[0x448];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

void bnet_Callback_bool_bnet_HttpResponseInfo_ctor(Object* apThis, Source* apOther);
extern void* bnet_CallbackBind_vftable_bool[];

Object* bnet_CallbackBind_ctor_bool(Object* apThis, Source* other)
{
	bnet_Callback_bool_bnet_HttpResponseInfo_ctor(apThis, other);
	apThis->pVtable = bnet_CallbackBind_vftable_bool;
	apThis->u448 = other->u448;
	apThis->u450 = other->u450;
	return apThis;
}
}   // namespace ns_bnet_CallbackBind_ctor_bool

// @f4 0x1425bc1e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:48
namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425bc1e0

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(text);
    }
    void Append(const char* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<32, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager

// @f4 0x1425bc240  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:60
namespace ns_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager {
void bnet_impl_detail_FixedString_ctor_char_1024(void* apThis);

void* bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_1024(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager

// @f4 0x1425bc260  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:57
namespace ns_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager_2 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

// The growing part of the string; it frees itself when the rest of the constructor fails.
struct StringBuffer : std::_Container_base0
{
    StringBuffer() : first(0), last(0), end(0) {}
    ~StringBuffer();

    char* first;
    char* last;
    char* end;
};

struct FixedString
{
    StringBuffer buffer;
    unsigned __int64 length;
    char fixed[1];

    FixedString* bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager_2(const FixedString& other);
    __forceinline FixedString(const FixedString& other);
    void Append(const char* text, unsigned __int64 length);
};

FixedString::FixedString(const FixedString& other) : length(0)
{
    fixed[0] = 0;
    buffer._Orphan_all();
    buffer.last = buffer.first;
    const unsigned __int64 count = other.length;
    _ReadWriteBarrier();
    const char* text = other.buffer.first;
    if (other.buffer.end == other.buffer.first)
        text = other.fixed;
    Append(text, count);
}

// src: PC_PDB_2019 0x1425bc260
FixedString* FixedString::bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager_2(const FixedString& other)
{
    this->FixedString::FixedString(other);
    return this;
}

}   // namespace ns_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager_2

// @f4 0x1425bc2d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:48
namespace ns_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager_3 {
namespace std
{
    // Iterator-debugging base of the standard containers, imported from the C++ runtime.
    struct __declspec(dllimport) _Container_base0
    {
        void _Orphan_all();
    };
}

namespace bnet
{
    namespace _impl
    {
        template <class T>
        class StdAllocator
        {
        };

        // Heap storage of a fixed string: the layout of std::vector<T, StdAllocator<T> >.
        template <class T, class Alloc>
        class HeapVector : public std::_Container_base0
        {
        public:
            HeapVector() : first(0), last(0), end(0) {}
            ~HeapVector();

            void clear()
            {
                _Orphan_all();
                last = first;
            }

            T* first;   // 0x00
            T* last;    // 0x08
            T* end;     // 0x10
        };

        namespace _detail
        {
            // Text kept in a fixed inline buffer, spilling into a heap vector when it outgrows it.
            template <class C, int N, int A, int B, class Alloc>
            class FixedString
            {
            public:
                FixedString(const C* ptr) : m_length(0)
                {
                    m_buffer[0] = 0;
                    m_heap.clear();
                    Append(ptr);
                }

            private:
                void Append(const C* ptr);

                HeapVector<C, Alloc> m_heap;    // 0x00
                size_t m_length;                // 0x18
                C m_buffer[N];                  // 0x20
            };
        }

        template <int N, int A, int B, class Alloc>
        class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
        {
        public:
            FixedString(const char* ptr);
        };

        // Builds the string from a C string.
        // src: PC_PDB_2019 0x1425bc2d0
        template <>
        FixedString<1024, 1, 1, StdAllocator<char> >::FixedString(const char* ptr)
            : _detail::FixedString<char, 1024, 1, 1, StdAllocator<char> >(ptr)
        {
        }
    }
}
}   // namespace ns_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager_3

// @f4 0x1425bc330  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:48
namespace ns_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425bc330

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(text);
    }
    void Append(const char* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<96, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_ctor_BSBNetAccountManager

// @f4 0x1425bc390  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:77
namespace ns_bnet_impl_detail_FixedString_ctor_char_32_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425bc390

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void bnet_impl_detail_FixedString_Append_char_32(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	bnet_impl_detail_FixedString_Append_char_32(this, ptr);
}

template FixedString<char, 32, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_32_BSBNetAccountManager

// @f4 0x1425bc3f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:98
namespace ns_bnet_impl_detail_FixedString_ctor_char_1024_1_BSBNetAccountManager {
// The msvcp110 container base, as the Bethesda.net library sees it: its _Orphan_all is called through the DLL import
// (the <xutility> one is an empty inline), so the reduced std::vector below stands in for <vector>.
namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };

    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector : public _Container_base0
    {
    public:
        vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        ~vector();
        vector& operator=(vector&& right);

        unsigned __int64 capacity() const { return _Myend - _Myfirst; }
        void clear()
        {
            this->_Orphan_all();
            _Mylast = _Myfirst;
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };

    template <class T>
    T&& move(T& value) { return static_cast<T&&>(value); }
}

// src: PC_PDB_2019 0x1425bc3f0
// bnet::_impl::_detail::FixedString<char,1024,1,1,StdAllocator<char> > move constructor. A string longer than the
// inline buffer lives in the vector and is moved over; a short one is appended from the inline buffer. The source is
// left empty.

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString(FixedString&& other);

    private:
        void Append(const CharT* str, unsigned __int64 count);

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00 used once the text no longer fits the inline buffer
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };

    template <>
    FixedString<char, 1024, 1, 1, StdAllocator<char> >::FixedString(FixedString&& other)
        : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        if (other.m_dynamicBuffer.capacity() != 0)
        {
            m_dynamicBuffer = std::move(other.m_dynamicBuffer);
            m_length = other.m_length;
        }
        else
        {
            Append(other.m_buffer, other.m_length);
        }
        other.m_length = 0;
        other.m_buffer[0] = 0;
        other.m_dynamicBuffer.clear();
    }
}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_1024_1_BSBNetAccountManager

// @f4 0x1425bc490  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:92
namespace ns_bnet_impl_detail_FixedString_ctor_char_1024_1_BSBNetAccountManager_2 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 1024, 1, 1, StdAllocator<char>>::FixedString(const FixedString<char, 1024, 1, 1, StdAllocator<char>>&);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_1024_1_BSBNetAccountManager_2

// @f4 0x1425bc500  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:77
namespace ns_bnet_impl_detail_FixedString_ctor_char_1024_1_BSBNetAccountManager_3 {
// src: PC_PDB_2019 0x1425bc500

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void bnet_impl_detail_FixedString_Append_char_1024(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	bnet_impl_detail_FixedString_Append_char_1024(this, ptr);
}

template FixedString<char, 1024, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_1024_1_BSBNetAccountManager_3

// @f4 0x1425bc560  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:77
namespace ns_bnet_impl_detail_FixedString_ctor_char_96_BSBNetAccountManager {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}
template <class T, class A>
class VectorStandIn : public std::_Container_base0 {
public:
    VectorStandIn() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~VectorStandIn();
    void clear() {
        this->_Orphan_all();
        _Mylast = _Myfirst;
    }
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
namespace bnet { namespace _impl {
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    void construct(pointer p, const T& v) { ::new (p) T(v); }
    void destroy(pointer p) { p->~T(); }
};
template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {
template <class C, size_t N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(const C* other);
private:
    void Append(const C* other);
    VectorStandIn<C, Alloc> m_dynamicBuffer;   // 00 std::vector<C, Alloc>
    size_t m_length;                         // 18
    C m_buffer[N];                           // 20
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 96, 1, 1, bnet::_impl::StdAllocator<char> > FixedString96;

// src: PC_PDB_2019 0x1425bc560
template <>
FixedString96::FixedString(const char* other) : m_length(0) {
    m_buffer[0] = 0;
    m_dynamicBuffer.clear();
    Append(other);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_96_BSBNetAccountManager

// @f4 0x1425bc630  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_bnet_SteamExternalAuthInfo_ctor {
// Reports a failed assertion; returns true when the debugger should break.
bool bnet_impl_OnAssertFail(const char* condition, const char* message, const char* file, int line);

// Frees the object a unique pointer owns.
typedef void (*UniquePtrDeleter)(void* object);

// Owning pointer with a deleter function.
struct UniquePtr {
    UniquePtr* bnet_UniquePtr_bnet_SteamExternalAuthInfo_ctor(void* ptr, UniquePtrDeleter deleter);

    void* m_ptr;
    UniquePtrDeleter m_deleter;
};

// Takes ownership of ptr; a non-null pointer needs a deleter.
UniquePtr* UniquePtr::bnet_UniquePtr_bnet_SteamExternalAuthInfo_ctor(void* ptr, UniquePtrDeleter deleter)
{
    m_ptr = ptr;
    m_deleter = deleter;
    if (!(m_ptr == nullptr || m_deleter != nullptr)) {
        if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer",
                          "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\impl/memory/UniquePtrFactory.h", 90))
            __debugbreak();
    }
    return this;
}
}   // namespace ns_bnet_UniquePtr_bnet_SteamExternalAuthInfo_ctor

// @f4 0x1425bc770  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_bnet_std_void_t_BSBNetAccountManager {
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

Pair* bnet_UniquePtr_ctor_bnet_std_void_t_BSBNetAccountManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_bnet_std_void_t_BSBNetAccountManager

// @f4 0x1425bc7c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_LegalDocument {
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

Pair* bnet_UniquePtr_ctor_LegalDocument(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_LegalDocument

// @f4 0x1425bc810  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_Vector {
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

Pair* bnet_UniquePtr_ctor_Vector(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_Vector

// @f4 0x1425bc860  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_AccountLinkingResult {
struct OwnedPointer
{
    void *pointer;
    void *deleter;
};

extern char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2;
bool bnet_impl_OnAssertFail(const char *condition, const char *message, const char *file, int line);

OwnedPointer *bnet_UniquePtr_ctor_AccountLinkingResult(OwnedPointer *owner, void *ptr, void *deleter)
{
    owner->pointer = ptr;
    owner->deleter = deleter;
    if (ptr && !deleter) {
        if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90))
            __debugbreak();
    }
    return owner;
}
}   // namespace ns_bnet_UniquePtr_ctor_AccountLinkingResult

// @f4 0x1425bc8b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_AccountResult {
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

Pair* bnet_UniquePtr_ctor_AccountResult(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_AccountResult

// @f4 0x1425bc900  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_bool {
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

Pair* bnet_UniquePtr_ctor_bool(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_bool

// @f4 0x1425bcf00  VC/functional:661
namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425bcf00

// The callable holder base of the standard function wrapper.
class FuncBase
{
public:
    ~FuncBase();
};

class Function : public FuncBase
{
public:
    Function(Function&& other);
    ~Function();

private:
    unsigned char m_unknown[0x28]; // 0x00: the stored callable
};

// Takes the other wrapper's callable over.
extern void std_Func_class_Resetm_BSLegalDocument(void* pThis, void* pOther);

Function::Function(Function&& _Right)
{
    std_Func_class_Resetm_BSLegalDocument(this, &_Right);
}
}   // namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_BSBNetAccountManager

// @f4 0x1425bd2b0  sdk/bethesdanet/bnet-sdk-cpp/include/account/AccountAuthenticationStatus.h:94
namespace ns_bnet_AccountAuthenticationStatus_ctor {
void bnet_AccountAuthenticationStatus_System_ctor();
void bnet_AccountAuthenticationStatus_System_dtor();
void eh_vector_constructor_iterator(void*, uint32_t, uint32_t, void (*)(), void (*)());

void* bnet_AccountAuthenticationStatus_ctor(void* object)
{
    eh_vector_constructor_iterator(object, 600, 5, bnet_AccountAuthenticationStatus_System_ctor, bnet_AccountAuthenticationStatus_System_dtor);
    return object;
}
}   // namespace ns_bnet_AccountAuthenticationStatus_ctor

// @f4 0x1425bd2f0  sdk/bethesdanet/bnet-sdk-cpp/include/account/AccountQuickCreationInfo.h:103
namespace ns_bnet_AccountQuickCreationInfo_ctor {
// The msvcp110 container base, as the Bethesda.net library sees it: its _Orphan_all is called through the DLL import
// (the <xutility> one is an empty inline), so the reduced std::vector below stands in for <vector>.
namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };

    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector : public _Container_base0
    {
    public:
        vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        ~vector();
        void clear()
        {
            this->_Orphan_all();
            _Mylast = _Myfirst;
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

// src: PC_PDB_2019 0x1425bd2f0
// bnet::AccountQuickCreationInfo::AccountQuickCreationInfo (BSPlatform/BSBNetAccountManager.cpp)

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString() : m_length(0)
        {
            m_buffer[0] = 0;
            m_dynamicBuffer.clear();
        }

        FixedString(const CharT* str) : m_length(0)
        {
            m_buffer[0] = 0;
            m_dynamicBuffer.clear();
            Append(str);
        }

    private:
        void Append(const CharT* str);

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00 used once the text no longer fits the inline buffer
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };

    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedVector<T, N, ?, Alloc>, reduced)
    template <class T, int N, int A, class Alloc>
    class FixedVector
    {
    public:
        FixedVector() : m_size(0) {}

        std::vector<T, Alloc> m_dynamicBuffer;      // 00
        unsigned __int64 m_size;                    // 18
        T m_buffer[N];                              // 20
    };
}

    // src: PC_PDB_2019 (bnet::_impl::FixedString<N, ?, ?, Alloc>)
    template <int N, int A, int B, class Alloc>
    class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
    {
    public:
        FixedString() {}
        FixedString(const char* str) : _detail::FixedString<char, N, A, B, Alloc>(str) {}
    };

    // src: PC_PDB_2019 (bnet::_impl::FixedVector<T, N, ?, Alloc>)
    template <class T, int N, int A, class Alloc>
    class FixedVector : public _detail::FixedVector<T, N, A, Alloc>
    {
    };
}

    // src: PC_PDB_2019 (bnet::Country)
    enum Country
    {
    };

    // src: PC_PDB_2019 (bnet::Language)
    enum Language
    {
    };

    // src: PC_PDB_2019 (bnet::AccountQuickCreationInfo)
    class AccountQuickCreationInfo
    {
    public:
        AccountQuickCreationInfo(const char* email, Country country, Language language, bool newsOfferOptIn,
                                 bool coppaCompliant);

        _impl::FixedString<96, 1, 1, _impl::StdAllocator<char> > m_email;                // 000
        Country m_country;                                                              // 080
        Language m_language;                                                            // 084
        bool m_newsOfferOptIn;                                                          // 088
        bool m_coppaCompliant;                                                          // 089
        _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > m_username;             // 090
        _impl::FixedVector<int, 16, 1, _impl::StdAllocator<int> > m_legalDocuments;      // 0f0
        bool m_emailVerificationRequired;                                               // 150
    };

    AccountQuickCreationInfo::AccountQuickCreationInfo(const char* email, Country country, Language language,
                                                       bool newsOfferOptIn, bool coppaCompliant) :
        m_email(email),
        m_country(country),
        m_language(language),
        m_newsOfferOptIn(newsOfferOptIn),
        m_coppaCompliant(coppaCompliant),
        m_emailVerificationRequired(false)
    {
    }
}
}   // namespace ns_bnet_AccountQuickCreationInfo_ctor

// @f4 0x1425bd3e0
namespace ns_BSPlatform_BSEntitlement_ctor_BSBNetAccountManager {

template <typename CharT, int Size, typename Policy>
class BSStringT {
public:
    char* data;
    uint16_t dataLen;
    uint16_t bufLen;

    BSStringT(const BSStringT& other) : data(0), dataLen(0), bufLen(0) {
        Set(other.data ? other.data : "", 0);
    }
    ~BSStringT();
    bool Set(const char* str, uint64_t maxLen);
};

namespace BSPlatform {

class BSEntitlement {
public:
    enum Status {
        kStatus_None = 0
    };

    int iEntitlementId;
    int iMappingId;
    Status eStatus;
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;

    // src: PC_PDB_2019 0x1425bd3e0
    BSEntitlement(BSEntitlement const& __that);
};

BSEntitlement::BSEntitlement(BSEntitlement const& __that)
    : iEntitlementId(__that.iEntitlementId)
    , iMappingId(__that.iMappingId)
    , eStatus(__that.eStatus)
    , sName(__that.sName)
    , sDescription(__that.sDescription) {}

}
}   // namespace ns_BSPlatform_BSEntitlement_ctor_BSBNetAccountManager

// @f4 0x1425bd480  sdk/bethesdanet/bnet-sdk-cpp/include/legal/legalformat.h:23
namespace ns_bnet_Legal_DocumentFormat_ctor {
namespace std
{
struct __declspec(dllimport) _Container_base0
{
    void _Orphan_all();
};

template <class T, class Alloc>
class vector : public _Container_base0
{
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;

    vector()
        : _Myfirst(0)
        , _Mylast(0)
        , _Myend(0)
    {
    }

    ~vector();

    void clear()
    {
        this->_Orphan_all();
        this->_Mylast = this->_Myfirst;
    }
};
} // namespace std

namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
};

namespace _detail
{
template <class CharT, size_t InlineCap, int A, int B, class Alloc>
class FixedString
{
public:
    std::vector<CharT, Alloc> m_heap;
    size_t m_len;
    CharT m_buf[InlineCap];

    FixedString(const CharT* str)
        : m_heap()
        , m_len(0)
    {
        m_buf[0] = 0;
        m_heap.clear();
        Append(str);
    }

private:
    void Append(const CharT* str);
};
} // namespace _detail

template <size_t InlineCap, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, InlineCap, A, B, Alloc>
{
public:
    FixedString(const char* str)
        : _detail::FixedString<char, InlineCap, A, B, Alloc>(str)
    {
    }
};
} // namespace _impl

namespace Legal
{
class DocumentFormat
{
public:
    DocumentFormat(char const* customFormat);

private:
    _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_format;
};
} // namespace Legal
} // namespace bnet

// src: PC_PDB_2019 0x1425bd480
bnet::Legal::DocumentFormat::DocumentFormat(char const* customFormat)
    : m_format(customFormat)
{
}
}   // namespace ns_bnet_Legal_DocumentFormat_ctor

// @f4 0x1425bd4e0  sdk/bethesdanet/bnet-sdk-cpp/include/ExternalAuthInfo.h:71
namespace ns_bnet_ExternalAuthInfo_ctor_BSBNetAccountManager {
namespace std
{
// src: runtime import for the release container base.
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet
{
enum AuthScheme : int; // src: PC_PDB_2019 0x1425bd4e0

namespace _impl
{
template <class CharT>
class StdAllocator; // src: PC_PDB_2019 0x1425bfa10

namespace _detail
{
// src: reasoned from the heap buffer's begin, end, and capacity pointers.
template <class CharT>
class FixedStringStorage : private std::_Container_base0
{
public:
    FixedStringStorage() : m_begin(0), m_end(0), m_capacityEnd(0) {}
    ~FixedStringStorage();

    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    const CharT* Data() const
    {
        return m_begin;
    }

    bool HasCapacity() const
    {
        return m_capacityEnd != m_begin;
    }

private:
    CharT* m_begin;
    CharT* m_end;
    CharT* m_capacityEnd;
};

// src: PC_PDB_2019 0x1425bc490
template <class CharT, size_t Capacity, bool AllowOverflow, bool NullTerminated, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_size(0)
    {
        m_buffer[0] = CharT();
        m_dynamic.Clear();
        Append(other.Data(), other.Size());
    }

private:
    const CharT* Data() const
    {
        return m_dynamic.HasCapacity() ? m_dynamic.Data() : m_buffer;
    }

    size_t Size() const
    {
        return m_size;
    }

    void Append(const CharT* text, size_t size); // src: PC_PDB_2019 0x1425bfa10

    // src: reasoned from the heap storage, length, and inline character buffer.
    FixedStringStorage<CharT> m_dynamic;
    size_t m_size;
    CharT m_buffer[Capacity];
};
}

// src: PC_PDB_2019 0x1425c1430
template <size_t Capacity, bool AllowOverflow, bool NullTerminated, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, NullTerminated, Allocator>
{
};
}

// src: PC_PDB_2019 0x1425bd4e0
struct ExternalAuthInfo
{
    virtual ~ExternalAuthInfo();

protected:
    ExternalAuthInfo(const ExternalAuthInfo& other);

private:
    AuthScheme m_scheme;
    _impl::FixedString<1024, true, true, _impl::StdAllocator<char> > m_payload;
};

// src: PC_PDB_2019 0x1425bd4e0
ExternalAuthInfo::ExternalAuthInfo(const ExternalAuthInfo& other)
    : m_scheme(other.m_scheme), m_payload(other.m_payload)
{
}
}
}   // namespace ns_bnet_ExternalAuthInfo_ctor_BSBNetAccountManager

// @f4 0x1425bd570
namespace ns_bnet_SteamExternalAuthInfo_ctor_BSBNetAccountManager {
// Base constructor of the object.
void bnet_ExternalAuthInfo_ctor_BSBNetAccountManager(ConstructedObject* object);

extern const char bnet_SteamExternalAuthInfo_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* bnet_SteamExternalAuthInfo_ctor_BSBNetAccountManager(ConstructedObject* object)
{
    bnet_ExternalAuthInfo_ctor_BSBNetAccountManager(object);
    object->vtable = &bnet_SteamExternalAuthInfo_vftable;
    return object;
}
}   // namespace ns_bnet_SteamExternalAuthInfo_ctor_BSBNetAccountManager

// @f4 0x1425bd5a0  sdk/bethesdanet/bnet-sdk-cpp/include/ExternalAuthInfo.h:209
namespace ns_bnet_SteamExternalAuthInfo_ctor_uchar {
extern unsigned char imp_Orphan_all_Container_base0_std_QEAAXXZ[]; extern unsigned char bnet_impl_detail_ToValue_ctor_helper_global[];
extern unsigned char bnet_ExternalAuthInfo_vftable[]; extern unsigned char bnet_SteamExternalAuthInfo_vftable_global[];
typedef void (*Fn)(void*);
struct Tmp {
    __int64 data, size, capacity;
    char rest[1032];
    ~Tmp() { if (data) { (*(Fn*)imp_Orphan_all_Container_base0_std_QEAAXXZ)(this); (*(Fn*)bnet_impl_detail_ToValue_ctor_helper_global)((void*)data); } data = 0; size = 0; capacity = 0; }
};
Tmp bnet_SteamExternalAuthInfo_SetPayload();
void bnet_impl_detail_FixedString_ctor_char_1024(__int64, const Tmp&);
inline void base_init(__int64 a0, const Tmp& t)
{
    *(__int64*)a0 = (__int64)bnet_ExternalAuthInfo_vftable;
    *(int*)(a0 + 8) = 2;
    bnet_impl_detail_FixedString_ctor_char_1024(a0 + 16, t);
}
__int64 bnet_SteamExternalAuthInfo_ctor_uchar(__int64 self)
{
    base_init(self, bnet_SteamExternalAuthInfo_SetPayload());
    *(__int64*)self = (__int64)bnet_SteamExternalAuthInfo_vftable_global;
    return self;
}
}   // namespace ns_bnet_SteamExternalAuthInfo_ctor_uchar

// @f4 0x1425bd620  sdk/bethesdanet/bnet-sdk-cpp/include/account/AccountAuthenticationStatus.h:119
namespace ns_bnet_AccountAuthenticationStatus_System_ctor {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class T, class Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~vector();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

template <size_t N, int A, int B, class Allocator = StdAllocator<char> >
class FixedString {
public:
    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];

    ~FixedString();
    FixedString() {
        m_length = 0;
        m_buffer[0] = 0;
        ((std::_Container_base0*)&m_dynamicBuffer)->_Orphan_all();
        m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
    }
};

} // namespace _impl

namespace AccountAuthenticationStatus {

class System {
public:
    int m_systemStatus;
    unsigned __int64 m_error;
    int m_httpStatus;
    int m_httpCode;
    _impl::FixedString<256, 1, 1, _impl::StdAllocator<char> > m_serverMessage;
    _impl::FixedString<256, 1, 1, _impl::StdAllocator<char> > m_additionalInformation;

    System();
};

} // namespace AccountAuthenticationStatus
} // namespace bnet

bnet::AccountAuthenticationStatus::System::System() // src: PC_PDB_2019 0x1425bd620
    : m_systemStatus(2), m_error(0), m_httpStatus(-1), m_httpCode(-1)
{
}
}   // namespace ns_bnet_AccountAuthenticationStatus_System_ctor

// @f4 0x1425bd6d0
namespace ns_BSPlatform_BSAsyncRequest_dtor_BSEntitlement {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_BSEntitlement (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425bd6d0)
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

void BSPlatform_BSAsyncRequest_dtor_BSEntitlement(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_BSEntitlement

// @f4 0x1425bd750
namespace ns_BSPlatform_BSAsyncRequest_dtor_BSLegalDocument {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_BSLegalDocument (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425bd750)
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

void BSPlatform_BSAsyncRequest_dtor_BSLegalDocument(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_BSLegalDocument

// @f4 0x1425bd860  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_LegalDocument {
namespace bnet {
class HttpResponseInfo { public: char unk[0x428]; };
class LegalDocument;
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
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback();
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> LegalCallback;

// src: PC_PDB_2019 0x1425bd860
template <>
LegalCallback::~Callback() {
}
}   // namespace ns_bnet_Callback_dtor_LegalDocument

// @f4 0x1425bd8b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_Vector {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425bd8b0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_Vector

// @f4 0x1425bd900  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_AccountLinkingResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425bd900
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_AccountLinkingResult

// @f4 0x1425bd950  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_AccountResult {

class AccountResult;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    unsigned __int64 m_operationId;
    bool m_dataSet;
};

class AccountAuthenticationStatus
{
public:
    char m_data[0x258];
};

// destroys the elements of an array, last one first
void eh_vector_destructor_iterator(void* base, unsigned __int64 size, int count, void (*dtor)(void*));
void bnet_AccountAuthenticationStatus_System_dtor(void* status);

class CallbackState : public BaseCallback
{
public:
    virtual ~CallbackState()
    {
        eh_vector_destructor_iterator(m_status, sizeof(AccountAuthenticationStatus), 5, bnet_AccountAuthenticationStatus_System_dtor);
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    AccountResult* m_ptr;
    void (*m_deleter)(AccountResult*);
    unsigned __int64 m_error;
    AccountAuthenticationStatus m_status[5];
};

// src: PC_PDB_2019 0x1425bd950
void bnet_Callback_dtor_UniquePtr(CallbackState* self)
{
    self->CallbackState::~CallbackState();
}

}   // namespace ns_bnet_Callback_dtor_AccountResult

// @f4 0x1425bd9d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_bnet_std_BSBNetAccountManager {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_BSPlatform_BSBNetAccountManager(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_bnet_std_BSBNetAccountManager

// @f4 0x1425bd9e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_LegalDocument_5 {
namespace bnet {
class HttpResponseInfo { public: char unk[0x428]; };
class LegalDocument;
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
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace BSPlatform { class BSBNetAccountManager; }
namespace bnet {
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual ~CallbackBind();
    L* m_listener;
};
}
typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSBNetAccountManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425bd9e0
template <>
LegalCallbackBind::~CallbackBind() {
}
}   // namespace ns_bnet_CallbackBind_dtor_LegalDocument_5

// @f4 0x1425bda30  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_Vector {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425bda30
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_Vector

// @f4 0x1425bda80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_AccountLinkingResult {
namespace bnet {
class HttpResponseInfo { public: char unk[0x428]; };
class LegalDocument;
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
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace BSPlatform { class BSBNetAccountManager; }
namespace bnet {
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual ~CallbackBind();
    L* m_listener;
};
}
namespace bnet { class AccountLinkingResult; }
typedef bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSBNetAccountManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425bda80
template <>
LegalCallbackBind::~CallbackBind() {
}
}   // namespace ns_bnet_CallbackBind_dtor_AccountLinkingResult

// @f4 0x1425bdad0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_AccountResult {
namespace BSPlatform { class BSBNetAccountManager; }

namespace bnet {
class AccountResult;
template <class T> class UniquePtr;

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        ~System();
        char data[0x258];
    };
};

struct CleanupHolder
{
    void* m_obj;                // 0x18
    void (*m_fct)(void*);       // 0x20
    ~CleanupHolder()
    {
        if (m_fct)
            m_fct(m_obj);
        m_obj = 0;
    }
};

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
};

template <class R, class A> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    char pad08[0x18 - 0x08];
    CleanupHolder cleanup;      // 0x18
    char pad28[0x30 - 0x28];
    AccountAuthenticationStatus::System systems[5];    // 0x30
};

template <class C, class L> class CallbackBind : public C
{
public:
    virtual ~CallbackBind();
    L* m_listener;
    void* m_fct;
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>, BSPlatform::BSBNetAccountManager> AccountCallbackBind;

// src: PC_PDB_2019 0x1425bdad0
template <>
bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>, BSPlatform::BSBNetAccountManager>::~CallbackBind()
{
}
}   // namespace ns_bnet_CallbackBind_dtor_AccountResult

// @f4 0x1425bdb40  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_bool {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_bool(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_CallbackBind_dtor_bool

// @f4 0x1425bdb50
namespace ns_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace ns_bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425bdb90
namespace ns_bnet_impl_detail_FixedString_dtor_char_1024 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void bnet_impl_detail_FixedString_dtor_char_1024(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_1024

// @f4 0x1425bdbd0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:138
namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_dtor {
// src: PC_PDB_2019 0x1425bdbd0

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
template <class T, size_t N, bool B, class A> class FixedVector;

// The heap part of the vector: it frees its block when it goes away.
template <class T>
struct HeapVector : std::_Container_base0
{
    ~HeapVector()
    {
        if (m_begin)
        {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
            m_begin = 0;
            m_end = 0;
            m_limit = 0;
        }
    }

    T* m_begin;
    T* m_end;
    T* m_limit;
};

template <class T, size_t N, bool B>
class FixedVector<T, N, B, StdAllocator<T> >
{
public:
    ~FixedVector();

private:
    HeapVector<T> m_heap;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];
};

template <class T, size_t N, bool B>
FixedVector<T, N, B, StdAllocator<T> >::~FixedVector()
{
    if (m_heap.m_begin != m_heap.m_end)
    {
        m_heap._Orphan_all();
        m_heap.m_end = m_heap.m_begin;
    }
    m_size = 0;
}

template class FixedVector<int, 16, 1, StdAllocator<int> >;
}
}

}   // namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_dtor

// @f4 0x1425bdc40
namespace ns_bnet_Optional_bnet_Country_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_bnet_Country_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_Country_1_dtor

// @f4 0x1425bdc50  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:166
namespace ns_bnet_detail_Optional_bnet_Country_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_bnet_Country_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_Country_dtor

// @f4 0x1425bdc60  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_bnet_ExternalAuthInfo_dtor {
void bnet_UniquePtr_bnet_ExternalAuthInfo_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_ExternalAuthInfo_dtor

// @f4 0x1425bdca0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_bnet_SteamExternalAuthInfo_dtor {
void bnet_UniquePtr_bnet_SteamExternalAuthInfo_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_SteamExternalAuthInfo_dtor

// @f4 0x1425bdce0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument {
void bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument

// @f4 0x1425bdd20  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo {
void bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo

// @f4 0x1425bdd60  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo {
void bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo

// @f4 0x1425bdda0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus {
void bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus

// @f4 0x1425bdde0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor {
void bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor

// @f4 0x1425bde20  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_bnet_std_BSBNetAccountManager {
void bnet_UniquePtr_dtor_bnet_std_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_bnet_std_BSBNetAccountManager

// @f4 0x1425bde60  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_LegalDocument_BSBNetAccountManager {
void bnet_UniquePtr_dtor_LegalDocument_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_LegalDocument_BSBNetAccountManager

// @f4 0x1425bdea0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_Vector_Entitlements_Item_BSBNetAccountManager {
void bnet_UniquePtr_dtor_Vector_Entitlements_Item_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_Vector_Entitlements_Item_BSBNetAccountManager

// @f4 0x1425bdee0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_AccountLinkingResult_BSBNetAccountManager {
void bnet_UniquePtr_dtor_AccountLinkingResult_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_AccountLinkingResult_BSBNetAccountManager

// @f4 0x1425bdf20  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager {
void bnet_UniquePtr_dtor_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager

// @f4 0x1425bdf60  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_bool {
void bnet_UniquePtr_dtor_bool(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_bool

// @f4 0x1425bdfa0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_FixedVector_LegalDocument {
void bnet_UniquePtr_dtor_FixedVector_LegalDocument(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_dtor_FixedVector_LegalDocument

// @f4 0x1425bdfe0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_dtor {
void bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_dtor

// @f4 0x1425be020  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_bnet_AccountLinkingResult_dtor {
void bnet_UniquePtr_bnet_AccountLinkingResult_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_AccountLinkingResult_dtor

// @f4 0x1425be060  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_bnet_AccountResult_dtor {
void bnet_UniquePtr_bnet_AccountResult_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_AccountResult_dtor

// @f4 0x1425be0a0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_bnet_User_dtor {
void bnet_UniquePtr_bnet_User_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_User_dtor

// @f4 0x1425be110  VC/functional:516
namespace ns_std_Func_class_dtor_BSBNetAccountManager {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSBNetAccountManager(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSBNetAccountManager

// @f4 0x1425be180  VC/functional:637
namespace ns_std_function_dtor_BSPlatform_char {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSPlatform_char();
};

void ObjectStub::std_function_dtor_BSPlatform_char()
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
}   // namespace ns_std_function_dtor_BSPlatform_char

// @f4 0x1425be1d0  VC/vector:899
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_dtor {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_int_bnet_impl_StdAllocator_int_dtor(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_dtor

// @f4 0x1425be210
namespace ns_bnet_AccountAuthenticationStatus_dtor {
void bnet_AccountAuthenticationStatus_System_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

void bnet_AccountAuthenticationStatus_dtor(void* apArg1)
{
    eh_vector_destructor_iterator(apArg1, 0x258, 5, bnet_AccountAuthenticationStatus_System_dtor);
}
}   // namespace ns_bnet_AccountAuthenticationStatus_dtor

// @f4 0x1425be230
namespace ns_bnet_AccountQuickCreationInfo_dtor {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
}

namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
struct BNetVector : public std::_Container_base0 {
    T* m_first;
    T* m_last;
    T* m_end;

    void clear() {
        T* first = m_first;
        if (first != m_last) {
            _Orphan_all();
            m_last = m_first;
        }
    }

    ~BNetVector() {
        if (m_first != 0) {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(m_first);
            m_first = 0;
            m_last = 0;
            m_end = 0;
        }
    }
};

template <size_t N>
class FixedString : public BNetVector<char> {
public:
    uint8_t m_pad[N + 8];
};

template <class T, size_t N>
class FixedVector : public BNetVector<T> {
public:
    ~FixedVector() {
        this->clear();
        m_extra = 0;
    }

    uint64_t m_extra;
    T m_buf[N];
};

} // namespace _impl

class AccountQuickCreationInfo {
public:
    ~AccountQuickCreationInfo();

    _impl::FixedString<96> m_email;
    uint32_t m_country;
    uint32_t m_language;
    bool m_newsOfferOptIn;
    bool m_coppaCompliant;
    _impl::FixedString<64> m_username;
    _impl::FixedVector<int, 16> m_legalDocuments;
    bool m_emailVerificationRequired;
};

// src: PC_PDB_2019 0x1425be230
AccountQuickCreationInfo::~AccountQuickCreationInfo() {
}

} // namespace bnet
}   // namespace ns_bnet_AccountQuickCreationInfo_dtor

// @f4 0x1425be300
namespace ns_BSPlatform_BSEntitlement_dtor {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct BSStringT
{
    ~BSStringT()
    {
        char* p = pString;
        if (p)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
            pString = 0;
        }
    }
    char* pString;
    uint16_t sLen;
};

namespace BSPlatform {

class BSEntitlement
{
public:
    ~BSEntitlement();

    int iEntitlementId;     // 0x00
    int iMappingId;         // 0x04
    int eStatus;            // 0x08
    int pad0c;
    BSStringT sName;        // 0x10
    BSStringT sDescription; // 0x20
};

// src: PC_PDB_2019 0x1425be300
BSEntitlement::~BSEntitlement()
{
}

}
}   // namespace ns_BSPlatform_BSEntitlement_dtor

// @f4 0x1425be3b0
namespace ns_bnet_Legal_DocumentFormat_dtor {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct DocumentFormat : std::_Container_base0
{
	void* m_format_m_dynamicBuffer__Myfirst;
	void* m_format_m_dynamicBuffer__Mylast;
	void* m_format_m_dynamicBuffer__Myend;
};

void bnet_Legal_DocumentFormat_dtor(DocumentFormat* apThis)
{
	if (apThis->m_format_m_dynamicBuffer__Myfirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->m_format_m_dynamicBuffer__Myfirst);
		apThis->m_format_m_dynamicBuffer__Myfirst = 0;
		apThis->m_format_m_dynamicBuffer__Mylast = 0;
		apThis->m_format_m_dynamicBuffer__Myend = 0;
	}
}
}   // namespace ns_bnet_Legal_DocumentFormat_dtor

// @f4 0x1425be3f0  sdk/bethesdanet/bnet-sdk-cpp/include/ExternalAuthInfo.h:25
namespace ns_bnet_ExternalAuthInfo_dtor {
extern const void* const bnet_ExternalAuthInfo_vftable[];
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* container);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Object
{
    void* begin;
    void* end;
    void* limit;
};

struct ExternalAuthInfo
{
    const void* const* vtable;
    uint64_t unk08;
    Object m_payload;
};

void bnet_ExternalAuthInfo_dtor(ExternalAuthInfo* object)
{
    object->vtable = bnet_ExternalAuthInfo_vftable;

    Object* buffer = &object->m_payload;
    if (buffer->begin != 0)
    {
        imp_Orphan_all_Container_base0_std_QEAAXXZ(buffer);
        bnet_impl_detail_ToValue_ctor_helper(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->limit = 0;
    }
}
}   // namespace ns_bnet_ExternalAuthInfo_dtor

// @f4 0x1425be430
namespace ns_bnet_SteamExternalAuthInfo_dtor {
extern void* bnet_ExternalAuthInfo_vftable[]; // ??_7ExternalAuthInfo@bnet@@6B@
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block); // frees vector storage

struct Vector;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(Vector* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer.
struct Vector
{
    void Tidy()
    {
        if (first)
        {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = NULL;
            last = NULL;
            end = NULL;
        }
    }

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

// src: RTTI (bnet::ExternalAuthInfo)
struct SteamExternalAuthInfo
{
    void bnet_SteamExternalAuthInfo_dtor(); // destructor

    void**           vtable; // 0x00
    void*            unk08;
    Vector data;   // 0x10
};

void SteamExternalAuthInfo::bnet_SteamExternalAuthInfo_dtor()
{
    vtable = bnet_ExternalAuthInfo_vftable;
    data.Tidy();
}
}   // namespace ns_bnet_SteamExternalAuthInfo_dtor

// @f4 0x1425be470
namespace ns_bnet_AccountAuthenticationStatus_System_dtor {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct System {
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
    void* unk28;
    uint8_t unk30[0x108];
    void* unk138;
    void* unk140;
    void* unk148;
};

extern "C" void bnet_AccountAuthenticationStatus_System_dtor(System* self)
{
    void* rbx = &self->unk138;
    void* rdi = self;
    if (*reinterpret_cast<void**>(rbx) != nullptr) {
        reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(rbx);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(*reinterpret_cast<void**>(rbx));
        *reinterpret_cast<void**>(rbx) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x10) = nullptr;
    }
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x18) != nullptr) {
        reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(reinterpret_cast<uint8_t*>(rdi) + 0x18);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x18));
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x18) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x20) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x28) = nullptr;
    }
}
}   // namespace ns_bnet_AccountAuthenticationStatus_System_dtor

// @f4 0x1425be4f0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_operator_assign_LegalDocument {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_LegalDocument

// @f4 0x1425be560  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_operator_assign

// @f4 0x1425be5d0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_AccountLinkingResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_AccountLinkingResult_operator_assign

// @f4 0x1425be640  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_AccountResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_AccountResult_operator_assign

// @f4 0x1425be6b0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_User_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_User_operator_assign

// @f4 0x1425be720
namespace ns_BSPlatform_BSEntitlement_operator_assign {
extern char str_empty[];

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* destination, const char* source, int flags);

struct DialogueEntry
{
    uint32_t index;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    const char* name;
    void* unk18;
    const char* text;
};

DialogueEntry* BSPlatform_BSEntitlement_operator_assign(DialogueEntry* destination, const DialogueEntry* source)
{
    destination->index = source->index;
    uint32_t* slot = (uint32_t*)&destination->name;
    slot[-3] = source->unk04;
    slot[-2] = source->unk08;

    const char* name = source->name != 0 ? source->name : str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(slot, name, 0);

    const char* text = source->text != 0 ? source->text : str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&destination->text, text, 0);

    return destination;
}
}   // namespace ns_BSPlatform_BSEntitlement_operator_assign

// @f4 0x1425be910  VC/functional:516
namespace ns_std_Func_class_operator_call_BSEntitlement {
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

void std_Func_class_operator_call_BSEntitlement(char* apThis, int _Vx0, void* _Vx1)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSEntitlement

// @f4 0x1425be950  VC/functional:516
namespace ns_std_Func_class_operator_call_BSLegalDocument {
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

void std_Func_class_operator_call_BSLegalDocument(char* apThis, int _Vx0, void* _Vx1)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSLegalDocument

// @f4 0x1425be990  VC/functional:516
namespace ns_std_Func_class_operator_call_BSBNetAccountManager {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call(); }
struct Impl { virtual void _Copy(); virtual void _Move(); virtual void call(int* a, unsigned long long* b, const char** c, const char** d); };
struct FuncClass
{
    char unk00[0x18];
    Impl* _Impl;
    void std_Func_class_operator_call_BSBNetAccountManager(int r, unsigned long long _Move, const char* v2, const char* v3) const;
};
// src: PC_PDB_2019 0x1425be990
void FuncClass::std_Func_class_operator_call_BSBNetAccountManager(int _Vx0, unsigned long long _Vx1, const char* _Vx2, const char* _Vx3) const
{
    if (_Impl == 0)
        std::_Xbad_function_call();
    _Impl->call(&_Vx0, &_Vx1, &_Vx2, &_Vx3);
}
}   // namespace ns_std_Func_class_operator_call_BSBNetAccountManager

// @f4 0x1425be9e0  VC/functional:1269
namespace ns_std_Pmf_wrap_operator_call_BSEntitlement {
extern "C" void std_Pmf_wrap_operator_call_BSEntitlement(void* self, void* _Pfnobj, uint32_t _V0, void* _V1, void* _V2, void* _V3, void* _V4)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(_Pfnobj, _V0, _V1, _V2, _V3, _V4);
}
}   // namespace ns_std_Pmf_wrap_operator_call_BSEntitlement

// @f4 0x1425bea30  VC/functional:1269
extern "C" void std_Pmf_wrap_operator_call_BSLegalDocument(void* self, void* _Pfnobj, uint32_t _V0, void* _V1, void* _V2, void* _V3, void* _V4)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(_Pfnobj, _V0, _V1, _V2, _V3, _V4);
}

// @f4 0x1425bea80  VC/functional:1269
struct Dispatcher
{
    void (*invoke)(void* context, uint32_t value, void* data, void* extra);
};

void std_Pmf_wrap_operator_call_BSBNetAccountManager(Dispatcher* object, void* context, uint32_t value, void* data, void* extra)
{
    object->invoke(context, value, data, extra);
}

// @f4 0x1425beab0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:189
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_char_1024 {
void bnet_impl_detail_FixedString_Append_char_1024(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_char_1024(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_1024(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_char_1024

// @f4 0x1425bead0
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSEntitlement {
class AsyncRequest;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSPlatform_BSAsyncRequest_dtor_BSEntitlement(AsyncRequest* model);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

class AsyncRequest
{
public:
    // Releases the base-class state and, when the delete flag is set, the object's memory. Returns this.
    AsyncRequest* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSEntitlement(uint32_t deleteFlags);
};

AsyncRequest* AsyncRequest::BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSEntitlement(uint32_t deleteFlags)
{
    BSPlatform_BSAsyncRequest_dtor_BSEntitlement(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSEntitlement

// @f4 0x1425beb30
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSLegalDocument {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSLegalDocument(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSLegalDocument(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSLegalDocument(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSLegalDocument

// @f4 0x1425beb90
namespace ns_bnet_Callback_scalar_deleting_dtor_LegalDocument {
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

// src: PC_PDB_2019 0x1425beb90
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
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_LegalDocument

// @f4 0x1425bec20
namespace ns_bnet_Callback_scalar_deleting_dtor_Vector {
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

// src: PC_PDB_2019 0x1425bec20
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
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_Vector

// @f4 0x1425becb0
namespace ns_bnet_Callback_scalar_deleting_dtor_AccountLinkingResult {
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

// src: PC_PDB_2019 0x1425becb0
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
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_AccountLinkingResult

// @f4 0x1425bed40
namespace ns_bnet_Callback_scalar_deleting_dtor_AccountResult {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace bnet {

enum BNetError { BNetError_None };

class AccountResult;

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    T* ptr;                 // 0x00
    void (*deleter)(T*);    // 0x08
};

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        ~System();
        uint64_t data[0x258 / 8];
    };

    System systems[5];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    void* bnet_Callback_scalar_deleting_dtor_AccountResult(uint32_t flags);

    R m_data;                   // 0x18
    BNetError m_error;          // 0x28
    A m_status;                 // 0x30
};


}

// src: PC_PDB_2019 0x1425bed40
template <class R, class A>
void* bnet::Callback<R, A>::bnet_Callback_scalar_deleting_dtor_AccountResult(uint32_t flags)
{
    this->Callback<R, A>::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}

namespace bnet {
template class Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_AccountResult

// @f4 0x1425bedf0
namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t bnet_BaseCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* bnet_Callback_bool_bnet_HttpResponseInfo_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = bnet_BaseCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_scalar_deleting_dtor

// @f4 0x1425bee40
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_BSBNetAccountManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t bnet_BaseCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* bnet_CallbackBind_scalar_deleting_dtor_bnet_std_void_t(void** self, uint32_t flags) {
    *self = bnet_BaseCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_BSBNetAccountManager

// @f4 0x1425bee90
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_LegalDocument_5 {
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

// src: PC_PDB_2019 0x1425bee90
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
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_LegalDocument_5

// @f4 0x1425bef20
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Vector {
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

// src: PC_PDB_2019 0x1425bef20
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
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Vector

// @f4 0x1425befb0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_AccountLinkingResult {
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

// src: PC_PDB_2019 0x1425befb0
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
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_AccountLinkingResult

// @f4 0x1425bf040
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_AccountResult {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace bnet {

enum BNetError { BNetError_None };

class AccountResult;

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    T* ptr;                 // 0x00
    void (*deleter)(T*);    // 0x08
};

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        ~System();
        uint64_t data[0x258 / 8];
    };

    System systems[5];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    void* bnet_CallbackBind_scalar_deleting_dtor_AccountResult(uint32_t flags);

    R m_data;                   // 0x18
    BNetError m_error;          // 0x28
    A m_status;                 // 0x30
};


}

// src: PC_PDB_2019 0x1425bed40
template <class R, class A>
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::`scalar deleting de in the 2019 PC symbols; placeholder name kept (deleting destructor with 1 parameters)
void* bnet::Callback<R, A>::bnet_CallbackBind_scalar_deleting_dtor_AccountResult(uint32_t flags)
{
    this->Callback<R, A>::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}

namespace bnet {
template class Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_AccountResult

// @f4 0x1425bf0f0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t bnet_BaseCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* bnet_CallbackBind_scalar_deleting_dtor_bool(void** self, uint32_t flags) {
    *self = bnet_BaseCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1425bf140
namespace ns_std_Func_base_scalar_deleting_dtor_BSEntitlement {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSEntitlement[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSEntitlement(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSEntitlement;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSEntitlement

// @f4 0x1425bf190
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSBNetAccountManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_17[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSBNetAccountManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_17;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSBNetAccountManager

// @f4 0x1425bf1e0
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_BSBNetAccountManager {
// Extern declarations from DECLS.txt and matching known functions
extern unsigned char std_Func_base_vftable_BSPlatform_BNetResult_uint64_16[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Matching declarations from pack.json callees
extern "C" void __fastcall MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, int a3);
extern "C" void __fastcall MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uinitFence);

// std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_BSBNetAccountManager: 79 bytes, scalar deleting destructor for std::_Func_base<...>, vtable slot 5
// thiscall: this in rcx, second arg in rdx (low byte tested) // src: PDB 1.10.155
void* __thiscall std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_BSBNetAccountManager(void* thisptr, int a2)
{
    // set vtable pointer at start of object
    *((void**)thisptr) = std_Func_base_vftable_BSPlatform_BNetResult_uint64_16;

    // test a2 & 1: if bit 0 clear, skip deallocation (same as je to end)
    if ((a2 & 1) == 0) {
        return thisptr;
    }

    // if MemoryManager_Instance_uiinitFence != 2, call UpdateInitState first
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((unsigned char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    // then call Deallocate
    MemoryManager_Deallocate((unsigned char*)&MemoryManager_Instance_cbuffer, thisptr, 0);
    return thisptr;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_BSBNetAccountManager

// @f4 0x1425bf230
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fb41d256 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_16[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_fb41d256(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_16;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fb41d256

// @f4 0x1425bf280
namespace ns_std_Func_impl_scalar_deleting_dtor_BSEntitlement {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSEntitlement[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BSEntitlement(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSEntitlement;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BSEntitlement

// @f4 0x1425bf2d0
namespace ns_std_Func_impl_scalar_deleting_dtor_BSBNetAccountManager_BSLegalDocument {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_17[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BSBNetAccountManager_BSLegalDocument(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_17;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425bf320
namespace ns_std_Func_impl_scalar_deleting_dtor_Pmf_wrap_BSBNetAccountManager {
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

void* std_Func_impl_scalar_deleting_dtor_Pmf_wrap_BSBNetAccountManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Pmf_wrap_BSBNetAccountManager

// @f4 0x1425bf370
namespace ns_BSPlatform_BSEntitlement_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Destructor of the entitlement object. // src: PDB 1.10.155
extern "C" void BSPlatform_BSEntitlement_dtor(void* self);
// Brings the memory manager's init state up to date if needed. // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
// Frees a block through the global allocator. // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* buffer, void* self, bool release);

// BSPlatform::BSEntitlement::`scalar deleting destructor' // src: PDB 1.10.155
void* BSPlatform_BSEntitlement_scalar_deleting_dtor(void* self, int flags)
{
    BSPlatform_BSEntitlement_dtor(self);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPlatform_BSEntitlement_scalar_deleting_dtor

// @f4 0x1425bf3d0
namespace ns_bnet_ExternalAuthInfo_scalar_deleting_dtor {
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);extern void* bnet_ExternalAuthInfo_vftable[];extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;struct Buffer{void* data;void* last;void* end;~Buffer(){if(data){imp_Orphan_all_Container_base0_std_QEAAXXZ(this);bnet_impl_detail_ToValue_ctor_helper(data);data=0;last=0;end=0;}}};struct ExternalAuthInfo{void* vtable;void* field8;Buffer buffer;~ExternalAuthInfo(){vtable=bnet_ExternalAuthInfo_vftable;}ExternalAuthInfo* bnet_ExternalAuthInfo_scalar_deleting_dtor(unsigned);};ExternalAuthInfo* ExternalAuthInfo::bnet_ExternalAuthInfo_scalar_deleting_dtor(unsigned flags){this->~ExternalAuthInfo();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace ns_bnet_ExternalAuthInfo_scalar_deleting_dtor

// @f4 0x1425bf460
namespace ns_bnet_SteamExternalAuthInfo_scalar_deleting_dtor {
// src: RTTI bnet::ExternalAuthInfo; F03 owned-vector deleting destructor reference.
struct Buffer;extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(Buffer*);extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);extern const unsigned char bnet_ExternalAuthInfo_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Buffer{void* first;void* last;void* end;void clear(){if(first){imp_Orphan_all_Container_base0_std_QEAAXXZ(this);bnet_impl_detail_ToValue_ctor_helper(first);first=0;last=0;end=0;}}};
struct SteamExternalAuthInfo{const void* vptr;void* field8;Buffer data;SteamExternalAuthInfo* bnet_SteamExternalAuthInfo_scalar_deleting_dtor(unsigned);};
SteamExternalAuthInfo* SteamExternalAuthInfo::bnet_SteamExternalAuthInfo_scalar_deleting_dtor(unsigned flags){vptr=bnet_ExternalAuthInfo_vftable;data.clear();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_bnet_SteamExternalAuthInfo_scalar_deleting_dtor

// @f4 0x1425bf4f0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_Add_BSBNetAccountManager {
// src: PC_PDB_2019 0x1425bf4f0

namespace BSPlatform {
class BSEntitlement {
public:
    BSEntitlement(const BSEntitlement& other);
    int iEntitlementId;
    int iMappingId;
    int eStatus;
    unsigned char pad0c[4];
    unsigned char sName[16];
    unsigned char sDescription[16];
};
}

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// Hands the array's allocator to the untyped base for the length of one call.
struct Functor {
    Functor(BSTArrayHeapAllocator* apAllocator) : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(apAllocator) {}
    ~Functor() { vtable = BSTArrayBase_IAllocatorFunctor_vftable; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


class Arr {
public:
    BSPlatform::BSEntitlement* Data() const
    {
        return (BSPlatform::BSEntitlement*)allocator.data;
    }
    unsigned int Add(const BSPlatform::BSEntitlement& amValue);
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

unsigned int Arr::Add(const BSPlatform::BSEntitlement& amValue)
{
    unsigned int index;
    {
        Functor functor(&allocator);
        index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 0x30u);
    }
    new (&Data()[index]) BSPlatform::BSEntitlement(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_Add_BSBNetAccountManager

// @f4 0x1425bf580  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_Add_BSBNetAccountManager_2 {
// src: PDB 1.10.155

namespace BSPlatform {
class BSEntitlement {
public:
    uint8_t unk00[0x30];
};
}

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
private:
    template <class U>
    void ConstructItems(uint32_t idx, uint32_t count, U item);
public:
    uint32_t Add(const T& item);
};

template <>
uint32_t BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::Add(const BSPlatform::BSEntitlement& aValue) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSPlatform::BSEntitlement));
    }
    if (idx != 0xffffffffu) {
        ConstructItems<const BSPlatform::BSEntitlement&>(idx, 1, aValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_Add_BSBNetAccountManager_2

// @f4 0x1425bf600  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Add_BSBNetAccountManager {
template<class T,int Limit> class DynamicMemoryManagementPol {};
template<class T,int Limit,template<class,int> class Policy> class BSStringT : public Policy<T,Limit> {
public:
    T* pString;
    unsigned short sLen,sMaxLen;
};
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// Hands the array's allocator to the untyped base for the length of one call.
struct HeapAllocatorFunctorABI {
    HeapAllocatorFunctorABI(BSTArrayHeapAllocator* apAllocator) : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(apAllocator) {}
    ~HeapAllocatorFunctorABI() { vtable = BSTArrayBase_IAllocatorFunctor_vftable; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};
namespace BSPlatform {
class BSLegalDocument {
public:
    enum DocumentType { UNKNOWN_DOCUMENT };
    int iDocumentId;
    DocumentType eType;
    BSStringT<char,-1,DynamicMemoryManagementPol> sInternalName,sInternalType,sInternalURL;
    std::unique_ptr<char[]> upBody;
    BSLegalDocument(BSLegalDocument&& other);
};
}
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
    unsigned int Add(T&& amValue);
};
// src: PC_PDB_2019 0x1425bf600
template<>
unsigned int BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::Add(BSPlatform::BSLegalDocument&& amValue) {
    unsigned int index;
    {
        HeapAllocatorFunctorABI allocator(this);
        index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator),capacity,sizeof(BSPlatform::BSLegalDocument));
    }
    BSPlatform::BSLegalDocument* ploc=static_cast<BSPlatform::BSLegalDocument*>(data)+index;
    new(ploc)
        BSPlatform::BSLegalDocument(static_cast<BSPlatform::BSLegalDocument&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Add_BSBNetAccountManager

// @f4 0x1425bf690  sdk/bethesdanet/bnet-sdk-cpp/include/account/AccountQuickCreationInfo.h:106
namespace ns_bnet_AccountQuickCreationInfo_AddAcceptedLegalDocument {
namespace bnet {
namespace _impl {

template <typename T>
class StdAllocator {};

} // namespace _impl
} // namespace bnet

namespace std {

template <typename T, typename Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;

    void push_back(const T& val);
    bool empty() const { return _Myfirst == _Mylast; }
    size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
};

} // namespace std

namespace bnet {
namespace _impl {

template <typename T, size_t StaticCap, bool AllowDynamic, typename Alloc>
class FixedVector {
public:
    std::vector<T, Alloc> m_dynamic;
    size_t m_size;
    T m_static[StaticCap];

    void push_back(const T& val) {
        if (m_dynamic.empty()) {
            size_t newSize = m_size + 1;
            if (newSize > StaticCap) {
                CopyStaticToDynamic(newSize);
                m_dynamic.push_back(val);
                m_size = m_dynamic.size();
            } else {
                new (&m_static[newSize - 1]) T(val);
                ++m_size;
            }
        } else {
            m_dynamic.push_back(val);
            m_size = m_dynamic.size();
        }
    }

private:
    void CopyStaticToDynamic(size_t newCapacity);
};

} // namespace _impl

class AccountQuickCreationInfo {
public:
    uint8_t pad00[0xF0];
    _impl::FixedVector<int, 16, true, _impl::StdAllocator<int> > m_legalDocuments;

    void AddAcceptedLegalDocument(int documentId);
};

// src: PC_PDB_2019 0x1425bf690
void AccountQuickCreationInfo::AddAcceptedLegalDocument(int documentId) {
    m_legalDocuments.push_back(documentId);
}

} // namespace bnet
}   // namespace ns_bnet_AccountQuickCreationInfo_AddAcceptedLegalDocument

// @f4 0x1425bf740  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_32 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_32_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_32(void* self, const char* pSrc) {
    if (!pSrc) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(pSrc);
    bnet_impl_detail_FixedString_Append_32_uint64(self, pSrc, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_32

// @f4 0x1425bf7b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_32_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 31;
    }

    void bnet_impl_detail_FixedString_Append_32_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[32];
};

void FixedString::bnet_impl_detail_FixedString_Append_32_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_32_uint64

// @f4 0x1425bf9a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_1024 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_1024_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_1024(void* self, const char* pSrc) {
    if (!pSrc) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(pSrc);
    bnet_impl_detail_FixedString_Append_1024_uint64(self, pSrc, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_1024

// @f4 0x1425bfa10  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_1024_uint64 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern uint8_t str_FixedString_Warning_s_Add_BNET_FIXED_STR;
extern const char str_FixedString_size_exceeded_original_capac[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, void* category, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* string, size_t capacity);

struct FixedString {
    char* heapBegin;
    char* field_08;
    char* heapEnd;
    size_t length;
    char buffer[0x400];

    size_t HeapSize() { return heapEnd - heapBegin; }
    bool IsHeap() { return HeapSize() != 0; }
    size_t Capacity() { return HeapSize() != 0 ? HeapSize() - 1 : 0x3ff; }
};

static inline void LogWarning(const char* message)
{
    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, message);
    }
}

void bnet_impl_detail_FixedString_Append_1024_uint64(FixedString* string, const char* source, size_t count)
{
    if (source) {
        if (count != 0) {
            size_t newLength = string->length + count;
            bool heap = string->IsHeap();
            if (!heap && newLength <= string->Capacity()) {
                if (string->Capacity() < newLength) {
                    LogWarning("Source is bigger than available space on buffer");
                }
                size_t available = string->Capacity() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied);
                string->length += copied;
                string->buffer[string->length] = 0;
            } else {
                std_vector_char_bnet_impl_StdAllocator_char_resize(string, newLength + 1);
                if (!heap) {
                    LogWarning(str_FixedString_size_exceeded_original_capac);
                    memcpy(string->heapBegin, string->buffer, string->length + 1);
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count);
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    } else if (count != 0) {
        LogWarning("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_1024_uint64

// @f4 0x1425bfc00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_96 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_96_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_96(void* self, const char* pSrc) {
    if (!pSrc) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(pSrc);
    bnet_impl_detail_FixedString_Append_96_uint64(self, pSrc, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_96

// @f4 0x1425bfc70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_96_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 95;
    }

    void bnet_impl_detail_FixedString_Append_96_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[96];
};

void FixedString::bnet_impl_detail_FixedString_Append_96_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_96_uint64

// @f4 0x1425bff20  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_LegalDocument {
// src: PC_PDB_2019 0x1425bff20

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
}   // namespace ns_bnet_Callback_BaseClone_LegalDocument

// @f4 0x1425bff90  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_Vector {
// src: PC_PDB_2019 0x1425bff90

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
}   // namespace ns_bnet_Callback_BaseClone_Vector

// @f4 0x1425c0000  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_AccountLinkingResult {
// src: PC_PDB_2019 0x1425c0000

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
}   // namespace ns_bnet_Callback_BaseClone_AccountLinkingResult

// @f4 0x1425c0070  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_AccountResult {
// src: PC_PDB_2019 0x1425c0070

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
}   // namespace ns_bnet_Callback_BaseClone_AccountResult

// @f4 0x1425c00e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_BaseClone {
// src: PC_PDB_2019 0x1425c00e0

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
}   // namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_BaseClone

// @f4 0x1425c0150  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_bnet_std_BSBNetAccountManager {
bool bnet_impl_OnAssertFail(const char* apExpression, const char* apMessage, const char* apFile, int aiLine);

namespace BSPlatform { class BSBNetAccountManager; }

struct AccountCallbackBind
{
    void* vtable;
    int64_t iOperationId;
    char cPad10;
    char kResult[7];
    void* pUserData;
    char kResponse[0x448 - 0x20];
    BSPlatform::BSBNetAccountManager* pTarget;
    void (*pfnCallback)(BSPlatform::BSBNetAccountManager* apTarget, int64_t aiOperationId, const char* apResult, void* apUserData, const char* apResponse);

    void bnet_CallbackBind_Call_BSPlatform_BSBNetAccountManager();
};

void AccountCallbackBind::bnet_CallbackBind_Call_BSPlatform_BSBNetAccountManager()
{
    if (iOperationId == -1)
    {
        if (bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID", "OperationId not set.", "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/CallbackBind.h", 0x3c))
            __debugbreak();
    }
    pfnCallback(pTarget, iOperationId, kResult, pUserData, kResponse);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_BSBNetAccountManager

// @f4 0x1425c01b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_LegalDocument_5 {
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

// src: PC_PDB_2019 0x1425c01b0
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
}   // namespace ns_bnet_CallbackBind_Call_LegalDocument_5

// @f4 0x1425c0270  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_Vector {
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

// src: PC_PDB_2019 0x1425c0270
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
}   // namespace ns_bnet_CallbackBind_Call_Vector

// @f4 0x1425c0330  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_AccountLinkingResult {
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

// src: PC_PDB_2019 0x1425c0330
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
}   // namespace ns_bnet_CallbackBind_Call_AccountLinkingResult

// @f4 0x1425c03f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_AccountResult {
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
    char m_arg30[0xbb8];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425c03f0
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
}   // namespace ns_bnet_CallbackBind_Call_AccountResult

// @f4 0x1425c04b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_bool {
struct HttpResponseInfo
{
    uint8_t payload[0x428];
};

typedef void (*OperationCallback)(void* context, uint64_t operationId,
    bool success, void* userData, const HttpResponseInfo& result);

struct OnlineOperation
{
    const void* dispatch;
    uint64_t operationId;
    bool hasResult;
    bool success;
    void* userData;
    HttpResponseInfo result;
    void* callbackContext;
    OperationCallback callback;

    void bnet_CallbackBind_Call_bool();
};

extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* filename, int line);

void OnlineOperation::bnet_CallbackBind_Call_bool()
{
    if (operationId == static_cast<uint64_t>(-1) &&
        bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID",
            "OperationId not set.", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 60))
    {
        __debugbreak();
    }

    if (!hasResult)
        success = false;
    callback(callbackContext, operationId, success, userData, result);
}
}   // namespace ns_bnet_CallbackBind_Call_bool

// @f4 0x1425c0520  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_Clear {
extern "C" void BSPlatform_BSEntitlement_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPlatform_BSEntitlement_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_Clear

// @f4 0x1425c05a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_bnet_std_BSBNetAccountManager {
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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSBNetAccountManager(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c05a0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PC_PDB_2019 0x1425c05a0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSBNetAccountManager(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_BSBNetAccountManager

// @f4 0x1425c0600  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_LegalDocument_5 {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0600.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument Clone() const;
};

// src: PC_PDB_2019 0x1425c0600
bnet_UniquePtr_dtor_Callback_FixedVector_LegalDocument LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_LegalDocument_5

// @f4 0x1425c0660  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_Vector {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_3(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0660.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x1425c0660
bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_3(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_Vector

// @f4 0x1425c06c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_AccountLinkingResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_5(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_AccountLinkingResult_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c06c0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x1425c06c0
bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_AccountLinkingResult_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_5(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_AccountLinkingResult

// @f4 0x1425c0720  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_AccountResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus
{
public:
    ~bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_7(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus bnet_impl_UniquePtrFactory_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0720.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus Clone() const;
};

// src: PC_PDB_2019 0x1425c0720
bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_7(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_AccountResult

// @f4 0x1425c0780  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_bool {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bool_BSBNetAccountManager(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bool_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425c0780.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PC_PDB_2019 0x1425c0780
bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bool_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_bool_BSBNetAccountManager(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bool

// @f4 0x1425c07e0  sdk/bethesdanet/bnet-sdk-cpp/include/ExternalAuthInfo.h:214
namespace ns_bnet_SteamExternalAuthInfo_Clone {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // bnet allocation hook

namespace bnet {

// src: PC_PDB_2019 (layout: m_ptr, m_deleter)
template <class T>
class UniquePtr
{
public:
    template <class U>
    UniquePtr(UniquePtr<U>&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
    {
        arOther.m_ptr = 0;
        arOther.m_deleter = 0;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    T* m_ptr;                       // 0x00
    void (*m_deleter)(void*);       // 0x08
};

// bnet::UniquePtr of the base class, named after its destructor.
class bnet_UniquePtr_bnet_ExternalAuthInfo_dtor
{
public:
    template <class U>
    bnet_UniquePtr_bnet_ExternalAuthInfo_dtor(UniquePtr<U>&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
    {
        arOther.m_ptr = 0;
        arOther.m_deleter = 0;
    }
    ~bnet_UniquePtr_bnet_ExternalAuthInfo_dtor();

    void* m_ptr;                    // 0x00
    void (*m_deleter)(void*);       // 0x08
};

namespace _impl {
struct UniquePtrFactory
{
    template <class T>
    static UniquePtr<T> Create(T* apObject);
};
}

// src: PC_PDB_2019 (class key, size 0x430); only what this function needs
struct ExternalAuthInfo
{

    virtual ~ExternalAuthInfo();
    virtual bnet_UniquePtr_bnet_ExternalAuthInfo_dtor Clone() const = 0;

protected:
    ExternalAuthInfo(const ExternalAuthInfo& arOther);

    char acData[0x428];
};

// src: PC_PDB_2019 (class key, size 0x430)
struct SteamExternalAuthInfo : public ExternalAuthInfo
{
    virtual bnet_UniquePtr_bnet_ExternalAuthInfo_dtor Clone() const;
};

// src: PC_PDB_2019 0x1425c07e0
bnet_UniquePtr_bnet_ExternalAuthInfo_dtor SteamExternalAuthInfo::Clone() const
{
    // allocated through the bnet allocation hook, then handed to a UniquePtr
    return _impl::UniquePtrFactory::Create(new (bnet_impl_Memory_s_allocator(sizeof(SteamExternalAuthInfo))) SteamExternalAuthInfo(*this));
}

}
}   // namespace ns_bnet_SteamExternalAuthInfo_Clone

// @f4 0x1425c0890  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSEntitlement {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* ploc = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i, ++ploc)
            new (ploc) T();
    }
};

namespace BSPlatform
{
class BSEntitlement
{
public:
    BSEntitlement();
    ~BSEntitlement();
    char cData[0x30];
};
}

// src: PC_PDB_2019 0x1425c0890
template class BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_ConstructDefaultItems_BSEntitlement

// @f4 0x1425c08f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:641
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_int_16 {
// Copies the fixed list of 32-bit ids into the owner's growable id vector, reserving room for all of them first.
// The vector follows the Visual C++ 2012 std::vector<unsigned int> layout and inline growth code; its out-of-line
// reallocation helpers are std_vector_int_bnet_impl_StdAllocator_int_Reallocate (reallocate to a capacity) and std_vector_int_bnet_impl_StdAllocator_int_Reserve (reserve room for more).

struct IdVector
{
	void std_vector_int_bnet_impl_StdAllocator_int_Reallocate(size_t a_capacity);
	void std_vector_int_bnet_impl_StdAllocator_int_Reserve(size_t a_count);

	size_t capacity() const { return end - first; }
	size_t max_size() const { return (size_t)-1 / sizeof(uint32_t); }

	void reserve(size_t a_count)
	{
		if (capacity() < a_count) {
			if (max_size() < a_count)
				std::_Xlength_error("vector<T> too long");
			std_vector_int_bnet_impl_StdAllocator_int_Reallocate(a_count);
		}
	}

	bool inside(const uint32_t* a_value) const { return a_value < last && first <= a_value; }

	void push_back(const uint32_t& a_value)
	{
		if (inside(&a_value)) {
			size_t index = &a_value - first;
			if (last == end)
				std_vector_int_bnet_impl_StdAllocator_int_Reserve(1);
			if (last)
				*last = first[index];
			++last;
		} else {
			if (last == end)
				std_vector_int_bnet_impl_StdAllocator_int_Reserve(1);
			if (last)
				*last = a_value;
			++last;
		}
	}

	uint32_t* first;  // 00
	uint32_t* last;   // 08
	uint32_t* end;    // 10
};

struct IdListCopier
{
	void bnet_impl_FixedVector_CopyStaticToDynamic_int_16(size_t a_reserve);

	IdVector ids;      // 00
	size_t count;      // 18
	uint32_t list[1];  // 20
};

void IdListCopier::bnet_impl_FixedVector_CopyStaticToDynamic_int_16(size_t newSize)
{
	ids.reserve(newSize);
	for (size_t i = 0; i < count; ++i)
		ids.push_back(list[i]);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_int_16

// @f4 0x1425c09e0  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:341
namespace ns_bnet_detail_Optional_bnet_Country_DestroyData {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" void* str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern "C" const char str_Optional_did_not_have_valid_data_fix_the[];

struct Cls {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" void bnet_detail_Optional_bnet_Country_DestroyData(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x142)) {
            __debugbreak();
        }
        if (self->hasData == 0) {
            if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
                __debugbreak();
            }
        }
    }
    self->hasData = 0;
}
}   // namespace ns_bnet_detail_Optional_bnet_Country_DestroyData

// @f4 0x1425c0a80  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_DestructItems {
// BSPlatform::BSEntitlement (48 bytes)
struct BSPlatform_BSEntitlement {
    // BSPlatform::BSEntitlement::~BSEntitlement  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSEntitlement_dtor();

    uint8_t bytes[48];
};

// BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>
struct BSPlatform_BSEntitlementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPlatform_BSEntitlementArray::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPlatform_BSEntitlement* item = &static_cast<BSPlatform_BSEntitlement*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSPlatform_BSEntitlement_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_DestructItems

// @f4 0x1425c0ad0  sdk/bethesdanet/bnet-sdk-cpp/include/account/ExternalAccountInfo.h:38
namespace ns_bnet_ExternalAccountInfo_GetCountry {
struct Source {
    uint64_t unk00;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint32_t value;
    uint8_t flag;
};

struct Result {
    uint32_t value;
    uint8_t flag;
};

struct Scratch {
    decltype(((BSSpinLock*)0)->lockCount) value;
    uint64_t unk08;
};

Result* bnet_ExternalAccountInfo_GetCountry(Source* source, Result* result)
{
    Scratch scratch;
    uint8_t flag = source->flag;
    scratch.value = 0;
    result->flag = flag;
    if (source->flag) {
        result->value = source->value;
    }
    return result;
}
}   // namespace ns_bnet_ExternalAccountInfo_GetCountry

// @f4 0x1425c0b20  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:201
namespace ns_bnet_detail_Optional_bnet_Country_GetData {
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s[];      // source file name used by the asserts
extern const char str_Optional_did_not_have_valid_data_check_H[];      // assert message
extern const char str_Optional_did_not_have_valid_data_fix_the[];      // assert message

// Assertion handler: returns true to break into the debugger.
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* file, int line);

struct Holder
{
    uint32_t pad00;
    uint8_t hasData;    // 0x04

    Holder* bnet_detail_Optional_bnet_Country_GetData();
};

Holder* Holder::bnet_detail_Optional_bnet_Country_GetData()
{
    if (!hasData)
    {
        if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_check_H, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0xca))
            __debugbreak();
    }
    if (!hasData)
    {
        if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x142))
            __debugbreak();
    }
    if (!hasData)
    {
        if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147))
            __debugbreak();
    }
    return this;
}
}   // namespace ns_bnet_detail_Optional_bnet_Country_GetData

// @f4 0x1425c0be0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_LegalDocument {
struct CallbackView
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

void *bnet_Callback_GetError_LegalDocument(const CallbackView *callback)
{
    return callback->value;
}
}   // namespace ns_bnet_Callback_GetError_LegalDocument

// @f4 0x1425c0bf0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_Vector {
// A block whose fifth pointer slot sits at offset 0x28.
struct OwnedBlockD {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the block's pointer field at 0x28.
void* bnet_Callback_GetError_Vector(OwnedBlockD* self)
{
    return self->unk28;
}
}   // namespace ns_bnet_Callback_GetError_Vector

// @f4 0x1425c0c00  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_AccountLinkingResult {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    void* unk28;
};

void* bnet_Callback_GetError_AccountLinkingResult(C* self)
{
    return self->unk28;
}
}   // namespace ns_bnet_Callback_GetError_AccountLinkingResult

// @f4 0x1425c0c10  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_AccountResult {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    void* unk28;
};

void* bnet_Callback_GetError_AccountResult(C* self)
{
    return self->unk28;
}
}   // namespace ns_bnet_Callback_GetError_AccountResult

// @f4 0x1425c0c20  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_GetError {
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockK {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* bnet_Callback_bool_bnet_HttpResponseInfo_GetError(OwnedBlockK* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_GetError

// @f4 0x1425c0c30  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_LegalDocument {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_LegalDocument(void** block)
{
    return block[1];
}
}   // namespace ns_bnet_Callback_GetOperationId_LegalDocument

// @f4 0x1425c0c40  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_Vector {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_Vector(void** block)
{
    return block[1];
}
}   // namespace ns_bnet_Callback_GetOperationId_Vector

// @f4 0x1425c0c50  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_AccountLinkingResult {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_AccountLinkingResult(void** block)
{
    return block[1];
}
}   // namespace ns_bnet_Callback_GetOperationId_AccountLinkingResult

// @f4 0x1425c0c60  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_AccountResult {
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_AccountResult(void** block)
{
    return block[1];
}
}   // namespace ns_bnet_Callback_GetOperationId_AccountResult

// @f4 0x1425c0c70  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
// Answers the block's secondary link.
void* bnet_Callback_bool_bnet_HttpResponseInfo_GetOperationId(void** block)
{
    return block[1];
}

// @f4 0x1425c0c80  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:321
namespace ns_bnet_detail_Optional_bnet_Country_GetRefData_BSBNetAccountManager {
struct BethesdaNetOptionalData32 {
    uint32_t data;
    bool hasData;
};

extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s[];
extern const char str_Optional_did_not_have_valid_data_fix_the[];

bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* sourceFile, int line);

// src: reasoned name from the HasData assertions and the 32-bit optional payload.
uint32_t* GetBethesdaNetOptionalData32(BethesdaNetOptionalData32* optional)
{
    if (!optional->hasData && bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 322)) {
        __debugbreak();
    }
    if (!optional->hasData && bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 327)) {
        __debugbreak();
    }
    return &optional->data;
}
}   // namespace ns_bnet_detail_Optional_bnet_Country_GetRefData_BSBNetAccountManager

// @f4 0x1425c0cf0  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:326
namespace ns_bnet_detail_Optional_bnet_Country_GetRefData_BSBNetAccountManager_2 {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern "C" char str_Optional_did_not_have_valid_data_fix_the;

struct Cls {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" Cls* bnet_detail_Optional_bnet_Country_GetRefData(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_Country_GetRefData_BSBNetAccountManager_2

// @f4 0x1425c0e10  sdk/bethesdanet/bnet-sdk-cpp/include/ExternalAuthInfo.h:218
namespace ns_bnet_SteamExternalAuthInfo_IsSession {
namespace bnet {
struct SteamExternalAuthInfo;

bool bnet_SteamExternalAuthInfo_IsSession(const SteamExternalAuthInfo*)
{
    return false;
}
}
}   // namespace ns_bnet_SteamExternalAuthInfo_IsSession

// @f4 0x1425c0e20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1024 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1024() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1024() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1024

// @f4 0x1425c0e30  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1100 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1100() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1100() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1100

// @f4 0x1425c0e40  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_96 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_96() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_96() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_96

// @f4 0x1425c0e50  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1800 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1800() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1800() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1800

// @f4 0x1425c0e60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_int_16 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_int_16();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_int_16()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_int_16

// @f4 0x1425c0e70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_LegalDocument {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_LegalDocument();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_LegalDocument()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_LegalDocument

// @f4 0x1425c0e80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_LegalDocument {
// bnet_Callback_MakePtr_LegalDocument: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_LegalDocument(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_LegalDocument(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_LegalDocument

// @f4 0x1425c0ea0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_Vector {
// bnet_Callback_MakePtr_Vector: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_Vector(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_Vector(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_Vector

// @f4 0x1425c0ec0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_AccountLinkingResult {
// bnet_Callback_MakePtr_AccountLinkingResult: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_AccountLinkingResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_AccountLinkingResult(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_AccountLinkingResult

// @f4 0x1425c0ee0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_AccountResult {
// bnet_Callback_MakePtr_AccountResult: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_AccountResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_AccountResult(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_AccountResult

// @f4 0x1425c0f00  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_MakePtr {
// bnet_Callback_bool_bnet_HttpResponseInfo_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_bool_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_bool_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_MakePtr

// @f4 0x1425c0f20  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_BSBNetAccountManager {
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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSBNetAccountManager_2(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c0f20.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PC_PDB_2019 0x1425c0f20
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSBNetAccountManager_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_BSBNetAccountManager

// @f4 0x1425c0f80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_LegalDocument_5 {
namespace BSPlatform { class BSBNetAccountManager; }
namespace bnet {
class HttpResponseInfo;
class LegalDocument;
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
    uint64_t unk448;
    uint64_t unk450;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSBNetAccountManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425c0f80
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::MakePtr() {
    return bnet::_impl::UniquePtrFactory::StaticCast<LegalCallback>(bnet::CallbackFactory::Create<LegalCallbackBind, LegalCallbackBind>(std::move(*this)));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_LegalDocument_5

// @f4 0x1425c0fe0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_Vector {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4(LocalCallbackBind& source);
bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c0fe0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x1425c0fe0
bnet_UniquePtr_dtor_Vector_Entitlements_Item_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_Vector_Entitlements_Item_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_4(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_Vector

// @f4 0x1425c1040  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_AccountLinkingResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_6(LocalCallbackBind& source);
bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_AccountLinkingResult_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c1040.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x1425c1040
bnet_UniquePtr_dtor_AccountLinkingResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_AccountLinkingResult_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_6(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_AccountLinkingResult

// @f4 0x1425c10a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_AccountResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus
{
public:
    ~bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_8(LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus bnet_impl_UniquePtrFactory_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c10a0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus MakePtr();
};

// src: PC_PDB_2019 0x1425c10a0
bnet_UniquePtr_dtor_Callback_AccountResult_AccountAuthenticationStatus LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_AccountResult_AccountAuthenticationStatus_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSBNetAccountManager_8(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_AccountResult

// @f4 0x1425c1100  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_bool {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bool_BSBNetAccountManager_2(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bool_BSBNetAccountManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425c1100.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PC_PDB_2019 0x1425c1100
bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bool_BSBNetAccountManager(bnet_CallbackFactory_Create_CallbackBind_Callback_bool_BSBNetAccountManager_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bool

// @f4 0x1425c1160  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_LegalDocument {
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

DeleterPtrStub *bnet_Callback_MoveData_LegalDocument(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_LegalDocument

// @f4 0x1425c11c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_Vector {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet
{
namespace _impl
{
template <class T> struct StdAllocator { };
template <int N, int A, int B, class Alloc> struct FixedString { char data[N]; };
template <class T, int N, int A, class Alloc> struct FixedVector { T items[N]; };
}

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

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

template <class T, class S>
class Callback
{
public:
    T&& MoveData();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > Str;
typedef _impl::FixedVector<Str, 16, 1, _impl::StdAllocator<Str> > Vec;

// src: PC_PDB_2019 0x1425c11c0
template <>
UniquePtr<const Vec>&& Callback<UniquePtr<const Vec>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<const Vec> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace ns_bnet_Callback_MoveData_Vector

// @f4 0x1425c1220  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_AccountLinkingResult {
// src: PC_PDB_2019 0x1425c1220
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

DeleterPtrStub *bnet_Callback_MoveData_AccountLinkingResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_AccountLinkingResult

// @f4 0x1425c1280  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_AccountResult {
// src: PC_PDB_2019 0x1425c1280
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

DeleterPtrStub *bnet_Callback_MoveData_AccountResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_AccountResult

// @f4 0x1425c1380  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:425
namespace ns_bnet_impl_detail_FixedString_Reset_32 {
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

	void bnet_impl_detail_FixedString_Reset_32();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_32()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_32

// @f4 0x1425c13b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:425
namespace ns_bnet_impl_detail_FixedString_Reset_1024 {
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

	void bnet_impl_detail_FixedString_Reset_1024();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_1024()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_1024

// @f4 0x1425c13e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_SetAllocSize {
// bool BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x1425c13e0
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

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
    bool BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_SetAllocSize(uint32_t allocSize);
};

bool Array::BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    Functor f(&allocator);
    return BSTArrayBase_SetAllocSize(&base, f.functor, allocator.capacity, aiAllocSize, 0x30);
}
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1425c1430  sdk/bethesdanet/bnet-sdk-cpp/include/ExternalAuthInfo.h:221
namespace ns_bnet_SteamExternalAuthInfo_SetPayload {
size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

class bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor;
void bnet_impl_detail_FixedString_Append_1024_uint64(bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor* apThis, const char* apText, size_t auiLen);

struct Storage {
    char* pBegin;
    char* pEnd;
    char* pCap;
    Storage() : pBegin(0), pEnd(0), pCap(0) {}
    ~Storage();
};
// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor : public std::_Container_base0 {
public:
    Storage kStorage;
    char* pExtra;
    char acBuffer[1024];
    bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor() : kStorage(), pExtra(0) {
        acBuffer[0] = 0;
        _Orphan_all();
        kStorage.pEnd = kStorage.pBegin;
        bnet_impl_detail_FixedString_Append_1024_uint64(this, "", bnet_impl_StringUtil_CodePointLength_char(""));
    }
    ~bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor();
};
typedef bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor FixedString1024;

namespace bnet {
struct SteamExternalAuthInfo {
private:
    static FixedString1024 SetPayload(const unsigned char* encryptedAppTicket, size_t encryptedAppTicketSize);
};
}

// src: PC_PDB_2019 0x1425c1430
FixedString1024 bnet::SteamExternalAuthInfo::SetPayload(const unsigned char* encryptedAppTicket, size_t encryptedAppTicketSize)
{
    FixedString1024 kResult;
    for (size_t i = 0; i < encryptedAppTicketSize; ++i) {
        char buffer[3];
        sprintf_s(buffer, 3, "%02x", encryptedAppTicket[i]);
        bnet_impl_detail_FixedString_Append_1024_uint64(&kResult, buffer, bnet_impl_StringUtil_CodePointLength_char(buffer));
    }
    return kResult;
}
}   // namespace ns_bnet_SteamExternalAuthInfo_SetPayload

// @f4 0x1425c1500  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_SetSize {
namespace BSPlatform
{
	// One store entitlement: two ids, a status and two strings, 48 bytes with an out-of-line
	// destructor (class size, field names, offsets and the destructor from the PDB class facts).
	// The status enum's values and the string class's layout are not known, so the status is an
	// enum without enumerators and each string is left as 16 opaque, 8-byte aligned bytes (its size
	// and alignment follow from the PDB field offsets: sName starts at 16 after the 4-byte status).
	// src: PC_PDB_2019 0x1425be300
	class BSEntitlement {
	public:
		enum Status {
		};

		~BSEntitlement();

	private:
		int iEntitlementId;
		int iMappingId;
		Status eStatus;
		uint64_t sName[2];
		uint64_t sDescription[2];
	};
}

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1425c1500
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> BSEntitlementArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x1425c1500
template <>
bool BSEntitlementArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPlatform::BSEntitlement* pItems = static_cast<BSPlatform::BSEntitlement*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSEntitlement();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPlatform::BSEntitlement));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPlatform::BSEntitlement));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_SetSize

// @f4 0x1425c15f0  sdk/bethesdanet/bnet-sdk-cpp/include/account/AccountQuickCreationInfo.h:110
namespace ns_bnet_AccountQuickCreationInfo_SetUsername {
// Imported from msvcp110.dll // src: PDB 1.10.155
namespace std {
    class _Container_base0 {
    public:
        __declspec(dllimport) void _Orphan_all();
    };
}

namespace bnet {
    namespace _impl {
        namespace _detail {
            // bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char>> // src: PDB 1.10.155
            struct FixedString : std::_Container_base0 {
                char* m_first;
                char* m_last;
                char* m_end;
                size_t m_length;
                char m_buffer[64];
            };
        }
    }

    // bnet::AccountQuickCreationInfo // src: PDB 1.10.155
    class AccountQuickCreationInfo {
    public:
        void SetUsername(const char* username);

        unsigned char m_pad00[0x90];
        _impl::_detail::FixedString m_username;
    };
}

// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char>>::Append
void bnet_impl_detail_FixedString_Append_char_64(bnet::_impl::_detail::FixedString* self, const char* text);

// Clears the quick-creation account's username string and appends the new one. // src: PDB 1.10.155
void bnet::AccountQuickCreationInfo::SetUsername(const char* username)
{
    _impl::_detail::FixedString* usernameString = &m_username;
    usernameString->m_length = 0;
    usernameString->m_buffer[0] = '\0';
    usernameString->_Orphan_all();
    usernameString->m_last = usernameString->m_first;
    bnet_impl_detail_FixedString_Append_char_64(usernameString, username);
}
}   // namespace ns_bnet_AccountQuickCreationInfo_SetUsername

// @f4 0x1425c1660  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Swap {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* tmp, uint32_t size);

extern "C" void BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Swap(void* self, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint8_t* dest = base + (static_cast<uint64_t>(aiIndex1) << 6);
    uint8_t* src = base + (static_cast<uint64_t>(aiIndex2) << 6);
    uint8_t tmp[0x40];
    BSTArrayInternal_SwapElements(dest, src, tmp, 0x40);
}
}   // namespace ns_BSTArray_BSPlatform_BSLegalDocument_BSTArrayHeapAllocator_Swap

// @f4 0x1425c16a0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSPlatform_BSLegalDocument_64_Swap {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x40-byte items with a one-item scratch buffer on the stack.
void BSTArrayInternal_SwapItems_BSPlatform_BSLegalDocument_64_Swap(void* apItem1, void* apItem2)
{
    char tempBuffer[0x40];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x40);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSPlatform_BSLegalDocument_64_Swap

// @f4 0x1425c16d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_fb41d256 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_lambda_fb41d256[];

Object* std_Func_impl_Copy_lambda_fb41d256(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_fb41d256;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_fb41d256

// @f4 0x1425c1750  VC/functional:239
namespace ns_std_Func_impl_Copy_BSEntitlement {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_BSEntitlement[];

Object* std_Func_impl_Copy_BSEntitlement(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_BSEntitlement;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSEntitlement

// @f4 0x1425c17e0  VC/functional:239
namespace ns_std_Func_impl_Copy_BSBNetAccountManager_BSLegalDocument {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument[];

Object* std_Func_impl_Copy_BSBNetAccountManager_BSLegalDocument(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425c1870  VC/functional:239
namespace ns_std_Func_impl_Copy_Pmf_wrap_BSBNetAccountManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager[];

Object* std_Func_impl_Copy_Pmf_wrap_BSBNetAccountManager(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_Pmf_wrap_BSBNetAccountManager

// @f4 0x1425c18f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_fb41d256 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fb41d256...>, std::allocator<...>, ...>, virtual slot 4:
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

struct Lambdafb41d256FuncImpl
{
    virtual Lambdafb41d256FuncImpl* _Copy(void* where) = 0;
    virtual Lambdafb41d256FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafb41d256FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdafb41d256FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_fb41d256

// @f4 0x1425c1950  VC/functional:239
namespace ns_std_Func_impl_Delete_this_BSEntitlement {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSBNetAccountManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct AccountManagerEntitlementArrayBindFuncImpl
{
    virtual AccountManagerEntitlementArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual AccountManagerEntitlementArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* entitlements) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AccountManagerEntitlementArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void AccountManagerEntitlementArrayBindFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSEntitlement

// @f4 0x1425c19b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_BSBNetAccountManager_BSLegalDocument {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSBNetAccountManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSLegalDocument>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct AccountManagerLegalDocumentArrayBindFuncImpl
{
    virtual AccountManagerLegalDocumentArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual AccountManagerLegalDocumentArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* documents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AccountManagerLegalDocumentArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void AccountManagerLegalDocumentArrayBindFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425c1a10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Pmf_wrap_BSBNetAccountManager {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSBNetAccountManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct AccountManagerResultBindFuncImpl
{
    virtual AccountManagerResultBindFuncImpl* _Copy(void* where) = 0;
    virtual AccountManagerResultBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AccountManagerResultBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void AccountManagerResultBindFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Pmf_wrap_BSBNetAccountManager

// @f4 0x1425c1a80  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_fb41d256 {
namespace BSPlatform
{
enum BNetResult
{
    BNetResult_Unknown = 0
};
}

struct BSStringT_char
{
    char pad00[8];
};

extern "C" bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT_char* str, const char* value, uint64_t length);

struct LambdaStorage
{
    char pad00[8];
    int* result;
    BSStringT_char* field10;
    BSStringT_char* field18;
};

// src: PC_PDB_2019 0x1425c1a80
void std_Func_impl_Do_call_lambda_fb41d256(LambdaStorage* obj, BSPlatform::BNetResult* _V0, uint64_t* _V1, const char** _V2, const char** _V3)
{
    const char* third = *_V2;
    BSPlatform::BNetResult value = *_V0;
    obj->result;
    const char* fourth = *_V3;
    *obj->result = (int)value;
    if (value == BSPlatform::BNetResult_Unknown)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(obj->field10, third, 0);
        BSStringT_char_1_DynamicMemoryManagementPol_Set(obj->field18, fourth, 0);
    }
}
}   // namespace ns_std_Func_impl_Do_call_lambda_fb41d256

// @f4 0x1425c1ad0  VC/functional:239
namespace ns_std_Func_impl_Do_call_BSEntitlement {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_BSEntitlement(Object* object, const uint32_t& _V0, void* const& _V1, void* _V2)
{
    object->unknown008(object->unknown038, _V0, _V1, _V2, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSEntitlement

// @f4 0x1425c1b00  VC/functional:239
namespace ns_std_Func_impl_Do_call_BSBNetAccountManager_BSLegalDocument {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_BSBNetAccountManager_BSLegalDocument(Object* object, const uint32_t& _V0, void* const& _V1, void* _V2)
{
    object->unknown008(object->unknown038, _V0, _V1, _V2, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425c1b30  VC/functional:239
namespace ns_std_Func_impl_Do_call_Pmf_wrap_BSBNetAccountManager {
// Call thunk of a std::function holding std::bind(&BSBNetAccountManager::<handler>, manager, _1, _2, resultOut):
// forwards the result code and value to the bound manager.  src: RTTI (the owner's _Func_impl type)

namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBNetAccountManager  // src: RTTI
	{
	public:
		uint64_t unk00;  // 00
	};
}

typedef void (BSPlatform::BSBNetAccountManager::*BNetHandler)(BSPlatform::BNetResult, uint64_t, BSPlatform::BNetResult*);

class BoundBNetCall
{
public:
	virtual void Unk00();

	void std_Func_impl_Do_call_Pmf_wrap_BSBNetAccountManager(BSPlatform::BNetResult& a_result, uint64_t& a_value);

	BNetHandler handler;                        // 08
	BSPlatform::BNetResult* resultOut;          // 10
	uint64_t unk18;                             // 18
	uint64_t unk20;                             // 20
	BSPlatform::BSBNetAccountManager* manager;  // 28
};

void BoundBNetCall::std_Func_impl_Do_call_Pmf_wrap_BSBNetAccountManager(BSPlatform::BNetResult& _V0, uint64_t& _V1)
{
	(manager->*handler)(_V0, _V1, resultOut);
}
}   // namespace ns_std_Func_impl_Do_call_Pmf_wrap_BSBNetAccountManager

// @f4 0x1425c1b50  VC/functional:516
namespace ns_std_Func_class_Empty_BSEntitlement {
class NiRefObject {
public:
    bool std_Func_class_Empty_BSEntitlement();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSEntitlement()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSEntitlement

// @f4 0x1425c1b60  VC/functional:516
namespace ns_std_Func_class_Empty_BSLegalDocument {
class NiRefObject {
public:
    bool std_Func_class_Empty_BSLegalDocument();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSLegalDocument()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSLegalDocument

// @f4 0x1425c1b70  VC/functional:516
namespace ns_std_Func_class_Empty_char {
class NiRefObject {
public:
    bool std_Func_class_Empty_char();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_char()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_char

// @f4 0x1425c1b80  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_fb41d256_0_Get_BSBNetAccountManager {
// Returns the record unchanged; no field is read.
void* std_Callable_base_lambda_fb41d256_0_Get_BSBNetAccountManager(void* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_fb41d256_0_Get_BSBNetAccountManager

// @f4 0x1425c1b90  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_fb41d256_0_Get_BSBNetAccountManager_2 {
void* std_Callable_base_lambda_fb41d256_0_Get_BSBNetAccountManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_fb41d256_0_Get_BSBNetAccountManager_2

// @f4 0x1425c1ba0  VC/xrefwrap:326
namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager {
// Returns its argument unchanged.
void* std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager

// @f4 0x1425c1bb0  VC/xrefwrap:321
namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_2 {
void* std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_2

// @f4 0x1425c1bc0  VC/xrefwrap:326
namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_3 {
void* std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_3(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_3

// @f4 0x1425c1bd0  VC/xrefwrap:321
namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_4 {
void* std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_4(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_4

// @f4 0x1425c1be0  VC/xrefwrap:326
namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_5 {
// Returns its argument unchanged.
void* std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_5(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_5

// @f4 0x1425c1bf0  VC/xrefwrap:321
namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_6 {
void* std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_6(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_Bind_1_Pmf_wrap_BSBNetAccountManager_6

// @f4 0x1425c1c00  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_fb41d256 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_fb41d256(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_fb41d256

// @f4 0x1425c1c10  VC/functional:239
namespace ns_std_Func_impl_Get_BSEntitlement {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSEntitlement(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSEntitlement

// @f4 0x1425c1c20  VC/functional:239
namespace ns_std_Func_impl_Get_BSBNetAccountManager_BSLegalDocument {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSBNetAccountManager_BSLegalDocument(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425c1c30  VC/functional:239
namespace ns_std_Func_impl_Get_Pmf_wrap_BSBNetAccountManager {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Pmf_wrap_BSBNetAccountManager(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Pmf_wrap_BSBNetAccountManager

// @f4 0x1425c1c40  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSTArray_BSPlatform_BSEntitlement_BSBNetAccountManager {
void* std_tuple_Get_rest_BSTArray_BSPlatform_BSEntitlement_BSBNetAccountManager(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSTArray_BSPlatform_BSEntitlement_BSBNetAccountManager

// @f4 0x1425c1c50  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSTArray_BSPlatform_BSEntitlement_BSBNetAccountManager_2 {
void* std_tuple_Get_rest_BSTArray_BSPlatform_BSEntitlement_BSBNetAccountManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSTArray_BSPlatform_BSEntitlement_BSBNetAccountManager_2

// @f4 0x1425c1c60  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSTArray_BSPlatform_BSLegalDocument_BSBNetAccountManager {
void* std_tuple_Get_rest_BSTArray_BSPlatform_BSLegalDocument_BSBNetAccountManager(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSTArray_BSPlatform_BSLegalDocument_BSBNetAccountManager

// @f4 0x1425c1c70  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSTArray_BSPlatform_BSLegalDocument_BSBNetAccountManager_2 {
void* std_tuple_Get_rest_BSTArray_BSPlatform_BSLegalDocument_BSBNetAccountManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSTArray_BSPlatform_BSLegalDocument_BSBNetAccountManager_2

// @f4 0x1425c1c80  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager

// @f4 0x1425c1c90  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_2(void* value)
{
    return value;
}

// @f4 0x1425c1ca0  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_3 {
void* std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_3(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_3

// @f4 0x1425c1cb0  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_4 {
void* std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_4(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_4

// @f4 0x1425c1cc0  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_5 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_5(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_5

// @f4 0x1425c1cd0  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_6 {
void* std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_6(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSPlatform_BSBNetAccountManager_Ph_BSBNetAccountManager_6

// @f4 0x1425c1ce0  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager {
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager

// @f4 0x1425c1cf0  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager_2 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager_2(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager_2

// @f4 0x1425c1d00  VC/tuple:521
namespace ns_std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager_3 {
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager_3(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager_3

// @f4 0x1425c1d10  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSBNetAccountManager_4(void* value)
{
    return value;
}

// @f4 0x1425c1d20  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager {
void* std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager

// @f4 0x1425c1d30  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager_2(void* object)
{
    return object;
}

// @f4 0x1425c1d40  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager_3 {
void* std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager_3(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager_3

// @f4 0x1425c1d50  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager_4 {
void* std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager_4(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_Ph_1_2_BSBNetAccountManager_4

// @f4 0x1425c1d60  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager {
void* std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager

// @f4 0x1425c1d70  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager_2 {
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager_2(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager_2

// @f4 0x1425c1d80  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager_3 {
void* std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager_3(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager_3

// @f4 0x1425c1d90  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_3_BSBNetAccountManager_4(void* value)
{
    return value;
}

// @f4 0x1425c1da0  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager {
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager(void* object)
{
    return object;
}
}   // namespace ns_std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager

// @f4 0x1425c1db0  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager_2 {
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager_2(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager_2

// @f4 0x1425c1dc0  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager_3 {
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager_3(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager_3

// @f4 0x1425c1dd0  VC/tuple:521
namespace ns_std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager_4 {
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager_4(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_Ph_3_BSPlatform_BSBNetAccountManager_4

// @f4 0x1425c1de0  VC/vector:646
namespace ns_std_Vector_alloc_Getal_int {
// Pass-through converter: hands the value back unchanged.
struct IdentityConverter
{
    void* std_Vector_alloc_Getal_int(void* value) const;
};

// Returns the value as given.
void* IdentityConverter::std_Vector_alloc_Getal_int(void* value) const
{
    return value;
}
}   // namespace ns_std_Vector_alloc_Getal_int

// @f4 0x1425c1df0  VC/vector:1484
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Grow_to {
struct Buffer
{
    uint32_t* begin;
    uint8_t unknown008[0x8];
    uint32_t* end;
};

uint64_t std_vector_int_bnet_impl_StdAllocator_int_Grow_to(const Buffer* buffer, uint64_t _Count)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x3fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < _Count)
        capacity = _Count;
    return capacity;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Grow_to

// @f4 0x1425c1e30  VC/vector:1495
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_int_bnet_impl_StdAllocator_int_Inside(Obj* self, unsigned __int64 _Ptr) { bool a = _Ptr < self->m_end; bool b = self->m_start <= _Ptr; return a && b; }
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Inside

// @f4 0x1425c1e50  VC/functional:516
namespace ns_std_Func_class_Local_BSBNetAccountManager {
class NiPointer {
public:
    bool std_Func_class_Local_BSBNetAccountManager();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSBNetAccountManager()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSBNetAccountManager

// @f4 0x1425c1e60  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_fb41d256 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_lambda_fb41d256[];

Object* std_Func_impl_Move_lambda_fb41d256(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_fb41d256;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_fb41d256

// @f4 0x1425c1ee0  VC/functional:239
namespace ns_std_Func_impl_Move_BSEntitlement {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_BSEntitlement[];

Object* std_Func_impl_Move_BSEntitlement(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_BSEntitlement;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_BSEntitlement

// @f4 0x1425c1f70  VC/functional:239
namespace ns_std_Func_impl_Move_BSBNetAccountManager_BSLegalDocument {
// Clone of the std::function implementation for the BNetAccountManager legal-document bind.
// src: RTTI (vftable ??_7?$_Func_impl@U?$_Callable_obj@V?$_Bind@...@6B@).

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument;

void MemoryManager_UpdateInitState(void* a, void* b);
void* MemoryManager_Allocate(void* a, uint32_t size, uint32_t b, uint32_t c);

struct FuncImpl {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
};

FuncImpl* std_Func_impl_Move_BSBNetAccountManager_BSLegalDocument(FuncImpl* self, FuncImpl* _Where) {
    if (!_Where) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, 0);
        if (!_Where) std::_Xbad_alloc();
    }
    _Where->vtable = &std_Func_impl_vftable_BSBNetAccountManager_BSLegalDocument;
    _Where->f08 = self->f08;
    _Where->f10 = self->f10;
    _Where->f18 = self->f18;
    _Where->f38 = self->f38;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425c2000  VC/functional:239
namespace ns_std_Func_impl_Move_Pmf_wrap_BSBNetAccountManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager[];

Object* std_Func_impl_Move_Pmf_wrap_BSBNetAccountManager(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Pmf_wrap_BSBNetAccountManager;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_Pmf_wrap_BSBNetAccountManager

// @f4 0x1425c2090  VC/vector:1500
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Reallocate {
namespace std {
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct PlatformAllocator {};
struct NonscalarPointerIteratorTag {};

bnet::Platform* std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int(bnet::Platform* first, bnet::Platform* last,
    bnet::Platform* destination, PlatformAllocator& allocator, bnet::Platform*,
    NonscalarPointerIteratorTag);

class PlatformVector : public std::_Container_base0
{
public:
    void std_vector_int_bnet_impl_StdAllocator_int_Reallocate(size_t count);

private:
    bnet::Platform* first;
    bnet::Platform* last;
    bnet::Platform* capacityEnd;
};

// src: PC_PDB_2019 0x142598c40
void PlatformVector::std_vector_int_bnet_impl_StdAllocator_int_Reallocate(size_t count)
{
    bnet::Platform* storage = static_cast<bnet::Platform*>(bnet_impl_Memory_s_allocator(count * sizeof(bnet::Platform)));
    try {
        PlatformAllocator allocator;
        std_Uninit_move_int_int_bnet_impl_StdAllocator_int_int(first, last, storage, allocator, 0, NonscalarPointerIteratorTag());
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(storage);
        throw;
    }

    const size_t size = last - first;
    if (first)
        bnet_impl_detail_ToValue_ctor_helper(first);
    _Orphan_all();
    capacityEnd = storage + count;
    last = storage + size;
    first = storage;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Reallocate

// @f4 0x1425c2130  VC/vector:1525
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Reserve {
extern "C" void std_vector_int_bnet_impl_StdAllocator_int_Reallocate(void* vec, uint64_t newCap);

struct VectorBuffer {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void ReserveCapacity(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void VectorBuffer::ReserveCapacity(uint64_t _Count) {
    if ((uint64_t)(end - last) < _Count) {
        if (0x3fffffffffffffffULL - (uint64_t)(last - first) < _Count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + _Count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3fffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(this, cap);
    }
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Reserve

// @f4 0x1425c21d0  VC/functional:516
namespace ns_std_Func_class_Resetm_BSEntitlement {
struct Callable
{
    virtual Callable* Copy(void* storage) const;
    virtual Callable* Move(void* storage);
    virtual void _Do_call();
    virtual const void* TargetType() const;
    virtual void Destroy(bool deallocate);
};

struct Callback
{
    uintptr_t inlineStorage[3];
    Callable* callable;

    bool UsesInlineStorage() const
    {
        return callable == reinterpret_cast<const Callable*>(inlineStorage);
    }

    void Reset()
    {
        if (callable)
        {
            callable->Destroy(!UsesInlineStorage());
            callable = 0;
        }
    }
};

void std_Func_class_Resetm_BSEntitlement(Callback* destination, Callback& _Right)
{
    if (!_Right.callable)
    {
        destination->callable = 0;
    }
    else if (_Right.UsesInlineStorage())
    {
        destination->callable = _Right.callable->Move(destination->inlineStorage);
        _Right.Reset();
    }
    else
    {
        destination->callable = _Right.callable;
        _Right.callable = 0;
    }
}
}   // namespace ns_std_Func_class_Resetm_BSEntitlement

// @f4 0x1425c2250  VC/functional:516
namespace ns_std_Func_class_Resetm_BSLegalDocument {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSLegalDocument(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        Node* sc = _Right->child;
        if (sc) {
            sc->Destroy(sc != _Right);
            _Right->child = 0;
        }
        return;
    }
    dst->child = c;
    _Right->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSLegalDocument

// @f4 0x1425c22e0  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_fb41d256 {
// src: reasoned name

extern unsigned char lambda_fb41d256_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_fb41d256()
{
    return lambda_fb41d256_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_fb41d256

// @f4 0x1425c22f0  VC/functional:239
namespace ns_std_Func_impl_Target_type_BSEntitlement {
// src: reasoned name

extern unsigned char std_Bind_BSEntitlement[];

void* std_Func_impl_Target_type_BSEntitlement()
{
    return std_Bind_BSEntitlement;
}
}   // namespace ns_std_Func_impl_Target_type_BSEntitlement

// @f4 0x1425c2300  VC/functional:239
namespace ns_std_Func_impl_Target_type_BSBNetAccountManager_BSLegalDocument {
// src: reasoned name

extern unsigned char std_Bind_BSLegalDocument[];

void* std_Func_impl_Target_type_BSBNetAccountManager_BSLegalDocument()
{
    return std_Bind_BSLegalDocument;
}
}   // namespace ns_std_Func_impl_Target_type_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425c2310  VC/functional:239
namespace ns_std_Func_impl_Target_type_Pmf_wrap_BSBNetAccountManager {
// src: reasoned name

extern unsigned char std_Bind_Pmf_wrap_BSBNetAccountManager[];

void* std_Func_impl_Target_type_Pmf_wrap_BSBNetAccountManager()
{
    return std_Bind_Pmf_wrap_BSBNetAccountManager;
}
}   // namespace ns_std_Func_impl_Target_type_Pmf_wrap_BSBNetAccountManager

// @f4 0x1425c2320  VC/functional:516
namespace ns_std_Func_class_Tidy_BSBNetAccountManager {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSBNetAccountManager(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSBNetAccountManager

// @f4 0x1425c2350  VC/vector:1535
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Tidy {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_int_bnet_impl_StdAllocator_int_Tidy(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Tidy

// @f4 0x1425c23a0  VC/vector:1666
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Xlen {
// std_vector_int_bnet_impl_StdAllocator_int_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_int_bnet_impl_StdAllocator_int_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Xlen

// @f4 0x1425c23e0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_fb41d256 {
// std_allocator_allocate_lambda_fb41d256: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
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
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_fb41d256(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_fb41d256(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_fb41d256

// @f4 0x1425c2450  VC/xmemory0:590
namespace ns_std_allocator_allocate_BSEntitlement {
// std_allocator_allocate_BSEntitlement: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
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
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSEntitlement(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSEntitlement(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSEntitlement

// @f4 0x1425c24c0  VC/xmemory0:590
namespace ns_std_allocator_allocate_BSBNetAccountManager_BSLegalDocument {
// std_allocator_allocate_BSBNetAccountManager_BSLegalDocument: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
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
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSBNetAccountManager_BSLegalDocument(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSBNetAccountManager_BSLegalDocument(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSBNetAccountManager_BSLegalDocument

// @f4 0x1425c2530  VC/xmemory0:590
namespace ns_std_allocator_allocate_Bind_BSBNetAccountManager {
// std_allocator_allocate_Bind_BSBNetAccountManager: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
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

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_Bind_BSBNetAccountManager(size_t a_count);
};

Item* Allocator::std_allocator_allocate_Bind_BSBNetAccountManager(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_Bind_BSBNetAccountManager

// @f4 0x1425c25a0  bscore/BSTArray.inl:276
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_begin

// @f4 0x1425c25c0  VC/vector:986
namespace ns_std_vector_begin_Entitlements {
void* std_vector_begin_Entitlements(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_vector_begin_Entitlements

// @f4 0x1425c25d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_1024_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_1024_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_1024_1

// @f4 0x1425c25e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_1100_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_1100_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_1100_1

// @f4 0x1425c25f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:336
namespace ns_bnet_impl_detail_FixedString_c_str_1800_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_1800_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_1800_1
