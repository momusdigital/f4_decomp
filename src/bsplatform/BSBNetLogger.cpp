// Functions of bsplatform/BSBNetLogger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <chrono>
#include <stdarg.h>
#include <stdlib.h>
#include <type_traits>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/SettingLifetime.h"
#include "types/BSLog.h"
#include "enums/BSPlatform.h"

// @f4 0x1425c3190  bsplatform/BSBNetLogger.cpp:153
namespace ns_BSPlatform_BSBNetLogger_GetCurrentTimestamp {
extern "C" __declspec(dllimport) uint64_t _Xtime_get_ticks(void);

int64_t BSPlatform_BSBNetLogger_GetCurrentTimestamp()
{
    return (int64_t)_Xtime_get_ticks() / 10000;
}
}   // namespace ns_BSPlatform_BSBNetLogger_GetCurrentTimestamp

// @f4 0x1425c31e0  bsplatform/BSBNetLogger.cpp:193
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern "C" void* BSPlatform_BSBethesdaPlatform_GetRequest(void* self, void* arg);
extern "C" void BSPlatform_BSAsyncRequestBase_SetName(void* self, void* arg);

extern "C" void BSPlatform_BSBNetLogger_SubmitRequestForLogging(void* aRequestId, void* apRequestName)
{
    void* obj = BSTSingletonSDMBase_pinstanceS_BSPlatform;
    if (*(reinterpret_cast<uint8_t*>(obj) + 0x54) != 0) {
        void* result = BSPlatform_BSBethesdaPlatform_GetRequest(obj, aRequestId);
        if (result != nullptr) {
            BSPlatform_BSAsyncRequestBase_SetName(result, apRequestName);
        }
    }
}

// @f4 0x1425c3220  bsplatform/BSBNetLogger.cpp:211
namespace ns_BSPlatform_BSBNetLogger_SubmitResponseForLogging_BNetErrorResult {
namespace bnet
{
    enum BNetError : uint64_t { BNetError_None };
}

namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    struct BSErrorLogInfo
    {
        BSErrorLogInfo(uint64_t errorCode, uint32_t resultCode, void* sourceObject) throw()
            : kind(1), a08(0), a10(0), a18(0), a20(0), error(errorCode), result(resultCode), source(sourceObject),
              a40(0), a48(0), a50(0), a58(0), a60(0)
        {
        }
        uint32_t kind;          // 0x00
        uint64_t a08;           // 0x08
        uint32_t a10;           // 0x10
        uint64_t a18;           // 0x18
        uint64_t a20;           // 0x20
        uint64_t error;         // 0x28
        uint32_t result;        // 0x30
        void* source;           // 0x38
        uint64_t a40;           // 0x40
        uint64_t a48;           // 0x48
        uint64_t a50;           // 0x50
        uint64_t a58;           // 0x58
        uint64_t a60;           // 0x60
    };

    class BSBNetEnvironment
    {
    public:
        int QMinHttpResonseStatusToLog() const;
        char data[0x44];
    };

    BNetResult GetBNetResult(bnet::BNetError error);
    void LogErrorToBNet(const BSErrorLogInfo& info, const char* message);
}

struct EnvHolder
{
    char pad00[0x10];
    BSPlatform::BSBNetEnvironment env;      // 0x10
    uint8_t enabled;                        // 0x54
};

extern EnvHolder* BSTSingletonSDMBase_pinstanceS_BSPlatform;

void BSPlatform_BSBNetLogger_SubmitResponseForLogging_BNetErrorResult(void* aOperationId, bnet::BNetError aeErrorCode)
{
    if (BSTSingletonSDMBase_pinstanceS_BSPlatform->enabled)
    {
        BSPlatform::BNetResult result = BSPlatform::GetBNetResult(aeErrorCode);
        if (BSTSingletonSDMBase_pinstanceS_BSPlatform->env.QMinHttpResonseStatusToLog() < 0 || (result != 0x6b && result != 0xf && result != 0x78))
        {
            char szLocalMessage[0x300] = { 0 };
            BSPlatform::BSErrorLogInfo logErrorInfo(aeErrorCode, result, aOperationId);
            BSPlatform::LogErrorToBNet(logErrorInfo, szLocalMessage);
        }
    }
}
}   // namespace ns_BSPlatform_BSBNetLogger_SubmitResponseForLogging_BNetErrorResult

// @f4 0x1425c3320  bsplatform/BSBNetLogger.cpp:247
namespace ns_BSPlatform_BSBNetLogger_SubmitResponseForLogging_AccountAuthenticationStatus {
namespace bnet {
enum BNetError { BNET_OK = 0 };
}

namespace BSPlatform {
enum BNetResult {};

struct BSErrorLogInfo {
  unsigned int eType;
  unsigned __int64 uiId;
  unsigned int uiCode;
  __int64 iTimestamp;
  int iHttpStatus;
  int iDetail;
  __int64 iBNetError;
  BNetResult eResult;
  unsigned __int64 uiOperationId;
  unsigned __int64 Parameters[5];
};

struct AsyncRequest {
  char pad00[0x28];
  __int64 iTimestamp;
  char pad30[0x8];
  unsigned int uiCode;
};

struct ResponseStatus {
  int eState;
  __int64 iBNetError;
  int iHttpStatus;
  int iDetail;
  char pad18[0x258 - 0x18];
};

struct AccountAuthenticationStatus {
  ResponseStatus Responses[5];
};

struct BSBNetEnvironment {
  char pad[1];
};

struct BSBethesdaPlatform {
  char pad00[0x10];
  BSBNetEnvironment Environment;
  char pad11[0x54 - 0x11];
  bool bInitialized;
};

struct BSBNetLogger {
  static void SubmitResponseForLogging(
      unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
      const AccountAuthenticationStatus &arAuthenticationStatus);
};
} // namespace BSPlatform

extern BSPlatform::BSBethesdaPlatform *BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern BSPlatform::AsyncRequest *BSPlatform_BSBethesdaPlatform_GetRequest(
    BSPlatform::BSBethesdaPlatform *self, unsigned __int64 auiRequestId);
extern int BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(BSPlatform::BSBNetEnvironment *self);
extern BSPlatform::BNetResult BSPlatform_GetBNetResult(__int64 aeErrorCode);
extern void BSPlatform_LogErrorToBNet(const BSPlatform::BSErrorLogInfo &aErrorInfo,
                          const char *apLocalOnlyMessage);

namespace BSPlatform {
// src: PC_PDB_2019 0x1425c3320
void BSBNetLogger::SubmitResponseForLogging(
    unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
    const AccountAuthenticationStatus &arAuthenticationStatus) {
  if (!BSTSingletonSDMBase_pinstanceS_BSPlatform->bInitialized)
    return;
  unsigned int uiCode = 0;
  __int64 iTimestamp = 0;
  char szLocalMessage[768] = "";
  AsyncRequest *pRequest = BSPlatform_BSBethesdaPlatform_GetRequest(BSTSingletonSDMBase_pinstanceS_BSPlatform, aOperationId);
  if (pRequest) {
    uiCode = pRequest->uiCode;
    iTimestamp = pRequest->iTimestamp;
  }
  for (unsigned __int64 i = 0; i < 5; ++i) {
    const ResponseStatus &rResponse =
        arAuthenticationStatus.Responses[(int)i];
    int eState = rResponse.eState;
    if (eState != 1) {
      if (eState != 0)
        continue;
      int iHttpStatus = rResponse.iHttpStatus;
      if (iHttpStatus < BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(&BSTSingletonSDMBase_pinstanceS_BSPlatform->Environment))
        continue;
    }
    {
      BNetResult eResult = BSPlatform_GetBNetResult(rResponse.iBNetError);
      if (BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(&BSTSingletonSDMBase_pinstanceS_BSPlatform->Environment) < 0 ||
          (eResult != 0x6b && eResult != 0xf && eResult != 0x78)) {
        BSErrorLogInfo logErrorInfo = {2,
                                       i,
                                       uiCode,
                                       iTimestamp,
                                       rResponse.iHttpStatus,
                                       rResponse.iDetail,
                                       rResponse.iBNetError,
                                       eResult,
                                       aOperationId};
        BSPlatform_LogErrorToBNet(logErrorInfo, szLocalMessage);
      }
    }
  }
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetLogger_SubmitResponseForLogging_AccountAuthenticationStatus

// @f4 0x1425c34b0  bsplatform/BSBNetLogger.cpp:309
namespace ns_BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo {
namespace bnet {
enum BNetError : __int64 { BNET_OK = 0 };

class HttpResponseInfo {
public:
  int iHttpStatus;
  int iDetail;
};
} // namespace bnet

namespace BSPlatform {
enum BNetResult {};

struct BSErrorLogInfo {
  unsigned int eType;
  unsigned __int64 uiId;
  unsigned int uiCode;
  __int64 iTimestamp;
  int iHttpStatus;
  int iDetail;
  __int64 iBNetError;
  BNetResult eResult;
  unsigned __int64 uiOperationId;
  unsigned __int64 Parameters[5];
};

struct AsyncRequest {
  char pad00[0x28];
  __int64 iTimestamp;
  char pad30[0x8];
  unsigned int uiCode;
};

struct BSBNetEnvironment {
  char pad[1];
};

struct BSBethesdaPlatform {
  char pad00[0x10];
  BSBNetEnvironment Environment;
  char pad11[0x54 - 0x11];
  bool bInitialized;
};

struct BSBNetLogger {
  static void SubmitResponseForLogging(unsigned __int64 aOperationId,
                                       bnet::BNetError aeErrorCode,
                                       const bnet::HttpResponseInfo &arHttpResponseInfo);
};
} // namespace BSPlatform

extern BSPlatform::BSBethesdaPlatform *BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern BSPlatform::AsyncRequest *BSPlatform_BSBethesdaPlatform_GetRequest(BSPlatform::BSBethesdaPlatform *self,
                                               unsigned __int64 auiRequestId);
extern int BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(BSPlatform::BSBNetEnvironment *self);
extern BSPlatform::BNetResult BSPlatform_GetBNetResult(bnet::BNetError aeErrorCode);
extern void BSPlatform_LogErrorToBNet(const BSPlatform::BSErrorLogInfo &aErrorInfo,
                          const char *apLocalOnlyMessage);

namespace BSPlatform {
// src: PC_PDB_2019 0x1425c34b0
void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId,
                                            bnet::BNetError aeErrorCode,
                                            const bnet::HttpResponseInfo &arHttpResponseInfo) {
  if (!BSTSingletonSDMBase_pinstanceS_BSPlatform->bInitialized)
    return;
  if (aeErrorCode == 0) {
    int iHttpStatus = arHttpResponseInfo.iHttpStatus;
    if (iHttpStatus < BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(&BSTSingletonSDMBase_pinstanceS_BSPlatform->Environment))
      return;
  }
  BNetResult eResult = BSPlatform_GetBNetResult(aeErrorCode);
  if (BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(&BSTSingletonSDMBase_pinstanceS_BSPlatform->Environment) >= 0 &&
      (eResult == 0x6b || eResult == 0xf || eResult == 0x78))
    return;
  unsigned int uiCode = 0;
  __int64 iTimestamp = 0;
  char szLocalMessage[768] = "";
  AsyncRequest *pRequest = BSPlatform_BSBethesdaPlatform_GetRequest(BSTSingletonSDMBase_pinstanceS_BSPlatform, aOperationId);
  if (pRequest) {
    uiCode = pRequest->uiCode;
    iTimestamp = pRequest->iTimestamp;
  }
  BSErrorLogInfo logErrorInfo = {3,
                                 0,
                                 uiCode,
                                 iTimestamp,
                                 arHttpResponseInfo.iHttpStatus,
                                 arHttpResponseInfo.iDetail,
                                 aeErrorCode,
                                 eResult,
                                 aOperationId};
  BSPlatform_LogErrorToBNet(logErrorInfo, szLocalMessage);
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo

// @f4 0x1425c3610  bsplatform/BSBNetLogger.cpp:360
namespace ns_BSPlatform_BSBNetLogger_SubmitResponseForLogging_BNetResult {
namespace BSPlatform {
struct BSBethesdaPlatform;
}
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
namespace BSPlatform {
enum BNetResult { BNET_RESULT_NONE = 0 };

class BSAsyncRequestBase {
public:
	char pad[0x28];
	const char* url;
	char pad2[0x8];
	int requestType;
};

struct BSErrorLogInfo {
	int severity;
	void* context;
	int requestType;
	const char* url;
	const char* reserved;
	unsigned __int64 flags;
	int result;
	unsigned __int64 operationId;
	unsigned __int64 extra[5];
};

struct BSBNetEnvironment {
	int QMinHttpResonseStatusToLog() const;
};

struct BSBethesdaPlatform {
	char pad[0x10];
	char envStorage[0x44];
	bool loggingEnabled;
	friend struct BSBNetLogger;
private:
	BSAsyncRequestBase* GetRequest(unsigned __int64 id) const;
};


void LogErrorToBNet(const BSErrorLogInfo& info, const char* msg);

struct BSBNetLogger {
	static void SubmitResponseForLogging(unsigned __int64 aOperationId, BNetResult aeResult, const char* apResponseMessage);
};

// src: PC_PDB_2019 0x1425c3610
void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId, BNetResult aeResult, const char* apResponseMessage)
{
	if (!BSTSingletonSDMBase_pinstanceS_BSPlatform->loggingEnabled)
		return;
	if (reinterpret_cast<const BSBNetEnvironment*>(BSTSingletonSDMBase_pinstanceS_BSPlatform->envStorage)->QMinHttpResonseStatusToLog() >= 0 && (aeResult == ::BSPlatform::BNET_ACCOUNT_NOT_LINKED || aeResult == ::BSPlatform::BNET_CANCELLED || aeResult == ::BSPlatform::BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN))
		return;
	int requestType = 0;
	const char* url = 0;
	char szLocalMessage[0x300];
	szLocalMessage[0] = 0;
	memset(szLocalMessage + 1, 0, 0x2ff);
	BSAsyncRequestBase* request = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetRequest(aOperationId);
	if (request) {
		requestType = request->requestType;
		url = request->url;
	}
	BSErrorLogInfo logErrorInfo;
	logErrorInfo.flags = 0x1000000000000ull;
	logErrorInfo.severity = 3;
	logErrorInfo.context = 0;
	logErrorInfo.requestType = requestType;
	logErrorInfo.url = url;
	logErrorInfo.reserved = 0;
	memset(logErrorInfo.extra, 0, sizeof(logErrorInfo.extra));
	logErrorInfo.result = aeResult;
	logErrorInfo.operationId = aOperationId;
	LogErrorToBNet(logErrorInfo, szLocalMessage);
}
}
}   // namespace ns_BSPlatform_BSBNetLogger_SubmitResponseForLogging_BNetResult

// @f4 0x1425c3740  bsplatform/BSBNetLogger.cpp:406
namespace ns_BSPlatform_BSBNetLogger_ShouldLogBNetResult {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern "C" int32_t BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(void* self);

extern "C" bool BSPlatform_BSBNetLogger_ShouldLogBNetResult(uint32_t aeResult)
{
    int32_t result = BSPlatform_BSBNetEnvironment_QMinHttpResonseStatusToLog(reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSPlatform) + 0x10);
    if (result >= 0) {
        if (aeResult == BSPlatform::BNET_CANCELLED || aeResult == BSPlatform::BNET_ACCOUNT_NOT_LINKED || aeResult == BSPlatform::BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_BSPlatform_BSBNetLogger_ShouldLogBNetResult

// @f4 0x1425c3790  bsplatform/BSBNetLogger.cpp:434
namespace ns_BSPlatform_LogErrorToBNet {
extern "C" __declspec(dllimport) __int64 _Xtime_get_ticks();

struct BNetState {
  char startup[10];
  bool initialized;
  char configuration[73];
  bool logErrors;
};
extern BNetState *BSTSingletonSDMBase_pinstanceS_BSPlatform;
struct BSErrorLogInfo {
  unsigned eErrorType;
  __int64 iErrorTypeParam;
  unsigned uCallNameCrc32;
  __int64 iOperationTimestamp;
  int result, detail;
  unsigned service;
  unsigned requestInfo;
  unsigned eBdkResult;
  unsigned __int64 uBdkOperationId;
  unsigned __int64 parameters[5];
};
struct LogRequest {
  void *entry, *context, *owner;
};
extern void BSPlatform_LogLocalOnlyMessage(const char *);
extern void BSsprintf_char_uint64(char *, size_t, const char *, ...);
extern void bnet_EventLog_CollectErrorData(LogRequest *, const char *);
extern void bnet_impl_Observer_Release(LogRequest *);
extern void WriteLocalLogMessage_char_bool(const char *, bool);

// src: LogErrorToBNet diagnostic and serialized error formats
void BSPlatform_LogErrorToBNet(const BSErrorLogInfo &aErrorInfo, const char *apLocalOnlyMessage) {
  if (!BSTSingletonSDMBase_pinstanceS_BSPlatform->initialized)
    BSPlatform_LogLocalOnlyMessage("LogErrorToBNet: BNet not initialized");
  if (!BSTSingletonSDMBase_pinstanceS_BSPlatform->logErrors)
    return;
  char szBuffer[1280] = "";
  __int64 timestamp =
      aErrorInfo.iOperationTimestamp ? aErrorInfo.iOperationTimestamp : _Xtime_get_ticks() / 10000;
  switch (aErrorInfo.eErrorType) {
  case BSPlatform::BdkInternal:
  case BSPlatform::BdkAuth:
  case BSPlatform::BdkStandardHttp:
    BSsprintf_char_uint64(szBuffer, sizeof(szBuffer),
                  "%u.%u.%I64i.%u.%d.%d.%u.%u.%I64u.%I64i", 1u, aErrorInfo.eErrorType,
                  aErrorInfo.iErrorTypeParam, aErrorInfo.uCallNameCrc32, aErrorInfo.result, aErrorInfo.detail,
                  aErrorInfo.service, aErrorInfo.eBdkResult, aErrorInfo.uBdkOperationId, timestamp);
    break;
  case BSPlatform::ClientSpecific:
    BSsprintf_char_uint64(szBuffer, sizeof(szBuffer),
                  "%u.%u.%I64i.%u.%I64u.%I64u.%I64u.%I64u.%I64u.%I64i", 1u,
                  aErrorInfo.eErrorType, aErrorInfo.iErrorTypeParam, aErrorInfo.uCallNameCrc32, aErrorInfo.parameters[0],
                  aErrorInfo.parameters[1], aErrorInfo.parameters[2], aErrorInfo.parameters[3],
                  aErrorInfo.parameters[4], timestamp);
    break;
  }
  if (szBuffer[0]) {
    LogRequest request;
    bnet_EventLog_CollectErrorData(&request, szBuffer);
    bnet_impl_Observer_Release(&request);
    if (apLocalOnlyMessage && *apLocalOnlyMessage) {
      char szLocalBuffer[1280] = "";
      strcat_s(szLocalBuffer, sizeof(szLocalBuffer), apLocalOnlyMessage);
      strcat_s(szLocalBuffer, sizeof(szLocalBuffer), " (");
      strcat_s(szLocalBuffer, sizeof(szLocalBuffer), szBuffer);
      strcat_s(szLocalBuffer, sizeof(szLocalBuffer), ")");
      WriteLocalLogMessage_char_bool(szLocalBuffer, true);
    } else {
      WriteLocalLogMessage_char_bool(szBuffer, true);
    }
  }
}
}   // namespace ns_BSPlatform_LogErrorToBNet

// @f4 0x1425c39c0  bsplatform/BSBNetLogger.cpp:522
namespace ns_BSPlatform_LogEventToBNet {
namespace BSPlatform {
struct BSEventLogInfo {
  int type;
  __int64 timestamp;
  const char *sessionId;
  const char *category;
  const char *eventType;
  const char *source;
  const char *payload;
};
struct LogState {
  char platformState[10];
  bool initialized;
  bool disabled;
  char productState[68];
  int productId;
  char environmentState[8];
  bool loggingEnabled;
  bool production;
};
struct LogRequest {
  void *request;
  void *owner;
  void *state;
};
} // namespace BSPlatform
extern BSPlatform::LogState * __restrict BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern void BSPlatform_LogLocalOnlyMessage(const char *);
extern int BSPlatform_QBizIntPlatformId();
extern const char *bnet_EventLogType_EnvironmentEnumToString(uint32_t);
extern void bnet_EventLog_CollectLogData(BSPlatform::LogRequest *, const char *, unsigned int,
                          const char *, const char *);
extern void bnet_impl_Observer_Release(BSPlatform::LogRequest *);
extern void WriteLocalLogMessage_char_bool(const char *, uint8_t);
int FormatTextBuffer(char *, size_t, const char *, ...);

namespace BSPlatform {
// src: PC_PDB_2019 0x1425c39c0
void LogEventToBNet(const BSEventLogInfo &aEventInfo,
                    const char *apLocalOnlyMessage) {
  if (!BSTSingletonSDMBase_pinstanceS_BSPlatform->initialized)
    BSPlatform_LogLocalOnlyMessage("LogEventToBNet: BNet not initialized");
  if (BSTSingletonSDMBase_pinstanceS_BSPlatform->loggingEnabled && !BSTSingletonSDMBase_pinstanceS_BSPlatform->disabled) {
    __int64 timestamp = aEventInfo.timestamp;
    if (!timestamp)
      timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::system_clock::now().time_since_epoch())
                      .count();
    if (aEventInfo.type == 99) {
      char szHeader[2048] = "";
      char szSessionId[260] = "null";
      if (aEventInfo.sessionId && *aEventInfo.sessionId)
        FormatTextBuffer(szSessionId, sizeof(szSessionId), "\"%s\"",
                         aEventInfo.sessionId);
      bool production = BSTSingletonSDMBase_pinstanceS_BSPlatform->production;
      int productId = BSTSingletonSDMBase_pinstanceS_BSPlatform->productId;
      __int64 milliseconds;
      const char *eventType = aEventInfo.eventType ? aEventInfo.eventType : "";
      milliseconds = timestamp % 1000;
      FormatTextBuffer(
          szHeader, sizeof(szHeader),
          "{ \"event_type\": \"%s\", \"product_id\": %d, \"environment\": "
          "\"%s\", \"platform_id\": %d, \"player_ip\": null, \"server_ip\": "
          "null, \"server_source\": null, \"server_version\": null, "
          "\"game_version\": \"%s\", \"timestamp\": %I64i, \"timestamp_ms\": "
          "%I64i, \"session_id\": %s }",
          eventType, productId, bnet_EventLogType_EnvironmentEnumToString(production ? 1 : 0),
          BSPlatform_QBizIntPlatformId(), "1.10.163.0", (timestamp / 1000), milliseconds, szSessionId);
      const char * data;
      auto t1 = aEventInfo.payload;
      data = aEventInfo.payload ? t1 : "";
      bool live = BSTSingletonSDMBase_pinstanceS_BSPlatform->production;
      const char *name = aEventInfo.eventType ? aEventInfo.eventType : "";
      LogRequest request;
      bnet_EventLog_CollectLogData(&request, name, live ? 1 : 0, szHeader, data);
      bnet_impl_Observer_Release(&request);
    }
    WriteLocalLogMessage_char_bool(apLocalOnlyMessage, true);
  }
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_LogEventToBNet

// @f4 0x1425c3c50  bsplatform/BSBNetLogger.cpp:586
namespace ns_BSPlatform_LogLocalOnlyMessage {
extern "C" __declspec(dllimport) int __cdecl vsprintf_s(char*, size_t, const char*, va_list);

extern const char* szLogFileTitle;
extern const char* szLogFileFolder;
extern bool bEnableLocalLogging_uValue_str;


extern BSLog* BSLog_ctor(BSLog*, const char*, const char*, bool, unsigned int, unsigned int);
extern BSLog tLog;
extern "C" void atexit_anonymous_namespace_WriteLocalLogMessage_tLog();

namespace
{
    // src: reasoned from the local log constructor and exit registration
    struct LocalLogRegistration
    {
        LocalLogRegistration()
        {
            BSLog_ctor(&tLog, szLogFileTitle, szLogFileFolder, true, 4, 2048);
            atexit(atexit_anonymous_namespace_WriteLocalLogMessage_tLog);
        }
    };

    // src: PC_PDB_2019 0x1425c3c50
    bool WriteLocalLogMessage(const char* apMessage, bool abFlush)
    {
        if (bEnableLocalLogging_uValue_str && *apMessage) {
            static LocalLogRegistration registration;
            return tLog.WriteEntry(apMessage, abFlush);
        }
        return false;
    }
}

namespace BSPlatform
{
    // src: reasoned from the two flags that gate local logging
    class BSBethesdaPlatform
    {
    public:
        uint64_t unk00;
        uint16_t unk08;
        bool suppressLocalLog;
        uint32_t unk0C;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint32_t unk50;
        bool forceLocalLog;
    };
}

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

namespace BSPlatform
{
    // src: PC_PDB_2019 0x1425c3c50
    void LogLocalOnlyMessage(const char* apFormat, ...)
    {
        BSBethesdaPlatform* pinstanceS = BSTSingletonSDMBase_pinstanceS_BSPlatform;
        if (pinstanceS->forceLocalLog || !pinstanceS->suppressLocalLog) {
            char szBuffer[1280] = { 0 };
            va_list ap;
            va_start(ap, apFormat);
            vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, ap);
            va_end(ap);
            WriteLocalLogMessage(szBuffer, false);
        }
    }
}
}   // namespace ns_BSPlatform_LogLocalOnlyMessage

// @f4 0x1425c3d50  bsplatform/BSBNetLogger.cpp:61
namespace ns_WriteLocalLogMessage {
// src: PC_PDB_2019 0x1425c3d50

extern unsigned char bEnableLocalLogging_uValue_str;
extern const char* szLogFileTitle;
extern const char* szLogFileFolder;
extern "C" void atexit_anonymous_namespace_WriteLocalLogMessage_tLog();
extern void* BSLog_ctor(void*, const char*, const char*, bool, unsigned int, unsigned int);
extern "C" bool BSLog_WriteEntry(void*, const char*, bool);

class BSLog
{
public:
    BSLog(const char* title, const char* folder, bool append, unsigned int maxLogs, unsigned int bufferSize)
    {
        BSLog_ctor(this, title, folder, append, maxLogs, bufferSize);
        atexit(atexit_anonymous_namespace_WriteLocalLogMessage_tLog);
    }

private:
    std::aligned_storage<0x58, 8>::type m_storage;
};

namespace
{
    // src: PC_PDB_2019 0x1425c3d50
    bool S1_BSBNetLogger(const char* apMessage, bool bShouldOutputToDebugConsole)
    {
        if (bEnableLocalLogging_uValue_str && apMessage && *apMessage) {
            static BSLog tLog(szLogFileTitle, szLogFileFolder, true, 4, 0x800);
            return BSLog_WriteEntry(&tLog, apMessage, false);
        }
        return true;
    }
}
}   // namespace ns_WriteLocalLogMessage

// @f4 0x1425c3f00  bsplatform/BSAsyncRequest.h:140
namespace ns_BSPlatform_BSAsyncRequestBase_SetName {
// src: PC_PDB_2019 0x1425c3f00

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arOther);
    const char* QString() const;

private:
    void* pData;
};

namespace BSCRC32 {
    enum ForceCaseMode {
        FORCE_NONE = 0
    };
    uint32_t GenerateCRC(uint32_t& arCRC, const char* __restrict apString, ForceCaseMode aeForceCase, uint32_t auiSeed);
}

namespace BSPlatform {

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    void SetName(const char* apName);

private:
    uint8_t reserved08[0x28];
    BSFixedString strName;      // 0x30
    uint32_t uiNameCRC;         // 0x38
};

// Stores the request name and caches its CRC for fast lookups.
void BSAsyncRequestBase::SetName(const char* apName) {
    strName = BSFixedString(apName);
    const char* pName = strName.QString();
    BSCRC32::GenerateCRC(uiNameCRC, pName, BSCRC32::FORCE_NONE, 0);
}

}
}   // namespace ns_BSPlatform_BSAsyncRequestBase_SetName

// @f4 0x142b42ac0  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_BSBNetLogger();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSBNetLogger);
}

// @f4 0x142b42ad0  bscore/bscoremath.h:46
namespace ns_init_DEG_10_BSBNetLogger {
extern float DEG_1_BSBNetLogger;
extern float real_41200000;
extern float DEG_10_BSBNetLogger;

void init_DEG_10_BSBNetLogger()
{
	DEG_10_BSBNetLogger = real_41200000 * DEG_1_BSBNetLogger;
}
}   // namespace ns_init_DEG_10_BSBNetLogger

// @f4 0x142b42af0  bscore/bscoremath.h:53
extern float DEG_1_BSBNetLogger;
extern float real_42f00000;
extern float DEG_120_BSBNetLogger;

void init_DEG_120_BSBNetLogger()
{
	DEG_120_BSBNetLogger = real_42f00000 * DEG_1_BSBNetLogger;
}

// @f4 0x142b42b10  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSBNetLogger {
extern float DEG_1_BSBNetLogger;
extern float real_43070000;
extern float DEG_135_BSBNetLogger;

void init_DEG_135_BSBNetLogger()
{
	DEG_135_BSBNetLogger = real_43070000 * DEG_1_BSBNetLogger;
}
}   // namespace ns_init_DEG_135_BSBNetLogger

// @f4 0x142b42b30  bscore/bscoremath.h:55
extern float DEG_1_BSBNetLogger;
extern float DEG_150_BSBNetLogger;

void init_DEG_150_BSBNetLogger()
{
    DEG_150_BSBNetLogger = DEG_1_BSBNetLogger * 150.0f;
}

// @f4 0x142b42b50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSBNetLogger {
extern float DEG_1_BSBNetLogger;
extern float real_41700000;
extern float DEG_15_BSBNetLogger;

void init_DEG_15_BSBNetLogger()
{
	DEG_15_BSBNetLogger = real_41700000 * DEG_1_BSBNetLogger;
}
}   // namespace ns_init_DEG_15_BSBNetLogger

// @f4 0x142b42b70  bscore/bscoremath.h:56
extern float DEG_1_BSBNetLogger;
extern float real_43340000;
extern float DEG_180_BSBNetLogger;

void init_DEG_180_BSBNetLogger()
{
	DEG_180_BSBNetLogger = real_43340000 * DEG_1_BSBNetLogger;
}

// @f4 0x142b42b90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSBNetLogger {
extern float DEG_TO_RAD_BSBNetLogger;
extern float DEG_1_BSBNetLogger;

void init_DEG_1_BSBNetLogger()
{
    DEG_1_BSBNetLogger = DEG_TO_RAD_BSBNetLogger;
}
}   // namespace ns_init_DEG_1_BSBNetLogger

// @f4 0x142b42bb0  bscore/bscoremath.h:57
extern float DEG_1_BSBNetLogger;
extern float real_43870000;
extern float DEG_270_BSBNetLogger;

void init_DEG_270_BSBNetLogger()
{
	DEG_270_BSBNetLogger = real_43870000 * DEG_1_BSBNetLogger;
}

// @f4 0x142b42bd0  bscore/bscoremath.h:48
namespace ns_init_DEG_30_BSBNetLogger {
extern float DEG_1_BSBNetLogger;
extern float real_41f00000;
extern float DEG_30_BSBNetLogger;

void init_DEG_30_BSBNetLogger()
{
	DEG_30_BSBNetLogger = real_41f00000 * DEG_1_BSBNetLogger;
}
}   // namespace ns_init_DEG_30_BSBNetLogger

// @f4 0x142b42bf0  bscore/bscoremath.h:58
extern float DEG_1_BSBNetLogger;
extern float real_43b40000;
extern float DEG_360_BSBNetLogger;

void init_DEG_360_BSBNetLogger()
{
	DEG_360_BSBNetLogger = real_43b40000 * DEG_1_BSBNetLogger;
}

// @f4 0x142b42c10  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSBNetLogger {
extern float DEG_1_BSBNetLogger;
extern float real_42340000;
extern float DEG_45_BSBNetLogger;

void init_DEG_45_BSBNetLogger()
{
	DEG_45_BSBNetLogger = real_42340000 * DEG_1_BSBNetLogger;
}
}   // namespace ns_init_DEG_45_BSBNetLogger

// @f4 0x142b42c30  bscore/bscoremath.h:45
extern float DEG_1_BSBNetLogger;
extern float real_40a00000;
extern float DEG_5_BSBNetLogger;

void init_DEG_5_BSBNetLogger()
{
	DEG_5_BSBNetLogger = real_40a00000 * DEG_1_BSBNetLogger;
}

// @f4 0x142b42c50  bscore/bscoremath.h:50
namespace ns_init_DEG_60_BSBNetLogger {
extern float DEG_1_BSBNetLogger;
extern float real_42700000;
extern float DEG_60_BSBNetLogger;

void init_DEG_60_BSBNetLogger()
{
	DEG_60_BSBNetLogger = real_42700000 * DEG_1_BSBNetLogger;
}
}   // namespace ns_init_DEG_60_BSBNetLogger

// @f4 0x142b42c70  bscore/bscoremath.h:51
extern float DEG_1_BSBNetLogger;
extern float real_42960000;
extern float DEG_75_BSBNetLogger;

void init_DEG_75_BSBNetLogger()
{
	DEG_75_BSBNetLogger = real_42960000 * DEG_1_BSBNetLogger;
}

// @f4 0x142b42c90  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSBNetLogger {
extern float DEG_1_BSBNetLogger;
extern float real_42b40000;
extern float DEG_90_BSBNetLogger;

void init_DEG_90_BSBNetLogger()
{
	DEG_90_BSBNetLogger = real_42b40000 * DEG_1_BSBNetLogger;
}
}   // namespace ns_init_DEG_90_BSBNetLogger

// @f4 0x142b42cb0  bsplatform/BSBNetLogger.cpp:38
namespace ns_init_bEnableLocalLogging {
// src: placeholder name init_bEnableLocalLogging (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42cb0)

extern SettingT<INISettingCollection> bEnableLocalLogging;
extern void atexit_bEnableLocalLogging();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&bEnableLocalLogging);
    }
};

int init_bEnableLocalLogging()
{
    reinterpret_cast<SettingInit &>(bEnableLocalLogging).SettingInit::SettingInit();
    return atexit(atexit_bEnableLocalLogging);
}
}   // namespace ns_init_bEnableLocalLogging

// @f4 0x142c04b20
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSBNetLogger()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c04b30
namespace ns_atexit_bEnableLocalLogging {
extern SettingT<INISettingCollection> bEnableLocalLogging;

// Atexit destructor of the INI setting bEnableLocalLogging (BSBNetLogger.cpp).
// src: PC_PDB_2019 0x142c04b30
void atexit_bEnableLocalLogging()
{
    bEnableLocalLogging.~SettingT();
}
}   // namespace ns_atexit_bEnableLocalLogging

// @f4 0x142c04b80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tLog;
void BSLog_dtor(void *object);

void atexit_anonymous_namespace_WriteLocalLogMessage_tLog() { BSLog_dtor(&tLog); }
