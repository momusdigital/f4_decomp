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

extern const char str_empty[];
extern const char str_bnet_Ugc_EditContent[];

struct CreationString {
  char *text;
  unsigned short length, capacity;
  const char *c_str() const { return text ? text : str_empty; }
};

struct CategoryIterator {
  CreationString *current;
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
  void clear() {
    length = 0;
    buffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
    last = first;
  }
};
struct Platforms {
  int *first, *last, *end;
  size_t count;
  int items[10];
};
class UgcEditInfo {
public:
  UgcEditInfo();
  ~UgcEditInfo();
  void AddCategory(const char *);
  EditString<128> title;
  bool hasTitle;
  EditString<512> description;
  bool hasDescription;
  char contentMetadata[0x1cdf];
  Platforms platforms;
  bool hasPlatforms;
  char remainingOptions[0x57];
};
} // namespace bnet
static_assert(offsetof(bnet::UgcEditInfo, platforms) == 0x1fa8, "platforms");
static_assert(sizeof(bnet::UgcEditInfo) == 0x2048, "edit size");
extern void bnet_impl_detail_FixedString_Append_char_128(void *, const char *);
extern void bnet_impl_detail_FixedString_Append_char_512_1_0(void *, const char *);
extern int BSPlatform_GetBDKPlatform(int);
extern void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(void *, const int *);
extern void bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(void *, size_t);

namespace bnet_std {
struct void_t {};
} // namespace bnet_std
struct UpdateCallback;
namespace BSPlatform {
enum BNetResult {};
typedef std::function<void(BNetResult, uint64_t)> Completion;
class BSCreation {
public:
  char header[8];
  CreationString title, description;
  char contentMetadata[0x50];
  int platform;
  char publishData[0x1c];
  CreationString contentID;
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
  static void *operator new(size_t bytes) {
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
  uint64_t UpdateCreationAsync(const BSCreation &, Completion);

private:
  friend struct ::UpdateCallback;
  void OnUpdateCreation(uint64_t, bnet_std::void_t &&, bnet::BNetError,
                        const bnet::HttpResponseInfo &);
};
} // namespace BSPlatform
using namespace BSPlatform;
extern void BSPlatform_BSCreation_GetCategories(const BSCreation *, Categories *);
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
struct RootCallback {
  virtual ~RootCallback() {}
};
struct CallbackBase : RootCallback {
  uint64_t id;
  bool active;
  void *response;
  int result, status;
  void *responseMetadata;
  FixedMessage message;
  FixedDetail detail;
  CallbackBase() : id(-1), active(false), response(0), result(-1), status(-1) {}
  virtual ~CallbackBase() {}
};
struct UpdateCallback : CallbackBase {
  BSCreationClubManager *manager;
  void (BSCreationClubManager::*onUpdate)(uint64_t, bnet_std::void_t &&,
                                          bnet::BNetError,
                                          const bnet::HttpResponseInfo &);
  UpdateCallback(BSCreationClubManager *self) {
    manager = self;
    onUpdate = &BSCreationClubManager::OnUpdateCreation;
  }
};
extern Operation bnet_Ugc_EditContent(void *, const char *, const bnet::UgcEditInfo &,
                               const UpdateCallback &);

// src: symbol map for the creation club manager
uint64_t BSCreationClubManager::UpdateCreationAsync(const BSCreation &arCreation,
                                                    Completion aCallback) {
  uint64_t id = uint64_t(-1);
  if (pParent && pParent->initialized && pAccountManager &&
      pAccountManager->IsLoggedIn(true)) {
    bnet::UgcEditInfo ugcEditInfo;
    const char *text = arCreation.title.c_str();
    ugcEditInfo.title.clear();
    bnet_impl_detail_FixedString_Append_char_128(&ugcEditInfo.title, text);
    ugcEditInfo.hasTitle = true;
    text = arCreation.description.c_str();
    ugcEditInfo.description.clear();
    bnet_impl_detail_FixedString_Append_char_512_1_0(&ugcEditInfo.description, text);
    ugcEditInfo.hasDescription = true;
    {
      int platform = BSPlatform_GetBDKPlatform(arCreation.platform);
      bnet::Platforms &p = ugcEditInfo.platforms;
      if (p.first != p.last) {
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(&p, &platform);
        p.count = p.last - p.first;
      } else {
        size_t newSize = p.count + 1;
        if (newSize > 10) {
          bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(&p, newSize);
          std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(&p, &platform);
          p.count = p.last - p.first;
        } else {
          new (&p.items[newSize - 1]) int(platform);
          ++p.count;
        }
      }
    }
    ugcEditInfo.hasPlatforms = true;
    Categories categories;
    BSPlatform_BSCreation_GetCategories(&arCreation, &categories);
    {
      CategoryIterator first = categories.BSTArray_begin_MainMenu_ModManager();
      CategoryIterator last = categories.BSTArray_end_MainMenu_ModManager();
      CreationString *s = first.current;
      CreationString *end = last.current;
      for (; s != end; ++s)
        ugcEditInfo.AddCategory(s->c_str());
    }
    Operation asyncProxy =
        bnet_Ugc_EditContent(pAccountManager->GetService(), arCreation.contentID.c_str(),
                      ugcEditInfo, UpdateCallback(this));
    id = asyncProxy.id;
    if (id != uint64_t(-1)) {
      typedef BSAsyncRequest<Completion> Request;
      Request *request = new Request(asyncProxy, std::move(aCallback));
      BSPlatform_BSBethesdaPlatform_AddRequest(pParent, id, request);
      BSPlatform_BSBNetLogger_SubmitRequestForLogging(id, str_bnet_Ugc_EditContent);
    }
  }
  return id;
}
