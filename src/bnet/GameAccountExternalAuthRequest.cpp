// Functions of bnet/GameAccountExternalAuthRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <ctype.h>
#include <stdint.h>

// @f4 0x1426c7eb0
namespace ns_bnet_GameAccountExternalAuthRequest_ctor {
struct CbBase;
struct WRef { void* p; };
struct ErrorText { char* data; size_t length; char local[16]; };
struct SessionError { char state[0xc60]; ErrorText message; };
bool bnet_BaseHttpRequest_HasBNETKey(void*);
size_t bnet_impl_StringUtil_CodePointLength_char(const char*);
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(ErrorText*,const char*,size_t);
void bnet_BaseHttpRequest_AddBEAMKey(void*);
void bnet_BaseHttpRequest_AddPlatform(void*);
void bnet_impl_JsonBuilder_ObjectBegin(void*);
void bnet_impl_JsonBuilder_AddKeyValue_char(void*,const char*,const char*);
void bnet_impl_JsonBuilder_ObjectEnd(void*);
int bnet_GetUnlocalizedLanguage(int);
const char* bnet_LanguageEnumToString(int);
extern const char str_xb1[], str_ps4[], str_empty[];
extern unsigned char bnet_GameAccountExternalAuthRequest_vftable[];
struct ExternalCredentials { void* provider; unsigned scheme; const char* token; size_t length; const char* inlineMarker; size_t capacity; char inlineToken[16]; };
struct OptionalLanguage { int code; bool present; OptionalLanguage(const OptionalLanguage& other):code(other.code),present(other.present) {} ~OptionalLanguage() { if (present) present=false; } };
namespace bnet {
class SessionTokenRequest {
public:
    SessionTokenRequest(const void*,const void*,const CbBase&);
    virtual ~SessionTokenRequest();
protected:
    char requestData[0x215d0];
    char payload[0x1070];
    SessionError* error;
    char responseData[16];
    unsigned __int64 status;
};
class SessionExternalAuthRequest : public SessionTokenRequest {
public:
    SessionExternalAuthRequest(const void*, const ExternalCredentials&,const char*,const void*,OptionalLanguage,const CbBase&);
};
SessionExternalAuthRequest::SessionExternalAuthRequest(const void* session,const ExternalCredentials& credentials,const char* clientId,const void*,OptionalLanguage language,const CbBase& callback)
: SessionTokenRequest(session,"/game-account/external-login",callback) {
    *(void**)this = bnet_GameAccountExternalAuthRequest_vftable;
    if (bnet_BaseHttpRequest_HasBNETKey(this) || *clientId) {
        bnet_BaseHttpRequest_AddBEAMKey(this);
        bnet_BaseHttpRequest_AddPlatform(this);
        WRef writer={payload};
        bnet_impl_JsonBuilder_ObjectBegin(writer.p);
        const char* scheme;
        switch(credentials.scheme) {
        case 0: scheme=str_xb1; break;
        case 1: scheme=str_ps4; break;
        case 2: scheme="steam"; break;
        case 3: scheme="google"; break;
        default: scheme=str_empty; break;
        }
        bnet_impl_JsonBuilder_AddKeyValue_char(writer.p,"scheme",scheme);
        bnet_impl_JsonBuilder_AddKeyValue_char(writer.p,"token",credentials.inlineMarker==credentials.token ? credentials.inlineToken : credentials.token);
        if (clientId && *clientId) bnet_impl_JsonBuilder_AddKeyValue_char(writer.p,"client_id",clientId);
        if (language.present) bnet_impl_JsonBuilder_AddKeyValue_char(writer.p,"language",bnet_LanguageEnumToString(bnet_GetUnlocalizedLanguage(language.code)));
        bnet_impl_JsonBuilder_ObjectEnd(writer.p);
    } else {
        status = 0x1000000000002ull;
        ErrorText& message=error->message;
        if (!message.length) {
            message.length=0;
            message.local[0]=0;
            bnet_impl_detail_FixedString_Append_char_512_0_uint64(&message,"Missing OAuth client id",bnet_impl_StringUtil_CodePointLength_char("Missing OAuth client id"));
        }
    }
}
}
}   // namespace ns_bnet_GameAccountExternalAuthRequest_ctor

// @f4 0x1426c8070
namespace ns_bnet_GameAccountExternalAuthRequest_dtor {
void FreeDefaultAlignedAllocation(void* a_ptr);

namespace bnet_std { struct void_t {}; }

namespace bnet
{
	class HttpResponseInfo;
	class SessionAuthResult;

	struct RequestBuffers
	{
		~RequestBuffers() { bnet_impl_JsonBuilder_dtor(); }
		void bnet_impl_JsonBuilder_dtor();
		uint8_t unk00[0x1070];
	};

	class __declspec(novtable) HttpRequestBase
	{
	public:
		virtual ~HttpRequestBase() { bnet_BaseHttpRequest_dtor(); }
		void bnet_BaseHttpRequest_dtor();
		uint8_t unk08[0x215D0];
	};

	template <class R, class A> class Callback
	{
	public:
		~Callback()
		{
			if (release)
				release(context);
			context = 0;
		}
		void* context;
		void (*release)(void*);
	};

	template <class C> class HttpRequest : public HttpRequestBase
	{
	public:
		virtual ~HttpRequest() {}
		static void operator delete(void* a_ptr) { FreeDefaultAlignedAllocation(a_ptr); }

		RequestBuffers buffers;  // 215D8
		C callback;              // 22648
	};

	template class HttpRequest<Callback<SessionAuthResult, HttpResponseInfo> >;
}
}   // namespace ns_bnet_GameAccountExternalAuthRequest_dtor
