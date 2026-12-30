// Functions of bnet/FileDownloader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x14261fce0
// src: reasoned names for the WinHTTP request arguments.
typedef void* HttpHandle;
typedef void (__stdcall *HttpStatusCallback)(HttpHandle, uintptr_t, unsigned long, void*, unsigned long);

extern "C" {
__declspec(dllimport) HttpHandle __stdcall WinHttpOpenRequest(
    HttpHandle connection, const wchar_t* verb, const wchar_t* objectName,
    const wchar_t* version, const wchar_t* referrer, const wchar_t** acceptTypes,
    unsigned long flags);
__declspec(dllimport) HttpStatusCallback __stdcall WinHttpSetStatusCallback(
    HttpHandle request, HttpStatusCallback callback, unsigned long notifications, uintptr_t reserved);
__declspec(dllimport) int __stdcall WinHttpSetTimeouts(
    HttpHandle request, int resolveTimeout, int connectTimeout, int sendTimeout, int receiveTimeout);
__declspec(dllimport) int __stdcall WinHttpSetOption(
    HttpHandle request, unsigned long option, void* value, unsigned long size);
__declspec(dllimport) int __stdcall WinHttpSendRequest(
    HttpHandle request, const wchar_t* headers, unsigned long headersLength, void* data,
    unsigned long dataLength, unsigned long totalLength, uintptr_t context);

void __stdcall bnet_FileDownloader_StatusCallback(HttpHandle, uintptr_t, unsigned long, void*, unsigned long);
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* text);
int bnet_impl_StringUtil_Compare_char_uint64(const char* text, const char* prefix, size_t prefixLength);
void bnet_Logger_Log_bnet_BdkNetworkLogT_wchar_t(int level, const wchar_t* format, ...);
struct DownloadError { int64_t code; }; // src: reasoned
DownloadError bnet_WindowsToSDKError_GetLastError();
bool bnet_GlobalInfo_IsSslCertificateIgnored(bool* settings);
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char* bnet_ConnectionInfo_HTTPS_PREFIX;
extern int bnet_ConnectionInfo_HTTPS_PREFIX_SIZE;
extern const char str_empty[];
extern const wchar_t str_Start_downloading_file_ls[];
extern const wchar_t str_GET_2[];

// src: reasoned names for string storage and its inline character buffer.
template <class Char, size_t Capacity>
struct DownloadStringBuffer {
    Char* allocated;
    Char* writePosition;
    Char* end;
    size_t length;
    Char characters[Capacity];

    void Release() {
        if (allocated) {
            bnet_impl_detail_ToValue_ctor_helper(allocated);
            allocated = 0;
            writePosition = 0;
            end = 0;
        }
    }

    const Char* GetText() const {
        return static_cast<size_t>(end - allocated) > 0 ? allocated : characters;
    }
};

template <class Char, size_t Capacity>
struct DownloadString : DownloadStringBuffer<Char, Capacity> {
    ~DownloadString() {
        this->Release();
    }
};

struct FixedString : DownloadStringBuffer<char, 256> {
    explicit FixedString(const wchar_t* text) {
        allocated = 0;
        end = 0;
        length = 0;
        characters[0] = 0;
        writePosition = allocated;
        AssignWChar(text, bnet_impl_StringUtil_CodePointLength_wchar_t(text) + 1);
    }

    ~FixedString() {
        Release();
    }

    void AssignWChar(const wchar_t* text, size_t count);
};

namespace bnet {

struct DownloadEndpoint;
extern "C" void bnet_ConnectionInfo_Server_ctor_3(DownloadEndpoint* endpoint);
extern "C" void bnet_ConnectionInfo_SetServer_2(const char* url, unsigned short port, const char* defaultPath,
                             DownloadEndpoint* endpoint);

// src: reasoned names for the parsed URL and connection parameters.
struct DownloadEndpoint {
    DownloadStringBuffer<wchar_t, 128> host;
    DownloadStringBuffer<wchar_t, 128> authority;
    unsigned short port;
    bool secure;
    unsigned int flags;
    DownloadStringBuffer<char, 2048> resource;
    size_t resourceLength;

    DownloadEndpoint() {
        bnet_ConnectionInfo_Server_ctor_3(this);
    }

    ~DownloadEndpoint() {
        resource.Release();
        authority.Release();
        host.Release();
    }
};

// src: reasoned names for the WinHTTP handles and request state.
struct DownloadConnection {
    HttpHandle session;
    HttpHandle connection;
    bool secure;
    HttpHandle request;
    HttpHandle previousRequest;
    bool started;
    long completed;
    long sent;
    long stopped;
    uintptr_t statusContext;
};

extern "C" DownloadError bnet_HttpConnection_Connect(DownloadConnection* connection, DownloadEndpoint* endpoint,
                                 uintptr_t* statusContext);

class FileDownloader;
extern "C" void bnet_Job_DoStart(FileDownloader* downloader);
extern "C" void bnet_FileDownloader_AbortRequest(FileDownloader* downloader);

// src: RTTI
class FileDownloader {
public:
    virtual ~FileDownloader();
    virtual void DoStart();
    virtual void Pause(); // src: reasoned
    virtual void Cancel(); // src: reasoned
    virtual void ReportError(int64_t error); // src: reasoned

private:
    // src: reasoned names for the downloader's job and URL state.
    std::aligned_storage<0x160, 8>::type jobState;
    DownloadString<wchar_t, 256> url;
    std::aligned_storage<0x18, 8>::type urlState;
    void* server;
    std::aligned_storage<0x18, 8>::type serverState;
    long state;
    DownloadConnection http;
};

// Starts the request for the download URL. The original name is unknown.
void FileDownloader::DoStart() {
    bnet_Job_DoStart(this);
    http.started = true;

    const long currentState = _InterlockedOr(&state, 0);
    if (currentState == 2) {
        return;
    }
    if (!server) {
        _InterlockedExchange(&http.stopped, 1);
        return;
    }

    DownloadEndpoint endpoint;
    int port = 80;
    const wchar_t* urlText = url.GetText();
    FixedString requestUrl(urlText);
    if (bnet_impl_StringUtil_Compare_char_uint64(requestUrl.GetText(), bnet_ConnectionInfo_HTTPS_PREFIX, bnet_ConnectionInfo_HTTPS_PREFIX_SIZE) == 0) {
        port = 443;
    }
    bnet_ConnectionInfo_SetServer_2(requestUrl.GetText(), static_cast<unsigned short>(port), str_empty, &endpoint);

    DownloadError error = bnet_HttpConnection_Connect(&http, &endpoint, &http.statusContext);
    if (error.code) {
        ReportError(error.code);
        return;
    }

    size_t objectOffset = endpoint.host.length + 1;
    const size_t prefixLength = endpoint.secure ? 8 : 7; // "https://" or "http://"
    objectOffset += prefixLength;
    unsigned long requestFlags = 0;
    if (http.secure) {
        requestFlags = 0x800000;
    }
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 2 && bnet_Logger_s_maxDetail >= 1) {
        bnet_Logger_Log_bnet_BdkNetworkLogT_wchar_t(2, str_Start_downloading_file_ls, url.GetText());
    }

    http.request = WinHttpOpenRequest(http.connection, str_GET_2, url.GetText() + objectOffset,
                                     0, 0, 0, requestFlags);
    if (!http.request) {
        ReportError(bnet_WindowsToSDKError_GetLastError().code);
        return;
    }
    if (WinHttpSetStatusCallback(http.request, bnet_FileDownloader_StatusCallback, 0xffffffff, 0) ==
        reinterpret_cast<HttpStatusCallback>(static_cast<intptr_t>(-1))) {
        ReportError(bnet_WindowsToSDKError_GetLastError().code);
        bnet_FileDownloader_AbortRequest(this);
        return;
    }
    if (!WinHttpSetTimeouts(http.request, -1, -1, -1, -1)) {
        ReportError(bnet_WindowsToSDKError_GetLastError().code);
        return;
    }

    bool settings;
    if (bnet_GlobalInfo_IsSslCertificateIgnored(&settings)) {
        unsigned long securityFlags = 0x3300;
        WinHttpSetOption(http.request, 31, &securityFlags, sizeof(securityFlags));
    }
    unsigned long secureProtocols = 0xa80;
    WinHttpSetOption(http.request, 84, &secureProtocols, sizeof(secureProtocols));

    if (!WinHttpSendRequest(http.request, 0, 0, 0, 0, 0, reinterpret_cast<uintptr_t>(this))) {
        ReportError(bnet_WindowsToSDKError_GetLastError().code);
        return;
    }
    if (http.request) {
        _InterlockedExchange(&http.sent, 1);
    }
}

} // namespace bnet
