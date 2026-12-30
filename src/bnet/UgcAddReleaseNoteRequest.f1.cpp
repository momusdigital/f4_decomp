// Functions of bnet/UgcAddReleaseNoteRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14263edd0
// ApplyResponse: bnet::UgcAddReleaseNoteRequest, virtual function slot 3.

namespace bnet
{
typedef unsigned long long ErrorCode;

inline ErrorCode MakeErrorCode(unsigned int auiCategory, unsigned int auiCode)
{
    return ((unsigned long long)auiCategory << 32) | auiCode;
}

template <class T> class UniquePtr;
class BaseCallback;
template <> class UniquePtr<BaseCallback>
{
public:
    void* pImpl;
    ~UniquePtr();
};
typedef UniquePtr<BaseCallback> Result;

struct JsonValue
{
    int iType;
    unsigned int uiCode;
};

struct ReleaseNote
{
    void* pFirst;
    char data[0x328];
};

void bnet_UgcReleaseNote_dtor(ReleaseNote* apNote);                                // ~ReleaseNote
ReleaseNote* bnet_UgcReleaseNote_operator_assign(ReleaseNote* apNote, const ReleaseNote* apOther);  // ReleaseNote::operator=

struct ParseInfo
{
    unsigned long long uiLine;
    unsigned long long uiColumn;
    char szMessage[0x200];
};

struct ReleaseNoteData
{
    char pad0[0x10];
    bool bValid;               // 10
    ReleaseNote kNote;         // 18
    ErrorCode kRequestError;   // 348
};

inline void DestroyElement(ReleaseNote* apElement)
{
    if (apElement)
        bnet_UgcReleaseNote_dtor(apElement);
}

}  // namespace bnet

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet
{
template <class T, unsigned int N>
struct InlineVector
{
    InlineVector() : pBegin(0), pEnd(0), uiCapacity(0), uiSize(0) {}
    __forceinline ~InlineVector()
    {
        Clear();
        if (pBegin)
        {
            T* pLast = pEnd;
            for (T* p = pBegin; p != pLast; ++p)
                DestroyElement(p);
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
        }
    }

    __forceinline void Clear()
    {
        if (pBegin == pEnd)
        {
            T* pStorage = (T*)kStorage;
            for (unsigned long long i = 0; i < uiSize; ++i)
                bnet_UgcReleaseNote_dtor(&pStorage[i]);
        }
        else
        {
            T* p = pBegin;
            T* pLast = pEnd;
            do
            {
                DestroyElement(p);
                ++p;
            } while (p != pLast);
            pEnd = pBegin;
        }
        uiSize = 0;
    }

    T* Data() { return pBegin != pEnd ? pBegin : (T*)kStorage; }

    T* pBegin;
    T* pEnd;
    unsigned long long uiCapacity;
    unsigned long long uiSize;
    char kStorage[sizeof(T) * N];
};

uint32_t bnet_HttpResponse_GetCode(JsonValue* apJson);
ErrorCode StatusCodeToUslError(unsigned int auiCode, uint32_t auiKind);
bool bnet_HttpResponse_HasError(JsonValue* apJson);
void* bnet_HttpResponse_GetData(JsonValue* apJson);
int bnet_ElementNode_GetNode(void* apObject, const char* apKey, void** appValue);
void bnet_UgcConverter_ConvertReleaseNoteArray(void* apValue, InlineVector<ReleaseNote, 10>* apNotes, ErrorCode* apError, ParseInfo* apInfo);

struct ReleaseNoteData;
Result bnet_impl_UniquePtrFactory_StaticCast_UgcReleaseNote(ReleaseNoteData* const& apData);

class UgcAddReleaseNoteRequest
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual Result ApplyResponse(JsonValue* apJson);
    virtual Result MakeResult(ErrorCode akError);  // 20
    virtual void Unk_05();
    virtual void Log(const char* apMessage);  // 30

    void bnet_HttpRequest_SetResponseInfo_UgcReleaseNote(JsonValue* apJson);

    char pad8[0x22648 - 0x8];
    ReleaseNoteData* pData;  // 22648
};

Result UgcAddReleaseNoteRequest::ApplyResponse(JsonValue* apJson)
{
    bnet_HttpRequest_SetResponseInfo_UgcReleaseNote(apJson);
    unsigned int uiCode = apJson->uiCode;
    ErrorCode kRequestError = StatusCodeToUslError(uiCode, bnet_HttpResponse_GetCode(apJson));
    if (bnet_HttpResponse_HasError(apJson))
        return MakeResult(kRequestError);

    void* pResponse;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(apJson), "platform.response", &pResponse))
    {
        Log("\"platform.response\" not found in Json");
        return MakeResult(MakeErrorCode(0x20000, 5));
    }

    InlineVector<ReleaseNote, 10> kNotes;
    ErrorCode kParseError;
    ParseInfo kInfo;
    kInfo.uiColumn = 0;
    kInfo.szMessage[0] = 0;
    bnet_UgcConverter_ConvertReleaseNoteArray(pResponse, &kNotes, &kParseError, &kInfo);
    if (kParseError)
    {
        Log(kInfo.szMessage);
        return MakeResult(kParseError);
    }
    if (kNotes.uiSize != 1)
    {
        Log("Expected only one release note in response");
        return MakeResult(MakeErrorCode(0x20000, 6));
    }

    ReleaseNote* pNote = kNotes.Data();
    ReleaseNoteData* pReleaseData = pData;
    pReleaseData->bValid = true;
    bnet_UgcReleaseNote_operator_assign(&pReleaseData->kNote, pNote);
    pData->kRequestError = kRequestError;
    return bnet_impl_UniquePtrFactory_StaticCast_UgcReleaseNote(pData);
}
}  // namespace bnet
