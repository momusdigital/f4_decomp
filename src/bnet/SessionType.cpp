// Functions of bnet/SessionType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <utility>

// @f4 0x1426de660
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare(void* self, const char* name);

extern "C" const char str_basic[];
extern "C" const char str_legal_docs[];
extern "C" const char str_device_verification[];
extern "C" const char str_high_security[];
extern "C" const char str_grace_period[];
extern "C" const char str_billing_details[];
extern "C" const char str_security_question[];
extern "C" const char str_anonymous_account[];

extern "C" int bnet_SessionType_AccountScopeStringToEnum(void* self)
{
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, str_basic) == 0) {
        return 0;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, str_legal_docs) == 0) {
        return 1;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, str_device_verification) == 0) {
        return 2;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, str_high_security) == 0) {
        return 2;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, str_grace_period) == 0) {
        return 4;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, str_billing_details) == 0) {
        return 5;
    }
    if (bnet_impl_StringUtil_AsciiCaseCompare(self, str_security_question) == 0) {
        return 6;
    }
    int r = bnet_impl_StringUtil_AsciiCaseCompare(self, str_anonymous_account) != 0;
    return r + 7;
}
