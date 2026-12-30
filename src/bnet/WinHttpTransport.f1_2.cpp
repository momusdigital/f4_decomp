// Functions of bnet/WinHttpTransport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdexcept>

// @f4 0x1426b8630
typedef void *HINTERNET;
typedef unsigned long DWORD;
typedef size_t DWORD_PTR;
typedef void (*WINHTTP_STATUS_CALLBACK)(HINTERNET, DWORD_PTR, DWORD, void *,
                                        DWORD);
extern "C" {
__declspec(dllimport) DWORD GetCurrentThreadId();
__declspec(dllimport) HINTERNET WinHttpOpenRequest(HINTERNET, const wchar_t *,
                                                   const wchar_t *,
                                                   const wchar_t *,
                                                   const wchar_t *,
                                                   const wchar_t **, DWORD);
__declspec(dllimport) WINHTTP_STATUS_CALLBACK WinHttpSetStatusCallback(
    HINTERNET, WINHTTP_STATUS_CALLBACK, DWORD, DWORD_PTR);
__declspec(dllimport) int WinHttpSetTimeouts(HINTERNET, int, int, int, int);
__declspec(dllimport) int WinHttpSetOption(HINTERNET, DWORD, void *, DWORD);
__declspec(dllimport) int WinHttpSendRequest(HINTERNET, const wchar_t *, DWORD,
                                             void *, DWORD, DWORD, DWORD_PTR);
}
enum {
  WINHTTP_FLAG_SECURE = 0x800000,
  WINHTTP_OPTION_SECURITY_FLAGS = 31,
  WINHTTP_OPTION_SECURE_PROTOCOLS = 84
};
const DWORD WINHTTP_CALLBACK_FLAG_ALL_NOTIFICATIONS = 0xffffffff;

typedef const wchar_t *MediaType;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct BnetPtrVector {
  MediaType *first;
  MediaType *last;
  MediaType *limit;
  BnetPtrVector() : first(0), last(0), limit(0) {}
  ~BnetPtrVector() {
    if (first)
      bnet_impl_detail_ToValue_ctor_helper(first);
  }
};
extern BnetPtrVector &BnetPtrVector_Assign(BnetPtrVector *,
                                           const BnetPtrVector &);
extern void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate(BnetPtrVector *, size_t);
struct AcceptTypes : BnetPtrVector {
  size_t count;
  unsigned char storage[sizeof(MediaType) * 3];
  MediaType *fixed() { return reinterpret_cast<MediaType *>(storage); }
  const MediaType *fixed() const {
    return reinterpret_cast<const MediaType *>(storage);
  }
  void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(size_t);

  AcceptTypes(const AcceptTypes &other) : count(0) {
    BnetPtrVector_Assign(this, other);
    if (other.first == other.last) {
      for (size_t i = 0; i < other.count; ++i)
        new (fixed() + i) MediaType(other.fixed()[i]);
    }
    count = other.count;
  }
  ~AcceptTypes() {
    if (first != last)
      last = first;
    count = 0;
  }
  size_t size() const { return last - first; }
  size_t capacity() const { return limit - first; }
  size_t grownCapacity(size_t needed) const {
    size_t next = capacity();
    next =
        size_t(-1) / sizeof(MediaType) - next / 2 < next ? 0 : next + next / 2;
    if (next < needed)
      next = needed;
    return next;
  }
  void grow(size_t addition) {
    if (size_t(limit - last) < addition) {
      if (size_t(-1) / sizeof(MediaType) - size() < addition)
        std::_Xlength_error("vector<T> too long");
      std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate(this, grownCapacity(size() + addition));
    }
  }
  void appendDynamic(const MediaType &value) {
    if (&value < last && first <= &value) {
      size_t index = &value - first;
      if (last == limit)
        grow(1);
      const MediaType &existing = first[index];
      new (last) MediaType(existing);
      ++last;
    } else {
      if (last == limit)
        grow(1);
      new (last) MediaType(value);
      ++last;
    }
    count = size();
  }
  void push(const MediaType &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      size_t next = count + 1;
      if (next > 3) {
        bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(next);
        appendDynamic(value);
      } else {
        new (fixed() + (next - 1)) MediaType(value);
        ++count;
      }
    }
  }
};
struct HttpConnection {
  void *session;
  HINTERNET handle;
  bool secure;
};
struct RequestService {
  virtual void operation0() = 0;
  virtual void operation1() = 0;
  virtual void operation2() = 0;
  virtual void operation3() = 0;
  virtual void operation4() = 0;
  virtual void operation5() = 0;
  virtual void operation6() = 0;
  virtual void operation7() = 0;
  virtual void operation8() = 0;
  virtual void operation9() = 0;
  virtual size_t bodyLength() = 0;
  virtual const wchar_t *path() = 0;
  virtual bool useSecurityFlags() = 0;
  char serviceData[0x190 - 8];
  void *error;
  int methodIndex;
  char responseData[0x1160 - 0x19c];
  AcceptTypes accept;
  char options[0x215b8 - 0x1198];
  bool infiniteTimeout;
};
namespace bnet {
class WinHttpTransport;
}
typedef bnet::WinHttpTransport RequestState;
class bnet::WinHttpTransport {
  void StartRequest();

public:
  virtual void operation0() = 0;
  virtual void operation1() = 0;
  virtual void operation2() = 0;
  virtual void operation3() = 0;
  virtual void report(void *) = 0;
  char requestData[0x40 - 8];
  volatile unsigned threadId;
  bool started;
  RequestService *service;
  char connectionData[0x78 - 0x50];
  HINTERNET handle;
  volatile long completed;
  long transferState;
  volatile long retrying, sending;
};
struct Timeout {
  size_t duration;
  bool enabled;
};
extern HttpConnection *bnet_BaseHttpRequest_GetOrCreateConnection(RequestService *, unsigned);
extern void *bnet_WindowsToSDKError_GetLastError();
extern Timeout *bnet_HttpTransport_GetTimeout(RequestState *, Timeout *);
extern bool bnet_WinHttpTransport_AddHeaders(RequestState *);
extern void bnet_WinHttpTransport_AbortRequest(RequestState *);
extern void bnet_HttpTransport_LogRequest(RequestState *, RequestService *);
extern const wchar_t *bnet_BaseHttpRequest_METHOD_STR[];
extern void bnet_WinHttpTransport_StatusCallback(HINTERNET, DWORD_PTR, DWORD, void *, DWORD);

// src: PC_PDB_2019 0x1426b8630
void bnet::WinHttpTransport::StartRequest() {
  RequestState *request = this;
  _InterlockedExchange(&request->completed, 0);
  RequestService *service = request->service;
  unsigned id = GetCurrentThreadId();
  if (request->started)
    request->threadId = id;
  else {
    request->threadId = id;
    request->started = true;
  }
  HttpConnection *connection = bnet_BaseHttpRequest_GetOrCreateConnection(service, request->threadId);
  if (!connection) {
    request->report(service->error);
    return;
  }
  AcceptTypes accept(service->accept);
  accept.push(0);
  DWORD flags = 0;
  if (connection->secure)
    flags |= WINHTTP_FLAG_SECURE;
  const wchar_t **types =
      accept.first != accept.last ? accept.first : accept.fixed();
  const wchar_t *verb = bnet_BaseHttpRequest_METHOD_STR[service->methodIndex];
  HINTERNET handle = connection->handle;
  request->handle =
      WinHttpOpenRequest(handle, verb, service->path(), 0, 0, types, flags);
  if (!request->handle) {
    void *error = bnet_WindowsToSDKError_GetLastError();
    request->report(error);
    return;
  }
  if (WinHttpSetStatusCallback(request->handle, bnet_WinHttpTransport_StatusCallback,
                               WINHTTP_CALLBACK_FLAG_ALL_NOTIFICATIONS, 0) ==
      reinterpret_cast<WINHTTP_STATUS_CALLBACK>(-1)) {
    void *error = bnet_WindowsToSDKError_GetLastError();
    request->report(error);
    bnet_WinHttpTransport_AbortRequest(request);
    return;
  }
  Timeout selected, value;
  if (service->infiniteTimeout) {
    if (!WinHttpSetTimeouts(request->handle, -1, -1, -1, -1)) {
      void *error = bnet_WindowsToSDKError_GetLastError();
      request->report(error);
      return;
    }
  } else if (bnet_HttpTransport_GetTimeout(request, &selected)->enabled) {
    size_t duration = bnet_HttpTransport_GetTimeout(request, &value)->duration;
    if (!WinHttpSetTimeouts(request->handle, -1, int(duration), int(duration),
                            int(duration))) {
      void *error = bnet_WindowsToSDKError_GetLastError();
      request->report(error);
      return;
    }
  }
  if (service->useSecurityFlags()) {
    DWORD flags = 0x3300;
    WinHttpSetOption(request->handle, WINHTTP_OPTION_SECURITY_FLAGS, &flags,
                     sizeof(flags));
  }
  DWORD protocols = 0xa80;
  WinHttpSetOption(request->handle, WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols,
                   sizeof(protocols));
  if (!bnet_WinHttpTransport_AddHeaders(request)) {
    void *error = bnet_WindowsToSDKError_GetLastError();
    request->report(error);
    bnet_WinHttpTransport_AbortRequest(request);
    return;
  }
  size_t length = service->bodyLength();
  if (!_InterlockedOr(&request->retrying, 0))
    bnet_HttpTransport_LogRequest(request, service);
  if (!WinHttpSendRequest(request->handle, 0, 0, 0, 0, DWORD(length),
                          DWORD_PTR(request))) {
    void *error = bnet_WindowsToSDKError_GetLastError();
    request->report(error);
    return;
  }
  _InterlockedExchange(&request->sending, 1);
  if (!request->handle)
    _InterlockedExchange(&request->sending, 0);
}
