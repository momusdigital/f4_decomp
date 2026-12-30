// Functions of bnet/CdpUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>

// @f4 0x1426d6060
void bnet_BaseHttpRequest_AddContentType(void*, const char*);
void bnet_BaseHttpRequest_AddFingerprint(void*);
void bnet_BaseHttpRequest_AddHeader_wchar_t_10_wchar_t_8(void*, const char*, const char*);
void bnet_BaseHttpRequest_AddHeader_wchar_t_14_wchar_t_16(void*, const char*, const char*);
void bnet_BaseHttpRequest_AddHeader_wchar_t_15_wchar_t_7(void*, const char*, const char*);

void bnet_CdpUtil_AddCommonHeaders(void* apArg1)
{
    bnet_BaseHttpRequest_AddFingerprint(apArg1);
    bnet_BaseHttpRequest_AddHeader_wchar_t_10_wchar_t_8(apArg1, "x", "U");
    bnet_BaseHttpRequest_AddHeader_wchar_t_14_wchar_t_16(apArg1, "x", "0");
    bnet_BaseHttpRequest_AddHeader_wchar_t_14_wchar_t_16(apArg1, "x", "0");
    bnet_BaseHttpRequest_AddContentType(apArg1, "application/json");
    bnet_BaseHttpRequest_AddHeader_wchar_t_15_wchar_t_7(apArg1, "x", "W");
}
