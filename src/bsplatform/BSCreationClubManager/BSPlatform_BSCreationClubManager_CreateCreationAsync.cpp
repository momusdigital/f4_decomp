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

extern const char str_bnet_Ugc_Create[];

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
class Categories : public BSTArray<CreationString, BSTArrayHeapAllocator> {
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
  void clear() {
    length = 0;
    buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
    last = first;
  }
};
enum Platform : int;
template <class T> class UniquePtr;
class UgcCreationResult;
struct OptionalBool {
  bool value, present;
};
class UgcCreationInfo {
public:
  UgcCreationInfo(const char *, const char *, Platform);
  ~UgcCreationInfo();
  void AddCategory(const char *);
  char descriptiveFields[0x1368];
  bool hasProductName;
  EditString<128> productName;
  char requirements[0x1b9a - 0x1410];
  OptionalBool isCreationClubContent, isBundle;
  EditString<96> authorEmail;
};
} // namespace bnet
extern void bnet_impl_detail_FixedString_Append_char_128(void *, const char *);
extern void bnet_impl_detail_FixedString_Append_char_96(void *, const char *);
extern bool &bnet_detail_Optional_bool_GetRefData_BSModsManager(bnet::OptionalBool *);
extern const char *BSPlatform_GetProductName();
extern int BSPlatform_GetBDKPlatform(int);

struct CreationCallback;
namespace BSPlatform {
enum BNetResult {};
typedef std::function<void(BNetResult, uint64_t, const char *)> Completion;
class BSCreation {
public:
  char header[2];
  bool isBundle;
  CreationString title, description;
  char publishingFields[0x10];
  CreationString authorEmail;
  char contentMetadata[0x30];
  int platform;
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
  uint64_t CreateCreationAsync(const BSCreation &, Completion);

private:
  friend struct ::CreationCallback;
  void OnCreateCreation(uint64_t, bnet::UniquePtr<bnet::UgcCreationResult> &&,
                        bnet::BNetError, const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
extern void BSPlatform_BSCreation_GetCategories(const BSCreation *, Categories *);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(BSBethesdaPlatform *, uint64_t, BSAsyncRequestBase *);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t, const char *);
extern void *bnet_CallbackBind_vftable_UgcCreationResult_BSCreationClubManager[];
extern void *bnet_BaseCallback_vftable[];
extern void *bnet_Callback_vftable_UgcCreationResult[];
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
  ~CallbackBase() {
    vtable = bnet_Callback_vftable_UgcCreationResult;
    if (release)
      release(response);
    response = 0;
    vtable = bnet_BaseCallback_vftable;
  }
};
struct CreationCallback : CallbackBase {
  BSCreationClubManager *manager;
  void (BSCreationClubManager::*onCreate)(
      uint64_t, bnet::UniquePtr<bnet::UgcCreationResult> &&, bnet::BNetError,
      const bnet::HttpResponseInfo &);
  CreationCallback(BSCreationClubManager *self) {
    vtable = bnet_CallbackBind_vftable_UgcCreationResult_BSCreationClubManager;
    manager = self;
    onCreate = &BSCreationClubManager::OnCreateCreation;
  }
};
extern Operation bnet_Ugc_Create(void *, const bnet::UgcCreationInfo &,
                               const CreationCallback &);

// src: SYMBOL_MAP 0x1425c7680
uint64_t BSCreationClubManager::CreateCreationAsync(const BSCreation &arCreation,
                                                    Completion aCallback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->initialized && pAccountManager &&
      pAccountManager->IsLoggedIn(true)) {
    bnet::UgcCreationInfo ugcCreationInfo(
        arCreation.title.c_str(), arCreation.description.c_str(),
        bnet::Platform(BSPlatform_GetBDKPlatform(arCreation.platform)));
    const char *currency = BSPlatform_GetProductName();
    ugcCreationInfo.hasProductName = true;
    ugcCreationInfo.productName.clear();
    bnet_impl_detail_FixedString_Append_char_128(&ugcCreationInfo.productName, currency);
    if (ugcCreationInfo.isCreationClubContent.present)
      bnet_detail_Optional_bool_GetRefData_BSModsManager(&ugcCreationInfo.isCreationClubContent) = true;
    else {
      ugcCreationInfo.isCreationClubContent.value = true;
      ugcCreationInfo.isCreationClubContent.present = true;
    }
    const char *email = arCreation.authorEmail.c_str();
    ugcCreationInfo.authorEmail.clear();
    bnet_impl_detail_FixedString_Append_char_96(&ugcCreationInfo.authorEmail, email);
    Categories categories;
    BSPlatform_BSCreation_GetCategories(&arCreation, &categories);
    {
      CategoryIterator it = categories.BSTArray_begin_MainMenu_ModManager();
      if (it.current != categories.BSTArray_end_MainMenu_ModManager().current) {
        CreationString *cursor = it.current;
        do {
          ugcCreationInfo.AddCategory(cursor->c_str());
          ++cursor;
        } while (cursor != categories.BSTArray_end_MainMenu_ModManager().current);
      }
    }
    if (ugcCreationInfo.isBundle.present) {
      ugcCreationInfo.isBundle.value = arCreation.isBundle;
    } else {
      ugcCreationInfo.isBundle.value = arCreation.isBundle;
      ugcCreationInfo.isBundle.present = true;
    }
    Operation asyncProxy = bnet_Ugc_Create(pAccountManager->GetService(), ugcCreationInfo,
                                 CreationCallback(this));
    id = asyncProxy.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(asyncProxy, std::move(aCallback));
      BSPlatform_BSBethesdaPlatform_AddRequest(pParent, id, request);
      BSPlatform_BSBNetLogger_SubmitRequestForLogging(id, str_bnet_Ugc_Create);
    }
  }
  return id;
}
