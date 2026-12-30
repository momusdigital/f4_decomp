// Functions of bsplatform/BSModsManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <functional>
#include <utility>
#include <string.h>
#include <new>
#include <cstring>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <memory>
#include <algorithm>
#include <type_traits>
#include "shared/CallbackBase.h"
#include "shared/CallbackSlot.h"
#include "shared/CallbackStub.h"
#include "shared/CountedList.h"
#include "shared/DeleterPtrStub.h"
#include "shared/MovePair.h"
#include "shared/NonscalarPtrIteratorTag.h"
#include "shared/SortedRange.h"
#include "shared/Alloc.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "BSTArray_inst.h"
#include "shared/FixedVectorBase.h"
#include "enums/BSPlatform.h"

// @f4 0x14257cbc0  bsplatform/BSModsManager.cpp:54
namespace ns_BSPlatform_BSModsManager_ctor {
namespace BSPlatform {

class BSBethesdaPlatform;
class BSBNetAccountManager;

void BSTArrayBase_ctor(void* apArray);
void BSTArrayHeapAllocator_ctor(void* apAllocator);

struct Alloc
{
    void* data;
    unsigned int capacity;

    Alloc() { BSTArrayHeapAllocator_ctor(this); }
    ~Alloc();
};

struct Count
{
    unsigned int size;

    Count() { BSTArrayBase_ctor(this); }
    ~Count();
};

struct Array
{
    Alloc allocator;
    Count count;
};

class BSModsManager
{
public:
    // src: PC_PDB_2019 0x14257cbc0
    BSModsManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
    Array CachedCategories;
};

BSModsManager::BSModsManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager)
    : pParent(apParent)
    , pAccountManager(apAccountManager)
    , uiUploadBufferSize(0x3200000)
    , uiDownloadBufferSize(0x100000)
{
}

}
}   // namespace ns_BSPlatform_BSModsManager_ctor

// @f4 0x14257cc20  bsplatform/BSModsManager.cpp:61
namespace ns_BSPlatform_BSModsManager_dtor {
struct BSModsManager;

struct BSModsManager
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void* BSTArray_dtor_CreationClubMenu(void*);

void BSPlatform_BSModsManager_dtor(BSModsManager* apArg1)
{
    BSTArray_dtor_CreationClubMenu(&apArg1->m20);
}
}   // namespace ns_BSPlatform_BSModsManager_dtor

// @f4 0x14257cc30  bsplatform/BSModsManager.cpp:69
extern uint32_t uiUploadBufferSize_uValue_str;
extern uint32_t uiDownloadBufferSize_uValue_str;

// Reasoned: applies the configured overrides when set.
struct BSPlatform_BSModsManager_Initialize_Settings
{
    void BSPlatform_BSModsManager_Initialize();

    uint8_t  unk00[0x10];
    uint64_t first;  // 0x10
    uint64_t second; // 0x18
};

void BSPlatform_BSModsManager_Initialize_Settings::BSPlatform_BSModsManager_Initialize()
{
    uint64_t value = uiUploadBufferSize_uValue_str;
    if (value)
        first = value;
    value = uiDownloadBufferSize_uValue_str;
    if (value)
        second = value;
}

// @f4 0x14257cc60  bsplatform/BSModsManager.cpp:87
// Does nothing (an empty override or callback).
void BSPlatform_BSModsManager_Shutdown()
{
}

// @f4 0x14257cc70  bsplatform/BSModsManager.cpp:95
// Does nothing (an empty override or callback).
void BSPlatform_BSModsManager_Update()
{
}

// @f4 0x14257cc80  bsplatform/BSModsManager.cpp:104
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool BSPlatform_BSModsManager_IsPlatformInitialized(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}

// @f4 0x14257cca0  bsplatform/BSModsManager.cpp:113
namespace ns_BSPlatform_BSModsManager_IsLoggedIn {
extern "C" bool BSPlatform_BSBNetAccountManager_IsLoggedIn(void* self, uint8_t flag);

struct BSModsManager {
    uint8_t* unk00;
    void* unk08;
};

extern "C" bool BSPlatform_BSModsManager_IsLoggedIn(BSModsManager* self)
{
    uint8_t* p = self->unk00;
    if (p != nullptr && p[0xA] != 0) {
        void* q = self->unk08;
        if (q != nullptr && BSPlatform_BSBNetAccountManager_IsLoggedIn(q, 1)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPlatform_BSModsManager_IsLoggedIn

// @f4 0x142580720  bsplatform/BSModsManager.cpp:1749
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetAuthoredContentListAsync {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int32_t uiDefaultNumSearchResults_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSTArray_BSUserContent[];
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
extern void BSPlatform_BSModsManager_OnGetAuthoredContentList();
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
    char buf[N + 1];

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

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf<9> platformStr;
    FixedStringBuf<128> productStr;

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
class BSUserContent;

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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> LocalFn;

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
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSTArray_BSUserContent; return std::move(arCb); }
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

struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetAuthoredContentListAsync(LocalFn aCallback);
};

// Submits the GetAuthoredContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142580720
uint64_t BSModsManager::GetAuthoredContentListAsync(LocalFn aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true)) {
        BSSearchParams searchParams;
        int32_t iMax = uiDefaultNumSearchResults_uValue_str;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter browseInfo(
            BSPlatform_GetBDKSortType(order),
            BSPlatform_GetBDKSortOrder(order),
            page,
            searchParams.iCount);

        if (!pPlatform->bEditor) {
            const char* pPlatformStr = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
            browseInfo.platformStr.Clear();
            bnet_impl_detail_FixedString_Append_char_10(&browseInfo.platformStr, pPlatformStr);
        }

        const char* pProduct = BSPlatform_GetProductName();
        if (pProduct && *pProduct) {
            const char* pProduct2 = BSPlatform_GetProductName();
            browseInfo.productStr.Clear();
            bnet_impl_detail_FixedString_Append_char_128(&browseInfo.productStr, pProduct2);
        }

        AsyncOp asyncProxy = bnet_Ugc_ListAuthoredContent_UgcBrowseSelfInfo(
            pAccountMgr->GetSession(),
            browseInfo,
            CallbackBind(this, (void(*)())BSPlatform_BSModsManager_OnGetAuthoredContentList));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_ListAuthoredContent);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetAuthoredContentListAsync
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142580c20  bsplatform/BSModsManager.cpp:1878
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetSubscribedContentListAsync {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int32_t uiDefaultNumSearchResults_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSTArray_BSUserContent[];
extern const char str_bnet_Ugc_ListSubscribed[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern int32_t BSPlatform_GetBDKSortOrder(int32_t order);
extern int32_t BSPlatform_GetBDKSortType(int32_t order);
extern int32_t bnet_GetCurrentPlatform();
extern const char* bnet_PlatformEnumToString(int32_t platform);
extern void bnet_impl_detail_FixedString_Append_char_10(void* fixedStr, const char* s);
extern const char* BSPlatform_GetProductName();
extern void bnet_impl_detail_FixedString_Append_char_128(void* fixedStr, const char* s);
extern void BSPlatform_BSModsManager_OnGetSubscribedContentList();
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
    char buf[N + 1];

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

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf<9> platformStr;
    FixedStringBuf<128> productStr;

    UgcFilterInfo();
protected:
    ~UgcFilterInfo();
};

} // namespace _detail

struct UgcPagedFilter : public _detail::UgcFilterInfo {
    FixedStringBuf<63> extraStr;
    int32_t iSortType;
    int32_t iSortOrder;
    int32_t iPage;
    int32_t iCount;

    __forceinline UgcPagedFilter(int32_t aSortType, int32_t aSortOrder, int32_t aPage, int32_t aCount)
        : _detail::UgcFilterInfo(), extraStr(), iSortType(aSortType), iSortOrder(aSortOrder), iPage(aPage), iCount(aCount) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;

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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> LocalFn;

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
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSTArray_BSUserContent; return std::move(arCb); }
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

extern BSPlatform::AsyncOp bnet_Ugc_ListSubscribed_UgcBrowseInfo(
    void* pSession,
    const bnet::UgcPagedFilter& arFilter,
    const BSPlatform::BaseCallback& arCallback);

namespace BSPlatform {

struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetSubscribedContentListAsync(LocalFn aCallback);
};

// Submits GetSubscribedContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142580c20
uint64_t BSModsManager::GetSubscribedContentListAsync(LocalFn aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true)) {
        BSSearchParams searchParams;
        int32_t iMax = uiDefaultNumSearchResults_uValue_str;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter browseInfo(
            BSPlatform_GetBDKSortType(order),
            BSPlatform_GetBDKSortOrder(order),
            page,
            searchParams.iCount);

        if (!pPlatform->bEditor) {
            const char* pPlatformStr = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
            browseInfo.platformStr.Clear();
            bnet_impl_detail_FixedString_Append_char_10(&browseInfo.platformStr, pPlatformStr);
        }

        const char* pProduct = BSPlatform_GetProductName();
        if (pProduct && *pProduct) {
            const char* pProduct2 = BSPlatform_GetProductName();
            browseInfo.productStr.Clear();
            bnet_impl_detail_FixedString_Append_char_128(&browseInfo.productStr, pProduct2);
        }

        AsyncOp asyncProxy = bnet_Ugc_ListSubscribed_UgcBrowseInfo(
            pAccountMgr->GetSession(),
            browseInfo,
            CallbackBind(this, (void(*)())BSPlatform_BSModsManager_OnGetSubscribedContentList));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_ListSubscribed);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetSubscribedContentListAsync
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425811a0  bsplatform/BSModsManager.cpp:2015
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetFollowedContentListAsync {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int32_t uiDefaultNumSearchResults_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSTArray_BSUserContent[];
extern const char str_bnet_Ugc_ListFollowed[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern int32_t BSPlatform_GetBDKSortOrder(int32_t order);
extern int32_t BSPlatform_GetBDKSortType(int32_t order);
extern int32_t bnet_GetCurrentPlatform();
extern const char* bnet_PlatformEnumToString(int32_t platform);
extern void bnet_impl_detail_FixedString_Append_char_10(void* fixedStr, const char* s);
extern const char* BSPlatform_GetProductName();
extern void bnet_impl_detail_FixedString_Append_char_128(void* fixedStr, const char* s);
extern void BSPlatform_BSModsManager_OnGetFollowedContentList();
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
    char buf[N + 1];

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

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf<9> platformStr;
    FixedStringBuf<128> productStr;

    UgcFilterInfo();
protected:
    ~UgcFilterInfo();
};

} // namespace _detail

struct UgcPagedFilter : public _detail::UgcFilterInfo {
    FixedStringBuf<63> extraStr;
    int32_t iSortType;
    int32_t iSortOrder;
    int32_t iPage;
    int32_t iCount;

    __forceinline UgcPagedFilter(int32_t aSortType, int32_t aSortOrder, int32_t aPage, int32_t aCount)
        : _detail::UgcFilterInfo(), extraStr(), iSortType(aSortType), iSortOrder(aSortOrder), iPage(aPage), iCount(aCount) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;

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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> LocalFn;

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
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSTArray_BSUserContent; return std::move(arCb); }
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

extern BSPlatform::AsyncOp bnet_Ugc_ListFollowed_UgcBrowseInfo(
    void* pSession,
    const bnet::UgcPagedFilter& arFilter,
    const BSPlatform::BaseCallback& arCallback);

namespace BSPlatform {

struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetFollowedContentListAsync(LocalFn aCallback);
};

// Submits GetFollowedContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425811a0
uint64_t BSModsManager::GetFollowedContentListAsync(LocalFn aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true)) {
        BSSearchParams searchParams;
        int32_t iMax = uiDefaultNumSearchResults_uValue_str;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter browseInfo(
            BSPlatform_GetBDKSortType(order),
            BSPlatform_GetBDKSortOrder(order),
            page,
            searchParams.iCount);

        if (!pPlatform->bEditor) {
            const char* pPlatformStr = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
            browseInfo.platformStr.Clear();
            bnet_impl_detail_FixedString_Append_char_10(&browseInfo.platformStr, pPlatformStr);
        }

        const char* pProduct = BSPlatform_GetProductName();
        if (pProduct && *pProduct) {
            const char* pProduct2 = BSPlatform_GetProductName();
            browseInfo.productStr.Clear();
            bnet_impl_detail_FixedString_Append_char_128(&browseInfo.productStr, pProduct2);
        }

        AsyncOp asyncProxy = bnet_Ugc_ListFollowed_UgcBrowseInfo(
            pAccountMgr->GetSession(),
            browseInfo,
            CallbackBind(this, (void(*)())BSPlatform_BSModsManager_OnGetFollowedContentList));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_ListFollowed);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetFollowedContentListAsync
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142583a70  bsplatform/BSModsManager.cpp:1919
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSModsManager_OnGetSubscribedContentList {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142583a70
// BSPlatform::BSModsManager::OnGetSubscribedContentList

namespace bnet {
enum BNetError : uint64_t { Success };
class HttpResponseInfo;
class User {
public:
    const char* bnet_User_GetUsername() const;
};

template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N>
struct FixedString {
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template <class T, size_t Bytes>
struct FixedVector : std::vector<T> {
    size_t m_size;
    unsigned char m_buffer[Bytes];

    const T* begin() const
    {
        return this->empty() ? reinterpret_cast<const T*>(m_buffer) : this->data();
    }

    const T* end() const
    {
        if (!this->empty())
            return this->data() + m_size;
        return reinterpret_cast<const T*>(m_buffer) + m_size;
    }
};

class MediaImage;
class MediaLink;
class UgcReleaseNote;
namespace VCCS { class Price; }
enum Platform : int;

class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published;
    FixedString<33> m_updated;
    FixedVector<FixedString<64>, 40 * sizeof(FixedString<64>)> m_categories;
    FixedVector<FixedString<10>, 16 * sizeof(FixedString<10>)> m_requiredMods;
    FixedVector<FixedString<128>, 16 * sizeof(FixedString<128>)> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10 * sizeof(Platform)> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId;
    int m_branchId;
    int m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount;
    int m_followerCount;
    int m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished;
    bool m_isSubscribed;
    bool m_isPublic;
    bool m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount;
    int m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 0x3160> m_mediaImages;
    FixedVector<MediaLink, 0x1180> m_mediaLinks;
    FixedVector<UgcReleaseNote, 0x1fe0> m_releaseNotes;
    FixedVector<Platform, 10 * sizeof(Platform)> m_publicPlatforms;
    FixedVector<Platform, 10 * sizeof(Platform)> m_privatePlatforms;
    bool m_cc_isCreationClubContent;
    int m_cc_catalogItemId;
    FixedVector<VCCS::Price, 0x3880> m_priceList;
    bool m_isBundle;
};
static_assert(sizeof(UgcContent) == 0xbfe0, "UGC element stride");

class UgcPagedContentListResult {
public:
    UniquePtr<FixedVector<UgcContent, 25 * sizeof(UgcContent)> > m_ugcContents;
};
}

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void clear()
    {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = this->size; i != 0; --i, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    ~BSTArray() { clear(); }
    BSTArray() {}
};

namespace BSPlatform {
enum BNetResult { BNET_SUCCESS };

BNetResult GetBNetResult(bnet::BNetError e);

struct ContentString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BNetImage {
    ContentString sImageURL;
    uint64_t uiImageSize;
};

enum BNetPlatform : int;

class BSUserContent {
public:
    BSUserContent(const bnet::UgcContent& content);
    ~BSUserContent();
    enum DLC : int;
    class ReleaseNote;
    bool bIsBrief;
    ContentString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    ContentString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount;
    int iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<ContentString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    struct {
        void* m_observable;
        bnet::BNetError m_terminationState;
        void* m_mutex;
        uint64_t m_operationId;
    } asyncProxy;
    int64_t iCreateTime;
    const char* sName;
    uint32_t uNameCrc32;
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    F callback;     // +0x40
};

class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    const bnet::User& GetBNetUser() const { return *upUser.m_ptr; }
    bool IsLoggedIn(bool b) const;
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t id) const;
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(uint64_t id);
    struct SingletonBase {} singleton;
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t id, bnet::BNetError e, const bnet::HttpResponseInfo& r);
};

}

bool BSstrempty(const char* s);
extern const char str_empty;

namespace BSPlatform {

class BSModsManager {
private:
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& c);
    void OnGetSubscribedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

void BSModsManager::OnGetSubscribedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Callback;
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest) {
        BSAsyncRequest<Callback>* pAsync = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
        if (pAsync) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
            if (result == BNET_SUCCESS && aspResult.m_ptr && aspResult.m_ptr->m_ugcContents.m_ptr) {
                const char* user = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().bnet_User_GetUsername() : &str_empty;
                for (const bnet::UgcContent* it = aspResult.m_ptr->m_ugcContents.m_ptr->begin(); it != aspResult.m_ptr->m_ugcContents.m_ptr->end(); ++it) {
                    if (!pParent->bEditor && !IsValidForCurrentPlatform(*it))
                        continue;
                    if (!it->m_isPublic) {
                        if (BSstrempty(user))
                            continue;
                        const char* name = it->m_username.c_str();
                        if (strcmp(name, user) != 0)
                            continue;
                    }
                    contentList.Add(BSUserContent(*it));
                }
            }
            if (pAsync->callback)
                pAsync->callback(result, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace ns_BSPlatform_BSModsManager_OnGetSubscribedContentList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142583d00  bsplatform/BSModsManager.cpp:2056
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSModsManager_OnGetFollowedContentList {
// twin propagate: copied from matched 0x142583a70 (byte-identical normalised body), references renamed positionally
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142583a70
// BSPlatform::BSModsManager::OnGetFollowedContentList

namespace bnet {
enum BNetError : uint64_t { Success };
class HttpResponseInfo;
class User {
public:
    const char* bnet_User_GetUsername() const;
};

template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N>
struct FixedString {
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template <class T, size_t Bytes>
struct FixedVector : std::vector<T> {
    size_t m_size;
    unsigned char m_buffer[Bytes];

    const T* begin() const
    {
        return this->empty() ? reinterpret_cast<const T*>(m_buffer) : this->data();
    }

    const T* end() const
    {
        if (!this->empty())
            return this->data() + m_size;
        return reinterpret_cast<const T*>(m_buffer) + m_size;
    }
};

class MediaImage;
class MediaLink;
class UgcReleaseNote;
namespace VCCS { class Price; }
enum Platform : int;

class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published;
    FixedString<33> m_updated;
    FixedVector<FixedString<64>, 40 * sizeof(FixedString<64>)> m_categories;
    FixedVector<FixedString<10>, 16 * sizeof(FixedString<10>)> m_requiredMods;
    FixedVector<FixedString<128>, 16 * sizeof(FixedString<128>)> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10 * sizeof(Platform)> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId;
    int m_branchId;
    int m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount;
    int m_followerCount;
    int m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished;
    bool m_isSubscribed;
    bool m_isPublic;
    bool m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount;
    int m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 0x3160> m_mediaImages;
    FixedVector<MediaLink, 0x1180> m_mediaLinks;
    FixedVector<UgcReleaseNote, 0x1fe0> m_releaseNotes;
    FixedVector<Platform, 10 * sizeof(Platform)> m_publicPlatforms;
    FixedVector<Platform, 10 * sizeof(Platform)> m_privatePlatforms;
    bool m_cc_isCreationClubContent;
    int m_cc_catalogItemId;
    FixedVector<VCCS::Price, 0x3880> m_priceList;
    bool m_isBundle;
};
static_assert(sizeof(UgcContent) == 0xbfe0, "UGC element stride");

class UgcPagedContentListResult {
public:
    UniquePtr<FixedVector<UgcContent, 25 * sizeof(UgcContent)> > m_ugcContents;
};
}

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void clear()
    {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = this->size; i != 0; --i, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    ~BSTArray() { clear(); }
    BSTArray() {}
};

namespace BSPlatform {
enum BNetResult { BNET_SUCCESS };

BNetResult GetBNetResult(bnet::BNetError e);

struct ContentString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BNetImage {
    ContentString sImageURL;
    uint64_t uiImageSize;
};

enum BNetPlatform : int;

class BSUserContent {
public:
    BSUserContent(const bnet::UgcContent& content);
    ~BSUserContent();
    enum DLC : int;
    class ReleaseNote;
    bool bIsBrief;
    ContentString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    ContentString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount;
    int iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<ContentString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    struct {
        void* m_observable;
        bnet::BNetError m_terminationState;
        void* m_mutex;
        uint64_t m_operationId;
    } asyncProxy;
    int64_t iCreateTime;
    const char* sName;
    uint32_t uNameCrc32;
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    F callback;     // +0x40
};

class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    const bnet::User& GetBNetUser() const { return *upUser.m_ptr; }
    bool IsLoggedIn(bool b) const;
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t id) const;
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(uint64_t id);
    struct SingletonBase {} singleton;
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t id, bnet::BNetError e, const bnet::HttpResponseInfo& r);
};

}

bool BSstrempty(const char* s);
extern const char str_empty;

namespace BSPlatform {

class BSModsManager {
private:
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& c);
    void OnGetFollowedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

void BSModsManager::OnGetFollowedContentList(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Callback;
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest) {
        BSAsyncRequest<Callback>* pAsync = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
        if (pAsync) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
            if (result == BNET_SUCCESS && aspResult.m_ptr && aspResult.m_ptr->m_ugcContents.m_ptr) {
                const char* user = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().bnet_User_GetUsername() : &str_empty;
                for (const bnet::UgcContent* it = aspResult.m_ptr->m_ugcContents.m_ptr->begin(); it != aspResult.m_ptr->m_ugcContents.m_ptr->end(); ++it) {
                    if (!pParent->bEditor && !IsValidForCurrentPlatform(*it))
                        continue;
                    if (!it->m_isPublic) {
                        if (BSstrempty(user))
                            continue;
                        const char* name = it->m_username.c_str();
                        if (strcmp(name, user) != 0)
                            continue;
                    }
                    contentList.Add(BSUserContent(*it));
                }
            }
            if (pAsync->callback)
                pAsync->callback(result, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace ns_BSPlatform_BSModsManager_OnGetFollowedContentList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142583f90  bsplatform/BSModsManager.cpp:2178
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSModsManager_OnGetFeaturedContentList {
#define BSTARRAY_SPECIAL_MEMBERS

bool BSstrempty(const char* apStr);



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            if (this->size != 0) {
                T* item = static_cast<T*>(this->data);
                for (size_t i = this->size; i > 0; --i) {
                    item->~T();
                    ++item;
                }
            }
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    uint32_t Add(T&& arItem);
};

namespace bnet {
    enum BNetError : __int64 {
        BNetError_None = 0
    };

    class HttpResponseInfo;

    namespace _impl {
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

            template <class U>
            struct rebind {
                typedef StdAllocator<U> other;
            };

            StdAllocator() {}
            template <class U>
            StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type n) { return static_cast<pointer>(::operator new(n * sizeof(T))); }
            void deallocate(pointer p, size_type) { ::operator delete(p); }
            void construct(pointer p, const T& val) { ::new (p) T(val); }
            void destroy(pointer p) { p->~T(); }
        };

        template <int N, int A, int B, class Alloc>
        class FixedString {
        public:
            const char* c_str() const {
                return (m_heap.capacity() != 0) ? m_heap.data() : m_inlineBuffer;
            }

            std::vector<char, Alloc> m_heap;
            size_t m_size;
            char m_inlineBuffer[N];
        };

        template <class T, int N, int A, class Alloc>
        class FixedVector {
        public:
            const T* begin() const {
                return (!m_heap.empty()) ? m_heap.data() : m_inlineBuffer;
            }

            const T* end() const {
                const T* p = m_heap.data();
                const size_t n = m_size;
                return (!m_heap.empty()) ? (p + n) : (m_inlineBuffer + n);
            }

            std::vector<T, Alloc> m_heap;
            size_t m_size;
            T m_inlineBuffer[N];
        };
    }

    template <class T>
    class UniquePtr {
    public:
        T* Get() const { return m_ptr; }
        T* operator->() const { return m_ptr; }
        operator bool() const { return m_ptr != 0; }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    class UgcContent {
    public:
        uint8_t contentPrefix[0x2170];
        _impl::FixedString<384, 1, 1, _impl::StdAllocator<char> > authorName;
        uint8_t middleFields[0x2326 - (0x2170 + 0x20 + 384)];
        bool bPublished;
        uint8_t trailingFields[0xbfe0 - 0x2327];
    };
}

namespace BSPlatform {
    enum BNetResult {
        BNetResult_Success = 0
    };

    class BSUserContent {
    public:
        BSUserContent(const bnet::UgcContent& arContent);
        ~BSUserContent();

        uint8_t contentData[0x158];
    };

    class BSAsyncRequestBase {
    public:
        virtual ~BSAsyncRequestBase();

        uint8_t requestState[0x38];
    };

    template <class CallbackT>
    class BSAsyncRequest : public BSAsyncRequestBase {
    public:
        CallbackT callback;
    };

    class BSModsManager;

    class BSBethesdaPlatform {
        friend class BSModsManager;
    private:
        BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    public:
        bool DeleteRequest(unsigned __int64 aOperationId);

        uint8_t platformHeader[0xb];
        bool bIgnorePlatformCheck;
    };

    class BSBNetSession {
    public:
        const char* bnet_User_GetUsername() const;
    };

    class BSBNetAccountManager {
    public:
        bool IsLoggedIn(bool abCheckSession) const;
        BSBNetSession* GetSession() const { return pSessionData; }

        uint8_t accountHeader[0x10];
        BSBNetSession* pSessionData;
    };

    class BSBNetLogger {
    public:
        static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
    };

    BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

    class BSModsManager {
    private:
        static bool IsValidForCurrentPlatform(const bnet::UgcContent& arContent);
        void OnGetFeaturedContentList(
            unsigned __int64 aOperationId,
            bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aspResult,
            bnet::BNetError aeErrorCode,
            const bnet::HttpResponseInfo& arHttpResponseInfo);

    public:
        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
        unsigned __int64 uiUploadBufferSize;
        unsigned __int64 uiDownloadBufferSize;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;
    };
}

// src: PC_PDB_2019 0x142583f90
void BSPlatform::BSModsManager::OnGetFeaturedContentList(
    unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >&& aspResult,
    bnet::BNetError aeErrorCode,
    bnet::HttpResponseInfo const& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase* pBaseRequest = pParent->GetRequest(aOperationId);
    if (!pBaseRequest) {
        return;
    }

    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> > FeaturedContentRequest;
    FeaturedContentRequest* pRequest = dynamic_cast<FeaturedContentRequest*>(pBaseRequest);
    if (pRequest) {
        BNetResult eResult = GetBNetResult(aeErrorCode);
        BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;

        if (aspResult && eResult == BNetResult_Success) {
            const char* pCurrentUser = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetSession()->bnet_User_GetUsername() : "";
            for (const bnet::UgcContent* it = aspResult->begin(); it != aspResult->end(); ++it) {
                if (!pParent->bIgnorePlatformCheck && !IsValidForCurrentPlatform(*it)) {
                    continue;
                }
                if (!it->bPublished && (BSstrempty(pCurrentUser) || strcmp(it->authorName.c_str(), pCurrentUser) != 0)) {
                    continue;
                }
                contentList.Add(BSUserContent(*it));
            }
        }

        if (pRequest->callback) {
            pRequest->callback(eResult, aOperationId, contentList);
        }
    }

    pParent->DeleteRequest(aOperationId);
}
}   // namespace ns_BSPlatform_BSModsManager_OnGetFeaturedContentList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142584210  bsplatform/BSModsManager.cpp:2330
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSModsManager_OnSearchContent {
// twin propagate: copied from matched 0x142583a70 (byte-identical normalised body), references renamed positionally
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142583a70
// BSPlatform::BSModsManager::OnSearchContent

namespace bnet {
enum BNetError : uint64_t { Success };
class HttpResponseInfo;
class User {
public:
    const char* GetUsername() const;
};

template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N>
struct FixedString {
    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() ? m_dynamicBuffer.data() : m_buffer;
    }
};

template <class T, size_t Bytes>
struct FixedVector : std::vector<T> {
    size_t m_size;
    unsigned char m_buffer[Bytes];

    const T* begin() const
    {
        return this->empty() ? reinterpret_cast<const T*>(m_buffer) : this->data();
    }

    const T* end() const
    {
        if (!this->empty())
            return this->data() + m_size;
        return reinterpret_cast<const T*>(m_buffer) + m_size;
    }
};

class MediaImage;
class MediaLink;
class UgcReleaseNote;
namespace VCCS { class Price; }
enum Platform : int;

class UgcContent {
public:
    FixedString<10> m_contentId;
    FixedString<128> m_name;
    FixedString<512> m_description;
    FixedString<128> m_product;
    FixedString<33> m_published;
    FixedString<33> m_updated;
    FixedVector<FixedString<64>, 40 * sizeof(FixedString<64>)> m_categories;
    FixedVector<FixedString<10>, 16 * sizeof(FixedString<10>)> m_requiredMods;
    FixedVector<FixedString<128>, 16 * sizeof(FixedString<128>)> m_requiredDlc;
    FixedString<50> m_language;
    FixedVector<Platform, 10 * sizeof(Platform)> m_platforms;
    int m_entitlementId;
    FixedString<40> m_authorId;
    FixedString<64> m_username;
    int m_projectId;
    int m_branchId;
    int m_version;
    uint64_t m_fileSize;
    FixedString<256> m_urlPreview;
    uint64_t m_previewSize;
    int m_viewCount;
    int m_followerCount;
    int m_likeCount;
    float m_rating;
    int m_ratingCount;
    bool m_isPublished;
    bool m_isSubscribed;
    bool m_isPublic;
    bool m_canBeMarkedPublic;
    FixedString<33> m_canBeMarkedPublicDate;
    bool m_isWip;
    int m_downloadCount;
    int m_weekDownloadCount;
    bool m_isBrief;
    FixedVector<MediaImage, 0x3160> m_mediaImages;
    FixedVector<MediaLink, 0x1180> m_mediaLinks;
    FixedVector<UgcReleaseNote, 0x1fe0> m_releaseNotes;
    FixedVector<Platform, 10 * sizeof(Platform)> m_publicPlatforms;
    FixedVector<Platform, 10 * sizeof(Platform)> m_privatePlatforms;
    bool m_cc_isCreationClubContent;
    int m_cc_catalogItemId;
    FixedVector<VCCS::Price, 0x3880> m_priceList;
    bool m_isBundle;
};
static_assert(sizeof(UgcContent) == 0xbfe0, "UGC element stride");

class UgcPagedContentListResult {
public:
    UniquePtr<FixedVector<UgcContent, 25 * sizeof(UgcContent)> > m_ugcContents;
};
}

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void clear()
    {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                for (size_t i = this->size; i != 0; --i, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    ~BSTArray() { clear(); }
    BSTArray() {}
};

namespace BSPlatform {
enum BNetResult { BNET_SUCCESS };

BNetResult GetBNetResult(bnet::BNetError e);

struct ContentString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BNetImage {
    ContentString sImageURL;
    uint64_t uiImageSize;
};

enum BNetPlatform : int;

class BSUserContent {
public:
    BSUserContent(const bnet::UgcContent& content);
    ~BSUserContent();
    enum DLC : int;
    class ReleaseNote;
    bool bIsBrief;
    ContentString sTitle, sDescription, sAuthorName, sAuthorId, sContentId;
    int iContentId, iEntitlementId;
    bool bIsPublished, bIsPublic, bIsWIP;
    ContentString sLastUpdated;
    int iProjectId, iBranchId, iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount, iViewCount, iLikeCount, iFollowerCount;
    int iTotalDownloadCount, iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BSTArray<BNetPlatform, BSTArrayHeapAllocator> Platforms;
    BSTArray<ContentString, BSTArrayHeapAllocator> Categories, RequiredMods;
    BSTArray<DLC, BSTArrayHeapAllocator> RequiredDLC;
    BSTArray<ReleaseNote, BSTArrayHeapAllocator> ReleaseNotes;
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    struct {
        void* m_observable;
        bnet::BNetError m_terminationState;
        void* m_mutex;
        uint64_t m_operationId;
    } asyncProxy;
    int64_t iCreateTime;
    const char* sName;
    uint32_t uNameCrc32;
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    F callback;     // +0x40
};

class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    const bnet::User& GetBNetUser() const { return *upUser.m_ptr; }
    bool IsLoggedIn(bool b) const;
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t id) const;
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(uint64_t id);
    struct SingletonBase {} singleton;
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t id, bnet::BNetError e, const bnet::HttpResponseInfo& r);
};

}

bool BSstrempty(const char* s);
extern const char str_empty;

namespace BSPlatform {

class BSModsManager {
private:
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& c);
    void OnSearchContent(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

void BSModsManager::OnSearchContent(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Callback;
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest) {
        BSAsyncRequest<Callback>* pAsync = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
        if (pAsync) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
            if (result == BNET_SUCCESS && aspResult.m_ptr && aspResult.m_ptr->m_ugcContents.m_ptr) {
                const char* user = pAccountManager->IsLoggedIn(true) ? pAccountManager->GetBNetUser().GetUsername() : &str_empty;
                for (const bnet::UgcContent* it = aspResult.m_ptr->m_ugcContents.m_ptr->begin(); it != aspResult.m_ptr->m_ugcContents.m_ptr->end(); ++it) {
                    if (!pParent->bEditor && !IsValidForCurrentPlatform(*it))
                        continue;
                    if (!it->m_isPublic) {
                        if (BSstrempty(user))
                            continue;
                        const char* name = it->m_username.c_str();
                        if (strcmp(name, user) != 0)
                            continue;
                    }
                    contentList.Add(BSUserContent(*it));
                }
            }
            if (pAsync->callback)
                pAsync->callback(result, aOperationId, contentList);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace ns_BSPlatform_BSModsManager_OnSearchContent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425844a0  bsplatform/BSModsManager.cpp:2461
namespace ns_BSPlatform_BSModsManager_OnGetCategories {
// BSModsManager::OnGetCategories
// src: PC_PDB_2019 0x1425844a0


template <class CharT, int MaxLen, class Policy>
class BSStringT {
public:
    CharT* data;
    uint16_t size;
    uint16_t maxSize;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    void Clear(bool freeMemory);
    bool SetAllocSize(uint32_t newSize);
    template <class U>
    uint32_t Add(U val);
};

namespace bnet {

enum BNetError : uint64_t {
    BNET_ERROR_NONE = 0
};

class HttpResponseInfo {
public:
    uint64_t pad;
};

class UgcCategory {
public:
    std::vector<char> vec; // +0x00..+0x17
    uint64_t len;          // +0x18
    char inlineBuf[0x40];  // +0x20..+0x5F
    const char* c_str() const {
        return vec.capacity() ? vec.data() : inlineBuf;
    }
};

class UgcListCategoriesResult {
public:
    std::vector<UgcCategory> vec; // +0x00..+0x17
    uint32_t count;               // +0x18
    uint32_t pad1c;               // +0x1c
    UgcCategory inlineBuf[1];     // +0x20

    const UgcCategory* Begin() const {
        return vec.empty() ? inlineBuf : vec.data();
    }
};

template <class T>
class UniquePtr {
public:
    T* ptr;
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult : int32_t {
    BNET_RESULT_OK = 0
};

BNetResult GetBNetResult(bnet::BNetError error);

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t requestId,
                                         bnet::BNetError error,
                                         const bnet::HttpResponseInfo& responseInfo);
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    uint8_t pad[0x38];
};

template <class CallbackT>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    CallbackT callback;
};

class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
    BSAsyncRequestBase* GetRequest(uint64_t requestId) const;
public:
    bool DeleteRequest(uint64_t requestId);
};

class BSModsManager {
    BSBethesdaPlatform* platform; // +0x00
    uint64_t pad08;               // +0x08
    uint64_t pad10;               // +0x10
    uint64_t pad18;               // +0x18
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> categories; // +0x20

    void OnGetCategories(uint64_t requestId,
                         bnet::UniquePtr<bnet::UgcListCategoriesResult>&& result,
                         bnet::BNetError error,
                         const bnet::HttpResponseInfo& responseInfo);
};

} // namespace BSPlatform

struct CategoryCompare {
};

extern "C" {
    bnet::UgcCategory* bnet_impl_FixedVector_cend_64_40(const bnet::UgcListCategoriesResult* resp);
    uint32_t ArrayPartitionRecursive_lambda_dee51a7f(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>* arr,
                           const CategoryCompare& comp,
                           uint32_t low,
                           uint32_t high);
    void ArrayQuickSortRecursive_lambda_dee51a7f(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>* arr,
                       const CategoryCompare& comp,
                       uint32_t low,
                       uint32_t high);
}

static inline void SortCategories(
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arr,
    const CategoryCompare& comp)
{
    if (arr.size > 1) {
        uint32_t high = arr.size - 1;
        if (high != 0) {
            uint32_t pivot = ArrayPartitionRecursive_lambda_dee51a7f(&arr, comp, 0, high);
            if (pivot > 0) {
                ArrayQuickSortRecursive_lambda_dee51a7f(&arr, comp, 0, pivot - 1);
            }
            if (pivot < arr.size - 1) {
                ArrayQuickSortRecursive_lambda_dee51a7f(&arr, comp, pivot + 1, high);
            }
        }
    }
}

// Handles the GetCategories async response, updating and sorting cached categories.
// src: PC_PDB_2019 0x1425844a0
void BSPlatform::BSModsManager::OnGetCategories(
    uint64_t aOperationId,
    bnet::UniquePtr<bnet::UgcListCategoriesResult>&& aspResult,
    bnet::BNetError aeErrorCode,
    const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CategoryArray;
    typedef std::function<void(BNetResult, uint64_t, const CategoryArray&)> CallbackType;
    typedef BSAsyncRequest<CallbackType> RequestType;

    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase* baseReq = platform->GetRequest(aOperationId);
    if (!baseReq) {
        return;
    }

    RequestType* req = dynamic_cast<RequestType*>(baseReq);
    if (req) {
        BNetResult bnetResult = GetBNetResult(aeErrorCode);
        const bnet::UgcListCategoriesResult* resp = aspResult.ptr;
        if (resp && bnetResult == BNET_RESULT_OK) {
            categories.Clear(true);
            categories.SetAllocSize(resp->count);

            for (const bnet::UgcCategory* it = resp->Begin(); it != bnet_impl_FixedVector_cend_64_40(resp); ++it) {
                categories.Add<const char*>(it->c_str());
            }

            SortCategories(categories, CategoryCompare());
        }

        if (req->callback) {
            req->callback(bnetResult, aOperationId, categories);
        }
    }

    platform->DeleteRequest(aOperationId);
}
}   // namespace ns_BSPlatform_BSModsManager_OnGetCategories

// @f4 0x142584800  bsplatform/BSModsManager.cpp:247
namespace ns_BSPlatform_BSModsManager_CreateUGCSyncCallback {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    int m0; // +0x0
};

void* BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int, void*);

void* BSPlatform_BSModsManager_CreateUGCSyncCallback(void* apArg1, int aeResult, void* auiRequestId, void* apContentId, Object* apResultOut, void* apContentIdOut)
{
    if (apResultOut != 0)
    {
        apResultOut->m0 = aeResult;
    }
    if (aeResult == BSPlatform::BNET_SUCCESS && apContentIdOut != 0)
    {
        return BSStringT_char_1_DynamicMemoryManagementPol_Set(apContentIdOut, apContentId, 0, apContentId);
    }
    return apResultOut;
}
}   // namespace ns_BSPlatform_BSModsManager_CreateUGCSyncCallback

// @f4 0x142584830  bsplatform/BSModsManager.cpp:390
namespace ns_BSPlatform_BSModsManager_UpdateUGCSyncCallback {
namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSModsManager
{
public:
    void UpdateUGCSyncCallback(BNetResult result, uint64_t requestId, BNetResult* resultOut);
};

// Completion callback bound by BSModsManager::UpdateUGC: hands the request's result to the waiting caller.
void BSModsManager::UpdateUGCSyncCallback(BNetResult aeResult, uint64_t, BNetResult* apResultOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
}

}
}   // namespace ns_BSPlatform_BSModsManager_UpdateUGCSyncCallback

// @f4 0x142584840  bsplatform/BSModsManager.cpp:504
namespace ns_BSPlatform_BSModsManager_GetUGCSyncCallback {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    int m0; // +0x0
};

void* BSPlatform_BSUserContent_operator_assign(void*, void*, void*, void*);

void* BSPlatform_BSModsManager_GetUGCSyncCallback(void* apArg1, int aeResult, void* auiRequestId, void* arContent, Object* apResultOut, void* apContentOut)
{
    if (apResultOut != 0)
    {
        apResultOut->m0 = aeResult;
    }
    if (apContentOut != 0 && aeResult == BSPlatform::BNET_SUCCESS)
    {
        return BSPlatform_BSUserContent_operator_assign(apContentOut, arContent, auiRequestId, arContent);
    }
    return apResultOut;
}
}   // namespace ns_BSPlatform_BSModsManager_GetUGCSyncCallback

// @f4 0x142584870  bsplatform/BSModsManager.cpp:608
void BSPlatform_BSModsManager_DeleteUGCSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x142584880  bsplatform/BSModsManager.cpp:785
void BSPlatform_BSModsManager_UploadBinaryDataSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x142584890  bsplatform/BSModsManager.cpp:943
void BSPlatform_BSModsManager_DownloadBinaryDataSyncCallback(void*, unsigned value, void*, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x1425848b0  bsplatform/BSModsManager.cpp:1073
void BSPlatform_BSModsManager_DownloadImageSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x1425848c0  bsplatform/BSModsManager.cpp:1181
void BSPlatform_BSModsManager_SubscribeSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x1425848d0  bsplatform/BSModsManager.cpp:1289
void BSPlatform_BSModsManager_UnsubscribeSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x1425848e0  bsplatform/BSModsManager.cpp:1397
void BSPlatform_BSModsManager_FollowSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x1425848f0  bsplatform/BSModsManager.cpp:1505
void BSPlatform_BSModsManager_UnfollowSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x142584900  bsplatform/BSModsManager.cpp:1608
void BSPlatform_BSModsManager_RateContentSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x142584910  bsplatform/BSModsManager.cpp:1711
void BSPlatform_BSModsManager_FlagContentSyncCallback(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}

// @f4 0x142584920  bsplatform/BSModsManager.cpp:1835
namespace ns_BSPlatform_BSModsManager_GetAuthoredContentListSyncCallback {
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

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void GetAuthoredContentListSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetAuthoredContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::GetAuthoredContentListSyncCallback(BNetResult aeResult, uint64_t, const ContentArray& arContentList,
                                     BNetResult* apResultOut, ContentArray* apContentListOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
    if (apContentListOut && aeResult == kBNetResult_Success)
        arContentList.CopyTo(*apContentListOut);
}

}
}   // namespace ns_BSPlatform_BSModsManager_GetAuthoredContentListSyncCallback

// @f4 0x142584950  bsplatform/BSModsManager.cpp:1972
namespace ns_BSPlatform_BSModsManager_GetSubscribedContentListSyncCallback {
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

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void GetSubscribedContentListSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetSubscribedContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::GetSubscribedContentListSyncCallback(BNetResult aeResult, uint64_t, const ContentArray& arContentList,
                                     BNetResult* apResultOut, ContentArray* apContentListOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
    if (apContentListOut && aeResult == kBNetResult_Success)
        arContentList.CopyTo(*apContentListOut);
}

}
}   // namespace ns_BSPlatform_BSModsManager_GetSubscribedContentListSyncCallback

// @f4 0x142584980  bsplatform/BSModsManager.cpp:2109
namespace ns_BSPlatform_BSModsManager_GetFollowedContentListSyncCallback {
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

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void GetFollowedContentListSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetFollowedContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::GetFollowedContentListSyncCallback(BNetResult aeResult, uint64_t, const ContentArray& arContentList,
                                     BNetResult* apResultOut, ContentArray* apContentListOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
    if (apContentListOut && aeResult == kBNetResult_Success)
        arContentList.CopyTo(*apContentListOut);
}

}
}   // namespace ns_BSPlatform_BSModsManager_GetFollowedContentListSyncCallback

// @f4 0x1425849b0  bsplatform/BSModsManager.cpp:2229
namespace ns_BSPlatform_BSModsManager_GetFeaturedContentListSyncCallback {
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

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void GetFeaturedContentListSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::GetFeaturedContentList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::GetFeaturedContentListSyncCallback(BNetResult aeResult, uint64_t, const ContentArray& arContentList,
                                     BNetResult* apResultOut, ContentArray* apContentListOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
    if (apContentListOut && aeResult == kBNetResult_Success)
        arContentList.CopyTo(*apContentListOut);
}

}
}   // namespace ns_BSPlatform_BSModsManager_GetFeaturedContentListSyncCallback

// @f4 0x1425849e0  bsplatform/BSModsManager.cpp:2383
namespace ns_BSPlatform_BSModsManager_SearchContentSyncCallback {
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

class BSUserContent;
typedef BSTArray<BSUserContent, BSTArrayHeapAllocator> ContentArray;

class BSModsManager
{
public:
    void SearchContentSyncCallback(BNetResult result, uint64_t requestId, const ContentArray& contents,
                       BNetResult* resultOut, ContentArray* contentsOut);
};

// Completion callback bound by BSModsManager::SearchContent: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::SearchContentSyncCallback(BNetResult aeResult, uint64_t, const ContentArray& arContentList,
                                     BNetResult* apResultOut, ContentArray* apContentListOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
    if (apContentListOut && aeResult == kBNetResult_Success)
        arContentList.CopyTo(*apContentListOut);
}

}
}   // namespace ns_BSPlatform_BSModsManager_SearchContentSyncCallback

// @f4 0x142584a10  bsplatform/BSModsManager.cpp:2516
namespace ns_BSPlatform_BSModsManager_GetCategoriesListSyncCallback {
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

typedef BSTArray<BSString, BSTArrayHeapAllocator> NameArray;

class BSModsManager
{
public:
    void GetCategoriesListSyncCallback(BNetResult result, uint64_t requestId, const NameArray& categories,
                       BNetResult* resultOut, NameArray* categoriesOut);
};

// Completion callback bound by BSModsManager::GetCategoriesList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::GetCategoriesListSyncCallback(BNetResult aeResult, uint64_t, const NameArray& arCategories,
                                     BNetResult* apResultOut, NameArray* apCategoriesOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
    if (apCategoriesOut && aeResult == kBNetResult_Success)
        arCategories.CopyTo(*apCategoriesOut);
}

}
}   // namespace ns_BSPlatform_BSModsManager_GetCategoriesListSyncCallback

// @f4 0x142584a40  bsplatform/BSModsManager.cpp:2661
namespace ns_BSPlatform_BSModsManager_GetBlacklistSyncCallback {
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

typedef BSTArray<BSString, BSTArrayHeapAllocator> NameArray;

class BSModsManager
{
public:
    void GetBlacklistSyncCallback(BNetResult result, uint64_t requestId, const NameArray& blacklist,
                       BNetResult* resultOut, NameArray* blacklistOut);
};

// Completion callback bound by BSModsManager::GetBlacklist: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSModsManager::GetBlacklistSyncCallback(BNetResult aeResult, uint64_t, const NameArray& arBlacklist,
                                     BNetResult* apResultOut, NameArray* apBlacklistOut)
{
    if (apResultOut)
        *apResultOut = aeResult;
    if (apBlacklistOut && aeResult == kBNetResult_Success)
        arBlacklist.CopyTo(*apBlacklistOut);
}

}
}   // namespace ns_BSPlatform_BSModsManager_GetBlacklistSyncCallback

// @f4 0x142584c30  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcCreationInfo.h:173
namespace ns_bnet_UgcCreationInfo_ctor_FixedVector {
void bnet_impl_detail_FixedString_Append_char_128(void* pString, const char* text);
void bnet_impl_detail_FixedString_Append_char_512_1_0(void* pString, const char* text);
void bnet_impl_detail_FixedString_Append_char_50(void* pString, const char* text);
const char* bnet_LanguageEnumToString(int language);
void bnet_impl_FixedVector_assign_Platform(void* pVector, void* first, void* last);

namespace std {

// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};

}  // namespace std

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
// The heap block of a string or list, freed when anything after it fails.
template <class T>
class HeapBlock : public std::_Container_base0
{
public:
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;

    HeapBlock() : _Myfirst(nullptr), _Mylast(nullptr), _Myend(nullptr) {}
    ~HeapBlock();
};

template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator,
          void(__cdecl* AppendFn)(void*, const char*)>
class FixedString
{
public:
    HeapBlock<char> m_block;
    unsigned __int64 m_length;
    unsigned char m_buffer[Size];

    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_block._Orphan_all();
        m_block._Mylast = m_block._Myfirst;
    }
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_block._Orphan_all();
        m_block._Mylast = m_block._Myfirst;
        AppendFn(this, text);
    }
    ~FixedString();
};

// src: PDB 1.10.155
struct PlatformRange
{
    void* first;
    void* last;
};

// src: PDB 1.10.155
template <class T, unsigned int Capacity, unsigned int FlagA, class Allocator>
class FixedVector
{
public:
    HeapBlock<T> m_block;
    unsigned __int64 m_size;
    unsigned char m_buffer[Capacity * sizeof(T)];

    FixedVector() : m_size(0) {}
    FixedVector(PlatformRange range) : m_size(0)
    {
        bnet_impl_FixedVector_assign_Platform(this, range.first, range.last);
    }
    ~FixedVector();
};

}  // namespace _impl

// src: PDB 1.10.155
enum Platform
{
};

}  // namespace bnet

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator, bnet_impl_detail_FixedString_Append_char_128> TitleString;
typedef bnet::_impl::FixedString<512, 1, 0, bnet::_impl::StdAllocator, bnet_impl_detail_FixedString_Append_char_512_1_0> DescriptionString;
typedef bnet::_impl::FixedString<256, 1, 1, bnet::_impl::StdAllocator, nullptr> NotesString;
typedef bnet::_impl::FixedString<50, 1, 1, bnet::_impl::StdAllocator, bnet_impl_detail_FixedString_Append_char_50> LanguageString;
typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator, nullptr> ProductNameString;
typedef bnet::_impl::FixedString<96, 1, 1, bnet::_impl::StdAllocator, nullptr> AuthorEmailString;
typedef bnet::_impl::FixedVector<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator, nullptr>, 40, 1, bnet::_impl::StdAllocator> CategoryVector;
typedef bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator> PlatformVector;
typedef bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator, nullptr>, 16, 1, bnet::_impl::StdAllocator> RequiredModVector;
typedef bnet::_impl::FixedVector<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator, nullptr>, 16, 1, bnet::_impl::StdAllocator> RequiredDlcVector;

namespace bnet {

// src: PDB 1.10.155
template <class T, int N>
class Optional
{
public:
    unsigned char m_unused;
    bool m_hasData;

    Optional() : m_hasData(false)
    {
    }
    ~Optional();
};

// src: PDB 1.10.155
class UgcCreationInfo
{
public:
    TitleString m_title;
    DescriptionString m_description;
    bool m_notesSet;
    NotesString m_notes;
    CategoryVector m_categories;
    bool m_langSet;
    LanguageString m_lang;
    bool m_productNameSet;
    ProductNameString m_productName;
    PlatformVector m_platforms;
    RequiredModVector m_requiredMods;
    RequiredDlcVector m_requiredDlcs;
    Optional<bool, 1> m_wip;
    Optional<bool, 1> m_cc_isCreationClubContent;
    Optional<bool, 1> m_isBundle;
    AuthorEmailString m_cc_authorEmail;

    UgcCreationInfo(const char* title, const char* description, PlatformVector& platforms);  // src: PC_PDB_2019 0x142584c30
};

// src: PDB 1.10.155
inline _impl::PlatformRange GetPlatformRange(PlatformVector& platforms)
{
    Platform* first = (Platform*)platforms.m_block._Myfirst;
    Platform* last = (Platform*)platforms.m_block._Mylast;
    Platform* end;
    if (first != last)
    {
        end = &first[platforms.m_size];
    }
    else
    {
        end = (Platform*)&platforms.m_buffer[4 * platforms.m_size];
    }
    if (first == last)
    {
        first = (Platform*)platforms.m_buffer;
    }
    _impl::PlatformRange range = { first, end };
    return range;
}

UgcCreationInfo::UgcCreationInfo(const char* title, const char* description, PlatformVector& platforms)
    : m_title(title),
      m_description(description),
      m_notesSet(false),
      m_categories(),
      m_langSet(false),
      m_lang(bnet_LanguageEnumToString(2)),
      m_productNameSet(false),
      m_platforms(GetPlatformRange(platforms)),
      m_requiredMods(),
      m_requiredDlcs(),
      m_wip(),
      m_cc_isCreationClubContent(),
      m_isBundle(),
      m_cc_authorEmail()
{
}

}  // namespace bnet
}   // namespace ns_bnet_UgcCreationInfo_ctor_FixedVector

// @f4 0x142585370  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:123
namespace ns_bnet_impl_FixedVector_ctor_BSModsManager {

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_assign_Platform(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* first, void* last)
{
	m_p3 = 0;
	bnet_impl_FixedVector_assign_Platform(this, first, last);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_BSModsManager

// @f4 0x142585860  VC/functional:673
namespace ns_std_function_ctor_BSStringT_BSModsManager {
// src: PC_PDB_2019 0x142585860

extern "C" {
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    extern char std_Func_impl_vftable_Callable_obj_Bind_1_4[];
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
}
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }

// Bound callable: observable qwords at 0, 8, 0x10 and 0x30.
struct BindObj {
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// Heap _Func_impl: vptr at 0, callable copy at +8, +0x10, +0x18 and +0x38.
struct FuncImpl {
    const void* vtbl;
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// std::function stores its impl pointer at +0x18.
struct FuncClass {
    char pad[0x18];
    FuncImpl* impl;
};

FuncClass* std_function_ctor_BSStringT(FuncClass* self, BindObj* _Func) {
    FuncImpl* impl;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (!impl) std::_Xbad_alloc();
    impl->vtbl = &std_Func_impl_vftable_Callable_obj_Bind_1_4;
    impl->f0 = _Func->f0;
    impl->f8 = _Func->f8;
    impl->f10 = _Func->f10;
    impl->f30 = _Func->f30;
    try { self->impl = impl; } catch (...) { self->pad[0] = 0; throw; }
    return self;
}
}   // namespace ns_std_function_ctor_BSStringT_BSModsManager

// @f4 0x142585960  VC/functional:673
namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_Bind {
// src: PC_PDB_2019 0x142585960

extern "C" {
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1_3;
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
}
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }

// Bound callable: observable qwords at 0, 8, 0x10 and 0x30.
struct BindObj {
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// Heap _Func_impl: vptr at 0, callable copy at +8, +0x10, +0x18 and +0x38.
struct FuncImpl {
    const void* vtbl;
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};

// std::function stores its impl pointer at +0x18.
struct FuncClass {
    char pad[0x18];
    FuncImpl* impl;
};

FuncClass* std_function_ctor_BSUserContent(FuncClass* self, BindObj* _Func) {
    FuncImpl* impl;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (!impl) std::_Xbad_alloc();
    impl->vtbl = &std_Func_impl_vftable_Callable_obj_Bind_1_3;
    impl->f0 = _Func->f0;
    impl->f8 = _Func->f8;
    impl->f10 = _Func->f10;
    impl->f30 = _Func->f30;
    try { self->impl = impl; } catch (...) { self->pad[0] = 0; throw; }
    return self;
}
}   // namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_Bind

// @f4 0x142585d20  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_BSStringT {
// src: PC_PDB_2019 0x142585d20

extern "C" {
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1;
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
}

struct BindObj {
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};
struct FuncImpl {
    const void* vtbl;
    void* f0;
    void* f8;
    void* f10;
    char pad[0x18];
    void* f30;
};
struct FuncClass { char pad[0x18]; FuncImpl* impl; };

FuncClass* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor(FuncClass* self, BindObj* _Func) {
    FuncImpl* impl;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (!impl) std::_Xbad_alloc();
    impl->vtbl = &std_Func_impl_vftable_Callable_obj_Bind_1;
    impl->f0 = _Func->f0;
    impl->f8 = _Func->f8;
    impl->f10 = _Func->f10;
    impl->f30 = _Func->f30;
    try { self->impl = impl; } catch (...) { self->pad[0] = 0; throw; }
    return self;
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_BSStringT

// @f4 0x142585e70  VC/Memory:1369
struct std_unique_ptr_operator_assign_ExamineMenu_Struct {
    void* unk00;
};

extern "C" std_unique_ptr_operator_assign_ExamineMenu_Struct* std_unique_ptr_BSStorage_std_default_delete_BSStorage_operator_assign(std_unique_ptr_operator_assign_ExamineMenu_Struct* self, void** other)
{
    void* incoming = *other;
    *other = nullptr;
    void* current = self->unk00;
    if (incoming != current) {
        if (current != nullptr) {
            void** vtable = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(current, 1);
        }
        self->unk00 = incoming;
    }
    return self;
}

// @f4 0x142585f20  VC/functional:1152
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_operator_call_BSStringT_char_DynamicMemoryManagementPol(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}

// @f4 0x142585f50  VC/functional:1152
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_operator_call_BSTArray_BSUserContent(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}

// @f4 0x142585f80  VC/functional:1152
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Bind_operator_call_BSModsManager_BSUserContent(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}

// @f4 0x142585fb0  VC/functional:1152
namespace ns_std_Bind_operator_call_BSModsManager_char {
struct Object {
    void (*unknown000)(void* target, uint32_t value, void* source, void* context, uint64_t extra);
    uint64_t unknown008;
    uint8_t unknown010[0x18];
    void* unknown028;
};

void std_Bind_operator_call_BSModsManager_char(Object* object, const uint32_t& _V0, void* const& _V1, void* const& _V2)
{
    object->unknown000(object->unknown028, _V0, _V1, _V2, object->unknown008);
}
}   // namespace ns_std_Bind_operator_call_BSModsManager_char

// @f4 0x142585fe0  VC/functional:1152
struct CallbackObject {
    void (*unknown000)(void* listener, uint32_t value, void* source, void* context, void* firstData, void* secondData);
    void* unknown008;
    void* unknown010;
    uint8_t unknown018[0x18];
    void* unknown030;
};

void std_Bind_operator_call_char_BSStringT_DynamicMemoryManagementPol(CallbackObject* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown000(object->unknown030, value, source, context, object->unknown010, object->unknown008);
}

// @f4 0x1425860a0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_dee51a7f {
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

uint32_t ArrayPartitionRecursive_lambda_dee51a7f(BSTArray<BSString>& arArray, const CompareStrings& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex) {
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
}   // namespace ns_ArrayPartitionRecursive_lambda_dee51a7f

// @f4 0x142586200  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_dee51a7f {
unsigned int ArrayPartitionRecursive_lambda_dee51a7f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_dee51a7f(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_dee51a7f(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_dee51a7f(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_dee51a7f

// @f4 0x142586290  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_BSModsManager {
extern "C" {
    void bnet_impl_Memory_Deleter_bnet_std_BSModsManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_bnet_std_BSModsManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_bnet_std_BSModsManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_BSModsManager

// @f4 0x1425862f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSModsManager {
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
namespace BSPlatform { class BSModsManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSModsManager> Bind;

// src: PC_PDB_2019 0x1425862f0
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSModsManager

// @f4 0x142586390  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSModsManager_2 {
struct Src {
    uint8_t pad0[0x8];
    uint64_t a;
    uint8_t b;
    uint8_t pad11[0x7];
    uint64_t c;
    uint8_t pad20[0x428];
    uint64_t d;
    uint64_t e;
};

extern "C" void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable;
extern "C" void* bnet_CallbackBind_vftable_bnet_std_BSModsManager;
extern "C" void* (*bnet_impl_Memory_s_allocator)(uint64_t size);
extern "C" void* bnet_impl_UniquePtrFactory_Create_bnet_std_BSModsManager(void* self, void* obj);

struct Obj {
    void* volatile vtable;
    uint64_t a;
    uint8_t b;
    uint8_t pad11[0x7];
    volatile uint64_t c;
    volatile int64_t d;
    uint8_t pad28[0x8];
    volatile uint64_t e;
    volatile uint8_t f;
    uint8_t pad39[0x207];
    volatile uint64_t g;
    volatile uint8_t h;
    uint8_t pad249[0x1ff];
    uint64_t i;
    uint64_t j;

    Obj(Src* src)
    {
        vtable = &bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable;
        a = src->a;
        b = src->b;
        c = src->c;
        d = -1;
        e = 0;
        f = 0;
        g = 0;
        h = 0;
        vtable = &bnet_CallbackBind_vftable_bnet_std_BSModsManager;
        i = src->d;
        j = src->e;
    }
};

struct Guard {
    volatile uint32_t v;
    uint32_t pad;
    uint64_t q;
};

void* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSModsManager_2(void* self, Src* arg1)
{
    Guard guard;
    guard.v = 0;
    void* mem = bnet_impl_Memory_s_allocator(0x458);
    Obj* obj = mem ? new (mem) Obj(arg1) : 0;
    bnet_impl_UniquePtrFactory_Create_bnet_std_BSModsManager(self, obj);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSModsManager_2

// @f4 0x142586450  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_CallbackBind {
extern "C" {
    void bnet_impl_Memory_Deleter_CallbackBind(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_CallbackBind(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_CallbackBind);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_CallbackBind

// @f4 0x1425864b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager {
// src: PC_PDB_2019 0x1425864b0
// Change from candidate_retval: split allocation and construction (class operator new +
// placement new) so each step can keep its own EH slot for the pointer (note next idea;
// L0429: <new> forces a cleanup scope).
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_10_16;
void bnet_Callback_ctor_10_16(void *dst, const void *src);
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
		bnet_Callback_ctor_10_16(this, &source);
		vtable = &bnet_CallbackBind_vftable_10_16;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_CallbackBind(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_CallbackBind(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager

// @f4 0x142586550  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_2 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_2(void* source, void* reference, void* context, void* userData, int flags);
void bnet_impl_UniquePtrFactory_Create_CallbackBind(void* object, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_2(void* object, void* arg1, void* context, void* userData)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_2(arg1, arg1, context, userData, 0);
    bnet_impl_UniquePtrFactory_Create_CallbackBind(object, value);
    return object;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_2

// @f4 0x142586580  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSModsManager {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcContent_25_BSModsManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSModsManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcContent_25_BSModsManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSModsManager

// @f4 0x1425865e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_3 {
// src: PC_PDB_2019 0x1425865e0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager;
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
		vtable = &bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSModsManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_3(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSModsManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_3

// @f4 0x142586680  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_4 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_4(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSModsManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_4(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_4(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcContent_25_BSModsManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_4

// @f4 0x1425866b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_FileChunk_BSModsManager {
extern "C" {
    void bnet_impl_Memory_Deleter_FileChunk_BSModsManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_FileChunk_BSModsManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_FileChunk_BSModsManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_FileChunk_BSModsManager

// @f4 0x142586710  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_5 {
// src: PC_PDB_2019 0x142586710
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_FileChunk_BSModsManager;
void bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_ctor(void *dst, const void *src);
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
		bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_ctor(this, &source);
		vtable = &bnet_CallbackBind_vftable_FileChunk_BSModsManager;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_FileChunk_BSModsManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_5(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_FileChunk_BSModsManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_5

// @f4 0x1425867b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_6(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_FileChunk_BSModsManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_6(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_6(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_FileChunk_BSModsManager(self, value);
    return self;
}

// @f4 0x1425867e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcChunkUploadResult {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcChunkUploadResult_BSModsManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcChunkUploadResult(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcChunkUploadResult_BSModsManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcChunkUploadResult

// @f4 0x142586840  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_7 {
// src: PC_PDB_2019 0x142586840 (bnet::CallbackFactory::Create<CallbackBind<...>, const CallbackBind<...>&>, BSModsManager.cpp)

namespace BSPlatform
{
	class BSModsManager;
}

namespace bnet
{
	extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);
	class UgcChunkUploadResult;

	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	template <class R, class I>
	class Callback
	{
	public:
		Callback(const Callback& other);
		virtual ~Callback();

		void* m_context;
		bool m_dataSet;
		R m_result;
		I m_info;
	};

	template <class C, class L>
	class CallbackBind : public C
	{
	public:
		L* m_listener;
		void (*m_fct)(L*);
	};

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
		template <class T, class A>
		static UniquePtr<T> Create(A arg1);
	};

	template <class T, class A>
	UniquePtr<T> CallbackFactory::Create(A arg1)
	{
		return _impl::UniquePtrFactory::Create<T>(new (bnet_impl_Memory_s_allocator(sizeof(T))) T(arg1));
	}

	typedef CallbackBind<Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>, BSPlatform::BSModsManager> UgcChunkUploadBind;
	template UniquePtr<UgcChunkUploadBind> CallbackFactory::Create<UgcChunkUploadBind, const UgcChunkUploadBind&>(const UgcChunkUploadBind& arg1);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_7

// @f4 0x1425868e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_8 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_8(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcChunkUploadResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_8(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_8(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcChunkUploadResult(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_8

// @f4 0x142586910  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcContent_BSModsManager {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcContent_BSModsManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcContent_BSModsManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcContent_BSModsManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcContent_BSModsManager

// @f4 0x142586970  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_9 {
// src: PC_PDB_2019 0x142586970
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcContent_BSModsManager;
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
		vtable = &bnet_CallbackBind_vftable_UgcContent_BSModsManager;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcContent_BSModsManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_9(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcContent_BSModsManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_9

// @f4 0x142586a10  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_10 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_10(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcContent_BSModsManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_10(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_10(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcContent_BSModsManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_10

// @f4 0x142586a40  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSModsManager {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcCreationResult_BSModsManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSModsManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcCreationResult_BSModsManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSModsManager

// @f4 0x142586aa0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_11 {
// src: PC_PDB_2019 0x142586aa0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcCreationResult_BSModsManager;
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
		vtable = &bnet_CallbackBind_vftable_UgcCreationResult_BSModsManager;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSModsManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_11(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSModsManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_11

// @f4 0x142586b40  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_12 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_12(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSModsManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_12(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_12(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcCreationResult_BSModsManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_12

// @f4 0x142586b70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSModsManager {
extern "C" {
    void bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSModsManager(void*);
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSModsManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSModsManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSModsManager

// @f4 0x142586bd0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_13 {
// src: PC_PDB_2019 0x142586bd0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcListCategoriesResult_BSModsManager;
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
		vtable = &bnet_CallbackBind_vftable_UgcListCategoriesResult_BSModsManager;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSModsManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_13(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSModsManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_13

// @f4 0x142586c70  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_14(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSModsManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_14(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_14(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcListCategoriesResult_BSModsManager(self, value);
    return self;
}

// @f4 0x142586ca0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSModsManager {
// The function that releases the owned pointer.  src: traced callee
extern "C" void bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSModsManager(void* object);

// Reports a failed assert and asks the caller to break.  src: reasoned name
extern "C" bool bnet_impl_OnAssertFail(const char* expression, const char* message,
                              const char* file, uint32_t line);

// The owning pointer: the target and the function that releases it.
// src: RTTI (bnet UniquePtrFactory.h)
struct UniquePtr {
    void* m_ptr;                    // 0x00
    void (*m_deleter)(void*);       // 0x08
};

// The factory's scratch word, published while the pointer is installed.
// src: reasoned name
struct FactoryState {
    volatile int32_t state;         // 0x00
    char pad[0x0c];
};

// The leaker diagnostic and the source location it is raised from.
// src: string in the executable
static const char* const kExpression = "m_ptr == nullptr || m_deleter != nullptr";
static const char* const kMessage = "Expected no deleter with null pointer";
static const char* const kFile =
    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\impl/memory/UniquePtrFactory.h";

// Takes ownership of the pointer with the factory's deleter and rejects a null
// pointer that would otherwise carry a deleter.  src: reasoned name
UniquePtr* bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSModsManager(UniquePtr* self, void* ptr)
{
    FactoryState state = { 0 };

    self->m_ptr = ptr;
    self->m_deleter = bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSModsManager;

    if (ptr != NULL && self->m_deleter == NULL)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x5a))
            __debugbreak();
    }

    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSModsManager

// @f4 0x142586d00  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_15 {
// src: PC_PDB_2019 0x142586d00
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcPagedContentListResult_BSModsManager;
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
		vtable = &bnet_CallbackBind_vftable_UgcPagedContentListResult_BSModsManager;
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

UniquePtr bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSModsManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_15(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSModsManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_15

// @f4 0x142586da0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_16 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_16(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSModsManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_16(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_16(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UgcPagedContentListResult_BSModsManager(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_16

// @f4 0x142586f10  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_10_16 {
template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

void bnet_Callback_DefaultData_10_16(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_10_16

// @f4 0x142586f60  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_UgcContent_25 {
// src: PC_PDB_2019 0x142586f60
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

void bnet_Callback_DefaultData_UgcContent_25(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_UgcContent_25

// @f4 0x142586fb0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_FileChunk {
namespace bnet {

class FileChunk;
class HttpResponseInfo;
enum BNetError { BNetError_None };

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void reset()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
    }

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    R m_data;                   // 0x18
    BNetError m_error;          // 0x28
    char m_status[0x400];       // 0x30

private:
    template <class T> void DefaultData();
};

// src: PC_PDB_2019 0x142586fb0
template <class R, class A>
template <class T>
void Callback<R, A>::DefaultData()
{
    T old;
    old.Take(m_data);
    old.reset();
}

template void Callback<UniquePtr<FileChunk>, HttpResponseInfo>::DefaultData<UniquePtr<FileChunk> >();

}
}   // namespace ns_bnet_Callback_DefaultData_FileChunk

// @f4 0x142587000  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_UgcChunkUploadResult {
// src: PC_PDB_2019 0x142587000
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

void bnet_Callback_DefaultData_UgcChunkUploadResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_UgcChunkUploadResult

// @f4 0x142587050  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_UniquePtr_UgcContent {
// src: PC_PDB_2019 0x142587050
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

void bnet_Callback_DefaultData_UniquePtr_UgcContent(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_UniquePtr_UgcContent

// @f4 0x1425870a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_UgcCreationResult {
// src: PC_PDB_2019 0x1425870a0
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

void bnet_Callback_DefaultData_UgcCreationResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_UgcCreationResult

// @f4 0x1425870f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_UgcListCategoriesResult {
// src: PC_PDB_2019 0x1425870f0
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

void bnet_Callback_DefaultData_UgcListCategoriesResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_UgcListCategoriesResult

// @f4 0x142587140  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_UgcPagedContentListResult {
// src: PC_PDB_2019 0x142587140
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

void bnet_Callback_DefaultData_UgcPagedContentListResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_UgcPagedContentListResult

// @f4 0x142587190  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_bnet_std_void_t {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_std_void_t(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_std_void_t

// @f4 0x1425871c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_FixedString {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_FixedString(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_FixedString

// @f4 0x1425871f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_UgcContent {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_UgcContent(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_UgcContent

// @f4 0x142587220  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_FileChunk {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_FileChunk(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_FileChunk

// @f4 0x142587250  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcChunkUploadResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_UgcChunkUploadResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcChunkUploadResult

// @f4 0x142587280  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcContent {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_UgcContent(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcContent

// @f4 0x1425872b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcCreationResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_UgcCreationResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcCreationResult

// @f4 0x1425872e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcListCategoriesResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_UgcListCategoriesResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcListCategoriesResult

// @f4 0x142587310  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcPagedContentListResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_UgcPagedContentListResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_UgcPagedContentListResult

// @f4 0x142587340  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_bnet_std_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_std_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_std_BSModsManager

// @f4 0x142587370  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_CallbackBind {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_CallbackBind(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_CallbackBind

// @f4 0x1425873a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcContent_25_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcContent_25_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcContent_25_BSModsManager

// @f4 0x1425873d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_FileChunk_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_FileChunk_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_FileChunk_BSModsManager

// @f4 0x142587400  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcChunkUploadResult_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcChunkUploadResult_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcChunkUploadResult_BSModsManager

// @f4 0x142587430  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcContent_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcContent_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcContent_BSModsManager

// @f4 0x142587460  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcCreationResult_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcCreationResult_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcCreationResult_BSModsManager

// @f4 0x142587490  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcListCategoriesResult_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcListCategoriesResult_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcListCategoriesResult_BSModsManager

// @f4 0x1425874c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UgcPagedContentListResult_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UgcPagedContentListResult_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcPagedContentListResult_BSModsManager

// @f4 0x1425874f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_bnet_impl_RefCount {
class RefCount {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_impl_RefCount(RefCount* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_impl_RefCount

// @f4 0x142587520  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_bnet_std_void_t {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_std_void_t(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_std_void_t

// @f4 0x142587550  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_FixedString {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_FixedString(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_FixedString

// @f4 0x142587580  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_UgcContent {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_UgcContent(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_UgcContent

// @f4 0x1425875b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_FileChunk {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_FileChunk(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_FileChunk

// @f4 0x1425875e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcChunkUploadResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_UgcChunkUploadResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcChunkUploadResult

// @f4 0x142587610  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcContent {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_UgcContent(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcContent

// @f4 0x142587640  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcCreationResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_UgcCreationResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcCreationResult

// @f4 0x142587670  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcListCategoriesResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_UgcListCategoriesResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcListCategoriesResult

// @f4 0x1425876a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcPagedContentListResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_UgcPagedContentListResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_UgcPagedContentListResult

// @f4 0x1425876d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_bnet_std_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_std_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_std_BSModsManager

// @f4 0x142587700  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_CallbackBind {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_CallbackBind(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_CallbackBind

// @f4 0x142587730  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcContent_25_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcContent_25_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcContent_25_BSModsManager

// @f4 0x142587760  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_FileChunk_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_FileChunk_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_FileChunk_BSModsManager

// @f4 0x142587790  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcChunkUploadResult_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcChunkUploadResult_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcChunkUploadResult_BSModsManager

// @f4 0x1425877c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcContent_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcContent_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcContent_BSModsManager

// @f4 0x1425877f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcCreationResult_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcCreationResult_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcCreationResult_BSModsManager

// @f4 0x142587820  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcListCategoriesResult_BSModsManager

// @f4 0x142587850  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSModsManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSModsManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcPagedContentListResult_BSModsManager

// @f4 0x142587880  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSModsManager {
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
namespace BSPlatform { class BSModsManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSModsManager> Bind;

// src: PC_PDB_2019 0x142587880
template <>
Bind* bnet::_impl::Memory::New<Bind, const Bind&>(const Bind& a1)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Bind))) Bind(a1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSModsManager

// @f4 0x142587900  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSModsManager_2 {
namespace BSPlatform
{
class BSModsManager;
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
typedef CallbackBind<VoidCallback, BSPlatform::BSModsManager> BoundModsCallback;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x142587900
template <>
BoundModsCallback* Memory::New<BoundModsCallback, BoundModsCallback>(BoundModsCallback&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(BoundModsCallback));
    return ::new (ptr) BoundModsCallback(static_cast<BoundModsCallback&&>(arg1));
}
}
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_BSModsManager_2

// @f4 0x1425879a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager {
// src: placeholder name bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager (the real member is a CallbackBind<...>::Clone of a large template)
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_10_16;
void bnet_Callback_ctor_10_16(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_10_16(this, &source);
		vtable = &bnet_CallbackBind_vftable_10_16;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager

// @f4 0x142587a20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_2 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_10_16[];
    extern void* bnet_CallbackBind_vftable_10_16[];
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
        : vtbl(bnet_Callback_vftable_10_16), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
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
        vtbl = bnet_CallbackBind_vftable_10_16;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_2

// @f4 0x142587ad0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_3 {
// src: PC_PDB_2019 0x142587ad0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager;
void bnet_Callback_ctor_UgcContent(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcContent(this, &source);
		vtable = &bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_3(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_3

// @f4 0x142587b50  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_4 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_UgcContent_25[];
    extern void* bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager[];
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
        : vtbl(bnet_Callback_vftable_UgcContent_25), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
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
        vtbl = bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_4

// @f4 0x142587c00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_5 {
// src: PC_PDB_2019 0x142587c00
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_FileChunk_BSModsManager;
void bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_ctor(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_ctor(this, &source);
		vtable = &bnet_CallbackBind_vftable_FileChunk_BSModsManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_5(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_5

// @f4 0x142587c80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_6 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_FileChunk[];
    extern void* bnet_CallbackBind_vftable_FileChunk_BSModsManager[];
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
        : vtbl(bnet_Callback_vftable_FileChunk), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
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
        vtbl = bnet_CallbackBind_vftable_FileChunk_BSModsManager;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_6

// @f4 0x142587d30  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_7 {
// src: PC_PDB_2019 0x142587d30
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcChunkUploadResult;
void bnet_Callback_ctor_UgcChunkUploadResult(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcChunkUploadResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcChunkUploadResult;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_7(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_7

// @f4 0x142587db0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_8 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_UgcChunkUploadResult[];
    extern void* bnet_CallbackBind_vftable_UgcChunkUploadResult[];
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
        : vtbl(bnet_Callback_vftable_UgcChunkUploadResult), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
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
        vtbl = bnet_CallbackBind_vftable_UgcChunkUploadResult;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_8

// @f4 0x142587e60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_9 {
// src: PC_PDB_2019 0x142587e60
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcContent_BSModsManager;
void bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcContent_BSModsManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_9(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_9

// @f4 0x142587ee0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_10 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_UniquePtr_UgcContent[];
    extern void* bnet_CallbackBind_vftable_UgcContent_BSModsManager[];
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
        vtbl = bnet_CallbackBind_vftable_UgcContent_BSModsManager;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_10

// @f4 0x142587f90  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_11 {
// src: PC_PDB_2019 0x142587f90
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcCreationResult_BSModsManager;
void bnet_Callback_ctor_UgcCreationResult(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcCreationResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcCreationResult_BSModsManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_11(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_11

// @f4 0x142588010  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_12 {
namespace BSPlatform {
class __single_inheritance BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;
template <class Type>
class UniquePtr;

// A pair of pointers that changes hands when moved.
struct SharedHandle {
    SharedHandle(SharedHandle&& other) : object(other.object), control(other.control)
    {
        other.object = 0;
        other.control = 0;
    }

    void* object;
    void* control;
};

// A request id that starts out invalid.
struct RequestId {
    RequestId() : value(-1) {}

    int64_t value;
    uint64_t unk08;
};

// A length-counted text buffer that starts empty.
template <size_t Capacity>
struct TextBuffer {
    TextBuffer() : length(0) { text[0] = 0; }

    size_t length;
    char text[Capacity];
};

// A completion callback for a request.  src: RTTI
template <class Result, class Info>
class Callback {
public:
    Callback(Callback&& other)
        : unk08(other.unk08), unk10(other.unk10), handle(static_cast<SharedHandle&&>(other.handle)), unk28(other.unk28)
    {
    }

    virtual Callback* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_12() = 0;

    void* unk08;
    bool unk10;
    SharedHandle handle;
    void* unk28;
    RequestId requestId;
    TextBuffer<0x208> firstText;
    TextBuffer<0x200> secondText;
};

// A callback bound to a member function of an object.  src: RTTI
template <class Base, class Target>
class CallbackBind : public Base {
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), target(other.target), method(other.method)
    {
    }

    virtual Base* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_12();

    Target* target;
    void (Target::*method)();
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

// Moves this callback into a newly allocated copy; returns null when the allocation fails.
template <class Base, class Target>
Base* CallbackBind<Base, Target>::bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_12()
{
    return new (bnet_impl_Memory_s_allocator(sizeof(CallbackBind))) CallbackBind(static_cast<CallbackBind&&>(*this));
}

template Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>*
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_12();

}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_12

// @f4 0x1425880c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_13 {
// src: PC_PDB_2019 0x1425880c0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcListCategoriesResult_BSModsManager;
void bnet_Callback_ctor_UgcListCategoriesResult(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcListCategoriesResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcListCategoriesResult_BSModsManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_13(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_13

// @f4 0x142588140  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_14 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_UgcListCategoriesResult[];
    extern void* bnet_CallbackBind_vftable_UgcListCategoriesResult_BSModsManager[];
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
        vtbl = bnet_CallbackBind_vftable_UgcListCategoriesResult_BSModsManager;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_14

// @f4 0x1425881f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_15 {
// src: PC_PDB_2019 0x1425881f0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_UgcPagedContentListResult_BSModsManager;
void bnet_Callback_ctor_UgcPagedContentListResult(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_UgcPagedContentListResult(this, &source);
		vtable = &bnet_CallbackBind_vftable_UgcPagedContentListResult_BSModsManager;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_15(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_15

// @f4 0x142588270  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_16 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_UgcPagedContentListResult[];
    extern void* bnet_CallbackBind_vftable_UgcPagedContentListResult_BSModsManager[];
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
        vtbl = bnet_CallbackBind_vftable_UgcPagedContentListResult_BSModsManager;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSModsManager_16

// @f4 0x142588330  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:742
namespace ns_bnet_impl_Memory_PlacementDelete_FixedString_10 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block); // frees vector storage
struct Vector;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(Vector* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer (VS2012: empty container base, then first/last/end).
struct Vector
{
    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

// Frees the vector's storage and empties it.
void bnet_impl_Memory_PlacementDelete_FixedString_10(Vector* ptr)
{
    if (ptr)
    {
        if (ptr->first)
        {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(ptr);
            bnet_impl_detail_ToValue_ctor_helper(ptr->first);
            ptr->first = NULL;
            ptr->last = NULL;
            ptr->end = NULL;
        }
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_FixedString_10

// @f4 0x142588370  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:742
namespace ns_bnet_impl_Memory_PlacementDelete_FixedString_32 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

extern "C" void bnet_impl_Memory_PlacementDelete_FixedString_32(void* ptr)
{
    if (ptr == nullptr) {
        return;
    }
    if (*reinterpret_cast<void**>(ptr) != nullptr) {
        reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(ptr);
        reinterpret_cast<void(__fastcall*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(*reinterpret_cast<void**>(ptr));
        *reinterpret_cast<void**>(ptr) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0x10) = nullptr;
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_FixedString_32

// @f4 0x1425883b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:742
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

extern "C" void bnet_impl_Memory_PlacementDelete_FixedString_64(void* self)
{
    if (self == nullptr) {
        return;
    }
    if (*reinterpret_cast<void**>(self) != nullptr) {
        reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        reinterpret_cast<void(__fastcall*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(*reinterpret_cast<void**>(self));
        *reinterpret_cast<void**>(self) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = nullptr;
    }
}

// @f4 0x1425883f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:742
namespace ns_bnet_impl_Memory_PlacementDelete_FixedString_128 {
// bnet_impl_Memory_PlacementDelete_FixedString_128: 54 bytes.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct VecHolder : public std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

void bnet_impl_Memory_PlacementDelete_FixedString_128(VecHolder* ptr)
{
    if (ptr) {
        if (ptr->first) {
            ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(ptr->first);
            ptr->first = 0;
            ptr->last = 0;
            ptr->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_FixedString_128

// @f4 0x142588460  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:685
namespace ns_bnet_impl_Memory_PlacementNew_FixedString_64 {
// src: PC_PDB_2019 0x142588460

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
};

namespace _detail {

// The string with an inline buffer of N characters; its move constructor is out of line.
template <class C, unsigned int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& a_rhs);
};

}  // namespace _detail

template <unsigned int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(FixedString&& a_rhs) :
        _detail::FixedString<char, N, A, B, Alloc>(std::move(a_rhs))
    {
    }
};

class Memory
{
public:
    // Constructs a T from arg1 in the memory at ptr (nothing when ptr is null).
    template <class T, class A1>
    static T* PlacementNew(void* ptr, A1&& arg1)
    {
        return new (ptr) T(std::forward<A1>(arg1));
    }
};

template FixedString<64, 1, 1, StdAllocator<char> >* Memory::PlacementNew<FixedString<64, 1, 1, StdAllocator<char> >, FixedString<64, 1, 1, StdAllocator<char> > >(void* ptr, FixedString<64, 1, 1, StdAllocator<char> >&& arg1);

}  // namespace _impl
}  // namespace bnet
}   // namespace ns_bnet_impl_Memory_PlacementNew_FixedString_64

// @f4 0x1425884d0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_lambda_dee51a7f {
uint32_t ArrayPartitionRecursive_lambda_dee51a7f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_dee51a7f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_lambda_dee51a7f(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_dee51a7f(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_dee51a7f(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_dee51a7f(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_lambda_dee51a7f

// @f4 0x142588550  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_bnet_std_BSModsManager {
// src: PC_PDB_2019 0x142588550 UniquePtr::StaticCast, pointer and deleter layout
// Release and Reset are inferred names for the ownership transfer.
namespace bnet_std { struct void_t; }
namespace BSPlatform { class BSModsManager; }
namespace bnet {
class HttpResponseInfo;
template<class P, class R> class Callback {};
template<class C, class T> class CallbackBind : public C {};
template<class T> class UniquePtr;
typedef Callback<bnet_std::void_t, HttpResponseInfo> ResponseCallback;
typedef CallbackBind<ResponseCallback, BSPlatform::BSModsManager> BoundCallback;

template<class T> class UniquePtr {
    T* m_ptr;
    void (*m_deleter)(T*);
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(T* p, void (*d)(T*)) : m_ptr(p), m_deleter(d) {}
    UniquePtr(UniquePtr&& p) : m_ptr(p.m_ptr), m_deleter(p.m_deleter) { p.m_ptr = nullptr; }
    ~UniquePtr() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    T* Release() {
        T* p = m_ptr;
        m_ptr = nullptr;
        m_deleter = nullptr;
        return p;
    }
    void Reset(T* p, void (*d)(T*)) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
protected:
    template<class U, class V>
    static UniquePtr<U> StaticCast(UniquePtr<V>&& ptr, void (*newDeleter)(U*)) {
        UniquePtr<V> owner(static_cast<UniquePtr<V>&&>(ptr));
        return UniquePtr<U>(owner.Release(), newDeleter);
    }
};
template UniquePtr<ResponseCallback> UniquePtr<BoundCallback>::StaticCast<ResponseCallback, BoundCallback>(
    UniquePtr<BoundCallback>&&, void (*)(ResponseCallback*));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_bnet_std_BSModsManager

// @f4 0x142588580  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSModsManager {
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t[];
void bnet_UniquePtr_StaticCast_bnet_std_BSModsManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSModsManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_bnet_std_BSModsManager(self, ptr, bnet_impl_Memory_Deleter_bnet_std_void_t, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSModsManager

// @f4 0x1425885b0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_CallbackBind {
// src: PC_PDB_2019 0x1425885b0
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <int Capacity, int Param1, int Param2, class Allocator>
class FixedString {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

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

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > ModIdString;
typedef _impl::FixedVector<ModIdString, 16, 1, _impl::StdAllocator<ModIdString> > ModIdVector;
typedef Callback<UniquePtr<const ModIdVector>, HttpResponseInfo> ModListCallback;
typedef CallbackBind<ModListCallback, BSPlatform::BSModsManager> ModListCallbackBind;

template UniquePtr<ModListCallback> UniquePtr<ModListCallbackBind>::StaticCast<ModListCallback, ModListCallbackBind>(
    UniquePtr<ModListCallbackBind>&& ptr,
    void (*newDeleter)(ModListCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_CallbackBind

// @f4 0x1425885e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_FixedVector {
extern const char bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_FixedString[];
void bnet_UniquePtr_StaticCast_CallbackBind(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_FixedVector(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_CallbackBind(self, ptr, bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_FixedString, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_FixedVector

// @f4 0x142588610  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcContent_25_BSModsManager {
// src: PC_PDB_2019 0x142588610 UniquePtr::StaticCast, pointer and deleter layout
// Release and Reset are inferred names for the ownership transfer.
namespace BSPlatform { class BSModsManager; }
namespace bnet {
class HttpResponseInfo;
class UgcContent;
namespace _impl {
    template<class T> class StdAllocator;
    template<class T, unsigned N, bool B, class A> class FixedVector;
}
template<class P, class R> class Callback {};
template<class C, class T> class CallbackBind : public C {};
template<class T> class UniquePtr;
typedef Callback<UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > >, HttpResponseInfo> ResponseCallback;
typedef CallbackBind<ResponseCallback, BSPlatform::BSModsManager> BoundCallback;

template<class T> class UniquePtr {
    T* m_ptr;
    void (*m_deleter)(T*);
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(T* p, void (*d)(T*)) : m_ptr(p), m_deleter(d) {}
    UniquePtr(UniquePtr&& p) : m_ptr(p.m_ptr), m_deleter(p.m_deleter) { p.m_ptr = nullptr; }
    ~UniquePtr() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    T* Release() {
        T* p = m_ptr;
        m_ptr = nullptr;
        m_deleter = nullptr;
        return p;
    }
    void Reset(T* p, void (*d)(T*)) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
protected:
    template<class U, class V>
    static UniquePtr<U> StaticCast(UniquePtr<V>&& ptr, void (*newDeleter)(U*)) {
        UniquePtr<V> owner(static_cast<UniquePtr<V>&&>(ptr));
        return UniquePtr<U>(owner.Release(), newDeleter);
    }
};
template UniquePtr<ResponseCallback> UniquePtr<BoundCallback>::StaticCast<ResponseCallback, BoundCallback>(
    UniquePtr<BoundCallback>&&, void (*)(ResponseCallback*));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcContent_25_BSModsManager

// @f4 0x142588640  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
extern const char bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_UgcContent[];
void bnet_UniquePtr_StaticCast_UgcContent_25_BSModsManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSModsManager(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcContent_25_BSModsManager(self, input, bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_UgcContent, key, 0);
    return self;
}

// @f4 0x142588670  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_FileChunk_BSModsManager {
// src: PC_PDB_2019 0x142588670
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class FileChunk;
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

typedef Callback<UniquePtr<FileChunk>, HttpResponseInfo> FileChunkCallback;
typedef CallbackBind<FileChunkCallback, BSPlatform::BSModsManager> FileChunkCallbackBind;

template UniquePtr<FileChunkCallback> UniquePtr<FileChunkCallbackBind>::StaticCast<FileChunkCallback, FileChunkCallbackBind>(
    UniquePtr<FileChunkCallbackBind>&& ptr,
    void (*newDeleter)(FileChunkCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_FileChunk_BSModsManager

// @f4 0x1425886a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_FileChunk_BSModsManager {
extern const char bnet_impl_Memory_Deleter_UniquePtr_FileChunk[];
void bnet_UniquePtr_StaticCast_FileChunk_BSModsManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_FileChunk_BSModsManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_FileChunk_BSModsManager(self, ptr, bnet_impl_Memory_Deleter_UniquePtr_FileChunk, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_FileChunk_BSModsManager

// @f4 0x1425886d0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcChunkUploadResult_BSModsManager {
// src: PC_PDB_2019 0x1425886d0
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcChunkUploadResult;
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

typedef Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo> UgcChunkUploadCallback;
typedef CallbackBind<UgcChunkUploadCallback, BSPlatform::BSModsManager> UgcChunkUploadCallbackBind;

template UniquePtr<UgcChunkUploadCallback> UniquePtr<UgcChunkUploadCallbackBind>::StaticCast<UgcChunkUploadCallback, UgcChunkUploadCallbackBind>(
    UniquePtr<UgcChunkUploadCallbackBind>&& ptr,
    void (*newDeleter)(UgcChunkUploadCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcChunkUploadResult_BSModsManager

// @f4 0x142588700  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcChunkUploadResult_BSModsManager {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_UgcChunkUploadResult(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_UgcChunkUploadResult_BSModsManager(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_UgcChunkUploadResult_BSModsManager(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_UgcChunkUploadResult as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_UgcChunkUploadResult_BSModsManager(void* ptr, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_UgcChunkUploadResult_BSModsManager(this, ptr, bnet_impl_Memory_Deleter_UniquePtr_UgcChunkUploadResult, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcChunkUploadResult_BSModsManager

// @f4 0x142588730  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcContent_BSModsManager {
// src: PC_PDB_2019 0x142588730
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcContent>, HttpResponseInfo> UgcContentCallback;
typedef CallbackBind<UgcContentCallback, BSPlatform::BSModsManager> UgcContentCallbackBind;

template UniquePtr<UgcContentCallback> UniquePtr<UgcContentCallbackBind>::StaticCast<UgcContentCallback, UgcContentCallbackBind>(
    UniquePtr<UgcContentCallbackBind>&& ptr,
    void (*newDeleter)(UgcContentCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcContent_BSModsManager

// @f4 0x142588760  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcContent_BSModsManager {
extern const char bnet_impl_Memory_Deleter_UniquePtr_UgcContent[];
void bnet_UniquePtr_StaticCast_UgcContent_BSModsManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcContent_BSModsManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcContent_BSModsManager(self, ptr, bnet_impl_Memory_Deleter_UniquePtr_UgcContent, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcContent_BSModsManager

// @f4 0x142588790  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcCreationResult_BSModsManager {
// src: PC_PDB_2019 0x142588790
namespace BSPlatform {
class BSModsManager;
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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> UgcCreationCallback;
typedef CallbackBind<UgcCreationCallback, BSPlatform::BSModsManager> UgcCreationCallbackBind;

template UniquePtr<UgcCreationCallback> UniquePtr<UgcCreationCallbackBind>::StaticCast<UgcCreationCallback, UgcCreationCallbackBind>(
    UniquePtr<UgcCreationCallbackBind>&& ptr,
    void (*newDeleter)(UgcCreationCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcCreationResult_BSModsManager

// @f4 0x1425887c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcCreationResult_BSModsManager {
extern const char bnet_impl_Memory_Deleter_UniquePtr_UgcCreationResult[];
void bnet_UniquePtr_StaticCast_UgcCreationResult_BSModsManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcCreationResult_BSModsManager(void* self, void* ptr, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcCreationResult_BSModsManager(self, ptr, bnet_impl_Memory_Deleter_UniquePtr_UgcCreationResult, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcCreationResult_BSModsManager

// @f4 0x1425887f0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BSModsManager {
// src: PC_PDB_2019 0x1425887f0
namespace BSPlatform {
class BSModsManager;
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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcListCategoriesResult>, HttpResponseInfo> UgcListCategoriesCallback;
typedef CallbackBind<UgcListCategoriesCallback, BSPlatform::BSModsManager> UgcListCategoriesCallbackBind;

template UniquePtr<UgcListCategoriesCallback> UniquePtr<UgcListCategoriesCallbackBind>::StaticCast<UgcListCategoriesCallback, UgcListCategoriesCallbackBind>(
    UniquePtr<UgcListCategoriesCallbackBind>&& ptr,
    void (*newDeleter)(UgcListCategoriesCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BSModsManager

// @f4 0x142588820  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
extern const char bnet_impl_Memory_Deleter_UniquePtr_UgcListCategoriesResult[];
void bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BSModsManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSModsManager(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BSModsManager(self, input, bnet_impl_Memory_Deleter_UniquePtr_UgcListCategoriesResult, key, 0);
    return self;
}

// @f4 0x142588850  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BSModsManager {
// src: PC_PDB_2019 0x142588850
namespace BSPlatform {
class BSModsManager;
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
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo> UgcPagedContentListCallback;
typedef CallbackBind<UgcPagedContentListCallback, BSPlatform::BSModsManager> UgcPagedContentListCallbackBind;

template UniquePtr<UgcPagedContentListCallback> UniquePtr<UgcPagedContentListCallbackBind>::StaticCast<UgcPagedContentListCallback, UgcPagedContentListCallbackBind>(
    UniquePtr<UgcPagedContentListCallbackBind>&& ptr,
    void (*newDeleter)(UgcPagedContentListCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BSModsManager

// @f4 0x142588880  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSModsManager {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_UgcPagedContentListResult(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BSModsManager(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSModsManager(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_UgcPagedContentListResult as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSModsManager(void* ptr, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BSModsManager(this, ptr, bnet_impl_Memory_Deleter_UniquePtr_UgcPagedContentListResult, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSModsManager

// @f4 0x1425888d0  VC/xmemory0:22
namespace ns_std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager {
// std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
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

Item* std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager

// @f4 0x142588940  VC/xmemory0:22
namespace ns_std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_2 {
// std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_2: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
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

Item* std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_2(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_2

// @f4 0x1425889b0  VC/xmemory0:22
namespace ns_std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_3 {
// std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_3: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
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

Item* std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_3(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_3

// @f4 0x142588a20  VC/xmemory0:22
namespace ns_std_Allocate_Bind_BSModsManager {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// The engine's replacement for the global allocation function.
inline void* AllocateMemory(size_t size)
{
    return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
}

// A 0x38-byte element.
struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// The standard library's allocation step for `count` elements: null for none, and a bad-allocation error when the
// byte count would overflow or the heap has no room.
Element* std_Allocate_Bind_BSModsManager(size_t _Count)
{
    void* block = 0;
    if (_Count <= 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Element) < _Count
               || (block = AllocateMemory(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(block);
}
}   // namespace ns_std_Allocate_Bind_BSModsManager

// @f4 0x142588a90  VC/xmemory0:22
namespace ns_std_Allocate_BSModsManager_3 {
// std_Allocate_BSModsManager_3: allocates room for a_count 64-byte items from the engine heap; throws bad_alloc when the size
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
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_BSModsManager_3(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_BSModsManager_3

// @f4 0x142588b00  VC/xmemory0:22
namespace ns_std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_4 {
// std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_4: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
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

Item* std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_4(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Func_impl_Callable_obj_Bind_BSModsManager_4

// @f4 0x142588b90  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_BSStringT_char_DynamicMemoryManagementPol {
typedef void* (*Handler)(void* context, uint32_t id, void* object, void* argument, void* extraB, void* extraA);

struct Callback
{
    Handler handler;  // 0x00
    void* extraA;               // 0x08
    void* extraB;               // 0x10
    char pad18[0x18];
    void* context;              // 0x30
};

// Invokes the stored handler with its context, the dereferenced id and object, and the stored extras.
void* std_Callable_obj_ApplyX_BSStringT_char_DynamicMemoryManagementPol(Callback* callback, const uint32_t* _V0, void** _V1, void* _V2)
{
    return callback->handler(callback->context, *_V0, *_V1, _V2, callback->extraB, callback->extraA);
}
}   // namespace ns_std_Callable_obj_ApplyX_BSStringT_char_DynamicMemoryManagementPol

// @f4 0x142588bc0  VC/xrefwrap:431
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Callable_obj_ApplyX_BSModsManager_BSTArray_BSUserContent(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}

// @f4 0x142588bf0  VC/xrefwrap:431
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void std_Callable_obj_ApplyX_Bind_BSModsManager_BSUserContent(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}

// @f4 0x142588c20  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_BSModsManager_char {
struct Object {
    void (*unknown000)(void* target, uint32_t value, void* source, void* context, uint64_t extra);
    uint64_t unknown008;
    uint8_t unknown010[0x18];
    void* unknown028;
};

void std_Callable_obj_ApplyX_BSModsManager_char(Object* object, const uint32_t& _V0, void* const& _V1, void* const& _V2)
{
    object->unknown000(object->unknown028, _V0, _V1, _V2, object->unknown008);
}
}   // namespace ns_std_Callable_obj_ApplyX_BSModsManager_char

// @f4 0x142588c50  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_char_BSStringT_DynamicMemoryManagementPol {
// Call thunk of a bound free function: forwards three call arguments together with the three bound values.

typedef void (*BoundFunction)(void* a_target, uint32_t a_code, void* a_first, void* a_second, void* a_extra1,
                              void* a_extra2);

struct BoundCall
{
	void std_Callable_obj_ApplyX_char_BSStringT_DynamicMemoryManagementPol(uint32_t& a_code, void*& a_first, void*& a_second);

	BoundFunction function;  // 00
	void* extra2;            // 08
	void* extra1;            // 10
	uint64_t unk18;          // 18
	uint64_t unk20;          // 20
	uint64_t unk28;          // 28
	void* target;            // 30
};

void BoundCall::std_Callable_obj_ApplyX_char_BSStringT_DynamicMemoryManagementPol(uint32_t& _V0, void*& _V1, void*& _V2)
{
	function(target, _V0, _V1, _V2, extra1, extra2);
}
}   // namespace ns_std_Callable_obj_ApplyX_char_BSStringT_DynamicMemoryManagementPol

// @f4 0x142588ca0  VC/xmemory0:79
namespace ns_std_Destroy_range_bnet_FixedString_10_BSModsManager {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Element {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" void std_Destroy_range_bnet_FixedString_10_BSModsManager(Element* _First, Element* _Last)
{
    if (_First == _Last) {
        return;
    }

    Element* it = _First;
    do {
        if (it != nullptr && it->ptr != nullptr) {
            reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(it);
            reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(it->ptr);
            it->ptr = nullptr;
            it->unk08 = 0;
            it->unk10 = 0;
        }
        ++it;
    } while (it != _Last);
}
}   // namespace ns_std_Destroy_range_bnet_FixedString_10_BSModsManager

// @f4 0x142588d10  VC/xmemory0:87
namespace ns_std_Destroy_range_bnet_FixedString_10_1_char_Nonscalar_ptr_iterator_tag {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Element {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" void std_Destroy_range_bnet_FixedString_10_1_char_Nonscalar_ptr_iterator_tag(Element* _First, Element* _Last)
{
    if (_First == _Last) {
        return;
    }

    Element* it = _First;
    do {
        if (it != nullptr && it->ptr != nullptr) {
            reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(it);
            reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(it->ptr);
            it->ptr = nullptr;
            it->unk08 = 0;
            it->unk10 = 0;
        }
        ++it;
    } while (it != _Last);
}
}   // namespace ns_std_Destroy_range_bnet_FixedString_10_1_char_Nonscalar_ptr_iterator_tag

// @f4 0x142588d80  VC/xmemory0:79
namespace ns_std_Destroy_range_bnet_FixedString_32_BSModsManager {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

// Free function of the library's allocator.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// std::vector-style array whose storage comes from the library allocator.
struct LibraryAllocVector : std::_Container_base0 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    ~LibraryAllocVector()
    {
        if (first) {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

// Element of the destroyed range: a vector followed by plain data.
struct LibraryAllocVectorRecord {
    LibraryAllocVector values;
    uint8_t data[0x28];
};

// src: reasoned name; std::_Destroy_range over records, destroying each record's vector.
void DestroyLibraryAllocVectorRecords(LibraryAllocVectorRecord* _First, LibraryAllocVectorRecord* _Last)
{
    for (; _First != _Last; ++_First) {
        if (_First) {
            _First->~LibraryAllocVectorRecord();
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_FixedString_32_BSModsManager

// @f4 0x142588df0  VC/xmemory0:87
namespace ns_std_Destroy_range_bnet_FixedString_32_1_char_Nonscalar_ptr_iterator_tag {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

// Free function of the library's allocator.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// std::vector-style array whose storage comes from the library allocator.
struct LibraryAllocVector : std::_Container_base0 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    ~LibraryAllocVector()
    {
        if (first) {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

// Element of the destroyed range: a vector followed by plain data.
struct LibraryAllocVectorRecord {
    LibraryAllocVector values;
    uint8_t data[0x28];
};

// src: reasoned name; std::_Destroy_range over records, destroying each record's vector.
void DestroyLibraryAllocVectorRecords(LibraryAllocVectorRecord* _First, LibraryAllocVectorRecord* _Last)
{
    for (; _First != _Last; ++_First) {
        if (_First) {
            _First->~LibraryAllocVectorRecord();
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_FixedString_32_1_char_Nonscalar_ptr_iterator_tag

// @f4 0x142588e60  VC/xmemory0:79
namespace ns_std_Destroy_range_bnet_FixedString_64_BSModsManager {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x48];
};

extern "C" void std_Destroy_range_bnet_FixedString_64_BSModsManager(Cls* _First, Cls* _Last)
{
    if (_First == _Last) {
        return;
    }
    do {
        if (_First != nullptr && _First->unk00 != nullptr) {
            reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(_First);
            reinterpret_cast<void(__fastcall*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(_First->unk00);
            _First->unk00 = nullptr;
            _First->unk08 = nullptr;
            _First->unk10 = nullptr;
        }
        _First = reinterpret_cast<Cls*>(reinterpret_cast<uint8_t*>(_First) + 0x60);
    } while (_First != _Last);
}
}   // namespace ns_std_Destroy_range_bnet_FixedString_64_BSModsManager

// @f4 0x142588ed0  VC/xmemory0:87
namespace ns_std_Destroy_range_bnet_FixedString_64_1_char_Nonscalar_ptr_iterator_tag {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x48];
};

extern "C" void std_Destroy_range_bnet_FixedString_64_1_char_Nonscalar_ptr_iterator_tag(Cls* _First, Cls* _Last)
{
    if (_First == _Last) {
        return;
    }
    do {
        if (_First != nullptr && _First->unk00 != nullptr) {
            reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(_First);
            reinterpret_cast<void(__fastcall*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(_First->unk00);
            _First->unk00 = nullptr;
            _First->unk08 = nullptr;
            _First->unk10 = nullptr;
        }
        _First = reinterpret_cast<Cls*>(reinterpret_cast<uint8_t*>(_First) + 0x60);
    } while (_First != _Last);
}
}   // namespace ns_std_Destroy_range_bnet_FixedString_64_1_char_Nonscalar_ptr_iterator_tag

// @f4 0x142588f40  VC/xmemory0:79
namespace ns_std_Destroy_range_bnet_FixedString_128_BSModsManager {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange(Elem* _First, Elem* _Last)
{
    for (; _First != _Last; ++_First) {
        if (_First) {
            _First->Destroy();
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_FixedString_128_BSModsManager

// @f4 0x142588fb0  VC/xmemory0:87
namespace ns_std_Destroy_range_bnet_FixedString_128_1_char_Nonscalar_ptr_iterator_tag {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange(Elem* _First, Elem* _Last)
{
    for (; _First != _Last; ++_First) {
        if (_First) {
            _First->Destroy();
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_FixedString_128_1_char_Nonscalar_ptr_iterator_tag

// @f4 0x1425890c0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_BSStringT_DynamicMemoryManagementPol_BSModsManager {
// Stand-ins for the game's globals and helpers.
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* target, void* guard);
extern void* MemoryManager_Allocate(void* allocator, uint64_t size, int flags, int extra);
extern "C" __declspec(dllimport) __declspec(noreturn) void imp_Xbad_alloc_std_YAXXZ(void);
extern void* std_Func_impl_vftable_Callable_obj_Bind_1_4;

// A heap-allocated callable wrapper: vtable pointer followed by the stored callable.
struct FuncImpl {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t f38;
};

// The callable object whose selected fields are copied into the wrapper.
struct Callable {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t f30;
};

struct CallbackOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* callback;
};

void std_Func_class_Do_alloc_BSStringT_DynamicMemoryManagementPol_BSModsManager(CallbackOwner* owner, Callable* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!impl)
        imp_Xbad_alloc_std_YAXXZ();

    impl->vtable = &std_Func_impl_vftable_Callable_obj_Bind_1_4;
    impl->f08 = _Val->f00;
    impl->f10 = _Val->f08;
    impl->f18 = _Val->f10;
    impl->f38 = _Val->f30;

    owner->callback = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_BSStringT_DynamicMemoryManagementPol_BSModsManager

// @f4 0x142589150  VC/functional:516
namespace ns_std_Func_class_Do_alloc_BSPlatform_BNetResult_uint64_BSTArray {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1_3[];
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

void std_Func_class_Do_alloc_BSPlatform_BNetResult_uint64_BSTArray(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1_3;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Do_alloc_BSPlatform_BNetResult_uint64_BSTArray

// @f4 0x1425891e0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_BSPlatform_BNetResult_uint64_BSUserContent {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1_2[];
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

void std_Func_class_Do_alloc_BSPlatform_BNetResult_uint64_BSUserContent(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1_2;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Do_alloc_BSPlatform_BNetResult_uint64_BSUserContent

// @f4 0x142589270  VC/functional:516
namespace ns_std_Func_class_Do_alloc_Pmf_wrap_BSModsManager {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char std_Func_impl_vftable_Pmf_wrap_BSModsManager[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// MemoryManager::Allocate / MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(__int64, int, int, bool);
void MemoryManager_UpdateInitState(__int64, __int64);

// The bound member call arguments.  // src: PDB 1.10.155
struct BoundModCall
{
    __int64 pmfOffset;
    __int64 thisAdjust;
    __int64 pad10;
    __int64 pad18;
    __int64 callback;
    __int64 pad28;
};

// The heap copy of the bound call, behind the functor vftable.  // src: reasoned
struct ModFunctor
{
    void*   vftable;
    __int64 pmfOffset;
    __int64 thisAdjust;
    __int64 pad20;
    __int64 pad28;
    __int64 callback;
};

// The std::function object.  // src: reasoned
struct ModFunction
{
    char  storage[0x18];
    void* impl;
};

// Builds the callable object and stores it in the function object.
// std::_Func_class<...>::_Do_alloc  // src: PDB 1.10.155
void std_Func_class_Do_alloc_Pmf_wrap_BSModsManager(ModFunction* function, const BoundModCall* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((__int64)(void*)MemoryManager_Instance_cbuffer, (__int64)(void*)&MemoryManager_Instance_uiinitFence);

    ModFunctor* impl = (ModFunctor*)MemoryManager_Allocate((__int64)(void*)MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (!impl)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    impl->vftable = (void*)std_Func_impl_vftable_Pmf_wrap_BSModsManager;
    impl->pmfOffset = _Val->pmfOffset;
    impl->thisAdjust = _Val->thisAdjust;
    impl->callback = _Val->callback;
    function->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_Pmf_wrap_BSModsManager

// @f4 0x142589300  VC/functional:516
namespace ns_std_Func_class_Do_alloc_BSModsManager_3 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const void* const std_Func_impl_vftable_BSModsManager_3;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initFlag);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

class BSModsManager;

// std::bind(&BSModsManager::callback, manager, _1, _2, _3, result) as laid out in memory.
struct ModsManagerResultBind {
    void* memberFunction;
    BSModsManager* manager;
    void* placeholders[3];
    void* result;
    void* tail;
};

// The heap-allocated holder std::function keeps for that bind expression.
struct ModsManagerResultBindImpl {
    const void* vtable;
    ModsManagerResultBind bind;
};

struct ModsManagerResultFunction {
    char storage[0x18];
    ModsManagerResultBindImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)> holding a
// std::bind of a BSModsManager member): stores a heap copy of the bind expression in the function object.
void std_Func_class_Do_alloc_BSModsManager_3(ModsManagerResultFunction* function, const ModsManagerResultBind* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ModsManagerResultBindImpl* impl =
        static_cast<ModsManagerResultBindImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ModsManagerResultBindImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_BSModsManager_3;
    impl->bind.memberFunction = _Val->memberFunction;
    impl->bind.manager = _Val->manager;
    impl->bind.result = _Val->result;
    function->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_BSModsManager_3

// @f4 0x142589390  VC/functional:516
namespace ns_std_Func_class_Do_alloc_BSModsManager_BSStringT_DynamicMemoryManagementPol {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1[];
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

void std_Func_class_Do_alloc_BSModsManager_BSStringT_DynamicMemoryManagementPol(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Do_alloc_BSModsManager_BSStringT_DynamicMemoryManagementPol

// @f4 0x142589680  VC/xmemory0:361
namespace ns_std_Alloc_destroy_Fn_FixedString_10 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" void std_Alloc_destroy_Fn_FixedString_10(void* a, void* _Al, Cls* _Ptr)
{
    if (_Ptr == nullptr) {
        return;
    }
    if (_Ptr->ptr00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(_Ptr);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(_Ptr->ptr00);
        _Ptr->ptr00 = nullptr;
        _Ptr->ptr08 = nullptr;
        _Ptr->ptr10 = nullptr;
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_FixedString_10

// @f4 0x1425896c0  VC/xmemory0:361
namespace ns_std_Alloc_destroy_Fn_FixedString_32 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" void std_Alloc_destroy_Fn_FixedString_32(void* a, void* _Al, Cls* _Ptr)
{
    if (_Ptr == nullptr) {
        return;
    }
    if (_Ptr->ptr00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(_Ptr);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(_Ptr->ptr00);
        _Ptr->ptr00 = nullptr;
        _Ptr->ptr08 = nullptr;
        _Ptr->ptr10 = nullptr;
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_FixedString_32

// @f4 0x142589710  VC/xmemory0:361
namespace ns_std_Alloc_destroy_Fn_FixedString_64 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" void std_Alloc_destroy_Fn_FixedString_64(void* a, void* _Al, Cls* _Ptr)
{
    if (_Ptr == nullptr) {
        return;
    }
    if (_Ptr->ptr00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(_Ptr);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(_Ptr->ptr00);
        _Ptr->ptr00 = nullptr;
        _Ptr->ptr08 = nullptr;
        _Ptr->ptr10 = nullptr;
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_FixedString_64

// @f4 0x142589750  VC/xmemory0:350
namespace ns_std_Alloc_construct_Fn_FixedString_64 {
// src: PC_PDB_2019 0x142589750

namespace bnet {
namespace _impl {

// The game's stateless allocator.
template <class T>
class StdAllocator
{
public:
    typedef T value_type;

    // Constructing through the allocator is a placement new of the value.
    template <class U, class V>
    static void construct(U *apPtr, V &&arValue)
    {
        ::new (apPtr) U(std::forward<V>(arValue));
    }
};

namespace _detail {

// The storage-and-algorithm part of the fixed-capacity string (96 bytes).
template <class T, int N, int A, int B, class TAlloc>
class FixedString
{
public:
    FixedString(FixedString &&arOther);

private:
    unsigned char mBytes[96];
};

} // namespace _detail

template <int N, int A, int B, class TAlloc>
class FixedString : public _detail::FixedString<char, N, A, B, TAlloc>
{
public:
    FixedString(FixedString &&arOther)
        : _detail::FixedString<char, N, A, B, TAlloc>(
              static_cast<_detail::FixedString<char, N, A, B, TAlloc> &&>(arOther))
    {
    }
};

} // namespace _impl
} // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > FixedString64;
typedef bnet::_impl::StdAllocator<FixedString64> FixedString64Alloc;

// Constructs one value in place with the allocator's own construct.
template <class TAlloc, class T>
static void ConstructOne(int aiFormal, TAlloc &_Al, T *_Ptr, T &&_V0)
{
    std::_Alloc_construct::_Fn(aiFormal, _Al, _Ptr, std::forward<T>(_V0));
}

template void ConstructOne<FixedString64Alloc, FixedString64>(
    int, FixedString64Alloc &, FixedString64 *, FixedString64 &&);
}   // namespace ns_std_Alloc_construct_Fn_FixedString_64

// @f4 0x142589780  VC/xmemory0:361
namespace ns_std_Alloc_destroy_Fn_FixedString_128 {
namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

struct BufferRange : std::_Container_base0
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* allocationEnd;

    void Release()
    {
        if (begin)
        {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            allocationEnd = 0;
        }
    }
};

struct CallbackContext;
struct Event;

void std_Alloc_destroy_Fn_FixedString_128(CallbackContext* context, const Event* _Al, BufferRange* _Ptr)
{
    if (_Ptr)
        _Ptr->Release();
}
}   // namespace ns_std_Alloc_destroy_Fn_FixedString_128

// @f4 0x142589810  VC/vector:1294
namespace ns_std_vector_Insert_Platform {
// src: reasoned - VC11 std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>>::_Insert(where, first, last, forward_iterator_tag)
enum Platform { };                        // src: reasoned (bnet::Platform, 4-byte enum)
struct PlatformAlloc { };                 // src: reasoned (stateless StdAllocator)
struct ScalarPtrTag { };                  // src: reasoned
inline ScalarPtrTag PtrCat(Platform*&, Platform*&) { ScalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
struct PlatformIter { Platform* ptr; };   // src: reasoned (vector iterator)
namespace std { struct _Container_base0 { __declspec(dllimport) void _Orphan_all(); }; __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }
struct PlatformVector : std::_Container_base0 { Platform* first; Platform* last; Platform* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
Platform* std_Uninit_move_Platform(Platform* first, Platform* last, Platform* dest, PlatformAlloc& al, Platform* valType, ScalarPtrTag tag);
Platform* std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag(Platform* first, Platform* last, Platform* dest, PlatformAlloc& al, ScalarPtrTag tag);
void std_Rotate_bnet_Platform_int64_bnet_Platform(Platform* first, Platform* mid, Platform* last, long long* dist, Platform* valType);
inline void Rotate(Platform* first, Platform* mid, Platform* last) { if (first != mid && mid != last) std_Rotate_bnet_Platform_int64_bnet_Platform(first, mid, last, 0, 0); }  // src: reasoned (inlined std::rotate)

void std_vector_Insert_Platform(PlatformVector* self, PlatformIter _Where, Platform* first, Platform* last)
{
  size_t count = last - first;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x3fffffffffffffffull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t need = (size_t)(self->last - self->first) + count;
    size_t capacity = self->end - self->first;
    capacity = 0x3fffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < need)
      capacity = need;
    Platform* newvec = (Platform*)bnet_impl_Memory_s_allocator(capacity * sizeof(Platform));
    Platform* ptr = newvec;
    try
    {
      PlatformAlloc al;
      ptr = std_Uninit_move_Platform(self->first, _Where.ptr, newvec, al, 0, ScalarPtrTag());
      ptr = std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag(first, last, ptr, al, ScalarPtrTag());
      std_Uninit_move_Platform(_Where.ptr, self->last, ptr, al, 0, ScalarPtrTag());
    }
    catch (...)
    {
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    self->_Orphan_all();
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    PlatformAlloc al;
    std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag(first, last, self->last, al, ScalarPtrTag());
    Rotate(_Where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_Platform

// @f4 0x142589bd0  VC/xutility:2485
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Move_bnet_Platform_bnet_Platform_BSModsManager(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}

// @f4 0x142589c10  VC/xutility:2474
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Move_bnet_Platform_bnet_Platform_Scalar_ptr_iterator_tag(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}

// @f4 0x142589cb0  VC/functional:516
namespace ns_std_Func_class_Reset_BSStringT_DynamicMemoryManagementPol_BSModsManager {
// Global engine allocator state: guard word and the allocator instance.
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

// The vtable of the bound _Func_impl for a BSModsManager callback. src: RTTI in the executable.
extern void* std_Func_impl_vftable_Callable_obj_Bind_1_4;

// CRT allocator failure path. src: import table.
namespace std {
__declspec(dllimport) void _Xbad_alloc();
}

// Engine memory manager helpers. src: modding community.
extern "C" void MemoryManager_UpdateInitState(void* manager, void* guard);
extern "C" void* MemoryManager_Allocate(void* manager, uint32_t size, uint32_t alignment, uint32_t flags);

// A bound callable whose four used slots are copied into a new function object.
struct BoundCallable {
    void* slot00;   // +0x00
    void* slot08;   // +0x08
    void* slot10;   // +0x10
    void* slot18;   // +0x18
    void* slot20;   // +0x20
    void* slot28;   // +0x28
    void* slot30;   // +0x30
    void* slot38;   // +0x38
};

// A std::function-style closure: vtable then the stored callable.
struct ModsCallback {
    void* vtable;   // +0x00
    void* slot08;   // +0x08
    void* slot10;   // +0x10
    void* slot18;   // +0x18
    void* slot20;   // +0x20
    void* slot28;   // +0x28
    void* slot30;   // +0x30
    void* slot38;   // +0x38
    void* slot40;   // +0x40
};

struct ModsManager {
    void* field00;   // +0x00
    void* field08;   // +0x08
    void* field10;   // +0x10
    ModsCallback* callback;  // +0x18
};

// Installs a BSModsManager result callback built from the supplied bound callable.
// src: RTTI vtable of the stored _Func_impl (BSModsManager, BNetResult, BSTArray).
void std_Func_class_Reset_BSStringT_DynamicMemoryManagementPol_BSModsManager(ModsManager* self, const BoundCallable* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ModsCallback* closure = (ModsCallback*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!closure) {
        std::_Xbad_alloc();
        __assume(0);
    }

    closure->vtable = &std_Func_impl_vftable_Callable_obj_Bind_1_4;
    closure->slot08 = _Val->slot00;
    closure->slot10 = _Val->slot08;
    closure->slot18 = _Val->slot10;
    closure->slot38 = _Val->slot30;
    self->callback = closure;
}
}   // namespace ns_std_Func_class_Reset_BSStringT_DynamicMemoryManagementPol_BSModsManager

// @f4 0x142589d40  VC/functional:516
namespace ns_std_Func_class_Reset_BSPlatform_BNetResult_uint64_BSTArray {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1_3[];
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

void std_Func_class_Reset_BSPlatform_BNetResult_uint64_BSTArray(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1_3;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Reset_BSPlatform_BNetResult_uint64_BSTArray

// @f4 0x142589dd0  VC/functional:516
namespace ns_std_Func_class_Reset_BSPlatform_BNetResult_uint64_BSUserContent {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1_2[];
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

void std_Func_class_Reset_BSPlatform_BNetResult_uint64_BSUserContent(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1_2;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Reset_BSPlatform_BNetResult_uint64_BSUserContent

// @f4 0x142589e60  VC/functional:516
namespace ns_std_Func_class_Reset_Bind_BSModsManager {
// std_Func_class_Reset_Bind_BSModsManager: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int MemoryManager_Instance_uiinitFence;
extern int MemoryManager_Instance_cbuffer;
extern void* std_Func_impl_vftable_Pmf_wrap_BSModsManager;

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

void std_Func_class_Reset_Bind_BSModsManager(FunctionObject* target, BoundCall* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallImpl* impl = (CallImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_Pmf_wrap_BSModsManager;
    impl->function = _Val->function;
    impl->object = _Val->object;
    impl->argument = _Val->argument;
    target->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_Bind_BSModsManager

// @f4 0x142589ef0  VC/functional:516
namespace ns_std_Func_class_Reset_BSModsManager_3 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const void* const std_Func_impl_vftable_BSModsManager_3;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initFlag);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

class BSModsManager;

// std::bind(&BSModsManager::callback, manager, _1, _2, _3, result) as laid out in memory.
struct ModsManagerResultBind {
    void* memberFunction;
    BSModsManager* manager;
    void* placeholders[3];
    void* result;
    void* tail;
};

// The heap-allocated holder std::function keeps for that bind expression.
struct ModsManagerResultBindImpl {
    const void* vtable;
    ModsManagerResultBind bind;
};

struct ModsManagerResultFunction {
    char storage[0x18];
    ModsManagerResultBindImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)> holding a
// std::bind of a BSModsManager member): stores a heap copy of the bind expression in the function object.
void std_Func_class_Reset_BSModsManager_3(ModsManagerResultFunction* function, const ModsManagerResultBind* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ModsManagerResultBindImpl* impl =
        static_cast<ModsManagerResultBindImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ModsManagerResultBindImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_BSModsManager_3;
    impl->bind.memberFunction = _Val->memberFunction;
    impl->bind.manager = _Val->manager;
    impl->bind.result = _Val->result;
    function->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_BSModsManager_3

// @f4 0x142589f80  VC/functional:516
namespace ns_std_Func_class_Reset_BSModsManager_BSStringT_DynamicMemoryManagementPol {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1[];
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

void std_Func_class_Reset_BSModsManager_BSStringT_DynamicMemoryManagementPol(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Reset_BSModsManager_BSStringT_DynamicMemoryManagementPol

// @f4 0x14258a010  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_BSStringT_DynamicMemoryManagementPol_BSModsManager {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1_4[];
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

void std_Func_class_Reset_alloc_BSStringT_DynamicMemoryManagementPol_BSModsManager(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1_4;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Reset_alloc_BSStringT_DynamicMemoryManagementPol_BSModsManager

// @f4 0x14258a0a0  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_BSPlatform_BNetResult_uint64_BSTArray {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1_3[];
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

void std_Func_class_Reset_alloc_BSPlatform_BNetResult_uint64_BSTArray(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1_3;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Reset_alloc_BSPlatform_BNetResult_uint64_BSTArray

// @f4 0x14258a130  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_BSPlatform_BNetResult_uint64_BSUserContent {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1_2[];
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

void std_Func_class_Reset_alloc_BSPlatform_BNetResult_uint64_BSUserContent(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1_2;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Reset_alloc_BSPlatform_BNetResult_uint64_BSUserContent

// @f4 0x14258a1c0  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_Bind_BSModsManager {
// std_Func_class_Reset_alloc_Bind_BSModsManager: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int MemoryManager_Instance_uiinitFence;
extern int MemoryManager_Instance_cbuffer;
extern void* std_Func_impl_vftable_Pmf_wrap_BSModsManager;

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

void std_Func_class_Reset_alloc_Bind_BSModsManager(FunctionObject* target, BoundCall* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallImpl* impl = (CallImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_Pmf_wrap_BSModsManager;
    impl->function = _Val->function;
    impl->object = _Val->object;
    impl->argument = _Val->argument;
    target->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_Bind_BSModsManager

// @f4 0x14258a250  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_BSModsManager_3 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const void* const std_Func_impl_vftable_BSModsManager_3;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initFlag);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

class BSModsManager;

// std::bind(&BSModsManager::callback, manager, _1, _2, _3, result) as laid out in memory.
struct ModsManagerResultBind {
    void* memberFunction;
    BSModsManager* manager;
    void* placeholders[3];
    void* result;
    void* tail;
};

// The heap-allocated holder std::function keeps for that bind expression.
struct ModsManagerResultBindImpl {
    const void* vtable;
    ModsManagerResultBind bind;
};

struct ModsManagerResultFunction {
    char storage[0x18];
    ModsManagerResultBindImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)> holding a
// std::bind of a BSModsManager member): stores a heap copy of the bind expression in the function object.
void std_Func_class_Reset_alloc_BSModsManager_3(ModsManagerResultFunction* function, const ModsManagerResultBind* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ModsManagerResultBindImpl* impl =
        static_cast<ModsManagerResultBindImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ModsManagerResultBindImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_BSModsManager_3;
    impl->bind.memberFunction = _Val->memberFunction;
    impl->bind.manager = _Val->manager;
    impl->bind.result = _Val->result;
    function->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_BSModsManager_3

// @f4 0x14258a2e0  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_BSModsManager_BSStringT_DynamicMemoryManagementPol {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* std_Func_impl_vftable_Callable_obj_Bind_1[];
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

void std_Func_class_Reset_alloc_BSModsManager_BSStringT_DynamicMemoryManagementPol(Host* self, Src* _Val) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* n = (Node*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = std_Func_impl_vftable_Callable_obj_Bind_1;
    n->unk08 = _Val->unk00;
    n->unk10 = _Val->unk08;
    n->unk18 = _Val->unk10;
    n->unk38 = _Val->unk30;
    self->node = n;
}
}   // namespace ns_std_Func_class_Reset_alloc_BSModsManager_BSStringT_DynamicMemoryManagementPol

// @f4 0x14258a370  VC/xutility:3427
namespace ns_std_Rotate_char {
void std_Rotate_char_int64_char(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_char(void* _First, void* _Mid, void* _Last)
{
	std_Rotate_char_int64_char(_First, _Mid, _Last, 0, 0);
}
}   // namespace ns_std_Rotate_char

// @f4 0x14258a490  VC/xutility:3427
void std_Rotate_bnet_Platform_int64_bnet_Platform(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_Platform(void* apA, void* apB, void* apC)
{
	std_Rotate_bnet_Platform_int64_bnet_Platform(apA, apB, apC, 0, 0);
}

// @f4 0x14258a4b0  VC/xutility:3395
namespace ns_std_Rotate_bnet_Platform_int64_bnet_Platform {
namespace bnet { enum Platform { PLATFORM_NONE = 0 }; }

// src: PC_PDB_2019 0x14258a4b0
template void std::_Rotate<bnet::Platform*, __int64, bnet::Platform>(bnet::Platform*, bnet::Platform*, bnet::Platform*, __int64*, bnet::Platform*);
}   // namespace ns_std_Rotate_bnet_Platform_int64_bnet_Platform

// @f4 0x14258a570  VC/vector:1549
namespace ns_std_vector_Ucopy_Platform {
// The result block the callee fills in; this caller does not read it.
struct Result8a570
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tag8a570
{
};

int std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag(void* a_first, void* a_second, void* a_third, Result8a570* a_result, Tag8a570 a_tag);

// Drops its first argument and calls std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag with the other three, a local result block and a tag.
int std_vector_Ucopy_Platform(void* a_context, void* _First, void* _Last, void* _Ptr)
{
	Result8a570 _Alval;
	return std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag(_First, _Last, _Ptr, &_Alval, Tag8a570());
}
}   // namespace ns_std_vector_Ucopy_Platform

// @f4 0x14258a5a0  VC/vector:1549
namespace ns_std_vector_Ucopy_char_move_iterator {
// A byte iterator passed by value (one pointer).
struct ByteIterator
{
	const char* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ByteAllocator
{
	ByteAllocator() {}
	ByteAllocator(const ByteAllocator&) {}
};

char* std_Uninit_copy_move_iterator_char(ByteIterator a_first, ByteIterator a_last, char* a_dest, ByteAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ByteIterator&, char*&)
{
	NonscalarTag tag;
	return tag;
}

inline char* UninitializedCopy(ByteIterator a_first, ByteIterator a_last, char* a_dest, ByteAllocator& a_allocator)
{
	return std_Uninit_copy_move_iterator_char(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A byte vector with a stateless allocator.
struct ByteVector
{
	ByteAllocator GetAllocator() const { return ByteAllocator(); }

	char* std_vector_Ucopy_char_move_iterator(ByteIterator a_first, ByteIterator a_last, char* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
char* ByteVector::std_vector_Ucopy_char_move_iterator(ByteIterator _First, ByteIterator _Last, char* a_dest)
{
	ByteAllocator allocator(GetAllocator());
	return UninitializedCopy(_First, _Last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_char_move_iterator

// @f4 0x14258a5e0  VC/vector:1557
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Umove_char_BSModsManager {
struct WrappedAllocator {};

void* std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_BSModsManager(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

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
    return std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_BSModsManager(_First, _Last, _Ptr, &_Alval, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Umove_char_BSModsManager

// @f4 0x14258a610  VC/vector:1557
namespace ns_std_vector_Umove_FixedString_64 {
struct Tag
{
};
void std_Uninit_move_FixedString_64(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_FixedString_64(void* apThis, void* _First, void* _Last, void* _Ptr)
{
	Tag _Alval;
	std_Uninit_move_FixedString_64(_First, _Last, _Ptr, &_Alval, 0, _Alval);
}
}   // namespace ns_std_vector_Umove_FixedString_64

// @f4 0x14258a650  VC/vector:1557
namespace ns_std_vector_Umove_Platform {
struct WrappedAllocator {};

void* std_Uninit_move_Platform(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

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
    return std_Uninit_move_Platform(_First, _Last, _Ptr, &_Alval, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_vector_Umove_Platform

// @f4 0x14258a6a0  VC/xmemory:371
namespace ns_std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag {
namespace bnet {
enum Platform { PLATFORM_NONE = 0 };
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
    template<class U, class V> void construct(U* p, const V& v) { ::new(p) U(v); }
    template<class U> void destroy(U* p) { p->~U(); }
};
}
}
// src: PC_PDB_2019 0x14258a6a0
template bnet::Platform* std::_Uninit_copy<bnet::Platform*, bnet::Platform*, bnet::_impl::StdAllocator<bnet::Platform> >(bnet::Platform*, bnet::Platform*, bnet::Platform*, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::Platform> >&, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag

// @f4 0x14258a6e0  VC/xmemory:392
namespace ns_std_Uninit_copy_Platform_Scalar_ptr_iterator_tag {
struct Tag
{
};
void std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_Platform_Scalar_ptr_iterator_tag(void* _First, void* _Last, void* _Dest, void* _Al)
{
	std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag(_First, _Last, _Dest, _Al, Tag());
}
}   // namespace ns_std_Uninit_copy_Platform_Scalar_ptr_iterator_tag

// @f4 0x14258a700  VC/xmemory:371
namespace ns_std_Uninit_copy_move_iterator_char {
struct MoveIt
{
    char* cur;
    char& operator*() const { return *cur; }
    MoveIt& operator++() { ++cur; return *this; }
    bool operator!=(const MoveIt& o) const { return cur != o.cur; }
};

char* std_Uninit_copy_move_iterator_char(MoveIt _First, MoveIt _Last, char* _Dest, Alloc& _Al)
{
    char* start = _Dest;
    try
    {
        for (; _First != _Last; ++_Dest, ++_First)
        {
            if (_Dest)
                *_Dest = *_First;
        }
    }
    catch (...)
    {
        for (; start != _Dest; ++start)
            ;
        throw;
    }
    return _Dest;
}
}   // namespace ns_std_Uninit_copy_move_iterator_char

// @f4 0x14258a740  VC/xmemory:623
namespace ns_std_Uninit_def_fill_n_char_Nonscalar_ptr_iterator_tag {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { public: typedef T value_type; };
} }

namespace std {
struct _Nonscalar_ptr_iterator_tag {};
template <class A> struct _Wrap_alloc : public A {};

// src: PC_PDB_2019 0x14258a740
template <class _FwdIt, class _Diff, class _Alloc, class _Ty>
void _Uninit_def_fill_n(_FwdIt _First, _Diff _Count, _Wrap_alloc<_Alloc>& _Al, _Ty*, _Nonscalar_ptr_iterator_tag)
{
    _FwdIt _Next = _First;
    try {
        for (; 0 < _Count; --_Count, ++_First)
            ::new ((void*)&*_First) _Ty();
    } catch (...) {
        for (; _Next != _First; ++_Next)
            ;
        throw;
    }
}

template void _Uninit_def_fill_n<char*, unsigned __int64, bnet::_impl::StdAllocator<char>, char>(char*, unsigned __int64, _Wrap_alloc<bnet::_impl::StdAllocator<char> >&, char*, _Nonscalar_ptr_iterator_tag);
}
}   // namespace ns_std_Uninit_def_fill_n_char_Nonscalar_ptr_iterator_tag

// @f4 0x14258a770  VC/xmemory:649
namespace ns_std_Uninit_def_fill_n_char_Scalar_ptr_iterator_tag {
struct Tag
{
};
void std_Uninit_def_fill_n_char_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninit_def_fill_n_char_Scalar_ptr_iterator_tag(void* _First, void* _Count, void* _Al)
{
	std_Uninit_def_fill_n_char_Nonscalar_ptr_iterator_tag(_First, _Count, _Al, 0, Tag());
}
}   // namespace ns_std_Uninit_def_fill_n_char_Scalar_ptr_iterator_tag

// @f4 0x14258a7c0  VC/xmemory:448
namespace ns_std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_Scalar_ptr_iterator_tag_BSModsManager {
void* std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_BSModsManager(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* _First, void* _Last, void* _Dest, void* _Al)
{
    return std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_BSModsManager(_First, _Last, _Dest, _Al, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_Scalar_ptr_iterator_tag_BSModsManager

// @f4 0x14258a7e0  VC/xmemory:426
namespace ns_std_Uninit_move_FixedString_64 {
// Destroys one element through the allocator.
void std_Wrap_alloc_destroy_FixedString_64(void* allocator, void* element);

namespace bnet
{
	namespace _impl
	{
		template <class T> class StdAllocator
		{
		public:
			typedef T value_type;
			typedef T* pointer;
			typedef const T* const_pointer;
			typedef T& reference;
			typedef const T& const_reference;
			typedef size_t size_type;
			typedef ptrdiff_t difference_type;

			template <class U> struct rebind
			{
				typedef StdAllocator<U> other;
			};

			StdAllocator() {}
			template <class U> StdAllocator(const StdAllocator<U>&) {}

			T* allocate(size_t count);
			void deallocate(T* ptr, size_t count);
			template <class U> void destroy(U* ptr) { std_Wrap_alloc_destroy_FixedString_64(this, ptr); }
		};

		namespace _detail
		{
			template <class C, int N, int A, int B, class Alloc> class FixedString
			{
			public:
				FixedString(FixedString&& other);
				~FixedString();

				char m_storage[0x60];
			};
		}

		template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
		{
		public:
			FixedString(FixedString&& other) : _detail::FixedString<char, N, A, B, Alloc>(static_cast<_detail::FixedString<char, N, A, B, Alloc>&&>(other)) {}
		};
	}
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > BnetString64;

// src: Visual C++ 2012 <xmemory> (std::_Uninit_move), instantiated in BSModsManager.cpp
template BnetString64* std::_Uninit_move<BnetString64*, BnetString64*, bnet::_impl::StdAllocator<BnetString64>, BnetString64>(
	BnetString64* _First, BnetString64* _Last, BnetString64* _Dest, std::_Wrap_alloc<bnet::_impl::StdAllocator<BnetString64> >& _Al,
	BnetString64*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_move_FixedString_64

// @f4 0x14258a840  VC/xmemory:426
namespace ns_std_Uninit_move_Platform_Nonscalar_ptr_iterator_tag {
// src: PC_PDB_2019 0x14258a840

namespace bnet
{
    enum Platform
    {
        Platform_None = 0
    };

    namespace _impl
    {
        template <class T>
        class StdAllocator
        {
        public:
            typedef T value_type;

            // Placement-constructs one element at the destination.
            template <class U>
            void construct(U* dest, const U& value)
            {
                if (dest)
                    ::new (dest) U(value);
            }

            // Trivial elements need no destruction.
            template <class U>
            void destroy(U* dest)
            {
                (void)dest;
            }
        };
    }

    template <class Alloc>
    class WrapAlloc : public Alloc
    {
    public:
        template <class U>
        void construct(U* dest, const U& value)
        {
            Alloc::construct(dest, value);
        }

        template <class U>
        void destroy(U* dest)
        {
            Alloc::destroy(dest);
        }
    };
}

namespace std
{
    struct _Nonscalar_ptr_iterator_tag
    {
    };
}

bnet::Platform* std_Uninit_move_Platform(bnet::Platform* _First, bnet::Platform* _Last, bnet::Platform* _Dest,
                              bnet::WrapAlloc<bnet::_impl::StdAllocator<bnet::Platform> >& _Al,
                              bnet::Platform*, std::_Nonscalar_ptr_iterator_tag)
{
    bnet::Platform* next = _Dest;

    try
    {
        for (; _First != _Last; ++_Dest, ++_First)
            _Al.construct(_Dest, *_First);
    }
    catch (...)
    {
        for (; next != _Dest; ++next)
            _Al.destroy(next);
        throw;
    }

    return _Dest;
}
}   // namespace ns_std_Uninit_move_Platform_Nonscalar_ptr_iterator_tag

// @f4 0x14258a880  VC/xmemory:448
namespace ns_std_Uninit_move_Platform_Scalar_ptr_iterator_tag {
void* std_Uninit_move_Platform(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* _First, void* _Last, void* _Dest, void* _Al)
{
    return std_Uninit_move_Platform(_First, _Last, _Dest, _Al, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_Platform_Scalar_ptr_iterator_tag

// @f4 0x14258a8a0  VC/xmemory:414
namespace ns_std_Uninitialized_copy_bnet_Platform {
struct Tag
{
};
void std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_bnet_Platform(void* _First, void* _Last, void* _Dest, void* _Al)
{
	std_Uninit_copy_Platform_Nonscalar_ptr_iterator_tag(_First, _Last, _Dest, _Al, Tag());
}
}   // namespace ns_std_Uninitialized_copy_bnet_Platform

// @f4 0x14258a8c0  VC/xmemory:414
namespace ns_std_Uninitialized_copy_move_iterator_char {
struct Tag
{
};
void std_Uninit_copy_move_iterator_char(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_move_iterator_char(void* _First, void* _Last, void* _Dest, void* _Al)
{
	Tag kTag;
	std_Uninit_copy_move_iterator_char(_First, _Last, _Dest, _Al, kTag);
}
}   // namespace ns_std_Uninitialized_copy_move_iterator_char

// @f4 0x14258a8e0  VC/xmemory:668
namespace ns_std_Uninitialized_default_fill_n_char_bnet {
struct Tag
{
};
void std_Uninit_def_fill_n_char_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninitialized_default_fill_n_char_bnet(void* _First, void* _Count, void* _Al)
{
	std_Uninit_def_fill_n_char_Nonscalar_ptr_iterator_tag(_First, _Count, _Al, 0, Tag());
}
}   // namespace ns_std_Uninitialized_default_fill_n_char_bnet

// @f4 0x14258a900  VC/xmemory:471
namespace ns_std_Uninitialized_move_BSModsManager {
void* std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_BSModsManager(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* _First, void* _Last, void* _Dest, void* _Al)
{
    return std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_BSModsManager(_First, _Last, _Dest, _Al, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninitialized_move_BSModsManager

// @f4 0x14258a920  VC/xmemory:471
namespace ns_std_Uninitialized_move_FixedString_64 {
// std_Uninitialized_move_FixedString_64: passes its four arguments on to std_Uninit_move_FixedString_64 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_FixedString_64(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_FixedString_64(void* _First, void* _Last, void* _Dest, void* _Al)
{
    Tag tag;
    std_Uninit_move_FixedString_64(_First, _Last, _Dest, _Al, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_FixedString_64

// @f4 0x14258a940  VC/xmemory:471
void* std_Uninit_move_Platform(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_Platform(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}

// @f4 0x14258aa10  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:187
namespace ns_bnet_impl_FixedVector_assign_Platform {
// MSVC 2012 std::_Container_base0 as the bnet code links it (dllimport _Orphan_all, as in work/0x14258ab40).
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {

enum Platform {};

// Stand-ins for the iterator tags (the real <xutility> cannot be included next to the dllimport
// _Container_base0).
struct InputTag {};
struct ForwardTag : InputTag {};
struct BidiTag : ForwardTag {};
struct RandomTag : BidiTag {};

template <class It> struct IterTraits { typedef RandomTag iterator_category; };

template <class It>
inline typename IterTraits<It>::iterator_category IterCat(const It&)
{
    typename IterTraits<It>::iterator_category _Cat;
    return _Cat;
}

// Stand-in for std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > (24 bytes) with
// its VS2012 inline members; erase/_Insert named by address because the real std::vector cannot be used.
class PlatformVector : public std::_Container_base0
{
public:
    class const_iterator
    {
    public:
        const_iterator(Platform* p) : _Ptr(p) {}
        Platform* _Ptr;
    };
    class iterator : public const_iterator
    {
    public:
        iterator(Platform* p) : const_iterator(p) {}
    };

    iterator std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase(const_iterator _First, const_iterator _Last);     // erase
    void std_vector_Insert_Platform(const_iterator _Where, Platform* _First, Platform* _Last, ForwardTag);  // _Insert

    iterator begin() { return iterator(_Myfirst); }
    iterator end() { return iterator(_Mylast); }
    bool empty() const { return _Myfirst == _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void clear()
    {
        this->_Orphan_all();
        this->_Mylast = this->_Myfirst;
    }

    iterator insert(const_iterator _Where, Platform* _First, Platform* _Last)
    {
        size_t _Off = _Where._Ptr - this->_Myfirst;
        std_vector_Insert_Platform(_Where, _First, _Last, IterCat(_First));
        return iterator(begin()._Ptr + _Off);
    }

    void assign(Platform* _First, Platform* _Last)
    {
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase(begin(), end());
        insert(begin(), _First, _Last);
    }

    Platform* _Myfirst;     // 0x00
    Platform* _Mylast;      // 0x08
    Platform* _Myend;       // 0x10
};

namespace _impl {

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

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <class T, int N, int A, class Alloc>
class FixedVector : public PlatformVector
{
public:
    typedef PlatformVector Base;

    void clear()
    {
        if (!Base::empty())
            Base::clear();
        m_size = 0;
    }

    size_t capacity() const { return !Base::empty() ? Base::capacity() : N; }

    template <class It>
    void assign(It first, It last)
    {
        clear();
        size_t n = last - first;
        if (n > capacity())
        {
            Base::assign(first, last);
        }
        else
        {
            for (size_t i = 0; i < n; ++i, ++first)
                ::new ((void*)&reinterpret_cast<T*>(m_buffer)[i]) T(*first);
        }
        m_size = n;
    }

    size_t m_size;                      // 0x18
    unsigned char m_buffer[N * sizeof(T)];  // 0x20
};

}

// src: PC_PDB_2019 0x14258aa10
template void _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> >::assign<Platform*>(Platform* first, Platform* last);

}
}   // namespace ns_bnet_impl_FixedVector_assign_Platform

// @f4 0x14258aae0  VC/vector:1231
namespace ns_std_vector_assign_Platform {
uint64_t std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t std_vector_Insert_Platform(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t std_vector_assign_Platform(uint64_t self, uint64_t _First, uint64_t _Last)
{
    uint8_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase(self, reinterpret_cast<uintptr_t>(&outputValue1), value2, value1);
    const uint8_t value4 = outputValue1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult2 = std_vector_Insert_Platform(self, value5, _First, _Last, static_cast<uint8_t>(static_cast<uint32_t>(value4)));
    return callResult2;
}
}   // namespace ns_std_vector_assign_Platform

// @f4 0x14258ab40  VC/vector:1231
namespace ns_std_vector_assign_char_move_iterator {
// MSVC 2012 std::_Container_base0 as the bnet code links it (dllimport _Orphan_all, as in work/0x1425dc310).
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// Stand-ins for the iterator tags / std::move_iterator<vector<char>::iterator> (8 bytes, PDB layout
// {current}); the real <xutility> cannot be included next to the dllimport _Container_base0.
struct InputTag {};
struct ForwardTag : InputTag {};
struct BidiTag : ForwardTag {};
struct RandomTag : BidiTag {};

struct MoveIter
{
    char* current;
};

template <class It> struct IterTraits { typedef RandomTag iterator_category; };

template <class It>
inline typename IterTraits<It>::iterator_category IterCat(const It&)
{
    typename IterTraits<It>::iterator_category _Cat;
    return _Cat;
}

// Stand-in for std::vector<char, bnet::_impl::StdAllocator<char> > (PDB: 24 bytes over _Vector_alloc);
// assign/_Insert named by address because the real std::vector cannot be used here.
class CharVector : public std::_Container_base0
{
public:
    void std_vector_assign_char_move_iterator(MoveIter _First, MoveIter _Last);    // assign<move_iterator>
    void std_vector_Insert_char_move_iterator(char* _Where, MoveIter _First, MoveIter _Last, ForwardTag);  // _Insert

    void clear()
    {
        this->_Orphan_all();
        this->_Mylast = this->_Myfirst;
    }
    char* begin() { return _Myfirst; }
    char* insert(char* _Where, MoveIter _First, MoveIter _Last)
    {
        size_t _Off = _Where - this->_Myfirst;
        std_vector_Insert_char_move_iterator(_Where, _First, _Last, IterCat(_First));
        return begin() + _Off;
    }

    char* _Myfirst;     // 0x00
    char* _Mylast;      // 0x08
    char* _Myend;       // 0x10
};

void CharVector::std_vector_assign_char_move_iterator(MoveIter _First, MoveIter _Last)
{
    clear();
    insert(begin(), _First, _Last);
}
}   // namespace ns_std_vector_assign_char_move_iterator

// @f4 0x14258acb0  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_FixedString_64 {
// src: PC_PDB_2019 0x14258acb0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_impl_detail_FixedString_ctor_char_64(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_impl_detail_FixedString_ctor_char_64(this, &other); }
};

void std_Wrap_alloc_construct_FixedString_64(void *allocator, FixedString64 *_Ptr, FixedString64 *_V0)
{
	::new (_Ptr) FixedString64(*_V0);
}
}   // namespace ns_std_Wrap_alloc_construct_FixedString_64

// @f4 0x14258ace0  VC/xmemory0:480
namespace ns_std_allocator_traits_construct_FixedString_64 {
// src: PC_PDB_2019 0x14258ace0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_impl_detail_FixedString_ctor_char_64(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_impl_detail_FixedString_ctor_char_64(this, &other); }
};

void std_allocator_traits_construct_FixedString_64(void *_Al, FixedString64 *_Ptr, FixedString64 *_V0)
{
	::new (_Ptr) FixedString64(*_V0);
}
}   // namespace ns_std_allocator_traits_construct_FixedString_64

// @f4 0x14258ad90  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_FixedString_10 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_Wrap_alloc_destroy_FixedString_10(void* owner, PointerVector* _Ptr) {
    if (_Ptr) {
        if (_Ptr->first) {
            _Ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(_Ptr->first);
            _Ptr->first = 0;
            _Ptr->last = 0;
            _Ptr->end = 0;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_FixedString_10

// @f4 0x14258add0  VC/xmemory0:484
namespace ns_std_allocator_traits_destroy_FixedString_10 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_allocator_traits_destroy_FixedString_10(void* _Al, PointerVector* _Ptr) {
    if (_Ptr) {
        if (_Ptr->first) {
            _Ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(_Ptr->first);
            _Ptr->first = 0;
            _Ptr->last = 0;
            _Ptr->end = 0;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_FixedString_10

// @f4 0x14258ae10  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_FixedString_32 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_Wrap_alloc_destroy_FixedString_32(void* owner, PointerVector* _Ptr) {
    if (_Ptr) {
        if (_Ptr->first) {
            _Ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(_Ptr->first);
            _Ptr->first = 0;
            _Ptr->last = 0;
            _Ptr->end = 0;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_FixedString_32

// @f4 0x14258ae50  VC/xmemory0:484
namespace ns_std_allocator_traits_destroy_FixedString_32 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_allocator_traits_destroy_FixedString_32(void* _Al, PointerVector* _Ptr) {
    if (_Ptr) {
        if (_Ptr->first) {
            _Ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(_Ptr->first);
            _Ptr->first = 0;
            _Ptr->last = 0;
            _Ptr->end = 0;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_FixedString_32

// @f4 0x14258ae90  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_FixedString_64 {
// Minimal declaration of the Standard Library container base: the orphan hook
// is imported from the CRT and invalidates iterators before storage is freed.
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// The imported deallocation entry used by the container's allocator.
extern "C" __declspec(dllimport) void bnet_impl_detail_ToValue_ctor_helper(void* block);

// A three-pointer Standard Library container: first, last and capacity.
struct ContainerStorage : std::_Container_base0 {
    void* first;
    void* last;
    void* capacity;
};

void std_Wrap_alloc_destroy_FixedString_64(void* owner, ContainerStorage* _Ptr)
{
    (void)owner;
    if (_Ptr != nullptr && _Ptr->first != nullptr) {
        _Ptr->_Orphan_all();
        bnet_impl_detail_ToValue_ctor_helper(_Ptr->first);
        _Ptr->first = nullptr;
        _Ptr->last = nullptr;
        _Ptr->capacity = nullptr;
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_FixedString_64

// @f4 0x14258aed0  VC/xmemory0:484
namespace ns_std_allocator_traits_destroy_FixedString_64 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_allocator_traits_destroy_FixedString_64(void* _Al, PointerVector* _Ptr) {
    if (_Ptr) {
        if (_Ptr->first) {
            _Ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(_Ptr->first);
            _Ptr->first = 0;
            _Ptr->last = 0;
            _Ptr->end = 0;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_FixedString_64

// @f4 0x14258af10  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_FixedString_128 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_Wrap_alloc_destroy_FixedString_128(void* owner, PointerVector* _Ptr) {
    if (_Ptr) {
        if (_Ptr->first) {
            _Ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(_Ptr->first);
            _Ptr->first = 0;
            _Ptr->last = 0;
            _Ptr->end = 0;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_FixedString_128

// @f4 0x14258af50  VC/xmemory0:484
namespace ns_std_allocator_traits_destroy_FixedString_128 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void std_allocator_traits_destroy_FixedString_128(void* _Al, PointerVector* _Ptr) {
    if (_Ptr) {
        if (_Ptr->first) {
            _Ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(_Ptr->first);
            _Ptr->first = 0;
            _Ptr->last = 0;
            _Ptr->end = 0;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_FixedString_128

// @f4 0x14258ba60  VC/vector:1256
namespace ns_std_vector_insert_Platform {
struct forward_iterator_tag {
};

struct IntVector;
void std_vector_Insert_Platform(IntVector* vector, int32_t* where, const int32_t* first, const int32_t* last, forward_iterator_tag tag);

struct IntIterator {
    __forceinline IntIterator(int32_t* ptr) : ptr(ptr) {}

    int32_t* ptr;
};

struct IntVector {
    IntIterator std_vector_insert_Platform(IntIterator where, const int32_t* first, const int32_t* last);

    int32_t* begin;
    int32_t* end;
    int32_t* capacity;
};

// src: VS2012 <vector> (insert(where, first, last))
IntIterator IntVector::std_vector_insert_Platform(IntIterator where, const int32_t* _First, const int32_t* _Last) {
    ptrdiff_t offset = where.ptr - begin;
    forward_iterator_tag tag;
    std_vector_Insert_Platform(this, where.ptr, _First, _Last, tag);
    return IntIterator(begin + offset);
}
}   // namespace ns_std_vector_insert_Platform

// @f4 0x14258bf50  VC/xutility:3433
namespace ns_std_rotate_char {
void std_Rotate_char_int64_char(char* first, char* middle, char* last, ptrdiff_t* unused1, char* unused2);

// Rotates the byte range so that `middle` becomes its first element, and returns where the old first element ends up.
char* std_rotate_char(char* _First, char* _Mid, char* _Last)
{
    if (_First != _Mid && _Mid != _Last) {
        std_Rotate_char_int64_char(_First, _Mid, _Last, 0, 0);
    }
    return _First + (_Last - _Mid);
}
}   // namespace ns_std_rotate_char

// @f4 0x14258bfa0  VC/xutility:3433
namespace ns_std_rotate_bnet_Platform {
extern "C" void std_Rotate_bnet_Platform_int64_bnet_Platform(void* dst, void* src, void* end, uint32_t flags, uint64_t extra);

extern "C" void* std_rotate_bnet_Platform(void* _First, void* _Mid, void* _Last)
{
    if (_First != _Mid && _Mid != _Last) {
        std_Rotate_bnet_Platform_int64_bnet_Platform(_First, _Mid, _Last, 0, 0);
    }
    uint64_t count = (static_cast<uint8_t*>(_Last) - static_cast<uint8_t*>(_Mid)) >> 2;
    return static_cast<uint8_t*>(_First) + count * 4;
}
}   // namespace ns_std_rotate_bnet_Platform

// @f4 0x14258c050  bsplatform/BSAsyncRequest.h:167
namespace ns_BSPlatform_BSAsyncRequest_ctor_bnet_AsyncOperationProxy {
// src: PC_PDB_2019 0x14258c050

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


struct Member08;
void bnet_AsyncOperationProxy_ctor(Member08* self);
struct Member08 {
    uint8_t unk00[0x20];
    Member08() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };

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
template <class Ret, class A1, class A2>
class function<Ret(A1, A2)> : public _Func_class<Ret, A1, A2> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t)>&&>(cb))
{
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_bnet_AsyncOperationProxy

// @f4 0x14258c0f0  bsplatform/BSAsyncRequest.h:167
namespace ns_BSPlatform_BSAsyncRequest_ctor_BSStringT {
// src: PC_PDB_2019 0x14258c0f0

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};

struct Member08;
void bnet_AsyncOperationProxy_ctor(Member08* self);
struct Member08 {
    uint8_t unk00[0x20];
    Member08() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };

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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_BSStringT

// @f4 0x14258c190  bsplatform/BSAsyncRequest.h:167
namespace ns_BSPlatform_BSAsyncRequest_ctor_BSTArray_BSUserContent {
// src: PC_PDB_2019 0x14258c190

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray {};

struct Member08;
void bnet_AsyncOperationProxy_ctor(Member08* self);
struct Member08 {
    uint8_t unk00[0x20];
    Member08() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSUserContent;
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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>&)>&&>(cb))
{
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_BSTArray_BSUserContent

// @f4 0x14258c230  bsplatform/BSAsyncRequest.h:167
namespace ns_BSPlatform_BSAsyncRequest_ctor_BSUserContent_bnet {
// src: PC_PDB_2019 0x14258c230

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


struct Member08;
void bnet_AsyncOperationProxy_ctor(Member08* self);
struct Member08 {
    uint8_t unk00[0x20];
    Member08() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };
class BSUserContent;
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
template <class Ret, class A1, class A2>
class function<Ret(A1, A2)> : public _Func_class<Ret, A1, A2> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSUserContent&)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSUserContent&)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSUserContent&)>&&>(cb))
{
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_BSUserContent_bnet

// @f4 0x14258c2d0  bsplatform/BSAsyncRequest.h:167
namespace ns_BSPlatform_BSAsyncRequest_ctor_char_bnet {
// src: PC_PDB_2019 0x14258c2d0

extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};


struct Member08;
void bnet_AsyncOperationProxy_ctor(Member08* self);
struct Member08 {
    uint8_t unk00[0x20];
    Member08() { bnet_AsyncOperationProxy_ctor(this); }
    ~Member08();
};

namespace BSPlatform {
enum BNetResult { kOk = 0 };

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
template <class Ret, class A1, class A2>
class function<Ret(A1, A2)> : public _Func_class<Ret, A1, A2> {
public:
    __forceinline function(function&& other) { this->_Resetm(static_cast<function&&>(other)); }
};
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
BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> >::BSAsyncRequest(
    int, std::function<void(BSPlatform::BNetResult, uint64_t, const char*)>&& cb)
    : BSAsyncRequestBase()
    , callback(static_cast<std::function<void(BSPlatform::BNetResult, uint64_t, const char*)>&&>(cb))
{
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_char_bnet

// @f4 0x14258c3c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_ctor {
extern const char str_In_Callback_copy_constructor_Copy_constr[];
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4[];
bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* function, unsigned int line);

namespace bnet_std {
struct void_t {};
}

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

// src: PC_PDB_2019 0x14258c3c0
template <>
Callback<bnet_std::void_t, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(kNoError) {
    const bool hasNoData = !m_dataSet;
    if (!hasNoData && bnet_impl_OnAssertFail("!m_dataSet", str_In_Callback_copy_constructor_Copy_constr, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4, 0x48)) {
        __debugbreak();
    }
}
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_ctor

// @f4 0x14258c4f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_10_16 {
// src: PC_PDB_2019 0x14258c4f0
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Store m_dataSet through *& so the assert reloads from this and the zero
// block can xor eax.
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct CallbackBase {
	CallbackBase() {}
	virtual ~CallbackBase();
};

struct OwnedData {
	OwnedData() : ptr(0), deleter(0) {}
	~OwnedData();

	void *ptr;
	void *deleter;
};

struct CallbackStub : CallbackBase {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedData owned;
	void *field_28;
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	CallbackStub(const CallbackStub &other);
};

CallbackStub::CallbackStub(const CallbackStub &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet)
{
	field_28 = 0;
	http_30 = 0xffffffffffffffffull;
	http_40 = 0;
	http_48 = 0;
	http_250 = 0;
	http_258 = 0;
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
}   // namespace ns_bnet_Callback_ctor_10_16

// @f4 0x14258c640  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_UgcContent {
// src: PC_PDB_2019 0x14258c640
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *bnet_Callback_vftable_UgcContent_25;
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
}   // namespace ns_bnet_Callback_ctor_UgcContent

// @f4 0x14258c790  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_ctor {
// src: PC_PDB_2019 0x14258c790
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *bnet_Callback_vftable_FileChunk;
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
}   // namespace ns_bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_ctor

// @f4 0x14258c8e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_UgcChunkUploadResult {
// The SDK's assert handler: returns true when the debugger should break.
bool bnet_impl_OnAssertFail(const char* condition, const char* message, const char* file, int line);

namespace bnet {

class UgcChunkUploadResult;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    ~UniquePtr();

    T* m_ptr;          // 00
    void* m_deleter;   // 08
};

class BNetError {
public:
    BNetError() : m_code(0) {}

    uint64_t m_code;
};

template <size_t N>
class FixedText {
public:
    FixedText() : m_length(0) { m_text[0] = 0; }

    uint64_t m_length;
    char m_text[N];
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : m_statusCode(-1) {}

    int64_t m_statusCode;      // 000
    uint64_t m_contentLength;  // 008
    FixedText<0x208> m_url;    // 010
    FixedText<0x200> m_body;   // 220
};

class BaseCallback {
public:
    virtual ~BaseCallback();
};

template <class T, class Status>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    T m_data;                        // 18
    BNetError m_error;               // 28
    Status m_status;                 // 30
};

// src: PC_PDB_2019 0x14258c8e0
template <>
Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet)
{
    bool valid = !m_dataSet;
    if (!valid && bnet_impl_OnAssertFail("!m_dataSet", "In Callback copy constructor: Copy construction only valid before the data is set.",
            "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h", 72)) {
        __debugbreak();
    }
}

}
}   // namespace ns_bnet_Callback_ctor_UgcChunkUploadResult

// @f4 0x14258ca30  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor {
// src: PC_PDB_2019 0x14258ca30
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *bnet_Callback_vftable_UniquePtr_UgcContent;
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
}   // namespace ns_bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor

// @f4 0x14258cb80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_UgcCreationResult {
// src: PC_PDB_2019 0x14258cb80
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *bnet_Callback_vftable_UgcCreationResult;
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
}   // namespace ns_bnet_Callback_ctor_UgcCreationResult

// @f4 0x14258ccd0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_UgcListCategoriesResult {
extern const char str_In_Callback_copy_constructor_Copy_constr[];
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4[];
bool bnet_impl_OnAssertFail(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

class UgcListCategoriesResult;

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x14258ccd0
template <>
Callback<UniquePtr<UgcListCategoriesResult>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && bnet_impl_OnAssertFail("!m_dataSet", str_In_Callback_copy_constructor_Copy_constr, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4, 0x48))
        __debugbreak();
}

}
}   // namespace ns_bnet_Callback_ctor_UgcListCategoriesResult

// @f4 0x14258ce20  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_UgcPagedContentListResult {
extern const char str_In_Callback_copy_constructor_Copy_constr[];
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4[];
bool bnet_impl_OnAssertFail(const char* expr, const char* file, const char* func, unsigned int line);

namespace bnet {

class UgcPagedContentListResult;

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    ~UniquePtr();

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class HttpResponseInfo
{
public:
    HttpResponseInfo() throw() : code(-1), reserved(0), flag(false), tailValue(0), tailFlag(false) {}

    int64_t code;               // 0x00
    int64_t pad08;
    int64_t reserved;           // 0x10
    bool flag;                  // 0x18
    char body[0x220 - 0x19];
    int64_t tailValue;          // 0x250
    bool tailFlag;
    char tail[0x428 - 0x229];
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    Callback(const Callback& other);

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    R m_data;                   // 0x18
    int64_t m_error;            // 0x28
    A m_status;                 // 0x30
};

// src: PC_PDB_2019 0x14258ce20
template <>
Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet), m_error(0)
{
    bool ok = !m_dataSet;
    if (!ok && bnet_impl_OnAssertFail("!m_dataSet", str_In_Callback_copy_constructor_Copy_constr, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4, 0x48))
        __debugbreak();
}

}
}   // namespace ns_bnet_Callback_ctor_UgcPagedContentListResult

// @f4 0x14258cfd0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_bnet_std_void_t_BSModsManager {
extern "C" void bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_ctor(void* self);
extern "C" void* bnet_CallbackBind_vftable_bnet_std_BSModsManager;

struct bnet_CallbackBind_ctor_bnet_std_void_t_BSModsManager_Struct
{
    uint64_t unk00;
    uint64_t unk08[0x88];
    uint64_t unk448;
    uint64_t unk450;
};

extern "C" bnet_CallbackBind_ctor_bnet_std_void_t_BSModsManager_Struct* bnet_CallbackBind_ctor_bnet_std_void_t_BSModsManager(bnet_CallbackBind_ctor_bnet_std_void_t_BSModsManager_Struct* self, bnet_CallbackBind_ctor_bnet_std_void_t_BSModsManager_Struct* other)
{
    bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_ctor(self);
    self->unk00 = (uint64_t)&bnet_CallbackBind_vftable_bnet_std_BSModsManager;
    self->unk448 = other->unk448;
    self->unk450 = other->unk450;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_bnet_std_void_t_BSModsManager

// @f4 0x14258d110  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_10_16 {
extern "C" extern const void* bnet_CallbackBind_vftable_10_16[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_10_16(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_10_16(Obj* self, Obj* other) {
    bnet_Callback_ctor_10_16(self, other);
    self->vptr = bnet_CallbackBind_vftable_10_16;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_10_16

// @f4 0x14258d160  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:48
extern "C" {
extern const unsigned char bnet_Callback_vftable_UgcContent_25[];
extern const unsigned char bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager[];
}

// Move constructor of the mod-list callback bind.  // src: PDB 1.10.155
struct TransferredData {
    void* m_ptr;
    void* m_deleter;
};

struct PointerField {
    void* value;
};

struct CallbackBindObject {
    const unsigned char* vftable;          // 0x000
    uint64_t m_operationId;                // 0x008
    uint8_t m_dataSet;                     // 0x010
    char pad011[7];                        // 0x011
    void* m_dataPtr;                       // 0x018
    void* m_dataDeleter;                   // 0x020
    void* m_error;                         // 0x028
    int32_t m_status;                      // 0x030
    int32_t m_code;                        // 0x034
    char pad038[8];                        // 0x038
    uint64_t m_serverMessageLength;        // 0x040
    char m_serverMessageBuffer[1];         // 0x048
    char pad049[0x207];                    // 0x049
    uint64_t m_additionalInformationLength; // 0x250
    char m_additionalInformationBuffer[1];  // 0x258
    char pad259[0x1FF];                    // 0x259
    void* m_listener;                      // 0x458
    void* m_fct;                           // 0x460
};

CallbackBindObject* bnet_CallbackBind_ctor_UniquePtr_FixedVector_UgcContent_BSModsManager(CallbackBindObject* thisObject, CallbackBindObject* other)
{
    thisObject->vftable = bnet_Callback_vftable_UgcContent_25;
    thisObject->m_operationId = other->m_operationId;
    thisObject->m_dataSet = other->m_dataSet;
    thisObject->m_dataPtr = other->m_dataPtr;
    thisObject->m_dataDeleter = other->m_dataDeleter;
    TransferredData* movedData = reinterpret_cast<TransferredData*>(&other->m_dataPtr);
    movedData->m_ptr = nullptr;
    movedData->m_deleter = nullptr;
    PointerField* errorDst = reinterpret_cast<PointerField*>(&thisObject->m_error);
    PointerField* errorSrc = reinterpret_cast<PointerField*>(&other->m_error);
    errorDst->value = errorSrc->value;
    thisObject->m_status = -1;
    thisObject->m_code = -1;
    thisObject->m_serverMessageLength = 0;
    thisObject->m_serverMessageBuffer[0] = 0;
    thisObject->m_additionalInformationLength = 0;
    thisObject->m_additionalInformationBuffer[0] = 0;
    thisObject->vftable = bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager;
    thisObject->m_listener = other->m_listener;
    thisObject->m_fct = other->m_fct;
    return thisObject;
}

// @f4 0x14258d1f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:34
namespace ns_bnet_CallbackBind_ctor_UniquePtr_FixedVector_UgcContent_BSModsManager_2 {
namespace BSPlatform {
    class BSModsManager {
    };
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

namespace _impl {
    template <class T>
    class StdAllocator {
    };

    template <class T, int N, bool Inline, class Alloc>
    class FixedVector {
    };
}

template <class T>
class UniquePtr {
};

// Request handle slot, invalid until a request is issued.
struct RequestHandle {
    RequestHandle() : value(-1) {}
    int64_t value;
};

// Pending HTTP result storage shared by every bound callback.
template <class Result, class Info>
class Callback {
public:
    Callback() : unk08(-1), unk10(false), unk18(0), unk20(0), unk28(0),
                 unk40(0), unk48(false), unk250(0), unk258(false) {}
    virtual void Invoke();

    int64_t unk08;
    bool unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    RequestHandle unk30;
    uint64_t unk38;
    uint64_t unk40;
    bool unk48;
    uint8_t unk49[0x250 - 0x49];
    uint64_t unk250;
    bool unk258;
    uint8_t unk259[0x458 - 0x259];
};

// Binds a Callback to an owner object and one of its member handlers.
template <class Base, class Owner>
class CallbackBind : public Base {
public:
    typedef void (Owner::*Handler)();

    CallbackBind(Owner* owner, Handler handler) : owner(owner), handler(handler) {}
    virtual void Invoke();

    Owner* owner;
    Handler handler;
};

} // namespace bnet

// src: RTTI
template bnet::CallbackBind<
    bnet::Callback<
        bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, true,
                                                 bnet::_impl::StdAllocator<bnet::UgcContent> > >,
        bnet::HttpResponseInfo>,
    BSPlatform::BSModsManager>::CallbackBind(BSPlatform::BSModsManager* owner,
                                             void (BSPlatform::BSModsManager::*handler)());
}   // namespace ns_bnet_CallbackBind_ctor_UniquePtr_FixedVector_UgcContent_BSModsManager_2

// @f4 0x14258d250  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_UniquePtr_FixedVector_UgcContent_BSModsManager_3 {
extern "C" extern const void* bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_UgcContent(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_UniquePtr_FixedVector_UgcContent_BSModsManager_2(Obj* self, Obj* other) {
    bnet_Callback_ctor_UgcContent(self, other);
    self->vptr = bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_UniquePtr_FixedVector_UgcContent_BSModsManager_3

// @f4 0x14258d390  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_FileChunk {
extern "C" extern const void* bnet_CallbackBind_vftable_FileChunk_BSModsManager[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_ctor(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_FileChunk(Obj* self, Obj* other) {
    bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_ctor(self, other);
    self->vptr = bnet_CallbackBind_vftable_FileChunk_BSModsManager;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_FileChunk

// @f4 0x14258d4d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_UgcChunkUploadResult {
class BSPlatform_BSModsManager_dummy;
namespace BSPlatform { class BSModsManager; }

namespace bnet {

class UgcChunkUploadResult;
class HttpResponseInfo;
template <class T> class UniquePtr;
template <class R, class A> class Callback;

class CallbackBase_bnet_Callback_ctor_UgcChunkUploadResult
{
public:
    CallbackBase_bnet_Callback_ctor_UgcChunkUploadResult(const CallbackBase_bnet_Callback_ctor_UgcChunkUploadResult& other) throw();
    virtual ~CallbackBase_bnet_Callback_ctor_UgcChunkUploadResult();
};

template <class C, class T>
class CallbackBind : public CallbackBase_bnet_Callback_ctor_UgcChunkUploadResult
{
public:
    CallbackBind(const CallbackBind& other) throw()
        : CallbackBase_bnet_Callback_ctor_UgcChunkUploadResult(other), object(other.object), method(other.method)
    {
    }
    virtual ~CallbackBind() {}

    char pad[0x450];
    uint64_t object;     // 0x458 (approx)
    uint64_t method;
};

template class CallbackBind<Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>, BSPlatform::BSModsManager>;

}
}   // namespace ns_bnet_CallbackBind_ctor_UgcChunkUploadResult

// @f4 0x14258d610  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_UgcContent_BSModsManager {
extern "C" extern const void* bnet_CallbackBind_vftable_UgcContent_BSModsManager[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_UgcContent_BSModsManager(Obj* self, Obj* other) {
    bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_ctor(self, other);
    self->vptr = bnet_CallbackBind_vftable_UgcContent_BSModsManager;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_UgcContent_BSModsManager

// @f4 0x14258d750  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_UgcCreationResult_BSModsManager {
// vtable of bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo>,
// BSPlatform::BSModsManager>
extern const void* const bnet_CallbackBind_vftable_UgcCreationResult_BSModsManager;

// bnet::CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>
struct UgcCreationModsManagerCallbackBind {
    const void* vtable;
    uint8_t callback[0x450];
    void* target;   // 458
    void* function; // 460
};

void bnet_Callback_ctor_UgcCreationResult(UgcCreationModsManagerCallbackBind* bind, const UgcCreationModsManagerCallbackBind* other);

// src: RTTI (bnet::CallbackBind<..., BSPlatform::BSModsManager> copy constructor)
UgcCreationModsManagerCallbackBind* bnet_CallbackBind_ctor_UgcCreationResult_BSModsManager(UgcCreationModsManagerCallbackBind* bind,
                                                  const UgcCreationModsManagerCallbackBind* other)
{
    bnet_Callback_ctor_UgcCreationResult(bind, other);
    bind->vtable = &bnet_CallbackBind_vftable_UgcCreationResult_BSModsManager;
    bind->target = other->target;
    bind->function = other->function;
    return bind;
}
}   // namespace ns_bnet_CallbackBind_ctor_UgcCreationResult_BSModsManager

// @f4 0x14258d890  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_UgcListCategoriesResult_BSModsManager {
struct BSModsManager {};
struct CategoryCallback;
typedef void (BSModsManager::*CategoryHandler)();

struct CategoryCallbackDispatch;
extern const CategoryCallbackDispatch bnet_CallbackBind_vftable_UgcListCategoriesResult_BSModsManager;

struct CategoryCallbackState
{
    const CategoryCallbackDispatch* dispatch;
    uint8_t requestAndResponseState[0x450];
};

struct CategoryCallback
{
    CategoryCallbackState state;
    BSModsManager* manager;
    CategoryHandler handler;

    CategoryCallback* bnet_CallbackBind_ctor_UgcListCategoriesResult_BSModsManager(const CategoryCallback& source);
};

void bnet_Callback_ctor_UgcListCategoriesResult(CategoryCallbackState* state, const CategoryCallbackState& source);

CategoryCallback* CategoryCallback::bnet_CallbackBind_ctor_UgcListCategoriesResult_BSModsManager(const CategoryCallback& other)
{
    bnet_Callback_ctor_UgcListCategoriesResult(&state, other.state);
    state.dispatch = &bnet_CallbackBind_vftable_UgcListCategoriesResult_BSModsManager;
    manager = other.manager;
    handler = other.handler;
    return this;
}
}   // namespace ns_bnet_CallbackBind_ctor_UgcListCategoriesResult_BSModsManager

// @f4 0x14258d9d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_UgcPagedContentListResult_BSModsManager {
extern "C" extern const void* bnet_CallbackBind_vftable_UgcPagedContentListResult_BSModsManager[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_UgcPagedContentListResult(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_UgcPagedContentListResult_BSModsManager(Obj* self, Obj* other) {
    bnet_Callback_ctor_UgcPagedContentListResult(self, other);
    self->vptr = bnet_CallbackBind_vftable_UgcPagedContentListResult_BSModsManager;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_UgcPagedContentListResult_BSModsManager

// @f4 0x14258da20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:43
namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager {
// src: PC_PDB_2019 0x14258da20
// bnet::_impl::FixedString<256,1,1,StdAllocator<char>> default constructor.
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
};

namespace _detail {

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
	FixedString() {}

	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString();
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<256, 1, 1, StdAllocator<char> >;

}
}
}   // namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager

// @f4 0x14258da60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:43
namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager {
// src: PC_PDB_2019 0x14258da60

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
    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
    }

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<256, 1, 1, StdAllocator<char>>::FixedString();
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager

// @f4 0x14258daa0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:48
namespace ns_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_ctor_BSModsManager {
// src: PC_PDB_2019 0x14258daa0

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

	unsigned long long fourth;
	unsigned char flag;
};

}

extern void bnet_impl_detail_FixedString_Append_char_512_1_0(void *self, const char *s);

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString(const char *ptr);
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString(const char *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	bnet_impl_detail_FixedString_Append_char_512_1_0(this, ptr);
}

template FixedString<512, 1, 0, StdAllocator<char> >::FixedString(const char *);

}
}
}   // namespace ns_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_ctor_BSModsManager

// @f4 0x14258db00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:43
namespace ns_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_ctor_BSModsManager_2 {
namespace std
{
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

namespace bnet
{
	namespace _impl
	{
		template <class T> class StdAllocator {};

		// Stand-in for std::vector<T, Alloc> as built with this allocator.
		template <class T, class Alloc>
		class StdVector : public std::_Container_base0
		{
		public:
			StdVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
			~StdVector();
			void clear()
			{
				this->_Orphan_all();
				_Mylast = _Myfirst;
			}

			T* _Myfirst;
			T* _Mylast;
			T* _Myend;
		};

		template <int N, int A, int B, class Alloc>
		class FixedString
		{
		public:
			FixedString();

			StdVector<char, Alloc> m_buffer;  // 00
			const char* m_external;             // 18
			bool m_flag;                        // 20
		};

		// src: PC_PDB_2019 0x14258db00
		template <>
		FixedString<512, 1, 0, StdAllocator<char> >::FixedString() : m_external(0), m_flag(false)
		{
			m_buffer.clear();
		}
	}
}
}   // namespace ns_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_ctor_BSModsManager_2

// @f4 0x14258db40  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:48
namespace ns_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager {
// src: PC_PDB_2019 0x14258db40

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

	unsigned long long fourth;
	unsigned char flag;
};

}

extern void bnet_impl_detail_FixedString_Append_char_50(void *self, const char *s);

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString(const char *ptr);
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString(const char *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	bnet_impl_detail_FixedString_Append_char_50(this, ptr);
}

template FixedString<50, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}   // namespace ns_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager

// @f4 0x14258dba0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:60
void bnet_impl_detail_FixedString_ctor_char_64(void* apThis);

void* bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_64(apThis);
	return apThis;
}

// @f4 0x14258dbc0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:48
namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager_2 {
// src: PC_PDB_2019 0x14258dbc0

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

template FixedString<64, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager_2

// @f4 0x14258dc20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:43
namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager_3 {
// src: PC_PDB_2019 0x14258dc20
// bnet::_impl FixedString default constructor (N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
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
};

namespace _detail {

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
	FixedString() {}

	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString();
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<96, 1, 1, StdAllocator<char> >;

}
}
}   // namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager_3

// @f4 0x14258dc60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:43
namespace ns_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager {
// src: PC_PDB_2019 0x14258dc60
// bnet::_impl FixedString default constructor (N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocatorB {
};

namespace _detail {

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
	FixedString() {}

	unsigned long long fourth;
	unsigned char flag;
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString();
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<96, 1, 1, StdAllocatorB<char> >;

}
}
}   // namespace ns_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager

// @f4 0x14258dca0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:48
namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager {
// src: PC_PDB_2019 0x14258dca0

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

	unsigned long long fourth;
	unsigned char flag;
};

}

extern void bnet_impl_detail_FixedString_Append_char_128(void *self, const char *s);

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
	FixedString(const char *ptr);
};

template <int N, int A, int B, class Alloc>
FixedString<N, A, B, Alloc>::FixedString(const char *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	bnet_impl_detail_FixedString_Append_char_128(this, ptr);
}

template FixedString<128, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}   // namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager

// @f4 0x14258dd00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:43
namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager_2 {

namespace std {
// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

namespace bnet {
namespace _impl {

// The growing part of the string; it frees itself when the rest of the constructor fails.
struct StringBuffer : std::_Container_base0
{
    StringBuffer() : first(0), last(0), end(0) {}
    ~StringBuffer();

    char* first;
    char* last;
    char* end;
};

// src: PC_PDB_2019 0x14258dd00
class FixedString
{
public:
    StringBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[10];

    FixedString();
};

FixedString::FixedString() : m_length(0)
{
    m_buffer[0] = 0;
    m_dynamicBuffer._Orphan_all();
    m_dynamicBuffer.last = m_dynamicBuffer.first;
}

}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_ctor_BSModsManager_2

// @f4 0x14258dd40  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:70
namespace ns_bnet_impl_detail_FixedString_ctor_char_10_BSModsManager {

// src: PC_PDB_2019 0x14258dd40
// bnet::_impl::FixedString<256,1,1,StdAllocator<char>> default constructor.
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
    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
    }

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<256, 1, 1, StdAllocator<char>>::FixedString();
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_10_BSModsManager

// @f4 0x14258dd80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:70
namespace ns_bnet_impl_detail_FixedString_ctor_char_256_BSModsManager {
// src: PC_PDB_2019 0x14258dd80
// bnet::_impl FixedString default constructor (base class, N=256): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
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
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 256, 1, 1, StdAllocator<char> >;

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_256_BSModsManager

// @f4 0x14258ddc0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:77
namespace ns_bnet_impl_detail_FixedString_ctor_char_512_1_BSModsManager {
// src: PC_PDB_2019 0x14258ddc0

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

extern void bnet_impl_detail_FixedString_Append_char_512_1_0(void *self, const char *s);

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
	bnet_impl_detail_FixedString_Append_char_512_1_0(this, ptr);
}

template FixedString<char, 512, 1, 0, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_512_1_BSModsManager

// @f4 0x14258de20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:70
namespace ns_bnet_impl_detail_FixedString_ctor_char_512_1_BSModsManager_2 {
// src: PC_PDB_2019 0x14258de20
// bnet::_impl FixedString default constructor (base class, N=512): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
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
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 512, 1, 0, StdAllocator<char> >;

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_512_1_BSModsManager_2

// @f4 0x14258de60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:77
namespace ns_bnet_impl_detail_FixedString_ctor_char_50_BSModsManager {
// src: PC_PDB_2019 0x14258de60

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

extern void bnet_impl_detail_FixedString_Append_char_50(void *self, const char *s);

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
	bnet_impl_detail_FixedString_Append_char_50(this, ptr);
}

template FixedString<char, 50, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_50_BSModsManager

// @f4 0x14258dec0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:98
namespace ns_bnet_impl_detail_FixedString_ctor_char_64_1_BSModsManager {
// src: PC_PDB_2019 0x14258dec0
// bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> > move constructor.

namespace bnet {
namespace _impl {

template <typename T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <typename U>
    struct rebind {
        typedef StdAllocator<U> other;
    };
    StdAllocator() throw() {}
    StdAllocator(const StdAllocator&) throw() {}
    template <typename U>
    StdAllocator(const StdAllocator<U>&) throw() {}
    pointer allocate(size_type count) {
        return static_cast<pointer>(::operator new(count * sizeof(T)));
    }
    void deallocate(pointer p, size_type) { ::operator delete(p); }
    void construct(pointer p, const T& value) { new (p) T(value); }
    void destroy(pointer p) { p->~T(); }
    size_type max_size() const throw() {
        return static_cast<size_type>(-1) / sizeof(T);
    }
    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    template <typename U>
    bool operator==(const StdAllocator<U>&) const { return true; }
    template <typename U>
    bool operator!=(const StdAllocator<U>&) const { return false; }
};

namespace _detail {

// The iterator-orphan hook the placement containers call before they release their storage.
extern "C" void (*const imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);

template <typename T, int N, bool DynamicCopy, bool DynamicMove, typename Allocator>
class FixedString {
public:
    FixedString(FixedString&& other);

private:
    void Append(const T* data, size_t length);

    std::vector<T, Allocator> m_dynamicBuffer;
    size_t m_length;
    T m_buffer[N];
};

template <typename T, int N, bool DynamicCopy, bool DynamicMove, typename Allocator>
FixedString<T, N, DynamicCopy, DynamicMove, Allocator>::FixedString(FixedString&& other)
    : m_dynamicBuffer()
    , m_length(0)
{
    m_buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(&m_dynamicBuffer);
    m_dynamicBuffer.clear();
    if (other.m_dynamicBuffer.capacity() != 0) {
        m_dynamicBuffer = std::move(other.m_dynamicBuffer);
        m_length = other.m_length;
    } else {
        Append(other.m_buffer, other.m_length);
    }
    other.m_length = 0;
    other.m_buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(&other.m_dynamicBuffer);
    other.m_dynamicBuffer.clear();
}

} // namespace _detail
} // namespace _impl
} // namespace bnet

template bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> >::FixedString(
    bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> >&&);
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_64_1_BSModsManager

// @f4 0x14258df60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:77
namespace ns_bnet_impl_detail_FixedString_ctor_char_64_1_BSModsManager_2 {
// src: PC_PDB_2019 0x14258df60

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

extern void bnet_impl_detail_FixedString_Append_char_64(void *self, const char *s);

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
	bnet_impl_detail_FixedString_Append_char_64(this, ptr);
}

template FixedString<char, 64, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_64_1_BSModsManager_2

// @f4 0x14258dfc0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:70
namespace ns_bnet_impl_detail_FixedString_ctor_char_64_1_BSModsManager_3 {
// src: PC_PDB_2019 0x14258dfc0
// bnet::_impl FixedString default constructor (base class, N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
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
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 96, 1, 1, StdAllocator<char> >;

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_64_1_BSModsManager_3

// @f4 0x14258e000  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:70
namespace ns_bnet_impl_detail_FixedString_ctor_char_96_BSModsManager {
// src: PC_PDB_2019 0x14258e000
// bnet::_impl FixedString default constructor (base class, N=96): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocatorB {
public:
	StdAllocatorB() {}
	~StdAllocatorB();
};

namespace _detail {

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
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 96, 1, 1, StdAllocatorB<char> >;

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_96_BSModsManager

// @f4 0x14258e040  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:77
namespace ns_bnet_impl_detail_FixedString_ctor_char_128_1_BSModsManager {
// src: PC_PDB_2019 0x14258e040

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

extern void bnet_impl_detail_FixedString_Append_char_128(void *self, const char *s);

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
	bnet_impl_detail_FixedString_Append_char_128(this, ptr);
}

template FixedString<char, 128, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_128_1_BSModsManager

// @f4 0x14258e0a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:70
namespace ns_bnet_impl_detail_FixedString_ctor_char_128_1_BSModsManager_2 {
// src: PC_PDB_2019 0x14258e0a0
// bnet::_impl FixedString default constructor (base class, N=128): clear the members, orphan any iterators
// through the CRT's container base, then point the second member at the first.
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
	FixedString();

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString()
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
}

template class FixedString<char, 128, 1, 1, StdAllocator<char> >;

}
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_128_1_BSModsManager_2

// @f4 0x14258e1a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/thread/ScopedMutex.h:13
uint64_t bnet_impl_Mutex_lock(uint64_t);

uint64_t bnet_impl_ScopedMutex_bnet_impl_SharedMutex_ctor(uint64_t self, uint64_t mutex)
{
    *reinterpret_cast<uint64_t*>(self) = mutex;
    if (mutex == 0) {
        return self;
    }
    bnet_impl_Mutex_lock(mutex + 0x10);
    return self;
}

// @f4 0x14258e420  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_bnet_std_void_t_BSModsManager {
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

Pair* bnet_UniquePtr_ctor_bnet_std_void_t_BSModsManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_bnet_std_void_t_BSModsManager

// @f4 0x14258e470  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_FixedString {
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

Pair* bnet_UniquePtr_ctor_FixedString(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_FixedString

// @f4 0x14258e4c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_CallbackBind_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager {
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

Pair* bnet_UniquePtr_ctor_CallbackBind_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_CallbackBind_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager

// @f4 0x14258e510  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_FileChunk {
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

Pair* bnet_UniquePtr_ctor_FileChunk(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_FileChunk

// @f4 0x14258e560  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_UgcChunkUploadResult {
typedef void (*PointerDeleter)(void*);

struct PointerWithDeleter {
    PointerWithDeleter(void* pointer, PointerDeleter deleter);

    void* m_ptr;
    PointerDeleter m_deleter;
};

extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* file, int line);

// src: string m_ptr == nullptr || m_deleter != nullptr; REASONED constructs a pointer/deleter pair.
PointerWithDeleter::PointerWithDeleter(void* ptr, PointerDeleter deleter)
    : m_ptr(ptr), m_deleter(deleter) {
    if (m_ptr && !m_deleter &&
        bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr",
                      "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
        __debugbreak();
    }
}
}   // namespace ns_bnet_UniquePtr_ctor_UgcChunkUploadResult

// @f4 0x14258e5b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_UgcContent_BSModsManager {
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

Pair* bnet_UniquePtr_ctor_UgcContent_BSModsManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_UgcContent_BSModsManager

// @f4 0x14258e600  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_UgcCreationResult_BSModsManager {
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

Pair* bnet_UniquePtr_ctor_UgcCreationResult_BSModsManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_UgcCreationResult_BSModsManager

// @f4 0x14258e650  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_UgcListCategoriesResult_BSModsManager {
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

Pair* bnet_UniquePtr_ctor_UgcListCategoriesResult_BSModsManager(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_UgcListCategoriesResult_BSModsManager

// @f4 0x14258e6a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
extern "C" {
    extern char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* expression, const char* message, const void* source, uint32_t line);
}

// Constructs a pointer/deleter pair, then verifies that a non-null pointer always
// has an accompanying deleter.
void* bnet_UniquePtr_ctor_UgcPagedContentListResult_BSModsManager(void* self, void* ptr, void* deleter)
{
    *(void**)self = ptr;
    *((void**)self + 1) = deleter;

    if (ptr != nullptr && deleter == nullptr)
    {
        if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr",
                          "Expected no deleter with null pointer",
                          str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90))
        {
            __debugbreak();
        }
    }

    return self;
}

// @f4 0x14258fbf0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcAuthorFilterInfo.h:45
namespace ns_bnet_detail_UgcAuthorFilterInfo_ctor {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _detail {

struct CharVector : public std::_Container_base0 {
    ~CharVector();
    CharVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

struct FixedString64 {
    ~FixedString64();
    FixedString64() : m_length(0) { m_buffer[0] = 0; m_data.clear(); }
    CharVector m_data;
    uint64_t m_length;
    char m_buffer[64];
};

struct UgcAuthorFilterInfo {
    UgcAuthorFilterInfo();
    FixedString64 m_authorName;
};

// src: PC_PDB_2019 0x14258fbf0
UgcAuthorFilterInfo::UgcAuthorFilterInfo()
{
}
}
}
}   // namespace ns_bnet_detail_UgcAuthorFilterInfo_ctor

// @f4 0x14258fc40  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcBrowseInfo.h:55
namespace ns_bnet_UgcBrowseInfo_ctor {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace UgcType {
enum Sort {};
enum Order {};
}

namespace _detail {
struct UgcFilterInfo {
    UgcFilterInfo();
    ~UgcFilterInfo();
    uint8_t pad00[0x1258];
};

struct CharVector : public std::_Container_base0 {
    CharVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~CharVector();
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

struct FixedString {
    FixedString() : m_length(0) { m_buffer[0] = 0; m_data.clear(); }
    CharVector m_data;
    uint64_t m_length;
    char m_buffer[16];
};

struct UgcAuthorFilterInfo {
    UgcAuthorFilterInfo() {}
    FixedString m_author;
    uint8_t pad[0x60 - sizeof(FixedString)];
};

struct UgcPageFilterInfo {
    UgcPageFilterInfo(UgcType::Sort s, UgcType::Order o, int p, int r)
        : sort(s), order(o), page(p), resultCount(r) {}
    int sort;
    int order;
    int page;
    int resultCount;
};
}

struct UgcBrowseInfo : _detail::UgcFilterInfo, _detail::UgcAuthorFilterInfo, _detail::UgcPageFilterInfo {
    UgcBrowseInfo(UgcType::Sort sort, UgcType::Order order, int page, int resultCount);
};

// src: PC_PDB_2019 0x14258fc40
UgcBrowseInfo::UgcBrowseInfo(UgcType::Sort sort, UgcType::Order order, int page, int resultCount)
    : UgcFilterInfo(), UgcAuthorFilterInfo(), UgcPageFilterInfo(sort, order, page, resultCount)
{
}
}
}   // namespace ns_bnet_UgcBrowseInfo_ctor

// @f4 0x14258fce0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcBrowseSelfInfo.h:54
namespace ns_bnet_UgcBrowseSelfInfo_ctor {
struct UgcBrowseSelfInfo
{
    char pad[0x1258];
    uint32_t m_sort;     // 0x1258
    uint32_t m_order;     // 0x125c
    uint32_t m_page;     // 0x1260
    uint32_t m_resultCount;     // 0x1264
};

void bnet_detail_UgcFilterInfo_ctor(UgcBrowseSelfInfo* self) throw();
UgcBrowseSelfInfo* bnet_UgcBrowseSelfInfo_ctor(UgcBrowseSelfInfo* self, uint32_t sort, uint32_t order, int page, int resultCount)
{
    bnet_detail_UgcFilterInfo_ctor(self);
    self->m_sort = sort;
    self->m_order = order;
    self->m_page = page;
    self->m_resultCount = resultCount;
    return self;
}
}   // namespace ns_bnet_UgcBrowseSelfInfo_ctor

// @f4 0x14258fd40  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcEditInfo.h:257
namespace ns_bnet_UgcEditInfo_ctor {
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    const char* bnet_LanguageEnumToString(int idx);
    void bnet_impl_detail_FixedString_Append_char_50(void* dst, const char* src) throw(...);
}

// The heap block of a string, freed when anything after it fails.
struct CharBlock : public std::_Container_base0
{
    void* ptr;
    void* cur;
    void* cap;

    CharBlock() : ptr(0), cur(0), cap(0) {}
    ~CharBlock();
};

template <size_t N>
struct FixedString {
    CharBlock block;
    uint64_t len;
    char buf[N];

    FixedString() : len(0) {
        buf[0] = 0;
        block._Orphan_all();
        block.cur = block.ptr;
    }

    FixedString(const char* s) : len(0) {
        buf[0] = 0;
        block._Orphan_all();
        block.cur = block.ptr;
        bnet_impl_detail_FixedString_Append_char_50(this, s);
    }

    ~FixedString();
};

template <size_t Bytes>
struct FixedVector {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[Bytes];

    FixedVector() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVector() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

namespace bnet {
struct UgcEditInfo {
    FixedString<0x80> m0;
    uint8_t bA0;
    FixedString<0x200> mA8;
    uint8_t b2C8;
    FixedVector<0xf00> m2D0;
    uint8_t b11F0;
    FixedString<0x38> m11F8;
    uint32_t dw1250;
    uint8_t b1254;
    FixedVector<0x300> m1258;
    uint8_t b1578;
    FixedVector<0xa00> m1580;
    uint8_t b1FA0;
    FixedVector<0x28> m1FA8;
    uint8_t b1FF0;
    FixedVector<0x28> m1FF8;
    uint8_t b2040;
    uint8_t pad2041;
    uint8_t b2042;

    UgcEditInfo();
};
}

// Initializes a UgcEditInfo instance with empty strings, vectors, and default flags.
// src: PC_PDB_2019 0x14258fd40
bnet::UgcEditInfo::UgcEditInfo()
    : m0(),
      bA0(0),
      mA8(),
      b2C8(0),
      m2D0(),
      b11F0(0),
      m11F8(bnet_LanguageEnumToString(2)),
      dw1250(0),
      b1254(0),
      m1258(),
      b1578(0),
      m1580(),
      b1FA0(0),
      m1FA8(),
      b1FF0(0),
      m1FF8(),
      b2040(0),
      b2042(0)
{
}
}   // namespace ns_bnet_UgcEditInfo_ctor

// @f4 0x14258fee0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcFilterInfo.h:137
namespace ns_bnet_detail_UgcFilterInfo_ctor {
// 0x14258fee0

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _detail {

// The heap block of a string, freed when anything after it fails.
struct CharBlock : public std::_Container_base0 {
    char* first;
    char* last;
    char* limit;

    CharBlock() : first(0), last(0), limit(0) {}
    ~CharBlock();
};

template <int N>
struct FixedText {
    CharBlock block;
    uint64_t length;
    char text[N];

    FixedText() : length(0) {
        text[0] = 0;
        block._Orphan_all();
        block.last = block.first;
    }
    ~FixedText();
};

struct CategoryList {
    void* first;
    void* last;
    void* limit;
    uint64_t length;
    uint8_t items[0xf00];

    CategoryList() : first(0), last(0), limit(0), length(0) {}
    ~CategoryList();
};

struct UgcFilterInfo {
    FixedText<256> first;
    CategoryList unk120;
    FixedText<128> second;
    FixedText<128> third;
    FixedText<10> fourth;
    FixedText<128> fifth;
    uint8_t unk1250;
    uint8_t unk1251;
    uint8_t unk1252;
    uint8_t unk1253;

    UgcFilterInfo();
};

    // src: PC_PDB_2019 0x14258fee0
UgcFilterInfo::UgcFilterInfo()
    : unk1251(0)
    , unk1253(0)
{
}

} // namespace _detail
} // namespace bnet
}   // namespace ns_bnet_detail_UgcFilterInfo_ctor

// @f4 0x142590050
namespace ns_BSPlatform_BSAsyncRequest_dtor_BSModsManager {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

namespace bnet { namespace _impl {

class AsyncOperation;
template <class T, class E> class Observable;

template <class T>
class Observer
{
public:
    ~Observer() { Release(); }
    void Release();
    void* pSubject;
};

} }

namespace bnet { enum BNetError { kNoError = 0 }; }

namespace BSPlatform {

enum BNetResult { kResultOk = 0 };

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase() {}
    virtual void Dispatch();

    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > observer;    // 0x08
    char pad10[0x30 - 0x10];
    BSFixedString name;                                                                                         // 0x30
    char pad38[8];
};

template <class F>
class __declspec(novtable) BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();

    F callback;                 // 0x40
};

// src: PC_PDB_2019 0x142590050
template <class F>
BSAsyncRequest<F>::~BSAsyncRequest()
{
}

template class BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >;

}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_BSModsManager

// @f4 0x1425900d0
namespace ns_BSPlatform_BSAsyncRequest_dtor_BSStringT {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_BSStringT (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425900d0)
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

void BSPlatform_BSAsyncRequest_dtor_BSStringT(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_BSStringT

// @f4 0x142590150
namespace ns_BSPlatform_BSAsyncRequest_dtor_BSTArray_BSUserContent {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_BSTArray_BSUserContent (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x142590150)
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

void BSPlatform_BSAsyncRequest_dtor_BSTArray_BSUserContent(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_BSTArray_BSUserContent

// @f4 0x1425901d0
namespace ns_BSPlatform_BSAsyncRequest_dtor_BSUserContent {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_BSUserContent (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425901d0)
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

void BSPlatform_BSAsyncRequest_dtor_BSUserContent(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_BSUserContent

// @f4 0x142590250
namespace ns_BSPlatform_BSAsyncRequest_dtor_char {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_char (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x142590250)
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

void BSPlatform_BSAsyncRequest_dtor_char(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_char

// @f4 0x1425902e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_10_16 {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425902e0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_10_16

// @f4 0x142590330  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_UgcContent {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590330
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_UgcContent

// @f4 0x142590380  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_dtor {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590380
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_bnet_UniquePtr_bnet_FileChunk_bnet_HttpResponseInfo_dtor

// @f4 0x1425903d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_UgcChunkUploadResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425903d0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_UgcChunkUploadResult

// @f4 0x142590420  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_dtor {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590420
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_bnet_UniquePtr_bnet_UgcContent_bnet_HttpResponseInfo_dtor

// @f4 0x142590470  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_UgcCreationResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590470
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_UgcCreationResult

// @f4 0x1425904c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_UgcListCategoriesResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425904c0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_UgcListCategoriesResult

// @f4 0x142590510  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_UgcPagedContentListResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590510
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_UgcPagedContentListResult

// @f4 0x142590560  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackBind_dtor_BSModsManager(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x142590570  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_10_16 {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590570
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_10_16

// @f4 0x1425905c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425905c0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager

// @f4 0x142590610  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_FileChunk_BSModsManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590610
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_FileChunk_BSModsManager

// @f4 0x142590660  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UgcChunkUploadResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590660
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UgcChunkUploadResult

// @f4 0x1425906b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UgcContent_BSModsManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425906b0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UgcContent_BSModsManager

// @f4 0x142590700  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UgcCreationResult_BSModsManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590700
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UgcCreationResult_BSModsManager

// @f4 0x142590750  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UgcListCategoriesResult_BSModsManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x142590750
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UgcListCategoriesResult_BSModsManager

// @f4 0x1425907a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_UgcPagedContentListResult_BSModsManager {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425907a0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_UgcPagedContentListResult_BSModsManager

// @f4 0x1425907f0
namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor {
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

void bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142590830
namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_dtor {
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

void bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_dtor(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142590870
namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor {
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

void bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425908b0
namespace ns_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_dtor {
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

void bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_dtor(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425908f0
namespace ns_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char_dtor {
// std::vector storage tidy with the module's allocator: when it owns a buffer, orphans its iterators, frees the
// buffer through the module's free hook and leaves the vector empty.

namespace std
{
	// The C++ runtime's container base as the game links it: _Orphan_all comes from the runtime DLL.
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* a_memory);  // free hook

struct HookedVector : std::_Container_base0
{
	void bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char_dtor();

	void* first;  // 00
	void* last;   // 08
	void* end;    // 10
};

void HookedVector::bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char_dtor()
{
	if (first) {
		_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(first);
		first = 0;
		last = 0;
		end = 0;
	}
}
}   // namespace ns_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142590930
namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor {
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

void bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142590970
namespace ns_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_dtor {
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

void bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_dtor(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_FixedString_96_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425909b0
namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor {
// src: MSVC STL RTTI / import table: _Container_base0::_Orphan_all is reached via the import address table.
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

// src: data reference in the executable (bnet_impl_detail_ToValue_ctor_helper): the global deallocator entry point.
typedef void (*Deallocator)(void*);
extern "C" extern Deallocator bnet_impl_detail_ToValue_ctor_helper;

// A three-pointer owning container.  src: field offsets in the disassembly.
struct Container : std::_Container_base0 {
    void* first;
    void* last;
    void* end;

    void bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor();
};

void Container::bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor() {
    if (first) {
        _Orphan_all();
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425909f0
namespace ns_bnet_impl_detail_FixedString_dtor_char_10 {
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

void bnet_impl_detail_FixedString_dtor_char_10(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_10

// @f4 0x142590a30
namespace ns_bnet_impl_detail_FixedString_dtor_char_256 {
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

void bnet_impl_detail_FixedString_dtor_char_256(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_256

// @f4 0x142590a70
namespace ns_bnet_impl_detail_FixedString_dtor_char_32 {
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

void bnet_impl_detail_FixedString_dtor_char_32(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_32

// @f4 0x142590ab0
namespace ns_bnet_impl_detail_FixedString_dtor_512_0 {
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

void bnet_impl_detail_FixedString_dtor_512_0(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_detail_FixedString_dtor_512_0

// @f4 0x142590af0
namespace ns_bnet_impl_detail_FixedString_dtor_char_50 {
namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

struct PointerVectorStorage : std::_Container_base0
{
    void* begin;
    void* end;
    void* capacityEnd;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// src: reasoned name; releases a vector allocation and resets its three storage pointers.
void ReleasePointerVectorStorage(PointerVectorStorage* vector)
{
    if (vector->begin) {
        vector->_Orphan_all();
        bnet_impl_detail_ToValue_ctor_helper(vector->begin);
        vector->begin = 0;
        vector->end = 0;
        vector->capacityEnd = 0;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_50

// @f4 0x142590b30
namespace ns_bnet_impl_detail_FixedString_dtor_char_64 {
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

void bnet_impl_detail_FixedString_dtor_char_64(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_64

// @f4 0x142590b70
namespace ns_bnet_impl_detail_FixedString_dtor_char_96 {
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

void bnet_impl_detail_FixedString_dtor_char_96(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_96

// @f4 0x142590bb0
namespace ns_bnet_impl_detail_FixedString_dtor_char_128 {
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

void bnet_impl_detail_FixedString_dtor_char_128(Vector3P* apThis)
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
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_128

// @f4 0x142590bf0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:138
namespace ns_bnet_impl_FixedVector_dtor_FixedString_16 {
// src: PC_PDB_2019 0x142590bf0
// bnet::_impl::FixedVector<FixedString<10>,16>::~FixedVector

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };
}

typedef std::_Container_base0 ContainerBase;

struct FixedStringElement;

void std_vector_Destroy_FixedString_10(void* apAllocator, FixedStringElement* apFirst, FixedStringElement* apLast);

struct StringVectorBase : ContainerBase
{
    FixedStringElement* pFirst;
    FixedStringElement* pLast;
    FixedStringElement* pEnd;

    void std_vector_clear_FixedString_10();

    ~StringVectorBase()
    {
        if (pFirst)
        {
            _Orphan_all();
            std_vector_Destroy_FixedString_10(this, pFirst, pLast);
            bnet_impl_detail_ToValue_ctor_helper(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

struct FixedStringVector : StringVectorBase
{
    uint64_t m_size;
    unsigned char m_buffer[768];

    void bnet_impl_FixedVector_ClearStaticBuffer_10_16();

    ~FixedStringVector();
};

FixedStringVector::~FixedStringVector()
{
    if (pFirst == pLast)
        bnet_impl_FixedVector_ClearStaticBuffer_10_16();
    else
        std_vector_clear_FixedString_10();
    m_size = 0;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_FixedString_16

// @f4 0x142590c70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:138
namespace ns_bnet_impl_FixedVector_dtor_32_16 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct HeapVector;
void bnet_impl_FixedVector_ClearStaticBuffer_32_16(HeapVector* container);
void std_vector_clear_FixedString_32(HeapVector* container);
void std_vector_Destroy_FixedString_32(HeapVector* container, void* begin, void* end);

// The heap part of the vector: it frees its block when it goes away.
struct HeapVector : std::_Container_base0
{
    ~HeapVector()
    {
        if (m_begin)
        {
            _Orphan_all();
            std_vector_Destroy_FixedString_32(this, m_begin, m_end);
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
            m_begin = 0;
            m_end = 0;
            m_limit = 0;
        }
    }

    void* m_begin;
    void* m_end;
    void* m_limit;
};

struct Container
{
    __forceinline ~Container()
    {
        if (heap.m_begin == heap.m_end)
            bnet_impl_FixedVector_ClearStaticBuffer_32_16(&heap);
        else
            std_vector_clear_FixedString_32(&heap);
        size = 0;
    }

    HeapVector heap;
    unsigned __int64 size;
};

void bnet_impl_FixedVector_dtor_FixedString_32(Container* container)
{
    container->~Container();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_32_16

// @f4 0x142590cf0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:138
namespace ns_bnet_impl_FixedVector_dtor_64_40 {
// src: PC_PDB_2019 0x142590cf0

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem;
void DestroyRange(void* alloc, Elem* first, Elem* last);

namespace std {

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class T, class Alloc>
class vector : public _Container_base0 {
public:
    T* first;
    T* last;
    T* end;

    void clear();

    ~vector() {
        if (first) {
            _Orphan_all();
            DestroyRange(
                this,
                reinterpret_cast<Elem*>(first),
                reinterpret_cast<Elem*>(last));
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

template <size_t N, int A, int B, class Alloc>
class FixedString {
public:
    uint8_t storage[0x60];
};

template <class T, size_t N, int A, class Alloc>
class FixedVector : public std::vector<T, Alloc> {
private:
    size_t m_size;

    void ClearStaticBuffer();

public:
    ~FixedVector();
};

template <>
FixedVector<
    FixedString<64, 1, 1, StdAllocator<char>>,
    40,
    1,
    StdAllocator<FixedString<64, 1, 1, StdAllocator<char>>>>::~FixedVector() {
    if (this->first == this->last) {
        ClearStaticBuffer();
    } else {
        this->clear();
    }
    m_size = 0;
}

}
}
}   // namespace ns_bnet_impl_FixedVector_dtor_64_40

// @f4 0x142590d70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:138
namespace ns_bnet_impl_FixedVector_dtor_128_16 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct HeapVector;
void bnet_impl_FixedVector_ClearStaticBuffer_128_16(HeapVector* container);
void std_vector_clear_FixedString_128(HeapVector* container);
void std_vector_Destroy_FixedString_128(HeapVector* container, void* begin, void* end);

// The heap part of the vector: it frees its block when it goes away.
struct HeapVector : std::_Container_base0
{
    ~HeapVector()
    {
        if (m_begin)
        {
            _Orphan_all();
            std_vector_Destroy_FixedString_128(this, m_begin, m_end);
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
            m_begin = 0;
            m_end = 0;
            m_limit = 0;
        }
    }

    void* m_begin;
    void* m_end;
    void* m_limit;
};

struct Container
{
    __forceinline ~Container()
    {
        if (heap.m_begin == heap.m_end)
            bnet_impl_FixedVector_ClearStaticBuffer_128_16(&heap);
        else
            std_vector_clear_FixedString_128(&heap);
        size = 0;
    }

    HeapVector heap;
    unsigned __int64 size;
};

void bnet_impl_FixedVector_dtor_FixedString_128(Container* container)
{
    container->~Container();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_128_16

// @f4 0x142590df0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:138
namespace ns_bnet_impl_FixedVector_dtor_Platform_10 {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet
{
enum Platform { Platform_None = 0 };

namespace _impl
{
template <class T> struct StdAllocator { };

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

template <class T, int N, int InlineCapacity, class Allocator>
struct FixedVector
{
    HeapVector<T> m_heap;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];

    ~FixedVector();
};
} // namespace _impl
} // namespace bnet

// src: PC_PDB_2019 0x142590df0
bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> >::~FixedVector()
{
    if (m_heap.m_begin != m_heap.m_end)
    {
        m_heap._Orphan_all();
        m_heap.m_end = m_heap.m_begin;
    }
    m_size = 0;
}

}   // namespace ns_bnet_impl_FixedVector_dtor_Platform_10

// @f4 0x142590e60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/pattern/Observer.h:83
void bnet_impl_Observer_Release();

void bnet_impl_Observer_dtor(void)
{
    bnet_impl_Observer_Release();
    return;
}

// @f4 0x142590e70
namespace ns_bnet_Optional_bool_1_dtor {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void bnet_Optional_bool_1_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_bool_1_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_Optional_bool_1_dtor

// @f4 0x142590e80  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:166
namespace ns_bnet_detail_Optional_bool_dtor {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void bnet_detail_Optional_bool_dtor();
};

// Clears the flag if it is set.
void Object::bnet_detail_Optional_bool_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_detail_Optional_bool_dtor

// @f4 0x142590e90  sdk/bethesdanet/bnet-sdk-cpp/include/impl/thread/ScopedMutex.h:25
struct Inner
{
    char pad00[0x10];
    char member[0x8];           // 0x10
};

struct Holder
{
    Inner* inner;     // 0x00
};

void bnet_impl_Mutex_unlock(void* member);

// Runs bnet_impl_Mutex_unlock on the held object's member at 0x10, when there is one.
void bnet_impl_ScopedMutex_bnet_impl_SharedMutex_dtor(Holder* holder)
{
    if (holder->inner)
        bnet_impl_Mutex_unlock(holder->inner->member);
}

// @f4 0x142590eb0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142590ef0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142590f30  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142590f70  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142590fb0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142590ff0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591030  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcContent_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591070  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcCreationResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425910b0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425910f0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591130  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_bnet_std_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591170  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_10_16_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425911b0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcContent_25_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425911f0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_FileChunk_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591230  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcChunkUploadResult_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591270  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcContent_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425912b0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcCreationResult_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425912f0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcListCategoriesResult_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591330  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_UgcPagedContentListResult_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591370  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_FixedVector_UgcContent(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425913b0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_FileChunk_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425913f0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_UgcChunkUploadResult_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591430  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_UgcContent_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142591470  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_UgcCreationResult_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425914b0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_UgcListCategoriesResult_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425914f0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_UgcPagedContentListResult_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425915e0  VC/Memory:1398
namespace ns_std_unique_ptr_dtor_BSDownloadRequest {
struct std_auto_ptr_Json_CharReader_dtor_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void std_auto_ptr_Json_CharReader_dtor_VirtualMethod(void* rdx, int32_t edx);

extern "C" void std_unique_ptr_dtor_BSDownloadRequest(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        std_auto_ptr_Json_CharReader_dtor_VirtualTable* vtable = *(std_auto_ptr_Json_CharReader_dtor_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace ns_std_unique_ptr_dtor_BSDownloadRequest

// @f4 0x142591600  VC/Memory:1398
namespace ns_std_unique_ptr_dtor_BSSystemFileStorage {
struct std_auto_ptr_Json_CharReader_dtor_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void std_auto_ptr_Json_CharReader_dtor_VirtualMethod(void* rdx, int32_t edx);

extern "C" void std_unique_ptr_dtor_BSSystemFileStorage(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        std_auto_ptr_Json_CharReader_dtor_VirtualTable* vtable = *(std_auto_ptr_Json_CharReader_dtor_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace ns_std_unique_ptr_dtor_BSSystemFileStorage

// @f4 0x142591620  VC/Memory:1398
namespace ns_std_unique_ptr_dtor_BSUploadRequest {
struct std_auto_ptr_Json_CharReader_dtor_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void std_auto_ptr_Json_CharReader_dtor_VirtualMethod(void* rdx, int32_t edx);

extern "C" void std_unique_ptr_dtor_BSUploadRequest(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        std_auto_ptr_Json_CharReader_dtor_VirtualTable* vtable = *(std_auto_ptr_Json_CharReader_dtor_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}
}   // namespace ns_std_unique_ptr_dtor_BSUploadRequest

// @f4 0x142591640  VC/vector:899
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager {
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

void std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager(Vector3P* apThis)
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
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager

// @f4 0x142591680  VC/vector:899
namespace ns_std_vector_dtor_FixedString_10 {
extern "C" void std_vector_Destroy_FixedString_10(void* self, void* ptr, void* end);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_dtor_FixedString_10(Container* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        std_vector_Destroy_FixedString_10(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_FixedString_10

// @f4 0x1425916c0  VC/vector:899
namespace ns_std_vector_dtor_FixedString_32 {
extern "C" void std_vector_Destroy_FixedString_32(void* self, void* ptr, void* end);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_dtor_FixedString_32(Container* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        std_vector_Destroy_FixedString_32(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_FixedString_32

// @f4 0x142591700  VC/vector:899
namespace ns_std_vector_dtor_FixedString_64 {
extern "C" {
void std_vector_Destroy_FixedString_64(void* self, void* begin, void* end);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Container : std::_Container_base0 {
    void* first;
    void* last;
    void* limit;
};

// std_vector_dtor_FixedString_64: destroy the elements and free the block.
void std_vector_dtor_FixedString_64(Container* self)
{
    if (self->first) {
        self->_Orphan_all();
        std_vector_Destroy_FixedString_64(self, self->first, self->last);
        void* p = self->first;
        bnet_impl_detail_ToValue_ctor_helper(p);
        self->first = nullptr;
        self->last = nullptr;
        self->limit = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_FixedString_64

// @f4 0x142591740  VC/vector:899
namespace ns_std_vector_dtor_FixedString_128 {
extern "C" void std_vector_Destroy_FixedString_128(void* self, void* ptr, void* end);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_dtor_FixedString_128(Container* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        std_vector_Destroy_FixedString_128(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_FixedString_128

// @f4 0x142591780  VC/vector:899
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_dtor {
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

void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_dtor(Vector3P* apThis)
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
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_dtor

// @f4 0x1425917c0
namespace ns_bnet_AsyncOperationProxy_dtor {
// src: PC_PDB_2019 0x1425917c0
namespace bnet
{
    enum BNetError : int;

    namespace _impl
    {
        class AsyncOperation;

        template <class Operation, class Error>
        class Observable;

        template <class Subject>
        class Observer
        {
        public:
            void Release();

        private:
            // src: reasoned from the observer's size and subscription lifetime
            Subject* m_subject;
            Observer* m_previous;
            Observer* m_next;
        };
    }

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > m_observer;
        unsigned __int64 m_operationId;
    };

    // src: PC_PDB_2019 0x1425917c0
    AsyncOperationProxy::~AsyncOperationProxy()
    {
        m_observer.Release();
    }
}
}   // namespace ns_bnet_AsyncOperationProxy_dtor

// @f4 0x142591810  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcAuthorFilterInfo.h:36
namespace ns_bnet_detail_UgcAuthorFilterInfo_dtor {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct UgcAuthorFilterInfo : std::_Container_base0
{
	void* m_authorName_m_dynamicBuffer__Myfirst;
	void* m_authorName_m_dynamicBuffer__Mylast;
	void* m_authorName_m_dynamicBuffer__Myend;
};

void bnet_detail_UgcAuthorFilterInfo_dtor(UgcAuthorFilterInfo* apThis)
{
	if (apThis->m_authorName_m_dynamicBuffer__Myfirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->m_authorName_m_dynamicBuffer__Myfirst);
		apThis->m_authorName_m_dynamicBuffer__Myfirst = 0;
		apThis->m_authorName_m_dynamicBuffer__Mylast = 0;
		apThis->m_authorName_m_dynamicBuffer__Myend = 0;
	}
}
}   // namespace ns_bnet_detail_UgcAuthorFilterInfo_dtor

// @f4 0x142591850
namespace ns_bnet_UgcBrowseInfo_dtor {
extern void (__cdecl* bnet_impl_detail_ToValue_ctor_helper)(void* pBlock);

namespace std {

// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};

}  // namespace std

namespace bnet {
namespace _detail {

// src: PDB 1.10.155
class UgcFilterInfo
{
protected:
    ~UgcFilterInfo();

private:
    unsigned char _fields[0x1258];
};

}  // namespace _detail

namespace _impl {

// src: PDB 1.10.155
struct DynamicBuffer : std::_Container_base0
{
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

}  // namespace _impl

// src: PC_PDB_2019 0x142591850
class UgcBrowseInfo : public _detail::UgcFilterInfo
{
public:
    ~UgcBrowseInfo();

private:
    _impl::DynamicBuffer _authorName;
};

}  // namespace bnet

// src: PC_PDB_2019 0x142591850
bnet::UgcBrowseInfo::~UgcBrowseInfo()
{
    _impl::DynamicBuffer* authorName = &_authorName;
    if (authorName->_Myfirst != nullptr)
    {
        authorName->_Orphan_all();
        bnet_impl_detail_ToValue_ctor_helper(authorName->_Myfirst);
        authorName->_Myfirst = nullptr;
        authorName->_Mylast = nullptr;
        authorName->_Myend = nullptr;
    }
}
}   // namespace ns_bnet_UgcBrowseInfo_dtor

// @f4 0x1425918b0
void bnet_detail_UgcFilterInfo_dtor();

void bnet_UgcBrowseSelfInfo_dtor(void)
{
    bnet_detail_UgcFilterInfo_dtor();
    return;
}

// @f4 0x1425918c0
namespace ns_bnet_UgcCreationInfo_dtor {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
extern const char str_HasData[], str_Optional_did_not_have_valid_data_fix_the[], str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s[];
// The assertion passes four arguments and tests the returned byte.
extern bool bnet_impl_OnAssertFail(const char *condition, const char *message, const char *file, int line);

namespace bnet {
enum Platform : int;

namespace _impl {
template<class T> class StdAllocator;

template<class T, class A>
class DynamicBuffer : public std::_Container_base0 {
    T *first;
    T *last;
    T *limit;

public:
    void clear() {
        if (first != last) {
            _Orphan_all();
            last = first;
        }
    }
    ~DynamicBuffer() throw() { // Q14: Nonthrowing cleanup preserves zero reuse in the next member.
        if (first) {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};

namespace _detail {
template<class T, size_t N, bool Dynamic, bool Truncate, class A>
class FixedString {
    DynamicBuffer<T, A> m_dynamicBuffer;
    size_t m_length;
    T m_buffer[N];
};
}

template<size_t N, bool Dynamic = true, bool Truncate = true, class A = StdAllocator<char> >
class FixedString : public _detail::FixedString<char, N, Dynamic, Truncate, A> {};

template<class T, size_t N, bool Dynamic = true, class A = StdAllocator<T> >
class FixedVector : public DynamicBuffer<T, A> {
    size_t m_size;
    unsigned char m_buffer[N * sizeof(T)];
public:
    ~FixedVector();
};

template<> inline FixedVector<Platform, 10>::~FixedVector() {
    clear();
    m_size = 0;
}
}

namespace detail {
template<class T> class Optional {
    unsigned char m_data[sizeof(T)];
    bool m_hasData;
    bool HasData() const { return m_hasData; }

    __forceinline const T &GetRefData() const {
        if (!HasData() && bnet_impl_OnAssertFail(str_HasData, str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 327))
            __debugbreak();
        return *m_data;
    }
    __forceinline T &GetRefData() {
        if (!HasData() && bnet_impl_OnAssertFail(str_HasData, str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 322))
            __debugbreak();
        return const_cast<T &>(static_cast<const Optional &>(*this).GetRefData());
    }
    __forceinline void DestroyData() {
        if (!HasData() && bnet_impl_OnAssertFail(str_HasData, str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 342))
            __debugbreak();
        GetRefData().~T();
        m_hasData = false;
    }
public:
    ~Optional() {
        if (HasData())
            DestroyData();
    }
};
}

template<class T, bool Copyable = true> class Optional : public detail::Optional<T> {};

class UgcCreationInfo {
    _impl::FixedString<128> m_title;
    _impl::FixedString<512, true, false> m_description;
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
    Optional<bool> m_wip;
    Optional<bool> m_cc_isCreationClubContent;
    Optional<bool> m_isBundle;
    _impl::FixedString<96> m_cc_authorEmail;
public:
    ~UgcCreationInfo();
};

// src: PC_PDB_2019 0x1425918c0
UgcCreationInfo::~UgcCreationInfo() {}
}
}   // namespace ns_bnet_UgcCreationInfo_dtor

// @f4 0x142591ba0
#pragma push_macro("BNET_ASSERT")
namespace ns_bnet_UgcEditInfo_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);
extern const char str_Optional_did_not_have_valid_data_fix_the[];   // assert message: "Optional did not have valid data, fix the implementation!"
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s[];   // assert source file path (Optional.h)
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* file, int line);

#define BNET_ASSERT(expr, line) if (!(expr)) { if (bnet_impl_OnAssertFail(#expr, str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, line)) __debugbreak(); }

namespace bnet { namespace _impl {
    template <class T> class StdAllocator {
    public:
        void deallocate(T* block, unsigned __int64) { bnet_impl_detail_ToValue_ctor_helper(block); }
    };
}}

namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };

    template <class T, class A> class vector : public _Container_base0 {
    public:
        ~vector() { _Tidy(); }
        void clear()
        {
            if (_Myfirst != _Mylast) {
                _Orphan_all();
                _Mylast = _Myfirst;
            }
        }
    private:
        void _Tidy()
        {
            if (_Myfirst != 0) {
                _Orphan_all();
                A().deallocate(_Myfirst, _Myend - _Myfirst);
                _Myfirst = 0;
                _Mylast = 0;
                _Myend = 0;
            }
        }
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

namespace bnet {
    enum Platform {};

    namespace _impl {
        template <int N, bool B1, bool B2, class A>
        class FixedString {
            std::vector<char, A> m_heap;
            unsigned __int64 m_size;
            char m_storage[N];
        };

        template <class T, int N, bool B, class A>
        class FixedVector : private std::vector<T, A> {
        public:
            ~FixedVector();
        private:
            unsigned __int64 m_size;
            T m_storage[N];
        };

        template <>
        inline FixedVector<Platform, 10, true, StdAllocator<Platform> >::~FixedVector()
        {
            this->clear();
            m_size = 0;
        }
    }

    template <class T, bool B>
    class Optional {
    public:
        ~Optional() { if (HasData()) Reset(); }
        bool HasData() const { return m_hasData; }
        T& Get() { BNET_ASSERT(HasData(), 0x147); return m_value; }
        void Reset()
        {
            BNET_ASSERT(HasData(), 0x147);
            BNET_ASSERT(HasData(), 0x142);
            Get();
            m_hasData = false;
        }
    private:
        T m_value;
        bool m_hasData;
    };

    class UgcEditInfo {
    public:
        ~UgcEditInfo();
    private:
        typedef _impl::StdAllocator<char> CharAlloc;
        _impl::FixedString<128, true, true, CharAlloc> m_title;
        bool m_titleSet;
        _impl::FixedString<512, true, false, CharAlloc> m_description;
        bool m_descriptionSet;
        _impl::FixedVector<_impl::FixedString<64, true, true, CharAlloc>, 40, true, _impl::StdAllocator<_impl::FixedString<64, true, true, CharAlloc> > > m_categories;
        bool m_categoriesSet;
        _impl::FixedString<50, true, true, CharAlloc> m_language;
        bool m_languageSet;
        bool m_isPublic;
        bool m_isPublicSet;
        bool m_isPublished;
        bool m_isPublishedSet;
        _impl::FixedVector<_impl::FixedString<10, true, true, CharAlloc>, 16, true, _impl::StdAllocator<_impl::FixedString<10, true, true, CharAlloc> > > m_requiredMods;
        bool m_requiredModsSet;
        _impl::FixedVector<_impl::FixedString<128, true, true, CharAlloc>, 16, true, _impl::StdAllocator<_impl::FixedString<128, true, true, CharAlloc> > > m_requiredDlc;
        bool m_requiredDlcSet;
        _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform> > m_publicPlatforms;
        bool m_publicPlatformsSet;
        _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform> > m_privatePlatforms;
        bool m_privatePlatformsSet;
        Optional<bool, true> m_wip;
    };
}

// src: PC_PDB_2019 0x142591ba0
bnet::UgcEditInfo::~UgcEditInfo()
{
}
}   // namespace ns_bnet_UgcEditInfo_dtor
#pragma pop_macro("BNET_ASSERT")

// @f4 0x142591d80  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcFilterInfo.h:118
namespace ns_bnet_detail_UgcFilterInfo_dtor {
extern bool bnet_impl_OnAssertFail(const char* expression, const char* function, const char* file, int line);
extern "C" const char str_Optional_did_not_have_valid_data_fix_the[];
extern "C" const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s[];
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern "C" void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(std::_Container_base0*);

namespace bnet
{
namespace _impl
{
// src: PC_PDB_2019 0x14258a790
template <class T>
class StdAllocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    void deallocate(T* buffer, size_t)
    {
        bnet_impl_detail_ToValue_ctor_helper(buffer);
    }
};

// src: reasoned from heap buffer ownership and iterator cleanup
template <class T, class Allocator>
class OverflowBuffer : private std::_Container_base0
{
public:
    ~OverflowBuffer()
    {
        if (m_begin != nullptr)
        {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            Allocator().deallocate(m_begin, m_capacityEnd - m_begin);
            m_begin = nullptr;
            m_end = nullptr;
            m_capacityEnd = nullptr;
        }
    }

private:
    T* m_begin;
    T* m_end;
    T* m_capacityEnd;
};

// src: PC_PDB_2019 0x14258e040
template <size_t Capacity, bool NullTerminate, bool AllowOverflow, class Allocator>
class FixedString
{
    OverflowBuffer<char, Allocator> m_dynamicBuffer;
    size_t m_size;
    char m_staticBuffer[Capacity];
};

// src: PC_PDB_2019 0x142590cf0
template <class T, size_t Capacity, bool AllowOverflow, class Allocator>
class FixedVector
{
public:
    ~FixedVector();

private:
    std::vector<T, Allocator> m_dynamicBuffer;
    size_t m_size;
    typename std::aligned_storage<sizeof(T) * Capacity, __alignof(T)>::type m_staticBuffer;
};
}

namespace detail
{
// src: PC_PDB_2019 0x142596590
template <class T>
class Optional
{
public:
    ~Optional()
    {
        if (HasData())
        {
            ValidateAccess();
            GetRefData().~T();
            m_hasData = false;
        }
    }

private:
    bool HasData() const
    {
        return m_hasData;
    }

    void ValidateAccess() const
    {
        if (!HasData() && bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 322))
            __debugbreak();
    }

    T& GetRefData()
    {
        ValidateAccess();
        if (!HasData() && bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 327))
            __debugbreak();

        return m_data;
    }

    T m_data;
    bool m_hasData;
};
}

// src: PC_PDB_2019 0x142591d80
template <class T, bool Enabled>
class Optional : public detail::Optional<T>
{
};

namespace _detail
{
// src: PC_PDB_2019 0x142591d80
class UgcFilterInfo
{
protected:
    ~UgcFilterInfo();

private:
    typedef _impl::StdAllocator<char> CharAllocator;
    typedef _impl::FixedString<64, true, true, CharAllocator> Category;
    typedef _impl::FixedString<128, true, true, CharAllocator> ContentString;

    _impl::FixedString<256, true, true, CharAllocator> m_searchText;
    _impl::FixedVector<Category, 40, true, _impl::StdAllocator<Category>> m_categories;
    ContentString m_contentName;
    ContentString m_franchise;
    _impl::FixedString<10, true, true, CharAllocator> m_platform;
    ContentString m_product;
    Optional<bool, true> m_creationClubContent;
    Optional<bool, true> m_creationClubStudioMods;
};
}
}

// src: PC_PDB_2019 0x142591d80
bnet::_detail::UgcFilterInfo::~UgcFilterInfo()
{
}
}   // namespace ns_bnet_detail_UgcFilterInfo_dtor

// @f4 0x142591f70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:78
namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_operator_assign_BSModsManager {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}
extern "C" void bnet_impl_detail_FixedString_Append_char_10(void* dst, const char* s);
struct Str : std::_Container_base0 {
    char* ptr;
    char* unk8;
    size_t cap;
    size_t len;
    char buf[16];
    Str(const char* s);
};
Str::Str(const char* s) {
    len = 0;
    buf[0] = 0;
    _Orphan_all();
    unk8 = ptr;
    bnet_impl_detail_FixedString_Append_char_10(this, s);
}
}   // namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_operator_assign_BSModsManager

// @f4 0x142591fc0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:78
namespace ns_bnet_impl_FixedString_operator_assign_256_1 {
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

	ByteBuffer& bnet_impl_FixedString_operator_assign_256_1(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_256(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_256); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_FixedString_operator_assign_256_1(const char* ptr)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_256(ptr);
	return *this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_256_1

// @f4 0x142592010  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:78
namespace ns_bnet_impl_FixedString_operator_assign_512_BSModsManager {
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

	ByteBuffer& bnet_impl_FixedString_operator_assign_512_1_0(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_512_1_0(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_512_1_0); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_FixedString_operator_assign_512_1_0(const char* ptr)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_512_1_0(ptr);
	return *this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_512_BSModsManager
