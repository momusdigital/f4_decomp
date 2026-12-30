// Functions of bnet/UsernameValidationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14265cd20
namespace bnet
{
    typedef uint64_t ErrorCode;

    struct HttpResponse
    {
        int transportStatus;
        int statusCode;
    };

    class JsonObject;
    class RequestContext;

    struct UsernameValidationResult
    {
        void* pCallbackContext;
        void* pCallbackInvoker;

        struct Validation
        {
            bool hasResult;
            bool valid;
        } validation;

        ErrorCode error;
    };

    struct RequestContinuation
    {
        ~RequestContinuation();

        UsernameValidationResult* pResult;
        void (*pInvoke)(UsernameValidationResult*);
    };

    class UsernameValidationRequest
    {
    public:
        virtual ~UsernameValidationRequest();
        virtual void Start();
        virtual void Cancel();
        virtual RequestContinuation OnResponse(HttpResponse& response, RequestContext* context);
        virtual RequestContinuation OnResponseError(ErrorCode error);
        virtual const char* GetErrorMessage(int statusCode, int serviceCode);
        virtual void LogError(const char* message);

    private:
        unsigned char HttpRequestStorage[0x22640];
        UsernameValidationResult* pResult;
    };
}

void bnet_HttpRequest_SetResponseInfo_bool(bnet::UsernameValidationRequest* request, bnet::HttpResponse& response,
    bnet::HttpResponse& source, bnet::RequestContext* context, unsigned int flags);
int bnet_HttpResponse_GetCode(bnet::HttpResponse& response);
bnet::ErrorCode bnet_StatusCodeToUslError(int httpStatus, int serviceStatus);
bool bnet_HttpResponse_HasError(const bnet::HttpResponse& response);
bnet::JsonObject& bnet_HttpResponse_GetData(bnet::HttpResponse& response);
int bnet_ElementNode_GetBool(bnet::JsonObject& object, const char* key, bool& value);
bnet::RequestContinuation bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(bnet::UsernameValidationResult*& result);

// src: RTTI (class), response handling (method)
bnet::RequestContinuation bnet::UsernameValidationRequest::OnResponse(HttpResponse& response, RequestContext* context)
{
    bnet_HttpRequest_SetResponseInfo_bool(this, response, response, context, 0);

    const int httpStatus = response.statusCode;
    const ErrorCode error = bnet_StatusCodeToUslError(httpStatus, bnet_HttpResponse_GetCode(response));
    bool valid = false;
    if (bnet_HttpResponse_HasError(response))
    {
        UsernameValidationResult* const callback = pResult;
        callback->validation.hasResult = true;
        callback->validation.valid = false;
        return OnResponseError(error);
    }

    JsonObject& json = bnet_HttpResponse_GetData(response);
    if (bnet_ElementNode_GetBool(json, "valid", valid) != 0)
    {
        UsernameValidationResult* const callback = pResult;
        callback->validation.hasResult = true;
        callback->validation.valid = false;
        LogError("\"valid\" not found in Json");
        const ErrorCode missingField = 0x2000000000005ULL;
        return OnResponseError(missingField);
    }

    UsernameValidationResult*& result = pResult;
    result->error = error;
    UsernameValidationResult* const callback = result;
    callback->validation.hasResult = true;
    callback->validation.valid = valid;
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(result);
}
