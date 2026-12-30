// Functions of bnet/IsAccountLinkableRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142656200
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}

// @f4 0x142656470
// twin propagate: copied from matched 0x14264cd40 (byte-identical normalised body), references renamed positionally

struct LegalDocResponse {
  char pad0[0x248];
  char additionalInfo[1];
};

struct AcceptLegalDocRequest {
  char pad0[0x22648];
  const LegalDocResponse *response;
};

extern const char str_Possible_causes_Empty_or_malformed_JSON[];
extern const char str_Possible_causes_Invalid_or_missing_X_Cli[];
extern const char *bnet_BaseHttpRequest_GetAdditionalInfo(const AcceptLegalDocRequest *, int, int);

static const char *GetStatusInfo(int statusCode)
{
  switch (statusCode) {
  case 400:
    return str_Possible_causes_Empty_or_malformed_JSON;
  case 401:
    return str_Possible_causes_Invalid_or_missing_X_Cli;
  default:
    return 0;
  }
}

const char *bnet_IsAccountLinkableRequest_GetAdditionalInfo(const AcceptLegalDocRequest *self, int statusCode, int errorCode)
{
  const char *info = GetStatusInfo(statusCode);
  if (info) {
    return info;
  }
  if (self->response) {
    return self->response->additionalInfo;
  }
  return bnet_BaseHttpRequest_GetAdditionalInfo(self, statusCode, errorCode);
}
