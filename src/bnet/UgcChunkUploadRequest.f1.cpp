// Functions of bnet/UgcChunkUploadRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdlib.h>

// @f4 0x142698580
struct CbBase;
struct LocalContainer;
struct Container;

void LocalAppendKV(LocalContainer* apContainer, const void* apKey, const void* apValue);
void AppendKV(Container* apContainer, const void* apKey, const void* apValue);

extern const void* bnet_UgcChunkUploadRequest_ENDPOINT;
extern const char str_X_Ugc_Content_Id[];
extern const char str_d_3[];
extern const char str_X_Ugc_Part_Num[];
extern const char str_llu[];
extern const char str_X_Upload_Id[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

namespace bnet
{
    class HttpResponseInfo;

    template <class Result, class Info>
    class Callback;

    // A pointer to heap text and its length, also addressable as one 128-bit value.
    union TextSpan
    {
        struct
        {
            char* m_data;
            uint64_t m_length;
        };
        __m128i m_bits;
    };

    // A string that formats into a stack buffer and only allocates when the text does not fit.
    class StackString
    {
    public:
        StackString()
        {
            m_text.m_data = 0;
            m_capacity = 0;
            m_reserved = 0;
            m_flags = 0;
            m_text.m_length = 0;
        }

        ~StackString()
        {
            if (m_text.m_data)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_text.m_data);
                m_text.m_bits = _mm_setzero_si128();
                m_capacity = 0;
            }
        }

        TextSpan m_text;
        uint64_t m_capacity;
        uint64_t m_reserved;
        uint16_t m_flags;
        char m_buffer[0x1f98];
    };

    void bnet_impl_detail_FixedString_format_wchar_t_4048(StackString* apResult, const char* apFormat, uint64_t auiValue);

    template <class CallbackType>
    class HttpRequest
    {
    public:
        HttpRequest(unsigned int auiMethod, const void* apUrl, const void* apHost, unsigned int auiFlags,
                    const CbBase& arCallback, bool abAuthenticated);
        virtual ~HttpRequest();

        void bnet_BaseHttpRequest_AddBNETKey();
        void bnet_BaseHttpRequest_AddFingerprint();
        void bnet_BaseHttpRequest_AddUserToken_InternalUser(const void* apBody);
        void bnet_BaseHttpRequest_AddContentType(const char* apContentType);
        void bnet_BaseHttpRequest_AddHeader_wchar_t_17_char(const char* apName, const uint64_t* apValue);

        uint8_t m_requestState[0x22660];
    };

    class UgcChunkUploadRequest : public HttpRequest<Callback<unsigned __int64, HttpResponseInfo> >
    {
    public:
        UgcChunkUploadRequest(const void* apBody, const void* apUrl, uint64_t auiContentLength, uint64_t auiChunkIndex,
                              uint64_t auiUploadId, void* apCompletion, void* apCompletionContext,
                              const CbBase& arCallback);
        virtual ~UgcChunkUploadRequest();

        void* m_completion;
        void* m_completionContext;
    };
}

// Builds the chunk upload request: binary body, content length and the two query values naming the upload and chunk.
bnet::UgcChunkUploadRequest::UgcChunkUploadRequest(const void* apBody, const void* apUrl, uint64_t auiContentLength,
                                                   uint64_t auiChunkIndex, uint64_t auiUploadId, void* apCompletion,
                                                   void* apCompletionContext, const CbBase& arCallback)
    : HttpRequest<Callback<unsigned __int64, HttpResponseInfo> >(6, apUrl, bnet_UgcChunkUploadRequest_ENDPOINT, 1, arCallback, true),
      m_completion(apCompletion),
      m_completionContext(apCompletionContext)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_InternalUser(apBody);
    bnet_BaseHttpRequest_AddContentType("application/octet-stream");
    bnet_BaseHttpRequest_AddHeader_wchar_t_17_char(str_X_Ugc_Content_Id, &auiContentLength);

    StackString uploadId;
    bnet_impl_detail_FixedString_format_wchar_t_4048(&uploadId, str_d_3, auiUploadId);
    LocalAppendKV(reinterpret_cast<LocalContainer*>(this), str_X_Ugc_Part_Num, &uploadId);

    StackString chunkIndex;
    bnet_impl_detail_FixedString_format_wchar_t_4048(&chunkIndex, str_llu, auiChunkIndex);
    AppendKV(reinterpret_cast<Container*>(this), str_X_Upload_Id, &chunkIndex);
}
