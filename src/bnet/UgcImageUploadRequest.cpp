// Functions of bnet/UgcImageUploadRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142628cf0
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct CbBase;

struct UrlText {
	char* pFirst;
	char* pLast;
	char* pCapacityEnd;
	uint64_t uiLength;
	char acInline[4000];
	uint64_t unkFC0;
	uint64_t unkFC8;

	size_t capacity() const { return pCapacityEnd - pFirst; }
	const char* c_str() const { return capacity() == 0 ? acInline : pFirst; } // Q14: capacity() test, not a pointer compare, for the original registers

	~UrlText() throw()
	{
		if (pFirst)
			bnet_impl_detail_ToValue_ctor_helper(pFirst);
	}
};

UrlText bnet_BuildUrl_char(const char* apMediaId);

// Q14: one-field wrapper around the size argument, kept to get the original code.
struct UploadSize {
	unsigned __int64 uiValue;
	operator unsigned __int64() const { return uiValue; }
};

namespace bnet {
namespace UgcType {
enum UploadStatus {};
}
class HttpResponseInfo;
template <class S, class I>
class Callback;

template <class C>
class UgcUploadRequest {
public:
	virtual ~UgcUploadRequest();
	UgcUploadRequest(const void* a1, const void* a2, const char* a3, const char* a4, const void* a6, unsigned __int64 a7, const void* apUrl, const CbBase& a8);
};

typedef UgcUploadRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> > UploadBase;

class UgcImageUploadRequest : public UploadBase {
public:
	UgcImageUploadRequest(const void* a1, const void* a2, const char* a3, const char* a4, const char* apMediaId, const void* a6, UploadSize a7, const CbBase& a8);
	virtual ~UgcImageUploadRequest();
};

// src: RTTI (bnet::UgcImageUploadRequest)
UgcImageUploadRequest::UgcImageUploadRequest(const void* a1, const void* a2, const char* a3, const char* a4, const char* apMediaId, const void* a6, UploadSize a7, const CbBase& a8)
	: UploadBase(a1, a2, a3, a4, a6, a7, bnet_BuildUrl_char(apMediaId).c_str(), a8)
{
}

}
