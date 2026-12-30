// Functions of bnet/ExternalServiceRetrieveAccountRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <utility>
#include <stdexcept>
#include <new>
#include "shared/CbBase.h"

// @f4 0x142665120
namespace ns_bnet_ExternalServiceRetrieveAccountRequest_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_Missing_Session_Id_Supply_a_user_authent[];

size_t bnet_impl_StringUtil_CodePointLength_char(const char*);

namespace bnet
{
class BdkMemoryLogT;
enum LoggerSeverity { kWarning = 4 };
struct Logger
{
    template<class LogType>
    static void Log(LoggerSeverity severity, const char* source, ...);
};

namespace _impl
{
struct JsonBuilder
{
    void AddSeparator();
};
}

struct SchemeString
{
    void* storage;
    size_t length;
    char text[0x200];

    void bnet_impl_detail_FixedString_Append_char_512_0_uint64(const char* source, size_t count);

    void Assign(const char* source)
    {
        length = 0;
        text[0] = '\0';
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(source, bnet_impl_StringUtil_CodePointLength_char(source));
    }
};

struct ExternalIdProvider
{
    unsigned char accountFields[0x248];
    SchemeString scheme;
};
}

template<size_t Capacity>
struct FixedString
{
    char* data;
    char* write;
    char* end;
    size_t capacity;
    char buffer[Capacity];

    const char* CStr() const
    {
        const char* text = data;
        if (end == text)
            text = buffer;
        return text;
    }

    ~FixedString()
    {
        if (data)
            bnet_impl_detail_ToValue_ctor_helper(data);
    }
};

class __declspec(align(16)) DynFixedString
{
public:
    union
    {
        struct { char* data; char* write; };
        __m128i pointers;
    };
    char* end;
    size_t capacity;
    char buffer[0xfb0];

    const char* CStr() const
    {
        const char* text = data;
        if (end == text)
            text = buffer;
        return text;
    }

    ~DynFixedString()
    {
        if (data)
        {
            bnet_impl_detail_ToValue_ctor_helper(data);
            pointers = _mm_setzero_si128();
            end = 0;
        }
    }
};

DynFixedString BuildSecondaryIdsPath(int scheme);

typedef FixedString<0x710> EscapedId;
EscapedId bnet_impl_detail_ToValue_ctor_char(const char* id);

struct JsonWriter : bnet::_impl::JsonBuilder
{
    void BeginObject();

    unsigned char state[0x1070];
};

void bnet_impl_JsonBuilder_ArrayBegin_char(JsonWriter*, const char*);
void bnet_impl_detail_FixedString_Append_4096_uint64(JsonWriter*, const char*, size_t);
void bnet_impl_JsonBuilder_ArrayEnd(JsonWriter*);
void bnet_impl_JsonBuilder_ObjectEnd(JsonWriter*);



namespace bnet
{
struct ExternalIds
{
    const char* const* items;
    size_t count;
};

class HttpResponseInfo;
class ExternalIdAccountInfo;
template<class T, class Info> class Callback;
template<class T> class UniquePtr;

namespace _impl
{
template<class T> class StdAllocator;
template<class T, int Capacity, bool Grow, class Allocator> class FixedVector;
}

template<class Completion>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* path,
                unsigned int options, const CbBase& callback, bool deferred);
    virtual ~HttpRequest();

    unsigned char httpState[0x215d0];
    JsonWriter writer;
    ExternalIdProvider* response;
    unsigned char callbackState[0x10];
    uint64_t flags;
};

typedef HttpRequest<Callback<UniquePtr<_impl::FixedVector<ExternalIdAccountInfo, 4, true,
    _impl::StdAllocator<ExternalIdAccountInfo> > >, HttpResponseInfo> > RetrieveAccountHttpRequest;

void bnet_BaseHttpRequest_AddBNETorBEAMKey(RetrieveAccountHttpRequest*);
void bnet_BaseHttpRequest_AddFingerprint(RetrieveAccountHttpRequest*);
void bnet_BaseHttpRequest_AddUserToken_char(RetrieveAccountHttpRequest*, const char*, bool);
void bnet_BaseHttpRequest_AddContentType(RetrieveAccountHttpRequest*, const char*);

inline void AppendEscapedId(JsonWriter& json, const EscapedId& escaped)
{
    const char* text = escaped.CStr();
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kWarning && bnet_Logger_s_maxDetail >= 0)
            Logger::Log<BdkMemoryLogT>(kWarning, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
    else
    {
        const size_t length = bnet_impl_StringUtil_CodePointLength_char(text);
        bnet_impl_detail_FixedString_Append_4096_uint64(&json, text, length);
    }
}

struct ExternalServiceRetrieveAccountRequest : RetrieveAccountHttpRequest
{
    ExternalServiceRetrieveAccountRequest(const void* context, const char* authorization, int scheme,
                                          const ExternalIds& ids, const CbBase& callback);
    virtual ~ExternalServiceRetrieveAccountRequest();
};

// src: RTTI and request path
ExternalServiceRetrieveAccountRequest::ExternalServiceRetrieveAccountRequest(
    const void* context, const char* authorization, int scheme,
    const ExternalIds& ids, const CbBase& callback)
    : RetrieveAccountHttpRequest(1, context, BuildSecondaryIdsPath(scheme).CStr(), 1, callback, false)
{
    if (!*authorization)
    {
        flags = 0x1000000000002ULL;
        ExternalIdProvider* provider = response;
        if (provider->scheme.length == 0)
            provider->scheme.Assign(str_Missing_Session_Id_Supply_a_user_authent);
    }

    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_char(this, authorization, false);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");

    JsonWriter& json = writer;
    json.BeginObject();
    bnet_impl_JsonBuilder_ArrayBegin_char(&json, "external_id");
    const char* const* current = ids.items;
    const char* const* end = current + ids.count;
    for (; current != end; ++current)
    {
        const char* id = *current;
        json.AddSeparator();
        AppendEscapedId(json, bnet_impl_detail_ToValue_ctor_char(id));
    }
    bnet_impl_JsonBuilder_ArrayEnd(&json);
    bnet_impl_JsonBuilder_ObjectEnd(&json);
}
}
}   // namespace ns_bnet_ExternalServiceRetrieveAccountRequest_ctor

// @f4 0x142665cf0
namespace ns_bnet_ExternalServiceRetrieveAccountRequest_ApplyResponse {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
namespace bnet {
enum BNetError : unsigned long long { MissingField = 0x2000000000005ULL };
class ElementNode;
namespace _impl {
template <class T, int Capacity, int Grow, class Allocator> class FixedVector;
template <class T> class StdAllocator;
}
typedef _impl::FixedVector<const ElementNode *, 32, 1, _impl::StdAllocator<const ElementNode *> >
    AccountNodes;
void std_vector_Reallocate_ElementNode(AccountNodes &, size_t);
void std_vector_Reserve_ElementNode(AccountNodes &, size_t);
void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_32(AccountNodes &, size_t);

namespace _impl {
template <class T> class StdAllocator {};
template <class T, int Capacity, int Grow, class Allocator> class FixedVector {
public:
  T *first;
  T *last;
  T *limit;
  size_t count;
  unsigned char local[sizeof(T) * Capacity];

  FixedVector() : first(0), last(0), limit(0), count(0) {}
  T *LocalData() { return reinterpret_cast<T *>(local); }
  T &At(size_t i) {
    if (first != last)
      return first[i];
    return LocalData()[i];
  }
  T *Begin() { return first == last ? LocalData() : first; }
  T *End() {
    if (first != last)
      return first + count;
    return LocalData() + count;
  }

  void Reserve(size_t n) {
    if (n > (first != last ? size_t(limit - first) : Capacity) && size_t(limit - first) < n) {
      if (n > size_t(-1) / sizeof(T))
        std::_Xlength_error("vector<T> too long");
      std_vector_Reallocate_ElementNode(*this, n);
    }
  }
  __forceinline void AppendDynamic(const T &value) {
    if (&value < last && first <= &value) {
      size_t index = &value - first;
      if (last == limit)
        std_vector_Reserve_ElementNode(*this, 1);
      new (last) T(first[index]);
    } else {
      if (last == limit)
        std_vector_Reserve_ElementNode(*this, 1);
      new (last) T(value);
    }
    ++last;
  }
  __forceinline void PushBack(const T &value) {
    if (first != last) {
      AppendDynamic(value);
      count = last - first;
    } else {
      size_t needed = count + 1;
      if (needed > Capacity) {
        bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_32(*this, needed);
        AppendDynamic(value);
        count = last - first;
      } else {
        new (LocalData() + (needed - 1)) T(value);
        ++count;
      }
    }
  }

  ~FixedVector() {
    if (first)
      bnet_impl_detail_ToValue_ctor_helper(first);
  }
};
} // namespace _impl
class ElementNode {
public:
  enum ErrorCode { Success };
  struct Elements {
    size_t count;
    const ElementNode *items;
    size_t capacity;
    const ElementNode *begin() const { return items; }
    const ElementNode *end() const { return items + count; }
  };
  char elementHeader[48];
  Elements elements;
};
typedef const ElementNode *Node;
struct MoveIteratorTag {};
extern Node *std_Uninit_move_ElementNode(Node *first, Node *last, Node *dest, _impl::StdAllocator<Node> &allocator,
                            Node *valueType, MoveIteratorTag category);

// @f4-second-body 0x142626b60
void std_vector_Reallocate_ElementNode(AccountNodes &nodes, size_t capacity) {
  _impl::StdAllocator<Node> allocator;
  Node *block = static_cast<Node *>(bnet_impl_Memory_s_allocator(capacity * sizeof(Node)));
  try {
    std_Uninit_move_ElementNode(nodes.first, nodes.last, block, allocator, 0, MoveIteratorTag());
  } catch (...) {
    bnet_impl_detail_ToValue_ctor_helper(block);
    throw;
  }
  size_t oldSize = nodes.last - nodes.first;
  if (nodes.first)
    bnet_impl_detail_ToValue_ctor_helper(nodes.first);
  nodes.limit = block + capacity;
  nodes.last = block + oldSize;
  nodes.first = block;
}

// @f4-second-body 0x142626cf0
void std_vector_Reserve_ElementNode(AccountNodes &nodes, size_t extra) {
  if (size_t(nodes.limit - nodes.last) < extra) {
    const size_t maxSize = size_t(-1) / sizeof(Node);
    size_t size = nodes.last - nodes.first;
    if (maxSize - size < extra)
      std::_Xlength_error("vector<T> too long");
    size_t needed = size + extra;
    size_t capacity = nodes.limit - nodes.first;
    capacity = maxSize - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < needed)
      capacity = needed;
    std_vector_Reallocate_ElementNode(nodes, capacity);
  }
}

// @f4-second-body 0x142666220
void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_32(AccountNodes &nodes, size_t needed) {
  if (size_t(nodes.limit - nodes.first) < needed) {
    if (needed > size_t(-1) / sizeof(Node))
      std::_Xlength_error("vector<T> too long");
    std_vector_Reallocate_ElementNode(nodes, needed);
  }
  for (size_t i = 0; i < nodes.count; ++i)
    nodes.AppendDynamic(nodes.LocalData()[i]);
}

extern ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode *, const char *, const ElementNode **, unsigned);
// The array reader receives the element as its first argument and fills the caller's node vector.
// @f4-second-body 0x142662bd0
ElementNode::ErrorCode bnet_ElementNode_GetElementNodeArray_32(const ElementNode *root, const char *key, AccountNodes &output) {
  if (output.first != output.last)
    output.last = output.first;
  output.count = 0;
  const ElementNode *array;
  ElementNode::ErrorCode result = bnet_ElementNode_GetNodeReference(root, key, &array, 2);
  if (result == ElementNode::Success) {
    const ElementNode *item = array->elements.begin();
    output.Reserve(array->elements.count);
    for (; item != array->elements.end(); ++item)
      output.PushBack(item);
  }
  return result;
}

struct JsonSubString {
  void *data;
  size_t length;
  JsonSubString() : data(0), length(0) {}
};
// Both fixed strings include their own bookkeeping before the string data.
struct AccountId {
  char state[0x48];
};
struct ExternalId {
  char state[0x60];
};
struct ExternalIdAccountInfo {
  AccountId id;
  ExternalId externalId;
};
// The resize call receives the vector base and a 64-bit count.
class AccountList;
extern void bnet_impl_FixedVector_resize_ExternalIdAccountInfo(AccountList *, size_t);
class AccountList : public _impl::FixedVector<ExternalIdAccountInfo, 4, 1,
                                              _impl::StdAllocator<ExternalIdAccountInfo> > {
public:
  explicit AccountList(size_t n) { bnet_impl_FixedVector_resize_ExternalIdAccountInfo(this, n); }
};
template <class T> class UniquePtr {
public:
  T *data;
  void (*release)(T *);
  UniquePtr(T *object, void (*deleter)(T *)) : data(object), release(deleter) {}
  UniquePtr(UniquePtr &&other) : data(other.data), release(other.release) {
    other.data = 0;
    other.release = 0;
  }
  ~UniquePtr() {
    if (release)
      release(data);
  }
  UniquePtr &operator=(UniquePtr &&other) {
    void (*oldRelease)(T *) = release;
    release = other.release;
    other.release = oldRelease;
    T *oldData = data;
    data = other.data;
    other.data = oldData;
    if (oldRelease)
      oldRelease(oldData);
    other.data = 0;
    return *this;
  }
};
typedef UniquePtr<AccountList> OwnedAccounts;
extern void bnet_impl_Memory_Deleter_ExternalIdAccountInfo(AccountList *);
// @f4-second-body 0x142662b30
OwnedAccounts bnet_impl_UniquePtrFactory_Create_ExternalIdAccountInfo(AccountList *list) {
  return OwnedAccounts(list, bnet_impl_Memory_Deleter_ExternalIdAccountInfo);
}
class BaseCallback {
public:
  char responseHeader[0x10];
  bool completed;
  OwnedAccounts accounts;
  BNetError status;
};

typedef UniquePtr<BaseCallback> RequestResult;
class HttpResponse {
public:
  int transport;
  int status;
};
extern int bnet_HttpResponse_GetCode(const HttpResponse *);
extern BNetError StatusCodeToUslError(int, int);
extern bool bnet_HttpResponse_HasError(const HttpResponse *);
extern const ElementNode &bnet_HttpResponse_GetData(const HttpResponse &);
extern ElementNode::ErrorCode bnet_ElementNode_GetString(const ElementNode *, const char *, JsonSubString &);
// The two substring copies take distinct fixed-string destinations.
extern void bnet_JsonSubString_CopyTo_40_1(const JsonSubString *, AccountId &);
extern void bnet_JsonSubString_CopyTo_64_0(const JsonSubString *, ExternalId &);
extern void std_Sort_bnet_ExternalIdAccountInfo_int64(ExternalIdAccountInfo *, ExternalIdAccountInfo *, ptrdiff_t);
class ExternalServiceRetrieveAccountRequest {
public:
  virtual ~ExternalServiceRetrieveAccountRequest();
  virtual void Start();
  virtual void Cancel();
  virtual void Complete();
  virtual RequestResult Error(BNetError status);
  virtual void Prepare();
  virtual void LogError(const char *);
  // The response arrives by reference after the request object.
  void bnet_HttpRequest_SetResponseInfo_ExternalIdAccountInfo(const HttpResponse &);
  virtual RequestResult ApplyResponse(HttpResponse &&response);

  char requestState[0x22640];
  RequestResult result;
};

// src: PDB 1.10.155
RequestResult ExternalServiceRetrieveAccountRequest::ApplyResponse(HttpResponse &&response) {
  bnet_HttpRequest_SetResponseInfo_ExternalIdAccountInfo(response);
  int status = response.status;
  BNetError error = StatusCodeToUslError(status, bnet_HttpResponse_GetCode(&response));
  if (bnet_HttpResponse_HasError(&response))
    return Error(error);
  AccountNodes nodes;
  if (bnet_ElementNode_GetElementNodeArray_32(&bnet_HttpResponse_GetData(response), "accounts", nodes) != ElementNode::Success) {
    LogError("\"accounts\" not found in response");
    return Error(MissingField);
  }

  OwnedAccounts accounts =
      bnet_impl_UniquePtrFactory_Create_ExternalIdAccountInfo(new (bnet_impl_Memory_s_allocator(sizeof(AccountList))) AccountList(nodes.count));
  AccountList *list = accounts.data;
  for (size_t i = 0; i < nodes.count; ++i) {
    const ElementNode *node = nodes.At(i);
    JsonSubString id;
    if (bnet_ElementNode_GetString(node, "account_id", id)) {
      LogError("\"account_id\" not found in \"accounts\"");
      return Error(MissingField);
    }
    JsonSubString externalId;
    if (bnet_ElementNode_GetString(node, "external_id", externalId)) {
      LogError("\"external_id\" not found in \"accounts\"");
      return Error(MissingField);
    }
    bnet_JsonSubString_CopyTo_40_1(&id, list->At(i).id);
    bnet_JsonSubString_CopyTo_64_0(&externalId, list->At(i).externalId);
  }

  ExternalIdAccountInfo *end = list->End();
  ExternalIdAccountInfo *begin = list->Begin();
  std_Sort_bnet_ExternalIdAccountInfo_int64(begin, end, end - begin);
  BaseCallback *data = result.data;
  data->completed = true;
  data->accounts = std::move(accounts);
  result.data->status = error;
  return std::move(result);
}
} // namespace bnet
}   // namespace ns_bnet_ExternalServiceRetrieveAccountRequest_ApplyResponse
