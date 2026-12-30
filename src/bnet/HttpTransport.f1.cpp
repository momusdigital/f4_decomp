// Functions of bnet/HttpTransport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <algorithm>
#include <vector>
#include <type_traits>
#include <utility>

// @f4 0x1426d8d90
namespace ns_bnet_HttpTransport_LogRequest {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern const char str_Appending_FixedString_with_nullptr[], str_FixedString_Warning_s_Add_BNET_FIXED_STR[], str_s_8[];
extern const char str_Sending_request_I64u_ls_ls_ls[], str_Header_ls_ls[], str_Body_s[],
    str_Body_binary_I64u_bytes[];
extern const wchar_t str_Content_Type[], str_application_json_2[], str_application_octet_stream[];
extern const wchar_t *bnet_BaseHttpRequest_METHOD_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int logLevel, const char *format, ...);
extern void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int logLevel, const char *format, ...);
extern size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t *text);
extern int bnet_impl_StringUtil_Compare_wchar_t(const wchar_t *left, const wchar_t *right,
                         size_t count);

namespace bnet {

template <class T> struct StdAllocator : std::allocator<T> {
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  StdAllocator() {}
  template <class U> StdAllocator(const StdAllocator<U> &) {}
  T *allocate(size_t);
  void deallocate(T *data, size_t) { bnet_impl_detail_ToValue_ctor_helper(data); }
};

template <class T, size_t N, bool Grow, bool StoreOverflow> struct FixedString;

template <class T, size_t N> struct FixedString<T, N, true, true> {
  std::vector<T, StdAllocator<T>> heap;
  size_t length;
  T buffer[N];

  FixedString() : length(0) {
    buffer[0] = 0;
    heap.clear();
  }
  const T *data() const { return heap.capacity() > 0 ? heap.data() : buffer; }
  bool operator==(const T *other) const {
    return bnet_impl_StringUtil_Compare_wchar_t(data(), other,
                         std::min(length + 1, bnet_impl_StringUtil_CodePointLength_wchar_t(other) + 1)) == 0;
  }
};

template <size_t N> struct FixedString<char, N, false, false> {
  size_t capacity, length;
  char buffer[N];
  FixedString() : length(0) { buffer[0] = 0; }
  const char *data() const { return buffer; }
};
typedef FixedString<wchar_t, 128, true, true> ServerUrl;
typedef FixedString<char, 2000, true, true> RequestLine;
typedef FixedString<char, 2048, true, true> BodyLine;
typedef FixedString<char, 2000, false, false> HeaderLine;
typedef FixedString<char, 4096, false, false> RequestLog;

extern RequestLine &bnet_impl_detail_FixedString_format_2000_1(RequestLine *, const char *format, ...);
extern HeaderLine &bnet_impl_detail_FixedString_format_2000_0(HeaderLine *, const char *format, ...);
extern BodyLine &bnet_impl_detail_FixedString_format_2048_1(BodyLine *, const char *format, ...);
extern void bnet_impl_detail_FixedString_Append_4096_0(RequestLog *, const char *data, size_t count);

static __forceinline void append(RequestLog &log, const char *data,
                                 size_t chars) {
  const size_t requested = chars;
  if (data) {
    if (chars) {
      const size_t copied =
          std::min(sizeof(log.buffer) - 1 - log.length, requested);
      memcpy(log.buffer + log.length, data, copied);
      log.length += copied;
      log.buffer[log.length] = 0;
    }
  } else if (chars && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 &&
             bnet_Logger_s_maxDetail >= 0) {
    bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_Appending_FixedString_with_nullptr);
  }
}

template <class String>
static __forceinline void appendFormatted(RequestLog &log,
                                          const String &formatted) {
  const size_t count = formatted.length;
  const char *text = formatted.data();
  append(log, text, count);
}

struct HttpHeader {
  FixedString<wchar_t, 48, true, true> name;
  FixedString<wchar_t, 4048, true, true> value;
};

struct RequestHeaders {
  std::vector<HttpHeader, StdAllocator<HttpHeader>> items;
  size_t count;
  HttpHeader local[16];
  const HttpHeader *begin() const {
    return !items.empty() ? items.data() : local;
  }
  const HttpHeader *end() const {
    return !items.empty() ? items.data() + count : local + count;
  }
};

class BaseHttpRequest {
public:
  struct Methods {
    void (*operations[7])();
    uint64_t (*requestId)(const BaseHttpRequest *);
    void (*operation)();
    const char *(*body)(const BaseHttpRequest *);
    size_t (*bodyLength)(const BaseHttpRequest *);
    const wchar_t *(*path)(const BaseHttpRequest *);
  } *methods;
  ServerUrl GetServerUrl() const; // GetServerUrl
  char serviceData[0x198 - sizeof(Methods *)];
  int methodIndex;
  char requestOptions[0x1198 - 0x19c];
  RequestHeaders headers;
};

static __forceinline void appendRequest(RequestLog &log,
                                        const BaseHttpRequest &request,
                                        RequestLine &&line,
                                        const ServerUrl &url) {
  const wchar_t *server = url.data();
  const wchar_t *method = bnet_BaseHttpRequest_METHOD_STR[request.methodIndex];
  const RequestLine &formatted =
      bnet_impl_detail_FixedString_format_2000_1(&line, str_Sending_request_I64u_ls_ls_ls, request.methods->requestId(&request),
                    method, server, request.methods->path(&request));
  const size_t count = formatted.length;
  bnet_impl_detail_FixedString_Append_4096_0(&log, formatted.data(), count);
}

class HttpTransport {
protected:
  void LogRequest(const BaseHttpRequest &request);
};

// src: PDB 1.10.155
void HttpTransport::LogRequest(const BaseHttpRequest &request) {
  RequestLog log;
  appendRequest(log, request, RequestLine(), request.GetServerUrl());

  bool json = false, binary = false;
  for (const HttpHeader &header : request.headers) {
    if (header.name == str_Content_Type) { // Content-Type
      json = header.value == str_application_json_2;
      binary = header.value == str_application_octet_stream;
    }
    const wchar_t *value = header.value.data();
    const wchar_t *name = header.name.data();
    HeaderLine line;
    const HeaderLine &formatted =
        bnet_impl_detail_FixedString_format_2000_0(&line, str_Header_ls_ls, name, value);
    appendFormatted(log, formatted);
  }

  if (json) {
    HeaderLine line;
    const HeaderLine &formatted =
        bnet_impl_detail_FixedString_format_2000_0(&line, str_Body_s,
                      static_cast<int>(request.methods->bodyLength(&request)),
                      request.methods->body(&request));
    appendFormatted(log, formatted);
  } else if (binary) {
    BodyLine line;
    const BodyLine &formatted = bnet_impl_detail_FixedString_format_2048_1(
        &line, str_Body_binary_I64u_bytes, request.methods->bodyLength(&request));
    appendFormatted(log, formatted);
  } else {
    const int limit = 1024;
    const int bodySize =
        static_cast<int>(request.methods->bodyLength(&request));
    BodyLine line;
    const int &length = std::min(bodySize, limit);
    const BodyLine &formatted = bnet_impl_detail_FixedString_format_2048_1(&line, str_Body_s, length,
                                              request.methods->body(&request));
    appendFormatted(log, formatted);
  }

  if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 2 && bnet_Logger_s_maxDetail >= 1)
    bnet_Logger_Log_bnet_BdkNetworkLogT_char(2, str_s_8, log.data());
}
} // namespace bnet
}   // namespace ns_bnet_HttpTransport_LogRequest

// @f4 0x1426d94c0
namespace ns_bnet_HttpTransport_LogResponse {
namespace bnet
{
    // src: reasoned names based on HTTP response logging
    struct Request
    {
        virtual void Reserved0() = 0;
        virtual void Reserved1() = 0;
        virtual void Reserved2() = 0;
        virtual void Reserved3() = 0;
        virtual void Reserved4() = 0;
        virtual void Reserved5() = 0;
        virtual void Reserved6() = 0;
        virtual uint64_t GetRequestId() const = 0;

        std::aligned_storage<0x215c0, 8>::type requestState;
        unsigned char failed;
    };

    struct ResponseInfo
    {
        int result;
        int status;
    };

    struct ResponseBody
    {
        const char* text;
        size_t length;
    };

    struct ResponseLogger
    {
        std::aligned_storage<0x48, 8>::type loggerState;
        const Request* request;

        void bnet_HttpTransport_LogResponse(const ResponseInfo& response, const char* headers, const ResponseBody& body);
    };

    // src: reasoned name based on inline storage for header text
    struct HeaderText
    {
        char* heapData;
        const char* heapEnd;
        const char* heapCapacityEnd;
        size_t inlineLength;
        char inlineText[128];
    };

    struct HeaderValue
    {
        const char* text;
        size_t length;
    };
}

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char str_Header_s[];
extern const char str_Body_I64u_s[];

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
int bnet_impl_StringUtil_Compare_char_uint64(const char* left, const char* right, size_t length);
void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int level, const char* format, ...);
const bnet::HeaderValue* bnet_HttpResponse_GetHeaderValue(const bnet::ResponseInfo& response, const char* name);
const bnet::HeaderText* bnet_BasicSubString_char_str(const bnet::HeaderValue& value, bnet::HeaderText& text);

// src: reasoned identification as the HTTP response logger
void bnet::ResponseLogger::bnet_HttpTransport_LogResponse(const ResponseInfo& response, const char* headers,
                                        const ResponseBody& body)
{
    const Request* activeRequest = request;
    uint64_t requestId = static_cast<uint64_t>(-1);
    if (activeRequest) {
        requestId = activeRequest->GetRequestId();
    }

    int status = response.status;
    if (status == 0 && activeRequest) {
        if (activeRequest->failed) {
            status = 500;
        }
    }

    if (bnet_Logger_s_logFct) {
        int logLevel = bnet_Logger_s_minSeverity;
        if (logLevel <= 2 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(2, "Response received (%I64u): HTTP %d", requestId, status);
            logLevel = bnet_Logger_s_minSeverity;
        }
        if (bnet_Logger_s_logFct && logLevel <= 1 && bnet_Logger_s_maxDetail >= 1) {
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(1, str_Header_s, headers);
        }
    }

    const HeaderValue* contentType = bnet_HttpResponse_GetHeaderValue(response, "Content-Type");
    if (!contentType) {
        contentType = bnet_HttpResponse_GetHeaderValue(response, "content-type");
    }
    if (contentType) {
        HeaderValue value = *contentType;
        const size_t headerLength = value.length;
        const char* const jsonType = "application/json";
        const size_t jsonLength = bnet_impl_StringUtil_CodePointLength_char(jsonType);
        HeaderText text;
        const size_t valueLength = headerLength;
        const HeaderText* converted = bnet_BasicSubString_char_str(value, text);
        const char* data = converted->heapData;
        char* const allocation = text.heapData;
        const size_t& comparisonLength = std::min(valueLength, jsonLength);
        if (converted->heapCapacityEnd == data) {
            data = converted->inlineText;
        }
        size_t compareLength;
        if (allocation) {
            compareLength = comparisonLength;
            bnet_impl_detail_ToValue_ctor_helper(allocation);
        } else {
            compareLength = comparisonLength;
        }
        if (compareLength == jsonLength && bnet_impl_StringUtil_Compare_char_uint64(data, jsonType, compareLength) == 0) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 2 && bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_bnet_BdkNetworkLogT_char(2, str_Body_I64u_s, requestId, static_cast<int>(body.length), body.text);
            }
            return;
        }
    }

    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 2 && bnet_Logger_s_maxDetail >= 1) {
        const int maxLength = 1024;
        const int bodyLength = static_cast<int>(body.length);
        bnet_Logger_Log_bnet_BdkNetworkLogT_char(2, str_Body_I64u_s, requestId, std::min(bodyLength, maxLength), body.text);
    }
}
}   // namespace ns_bnet_HttpTransport_LogResponse
