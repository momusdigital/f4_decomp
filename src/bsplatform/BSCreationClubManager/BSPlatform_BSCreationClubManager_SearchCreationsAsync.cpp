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

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);

struct CreationString {
  char *text;
  unsigned short length, capacity;
  const char *c_str() const { return text ? text : ""; }
};

struct CategoryIterator {
  CreationString *current;
  ~CategoryIterator() {}
  CategoryIterator(const CategoryIterator &other) : current(other.current) {}
};
class Categories : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  // The category array uses the same one-pointer iterator return as the other
  // array instantiations.
  CategoryIterator BSTArray_begin_MainMenu_ModManager();
  CategoryIterator BSTArray_end_MainMenu_ModManager();
  __forceinline ~Categories() {
    if (data) {
      unsigned count = size;
      CreationString *s = static_cast<CreationString *>(data);
      if (count) {
        size_t left = count;
        do {
          char *text = s->text;
          if (text) {
            MemoryManager::Instance().Deallocate(text, false);
            s->text = 0;
          }
        } while (++s, --left);
      }
      Deallocate();
      size = 0;
    }
  }
};

// This build imports the container iterator invalidation routine.
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void *);
namespace bnet {
enum BNetError : __int64 {};
class HttpResponseInfo;
template <size_t N> struct EditString : std::_Container_base0 {
  char *first, *last, *end;
  size_t length;
  char buffer[N];
  __forceinline void clear() {
    length = 0;
    buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
    last = first;
  }
};
template <class T> class UniquePtr;
class UgcPagedContentListResult;
struct OptionalBool {
  bool value, present;
};
namespace _detail {
class UgcFilterInfo {
public:
  UgcFilterInfo();
protected:
  ~UgcFilterInfo();
public:
  void AddCategory(const char *);
  EditString<256> searchText;
  struct CategoryList {
    EditString<64> *first, *inlineBegin;
    size_t capacity, count;
    EditString<64> inlineCategories[40];
  } categories;
  EditString<128> contentName, franchise;
  EditString<10> platform;
  EditString<128> product;
  OptionalBool creationClubContent, studioMods;
};
}
struct AuthorStorage {
  char *first, *last, *end;
  __forceinline AuthorStorage() : first(0), last(0), end(0) {}
  __forceinline ~AuthorStorage() {
    if (first) {
      imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
      bnet_impl_detail_ToValue_ctor_helper(first);
      first = 0;
      last = 0;
      end = 0;
    }
  }
};
struct AuthorName {
  AuthorStorage storage;
  size_t length;
  char buffer[64];
  __forceinline AuthorName() { clear(); }
  __forceinline void clear() {
    length = 0;
    buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(&storage);
    storage.last = storage.first;
  }
};
struct BrowseParams : public _detail::UgcFilterInfo {
  AuthorName author;
  int sort, order, offset, limit;
  __forceinline BrowseParams(int s, int o, int start, int count)
    : sort(s), order(o), offset(start), limit(count) {}
};
} // namespace bnet
extern void bnet_impl_detail_FixedString_Append_char_128(void *, const char *);
extern void bnet_impl_detail_FixedString_Append_char_10(void *, const char *);
extern void bnet_impl_detail_FixedString_Append_char_256(void *, const char *);
extern void bnet_impl_detail_FixedString_Append_char_64(void *, const char *);
extern bool &bnet_detail_Optional_bool_GetRefData_BSModsManager(bnet::OptionalBool *);
extern const char *BSPlatform_GetProductName();
extern int BSPlatform_GetBDKSortOrder(int);
extern int BSPlatform_GetBDKSortType(int);
extern int bnet_GetCurrentPlatform();
extern const char *bnet_PlatformEnumToString(int);

struct SearchCallback;
namespace BSPlatform {
enum BNetResult {};
class BSCreation;
typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Completion;
class BSSearchParams {
public:
  int offset, limit, searchOrder;
  CreationString searchText, authorName;
};
class BSBNetAccountManager {
public:
  char accountData[16];
  void *service;
  void *GetService() const { return service; }
  bool IsLoggedIn(bool) const;
};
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
  BSAsyncRequestBase(const Operation &op)
      : operation(op), startTime(0), state(0) {
    startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
  BSAsyncRequest(const Operation &op, Callback &&fn)
      : BSAsyncRequestBase(op), callback(std::move(fn)) {}
};
class BSCreationClubManager {
public:
  BSBethesdaPlatform *pParent;
  BSBNetAccountManager *pAccountManager;
  uint64_t SearchCreationsAsync(const BSSearchParams &, Completion);

private:
  friend struct ::SearchCallback;
  void OnSearchCreations(uint64_t, bnet::UniquePtr<bnet::UgcPagedContentListResult> &&,
                        bnet::BNetError, const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
extern void BSPlatform_BSSearchParams_GetCategories(const BSSearchParams *, Categories *);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(BSBethesdaPlatform *, uint64_t, BSAsyncRequestBase *);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t, const char *);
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
// The response and the function that frees it.
struct ResponseOwner {
  void *response;
  void (*release)(void *);
  ResponseOwner() : response(0), release(0) {}
  ~ResponseOwner() {
    if (release)
      release(response);
    response = 0;
  }
};
struct RootCallback {
  virtual ~RootCallback() {}
};
struct CallbackBase : RootCallback {
  uint64_t id;
  bool active;
  ResponseOwner owner;
  void *userData;
  int result, status;
  void *responseMetadata;
  FixedMessage message;
  FixedDetail detail;
  CallbackBase()
      : id(-1), active(false), owner(), userData(0), result(-1),
        status(-1) {}
  virtual ~CallbackBase() {}
};
struct SearchCallback : CallbackBase {
  BSCreationClubManager *manager;
  void (BSCreationClubManager::*onSearch)(
      uint64_t, bnet::UniquePtr<bnet::UgcPagedContentListResult> &&, bnet::BNetError,
      const bnet::HttpResponseInfo &);
  SearchCallback(BSCreationClubManager *self) {
    manager = self;
    onSearch = &BSCreationClubManager::OnSearchCreations;
  }
};
extern Operation bnet_Ugc_Browse(void *, const bnet::BrowseParams &,
                               const SearchCallback &);

// src: PC_PDB_2019 0x1425c5eb0
uint64_t BSCreationClubManager::SearchCreationsAsync(const BSSearchParams &arSearchParams,
                                                    Completion aCallback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->initialized && pAccountManager &&
      pAccountManager->IsLoggedIn(true)) {
    int limit = arSearchParams.limit, offset = arSearchParams.offset, searchOrder = arSearchParams.searchOrder;
    int order = BSPlatform_GetBDKSortOrder(searchOrder);
    int sort = BSPlatform_GetBDKSortType(searchOrder);
    bnet::BrowseParams browseInfo(sort, order, offset, limit);
    bnet::_detail::UgcFilterInfo &info = browseInfo;
    const char *platform = bnet_PlatformEnumToString(bnet_GetCurrentPlatform());
    info.platform.clear();
    bnet_impl_detail_FixedString_Append_char_10(&info.platform, platform);
    const char *currency = BSPlatform_GetProductName();
    info.product.clear();
    bnet_impl_detail_FixedString_Append_char_128(&info.product, currency);
    if (info.creationClubContent.present)
      bnet_detail_Optional_bool_GetRefData_BSModsManager(&info.creationClubContent) = true;
    else {
      info.creationClubContent.value = true;
      info.creationClubContent.present = true;
    }
    const char *text = arSearchParams.searchText.text;
    if (text && *text) {
      info.searchText.clear();
      bnet_impl_detail_FixedString_Append_char_256(&info.searchText, text);
    }
    const char *author = arSearchParams.authorName.text;
    if (author && *author) {
      browseInfo.author.clear();
      bnet_impl_detail_FixedString_Append_char_64(&browseInfo.author, author);
    }
    Categories categories;
    BSPlatform_BSSearchParams_GetCategories(&arSearchParams, &categories);
    {
      CategoryIterator it = categories.BSTArray_begin_MainMenu_ModManager();
      if (it.current != categories.BSTArray_end_MainMenu_ModManager().current) {
        CreationString *cursor = it.current;
        do {
          info.AddCategory(cursor->c_str());
          ++cursor;
        } while (cursor != categories.BSTArray_end_MainMenu_ModManager().current);
      }
    }
    Operation asyncProxy = bnet_Ugc_Browse(pAccountManager->GetService(), browseInfo, SearchCallback(this));
    id = asyncProxy.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(asyncProxy, std::move(aCallback));
      BSPlatform_BSBethesdaPlatform_AddRequest(pParent, id, request);
      BSPlatform_BSBNetLogger_SubmitRequestForLogging(id, "bnet::Ugc::Browse");
    }
  }
  return id;
}
