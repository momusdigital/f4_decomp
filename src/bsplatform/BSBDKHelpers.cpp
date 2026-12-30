// Functions of bsplatform/BSBDKHelpers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/Accessor.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/Less.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnedObject.h"
#include "shared/ScatterEntry.h"
#include "shared/TableEntry.h"
#include "enums/BSPlatform.h"

// @f4 0x14259bba0
namespace ns_FormatWideStringV {
extern "C" __declspec(dllimport) int __cdecl _vswprintf_c_l(wchar_t* buffer, size_t count, const wchar_t* format, void* locale, va_list arguments);

// Formats into the wide buffer with the current locale (_vswprintf_c_l without a locale).
int FormatWideStringV(wchar_t* buffer, size_t count, const wchar_t* format, va_list arguments)
{
    return _vswprintf_c_l(buffer, count, format, 0, arguments);
}
}   // namespace ns_FormatWideStringV

// @f4 0x14259bdb0  bsplatform/BSBDKHelpers.cpp:38
uint8_t BSPlatform_ConvertBdk(int value)
{
    switch (value)
    {
    case 1: return 0;
    case 2: return 1;
    case 3: return 2;
    case 4: return 6;
    case 5: return 3;
    case 6: return 4;
    case 7: return 5;
    default: return 8;
    }
}

// @f4 0x14259be10  bsplatform/BSBDKHelpers.cpp:61
namespace ns_BSPlatform_GetBDKPlatform {
// Maps 0 to 3, 1 to 2 and 2 to 1; anything else gives 3.  src: reasoned name
int ReverseThreeWayIndex(int aePlatform)
{
    switch (aePlatform) {
    case BSPlatform::BNET_WINDOWS:
        return 3;
    case BSPlatform::BNET_PS4:
        return 2;
    case BSPlatform::BNET_XB1:
        return 1;
    default:
        return 3;
    }
}
}   // namespace ns_BSPlatform_GetBDKPlatform

// @f4 0x14259be40  bsplatform/BSBDKHelpers.cpp:79
// src: reasoned name. The only caller passes the result as the reason of a "bnet::Ugc::Flag" request from BSModsManager;
// reasons 1..7 carry over unchanged and anything else becomes 0.
int ToBNetUgcFlagReason(int reason)
{
    switch (reason) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    default: return 0;
    }
}

// @f4 0x14259beb0  bsplatform/BSBDKHelpers.cpp:102
// Maps a kind to a value (1 -> 1; 2 -> 2; 3 -> 3; 4 -> 4; 5 -> 5; 6 -> 6; 7 -> 7; 8 -> 8; 9 -> 9; 10 -> 10; 11 ->
// 11; 12 -> 12; 13 -> 13; 14 -> 14; 15 -> 15; 16 -> 16; anything else -> 0). Real names unknown.

int32_t BSPlatform_GetBDKSortType(int32_t kind)
{
    switch (kind) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    case 11:
        return 11;
    case 12:
        return 12;
    case 13:
        return 13;
    case 14:
        return 14;
    case 15:
        return 15;
    case 16:
        return 16;
    case 0:
        return 0;
    default:
        return 0;
    }
}

// @f4 0x14259bf80  bsplatform/BSBDKHelpers.cpp:134
namespace ns_BSPlatform_GetBDKSortOrder {
// Is the value 0x10?
int BSPlatform_GetBDKSortOrder(int aeSearchOrder)
{
	return aeSearchOrder == 0x10;
}
}   // namespace ns_BSPlatform_GetBDKSortOrder

// @f4 0x14259bf90  bsplatform/BSBDKHelpers.cpp:150
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);
extern "C" const char str_esmx;
extern "C" const char str_es_419;
extern "C" const char str_ptbr;
extern "C" const char str_pt_BR;

extern "C" const char* BSPlatform_GetBDKLanguageFromBGSLanguage(const char* name)
{
    if (_stricmp(name, &str_esmx) == 0) {
        return &str_es_419;
    }
    if (_stricmp(name, &str_ptbr) == 0) {
        return &str_pt_BR;
    }
    return name;
}

// @f4 0x14259bff0  bsplatform/BSBDKHelpers.cpp:173
// Maps 1 to 2 and 2 to 1; anything else gives 0.  src: reasoned name
// What the values stand for is not known yet.
int SwapOneAndTwo(int value)
{
    switch (value) {
    case 1:
        return 2;
    case 2:
        return 1;
    default:
        return 0;
    }
}

// @f4 0x14259c010  bsplatform/BSBDKHelpers.cpp:236
namespace ns_BSPlatform_GetBNetResult {
struct ResultMapping {
    uint64_t serviceCode;
    uint32_t result;
};
struct ResultMap;
extern ResultMapping arrayBNetResultMapping_BSBDKHelpers[317];
extern uint32_t S1_BSBDKHelpers;
extern bool binit_BSBDKHelpers;
extern ResultMap mapBNetResultMapping_BSBDKHelpers;

ResultMapping* std_make_pair_bnet_BNetError_BSPlatform_BNetResult(ResultMapping*, const uint64_t&, const uint32_t&);
ResultMapping* std_pair_bnet_BNetError_BSPlatform_BNetResult_ctor_BSBDKHelpers(ResultMapping*, const ResultMapping*, int);
void BSTStaticHashMap_ctor_bnet(ResultMap*);
int atexit_atonexit(void (*)());
void atexit_BSPlatform_GetBNetResult_mapBNetResultMapping();
void BSTHashMapBase_SetAt_bnet(ResultMap*, const uint64_t*, const uint32_t*);
void BSTHashMapBase_GetAt_bnet(ResultMap*, const uint64_t*, uint32_t*);

static void InitializeMapping(ResultMapping& dest, uint64_t code, uint32_t value) {
    dest.serviceCode = code;
    dest.result = value;
}

uint32_t BSPlatform_GetBNetResult(uint64_t aeErrorCode) {
    uint32_t eresult;
    uint32_t initialized = S1_BSBDKHelpers;
    if (!(initialized & 1)) {
        S1_BSBDKHelpers = initialized |= 1;
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[0], 0x0000000000000000ull, 0); // Success
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[1], 0x0001000000000000ull, 4); // Unknown
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[2], 0x0001000000000001ull, 6); // SystemInactive
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[3], 0x0001000000000002ull, 3); // InvalidArgument
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[4], 0x0003000000000000ull, 8); // InvalidURL
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[5], 0x0003000000000001ull, 9); // UnrecognizedUrlScheme
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[6], 0x0003000000000002ull, 10); // UnknownMethod
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[7], 0x0003000000000004ull, 11); // AlreadyConnected
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[8], 0x0003000000000005ull, 12); // CannotConnect
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[9], 0x0003000000000006ull, 13); // Timeout
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[10], 0x0003000000000007ull, 14); // DnsError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[11], 0x0003000000000008ull, 15); // Cancelled
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[12], 0x0002000000000000ull, 16); // ClientError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[13], 0x0002000000000001ull, 17); // ServerError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[14], 0x0002000000000002ull, 18); // UnknownStatus
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[15], 0x0002000000000003ull, 19); // UserExpired
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[16], 0x0004000000000000ull, 109); // BeamOtpRequired
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[17], 0x0004000000000001ull, 110); // BeamLegalDocumentAcceptanceRequired
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[18], 0x0004000000000002ull, 111); // BeamOutsideGracePeriod
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[19], 0x0004000000000003ull, 130); // BeamBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[20], 0x0004000000000004ull, 131); // BeamInvalidJson
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[21], 0x0004000000000005ull, 132); // BeamMissingJsonParameters
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[22], 0x0004000000000006ull, 133); // BeamRequiredDataMissing
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[23], 0x0004000000000007ull, 134); // BeamDataMismatch
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[24], 0x0004000000000008ull, 135); // BeamApiCommunicationError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[25], 0x0004000000000009ull, 136); // BeamUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[26], 0x000400000000000aull, 137); // BeamInvalidData
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[27], 0x000400000000000bull, 138); // BeamInvalidAccessToken
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[28], 0x000400000000000cull, 139); // BeamInvalidOrMissingAccessApiKey
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[29], 0x000400000000000dull, 140); // BeamInvalidOrMissingServerApiKey
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[30], 0x000400000000000eull, 141); // BeamInvalidServerApiKeyPermission
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[31], 0x000400000000000full, 142); // BeamNoServerApiKeyPermission
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[32], 0x0004000000000010ull, 143); // BeamInvalidServerApiKeyForRemoteAddress
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[33], 0x0004000000000011ull, 115); // BeamAccountIsGloballyBanned
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[34], 0x0004000000000012ull, 116); // BeamAccountIsBannedFromProduct
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[35], 0x0004000000000013ull, 112); // BeamAccountIsNotCoppaCompliant
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[36], 0x0004000000000014ull, 106); // BeamIncorrectPassword
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[37], 0x0004000000000015ull, 117); // BeamAccountisBannedFromProductWithExpiration
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[38], 0x0004000000000016ull, 106); // BeamInvalidCredentials
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[39], 0x0004000000000017ull, 144); // BeamForbidden
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[40], 0x0004000000000018ull, 118); // BeamDeviceBlocked
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[41], 0x0004000000000019ull, 145); // BeamUnknownEndpoint
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[42], 0x000400000000001aull, 107); // BeamObjectNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[43], 0x000400000000001bull, 146); // BeamUnkownAccount
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[44], 0x000400000000001cull, 147); // BeamMethodNotAllowed
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[45], 0x000400000000001dull, 148); // BeamConflict
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[46], 0x000400000000001eull, 149); // BeamObjectAlreadyExists
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[47], 0x000400000000001full, 119); // BeamUsernameAlreadyTaken
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[48], 0x0004000000000020ull, 120); // BeamEmailAddressAlreadyTaken
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[49], 0x0004000000000021ull, 121); // BeamInvalidUsername
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[50], 0x0004000000000022ull, 122); // BeamInvalidPassword
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[51], 0x0004000000000023ull, 123); // BeamInvalidEmailAddress
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[52], 0x0004000000000024ull, 124); // BeamInvalidLegalDocumentIds
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[53], 0x0004000000000025ull, 125); // BeamInvalidCountry
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[54], 0x0004000000000026ull, 126); // BeamInvalidCoppaCompliant
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[55], 0x0004000000000027ull, 127); // BeamInvalidSecretAnswer1
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[56], 0x0004000000000028ull, 128); // BeamInvalidSecretAnswer2
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[57], 0x0004000000000029ull, 129); // BeamInvalidLanguage
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[58], 0x000400000000002aull, 108); // BeamErrorVerifyingExternalAuthentication
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[59], 0x000400000000002bull, 150); // BeamUnprocessableEntity
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[60], 0x000400000000002cull, 151); // BeamInvalidObjectData
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[61], 0x000400000000002dull, 152); // BeamTooManyRequests
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[62], 0x000400000000002eull, 153); // BeamServerError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[63], 0x000400000000002full, 154); // BeamOperationalError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[64], 0x0005000000000000ull, 155); // UslMaintenance
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[65], 0x0005000000000001ull, 156); // UslServiceDisabled
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[66], 0x0005000000000002ull, 157); // UslParameterInvalidOrMissing
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[67], 0x0005000000000003ull, 158); // UslProfanityOrInvalidHeaderOrParameter
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[68], 0x0005000000000004ull, 159); // UslInvalidInputReceived
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[69], 0x0005000000000005ull, 160); // UslSyntaxErrorInJson
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[70], 0x0005000000000006ull, 161); // UslInvalidUrl
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[71], 0x0005000000000007ull, 162); // UslServiceRateExceeded
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[72], 0x0005000000000008ull, 163); // UslUserRateExceeded
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[73], 0x0005000000000009ull, 164); // UslInternalOrCommunicationError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[74], 0x000500000000000full, 165); // UslInvalidCaptcha
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[75], 0x0007000000000001ull, 166); // UgcInvalidToken
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[76], 0x0007000000000002ull, 167); // UgcMaximumMediaReached
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[77], 0x0007000000000003ull, 168); // UgcInsufficientDataProvidedToInitiateUpload
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[78], 0x0007000000000004ull, 169); // UgcUploadAlreadyInProgressForContent
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[79], 0x0007000000000005ull, 170); // UgcUploadNotStartedForContent
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[80], 0x0007000000000006ull, 171); // UgcUploadedPartCountNotMatchExpectedCount
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[81], 0x0007000000000007ull, 172); // UgcChecksumFailure
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[82], 0x0007000000000008ull, 173); // UgcInvalidActionOnNonActiveUpload
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[83], 0x0007000000000009ull, 174); // UgcValidationError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[84], 0x000700000000000aull, 175); // UgcModDataBackendUploadError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[85], 0x000700000000000bull, 176); // UgcImageOrMediaBackendUploadError
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[86], 0x000700000000000cull, 177); // UgcFileReconstructionFailed
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[87], 0x000700000000000dull, 178); // UgcRequestInvalid
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[88], 0x000700000000000eull, 179); // UgcUserNotAllowedToAccessContent
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[89], 0x000700000000000full, 180); // UgcContentNameIsNotUnique
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[90], 0x0007000000000010ull, 181); // UgcUserNotAllowedToAccessUserInfo
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[91], 0x0007000000000011ull, 182); // UgcContentDoesNotExist
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[92], 0x0007000000000012ull, 183); // UgcUserDoesNotExist
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[93], 0x0007000000000013ull, 184); // UgcContentOrSubscriptionDoesNotExist
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[94], 0x0007000000000014ull, 185); // UgcUserAlreadySubscribedToContent
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[95], 0x0007000000000015ull, 186); // UgcUserNotSubscribedToContent
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[96], 0x0007000000000016ull, 187); // UgcUserNotAllowedToCreateContent
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[97], 0x0007000000000017ull, 188); // UgcUsernameOrEmailAddressAlreadyInUse
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[98], 0x0007000000000018ull, 189); // UgcAccountCreationNotAllowed
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[99], 0x0007000000000019ull, 190); // UgcUserNotAllowedToCreateAccounts
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[100], 0x000700000000001aull, 191); // UgcUserNotAllowedToManageSubscriptions
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[101], 0x000700000000001bull, 192); // UgcSubscriptioAlreadyExistsOrMaxSubscriptionReached
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[102], 0x000700000000001cull, 193); // UgcUserNotAllowedToManageProperties
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[103], 0x000700000000001dull, 194); // UgcUserNotAllowedToGetNotifications
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[104], 0x000700000000001eull, 195); // UgcInboxDoesNotExist
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[105], 0x000700000000001full, 196); // UgcUserNotAllowedTomarkNotificationAsRead
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[106], 0x0007000000000020ull, 197); // UgcNotificationDoesNotExist
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[107], 0x0007000000000021ull, 198); // UgcAddReleaseNotesBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[108], 0x0007000000000022ull, 199); // UgcAddReleaseNotesUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[109], 0x0007000000000023ull, 200); // UgcAddReleaseNotesNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[110], 0x0007000000000024ull, 201); // UgcGetReleaseNotesBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[111], 0x0007000000000025ull, 202); // UgcGetReleaseNotesUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[112], 0x0007000000000026ull, 203); // UgcGetReleaseNotesNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[113], 0x0007000000000027ull, 204); // UgcMediaEditBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[114], 0x0007000000000028ull, 205); // UgcMediaEditUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[115], 0x0007000000000029ull, 206); // UgcMediaEditNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[116], 0x000700000000002aull, 207); // UgcFollowContentBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[117], 0x000700000000002bull, 208); // UgcFollowContentUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[118], 0x000700000000002cull, 209); // UgcFollowContentNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[119], 0x000700000000002dull, 210); // UgcUnfollowContentBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[120], 0x000700000000002eull, 211); // UgcUnfollowContentUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[121], 0x000700000000002full, 212); // UgcUnfollowContentNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[122], 0x0007000000000030ull, 213); // UgcListFollowedContentBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[123], 0x0007000000000031ull, 214); // UgcListFollowedContentUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[124], 0x0007000000000032ull, 215); // UgcListFollowedContentNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[125], 0x0007000000000033ull, 216); // UgcFollowAuthorBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[126], 0x0007000000000034ull, 217); // UgcFollowAuthorUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[127], 0x0007000000000035ull, 218); // UgcFollowAuthorNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[128], 0x0007000000000036ull, 219); // UgcUserAlreadyFollowingAuthor
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[129], 0x0007000000000037ull, 220); // UgcUnfollowAuthorBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[130], 0x0007000000000038ull, 221); // UgcUnfollowAuthorUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[131], 0x0007000000000039ull, 222); // UgcUnfollowAuthorNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[132], 0x000700000000003aull, 223); // UgcUserNotFollowingAuthor
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[133], 0x000700000000003bull, 224); // UgcListFollowedAuthorBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[134], 0x000700000000003cull, 225); // UgcListFollowedAuthorUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[135], 0x000700000000003dull, 226); // UgcListFollowedAuthorNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[136], 0x000700000000003eull, 227); // UgcRateContentBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[137], 0x000700000000003full, 228); // UgcRateContentUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[138], 0x0007000000000040ull, 229); // UgcRateContentNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[139], 0x0007000000000041ull, 230); // UgcGetRatingBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[140], 0x0007000000000042ull, 231); // UgcGetRatingUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[141], 0x0007000000000043ull, 232); // UgcGetRatingNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[142], 0x0007000000000044ull, 233); // UgcCreateNotificationBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[143], 0x0007000000000045ull, 234); // UgcCreateNotificationUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[144], 0x0007000000000046ull, 235); // UgcCreateNotificationNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[145], 0x0007000000000047ull, 236); // UgcGetNotificationsBadRequest
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[146], 0x0007000000000048ull, 237); // UgcGetNotificationsUnauthorized
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[147], 0x0007000000000049ull, 238); // UgcGetNotificationsNotFound
        InitializeMapping(arrayBNetResultMapping_BSBDKHelpers[148], 0x000700000000004aull, 239); // UgcReadNotificationBadRequest
        ResultMapping entry = {0x000700000000004bull, 240};
        std_pair_bnet_BNetError_BSPlatform_BNetResult_ctor_BSBDKHelpers(&arrayBNetResultMapping_BSBDKHelpers[149], &entry, 0);
        uint64_t serviceValue;
        const auto constructMapping = [&](size_t index, uint64_t code, uint32_t result) {
            eresult = result;
            serviceValue = code;
            std_pair_bnet_BNetError_BSPlatform_BNetResult_ctor_BSBDKHelpers(&arrayBNetResultMapping_BSBDKHelpers[index], std_make_pair_bnet_BNetError_BSPlatform_BNetResult(&entry, serviceValue, eresult), 0);
        };
        constructMapping(150, 0x000700000000004cull, 241);
        constructMapping(151, 0x000700000000004dull, 242);
        constructMapping(152, 0x000700000000004eull, 243);
        constructMapping(153, 0x000700000000004full, 244);
        constructMapping(154, 0x0007000000000050ull, 245);
        constructMapping(155, 0x0007000000000051ull, 246);
        constructMapping(156, 0x0007000000000052ull, 247);
        constructMapping(157, 0x0007000000000053ull, 248);
        constructMapping(158, 0x0007000000000054ull, 249);
        constructMapping(159, 0x0007000000000055ull, 250);
        constructMapping(160, 0x0007000000000056ull, 251);
        constructMapping(161, 0x0007000000000057ull, 252);
        constructMapping(162, 0x0007000000000058ull, 253);
        constructMapping(163, 0x0007000000000059ull, 254);
        constructMapping(164, 0x000700000000005aull, 255);
        constructMapping(165, 0x000700000000005bull, 256);
        constructMapping(166, 0x000700000000005cull, 257);
        constructMapping(167, 0x000700000000005dull, 258);
        constructMapping(168, 0x000700000000005eull, 259);
        constructMapping(169, 0x000700000000005full, 261);
        constructMapping(170, 0x0007000000000060ull, 260);
        constructMapping(171, 0x0007000000000061ull, 262);
        constructMapping(172, 0x0007000000000062ull, 263);
        constructMapping(173, 0x0007000000000063ull, 265);
        constructMapping(174, 0x0007000000000064ull, 266);
        constructMapping(175, 0x0007000000000065ull, 267);
        constructMapping(176, 0x0007000000000066ull, 264);
        constructMapping(177, 0x000c000000000000ull, 283);
        constructMapping(178, 0x000c000000000001ull, 284);
        constructMapping(179, 0x000c000000000002ull, 285);
        constructMapping(180, 0x000c000000000003ull, 286);
        constructMapping(181, 0x000c000000000004ull, 287);
        constructMapping(182, 0x000c000000000005ull, 288);
        constructMapping(183, 0x000c000000000006ull, 289);
        constructMapping(184, 0x000c000000000007ull, 290);
        constructMapping(185, 0x000c000000000008ull, 291);
        constructMapping(186, 0x000c000000000009ull, 292);
        constructMapping(187, 0x000f000000000000ull, 296);
        constructMapping(188, 0x000f000000000001ull, 297);
        constructMapping(189, 0x000f000000000002ull, 298);
        constructMapping(190, 0x000f000000000003ull, 299);
        constructMapping(191, 0x0010000000000000ull, 300);
        constructMapping(192, 0x0010000000000001ull, 301);
        constructMapping(193, 0x0011000000000000ull, 302);
        constructMapping(194, 0x0011000000000001ull, 303);
        constructMapping(195, 0x0011000000000002ull, 304);
        constructMapping(196, 0x0011000000000003ull, 305);
        constructMapping(197, 0x0011000000000004ull, 306);
        constructMapping(198, 0x0011000000000005ull, 307);
        constructMapping(199, 0x0011000000000006ull, 308);
        constructMapping(200, 0x0011000000000007ull, 309);
        constructMapping(201, 0x0012000000000000ull, 310);
        constructMapping(202, 0x0012000000000001ull, 311);
        constructMapping(203, 0x0012000000000002ull, 312);
        constructMapping(204, 0x0012000000000003ull, 313);
        constructMapping(205, 0x0012000000000004ull, 314);
        constructMapping(206, 0x0012000000000005ull, 315);
        constructMapping(207, 0x0012000000000006ull, 316);
        constructMapping(208, 0x0012000000000007ull, 317);
        constructMapping(209, 0x0012000000000008ull, 318);
        constructMapping(210, 0x0012000000000009ull, 319);
        constructMapping(211, 0x001200000000000aull, 320);
        constructMapping(212, 0x001200000000000bull, 321);
        constructMapping(213, 0x0007000000000067ull, 268);
        constructMapping(214, 0x0002000000000005ull, 269);
        constructMapping(215, 0x0002000000000006ull, 270);
        constructMapping(216, 0x0007000000000068ull, 271);
        constructMapping(217, 0x0007000000000069ull, 272);
        constructMapping(218, 0x0017000000000000ull, 275);
        constructMapping(219, 0x0017000000000002ull, 276);
        constructMapping(220, 0x0017000000000003ull, 277);
        constructMapping(221, 0x0017000000000004ull, 278);
        constructMapping(222, 0x0017000000000005ull, 279);
        constructMapping(223, 0x0017000000000006ull, 280);
        constructMapping(224, 0x0001000000000006ull, 1);
        constructMapping(225, 0x001e000000000000ull, 293);
        constructMapping(226, 0x0001000000000003ull, 322);
        constructMapping(227, 0x0001000000000004ull, 323);
        constructMapping(228, 0x0001000000000005ull, 324);
        constructMapping(229, 0x001a000000000000ull, 63);
        constructMapping(230, 0x001a000000000001ull, 64);
        constructMapping(231, 0x001a000000000002ull, 65);
        constructMapping(232, 0x001a000000000003ull, 66);
        constructMapping(233, 0x001a000000000004ull, 67);
        constructMapping(234, 0x001a000000000005ull, 68);
        constructMapping(235, 0x001b000000000000ull, 20);
        constructMapping(236, 0x001b000000000001ull, 21);
        constructMapping(237, 0x001b000000000002ull, 22);
        constructMapping(238, 0x001b000000000003ull, 23);
        constructMapping(239, 0x001b000000000004ull, 24);
        constructMapping(240, 0x001b000000000005ull, 25);
        constructMapping(241, 0x001b000000000006ull, 26);
        constructMapping(242, 0x001b000000000007ull, 27);
        constructMapping(243, 0x001b000000000008ull, 28);
        constructMapping(244, 0x001b000000000009ull, 29);
        constructMapping(245, 0x001b00000000000aull, 30);
        constructMapping(246, 0x001b00000000000bull, 31);
        constructMapping(247, 0x001b00000000000cull, 32);
        constructMapping(248, 0x001b00000000000dull, 33);
        constructMapping(249, 0x001b00000000000eull, 34);
        constructMapping(250, 0x001b00000000000full, 35);
        constructMapping(251, 0x001b000000000010ull, 36);
        constructMapping(252, 0x001b000000000011ull, 37);
        constructMapping(253, 0x001b000000000012ull, 38);
        constructMapping(254, 0x001b000000000013ull, 39);
        constructMapping(255, 0x001b000000000014ull, 40);
        constructMapping(256, 0x001b000000000015ull, 41);
        constructMapping(257, 0x001b000000000016ull, 42);
        constructMapping(258, 0x001b000000000017ull, 43);
        constructMapping(259, 0x001b000000000018ull, 44);
        constructMapping(260, 0x001b000000000019ull, 45);
        constructMapping(261, 0x001b00000000001aull, 46);
        constructMapping(262, 0x001b00000000001bull, 47);
        constructMapping(263, 0x001b00000000001cull, 48);
        constructMapping(264, 0x001b00000000001dull, 49);
        constructMapping(265, 0x001b00000000001eull, 50);
        constructMapping(266, 0x001b00000000001full, 51);
        constructMapping(267, 0x001b000000000020ull, 52);
        constructMapping(268, 0x001b000000000021ull, 53);
        constructMapping(269, 0x001b000000000022ull, 54);
        constructMapping(270, 0x001b000000000023ull, 55);
        constructMapping(271, 0x001b000000000024ull, 56);
        constructMapping(272, 0x001b000000000025ull, 57);
        constructMapping(273, 0x001b000000000026ull, 58);
        constructMapping(274, 0x001b000000000027ull, 59);
        constructMapping(275, 0x001b000000000028ull, 60);
        constructMapping(276, 0x001b000000000029ull, 61);
        constructMapping(277, 0x001b00000000002aull, 62);
        constructMapping(278, 0x001e000000000001ull, 294);
        constructMapping(279, 0x001e000000000002ull, 295);
        constructMapping(280, 0x001f000000000001ull, 69);
        constructMapping(281, 0x001f000000000002ull, 70);
        constructMapping(282, 0x001f000000000003ull, 71);
        constructMapping(283, 0x001f000000000004ull, 72);
        constructMapping(284, 0x001f000000000007ull, 73);
        constructMapping(285, 0x001f000000000008ull, 74);
        constructMapping(286, 0x001f000000000009ull, 75);
        constructMapping(287, 0x001f00000000000aull, 76);
        constructMapping(288, 0x001f00000000000bull, 77);
        constructMapping(289, 0x001f00000000000cull, 78);
        constructMapping(290, 0x001f00000000000dull, 79);
        constructMapping(291, 0x001f00000000000eull, 80);
        constructMapping(292, 0x001f00000000000full, 81);
        constructMapping(293, 0x001f000000000010ull, 82);
        constructMapping(294, 0x001f000000000012ull, 83);
        constructMapping(295, 0x001f000000000013ull, 84);
        constructMapping(296, 0x001f000000000014ull, 85);
        constructMapping(297, 0x0021000000000009ull, 86);
        constructMapping(298, 0x002100000000000aull, 87);
        constructMapping(299, 0x002100000000000cull, 88);
        constructMapping(300, 0x002100000000001cull, 89);
        constructMapping(301, 0x002100000000001dull, 90);
        constructMapping(302, 0x002100000000002full, 91);
        constructMapping(303, 0x0021000000000030ull, 92);
        constructMapping(304, 0x0021000000000031ull, 93);
        constructMapping(305, 0x0021000000000032ull, 94);
        constructMapping(306, 0x0021000000000033ull, 95);
        constructMapping(307, 0x0021000000000034ull, 96);
        constructMapping(308, 0x0021000000000035ull, 97);
        constructMapping(309, 0x0021000000000036ull, 98);
        constructMapping(310, 0x0021000000000037ull, 99);
        constructMapping(311, 0x0021000000000038ull, 100);
        constructMapping(312, 0x0021000000000039ull, 101);
        constructMapping(313, 0x002100000000003aull, 102);
        constructMapping(314, 0x002100000000003bull, 103);
        constructMapping(315, 0x002100000000003cull, 104);
        constructMapping(316, 0x002100000000003dull, 105);
    }
    if (!(initialized & 2)) {
        S1_BSBDKHelpers = initialized | 2;
        BSTStaticHashMap_ctor_bnet(&mapBNetResultMapping_BSBDKHelpers);
        atexit_atonexit(atexit_BSPlatform_GetBNetResult_mapBNetResultMapping);
    }
    if (!binit_BSBDKHelpers) {
        binit_BSBDKHelpers = true;
        for (size_t index = 0; index < 317; ++index) {
            const ResultMapping &entry = arrayBNetResultMapping_BSBDKHelpers[index];
            BSTHashMapBase_SetAt_bnet(&mapBNetResultMapping_BSBDKHelpers, &entry.serviceCode, &entry.result);
        }
    }
    eresult = BSPlatform::BNET_UNKNOWN_ERROR;
    BSTHashMapBase_GetAt_bnet(&mapBNetResultMapping_BSBDKHelpers, &aeErrorCode, &eresult);
    return eresult;
}
}   // namespace ns_BSPlatform_GetBNetResult

// @f4 0x14259f520  bsplatform/BSBDKHelpers.cpp:191
// Returns 0 for 0, 1 for 1, and 2 for anything else.  src: reasoned name
// What the values stand for is not known yet.
int ClampToThreeStates(int value)
{
    switch (value) {
    case 0:
        return 0;
    case 1:
        return 1;
    default:
        return 2;
    }
}

// @f4 0x14259f540  bsplatform/BSBDKHelpers.cpp:208
extern void* pProductNameC;

void* BSPlatform_GetProductName()
{
    return pProductNameC;
}

// @f4 0x14259f550  bsplatform/BSBDKHelpers.cpp:217
namespace ns_BSPlatform_GetVirtualCurrencyId {
extern void* pCreationCreditsIdC;

void* BSPlatform_GetVirtualCurrencyId()
{
    return pCreationCreditsIdC;
}
}   // namespace ns_BSPlatform_GetVirtualCurrencyId

// @f4 0x14259f560  bsplatform/BSBDKHelpers.cpp:226
extern uint32_t bnet_GetCurrentPlatform(const void *source);
// src: reasoned mapping from an external status to the compact local state.
uint32_t MapExternalStatus(const void *source) {
  switch (bnet_GetCurrentPlatform(source)) {
    case 1: return 2;
    case 2: return 1;
    case 3: return 0;
    default: return 0;
  }
}

// @f4 0x14259f5a0  bsplatform/BSBDKHelpers.cpp:615
namespace ns_BSPlatform_GetBNetResultString {
struct ResultName { uint32_t code; const char* name; };
struct NameTable;
typedef ResultName* (*NameConstructor)(ResultName*, const uint32_t&, const char*);
extern ResultName arrayBNetResultMapping_BSBDKHelpers_2[324];
extern uint32_t S2_BSBDKHelpers;
extern bool binit_BSBDKHelpers_2;
extern NameTable mapBNetResultMapping_BSBDKHelpers_2;
void BSTStaticHashMap_ctor_char(NameTable*);
void atexit_BSPlatform_GetBNetResultString_mapBNetResultMapping();
int atexit_atonexit(void (*)());
void BSTHashMapBase_SetAt_char(NameTable*, const uint32_t*, const char* const*);
void BSTHashMapBase_GetAt_BSPlatform_324(NameTable*, const uint32_t*, const char**);
ResultName* std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers(ResultName*, const ResultName*, int);
ResultName* std_make_pair_BSPlatform_BNetResult_char_32(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_30(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_21(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_31(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_28(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_41(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_25(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_23(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_55(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_48(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_40(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_54(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_26(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_45(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_39(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_36(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_44(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_46(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_29(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_50(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_38(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_65(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_47(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_37(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_33(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_34(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_43(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_35(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_42(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_27(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_24(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_49(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_20(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_13(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_15(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_16(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_22(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_19(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_61(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_14(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_10(ResultName*, const uint32_t&, const char*);

static void SetName(ResultName& entry, uint32_t code, const char* name) {
    entry.code = code;
    entry.name = name;
}

static const char* FindName(NameTable* table, const uint32_t& code, const char* fallback) {
    BSTHashMapBase_GetAt_BSPlatform_324(table, &code, &fallback);
    return fallback;
}

const char* BSPlatform_GetBNetResultString(uint32_t aeResult) {
    uint32_t initialized = S2_BSBDKHelpers;
    if (!(initialized & 1)) {
        S2_BSBDKHelpers = initialized |= 1;
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[0], 0, "BNET_SUCCESS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[1], 1, "BNET_IN_PROGRESS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[2], 2, "BNET_INVALID_REQUEST_ID");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[3], 3, "BNET_INVALID_ARGUMENT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[4], 4, "BNET_UNKNOWN_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[5], 5, "BNET_NOT_ENABLED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[6], 6, "BNET_NOT_INITIALIZED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[7], 7, "BNET_NOT_LOGGED_IN");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[8], 8, "BNET_INVALID_URL");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[9], 9, "BNET_UNRECOGNIZED_URL_SCHEME");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[10], 10, "BNET_UNKNOWN_METHOD");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[11], 11, "BNET_ALREADY_CONNECTED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[12], 12, "BNET_CANNOT_CONNECT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[13], 13, "BNET_TIMEOUT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[14], 14, "BNET_DNS_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[15], 15, "BNET_CANCELLED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[16], 16, "BNET_CLIENT_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[17], 17, "BNET_SERVER_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[18], 18, "BNET_UNKNOWN_HTTP_STATUS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[19], 19, "BNET_USER_EXPIRED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[20], 20, "BNET_WINHTTP_OUT_OF_HANDLES");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[21], 21, "BNET_WINHTTP_INTERNAL_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[22], 22, "BNET_WINHTTP_INVALID_OPTION");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[23], 23, "BNET_WINHTTP_OPTION_NOT_SETTABLE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[24], 24, "BNET_WINHTTP_SHUTDOWN");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[25], 25, "BNET_WINHTTP_LOGIN_FAILURE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[26], 26, "BNET_WINHTTP_INCORRECT_HANDLE_TYPE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[27], 27, "BNET_WINHTTP_INCORRECT_HANDLE_STATE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[28], 28, "BNET_WINHTTP_CONNECTION_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[29], 29, "BNET_WINHTTP_RESEND_REQUEST");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[30], 30, "BNET_WINHTTP_CLIENT_AUTH_CERT_NEEDED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[31], 31, "BNET_WINHTTP_CANNOT_CALL_BEFORE_OPEN");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[32], 32, "BNET_WINHTTP_CANNOT_CALL_BEFORE_SEND");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[33], 33, "BNET_WINHTTP_CANNOT_CALL_AFTER_SEND");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[34], 34, "BNET_WINHTTP_CANNOT_CALL_AFTER_OPEN");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[35], 35, "BNET_WINHTTP_HEADER_NOT_FOUND");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[36], 36, "BNET_WINHTTP_INVALID_SERVER_RESPONSE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[37], 37, "BNET_WINHTTP_INVALID_HEADER");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[38], 38, "BNET_WINHTTP_INVALID_QUERY_REQUEST");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[39], 39, "BNET_WINHTTP_HEADER_ALREADY_EXISTS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[40], 40, "BNET_WINHTTP_REDIRECT_FAILED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[41], 41, "BNET_WINHTTP_AUTO_PROXY_SERVICE_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[42], 42, "BNET_WINHTTP_BAD_AUTO_PROXY_SCRIPT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[43], 43, "BNET_WINHTTP_UNABLE_TO_DOWNLOAD_SCRIPT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[44], 44, "BNET_WINHTTP_UNHANDLED_SCRIPT_TYPE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[45], 45, "BNET_WINHTTP_SCRIPT_EXECUTION_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[46], 46, "BNET_WINHTTP_NOT_INITIALIZED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[47], 47, "BNET_WINHTTP_SECURE_FAILURE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[48], 48, "BNET_WINHTTP_SECURE_CERT_DATE_INVALID");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[49], 49, "BNET_WINHTTP_SECURE_CERT_CN_INVALID");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[50], 50, "BNET_WINHTTP_SECURE_INVALID_CA");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[51], 51, "BNET_WINHTTP_SECURE_CERT_REV_FAILED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[52], 52, "BNET_WINHTTP_SECURE_CHANNEL_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[53], 53, "BNET_WINHTTP_SECURE_INVALID_CERT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[54], 54, "BNET_WINHTTP_SECURE_CERT_REVOKED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[55], 55, "BNET_WINHTTP_SECURE_CERT_WRONG_USAGE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[56], 56, "BNET_WINHTTP_AUTO_DETECTION_FAILED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[57], 57, "BNET_WINHTTP_HEADER_COUNT_EXCEEDED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[58], 58, "BNET_WINHTTP_HEADER_SIZE_OVERFLOW");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[59], 59, "BNET_WINHTTP_CHUNKED_ENCODING_HEADER_SIZE_OVERFLOW");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[60], 60, "BNET_WINHTTP_RESPONSE_DRAIN_OVERFLOW");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[61], 61, "BNET_WINHTTP_CLIENT_CERT_NO_PRIVATE_KEY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[62], 62, "BNET_WINHTTP_CLIENT_CERT_NO_ACCESS_KEY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[63], 63, "BNET_INTERNAL_WINDOWS_NOT_ENOUGH_MEMORY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[64], 64, "BNET_INTERNAL_WINDOWS_INSUFFICIENT_BUFFER");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[65], 65, "BNET_INTERNAL_WINDOWS_INVALID_HANDLE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[66], 66, "BNET_INTERNAL_WINDOWS_NO_MORE_FILES");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[67], 67, "BNET_INTERNAL_WINDOWS_NO_MORE_ITEMS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[68], 68, "BNET_INTERNAL_WINDOWS_NOT_SUPPORTED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[69], 69, "BNET_XB1_UNEXPECTED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[70], 70, "BNET_XB1_FAIL");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[71], 71, "BNET_XB1_INVALID_ARGUMENT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[72], 72, "BNET_XB1_ACCESS_DENIED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[73], 73, "BNET_XB1_NO_SESSION");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[74], 74, "BNET_XB1_DATA_NOT_AVAILABLE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[75], 75, "BNET_XB1_DOWNLOAD_FAILURE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[76], 76, "BNET_XB1_AUTHENTICATION_REQUIRED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[77], 77, "BNET_XB1_NO_VALID_MEDIA");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[78], 78, "BNET_XB1_INVALID_REQUEST");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[79], 79, "BNET_XB1_UNKNOWN_PROTOCOL");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[80], 80, "BNET_XB1_SECURITY_PROBLEM");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[81], 81, "BNET_XB1_CANNOT_LOAD_DATA");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[82], 82, "BNET_XB1_CANNOT_INSTANTIATE_OBJECT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[83], 83, "BNET_XB1_INVALID_CERTIFICATE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[84], 84, "BNET_XB1_REDIRECT_FAILED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[85], 85, "BNET_XB1_REDIRECT_TO_DIR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[86], 86, "BNET_PS4_NET_BAD_F");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[87], 87, "BNET_PS4_NET_NOT_EMPTY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[88], 88, "BNET_PS4_NET_INVAL");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[89], 89, "BNET_PS4_NET_FILE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[90], 90, "BNET_PS4_NET_NAME_TOO_LONG");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[91], 91, "BNET_PS4_SSL_OUT_OF_SIZE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[92], 92, "BNET_PS4_HTTP_ALREADY_INIT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[93], 93, "BNET_PS4_HTTP_BEFORE_INIT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[94], 94, "BNET_PS4_HTTP_BUSY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[95], 95, "BNET_PS4_HTTP_INVALID_ID");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[96], 96, "BNET_PS4_HTTP_INVALID_VERSION");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[97], 97, "BNET_PS4_HTTP_SSL");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[98], 98, "BNET_PS4_HTTP_AGAIN");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[99], 99, "BNET_PS4_HTTP_PROXY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[100], 100, "BNET_PS4_HTTP_OUT_OF_SIZE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[101], 101, "BNET_PS4_HTTP_INVALID_VALUE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[102], 102, "BNET_PS4_HTTP_INVALID_CERT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[103], 103, "BNET_PS4_HTTP_BEFORE_SEND");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[104], 104, "BNET_PS4_HTTP_AFTER_SEND");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[105], 105, "BNET_PS4_HTTP_READ_BY_HEAD");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[106], 106, "BNET_INVALID_CREDENTIALS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[107], 107, "BNET_ACCOUNT_NOT_LINKED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[108], 108, "BNET_EXTERNAL_AUTHENTICATION_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[109], 109, "BNET_OTP_REQUIRED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[110], 110, "BNET_UNACCEPTED_LEGAL_DOCUMENT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[111], 111, "BNET_OUTSIDE_GRACE_PERIOD");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[112], 112, "BNET_ACCOUNT_NOT_COPPA_COMPLIANT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[113], 115, "BNET_ACCOUNT_GLOBALLY_BANNED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[114], 116, "BNET_ACCOUNT_BANNED_FROM_PRODUCT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[115], 117, "BNET_ACCOUNT_BANNED_FROM_PRODUCT_WITH_EXPIRATION");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[116], 118, "BNET_DEVICE_BLOCKED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[117], 119, "BNET_BEAM_USERNAME_ALREADY_TAKEN");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[118], 120, "BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[119], 121, "BNET_BEAM_INVALID_USERNAME");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[120], 122, "BNET_BEAM_INVALID_PASSWORD");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[121], 123, "BNET_BEAM_INVALID_EMAIL_ADDRESS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[122], 124, "BNET_BEAM_INVALID_LEGAL_DOCUMENT_IDS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[123], 125, "BNET_BEAM_INVALID_COUNTRY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[124], 126, "BNET_BEAM_INVALID_COPPA_COMPLIANT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[125], 127, "BNET_BEAM_INVALID_SECRET_ANSWER1");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[126], 128, "BNET_BEAM_INVALID_SECRET_ANSWER2");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[127], 129, "BNET_BEAM_INVALID_LANGUAGE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[128], 130, "BNET_BEAM_BAD_REQUEST");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[129], 131, "BNET_BEAM_INVALID_JSON");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[130], 132, "BNET_BEAM_MISSING_JSON_PARAMETERS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[131], 133, "BNET_BEAM_REQUIRED_DATA_MISSING");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[132], 134, "BNET_BEAM_DATA_MISMATCH");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[133], 135, "BNET_BEAM_API_COMMUNICATION_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[134], 136, "BNET_BEAM_UNAUTHORIZED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[135], 137, "BNET_BEAM_INVALID_DATA");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[136], 138, "BNET_BEAM_INVALID_ACCESS_TOKEN");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[137], 139, "BNET_BEAM_INVALID_OR_MISSING_ACCESS_API_KEY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[138], 140, "BNET_BEAM_INVALID_OR_MISSING_SERVER_API_KEY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[139], 141, "BNET_BEAM_INVALID_SERVER_API_KEY_PERMISSION");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[140], 142, "BNET_BEAM_NO_SERVER_API_KEY_PERMISSION");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[141], 143, "BNET_BEAM_INVALID_SERVER_API_KEY_FOR_REMOTE_ADDRESS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[142], 144, "BNET_BEAM_FORBIDDEN");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[143], 145, "BNET_BEAM_UNKNOWN_ENDPOINT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[144], 146, "BNET_BEAM_UNKOWN_ACCOUNT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[145], 147, "BNET_BEAM_METHOD_NOT_ALLOWED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[146], 148, "BNET_BEAM_CONFLICT");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[147], 149, "BNET_BEAM_OBJECT_ALREADY_EXISTS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[148], 150, "BNET_BEAM_UNPROCESSABLE_ENTITY");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[149], 151, "BNET_BEAM_INVALID_OBJECT_DATA");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[150], 152, "BNET_BEAM_TOO_MANY_REQUESTS");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[151], 153, "BNET_BEAM_SERVER_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[152], 154, "BNET_BEAM_OPERATIONAL_ERROR");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[153], 155, "BNET_USL_MAINTENANCE");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[154], 156, "BNET_USL_SERVICE_DISABLED");
        SetName(arrayBNetResultMapping_BSBDKHelpers_2[155], 157, "BNET_USL_PARAMETER_INVALID_OR_MISSING");
        ResultName entry = {158, "BNET_USL_PROFANITY_OR_INVALID_HEADER_OR_PARAMETER"};
        std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers(&arrayBNetResultMapping_BSBDKHelpers_2[156], &entry, 0);
        uint32_t ptext;
        const auto addName = [&](size_t index, uint32_t value, const char* text, NameConstructor construct) {
            ptext = value;
            std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers(&arrayBNetResultMapping_BSBDKHelpers_2[index], construct(&entry, ptext, text), 0);
        };
        addName(157, 159, "BNET_USL_INVALID_INPUT_RECEIVED", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(158, 160, "BNET_USL_SYNTAX_ERROR_IN_JSON", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(159, 161, "BNET_USL_INVALID_URL", std_make_pair_BSPlatform_BNetResult_char_21);
        addName(160, 162, "BNET_USL_SERVICE_RATE_EXCEEDED", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(161, 163, "BNET_USL_USER_RATE_EXCEEDED", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(162, 164, "BNET_USL_INTERNAL_OR_COMMUNICATION_ERROR", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(163, 165, "BNET_USL_INVALID_CAPTCHA", std_make_pair_BSPlatform_BNetResult_char_25);
        addName(164, 166, "BNET_UGC_INVALID_TOKEN", std_make_pair_BSPlatform_BNetResult_char_23);
        addName(165, 167, "BNET_UGC_MAXIMUM_MEDIA_REACHED", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(166, 168, "BNET_UGC_INSUFFICIENT_DATA_PROVIDED_TO_INITIATE_UPLOAD", std_make_pair_BSPlatform_BNetResult_char_55);
        addName(167, 169, "BNET_UGC_UPLOAD_ALREADY_IN_PROGRESS_FOR_CONTENT", std_make_pair_BSPlatform_BNetResult_char_48);
        addName(168, 170, "BNET_UGC_UPLOAD_NOT_STARTED_FOR_CONTENT", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(169, 171, "BNET_UGC_UPLOADED_PART_COUNT_NOT_MATCH_EXPECTED_COUNT", std_make_pair_BSPlatform_BNetResult_char_54);
        addName(170, 172, "BNET_UGC_CHECKSUM_FAILURE", std_make_pair_BSPlatform_BNetResult_char_26);
        addName(171, 173, "BNET_UGC_INVALID_ACTION_ON_NON_ACTIVE_UPLOAD", std_make_pair_BSPlatform_BNetResult_char_45);
        addName(172, 174, "BNET_UGC_VALIDATION_ERROR", std_make_pair_BSPlatform_BNetResult_char_26);
        addName(173, 175, "BNET_UGC_MOD_DATA_BACKEND_UPLOAD_ERROR", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(174, 176, "BNET_UGC_IMAGE_OR_MEDIA_BACKEND_UPLOAD_ERROR", std_make_pair_BSPlatform_BNetResult_char_45);
        addName(175, 177, "BNET_UGC_FILE_RECONSTRUCTION_FAILED", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(176, 178, "BNET_UGC_REQUEST_INVALID", std_make_pair_BSPlatform_BNetResult_char_25);
        addName(177, 179, "BNET_UGC_USER_NOT_ALLOWED_TO_ACCESS_CONTENT", std_make_pair_BSPlatform_BNetResult_char_44);
        addName(178, 180, "BNET_UGC_CONTENT_NAME_IS_NOT_UNIQUE", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(179, 181, "BNET_UGC_USER_NOT_ALLOWED_TO_ACCESS_USER_INFO", std_make_pair_BSPlatform_BNetResult_char_46);
        addName(180, 182, "BNET_UGC_CONTENT_DOES_NOT_EXIST", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(181, 183, "BNET_UGC_USER_DOES_NOT_EXIST", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(182, 184, "BNET_UGC_CONTENT_OR_SUBSCRIPTION_DOES_NOT_EXIST", std_make_pair_BSPlatform_BNetResult_char_48);
        addName(183, 185, "BNET_UGC_USER_ALREADY_SUBSCRIBED_TO_CONTENT", std_make_pair_BSPlatform_BNetResult_char_44);
        addName(184, 186, "BNET_UGC_USER_NOT_SUBSCRIBED_TO_CONTENT", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(185, 187, "BNET_UGC_USER_NOT_ALLOWED_TO_CREATE_CONTENT", std_make_pair_BSPlatform_BNetResult_char_44);
        addName(186, 188, "BNET_UGC_USERNAME_OR_EMAIL_ADDRESS_ALREADY_IN_USE", std_make_pair_BSPlatform_BNetResult_char_50);
        addName(187, 189, "BNET_UGC_ACCOUNT_CREATION_NOT_ALLOWED", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(188, 190, "BNET_UGC_USER_NOT_ALLOWED_TO_CREATE_ACCOUNTS", std_make_pair_BSPlatform_BNetResult_char_45);
        addName(189, 191, "BNET_UGC_USER_NOT_ALLOWED_TO_MANAGE_SUBSCRIPTIONS", std_make_pair_BSPlatform_BNetResult_char_50);
        addName(190, 192, "BNET_UGC_SUBSCRIPTION_ALREADY_EXISTS_OR_MAX_SUBSCRIPTION_REACHED", std_make_pair_BSPlatform_BNetResult_char_65);
        addName(191, 193, "BNET_UGC_USER_NOT_ALLOWED_TO_MANAGE_PROPERTIES", std_make_pair_BSPlatform_BNetResult_char_47);
        addName(192, 194, "BNET_UGC_USER_NOT_ALLOWED_TO_GET_NOTIFICATIONS", std_make_pair_BSPlatform_BNetResult_char_47);
        addName(193, 195, "BNET_UGC_INBOX_DOES_NOT_EXIST", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(194, 196, "BNET_UGC_USER_NOT_ALLOWED_TO_MARK_NOTIFICATION_AS_READ", std_make_pair_BSPlatform_BNetResult_char_55);
        addName(195, 197, "BNET_UGC_NOTIFICATION_DOES_NOT_EXIST", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(196, 198, "BNET_UGC_ADD_RELEASE_NOTES_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(197, 199, "BNET_UGC_ADD_RELEASE_NOTES_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(198, 200, "BNET_UGC_ADD_RELEASE_NOTES_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(199, 201, "BNET_UGC_GET_RELEASE_NOTES_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(200, 202, "BNET_UGC_GET_RELEASE_NOTES_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(201, 203, "BNET_UGC_GET_RELEASE_NOTES_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(202, 204, "BNET_UGC_MEDIA_EDIT_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(203, 205, "BNET_UGC_MEDIA_EDIT_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(204, 206, "BNET_UGC_MEDIA_EDIT_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(205, 207, "BNET_UGC_FOLLOW_CONTENT_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(206, 208, "BNET_UGC_FOLLOW_CONTENT_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(207, 209, "BNET_UGC_FOLLOW_CONTENT_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(208, 210, "BNET_UGC_UNFOLLOW_CONTENT_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(209, 211, "BNET_UGC_UNFOLLOW_CONTENT_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(210, 212, "BNET_UGC_UNFOLLOW_CONTENT_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(211, 213, "BNET_UGC_LIST_FOLLOWED_CONTENT_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_43);
        addName(212, 214, "BNET_UGC_LIST_FOLLOWED_CONTENT_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_44);
        addName(213, 215, "BNET_UGC_LIST_FOLLOWED_CONTENT_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(214, 216, "BNET_UGC_FOLLOW_AUTHOR_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(215, 217, "BNET_UGC_FOLLOW_AUTHOR_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(216, 218, "BNET_UGC_FOLLOW_AUTHOR_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(217, 219, "BNET_UGC_USER_ALREADY_FOLLOWING_AUTHOR", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(218, 220, "BNET_UGC_UNFOLLOW_AUTHOR_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(219, 221, "BNET_UGC_UNFOLLOW_AUTHOR_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(220, 222, "BNET_UGC_UNFOLLOW_AUTHOR_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(221, 223, "BNET_UGC_USER_NOT_FOLLOWING_AUTHOR", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(222, 224, "BNET_UGC_LIST_FOLLOWED_AUTHOR_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_42);
        addName(223, 225, "BNET_UGC_LIST_FOLLOWED_AUTHOR_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_43);
        addName(224, 226, "BNET_UGC_LIST_FOLLOWED_AUTHOR_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(225, 227, "BNET_UGC_RATE_CONTENT_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(226, 228, "BNET_UGC_RATE_CONTENT_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(227, 229, "BNET_UGC_RATE_CONTENT_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(228, 230, "BNET_UGC_GET_RATING_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(229, 231, "BNET_UGC_GET_RATING_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(230, 232, "BNET_UGC_GET_RATING_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(231, 233, "BNET_UGC_CREATE_NOTIFICATION_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(232, 234, "BNET_UGC_CREATE_NOTIFICATION_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_42);
        addName(233, 235, "BNET_UGC_CREATE_NOTIFICATION_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(234, 236, "BNET_UGC_GET_NOTIFICATIONS_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(235, 237, "BNET_UGC_GET_NOTIFICATIONS_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(236, 238, "BNET_UGC_GET_NOTIFICATIONS_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(237, 239, "BNET_UGC_READ_NOTIFICATION_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(238, 240, "BNET_UGC_READ_NOTIFICATION_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(239, 241, "BNET_UGC_READ_NOTIFICATION_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(240, 242, "BNET_UGC_GET_COMMENT_LIST_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(241, 243, "BNET_UGC_GET_COMMENT_LIST_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(242, 244, "BNET_UGC_GET_COMMENT_LIST_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(243, 245, "BNET_UGC_POST_COMMENT_LIST_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(244, 246, "BNET_UGC_POST_COMMENT_LIST_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(245, 247, "BNET_UGC_POST_COMMENT_LIST_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(246, 248, "BNET_UGC_POST_COMMENT_CONFLICT", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(247, 249, "BNET_UGC_SINGLE_PLATFORM_ALLOWED", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(248, 250, "BNET_UGC_MOD_NOT_AVAILABLE", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(249, 251, "BNET_UGC_REQUIRES_STEAM_LINKED_ACCOUNT", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(250, 252, "BNET_UGC_MOD_CANNOT_MARK_PUBLIC", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(251, 253, "BNET_UGC_WIP_MODE_CANNOT_BE_RATED", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(252, 254, "BNET_UGC_COMMENT_DOES_NOT_EXIST", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(253, 255, "BNET_UGC_USER_NOT_ADMIN", std_make_pair_BSPlatform_BNetResult_char_24);
        addName(254, 256, "BNET_UGC_NOT_AUTHENTICATED", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(255, 257, "BNET_UGC_ACCESS_TO_MODERATE_CONTENT_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_49);
        addName(256, 258, "BNET_UGC_CONTENT_NOT_IN_MODERATION", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(257, 259, "BNET_UGC_UNABLE_TO_ACCESS_CONTENT", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(258, 260, "BNET_UGC_MUST_BE_SUBSCRIBED_TO_RATE", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(259, 261, "BNET_CC_REQUIRES_CREATION_CLUB_ADMIN", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(260, 262, "BNET_CC_AUTHOR_EMAIL_NOT_CREATION_CLUB_MEMBER", std_make_pair_BSPlatform_BNetResult_char_46);
        addName(261, 263, "BNET_CC_AUTHOR_EMAIL_REQUIRED", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(262, 264, "BNET_CC_INVALID_AUTHOR_EMAIL", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(263, 265, "BNET_CC_CANNOT_SUBSCRIBE_TO_CREATION", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(264, 266, "BNET_CC_CANNOT_UNSUBSCRIBE_FROM_CREATION", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(265, 267, "BNET_CC_PURCHASE_REQUIRED_BEFORE_RATING", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(266, 268, "BNET_UGC_UNKNOWN_IMAGE_SIZE", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(267, 269, "BNET_DATA_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_20);
        addName(268, 270, "BNET_DATA_INCONSISTENCY", std_make_pair_BSPlatform_BNetResult_char_24);
        addName(269, 271, "BNET_ILLEGAL_OPERATION_ON_BRIEF_CONTENT", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(270, 272, "BNET_NO_FILE", std_make_pair_BSPlatform_BNetResult_char_13);
        addName(271, 273, "BNET_UGC_TITLE_UNAVAILABLE", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(272, 274, "BNET_UGC_FORBIDDEN_CONTENT", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(273, 275, "BNET_INVALID_DOWNLOADER", std_make_pair_BSPlatform_BNetResult_char_24);
        addName(274, 276, "BNET_ILLEGAL_FILE_OPERATION", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(275, 277, "BNET_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_15);
        addName(276, 278, "BNET_INVALID_BRANCH_STRUCTURE", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(277, 279, "BNET_FILE_ERROR", std_make_pair_BSPlatform_BNetResult_char_16);
        addName(278, 280, "BNET_INVALID_CHUCK_SIZE", std_make_pair_BSPlatform_BNetResult_char_24);
        addName(279, 281, "BNET_CONTENT_BUFFER_ERROR", std_make_pair_BSPlatform_BNetResult_char_26);
        addName(280, 282, "BNET_TEMP_FILE_ERROR", std_make_pair_BSPlatform_BNetResult_char_21);
        addName(281, 283, "BNET_CDP_BAD_REQUEST", std_make_pair_BSPlatform_BNetResult_char_21);
        addName(282, 284, "BNET_CDP_UNAUTHORIZED", std_make_pair_BSPlatform_BNetResult_char_22);
        addName(283, 285, "BNET_CDP_FORBIDDEN", std_make_pair_BSPlatform_BNetResult_char_19);
        addName(284, 286, "BNET_CDP_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_19);
        addName(285, 287, "BNET_CDP_INSECURE_REQUEST_OR_MISSING_AUTH", std_make_pair_BSPlatform_BNetResult_char_42);
        addName(286, 288, "BNET_CDP_AUTH_FAILED_OR_MISSING_AUTH", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(287, 289, "BNET_CDP_NOT_AUTHORIZED_FOR_THIS_ENVIRONMENT", std_make_pair_BSPlatform_BNetResult_char_45);
        addName(288, 290, "BNET_CDP_NON_EMPTY_ACCOUNT_STATUS", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(289, 291, "BNET_CDP_BRANCH_NOT_AVAILABLE_OR_NO_BUILD_ASSIGNED_TO_BRANCH", std_make_pair_BSPlatform_BNetResult_char_61);
        addName(290, 292, "BNET_CDP_FAILED_TO_RETRIEVE_GAMECODE_FROM_OAUTH_NO_CLIENT_ID_SET", std_make_pair_BSPlatform_BNetResult_char_65);
        addName(291, 293, "BNET_XB1_USER_ERROR", std_make_pair_BSPlatform_BNetResult_char_20);
        addName(292, 294, "BNET_XB1_USER_INVALID", std_make_pair_BSPlatform_BNetResult_char_22);
        addName(293, 295, "BNET_XB1_USER_NOT_SIGNED_IN", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(294, 296, "BNET_CATALOG_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_23);
        addName(295, 297, "BNET_CATALOG_ITEM_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(296, 298, "BNET_CATALOG_MISSING_ARGUMENTS", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(297, 299, "BNET_CATALOG_INVALID_ROW_VALUES", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(298, 300, "BNET_WALLET_INVALID_CURRENCY_ID", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(299, 301, "BNET_WALLET_MISSING_ARGUMENTS", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(300, 302, "BNET_FULFILLMENT_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(301, 303, "BNET_FULFILLMENT_INCOMPLETE", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(302, 304, "BNET_FULFILLMENT_ALREADY_FULFILLED_AND_ACTIVE", std_make_pair_BSPlatform_BNetResult_char_46);
        addName(303, 305, "BNET_FULFILLMENT_INVALID_PLATFORM", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(304, 306, "BNET_FULFILLMENT_INVALID_TOKEN", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(305, 307, "BNET_FULFILLMENT_PS4_SERVICE_UNAVAILABLE", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(306, 308, "BNET_FULFILLMENT_CATALOG_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(307, 309, "BNET_FULFILLMENT_XBOX_PRODUCT_ID_NOT_SET", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(308, 310, "BNET_MTX_CATALOG_ITEM_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(309, 311, "BNET_MTX_CATALOG_PRICE_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(310, 312, "BNET_MTX_CATALOG_ITEM_NOT_PUBLISHED", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(311, 313, "BNET_MTX_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_19);
        addName(312, 314, "BNET_MTX_CATALOG_NOT_PUBLISHED", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(313, 315, "BNET_MTX_DATABASE_CONFLICT", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(314, 316, "BNET_MTX_CURRENCY_MISSING_ARGUMENTS", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(315, 317, "BNET_MTX_CURRENCY_ID_INVALID", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(316, 318, "BNET_MTX_USER_WALLET_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(317, 319, "BNET_MTX_USER_WALLET_INSUFFICIENT_BALANCE", std_make_pair_BSPlatform_BNetResult_char_42);
        addName(318, 320, "BNET_MTX_FULFILLMENT_NOT_FOUND", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(319, 321, "BNET_MTX_ITEM_ALREADY_FULFILLED_AND_ACTIVE", std_make_pair_BSPlatform_BNetResult_char_43);
        addName(320, 322, "BNET_INTERNAL", std_make_pair_BSPlatform_BNetResult_char_14);
        addName(321, 323, "BNET_INTERNAL_JSON_ERROR", std_make_pair_BSPlatform_BNetResult_char_25);
        addName(322, 324, "BNET_OUT_OF_MEMORY", std_make_pair_BSPlatform_BNetResult_char_19);
        addName(323, 325, "BNET_NONE", std_make_pair_BSPlatform_BNetResult_char_10);
    }
    if (!(initialized & 2)) {
        S2_BSBDKHelpers = initialized | 2;
        BSTStaticHashMap_ctor_char(&mapBNetResultMapping_BSBDKHelpers_2);
        atexit_atonexit(atexit_BSPlatform_GetBNetResultString_mapBNetResultMapping);
    }
    if (!binit_BSBDKHelpers_2) {
        binit_BSBDKHelpers_2 = true;
        for (size_t i = 0; i < 324; ++i) {
            const ResultName& entry = arrayBNetResultMapping_BSBDKHelpers_2[i];
            BSTHashMapBase_SetAt_char(&mapBNetResultMapping_BSBDKHelpers_2, &entry.code, &entry.name);
        }
    }
    return FindName(&mapBNetResultMapping_BSBDKHelpers_2, aeResult, "");
}
}   // namespace ns_BSPlatform_GetBNetResultString

// @f4 0x1425a2290  bsplatform/BSBDKHelpers.cpp:1025
namespace ns_BSPlatform_GetBNetResultUserMessage {
struct ResultName { uint32_t code; const char* name; };
struct NameTable;
typedef ResultName* (*NameConstructor)(ResultName*, const uint32_t&, const char*);
extern ResultName arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[324];
extern uint32_t S3_BSBDKHelpers;
extern bool binit_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage;
extern NameTable mapBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage;
void BSTStaticHashMap_ctor_char(NameTable*);
void atexit_BSPlatform_GetBNetResultUserMessage_mapBNetResultMapping();
int atexit_atonexit(void (*)());
void BSTHashMapBase_SetAt_char(NameTable*, const uint32_t*, const char* const*);
void BSTHashMapBase_GetAt_BSPlatform_324(NameTable*, const uint32_t*, const char**);
ResultName* std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers(ResultName*, const ResultName*, int);
ResultName* std_make_pair_BSPlatform_BNetResult_char_23(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_21(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_12(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_29(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_19(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_32(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_16(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_14(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_22(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_46(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_39(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_31(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_45(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_17(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_36(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_30(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_27(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_35(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_37(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_20(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_41(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_56(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_38(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_28(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_25(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_34(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_33(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_26(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_24(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_18(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_15(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_40(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_60(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_48(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_47(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_8(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_10(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_11(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_57(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_62(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_42(ResultName*, const uint32_t&, const char*);
ResultName* std_make_pair_BSPlatform_BNetResult_char_5(ResultName*, const uint32_t&, const char*);

static void SetName(ResultName& entry, uint32_t code, const char* name) {
    entry.code = code;
    entry.name = name;
}

static const char* FindName(NameTable* table, const uint32_t& code, const char* fallback) {
    BSTHashMapBase_GetAt_BSPlatform_324(table, &code, &fallback);
    return fallback;
}

const char* BSPlatform_GetBNetResultUserMessage(uint32_t aeResult) {
    uint32_t initialized = S3_BSBDKHelpers;
    if (!(initialized & 1)) {
        S3_BSBDKHelpers = initialized |= 1;
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[0], 0, "The Bethesda.net operation completed successfully.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[1], 1, "The Bethesda.net operation is still in progress.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[2], 2, "The Bethesda.net request ID was invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[3], 3, "An invalid argument was used.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[4], 4, "An unknown error occurred.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[5], 5, "Bethesda.net is not enabled.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[6], 6, "Bethesda.net is not initialized.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[7], 7, "The Bethesda.net user is not logged in.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[8], 8, "Invalid URL");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[9], 9, "Unrecognized URL Scheme");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[10], 10, "An unknown method was used.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[11], 11, "Already Connected");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[12], 12, "Cannot Connect");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[13], 13, "Timeout");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[14], 14, "DNS Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[15], 15, "Cancelled");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[16], 16, "An HTTP client error has occurred.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[17], 17, "An HTTP server error has occurred.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[18], 18, "An unknown HTTP response code was returned.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[19], 19, "User Expired");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[20], 20, "WinHTTP: Out of Handles");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[21], 21, "WinHTTP: Internal Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[22], 22, "WinHTTP: Invalid Option");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[23], 23, "WinHTTP: Option Not Settable");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[24], 24, "WinHTTP: Shutdown");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[25], 25, "WinHTTP: Login Failure");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[26], 26, "WinHTTP: Incorrect Handle Type");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[27], 27, "WinHTTP: Incorrect Handle State");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[28], 28, "WinHTTP: Connection Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[29], 29, "WinHTTP: Resend Request");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[30], 30, "WinHTTP: Client Auth Cert Needed");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[31], 31, "WinHTTP: Cannot Call Before Open");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[32], 32, "WinHTTP: Cannot Call Before Send");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[33], 33, "WinHTTP: Cannot Call After Send");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[34], 34, "WinHTTP: Cannot Call After Open");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[35], 35, "WinHTTP: Header Not Found");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[36], 36, "WinHTTP: Invalid Server Response");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[37], 37, "WinHTTP: Invalid header");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[38], 38, "WinHTTP: Invalid Query Request");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[39], 39, "WinHTTP: Header Already Exists");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[40], 40, "WinHTTP: Redirect Failed");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[41], 41, "WinHTTP: AutoProxy Service Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[42], 42, "WinHTTP: Bad AutoProxy Script");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[43], 43, "WinHTTP: Unable to Download Script");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[44], 44, "WinHTTP: Unhandled Script Type");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[45], 45, "WinHTTP: Script Execution Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[46], 46, "WinHTTP: Not Initialized");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[47], 47, "WinHTTP: Secure Failure");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[48], 48, "WinHTTP: Secure Cert Date Invalid");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[49], 49, "WinHTTP: Secure Cert CN Invalid");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[50], 50, "WinHTTP: Secure Invalid CA");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[51], 51, "WinHTTP: Secure Cert Revocation Failed");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[52], 52, "WinHTTP: Secure Channel Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[53], 53, "WinHTTP: Secure Invalid Cert");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[54], 54, "WinHTTP: Secure Cert Revoked");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[55], 55, "WinHTTP: Secure Cert Wrong Usage");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[56], 56, "WinHTTP: Auto Detection Failed");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[57], 57, "WinHTTP: Header Count Exceeded");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[58], 58, "WinHTTP: Header Size Overflow");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[59], 59, "WinHTTP: Chunked Encoding Header Size Overflow");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[60], 60, "WinHTTP: Response Drain Overflow");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[61], 61, "WinHTTP: Client Cert No Private Key");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[62], 62, "WinHTTP: Client Cert No Access Key");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[63], 63, "Internal Windows Error: Not Enough Memory");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[64], 64, "Internal Windows Error: Insufficient Buffer");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[65], 65, "Internal Windows Error: Invalid Handle");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[66], 66, "Internal Windows Error: No More Files");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[67], 67, "Internal Windows Error: No More Items");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[68], 68, "Internal Windows Error: Not Supported");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[69], 69, "Internal Xbox One Error: Unexpected");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[70], 70, "Internal Xbox One Error: Fail");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[71], 71, "Internal Xbox One Error: Invalid Argument");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[72], 72, "Internal Xbox One Error: Access Denied");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[73], 73, "Internal Xbox One Error: No Session");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[74], 74, "Internal Xbox One Error: Data Not Available");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[75], 75, "Internal Xbox One Error: Download Failure");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[76], 76, "Internal Xbox One Error: Authentication Required");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[77], 77, "Internal Xbox One Error: No Valid Media");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[78], 78, "Internal Xbox One Error: Invalid Request");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[79], 79, "Internal Xbox One Error: Unknown Protocol");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[80], 80, "Internal Xbox One Error: Security Problem");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[81], 81, "Internal Xbox One Error: Cannot Load Data");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[82], 82, "Internal Xbox One Error: Cannot Instantiate Object");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[83], 83, "Internal Xbox One Error: Invalid Certificate");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[84], 84, "Internal Xbox One Error: Redirect Failed");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[85], 85, "Internal Xbox One Error: Redirect To Directory");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[86], 86, "Internal PS4 Error: NET Bad F");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[87], 87, "Internal PS4 Error: NET Not Empty");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[88], 88, "Internal PS4 Error: NET Invalid");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[89], 89, "Internal PS4 Error: NET File");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[90], 90, "Internal PS4 Error: NET Name Too Long");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[91], 91, "Internal PS4 Error: SSL Out of Size");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[92], 92, "Internal PS4 Error: HTTP Already Init");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[93], 93, "Internal PS4 Error: HTTP Before Init");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[94], 94, "Internal PS4 Error: HTTP Busy");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[95], 95, "Internal PS4 Error: HTTP Invalid ID");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[96], 96, "Internal PS4 Error: HTTP Invalid Version");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[97], 97, "Internal PS4 Error: HTTP SSL");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[98], 98, "Internal PS4 Error: HTTP Again");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[99], 99, "Internal PS4 Error: HTTP Proxy");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[100], 100, "Internal PS4 Error: HTTP Out of Size");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[101], 101, "Internal PS4 Error: HTTP Invalid Value");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[102], 102, "Internal PS4 Error: HTTP Invalid Cert");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[103], 103, "Internal PS4 Error: HTTP Before Send");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[104], 104, "Internal PS4 Error: HTTP After Send");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[105], 105, "Internal PS4 Error: HTTP Read by Head");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[106], 106, "Invalid Username or Password");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[107], 107, "Account Not Linked");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[108], 108, "External Authentication Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[109], 109, "One Time Password (OTP) Required");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[110], 110, "Unaccepted Legal Document");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[111], 111, "Outside Grace Period");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[112], 112, "The Bethesda.net account is not COPPA compliant.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[113], 115, "The Bethesda.net account has been banned.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[114], 116, "The Bethesda.net account has been banned.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[115], 117, "The Bethesda.net account has been banned.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[116], 118, "This device has been banned");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[117], 119, "The username is already taken.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[118], 120, "The email address is already taken.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[119], 121, "The username is invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[120], 122, "The password is invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[121], 123, "The email address is invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[122], 124, "The legal document ID is invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[123], 125, "The country is invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[124], 126, "The COPPA compliant setting is invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[125], 127, "The secret answer is invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[126], 128, "The secret answer is invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[127], 129, "The language is invalid.");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[128], 130, "Bad Request");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[129], 131, "Invalid JSON");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[130], 132, "Missing JSON Parameters");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[131], 133, "Required Data Missing");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[132], 134, "Data Mismatch");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[133], 135, "API Communication Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[134], 136, "Unauthorized");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[135], 137, "Invalid Data");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[136], 138, "Invalid Access Token");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[137], 139, "Invalid or Missing Access API Key");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[138], 140, "Invalid or Missing Server API Key");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[139], 141, "Invalid Server API Key Permission");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[140], 142, "No Server API Key Permission");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[141], 143, "Invalid Server API Key for Remote Access");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[142], 144, "Forbidden");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[143], 145, "Unknown Endpoint");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[144], 146, "Unknown Account");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[145], 147, "Method Not Allowed");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[146], 148, "Conflict");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[147], 149, "Object Already Exists");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[148], 150, "Unprocessable Entity");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[149], 151, "Invalid Object Data");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[150], 152, "Too Many Requests");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[151], 153, "Server Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[152], 154, "Operational Error");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[153], 155, "Maintenance in Progress");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[154], 156, "Service Disabled");
        SetName(arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[155], 157, "Parameter Invalid or Missing");
        ResultName entry = {158, "Profanity or Invalid Header or Parameter"};
        std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers(&arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[156], &entry, 0);
        uint32_t ptext;
        const auto addName = [&](size_t index, uint32_t value, const char* text, NameConstructor construct) {
            ptext = value;
            std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers(&arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[index], construct(&entry, ptext, text), 0);
        };
        addName(157, 159, "Invalid Input Received", std_make_pair_BSPlatform_BNetResult_char_23);
        addName(158, 160, "Syntax Error in JSON", std_make_pair_BSPlatform_BNetResult_char_21);
        addName(159, 161, "Invalid URL", std_make_pair_BSPlatform_BNetResult_char_12);
        addName(160, 162, "Global Service Rate Exceeded", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(161, 163, "User Rate Exceeded", std_make_pair_BSPlatform_BNetResult_char_19);
        addName(162, 164, "Internal or Communication Error", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(163, 165, "Invalid Captcha", std_make_pair_BSPlatform_BNetResult_char_16);
        addName(164, 166, "Invalid Token", std_make_pair_BSPlatform_BNetResult_char_14);
        addName(165, 167, "Maximum Media Reached", std_make_pair_BSPlatform_BNetResult_char_22);
        addName(166, 168, "Insufficient Data Provided to Initiate Upload", std_make_pair_BSPlatform_BNetResult_char_46);
        addName(167, 169, "Upload Already in Progress for Content", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(168, 170, "Upload Not Started for Content", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(169, 171, "Uploaded Count Does Not Match Expected Count", std_make_pair_BSPlatform_BNetResult_char_45);
        addName(170, 172, "Checksum Failure", std_make_pair_BSPlatform_BNetResult_char_17);
        addName(171, 173, "Invalid Action on Non Active Upload", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(172, 174, "Validation Error", std_make_pair_BSPlatform_BNetResult_char_17);
        addName(173, 175, "Mod Data Backend Upload Error", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(174, 176, "Image or Media Backend Upload Error", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(175, 177, "File Reconstruction Failed", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(176, 178, "Request Invalid", std_make_pair_BSPlatform_BNetResult_char_16);
        addName(177, 179, "User Not Allowed to Access Content", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(178, 180, "Content Name Is Not Unique", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(179, 181, "User Not Allowed to Access User Info", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(180, 182, "Content Does Not Exist", std_make_pair_BSPlatform_BNetResult_char_23);
        addName(181, 183, "User Does Not Exist", std_make_pair_BSPlatform_BNetResult_char_20);
        addName(182, 184, "Content or Subscription Does Not Exist", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(183, 185, "User Already Subscribed to Content", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(184, 186, "User Not Subscribed to Content", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(185, 187, "User Not Allowed to Create Content", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(186, 188, "Username or Email Address Already in Use", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(187, 189, "Account Creation Not Allowed", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(188, 190, "User Not Allowed to Create Accounts", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(189, 191, "User Not Allowed to Manage Subscriptions", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(190, 192, "Subscription Already Exists or Max Subscription Reached", std_make_pair_BSPlatform_BNetResult_char_56);
        addName(191, 193, "User Not Allowed to Manage Properties", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(192, 194, "User Not Allowed to Get Notifications", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(193, 195, "Inbox Does Not Exist", std_make_pair_BSPlatform_BNetResult_char_21);
        addName(194, 196, "User Not Allowed to Mark Notification as Read", std_make_pair_BSPlatform_BNetResult_char_46);
        addName(195, 197, "Notification Does Not Exist", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(196, 198, "Adding Release Notes Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(197, 199, "Adding Release Notes Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(198, 200, "Adding Release Notes Was Not Found", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(199, 201, "Getting Release Notes Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(200, 202, "Getting Release Notes Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(201, 203, "Getting Release Notes Was Not Found", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(202, 204, "Media Edit Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(203, 205, "Media Edit Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(204, 206, "Media Edit Was Not Found", std_make_pair_BSPlatform_BNetResult_char_25);
        addName(205, 207, "Follow Content Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(206, 208, "Follow Content Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(207, 209, "Follow Content Was Not Found", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(208, 210, "Unfollow Content Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(209, 211, "Unfollow Content Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(210, 212, "Unfollow Content Was Not Found", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(211, 213, "List Followed Content Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(212, 214, "List Followed Content Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(213, 215, "List Followed Content Was Not Found", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(214, 216, "Allow Author Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(215, 217, "Allow Author Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(216, 218, "Allow Author Was Not Found", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(217, 219, "User Is Already Following Author", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(218, 220, "Unfollow Author Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(219, 221, "Unfollow Author Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(220, 222, "Unfollow Author Was Not Found", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(221, 223, "User Not Following Author", std_make_pair_BSPlatform_BNetResult_char_26);
        addName(222, 224, "List Followed Author Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(223, 225, "List Followed Author Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(224, 226, "List Followed Author Was Not Found", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(225, 227, "Rate Content Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(226, 228, "Rate Content Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(227, 229, "Rate Content Was Not Found", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(228, 230, "Get Rating Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(229, 231, "Get Rating Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(230, 232, "Get Rating Was Not Found", std_make_pair_BSPlatform_BNetResult_char_25);
        addName(231, 233, "Create Notification Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(232, 234, "Create Notification Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_36);
        addName(233, 235, "Create Notification Was Not Found", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(234, 236, "Get Notification Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(235, 237, "Get Notification Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(236, 238, "Get Notification Was Not Found", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(237, 239, "Read Notification Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(238, 240, "Read Notification Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(239, 241, "Read Notification Was Not Found", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(240, 242, "Get Comment List Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(241, 243, "Get Comment List Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(242, 244, "Get Comment List Was Not Found", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(243, 245, "Post Comment List Is a Bad Request", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(244, 246, "Post Comment List Is Unauthorized", std_make_pair_BSPlatform_BNetResult_char_34);
        addName(245, 247, "Post Comment List Was Not Found", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(246, 248, "Post Comment Had a Conflict", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(247, 249, "Single Platform Allowed", std_make_pair_BSPlatform_BNetResult_char_24);
        addName(248, 250, "Mod Not Available", std_make_pair_BSPlatform_BNetResult_char_18);
        addName(249, 251, "Requires Steam Linked Account", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(250, 252, "Mod Cannot Mark Public", std_make_pair_BSPlatform_BNetResult_char_23);
        addName(251, 253, "WIP Mode Cannot Be Rated", std_make_pair_BSPlatform_BNetResult_char_25);
        addName(252, 254, "Comment Does Not Exist", std_make_pair_BSPlatform_BNetResult_char_23);
        addName(253, 255, "User Not Admin", std_make_pair_BSPlatform_BNetResult_char_15);
        addName(254, 256, "Not Authenticated", std_make_pair_BSPlatform_BNetResult_char_18);
        addName(255, 257, "Access to Moderate Content Unauthorized", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(256, 258, "Content Not in Moderation", std_make_pair_BSPlatform_BNetResult_char_26);
        addName(257, 259, "Unable to Access Content", std_make_pair_BSPlatform_BNetResult_char_25);
        addName(258, 260, "Must Be Subscribed to Rate", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(259, 261, "Operation requires a Creation Club Admin (CC_USER) account.", std_make_pair_BSPlatform_BNetResult_char_60);
        addName(260, 262, "The author email is not a Creation Club member.", std_make_pair_BSPlatform_BNetResult_char_48);
        addName(261, 263, "An author email is required.", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(262, 264, "The author email is not a Bethesda.net member.", std_make_pair_BSPlatform_BNetResult_char_47);
        addName(263, 265, "Cannot Subscribe to Creation", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(264, 266, "Cannot Unsubscribe from Creation", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(265, 267, "Purchase Required Before Rating Creation", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(266, 268, "Unknown Image Size", std_make_pair_BSPlatform_BNetResult_char_19);
        addName(267, 269, "Data Not Found", std_make_pair_BSPlatform_BNetResult_char_15);
        addName(268, 270, "Data Inconsistency", std_make_pair_BSPlatform_BNetResult_char_19);
        addName(269, 271, "Illegal Operation on Brief Content", std_make_pair_BSPlatform_BNetResult_char_35);
        addName(270, 272, "No File", std_make_pair_BSPlatform_BNetResult_char_8);
        addName(271, 273, "The title is not available.", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(272, 274, "The content is not allowed.", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(273, 275, "Invalid Downloader", std_make_pair_BSPlatform_BNetResult_char_19);
        addName(274, 276, "Illegal File Operation", std_make_pair_BSPlatform_BNetResult_char_23);
        addName(275, 277, "Not Found", std_make_pair_BSPlatform_BNetResult_char_10);
        addName(276, 278, "Invalid Branch Structure", std_make_pair_BSPlatform_BNetResult_char_25);
        addName(277, 279, "File Error", std_make_pair_BSPlatform_BNetResult_char_11);
        addName(278, 280, "A file chuck was not the expected size.", std_make_pair_BSPlatform_BNetResult_char_40);
        addName(279, 281, "Could not update content buffer.", std_make_pair_BSPlatform_BNetResult_char_33);
        addName(280, 282, "Could not create temp file.", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(281, 283, "CDP: Bad Request", std_make_pair_BSPlatform_BNetResult_char_17);
        addName(282, 284, "CDP: Not Authorized", std_make_pair_BSPlatform_BNetResult_char_20);
        addName(283, 285, "CDP: Forbidden", std_make_pair_BSPlatform_BNetResult_char_15);
        addName(284, 286, "CDP: Not Found", std_make_pair_BSPlatform_BNetResult_char_15);
        addName(285, 287, "CDP: Insecure Request or Missing Auth", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(286, 288, "CDP: Authentication Failed or Missing", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(287, 289, "CDP: Not Authorized for This Environment", std_make_pair_BSPlatform_BNetResult_char_41);
        addName(288, 290, "CDP: Non-Empty Account Status", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(289, 291, "CDP: Branch Not Available or No Build Assigned to Branch", std_make_pair_BSPlatform_BNetResult_char_57);
        addName(290, 292, "CDP: Failed to Retrieve GameCode from OAuth, No Client ID Set", std_make_pair_BSPlatform_BNetResult_char_62);
        addName(291, 293, "Xbox One User Error", std_make_pair_BSPlatform_BNetResult_char_20);
        addName(292, 294, "Xbox One User Invalid", std_make_pair_BSPlatform_BNetResult_char_22);
        addName(293, 295, "Xbox One User Not Signed In", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(294, 296, "Catalog: Not Found", std_make_pair_BSPlatform_BNetResult_char_19);
        addName(295, 297, "Catalog: Item Not Found", std_make_pair_BSPlatform_BNetResult_char_24);
        addName(296, 298, "Catalog: Missing Arguments", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(297, 299, "Catalog: Invalid Row Values", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(298, 300, "Wallet: Invalid Currency ID", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(299, 301, "Wallet: Missing Arguments", std_make_pair_BSPlatform_BNetResult_char_26);
        addName(300, 302, "Fulfillment: Not Found", std_make_pair_BSPlatform_BNetResult_char_23);
        addName(301, 303, "Fulfillment: Incomplete", std_make_pair_BSPlatform_BNetResult_char_24);
        addName(302, 304, "Fulfillment: Already Fulfilled and Active", std_make_pair_BSPlatform_BNetResult_char_42);
        addName(303, 305, "Fulfillment: Invalid Platform", std_make_pair_BSPlatform_BNetResult_char_30);
        addName(304, 306, "Fulfillment: Invalid Token", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(305, 307, "Fulfillment: PS4 Service Unavailable", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(306, 308, "Fulfillment: Catalog Not Found", std_make_pair_BSPlatform_BNetResult_char_31);
        addName(307, 309, "Fulfillment: Xbox Product ID Not Set", std_make_pair_BSPlatform_BNetResult_char_37);
        addName(308, 310, "MTX: Catalog Item Not Found", std_make_pair_BSPlatform_BNetResult_char_28);
        addName(309, 311, "MTX: Catalog Price Not Found", std_make_pair_BSPlatform_BNetResult_char_29);
        addName(310, 312, "MTX: Catalog Item Not Published", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(311, 313, "MTX: Not Found", std_make_pair_BSPlatform_BNetResult_char_15);
        addName(312, 314, "MTX: Catalog Not Published", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(313, 315, "MTX: Database Conflict", std_make_pair_BSPlatform_BNetResult_char_23);
        addName(314, 316, "MTX: Currency Missing Arguments", std_make_pair_BSPlatform_BNetResult_char_32);
        addName(315, 317, "MTX: Currency ID Invalid", std_make_pair_BSPlatform_BNetResult_char_25);
        addName(316, 318, "MTX: User Wallet Not Found", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(317, 319, "MTX: User Wallet Insufficient Balance", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(318, 320, "MTX: Fulfillment Not Found", std_make_pair_BSPlatform_BNetResult_char_27);
        addName(319, 321, "MTX: Item Already Fulfilled and Active", std_make_pair_BSPlatform_BNetResult_char_39);
        addName(320, 322, "Internal Error", std_make_pair_BSPlatform_BNetResult_char_15);
        addName(321, 323, "An unrecoverable JSON error occurred.", std_make_pair_BSPlatform_BNetResult_char_38);
        addName(322, 324, "Out of Memory", std_make_pair_BSPlatform_BNetResult_char_14);
        addName(323, 325, "None", std_make_pair_BSPlatform_BNetResult_char_5);
    }
    if (!(initialized & 2)) {
        S3_BSBDKHelpers = initialized | 2;
        BSTStaticHashMap_ctor_char(&mapBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage);
        atexit_atonexit(atexit_BSPlatform_GetBNetResultUserMessage_mapBNetResultMapping);
    }
    if (!binit_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage) {
        binit_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage = true;
        for (size_t i = 0; i < 324; ++i) {
            const ResultName& entry = arrayBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage[i];
            BSTHashMapBase_SetAt_char(&mapBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage, &entry.code, &entry.name);
        }
    }
    return FindName(&mapBNetResultMapping_BSBDKHelpers_BSPlatform_GetBNetResultUserMessage, aeResult, "");
}
}   // namespace ns_BSPlatform_GetBNetResultUserMessage

// @f4 0x1425a4f60  VC/utility:182
namespace ns_std_pair_bnet_BNetError_BSPlatform_BNetResult_ctor_BSBDKHelpers {
// A pointer and a 32-bit value.
struct PointerAndValue
{
	void* m_pointer;       // 00
	unsigned int m_value;  // 08

	PointerAndValue* std_pair_bnet_BNetError_BSPlatform_BNetResult_ctor_BSBDKHelpers(const PointerAndValue& a_other);
};

// Copies the other record into this one; returns this.
PointerAndValue* PointerAndValue::std_pair_bnet_BNetError_BSPlatform_BNetResult_ctor_BSBDKHelpers(const PointerAndValue& _Right)
{
	m_pointer = _Right.m_pointer;
	m_value = _Right.m_value;
	return this;
}
}   // namespace ns_std_pair_bnet_BNetError_BSPlatform_BNetResult_ctor_BSBDKHelpers

// @f4 0x1425a4f70  VC/utility:138
extern "C" void* std_pair_bnet_BNetError_BSPlatform_BNetResult_ctor_BSBDKHelpers_2(void* dest, void* src, uint32_t* val)
{
    *reinterpret_cast<uint64_t*>(dest) = *reinterpret_cast<uint64_t*>(src);
    *reinterpret_cast<uint32_t*>((uint8_t*)dest + 8) = *val;

    return dest;
}

// @f4 0x1425a4f80  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_5 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_5(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_5

// @f4 0x1425a4f90  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_8 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_8(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_8

// @f4 0x1425a4fa0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_9 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_9(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_9

// @f4 0x1425a4fb0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_10 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_10(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_10

// @f4 0x1425a4fc0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_16 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_16(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_16

// @f4 0x1425a4fd0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_17 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_17(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_17

// @f4 0x1425a4fe0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_18 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_18(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_18

// @f4 0x1425a4ff0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_19 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_19(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_19

// @f4 0x1425a5000  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_20 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_20(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_20

// @f4 0x1425a5010  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_21 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_21(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_21

// @f4 0x1425a5020  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_22 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_22(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_22

// @f4 0x1425a5030  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_23 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_23(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_23

// @f4 0x1425a5040  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_24 {
void *std_pair_BSPlatform_BNetResult_char_ctor_24(void *object, const uint32_t *_Val1, uint64_t _Val2) {
  uint32_t value = *_Val1;
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint64_t *>(bytes + 8) = _Val2;
  *reinterpret_cast<uint32_t *>(object) = value;
  return object;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_24

// @f4 0x1425a5050  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_25 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_25(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_25

// @f4 0x1425a5060  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_26 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_26(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_26

// @f4 0x1425a5070  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_27 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_27(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_27

// @f4 0x1425a5080  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_28 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_28(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_28

// @f4 0x1425a5090  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_29 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_29(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_29

// @f4 0x1425a50a0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_30 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_30(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_30

// @f4 0x1425a50b0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_31 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_31(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_31

// @f4 0x1425a50c0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_32 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_32(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_32

// @f4 0x1425a50d0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_33 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_33(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_33

// @f4 0x1425a50e0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_34 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_34(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_34

// @f4 0x1425a50f0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_35 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_35(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_35

// @f4 0x1425a5100  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_36 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_36(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_36

// @f4 0x1425a5110  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_37 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_37(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_37

// @f4 0x1425a5120  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_38 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_38(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_38

// @f4 0x1425a5130  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_39 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_39(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_39

// @f4 0x1425a5140  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_40 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_40(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_40

// @f4 0x1425a5150  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_41 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_41(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_41

// @f4 0x1425a5160  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_42 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_42(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_42

// @f4 0x1425a5170  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_43 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_43(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_43

// @f4 0x1425a5180  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_44 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_44(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_44

// @f4 0x1425a5190  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_45 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_45(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_45

// @f4 0x1425a51a0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_46 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_46(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_46

// @f4 0x1425a51b0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_47 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_47(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_47

// @f4 0x1425a51c0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_48 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_48(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_48

// @f4 0x1425a51d0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_49 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_49(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_49

// @f4 0x1425a51e0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_50 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_50(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_50

// @f4 0x1425a51f0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_51 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_51(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_51

// @f4 0x1425a5200  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_52 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_52(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_52

// @f4 0x1425a5210  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_54 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_54(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_54

// @f4 0x1425a5220  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_55 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_55(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_55

// @f4 0x1425a5230  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_56 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_56(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_56

// @f4 0x1425a5240  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_57 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_57(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_57

// @f4 0x1425a5250  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_60 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_60(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_60

// @f4 0x1425a5260  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_61 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_61(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_61

// @f4 0x1425a5270  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_62 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_62(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_62

// @f4 0x1425a5280  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_65 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_65(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_65

// @f4 0x1425a5290  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_11 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_11(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_11

// @f4 0x1425a52a0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_12 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_12(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_12

// @f4 0x1425a52b0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_13 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_13(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_13

// @f4 0x1425a52c0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_14 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_14(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_14

// @f4 0x1425a52d0  VC/utility:138
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_15 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_pair_BSPlatform_BNetResult_char_ctor_15(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_15

// @f4 0x1425a52e0  VC/utility:182
namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers {
// A 32-bit value and a pointer.
struct ValueAndPointer
{
	unsigned int m_value;  // 00
	void* m_pointer;       // 08

	ValueAndPointer* std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers(const ValueAndPointer& a_other);
};

// Copies the other record into this one; returns this.
ValueAndPointer* ValueAndPointer::std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers(const ValueAndPointer& _Right)
{
	m_value = _Right.m_value;
	m_pointer = _Right.m_pointer;
	return this;
}
}   // namespace ns_std_pair_BSPlatform_BNetResult_char_ctor_BSBDKHelpers

// @f4 0x1425a52f0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_bnet_BNetError_BSBDKHelpers: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_bnet_BNetError_BSBDKHelpers(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1425a5310  bscore/BSCRC32.h:96
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_bnet_BNetError_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}

// @f4 0x1425a5330  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSPlatform_BNetResult_BSBDKHelpers {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_BSPlatform_BNetResult_BSBDKHelpers(const uint32_t* aData, int aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *aData, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSPlatform_BNetResult_BSBDKHelpers

// @f4 0x1425a5350  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_BSPlatform_BNetResult_BSIntToType {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_BSPlatform_BNetResult_BSIntToType(int* aData, int aInitialValue, void* apUnused)
{
	int uiCRC;
	BSCRC32_GenerateCRC_2(&uiCRC, *aData, aInitialValue);
	return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSPlatform_BNetResult_BSIntToType

// @f4 0x1425a5370  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers

// @f4 0x1425a53e0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers(Table* table, TableEntry* apTable, uint32_t auiHashValue, void** aKey, uint32_t* aValue)
{
    TableEntry* found = 0;
    if (apTable) {
        TableEntry* node = &apTable[(table->size - 1) & auiHashValue];
        if (node && node->next) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *aValue = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers

// @f4 0x1425a5450  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bnet {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_bnet(void* self, VisitFn aFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x3018);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                aFunctor(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (abFreeMemory) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x3018) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bnet

// @f4 0x1425a54e0  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_BSPlatform_324(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x3018);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x3018) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}

// @f4 0x1425a5570  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers {
struct ScatterEntry {
    uint64_t key;
    uint32_t value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const uint32_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bnet(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1425a5570
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bnet(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers

// @f4 0x1425a56e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPlatform_324(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPlatform_324(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers

// @f4 0x1425a5850  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers {
extern "C" {
void BSCRC32_GenerateCRC_uint64(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_bnet(void* self);
}

struct EntryOwner
{
    char pad_0[0x3018];
    void* entryList_3018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** aKey, void* aValue, void* arPreviousValue)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_uint64(&slot, *aKey, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers(self, self->entryList_3018, index, aKey, aValue, arPreviousValue);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_bnet(self);
        result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers(self, self->entryList_3018, index, aKey, aValue, arPreviousValue);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers

// @f4 0x1425a58f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers {
extern "C" {
void BSCRC32_GenerateCRC_2(unsigned int* outSlot, unsigned int, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_BSPlatform_324(void* self);
}

struct EntryOwner
{
    char pad_0[0x3018];
    void* entryList_3018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** aKey, void* aValue, void* arPreviousValue)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_2(&slot, *(unsigned int*)aKey, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers(self, self->entryList_3018, index, aKey, aValue, arPreviousValue);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_BSPlatform_324(self);
        result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers(self, self->entryList_3018, index, aKey, aValue, arPreviousValue);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers

// @f4 0x1425a5d00  VC/utility:270
namespace ns_std_make_pair_bnet_BNetError_BSPlatform_BNetResult {
// A pointer and a 32-bit value, as a pair.
struct PointerAndValue : public std::pair<void*, unsigned int>
{
	PointerAndValue* std_make_pair_bnet_BNetError_BSPlatform_BNetResult(void* const& a_pointer, const unsigned int& a_value);
};

// Sets both members from the arguments; returns this.
PointerAndValue* PointerAndValue::std_make_pair_bnet_BNetError_BSPlatform_BNetResult(void* const& _Val1, const unsigned int& _Val2)
{
	std::pair<void*, unsigned int>::operator=(std::pair<void*, unsigned int>(_Val1, _Val2));
	return this;
}
}   // namespace ns_std_make_pair_bnet_BNetError_BSPlatform_BNetResult

// @f4 0x1425a5d10  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_5 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_5(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_5

// @f4 0x1425a5d20  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_8 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_8(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_8

// @f4 0x1425a5d30  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_9 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_9(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_9

// @f4 0x1425a5d40  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_10 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_10(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_10

// @f4 0x1425a5d50  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_16 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_16(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_16

// @f4 0x1425a5d60  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_17 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_17(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_17

// @f4 0x1425a5d70  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_18 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_18(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_18

// @f4 0x1425a5d80  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_19 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_19(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_19

// @f4 0x1425a5d90  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_20 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_20(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_20

// @f4 0x1425a5da0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_21 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_21(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_21

// @f4 0x1425a5db0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_22 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_22(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_22

// @f4 0x1425a5dc0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_23 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_23(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_23

// @f4 0x1425a5dd0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_24 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_24(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_24

// @f4 0x1425a5de0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_25 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_25(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_25

// @f4 0x1425a5df0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_26 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_26(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_26

// @f4 0x1425a5e00  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_27 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_27(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_27

// @f4 0x1425a5e10  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_28 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_28(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_28

// @f4 0x1425a5e20  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_29 {
// std_make_pair_BSPlatform_BNetResult_char_29: fills an (ID, pointer) pair and returns it.

struct IDPointerPair
{
    IDPointerPair* std_make_pair_BSPlatform_BNetResult_char_29(const unsigned int& a_id, void* a_pointer);

    unsigned int id;
    void* pointer;
};

IDPointerPair* IDPointerPair::std_make_pair_BSPlatform_BNetResult_char_29(const unsigned int& _Val1, void* _Val2)
{
    unsigned int id = _Val1;
    pointer = _Val2;
    this->id = id;
    return this;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_29

// @f4 0x1425a5e30  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_30 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_30(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_30

// @f4 0x1425a5e40  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_31 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_31(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_31

// @f4 0x1425a5e50  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_32 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_32(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_32

// @f4 0x1425a5e60  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_33 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_33(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_33

// @f4 0x1425a5e70  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_34 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_34(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_34

// @f4 0x1425a5e80  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_35 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_35(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_35

// @f4 0x1425a5e90  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_36 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_36(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_36

// @f4 0x1425a5ea0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_37 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_37(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_37

// @f4 0x1425a5eb0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_38 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_38(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_38

// @f4 0x1425a5ec0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_39 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_39(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_39

// @f4 0x1425a5ed0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_40 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_40(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_40

// @f4 0x1425a5ee0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_41 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_41(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_41

// @f4 0x1425a5ef0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_42 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_42(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_42

// @f4 0x1425a5f00  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_43 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_43(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_43

// @f4 0x1425a5f10  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_44 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_44(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_44

// @f4 0x1425a5f20  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_45 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_45(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_45

// @f4 0x1425a5f30  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_46 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_46(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_46

// @f4 0x1425a5f40  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_47 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_47(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_47

// @f4 0x1425a5f50  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_48 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_48(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_48

// @f4 0x1425a5f60  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_49 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_49(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_49

// @f4 0x1425a5f70  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_50 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_50(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_50

// @f4 0x1425a5f80  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_51 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_51(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_51

// @f4 0x1425a5f90  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_52 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_52(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_52

// @f4 0x1425a5fa0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_54 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_54(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_54

// @f4 0x1425a5fb0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_55 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_55(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_55

// @f4 0x1425a5fc0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_56 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_56(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_56

// @f4 0x1425a5fd0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_57 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_57(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_57

// @f4 0x1425a5fe0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_60 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_60(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_60

// @f4 0x1425a5ff0  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_61 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_61(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_61

// @f4 0x1425a6000  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_62 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_62(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_62

// @f4 0x1425a6010  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_65 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_65(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_65

// @f4 0x1425a6020  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_11 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_11(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_11

// @f4 0x1425a6030  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_12 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_12(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_12

// @f4 0x1425a6040  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_13 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_13(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_13

// @f4 0x1425a6050  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_14 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_14(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_14

// @f4 0x1425a6060  VC/utility:270
namespace ns_std_make_pair_BSPlatform_BNetResult_char_15 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* std_make_pair_BSPlatform_BNetResult_char_15(CountedCell25a4* self,
                               const CountedCell25a4* _Val1,
                               void* _Val2)
{
    unsigned int incoming = _Val1->count;
    self->link = _Val2;
    self->count = incoming;
    return self;
}
}   // namespace ns_std_make_pair_BSPlatform_BNetResult_char_15

// @f4 0x1425a6070  bscore/bsthashmap.h:453
namespace ns_BSTHashMap_ctor_bnet {
extern char BSTScatterTableKernel_deadbeef_bnet;

void* BSTHashMap_ctor_bnet(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&BSTScatterTableKernel_deadbeef_bnet;
    *(uint64_t*)((uint8_t*)rcx + 0x3020) = 0;
    return rcx;
}
}   // namespace ns_BSTHashMap_ctor_bnet

// @f4 0x1425a6090  bscore/bsthashmap.h:453
namespace ns_BSTHashMap_ctor_char {
// src: the offsets, widths and order are the machine code of the function itself.
extern char BSTScatterTableKernel_deadbeef_BSPlatform_324;

#pragma pack(push, 1)
struct Target
{
    char         gap_000[12];
    uint64_t     field_00c;
    uint32_t     field_014;
    const void*  field_018;
    char         gap_020[12288];
    uint64_t     field_3020;
};
#pragma pack(pop)

Target* BSTHashMap_ctor_char(Target* self)
{
    self->field_00c = 0;
    self->field_014 = 0;
    self->field_018 = &BSTScatterTableKernel_deadbeef_BSPlatform_324;
    self->field_3020 = 0;

    return self;
}
}   // namespace ns_BSTHashMap_ctor_char

// @f4 0x1425a60b0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_bnet {
extern char BSTScatterTableKernel_deadbeef_bnet;

void* BSTHashMapBase_ctor_bnet(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&BSTScatterTableKernel_deadbeef_bnet;
    *(uint64_t*)((uint8_t*)rcx + 0x3020) = 0;
    return rcx;
}
}   // namespace ns_BSTHashMapBase_ctor_bnet

// @f4 0x1425a60d0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSPlatform_324 {
extern char BSTScatterTableKernel_deadbeef_BSPlatform_324;

#pragma pack(push, 4)
struct BSTHashMapBase_ctor_BSPlatform_324_Buffer {
    char unknown0[0xc];
    uint64_t first;
    uint32_t second;
    void* table;
    char unknown20[0x3000];
    uint64_t last;

    BSTHashMapBase_ctor_BSPlatform_324_Buffer* BSTHashMapBase_ctor_BSPlatform_324();
};
#pragma pack(pop)

// Resets the buffer header: clears the counters and points the table at the shared empty table.
BSTHashMapBase_ctor_BSPlatform_324_Buffer* BSTHashMapBase_ctor_BSPlatform_324_Buffer::BSTHashMapBase_ctor_BSPlatform_324()
{
    first = 0;
    second = 0;
    table = &BSTScatterTableKernel_deadbeef_BSPlatform_324;
    last = 0;
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_BSPlatform_324

// @f4 0x1425a60f0  bscore/BSTScatterTable.h:1591
extern char BSTScatterTableKernel_deadbeef_bnet;

void* BSTScatterTable_ctor_bnet(void* obj)
{
    *(uint64_t*)((uint8_t*)obj + 0x04) = 0;
    *(uint32_t*)((uint8_t*)obj + 0x0c) = 0;
    *(void**)((uint8_t*)obj + 0x10) = (void*)&BSTScatterTableKernel_deadbeef_bnet;
    *(uint64_t*)((uint8_t*)obj + 0x3018) = 0;
    return obj;
}

// @f4 0x1425a6110  bscore/BSTScatterTable.h:1591
namespace ns_BSTScatterTable_ctor_char {
// src: reasoned name
// Clears the bookkeeping words of a fresh 0x3020-byte data block and tags it with the shared descriptor, then
// hands the block back.

extern char BSTScatterTableKernel_deadbeef_BSPlatform_324;

struct LargeBlock
{
    uint32_t    unknown_00;
    uint32_t    unknown_04;
    uint32_t    unknown_08;
    uint32_t    unknown_0c;
    const void* descriptor;
    char        unknown_18[0x3000];
    uint64_t    unknown_3018;
};

LargeBlock* BSTScatterTable_ctor_char(LargeBlock* block)
{
    block->unknown_04 = 0;
    block->unknown_08 = 0;
    block->unknown_0c = 0;
    block->descriptor = &BSTScatterTableKernel_deadbeef_BSPlatform_324;
    block->unknown_3018 = 0;

    return block;
}
}   // namespace ns_BSTScatterTable_ctor_char

// @f4 0x1425a6130  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_bnet {

extern ScatterEntry BSTScatterTableKernel_deadbeef_bnet;

struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    uint8_t storage[0x3000];
    ScatterEntry* entries;

    FixedScatterTable* BSTScatterTableBase_ctor_bnet();
};

FixedScatterTable* FixedScatterTable::BSTScatterTableBase_ctor_bnet()
{
    capacity = 0;
    freeCount = 0;
    lastFree = 0;
    sentinel = &BSTScatterTableKernel_deadbeef_bnet;
    entries = 0;
    return this;
}
}   // namespace ns_BSTScatterTableBase_ctor_bnet

// @f4 0x1425a6150  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSPlatform_324 {
extern char BSTScatterTableKernel_deadbeef_BSPlatform_324;

struct LargeBlock
{
    uint32_t    unknown_00;
    uint32_t    unknown_04;
    uint32_t    unknown_08;
    uint32_t    unknown_0c;
    const void* descriptor;
    char        unknown_18[0x3000];
    uint64_t    unknown_3018;
};

LargeBlock* BSTScatterTableBase_ctor_BSPlatform_324(LargeBlock* block)
{
    block->unknown_04 = 0;
    block->unknown_08 = 0;
    block->unknown_0c = 0;
    block->descriptor = &BSTScatterTableKernel_deadbeef_BSPlatform_324;
    block->unknown_3018 = 0;

    return block;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSPlatform_324

// @f4 0x1425a6170  bscore/BSTScatterTable.h:1631
// Returns its argument unchanged.
void* BSTScatterTableDefaultHashPolicy_bnet_BNetError_ctor(void* object)
{
    return object;
}

// @f4 0x1425a6180  bscore/BSTScatterTable.h:1631
void* BSTScatterTableDefaultHashPolicy_BSPlatform_BNetResult_ctor(void* value)
{
    return value;
}

// @f4 0x1425a6190  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_bnet {
extern "C" void* BSTScatterTableDefaultKVStorage_ctor_bnet(void* dest, void* aKey, uint32_t* aValue)
{
    *reinterpret_cast<uint64_t*>(dest) = *reinterpret_cast<uint64_t*>(aKey);
    *reinterpret_cast<uint32_t*>((uint8_t*)dest + 8) = *aValue;

    return dest;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_bnet

// @f4 0x1425a61a0  bscore/BSTScatterTable.h:1611
// src: REASONED initializes two fields from separate caller-provided inputs.
uint8_t* CopyInputsToDwordAt0AndQwordAt8(uint8_t* fields, const uint32_t* first, const uint64_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    *reinterpret_cast<uint64_t*>(fields + 8) = second[0];
    return fields;
}

// @f4 0x1425a61b0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_bnet {
struct Arg2;
struct Object;
struct Arg3;

struct Arg2
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

struct Arg3
{
	unsigned int u0;
};

Object* BSTScatterTableEntry_ctor_bnet(Object* apThis, unsigned __int64 apNext, Arg2* aKey, Arg3* aValue)
{
	apThis->u0 = aKey->u0;
	unsigned int v0 = aValue->u0;
	apThis->u10 = apNext;
	apThis->u8 = v0;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_bnet

// @f4 0x1425a61d0  bscore/BSTScatterTable.h:70
// src: REASONED initializes one value field and the fields supplied through both input pointers.
uint8_t* InitializeThreeInputsAt0And10And8(uint8_t* fields, uintptr_t value, const uint32_t* first, const uintptr_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    const uintptr_t extra = second[0];
    *reinterpret_cast<uint64_t*>(fields + 16) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = extra;
    return fields;
}

// @f4 0x1425a61f0  bscore/BSTScatterTable.h:726
namespace ns_BSTScatterTableKernel_ctor_bnet {
extern char BSTScatterTableKernel_deadbeef_bnet;

struct Thing
{
    uint32_t pad0;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char* ptr;
};

Thing* BSTScatterTableKernel_ctor_bnet(Thing* self)
{
    self->a = self->b = 0;
    self->c = 0;
    self->ptr = &BSTScatterTableKernel_deadbeef_bnet;
    return self;
}
}   // namespace ns_BSTScatterTableKernel_ctor_bnet

// @f4 0x1425a6210  bscore/BSTScatterTable.h:726
namespace ns_BSTScatterTableKernel_ctor_char {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x4];
	unsigned __int64 u4;
	unsigned int uc;
	void** pVtable10;
};
#pragma pack(pop)
extern void* BSTScatterTableKernel_deadbeef_BSPlatform_324[];

Object* BSTScatterTableKernel_ctor_char(Object* apThis)
{
	apThis->u4 = 0;
	apThis->uc = 0;
	apThis->pVtable10 = BSTScatterTableKernel_deadbeef_BSPlatform_324;
	return apThis;
}
}   // namespace ns_BSTScatterTableKernel_ctor_char

// @f4 0x1425a6230
namespace ns_BSTStaticHashMap_ctor_bnet {
extern const char BSTScatterTableKernel_deadbeef_bnet[];

// Reasoned: constructor; empty buffer with the default name.
struct BSTStaticHashMap_ctor_bnet_Buffer
{
    BSTStaticHashMap_ctor_bnet_Buffer* BSTStaticHashMap_ctor_bnet();

    uint8_t  unk00[0xc];
    uint32_t    a;    // 0x0c
    uint32_t    b;    // 0x10
    uint32_t    c;    // 0x14
    const char* name; // 0x18
    uint8_t unk20[0x3000];
    void*       data; // 0x3020
};

BSTStaticHashMap_ctor_bnet_Buffer* BSTStaticHashMap_ctor_bnet_Buffer::BSTStaticHashMap_ctor_bnet()
{

    a = 0;
    name = BSTScatterTableKernel_deadbeef_bnet;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace ns_BSTStaticHashMap_ctor_bnet

// @f4 0x1425a6250
namespace ns_BSTStaticHashMap_ctor_char {
extern const char BSTScatterTableKernel_deadbeef_BSPlatform_324[];

// Reasoned: constructor; empty buffer with the default name.
struct BSTStaticHashMap_ctor_char_Buffer
{
    BSTStaticHashMap_ctor_char_Buffer* BSTStaticHashMap_ctor_char();

    uint8_t  unk00[0xc];
    uint32_t    a;    // 0x0c
    uint32_t    b;    // 0x10
    uint32_t    c;    // 0x14
    const char* name; // 0x18
    uint8_t unk20[0x3000];
    void*       data; // 0x3020
};

BSTStaticHashMap_ctor_char_Buffer* BSTStaticHashMap_ctor_char_Buffer::BSTStaticHashMap_ctor_char()
{
    a = 0;
    name = BSTScatterTableKernel_deadbeef_BSPlatform_324;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace ns_BSTStaticHashMap_ctor_char

// @f4 0x1425a6270
namespace ns_BSTStaticHashMapBase_ScatterTableType_ctor {
extern const char BSTScatterTableKernel_deadbeef_bnet[];

// Reasoned: constructor; empty buffer with the default name.
struct BSTStaticHashMapBase_ScatterTableType_ctor_Buffer
{
    BSTStaticHashMapBase_ScatterTableType_ctor_Buffer* BSTStaticHashMapBase_ScatterTableType_ctor();

    uint32_t unk00;
    uint32_t    a;    // 0x04
    uint32_t    b;    // 0x08
    uint32_t    c;    // 0x0c
    const char* name; // 0x10
    uint8_t unk18[0x3000];
    void*       data; // 0x3018
};

BSTStaticHashMapBase_ScatterTableType_ctor_Buffer* BSTStaticHashMapBase_ScatterTableType_ctor_Buffer::BSTStaticHashMapBase_ScatterTableType_ctor()
{
    a = 0;
    name = BSTScatterTableKernel_deadbeef_bnet;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace ns_BSTStaticHashMapBase_ScatterTableType_ctor

// @f4 0x1425a6290
namespace ns_BSTStaticHashMapBase_ScatterTableType_BSPlatform_BNetResult_char_ctor {
extern const char BSTScatterTableKernel_deadbeef_BSPlatform_324[];

// Reasoned: constructor; empty buffer with the default name.
struct BSTStaticHashMapBase_ScatterTableType_BSPlatform_BNetResult_char_ctor_Buffer
{
    BSTStaticHashMapBase_ScatterTableType_BSPlatform_BNetResult_char_ctor_Buffer* BSTStaticHashMapBase_ScatterTableType_BSPlatform_BNetResult_char_ctor();

    uint32_t unk00;
    uint32_t    a;    // 0x04
    uint32_t    b;    // 0x08
    uint32_t    c;    // 0x0c
    const char* name; // 0x10
    uint8_t unk18[0x3000];
    void*       data; // 0x3018
};

BSTStaticHashMapBase_ScatterTableType_BSPlatform_BNetResult_char_ctor_Buffer* BSTStaticHashMapBase_ScatterTableType_BSPlatform_BNetResult_char_ctor_Buffer::BSTStaticHashMapBase_ScatterTableType_BSPlatform_BNetResult_char_ctor()
{
    a = 0;
    name = BSTScatterTableKernel_deadbeef_BSPlatform_324;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace ns_BSTStaticHashMapBase_ScatterTableType_BSPlatform_BNetResult_char_ctor

// @f4 0x1425a62b0  bscore/bsthashmap.h:460
namespace ns_BSTHashMap_dtor_bnet {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_bnet(void*);

void BSTHashMap_dtor_bnet(Object* apArg1)
{
    BSTScatterTableBase_dtor_bnet(&apArg1->m8);
}
}   // namespace ns_BSTHashMap_dtor_bnet

// @f4 0x1425a62c0  bscore/bsthashmap.h:460
namespace ns_BSTHashMap_dtor_char {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BSPlatform_324(void*);

void BSTHashMap_dtor_char(Object* apArg1)
{
    BSTScatterTableBase_dtor_BSPlatform_324(&apArg1->m8);
}
}   // namespace ns_BSTHashMap_dtor_char

// @f4 0x1425a62d0  bscore/bsthashmap.h:163
namespace ns_BSTHashMapBase_dtor_bnet {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_bnet(void*);

void BSTHashMapBase_dtor_bnet(Object* apArg1)
{
    BSTScatterTableBase_dtor_bnet(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_bnet

// @f4 0x1425a62e0  bscore/bsthashmap.h:163
namespace ns_BSTHashMapBase_dtor_char {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BSPlatform_324(void*);

void BSTHashMapBase_dtor_char(Object* apArg1)
{
    BSTScatterTableBase_dtor_BSPlatform_324(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_char

// @f4 0x1425a62f0
namespace ns_BSTScatterTable_dtor_bnet {
void BSTScatterTableBase_dtor_bnet();

void BSTScatterTable_dtor_bnet(void)
{
    BSTScatterTableBase_dtor_bnet();
    return;
}
}   // namespace ns_BSTScatterTable_dtor_bnet

// @f4 0x1425a6300
namespace ns_BSTScatterTable_dtor_char {
void BSTScatterTableBase_dtor_BSPlatform_324();

void BSTScatterTable_dtor_char(void)
{
    BSTScatterTableBase_dtor_BSPlatform_324();
    return;
}
}   // namespace ns_BSTScatterTable_dtor_char

// @f4 0x1425a6310  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_bnet {
struct InlineScatterBucket {
    uintptr_t key;
    uintptr_t value;
    InlineScatterBucket* next;
};

struct InlineScatterTable512 {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    InlineScatterBucket* chainEnd;
    InlineScatterBucket localBuckets[512];
    InlineScatterBucket* buckets;
};

void BSTScatterTableKernel_NoOpFunctor_bnet(uintptr_t* key, uintptr_t* value);

// src: reasoned name from destroying occupied buckets and resetting the inline scatter table.
void ClearInlineScatterTable512(InlineScatterTable512* table)
{
    InlineScatterBucket* bucket = table->buckets;
    if (bucket) {
        uint32_t remaining = table->capacity;
        while (remaining != 0) {
            --remaining;
            if (bucket->next) {
                BSTScatterTableKernel_NoOpFunctor_bnet(&bucket->key, &bucket->value);
                bucket->next = nullptr;
            }
            ++bucket;
        }
        table->capacity = 0;
        table->freeCount = 0;
        table->buckets = nullptr;
    } else {
        table->capacity = 0;
        table->freeCount = 0;
    }
    table->nextFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_bnet

// @f4 0x1425a63a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPlatform_324 {
struct InlineScatterBucket {
    uintptr_t key;
    uintptr_t value;
    InlineScatterBucket* next;
};

struct InlineScatterTable512 {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    InlineScatterBucket* chainEnd;
    InlineScatterBucket localBuckets[512];
    InlineScatterBucket* buckets;
};

void BSTScatterTableKernel_NoOpFunctor_BSPlatform_324(uintptr_t* key, uintptr_t* value);

// src: reasoned name from destroying occupied buckets and resetting the inline scatter table.
void ClearInlineScatterTable512(InlineScatterTable512* table)
{
    InlineScatterBucket* bucket = table->buckets;
    if (bucket) {
        uint32_t remaining = table->capacity;
        while (remaining != 0) {
            --remaining;
            if (bucket->next) {
                BSTScatterTableKernel_NoOpFunctor_BSPlatform_324(&bucket->key, &bucket->value);
                bucket->next = nullptr;
            }
            ++bucket;
        }
        table->capacity = 0;
        table->freeCount = 0;
        table->buckets = nullptr;
    } else {
        table->capacity = 0;
        table->freeCount = 0;
    }
    table->nextFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPlatform_324

// @f4 0x1425a64f0
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_bnet(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1425a6540
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPlatform_BNetResult {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSPlatform_BNetResult(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPlatform_BNetResult

// @f4 0x1425a6630  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_bnet {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_bnet(void*);

void BSTHashMapBase_GetAt_bnet(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_bnet(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_bnet

// @f4 0x1425a6640  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSPlatform_324 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSPlatform_324(void*);

void BSTHashMapBase_GetAt_BSPlatform_324(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSPlatform_324(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSPlatform_324

// @f4 0x1425a6650  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2

// @f4 0x1425a66b0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2

// @f4 0x1425a6710  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_bnet {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; uint32_t value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x3000];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet(Table* table, const uint64_t& aKey, uint32_t& aValue)
{
    Entry* entry = table->find(aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_bnet

// @f4 0x1425a67b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPlatform_324 {
// One 0x18-byte slot of the table: the key, the value, and the chain link
// (a slot is in use only while the link is set).  src: reasoned name
// (the table's clear loop destroys the value of every slot with a set link)
struct ScatterEntry {
    uint32_t m_key;         // 0x00
    uint32_t m_pad04;       // 0x04
    void* m_pValue;         // 0x08
    ScatterEntry* m_pNext;  // 0x10
};

// The scatter table: the slot count and the slot block.  src: reasoned name
// (clear loop: count at 4, block pointer at 0x3018)
struct ScatterTable {
    uint32_t m_size;          // 0x0000
    uint32_t m_count;         // 0x0004
    uint8_t m_pad08[0x08];    // 0x0008
    ScatterEntry* m_pEnd;     // 0x0010
    uint8_t m_pad18[0x3000];  // 0x0018
    ScatterEntry* m_pSlots;   // 0x3018
};

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Reports whether the slot was found and copies its value out.
// src: reasoned name (the caller's results are read through the out pointer)
static inline bool StoreValue(ScatterEntry* entry, void** out)
{
    bool found = entry != NULL;
    if (found)
        *out = entry->m_pValue;
    return found;
}

// Looks the key up in the scatter table.  src: reasoned name
bool BSTScatterTableBase_GetAtImpl_BSPlatform_324(ScatterTable* self, uint32_t* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    ScatterEntry* found = NULL;
    ScatterEntry* slot = self->m_pSlots;
    if (slot != NULL) {
        size_t index = (size_t)(self->m_count - 1) & (size_t)hash;
        slot = &slot[index];
        if (slot != NULL && slot->m_pNext != NULL) {
            uint32_t wanted = *aKey;
            do {
                if (slot->m_key == wanted) {
                    found = slot;
                    break;
                }
                slot = slot->m_pNext;
            } while (slot != NULL && slot != self->m_pEnd);
        }
    }
    return StoreValue(found, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPlatform_324

// @f4 0x1425a6850  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_bnet {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_bnet(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_bnet(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bnet

// @f4 0x1425a68b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPlatform_324 {
// BSTScatterTableEntry: pNext at 0x10, 24 bytes total // src: PDB 1.10.155
struct ScatterEntry
{
    void* key;             // 0x00
    void* value;           // 0x08
    ScatterEntry* pNext;   // 0x10
};

// BSTScatterTableKernel: gap0@0 (1 byte), uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10 // src: PDB 1.10.155
struct ScatterKernel
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPlatform_324(ScatterEntry* apTable);
};

// BSTScatterTableKernel<...>::GetNewEntry  // src: PDB 1.10.155
ScatterEntry* ScatterKernel::BSTScatterTableKernel_GetNewEntry_BSPlatform_324(ScatterEntry* apTable)
{
    unsigned int freeCount = uiFree;
    ScatterEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPlatform_324

// @f4 0x1425a6910  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_bnet_BNetError_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_bnet_BNetError_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_bnet_BNetError_Hash

// @f4 0x1425a6930  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSPlatform_BNetResult_Hash {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSPlatform_BNetResult_Hash(void* self, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSPlatform_BNetResult_Hash

// @f4 0x1425a6a30  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bnet()
{
}

// @f4 0x1425a6a40  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPlatform_324 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPlatform_324()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPlatform_324

// @f4 0x1425a6a50  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_bnet(void* value)
{
    return value;
}

// @f4 0x1425a6a60  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BSPlatform_BNetResult_char_QKey {
void* BSTScatterTableDefaultKVStorage_BSPlatform_BNetResult_char_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSPlatform_BNetResult_char_QKey

// @f4 0x1425a6a70  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_bnet(void* object)
{
    return object;
}

// @f4 0x1425a6a80  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BSPlatform_BNetResult(void* value)
{
    return value;
}

// @f4 0x1425a6a90  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_bnet {
extern char BSTScatterTableKernel_deadbeef_bnet;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_bnet() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_bnet() const
{
    return &BSTScatterTableKernel_deadbeef_bnet;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_bnet

// @f4 0x1425a6aa0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSPlatform_324 {
extern char BSTScatterTableKernel_deadbeef_BSPlatform_324;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSPlatform_324() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSPlatform_324() const
{
    return &BSTScatterTableKernel_deadbeef_BSPlatform_324;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSPlatform_324

// @f4 0x1425a6ab0  bscore/BSTScatterTable.h:1616
// A block whose second pointer slot sits at offset 0x08.
struct OwnedBlockC {
    void* unk00;
    void* unk08;
};

// Returns the address of the block's pointer slot at 0x08.
void** BSTScatterTableDefaultKVStorage_QValue_bnet(OwnedBlockC* self)
{
    return &self->unk08;
}

// @f4 0x1425a6ac0  bscore/BSTScatterTable.h:1616
// src: reasoned name: accessor returning the address of the member at offset 0x08.

void** BSTScatterTableDefaultKVStorage_BSPlatform_BNetResult_char_QValue(Accessor* self) {
    return &self->m_value;
}

// @f4 0x1425a6ad0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_bnet {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

void** BSTScatterTableEntry_QValue_bnet(Accessor* self) {
    return &self->m_value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_bnet

// @f4 0x1425a6ae0  bscore/BSTScatterTable.h:78
// src: reasoned name: accessor returning the address of the member at offset 0x08.

void** BSTScatterTableEntry_QValue_BSPlatform_BNetResult(Accessor* self) {
    return &self->m_value;
}

// @f4 0x1425a6af0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_bnet {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_bnet(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x3018);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x200;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x3018) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2(self, *reinterpret_cast<void**>(base + 0x3018), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_bnet

// @f4 0x1425a6ba0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPlatform_324 {
struct Entry
{
    uint32_t key;                     // 0x00
    uint32_t pad04;
    void* value;                      // 0x08
    Entry* next;            // 0x10
};

struct Table
{
    uint32_t pad0000;
    uint32_t capacity;                // 0x0004
    uint32_t free;                    // 0x0008
    uint32_t grow;                    // 0x000C
    char pad0010[0x8];
    Entry storage[0x200];   // 0x0018
    Entry* entries;         // 0x3018
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Doubles the capacity (0x200 when empty) into the inline storage, clears it, and re-inserts the old entries.
void BSTScatterTableBase_Rehash_BSPlatform_324(Table* table)
{
    uint32_t oldCapacity = table->capacity;
    Entry* old = table->entries;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 0x200;
    Entry* entries = table->storage;
    table->capacity = capacity;
    table->free = capacity;
    table->entries = entries;
    table->grow = capacity;
    if (entries && capacity)
    {
        for (uint32_t i = capacity; i; --i)
        {
            entries->next = 0;
            ++entries;
        }
    }
    if (old)
    {
        uint32_t count = oldCapacity;
        while (count--)
        {
            if (old->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, old->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2(table, table->entries, hash, old);
            }
            ++old;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPlatform_324

// @f4 0x1425a6c50  bscore/bsthashmap.h:182
namespace ns_BSTHashMapBase_SetAt_bnet {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_bnet(void*);

void BSTHashMapBase_SetAt_bnet(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_bnet(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_bnet

// @f4 0x1425a6c60  bscore/bsthashmap.h:182
namespace ns_BSTHashMapBase_SetAt_char {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_BSPlatform_324(void*);

void BSTHashMapBase_SetAt_char(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_BSPlatform_324(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_char

// @f4 0x1425a6c70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bnet(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bnet(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2

// @f4 0x1425a6dc0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPlatform_324(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPlatform_324(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2

// @f4 0x1425a6f10  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2 {
// CRC-32 of a 64-bit value.
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t seed);

// Empty hint filled by the insert helper.
struct InsertHint {
};

// Scatter table keyed by pointer, with 512 inline entries before the entries pointer.
struct PointerScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
    TableEntry storage[512];
    TableEntry* entries;  // +0x3018

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers(TableEntry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, InsertHint& hint);
    void BSTScatterTableBase_Rehash_bnet();
    void BSTScatterTableBase_SetAtImpl_bnet(const uint64_t& key, const uint64_t& value);
};

// Inserts key/value, growing the table until the insert succeeds.
void PointerScatterTable::BSTScatterTableBase_SetAtImpl_bnet(const uint64_t& aKey, const uint64_t& aValue) {
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, aKey, 0);
    uint32_t hash = crc;
    InsertHint functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers(entries, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_bnet();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bnet_BNetError_BSBDKHelpers_2

// @f4 0x1425a6fa0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2 {
struct Table
{
    uint8_t pad0[0x3018];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(void*, int, int);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BSPlatform_324(void*);

bool BSTScatterTableBase_SetAtImpl_BSPlatform_324(Table* apThis, int* aKey, void* aValue)
{
    NoOpPreviousValueFunctor functor;
    int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    int value = hash;
    bool bRet = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers(apThis, apThis->pTable, value, aKey, aValue, &functor);
    while (!bRet)
    {
        BSTScatterTableBase_Rehash_BSPlatform_324(apThis);
        bRet = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers(apThis, apThis->pTable, value, aKey, aValue, &functor);
    }
    return bRet;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPlatform_BNetResult_BSBDKHelpers_2

// @f4 0x1425a8110
namespace ns_std_Adjust_heap_StringCountryPair {
struct HeapEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

int bnet_impl_StringUtil_Compare_char(uint64_t first, uint64_t second);

void std_Adjust_heap_StringCountryPair(HeapEntry* heap, int64_t hole, int64_t count, HeapEntry* value)
{
    int64_t child = 2 * (hole + 1);
    int64_t top = hole;
    while (child < count)
    {
        if (bnet_impl_StringUtil_Compare_char(heap[child].unk00, heap[child - 1].unk00) < 0)
            --child;
        heap[hole] = heap[child];
        hole = child;
        child = 2 * (hole + 1);
    }
    if (child == count)
    {
        heap[hole] = heap[count - 1];
        hole = count - 1;
    }
    int64_t parent = (hole - 1) / 2;
    while (top < hole)
    {
        if (bnet_impl_StringUtil_Compare_char(heap[parent].unk00, value->unk00) >= 0)
            break;
        heap[hole] = heap[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    heap[hole] = *value;
}
}   // namespace ns_std_Adjust_heap_StringCountryPair

// @f4 0x1425a8290
namespace ns_std_Insertion_sort1_StringCountryPair {
typedef struct { void* key; void* value; } SortEntry;
extern "C" int bnet_impl_StringUtil_Compare_char(void*, void*);
typedef struct {
    bool operator()(SortEntry const& a, SortEntry const& b) const {
        return bnet_impl_StringUtil_Compare_char(a.key, b.key) < 0;
    }
} SortPred;
// src: MSVC 2012 <algorithm> _Insertion_sort1
// src: reasoned from the target's insertion-sort body
template void std::_Insertion_sort1<SortEntry*, SortPred, SortEntry>(SortEntry*, SortEntry*, SortPred, SortEntry*);
}   // namespace ns_std_Insertion_sort1_StringCountryPair

// @f4 0x1425a83a0
namespace ns_std_Insertion_sort_bnet_StringCountryPair_lambda_57038108 {
struct Reference { void *value; };
void std_Insertion_sort1_StringCountryPair(void *a, void *b, void *c, bool flag);

void std_Insertion_sort_bnet_StringCountryPair_lambda_57038108(void *a, Reference unused, void *c)
{
    std_Insertion_sort1_StringCountryPair(a, unused.value, c, false);
}
}   // namespace ns_std_Insertion_sort_bnet_StringCountryPair_lambda_57038108

// @f4 0x1425a83d0
namespace ns_std_Lower_bound_StringCountryPair {
struct StringEntry {
    const char* key;
    const char* value;
};

int bnet_impl_StringUtil_Compare_char(const char* left, const char* right);

struct CompareField {
    int32_t offset;

    bool operator()(const StringEntry& entry, const char* name) const
    {
        const char* bytes = reinterpret_cast<const char*>(&entry);
        const char* field = *reinterpret_cast<const char* const*>(bytes + offset);
        return bnet_impl_StringUtil_Compare_char(field, name) < 0;
    }
};

const StringEntry* std_Lower_bound_StringCountryPair(const StringEntry* first, const StringEntry* last,
                                 const char* const& name, CompareField compare)
{
    ptrdiff_t count = last - first;
    while (count > 0) {
        const ptrdiff_t half = count / 2;
        const StringEntry* middle = first + half;
        if (compare(*middle, name)) {
            first = middle + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
}   // namespace ns_std_Lower_bound_StringCountryPair

// @f4 0x1425a8460
namespace ns_std_Make_heap_StringCountryPair {
// src: PDB 1.10.155 -- std::_Make_heap<Pair*, __int64, Pair, Lambda>
struct LocalPair
{
    uint64_t key;
    uint64_t value;
};

extern "C" int bnet_impl_StringUtil_Compare_char(uint64_t left, uint64_t right);

void std_Make_heap_StringCountryPair(LocalPair* first, LocalPair* last)
{
    typedef LocalPair T;
    typedef intptr_t Diff;
    Diff bottom = last - first;
    for (Diff hole = bottom / 2; 0 < hole; )
    {
        --hole;
        T* position = first + hole;
        T val = *position;
        Diff top = hole;
        Diff idx = 2 * hole + 2;
        Diff h = hole;
        for (; idx < bottom; idx = 2 * idx + 2)
        {
            if (bnet_impl_StringUtil_Compare_char(first[idx].key, first[idx - 1].key) < 0)
                --idx;
            first[h] = first[idx];
            h = idx;
        }
        if (idx == bottom)
        {
            first[h] = first[bottom - 1];
            h = bottom - 1;
        }
        Diff anc = (h - 1) / 2;
        for (; top < h && bnet_impl_StringUtil_Compare_char(first[anc].key, val.key) < 0; anc = (h - 1) / 2)
        {
            first[h] = first[anc];
            h = anc;
        }
        first[h] = val;
    }
}
}   // namespace ns_std_Make_heap_StringCountryPair

// @f4 0x1425a8600
namespace ns_std_Med3_bnet_StringCountryPair_lambda_57038108 {
int32_t bnet_impl_StringUtil_Compare_char(const void* a_lhs, const void* a_rhs);  // compare keys

struct SortPair
{
	const void* key;    // 00
	void*       value;  // 08
};

inline bool KeyLess(const SortPair& a_lhs, const SortPair& a_rhs)
{
	return bnet_impl_StringUtil_Compare_char(a_lhs.key, a_rhs.key) < 0;
}

void std_Med3_bnet_StringCountryPair_lambda_57038108(SortPair* a_first, SortPair* a_mid, SortPair* a_last)
{
	if (KeyLess(*a_mid, *a_first))
		std::swap(*a_mid, *a_first);
	if (KeyLess(*a_last, *a_mid)) {
		std::swap(*a_last, *a_mid);
		if (KeyLess(*a_mid, *a_first))
			std::swap(*a_mid, *a_first);
	}
}
}   // namespace ns_std_Med3_bnet_StringCountryPair_lambda_57038108

// @f4 0x1425a86b0
namespace ns_std_Median_bnet_StringCountryPair_lambda_57038108 {
// One element of the country pair table sorted by the caller: a 16-byte record.
struct StringCountryPair
{
    char m_Bytes[16];
};

// Sorting predicate the caller passes by value; its one byte of state is
// carried through every nested comparison.
struct CountryPairLess
{
    unsigned char m_Value;
};

void std_Med3_bnet_StringCountryPair_lambda_57038108(StringCountryPair* first, StringCountryPair* mid, StringCountryPair* last, CountryPairLess pred);

// Median-of-three / median-of-nine pivot selection for small-table quicksort.
// src: PDB 1.10.155
void std_Median_bnet_StringCountryPair_lambda_57038108(StringCountryPair* first, StringCountryPair* mid, StringCountryPair* last, CountryPairLess pred)
{
    if (40 < last - first)
    {
        // median of nine: sample three elements at each eighth of the range
        size_t step = (last - first + 1) / 8;
        std_Med3_bnet_StringCountryPair_lambda_57038108(first, first + step, first + 2 * step, pred);
        std_Med3_bnet_StringCountryPair_lambda_57038108(mid - step, mid, mid + step, pred);
        std_Med3_bnet_StringCountryPair_lambda_57038108(last - 2 * step, last - step, last, pred);
        std_Med3_bnet_StringCountryPair_lambda_57038108(first + step, mid, last - step, pred);
    }
    else
    {
        std_Med3_bnet_StringCountryPair_lambda_57038108(first, mid, last, pred);
    }
}
}   // namespace ns_std_Median_bnet_StringCountryPair_lambda_57038108

// @f4 0x1425a8800
namespace ns_std_Pop_heap_bnet_StringCountryPair_lambda_57038108 {
uint64_t std_Adjust_heap_StringCountryPair(uint64_t, uint32_t, uint64_t, uint64_t, uint8_t);

uint64_t std_Pop_heap_bnet_StringCountryPair_lambda_57038108(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 - 0x10);
    localState1.value1 = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 - 0x8);
    localState1.value2 = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2 - 0x10) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2 - 0x8) = value7;
    const uint64_t callResult1 = std_Adjust_heap_StringCountryPair(arg1, 0, static_cast<uint64_t>((static_cast<int64_t>(((arg2 - arg1) - 16)) >> 4)), reinterpret_cast<uintptr_t>(&localState1), static_cast<uint8_t>(arg3));
    return callResult1;
}
}   // namespace ns_std_Pop_heap_bnet_StringCountryPair_lambda_57038108

// @f4 0x1425a8850
namespace ns_std_Pop_heap_StringCountryPair {
// A 16-byte element.
struct Element
{
    void* unk00;
    void* unk08;
};


void std_Adjust_heap_StringCountryPair(Element* first, int start, int64_t count, void* d, Less pred);

// Copies the first element out, then processes the range.
void std_Pop_heap_StringCountryPair(Element* first, Element* last, Element* out, void* d, Less pred)
{
    *out = *first;
    std_Adjust_heap_StringCountryPair(first, 0, last - first, d, pred);
}
}   // namespace ns_std_Pop_heap_StringCountryPair

// @f4 0x1425a8890
namespace ns_std_Pop_heap_0_StringCountryPair {
// A heap element holds a country string plus its associated data. // src: PDB 1.10.155
struct CountryStringPair {
    __int64 value0;
    __int64 value1;
};

// Stateless comparison functor captured by the caller. // src: PDB 1.10.155
struct CountryPairComparator {
    char state;
};

extern "C" void std_Adjust_heap_StringCountryPair(CountryStringPair* first, __int64 holeIndex, __int64 bottom,
                              CountryStringPair* value, CountryPairComparator comp);

// std::_Pop_heap_0 over country/string pairs: move the last element to the root and sift it down.
// src: PDB 1.10.155
void std_Pop_heap_0_StringCountryPair(CountryStringPair* first, CountryStringPair* last, CountryPairComparator comp,
                   CountryStringPair* result)
{
    CountryStringPair value;
    value = last[-1];
    last[-1] = *first;
    std_Adjust_heap_StringCountryPair(first, 0, ((char*)last - (char*)first - 16) >> 4, &value, comp);
}
}   // namespace ns_std_Pop_heap_0_StringCountryPair

// @f4 0x1425a88f0
namespace ns_std_Push_heap_StringCountryPair {
// Compares a heap entry with the inserted element.  src: reasoned name
extern "C" int bnet_impl_StringUtil_Compare_char(void* aEntry, void* aValue);

// A 16-byte priority-queue entry.
// src: reasoned name
struct HeapEntry
{
    void* m_pField0;  // +0x00
    void* m_pField8;  // +0x08
};

// Sifts the element up the binary heap from the given position.
// src: reasoned name
void std_Push_heap_StringCountryPair(HeapEntry* aHeap, long long aIndex, long long aFirst, const HeapEntry* aItem)
{
    long long parent = (aIndex - 1) / 2;
    while (aFirst < aIndex)
    {
        if (bnet_impl_StringUtil_Compare_char(aHeap[parent].m_pField0, aItem->m_pField0) >= 0)
            break;
        aHeap[aIndex] = aHeap[parent];
        aIndex = parent;
        parent = (parent - 1) / 2;
    }
    aHeap[aIndex] = *aItem;
}
}   // namespace ns_std_Push_heap_StringCountryPair

// @f4 0x1425a89c0
namespace ns_std_Sort_bnet_StringCountryPair_int64_lambda_57038108 {
struct SortEntry {
    uint64_t uiKey;
    uint64_t uiValue;
};

struct SortPredicate {
};

struct SortRange {
    SortEntry* first;
    SortEntry* second;
};

SortRange std_Unguarded_partition_bnet_StringCountryPair_lambda_57038108(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred);                               // std::_Unguarded_partition
void std_Insertion_sort1_StringCountryPair(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred, SortEntry*);                        // std::_Insertion_sort1
void std_Make_heap_StringCountryPair(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred, int64_t*, SortEntry*);              // std::_Make_heap
void std_Sort_heap_bnet_StringCountryPair_lambda_57038108(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred);                                    // std::sort_heap

inline void MakeHeap(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred) {
    if (1 < apLast - apFirst)
        std_Make_heap_StringCountryPair(apFirst, apLast, aPred, 0, 0);
}

// std::_Sort<SortEntry*, __int64, SortPredicate>: introsort (quicksort, heap sort after too many divisions, insertion sort for small ranges).
void std_Sort_bnet_StringCountryPair_int64_lambda_57038108(SortEntry* apFirst, SortEntry* apLast, int64_t aiIdeal, SortPredicate aPred) {
    int64_t iCount;
    for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
        SortRange kMid = std_Unguarded_partition_bnet_StringCountryPair_lambda_57038108(apFirst, apLast, aPred);
        aiIdeal /= 2, aiIdeal += aiIdeal / 2;
        if (kMid.first - apFirst < apLast - kMid.second) {
            std_Sort_bnet_StringCountryPair_int64_lambda_57038108(apFirst, kMid.first, aiIdeal, aPred);
            apFirst = kMid.second;
        } else {
            std_Sort_bnet_StringCountryPair_int64_lambda_57038108(kMid.second, apLast, aiIdeal, aPred);
            apLast = kMid.first;
        }
    }
    if (32 < iCount) {
        MakeHeap(apFirst, apLast, aPred);
        std_Sort_heap_bnet_StringCountryPair_lambda_57038108(apFirst, apLast, aPred);
    } else if (1 < iCount) {
        std_Insertion_sort1_StringCountryPair(apFirst, apLast, aPred, 0);
    }
}
}   // namespace ns_std_Sort_bnet_StringCountryPair_int64_lambda_57038108

// @f4 0x1425a8b10
namespace ns_std_Sort_heap_bnet_StringCountryPair_lambda_57038108 {
// std_Sort_heap_bnet_StringCountryPair_lambda_57038108: 156 bytes.
// src: bnet::FixedVector assign-with-move helper (reasoned from disasm + sibling bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_ctor).
typedef struct { unsigned __int64 a, b; } Elem;
typedef struct { unsigned char f; } FB;
extern "C" void std_Adjust_heap_StringCountryPair(Elem*, void*, __int64, Elem*, unsigned char);

void std_Sort_heap_bnet_StringCountryPair_lambda_57038108(Elem* dst, Elem* src, FB flag)
{
    __int64 n = (char*)src - (char*)dst;
    if ((n & 0xfffffffffffffff0LL) > 0x10)
    {
        Elem* tail = src - 1;
        auto call = [&](Elem* t) { std_Adjust_heap_StringCountryPair(dst, 0, (n - 0x10) >> 4, t, flag.f); };
        for (;;)
        {
            Elem tmp = *tail;
            *tail = *dst;
            call(&tmp);
            --tail;
            n = (char*)tail - (char*)dst + sizeof(Elem);
            if ((n & 0xfffffffffffffff0LL) <= 0x10) break;
        }
    }
}
}   // namespace ns_std_Sort_heap_bnet_StringCountryPair_lambda_57038108

// @f4 0x1425a8ec0
namespace ns_std_forward_bnet_StringCountryPair {
void* std_forward_bnet_StringCountryPair(void* value)
{
    return value;
}
}   // namespace ns_std_forward_bnet_StringCountryPair

// @f4 0x1425a8ed0
void* std_forward_lambda_57038108(void* value)
{
    return value;
}

// @f4 0x1425a8ee0
// Returns its argument unchanged.
void* std_forward_AlgorithmUtil(void* object)
{
    return object;
}

// @f4 0x1425a8ef0
namespace ns_std_iter_swap_bnet_StringCountryPair_bnet_A0x46af65c9_StringCountryPair {
struct Pair {
    void* first;
    void* second;
};

// Swaps the contents of the two pairs.
void std_iter_swap_bnet_StringCountryPair_bnet_A0x46af65c9_StringCountryPair(Pair* left, Pair* right)
{
    Pair saved = *left;
    *left = *right;
    *right = saved;
}
}   // namespace ns_std_iter_swap_bnet_StringCountryPair_bnet_A0x46af65c9_StringCountryPair

// @f4 0x1425a8f10
namespace ns_std_lower_bound_StringCountryPair {
void std_Lower_bound_StringCountryPair(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void std_lower_bound_StringCountryPair(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	std_Lower_bound_StringCountryPair(auiArg0, auiArg1, auiArg2, auiArg3, 0);
}
}   // namespace ns_std_lower_bound_StringCountryPair

// @f4 0x1425a8f30
namespace ns_std_make_heap_bnet_StringCountryPair_lambda_57038108 {
uint64_t std_Make_heap_StringCountryPair(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t std_make_heap_bnet_StringCountryPair_lambda_57038108(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (static_cast<int64_t>(((arg2 - arg1) & 0xfffffffffffffff0ULL)) <= static_cast<int64_t>(16)) {
        return ((arg2 - arg1) & 0xfffffffffffffff0ULL);
    }
    const uint64_t callResult1 = std_Make_heap_StringCountryPair(arg1, arg2, arg3, 0, 0);
    return callResult1;
}
}   // namespace ns_std_make_heap_bnet_StringCountryPair_lambda_57038108

// @f4 0x1425a8f90
namespace ns_std_sort_bnet_StringCountryPair_lambda_57038108 {
struct std_sort_bnet_StringCountryPair_lambda_57038108_Element
{
    uint64_t a;
    uint64_t b;
};

struct std_sort_bnet_StringCountryPair_lambda_57038108_Less
{
    uint8_t unused;
};

void std_Sort_bnet_StringCountryPair_int64_lambda_57038108(std_sort_bnet_StringCountryPair_lambda_57038108_Element* first, std_sort_bnet_StringCountryPair_lambda_57038108_Element* last, ptrdiff_t count, std_sort_bnet_StringCountryPair_lambda_57038108_Less pred);

// Reasoned: std::sort-style entry: sorts the range with the element count.
void std_sort_bnet_StringCountryPair_lambda_57038108(std_sort_bnet_StringCountryPair_lambda_57038108_Element* first, std_sort_bnet_StringCountryPair_lambda_57038108_Element* last, std_sort_bnet_StringCountryPair_lambda_57038108_Less pred)
{
    std_Sort_bnet_StringCountryPair_int64_lambda_57038108(first, last, last - first, pred);
}
}   // namespace ns_std_sort_bnet_StringCountryPair_lambda_57038108

// @f4 0x1425a8fb0
// std_sort_heap_bnet_StringCountryPair_lambda_57038108: a sort entry point: passes the range and the (empty) comparison object on to std_Sort_heap_bnet_StringCountryPair_lambda_57038108. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void std_Sort_heap_bnet_StringCountryPair_lambda_57038108(void* a_first, void* a_last, Less a_pred);

void std_sort_heap_bnet_StringCountryPair_lambda_57038108(void* a_first, void* a_last, Less a_pred)
{
    std_Sort_heap_bnet_StringCountryPair_lambda_57038108(a_first, a_last, a_pred);
}

// @f4 0x1425a91a0
// A global singleton instance.
extern char std_Sort_bnet_StringCountryPair_int64_lambda_57038108_caller[];

// Returns the global instance at std_Sort_bnet_StringCountryPair_int64_lambda_57038108_caller.
void* GetCountryPairSingleton()
{
    return std_Sort_bnet_StringCountryPair_int64_lambda_57038108_caller;
}

// @f4 0x1425a91b0
namespace ns_GetStringCompareSingleton {
// A global singleton instance.
extern char bnet_impl_StringUtil_Compare_caller[];

// Returns the global instance at bnet_impl_StringUtil_Compare_caller.
void* GetStringCompareSingleton()
{
    return bnet_impl_StringUtil_Compare_caller;
}
}   // namespace ns_GetStringCompareSingleton

// @f4 0x1425a91c0
namespace ns_std_Sort_bnet_StringCountryPair_int64_lambda_57038108_caller_2 {
struct Item { unsigned __int64 a; unsigned __int64 b; };
struct ItemRange { __int64 count; Item items[1];
};
extern void std_Sort_bnet_StringCountryPair_int64_lambda_57038108(Item* begin, Item* end, __int64 n, unsigned char flags);
void std_Sort_bnet_StringCountryPair_int64_lambda_57038108_caller_2(void* ctx, ItemRange* range)
{
    (void)ctx;
    Item* end = range->items + range->count;
    Item* begin = range->items;
    std_Sort_bnet_StringCountryPair_int64_lambda_57038108(begin, end, end - begin, 0);
}
}   // namespace ns_std_Sort_bnet_StringCountryPair_int64_lambda_57038108_caller_2

// @f4 0x1425a91f0
namespace ns_std_forward_bnet_StringCountryPair_caller {
struct CountryEntry {
    const char* code;
    int id;

    CountryEntry() {}
    CountryEntry(const char* c, int i) : code(c), id(i) {}
    CountryEntry* bnet_StringCountryPair_ctor(const char* c, int i);
};

CountryEntry* std_forward_bnet_StringCountryPair(CountryEntry* val);
CountryEntry* bnet_impl_Memory_PlacementNew_StringCountryPair(CountryEntry* dst, const CountryEntry* src);

template <typename T, size_t N>
struct FixedArray {
    size_t count;
    unsigned char storage[N * sizeof(T)];

    FixedArray() : count(0) {}
    ~FixedArray() { count = 0; }

    T* At(size_t idx) {
        return reinterpret_cast<T*>(storage) + idx;
    }

    void PushBack(T&& val) {
        size_t next = count + 1;
        if (next <= N) {
            new (At(next - 1)) T(std::move(val));
            ++count;
        }
    }

    T* bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0(size_t idx);
    void bnet_impl_FixedVector_push_back_StringCountryPair(const T* entry);
};

struct CountrySorter {
    void std_Sort_bnet_StringCountryPair_int64_lambda_57038108_caller_2(FixedArray<CountryEntry, 237>& arr);
};

struct CountryBuilder {
    FixedArray<CountryEntry, 237> std_forward_bnet_StringCountryPair_caller() const;
};

FixedArray<CountryEntry, 237> CountryBuilder::std_forward_bnet_StringCountryPair_caller() const {
    FixedArray<CountryEntry, 237> result;
    result.PushBack(CountryEntry("AF", 0));
    result.PushBack(CountryEntry("AX", 1));
    result.PushBack(CountryEntry("AL", 2));
    result.PushBack(CountryEntry("DZ", 3));
    result.PushBack(CountryEntry("AS", 4));
    result.PushBack(CountryEntry("AD", 5));
    result.PushBack(CountryEntry("AO", 6));
    result.PushBack(CountryEntry("AI", 7));
    result.PushBack(CountryEntry("AG", 8));
    result.PushBack(CountryEntry("AR", 9));
    result.PushBack(CountryEntry("AM", 10));
    result.PushBack(CountryEntry("AW", 11));
    result.PushBack(CountryEntry("AU", 12));
    result.PushBack(CountryEntry("AT", 13));
    result.PushBack(CountryEntry("AZ", 14));
    result.PushBack(CountryEntry("BS", 15));
    result.PushBack(CountryEntry("BH", 16));
    result.PushBack(CountryEntry("BD", 17));
    result.PushBack(CountryEntry("BB", 18));
    result.PushBack(CountryEntry("BY", 19));
    result.PushBack(CountryEntry("BE", 20));
    result.PushBack(CountryEntry("BZ", 21));
    result.PushBack(CountryEntry("BJ", 22));
    result.PushBack(CountryEntry("BM", 23));
    result.PushBack(CountryEntry("BT", 24));
    result.PushBack(CountryEntry("BO", 25));
    result.PushBack(CountryEntry("BQ", 26));
    result.PushBack(CountryEntry("BA", 27));
    result.PushBack(CountryEntry("BW", 28));
    result.PushBack(CountryEntry("BR", 29));
    result.PushBack(CountryEntry("IO", 30));
    result.PushBack(CountryEntry("VG", 31));
    result.PushBack(CountryEntry("BN", 32));
    result.PushBack(CountryEntry("BG", 33));
    result.PushBack(CountryEntry("BF", 34));
    result.PushBack(CountryEntry("BI", 35));
    result.PushBack(CountryEntry("KH", 36));
    result.PushBack(CountryEntry("CM", 37));
    result.PushBack(CountryEntry("CA", 38));
    result.PushBack(CountryEntry("CV", 39));
    result.PushBack(CountryEntry("KY", 40));
    result.PushBack(CountryEntry("CF", 41));
    result.PushBack(CountryEntry("TD", 42));
    result.PushBack(CountryEntry("CL", 43));
    result.PushBack(CountryEntry("CN", 44));
    result.PushBack(CountryEntry("CX", 45));
    result.PushBack(CountryEntry("CC", 46));
    result.PushBack(CountryEntry("CO", 47));
    result.PushBack(CountryEntry("KM", 48));
    result.PushBack(CountryEntry("CK", 49));
    result.PushBack(CountryEntry("CR", 50));
    result.PushBack(CountryEntry("CI", 51));
    result.PushBack(CountryEntry("HR", 52));
    result.PushBack(CountryEntry("CW", 53));
    result.PushBack(CountryEntry("CY", 54));
    result.PushBack(CountryEntry("CZ", 55));
    result.PushBack(CountryEntry("CD", 56));
    result.PushBack(CountryEntry("DK", 57));
    result.PushBack(CountryEntry("DJ", 58));
    result.PushBack(CountryEntry("DM", 59));
    result.PushBack(CountryEntry("DO", 60));
    result.PushBack(CountryEntry("TL", 61));
    result.PushBack(CountryEntry("EC", 62));
    result.PushBack(CountryEntry("EG", 63));
    result.PushBack(CountryEntry("SV", 64));
    result.PushBack(CountryEntry("GQ", 65));
    result.PushBack(CountryEntry("ER", 66));
    result.PushBack(CountryEntry("EE", 67));
    result.PushBack(CountryEntry("ET", 68));
    result.PushBack(CountryEntry("FK", 69));
    result.PushBack(CountryEntry("FO", 70));
    result.PushBack(CountryEntry("FJ", 71));
    result.PushBack(CountryEntry("FI", 72));
    result.PushBack(CountryEntry("FR", 73));
    result.PushBack(CountryEntry("PF", 74));
    result.PushBack(CountryEntry("TF", 75));
    result.PushBack(CountryEntry("GA", 76));
    result.PushBack(CountryEntry("GE", 77));
    result.PushBack(CountryEntry("DE", 78));
    result.PushBack(CountryEntry("GH", 79));
    {
        CountryEntry entry("GI", 80);
        size_t next = result.count + 1;
        if (next <= 237) {
            bnet_impl_Memory_PlacementNew_StringCountryPair(result.bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0(next - 1), std_forward_bnet_StringCountryPair(&entry));
            ++result.count;
        }
    }
    {
        CountryEntry tmp;
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GR", 81));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GL", 82));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GD", 83));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GP", 84));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GU", 85));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GT", 86));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GG", 87));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GN", 88));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GW", 89));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GY", 90));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("HT", 91));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("HM", 92));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("HN", 93));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("HK", 94));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("HU", 95));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("IS", 96));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("IN", 97));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("ID", 98));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("IQ", 99));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("IE", 100));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("IM", 101));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("IL", 102));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("IT", 103));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("JM", 104));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("JP", 105));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("JE", 106));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("JO", 107));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("KZ", 108));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("KE", 109));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("KI", 110));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("KW", 111));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("KG", 112));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LA", 113));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LV", 114));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LB", 115));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LS", 116));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LR", 117));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LY", 118));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LI", 119));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LT", 120));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LU", 121));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MO", 122));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MK", 123));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MG", 124));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MW", 125));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MY", 126));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MV", 127));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("ML", 128));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MT", 129));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MH", 130));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MQ", 131));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MR", 132));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MU", 133));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("YT", 134));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MX", 135));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("FM", 136));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MD", 137));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MC", 138));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MN", 139));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("ME", 140));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MS", 141));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MA", 142));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MZ", 143));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MM", 144));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NA", 145));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NR", 146));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NP", 147));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NL", 148));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NC", 149));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NZ", 150));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NI", 151));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NE", 152));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NG", 153));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NU", 154));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NF", 155));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MP", 156));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("NO", 157));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("OM", 158));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PK", 159));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PW", 160));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PS", 161));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PA", 162));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PG", 163));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PY", 164));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PE", 165));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PH", 166));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PN", 167));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PL", 168));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PT", 169));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PR", 170));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("QA", 171));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("CG", 172));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GM", 173));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("RO", 174));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("RU", 175));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("RW", 176));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("BL", 177));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SH", 178));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("KN", 179));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LC", 180));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("PM", 181));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("VC", 182));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("MF", 183));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("WS", 184));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SM", 185));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("ST", 186));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SA", 187));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SN", 188));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("RS", 189));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SC", 190));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SL", 191));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SG", 192));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SX", 193));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SK", 194));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SI", 195));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SB", 196));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SO", 197));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("ZA", 198));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GS", 199));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("KR", 200));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("ES", 201));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("LK", 202));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SR", 203));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SJ", 204));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SZ", 205));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("SE", 206));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("CH", 207));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TW", 208));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TJ", 209));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TZ", 210));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TH", 211));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TG", 212));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TK", 213));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TO", 214));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TT", 215));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TN", 216));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TR", 217));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TM", 218));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TC", 219));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("TV", 220));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("VI", 221));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("UG", 222));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("UA", 223));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("AE", 224));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("GB", 225));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("US", 226));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("UY", 227));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("UZ", 228));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("VU", 229));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("VA", 230));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("VE", 231));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("VN", 232));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("WF", 233));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("YE", 234));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("ZM", 235));
        result.bnet_impl_FixedVector_push_back_StringCountryPair(tmp.bnet_StringCountryPair_ctor("ZW", 236));
    }
    CountrySorter sorter;
    sorter.std_Sort_bnet_StringCountryPair_int64_lambda_57038108_caller_2(result);
    return result;
}
}   // namespace ns_std_forward_bnet_StringCountryPair_caller

// @f4 0x1425ab7c0
namespace ns_bnet_impl_StringUtil_Compare_caller_2 {
int bnet_impl_StringUtil_Compare_char(const void* first, const void* second);

// Comparison functor: answers whether the first held value orders before the second (bnet_impl_StringUtil_Compare_char is negative).
bool bnet_impl_StringUtil_Compare_caller_2(const void* functor, void* const* first, void* const* second)
{
    return bnet_impl_StringUtil_Compare_char(*first, *second) < 0;
}
}   // namespace ns_bnet_impl_StringUtil_Compare_caller_2

// @f4 0x142b418e0  bscore/bscoremath.h:46
extern float DEG_1_BSBDKHelpers;
extern float DEG_10_BSBDKHelpers;

// Derives one global setting from another at startup.
void init_DEG_10_BSBDKHelpers()
{
    DEG_10_BSBDKHelpers = DEG_1_BSBDKHelpers * 10.0f;
}

// @f4 0x142b41900  bscore/bscoremath.h:53
namespace ns_init_DEG_120_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float DEG_120_BSBDKHelpers;

// Derives one global setting from another at startup.
void init_DEG_120_BSBDKHelpers()
{
    DEG_120_BSBDKHelpers = DEG_1_BSBDKHelpers * 120.0f;
}
}   // namespace ns_init_DEG_120_BSBDKHelpers

// @f4 0x142b41920  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float DEG_135_BSBDKHelpers;

// Derives one global setting from another at startup.
void init_DEG_135_BSBDKHelpers()
{
    DEG_135_BSBDKHelpers = DEG_1_BSBDKHelpers * 135.0f;
}
}   // namespace ns_init_DEG_135_BSBDKHelpers

// @f4 0x142b41940  bscore/bscoremath.h:55
namespace ns_init_DEG_150_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float DEG_150_BSBDKHelpers;

// Derives one global setting from another at startup.
void init_DEG_150_BSBDKHelpers()
{
    DEG_150_BSBDKHelpers = DEG_1_BSBDKHelpers * 150.0f;
}
}   // namespace ns_init_DEG_150_BSBDKHelpers

// @f4 0x142b41960  bscore/bscoremath.h:47
extern float DEG_1_BSBDKHelpers;
extern float DEG_15_BSBDKHelpers;

// Derives one global setting from another at startup.
void init_DEG_15_BSBDKHelpers()
{
    DEG_15_BSBDKHelpers = DEG_1_BSBDKHelpers * 15.0f;
}

// @f4 0x142b41980  bscore/bscoremath.h:56
namespace ns_init_DEG_180_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float DEG_180_BSBDKHelpers;

// Derives one global setting from another at startup.
void init_DEG_180_BSBDKHelpers()
{
    DEG_180_BSBDKHelpers = DEG_1_BSBDKHelpers * 180.0f;
}
}   // namespace ns_init_DEG_180_BSBDKHelpers

// @f4 0x142b419a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSBDKHelpers {
extern float DEG_TO_RAD_BSBDKHelpers;
extern float DEG_1_BSBDKHelpers;

void init_DEG_1_BSBDKHelpers()
{
    DEG_1_BSBDKHelpers = DEG_TO_RAD_BSBDKHelpers;
}
}   // namespace ns_init_DEG_1_BSBDKHelpers

// @f4 0x142b419c0  bscore/bscoremath.h:57
namespace ns_init_DEG_270_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float real_43870000;
extern float DEG_270_BSBDKHelpers;

void init_DEG_270_BSBDKHelpers()
{
    float v = real_43870000;
    DEG_270_BSBDKHelpers = DEG_1_BSBDKHelpers * v;
}
}   // namespace ns_init_DEG_270_BSBDKHelpers

// @f4 0x142b419e0  bscore/bscoremath.h:48
extern float DEG_1_BSBDKHelpers;
extern float real_41f00000;
extern float DEG_30_BSBDKHelpers;

void init_DEG_30_BSBDKHelpers()
{
	DEG_30_BSBDKHelpers = real_41f00000 * DEG_1_BSBDKHelpers;
}

// @f4 0x142b41a00  bscore/bscoremath.h:58
namespace ns_init_DEG_360_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float real_43b40000;
extern float DEG_360_BSBDKHelpers;

void init_DEG_360_BSBDKHelpers()
{
	DEG_360_BSBDKHelpers = real_43b40000 * DEG_1_BSBDKHelpers;
}
}   // namespace ns_init_DEG_360_BSBDKHelpers

// @f4 0x142b41a20  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float real_42340000;
extern float DEG_45_BSBDKHelpers;

void init_DEG_45_BSBDKHelpers()
{
	DEG_45_BSBDKHelpers = real_42340000 * DEG_1_BSBDKHelpers;
}
}   // namespace ns_init_DEG_45_BSBDKHelpers

// @f4 0x142b41a40  bscore/bscoremath.h:45
namespace ns_init_DEG_5_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float real_40a00000;
extern float DEG_5_BSBDKHelpers;

void init_DEG_5_BSBDKHelpers()
{
	DEG_5_BSBDKHelpers = real_40a00000 * DEG_1_BSBDKHelpers;
}
}   // namespace ns_init_DEG_5_BSBDKHelpers

// @f4 0x142b41a60  bscore/bscoremath.h:50
extern float DEG_1_BSBDKHelpers;
extern float real_42700000;
extern float DEG_60_BSBDKHelpers;

void init_DEG_60_BSBDKHelpers()
{
	DEG_60_BSBDKHelpers = real_42700000 * DEG_1_BSBDKHelpers;
}

// @f4 0x142b41a80  bscore/bscoremath.h:51
namespace ns_init_DEG_75_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float real_42960000;
extern float DEG_75_BSBDKHelpers;

void init_DEG_75_BSBDKHelpers()
{
	DEG_75_BSBDKHelpers = real_42960000 * DEG_1_BSBDKHelpers;
}
}   // namespace ns_init_DEG_75_BSBDKHelpers

// @f4 0x142b41aa0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSBDKHelpers {
extern float DEG_1_BSBDKHelpers;
extern float real_42b40000;
extern float DEG_90_BSBDKHelpers;

void init_DEG_90_BSBDKHelpers()
{
	DEG_90_BSBDKHelpers = real_42b40000 * DEG_1_BSBDKHelpers;
}
}   // namespace ns_init_DEG_90_BSBDKHelpers

// @f4 0x142b41ac0
namespace ns_init_DEG_90 {
void atexit_DEG_90_3();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_DEG_90_3);
}
}   // namespace ns_init_DEG_90

// @f4 0x142b41ad0
void atexit_DEG_90_4();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_DEG_90_4);
}

// @f4 0x142b41ae0
namespace ns_init_std_Error_objects_int_System_object {
void atexit_std_Error_objects_int_System_object_2();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_2);
}
}   // namespace ns_init_std_Error_objects_int_System_object

// @f4 0x142b41af0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string

// @f4 0x142b41b00
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string

// @f4 0x142b41b10
void atexit_std_Error_objects_int_Generic_object();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object);
}

// @f4 0x142b41b20
namespace ns_init_std_Error_objects_int_Iostream_object {
void atexit_std_Error_objects_int_Iostream_object();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object

// @f4 0x142b41b30
namespace ns_init_std_Error_objects_int_System_object_2 {
void atexit_std_Error_objects_int_System_object_3();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_3);
}
}   // namespace ns_init_std_Error_objects_int_System_object_2

// @f4 0x142b41b40
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_2 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_2()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_2

// @f4 0x142b41b50
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_2()
{
    std_num_put_id_wchar_t = 0;
}

// @f4 0x142b41b60
namespace ns_init_std_Error_objects_int_Generic_object_2 {
void atexit_std_Error_objects_int_Generic_object_2();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_2);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_2

// @f4 0x142b41b70
namespace ns_init_std_Error_objects_int_Iostream_object_2 {
void atexit_std_Error_objects_int_Iostream_object_2();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_2);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_2

// @f4 0x142b41b80
namespace ns_init_std_Error_objects_int_System_object_3 {
void atexit_std_Error_objects_int_System_object_4();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_4);
}
}   // namespace ns_init_std_Error_objects_int_System_object_3

// @f4 0x142b41b90
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_3()
{
    std_num_put_id_char = 0;
}

// @f4 0x142b41ba0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_3 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_3()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_3

// @f4 0x142b41bb0
namespace ns_std_forward_bnet_StringCountryPair_caller_2 {
extern void bnet_impl_FixedVector_ClearStaticBuffer_caller();

namespace {

struct Flag {
    bool value;
};

extern Flag bnet_CountryStringToEnum_data;

void std_forward_bnet_StringCountryPair_caller(Flag* flag, const Flag& other);

}

void std_forward_bnet_StringCountryPair_caller_2()
{
    {
        Flag flag = {};
        std_forward_bnet_StringCountryPair_caller(&flag, bnet_CountryStringToEnum_data);
    }
    atexit(bnet_impl_FixedVector_ClearStaticBuffer_caller);
}
}   // namespace ns_std_forward_bnet_StringCountryPair_caller_2

// @f4 0x142c043c0
namespace ns_atexit_BSPlatform_GetBNetResult_mapBNetResultMapping {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char mapBNetResultMapping_at_8_BSBDKHelpers;
void BSTScatterTableBase_dtor_bnet(void *object);

void atexit_BSPlatform_GetBNetResult_mapBNetResultMapping() { BSTScatterTableBase_dtor_bnet(&mapBNetResultMapping_at_8_BSBDKHelpers); }
}   // namespace ns_atexit_BSPlatform_GetBNetResult_mapBNetResultMapping

// @f4 0x142c043d0
namespace ns_atexit_BSPlatform_GetBNetResultString_mapBNetResultMapping {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char mapBNetResultMapping_at_8_BSBDKHelpers_2;
void BSTScatterTableBase_dtor_BSPlatform_324(void *object);

void atexit_BSPlatform_GetBNetResultString_mapBNetResultMapping() { BSTScatterTableBase_dtor_BSPlatform_324(&mapBNetResultMapping_at_8_BSBDKHelpers_2); }
}   // namespace ns_atexit_BSPlatform_GetBNetResultString_mapBNetResultMapping

// @f4 0x142c043e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char mapBNetResultMapping_at_8_BSBDKHelpers_3;
void BSTScatterTableBase_dtor_BSPlatform_324(void *object);

void atexit_BSPlatform_GetBNetResultUserMessage_mapBNetResultMapping() { BSTScatterTableBase_dtor_BSPlatform_324(&mapBNetResultMapping_at_8_BSBDKHelpers_3); }

// @f4 0x142c043f0
namespace ns_atexit_DEG_90_3 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_DEG_90_3()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_DEG_90_3

// @f4 0x142c04400
namespace ns_atexit_DEG_90_4 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_DEG_90_4()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_DEG_90_4

// @f4 0x142c04410
namespace ns_atexit_std_Error_objects_int_System_object_2 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_2()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_2

// @f4 0x142c04420
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c04430
namespace ns_atexit_std_Error_objects_int_Iostream_object {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object

// @f4 0x142c04440
namespace ns_atexit_std_Error_objects_int_System_object_3 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_3()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_3

// @f4 0x142c04450
namespace ns_atexit_std_Error_objects_int_Generic_object_2 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_2()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_2

// @f4 0x142c04460
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_2()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c04470
namespace ns_atexit_std_Error_objects_int_System_object_4 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_4()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_4

// @f4 0x142c04480
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_caller {
struct StaticHandle
{
    void* object;
};

void bnet_impl_FixedVector_ClearStaticBuffer_StringCountryPair(StaticHandle* handle);

extern StaticHandle bnet_CountryStringToEnum_data;

// Releases the static handle at exit and clears its pointer.
void bnet_impl_FixedVector_ClearStaticBuffer_caller()
{
    bnet_impl_FixedVector_ClearStaticBuffer_StringCountryPair(&bnet_CountryStringToEnum_data);
    bnet_CountryStringToEnum_data.object = NULL;
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_caller
