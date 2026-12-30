#define _VARIADIC_MAX 10
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "f4_common.h"
#include <chrono>
#include <functional>
#include <new>

// This build imports the container iterator invalidation routine.
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void *);
namespace bnet {
enum BNetError : __int64 {};
class HttpResponseInfo;
template <size_t N> struct EditString : std::_Container_base0 {
  char *first, *last, *end;
  size_t length;
  char buffer[N];
  void clear() {
    length = 0;
    buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
    last = first;
  }
};
enum Platform : int;
template <class T> class UniquePtr;

struct OptionalBool {
  bool value, present;
};

class UgcContent;
namespace _impl {
template <class T> class StdAllocator;
template <class T, int Count, int Grow, class Alloc> class FixedVector;
} // namespace _impl
typedef _impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent>>
    Contents;
namespace _detail {
class UgcFilterInfo {
public:
  UgcFilterInfo();

protected:
  ~UgcFilterInfo();

public:
  char m_searchFields[4480];
  EditString<10> m_platform;
  EditString<128> m_product;
  OptionalBool m_creationClubContent, m_creationClubStudioMods;
};
} // namespace _detail
} // namespace bnet
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct CharStorage : std::_Container_base0 {
  char *first, *last, *end;
  CharStorage() : first(0), last(0), end(0) {}
  ~CharStorage() {
    if (first) {
      imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
      bnet_impl_detail_ToValue_ctor_helper(first);
      first = 0;
      last = 0;
      end = 0;
    }
  }
};
struct AuthorName : CharStorage {
  size_t length;
  char buffer[64];
  AuthorName() : length(0) {
    buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
    last = first;
  }
};
struct ContentFilter : bnet::_detail::UgcFilterInfo {
  AuthorName author;
  int sort, order, page, count;
  __forceinline ContentFilter(int key, int direction, int firstPage,
                              int pageSize)
      : sort(key), order(direction), page(firstPage), count(pageSize) {}
};
extern int BSPlatform_GetBDKSortOrder(int);
extern int BSPlatform_GetBDKSortType(int);
extern int bnet_GetCurrentPlatform();
extern const char *bnet_PlatformEnumToString(int);
extern void bnet_impl_detail_FixedString_Append_char_10(void *, const char *);
extern void bnet_impl_detail_FixedString_Append_char_128(void *, const char *);
extern bool &bnet_detail_Optional_bool_GetRefData_BSModsManager(bnet::OptionalBool *);
extern const char *BSPlatform_GetProductName();
struct CreationCallback;
namespace BSPlatform {
enum BNetResult {};
class BSCreation;
typedef std::function<void(BNetResult, uint64_t,
                           const BSTArray<BSCreation, BSTArrayHeapAllocator> &)>
    Completion;
struct SearchText {
  char *text;
  unsigned short length, capacity;
  SearchText() : text(0), length(0), capacity(0) {}
};
struct BSSearchParams {
  int iPage, iCount, eSearchOrder;
  SearchText sSearchText, sSearchAuthor;
  BSTArray<SearchText, BSTArrayHeapAllocator> Categories;
  BSSearchParams() : iPage(1), iCount(500), eSearchOrder(0) {}
  ~BSSearchParams();
};
typedef BSTArray<unsigned, BSTArrayHeapAllocator> Entitlements;
class BSBethesdaPlatform {
public:
  char initializationData[10];
  bool initialized;
};
struct Operation;
extern void bnet_impl_Observer_Release(Operation *);
extern void bnet_AsyncOperationProxy_ctor(Operation *, const Operation *);
struct Operation {
  void *observer[3];
  uint64_t id;
  Operation(const Operation &o) { bnet_AsyncOperationProxy_ctor(this, &o); }
  ~Operation() { bnet_impl_Observer_Release(this); }
};
class BSAsyncRequestBase {
public:
  __forceinline static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  virtual ~BSAsyncRequestBase();
  Operation operation;
  int64_t startTime;
  BSFixedString name;
  unsigned state;
  BSAsyncRequestBase(const Operation &asyncProxy)
      : operation(asyncProxy), startTime(0), state(0) {
    startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
  BSAsyncRequest(const Operation &asyncProxy, Callback &&fn)
      : BSAsyncRequestBase(asyncProxy), callback(std::move(fn)) {}
};
class BSCreationClubManager {
public:
  BSBethesdaPlatform *pParent;

  uint64_t GetCreationsListFromVccsEntitlementsAsync(const Entitlements &,
                                                     Completion);

private:
  friend struct ::CreationCallback;
  void OnGetCreationsListFromVccsEntitlements(
      uint64_t, bnet::UniquePtr<bnet::Contents> &&, bnet::BNetError,
      const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(BSBethesdaPlatform *, uint64_t, BSAsyncRequestBase *);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t, const char *);
extern void *bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager[];
extern void *bnet_BaseCallback_vftable[];
extern void *bnet_Callback_vftable_UgcContent_25[];
struct FixedMessage {
  size_t length;
  char text[0x208];
  FixedMessage() : length(0) { text[0] = 0; }
};
struct FixedDetail {
  size_t length;
  char text[0x200];
  FixedDetail() : length(0) { text[0] = 0; }
};
struct CallbackBase {
  void **vtable;
  uint64_t id;
  bool active;
  void *response;
  void (*release)(void *);
  void *userData;
  int result, status;
  void *responseMetadata;
  FixedMessage message;
  FixedDetail detail;
  CallbackBase()
      : id(-1), active(false), response(0), release(0), userData(0), result(-1),
        status(-1) {}
  __forceinline ~CallbackBase() {
    vtable = bnet_Callback_vftable_UgcContent_25;
    if (release)
      release(response);
    response = 0;
    vtable = bnet_BaseCallback_vftable;
  }
};
struct CreationCallback : CallbackBase {
  BSCreationClubManager *manager;
  void (BSCreationClubManager::*onCreate)(uint64_t,
                                          bnet::UniquePtr<bnet::Contents> &&,
                                          bnet::BNetError,
                                          const bnet::HttpResponseInfo &);
  __forceinline CreationCallback(BSCreationClubManager *self) {
    vtable = bnet_CallbackBind_vftable_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSCreationClubManager;
    manager = self;
    onCreate = &BSCreationClubManager::OnGetCreationsListFromVccsEntitlements;
  }
};

struct IdSpan {
  const uint64_t *data;
  size_t count;
};
extern Operation bnet_Ugc_ListContentByVccsEntitlementIds(const IdSpan &, const ContentFilter &,
                               const CreationCallback &);
extern const char str_bnet_Ugc_ListContentByVccsEntitlementIds[];
struct EntitlementIterator {
  const unsigned *current;
  const unsigned &operator*() const { return *current; }
  bool operator!=(const EntitlementIterator &rhs) const {
    return current != rhs.current;
  }
  EntitlementIterator &operator++() {
    ++current;
    return *this;
  }
  EntitlementIterator() {}
  EntitlementIterator(const EntitlementIterator &other)
      : current(other.current) {}
  ~EntitlementIterator() {}
};
struct EntitlementRange : Entitlements {
  EntitlementIterator BSTArray_unsigned_int_BSTArrayHeapAllocator_begin() const;
  EntitlementIterator BSTArray_unsigned_int_BSTArrayHeapAllocator_end() const;
};
struct ExpandedIds : BSTArray<uint64_t, BSTArrayHeapAllocator> {
  __forceinline explicit ExpandedIds(unsigned count) {
    InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), count,
                   sizeof(uint64_t));
  }
  __forceinline void append(unsigned id) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(uint64_t));
    new (static_cast<uint64_t *>(data) + index) uint64_t(id);
  }
  __forceinline ~ExpandedIds() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
// src: PC_PDB_2019 0x1425c6a00
uint64_t BSCreationClubManager::GetCreationsListFromVccsEntitlementsAsync(
    const Entitlements &arEntitlementIdList, Completion aCallback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->initialized && arEntitlementIdList.size > 0) {
    BSSearchParams searchParams;
    int count = searchParams.iCount, page = searchParams.iPage;
    int order = searchParams.eSearchOrder;
    ContentFilter browseInfo(BSPlatform_GetBDKSortType(order), BSPlatform_GetBDKSortOrder(order), page,
                             count);
    const char *platform = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
    browseInfo.m_platform.clear();
    bnet_impl_detail_FixedString_Append_char_10(&browseInfo.m_platform, platform);
    const char *currency = BSPlatform_GetProductName();
    browseInfo.m_product.clear();
    bnet_impl_detail_FixedString_Append_char_128(&browseInfo.m_product, currency);
    if (browseInfo.m_creationClubContent.present)
      bnet_detail_Optional_bool_GetRefData_BSModsManager(&browseInfo.m_creationClubContent) = true;
    else {
      browseInfo.m_creationClubContent.value = true;
      browseInfo.m_creationClubContent.present = true;
    }
    ExpandedIds entitlementIdList(arEntitlementIdList.size);
    {
      const EntitlementRange &range =
          static_cast<const EntitlementRange &>(arEntitlementIdList);
      EntitlementIterator cursor, end;
      {
        EntitlementIterator first = range.BSTArray_unsigned_int_BSTArrayHeapAllocator_begin();
        {
          EntitlementIterator last = range.BSTArray_unsigned_int_BSTArrayHeapAllocator_end();
          end = last;
        }
        cursor = first;
      }
      for (; cursor != end; ++cursor)
        entitlementIdList.append(*cursor);
    }
    IdSpan entitlementIdListView = {
        static_cast<const uint64_t *>(entitlementIdList.data),
        entitlementIdList.size};
    Operation asyncProxy = bnet_Ugc_ListContentByVccsEntitlementIds(entitlementIdListView, browseInfo,
                                         CreationCallback(this));
    id = asyncProxy.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(asyncProxy, std::move(aCallback));
      BSPlatform_BSBethesdaPlatform_AddRequest(pParent, id, request);
      BSPlatform_BSBNetLogger_SubmitRequestForLogging(id, str_bnet_Ugc_ListContentByVccsEntitlementIds);
    }
  }
  return id;
}
