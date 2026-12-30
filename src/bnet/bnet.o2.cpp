// Functions of bnet/bnet in the original source (src: PDB 1.10.155).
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
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include <cstdint>
#include "MemoryManager.h"
#include <xmemory>
#include <atomic>
#include <memory>
#include <chrono>
#include <cstring>
#include <xutility>
#include <cstdarg>
#include <xmmintrin.h>
#include <stdlib.h>
#include <math.h>
#include <stdexcept>
#include <cassert>
#include <stddef.h>
#include <bitset>
#include <Windows.h>
#include <thr/xtimec.h>
#include <random>
#include <xmemory0>
#include "shared/JsonBuilder.h"

// @f4 0x14259b490
namespace ns_bnet_DefaultAssertHandler {
uint64_t bnet_Logger_Log_bnet_BdkAssertLogT(uint32_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t bnet_Logger_s_logFct;
extern uint32_t bnet_Logger_s_minSeverity;
extern uint32_t bnet_Logger_s_maxDetail;
extern unsigned char str_s_line_d_s_s[];

uint8_t bnet_DefaultAssertHandler(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = bnet_Logger_s_logFct;
    if (value1 == 0) {
        return 0;
    }
    const uint32_t value2 = bnet_Logger_s_minSeverity;
    if (static_cast<int32_t>(value2) > static_cast<int32_t>(6)) {
        return 0;
    }
    const uint32_t value3 = bnet_Logger_s_maxDetail;
    if (static_cast<int32_t>(value3) < static_cast<int32_t>(0)) {
        return 0;
    }
    bnet_Logger_Log_bnet_BdkAssertLogT(6, reinterpret_cast<uintptr_t>(str_s_line_d_s_s), arg3, arg4, arg1, arg2);
    return 0;
}
}   // namespace ns_bnet_DefaultAssertHandler

// @f4 0x14259b540
namespace ns_bnet_impl_OnAssertFail {
extern "C" {
    extern void* bnet_s_assertFct;
}

extern "C" void bnet_impl_OnAssertFail()
{
    void* func_ptr = bnet_s_assertFct;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}
}   // namespace ns_bnet_impl_OnAssertFail

// @f4 0x14259b5e0
namespace ns_bnet_impl_implCompare_char_uint64 {
int bnet_impl_implCompare_char_uint64(const void* first, const void* second, uint64_t length)
{
    if (length == 0)
        return 0;

    return memcmp(first, second, length);
}
}   // namespace ns_bnet_impl_implCompare_char_uint64

// @f4 0x14259b5f0
int bnet_impl_implCompare_wchar_t(const wchar_t* a, const wchar_t* b)
{
    typedef std::char_traits<wchar_t> Traits;
    size_t lenA = Traits::length(a) + 1;
    size_t lenB = Traits::length(b) + 1;
    return Traits::compare(a, b, (std::min)(lenA, lenB));
}

// @f4 0x14259b690
namespace ns_bnet_impl_implCompare_wchar_t_uint64 {
int bnet_impl_implCompare_wchar_t_uint64(const wchar_t* a, const wchar_t* b, unsigned __int64 c)
{
    const wchar_t* p = a;
    if (c == 0)
    {
        return 0;
    }

    while (c > 0)
    {
        if (*p != *b)
        {
            int result = 1;
            unsigned int other = -1;
            if (*p < *b)
            {
                result = (int)other;
                other = 1;
            }
            return result;
        }
        p++;
        b++;
        c--;
    }
    return 0;
}
}   // namespace ns_bnet_impl_implCompare_wchar_t_uint64

// @f4 0x1425abaa0
namespace ns_bnet_CountryEnumToString {
// Returns the two-letter country code for the platform region index.
const char* bnet_CountryEnumToString(int region) {
    switch (region) {
    case 0: return "AF";
    case 1: return "AX";
    case 2: return "AL";
    case 3: return "DZ";
    case 4: return "AS";
    case 5: return "AD";
    case 6: return "AO";
    case 7: return "AI";
    case 8: return "AG";
    case 9: return "AR";
    case 10: return "AM";
    case 11: return "AW";
    case 12: return "AU";
    case 13: return "AT";
    case 14: return "AZ";
    case 15: return "BS";
    case 16: return "BH";
    case 17: return "BD";
    case 18: return "BB";
    case 19: return "BY";
    case 20: return "BE";
    case 21: return "BZ";
    case 22: return "BJ";
    case 23: return "BM";
    case 24: return "BT";
    case 25: return "BO";
    case 26: return "BQ";
    case 27: return "BA";
    case 28: return "BW";
    case 29: return "BR";
    case 30: return "IO";
    case 31: return "VG";
    case 32: return "BN";
    case 33: return "BG";
    case 34: return "BF";
    case 35: return "BI";
    case 36: return "KH";
    case 37: return "CM";
    case 38: return "CA";
    case 39: return "CV";
    case 40: return "KY";
    case 41: return "CF";
    case 42: return "TD";
    case 43: return "CL";
    case 44: return "CN";
    case 45: return "CX";
    case 46: return "CC";
    case 47: return "CO";
    case 48: return "KM";
    case 49: return "CK";
    case 50: return "CR";
    case 51: return "CI";
    case 52: return "HR";
    case 53: return "CW";
    case 54: return "CY";
    case 55: return "CZ";
    case 56: return "CD";
    case 57: return "DK";
    case 58: return "DJ";
    case 59: return "DM";
    case 60: return "DO";
    case 61: return "TL";
    case 62: return "EC";
    case 63: return "EG";
    case 64: return "SV";
    case 65: return "GQ";
    case 66: return "ER";
    case 67: return "EE";
    case 68: return "ET";
    case 69: return "FK";
    case 70: return "FO";
    case 71: return "FJ";
    case 72: return "FI";
    case 73: return "FR";
    case 74: return "PF";
    case 75: return "TF";
    case 76: return "GA";
    case 77: return "GE";
    case 78: return "DE";
    case 79: return "GH";
    case 80: return "GI";
    case 81: return "GR";
    case 82: return "GL";
    case 83: return "GD";
    case 84: return "GP";
    case 85: return "GU";
    case 86: return "GT";
    case 87: return "GG";
    case 88: return "GN";
    case 89: return "GW";
    case 90: return "GY";
    case 91: return "HT";
    case 92: return "HM";
    case 93: return "HN";
    case 94: return "HK";
    case 95: return "HU";
    case 96: return "IS";
    case 97: return "IN";
    case 98: return "ID";
    case 99: return "IQ";
    case 100: return "IE";
    case 101: return "IM";
    case 102: return "IL";
    case 103: return "IT";
    case 104: return "JM";
    case 105: return "JP";
    case 106: return "JE";
    case 107: return "JO";
    case 108: return "KZ";
    case 109: return "KE";
    case 110: return "KI";
    case 111: return "KW";
    case 112: return "KG";
    case 113: return "LA";
    case 114: return "LV";
    case 115: return "LB";
    case 116: return "LS";
    case 117: return "LR";
    case 118: return "LY";
    case 119: return "LI";
    case 120: return "LT";
    case 121: return "LU";
    case 122: return "MO";
    case 123: return "MK";
    case 124: return "MG";
    case 125: return "MW";
    case 126: return "MY";
    case 127: return "MV";
    case 128: return "ML";
    case 129: return "MT";
    case 130: return "MH";
    case 131: return "MQ";
    case 132: return "MR";
    case 133: return "MU";
    case 134: return "YT";
    case 135: return "MX";
    case 136: return "FM";
    case 137: return "MD";
    case 138: return "MC";
    case 139: return "MN";
    case 140: return "ME";
    case 141: return "MS";
    case 142: return "MA";
    case 143: return "MZ";
    case 144: return "MM";
    case 145: return "NA";
    case 146: return "NR";
    case 147: return "NP";
    case 148: return "NL";
    case 149: return "NC";
    case 150: return "NZ";
    case 151: return "NI";
    case 152: return "NE";
    case 153: return "NG";
    case 154: return "NU";
    case 155: return "NF";
    case 156: return "MP";
    case 157: return "NO";
    case 158: return "OM";
    case 159: return "PK";
    case 160: return "PW";
    case 161: return "PS";
    case 162: return "PA";
    case 163: return "PG";
    case 164: return "PY";
    case 165: return "PE";
    case 166: return "PH";
    case 167: return "PN";
    case 168: return "PL";
    case 169: return "PT";
    case 170: return "PR";
    case 171: return "QA";
    case 172: return "CG";
    case 173: return "GM";
    case 174: return "RO";
    case 175: return "RU";
    case 176: return "RW";
    case 177: return "BL";
    case 178: return "SH";
    case 179: return "KN";
    case 180: return "LC";
    case 181: return "PM";
    case 182: return "VC";
    case 183: return "MF";
    case 184: return "WS";
    case 185: return "SM";
    case 186: return "ST";
    case 187: return "SA";
    case 188: return "SN";
    case 189: return "RS";
    case 190: return "SC";
    case 191: return "SL";
    case 192: return "SG";
    case 193: return "SX";
    case 194: return "SK";
    case 195: return "SI";
    case 196: return "SB";
    case 197: return "SO";
    case 198: return "ZA";
    case 199: return "GS";
    case 200: return "KR";
    case 201: return "ES";
    case 202: return "LK";
    case 203: return "SR";
    case 204: return "SJ";
    case 205: return "SZ";
    case 206: return "SE";
    case 207: return "CH";
    case 208: return "TW";
    case 209: return "TJ";
    case 210: return "TZ";
    case 211: return "TH";
    case 212: return "TG";
    case 213: return "TK";
    case 214: return "TO";
    case 215: return "TT";
    case 216: return "TN";
    case 217: return "TR";
    case 218: return "TM";
    case 219: return "TC";
    case 220: return "TV";
    case 221: return "VI";
    case 222: return "UG";
    case 223: return "UA";
    case 224: return "AE";
    case 225: return "GB";
    case 226: return "US";
    case 227: return "UY";
    case 228: return "UZ";
    case 229: return "VU";
    case 230: return "VA";
    case 231: return "VE";
    case 232: return "VN";
    case 233: return "WF";
    case 234: return "YE";
    case 235: return "ZM";
    case 236: return "ZW";
    default: return "";
    }
}
}   // namespace ns_bnet_CountryEnumToString

// @f4 0x1425ac760
namespace ns_bnet_Search {
extern "C" int bnet_impl_StringUtil_Compare_char(char const*, char const*);

namespace bnet {
enum Country {
    COUNTRY_INVALID = 0xed
};

struct StringCountryPair {
    char const* first;
    Country second;
};

struct FixedVector {
    volatile size_t count;
    StringCountryPair items[237];

    const StringCountryPair* begin() const { return items; }
    const StringCountryPair* end() const { return items + count; }
};

struct Compare {
    bool operator()(const StringCountryPair& a, char const* b) const {
        return bnet_impl_StringUtil_Compare_char(a.first, b) < 0;
    }
    bool operator()(char const* a, const StringCountryPair& b) const {
        return bnet_impl_StringUtil_Compare_char(a, b.first) < 0;
    }
};
}

bnet::Country bnet_Search(bnet::FixedVector const& countries, char const* country)
{
    const bnet::StringCountryPair* it = std::lower_bound(countries.begin(), countries.end(), country, bnet::Compare());
    if (it != countries.end() && bnet::Compare()(country, *it)) {
        it = countries.end();
    }
    if (it != countries.end()) {
        return it->second;
    }
    return bnet::COUNTRY_INVALID;
}
}   // namespace ns_bnet_Search

// @f4 0x1425ac9f0
namespace ns_bnet_GetUnlocalizedLanguage {
// Maps 8 to 13 and 11 to 10; every other value is returned unchanged.  src: reasoned name
int RemapCodes8And11(int code)
{
    switch (code) {
    case 8:
        return 13;
    case 11:
        return 10;
    default:
        return code;
    }
}
}   // namespace ns_bnet_GetUnlocalizedLanguage

// @f4 0x1425aca10
namespace ns_bnet_LanguageEnumToPrettyString {
extern "C" const char str_Chinese_Simplified[];
extern "C" const char str_Chinese_Traditional[];
extern "C" const char str_English[];
extern "C" const char str_French[];
extern "C" const char str_German[];
extern "C" const char str_Italian[];
extern "C" const char str_Japanese[];
extern "C" const char str_Korean[];
extern "C" const char str_Latin_American_Spanish[];
extern "C" const char str_Polish[];
extern "C" const char str_Portuguese[];
extern "C" const char str_Portuguese_Brazil[];
extern "C" const char str_Russian[];
extern "C" const char str_Spanish[];
extern "C" const char str_Turkish[];
extern "C" const char str_empty[];

extern "C" const char* bnet_LanguageEnumToPrettyString(int32_t index)
{
    switch (index) {
    case 0: return str_Chinese_Simplified;
    case 1: return str_Chinese_Traditional;
    case 2: return str_English;
    case 3: return str_French;
    case 4: return str_German;
    case 5: return str_Italian;
    case 6: return str_Japanese;
    case 7: return str_Korean;
    case 8: return str_Latin_American_Spanish;
    case 9: return str_Polish;
    case 10: return str_Portuguese;
    case 11: return str_Portuguese_Brazil;
    case 12: return str_Russian;
    case 13: return str_Spanish;
    case 14: return str_Turkish;
    default: return str_empty;
    }
}
}   // namespace ns_bnet_LanguageEnumToPrettyString

// @f4 0x1425acaf0
namespace ns_bnet_LanguageEnumToString {
extern const char bnet_LanguageEnumToString_data[];
extern const char bnet_LanguageEnumToString_data_2[];
extern const char bnet_LanguageEnumToString_data_3[];
extern const char bnet_LanguageEnumToString_data_4[];
extern const char bnet_LanguageEnumToString_data_5[];
extern const char bnet_LanguageEnumToString_data_6[];
extern const char bnet_LanguageEnumToString_data_7[];
extern const char bnet_LanguageEnumToString_data_8[];
extern const char bnet_LanguageEnumToString_data_9[];
extern const char bnet_LanguageEnumToString_data_10[];
extern const char bnet_LanguageEnumToString_data_11[];
extern const char str_empty[];

const char* bnet_LanguageEnumToString(int language)
{
    switch (language) {
    case 0: return "zh-CN";
    case 1: return "zh-TW";
    case 2: return bnet_LanguageEnumToString_data;
    case 3: return bnet_LanguageEnumToString_data_2;
    case 4: return bnet_LanguageEnumToString_data_3;
    case 5: return bnet_LanguageEnumToString_data_4;
    case 6: return bnet_LanguageEnumToString_data_5;
    case 7: return bnet_LanguageEnumToString_data_6;
    case 8: return "es-419";
    case 9: return bnet_LanguageEnumToString_data_7;
    case 10: return bnet_LanguageEnumToString_data_8;
    case 11: return "pt-BR";
    case 12: return bnet_LanguageEnumToString_data_9;
    case 13: return bnet_LanguageEnumToString_data_10;
    case 14: return bnet_LanguageEnumToString_data_11;
    default: return str_empty;
    }
}
}   // namespace ns_bnet_LanguageEnumToString

// @f4 0x1425acda0
namespace ns_bnet_LanguageStringToEnum {
extern int bnet_impl_StringUtil_AsciiCaseCompare(const char* left, const char* right);

enum class Language
{
    ChineseSimplified,
    ChineseTraditional,
    English,
    French,
    German,
    Italian,
    Japanese,
    Korean,
    LatinAmericanSpanish,
    Polish,
    Portuguese,
    BrazilianPortuguese,
    Russian,
    Spanish,
    Turkish,
    Unknown
};

Language bnet_LanguageStringToEnum(const char* name)
{
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "zh-CN") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Chinese, Simplified") == 0)
        return Language::ChineseSimplified;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "zh-TW") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Chinese, Traditional") == 0)
        return Language::ChineseTraditional;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "en") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "English") == 0)
        return Language::English;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "fr") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "French") == 0)
        return Language::French;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "de") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "German") == 0)
        return Language::German;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "it") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Italian") == 0)
        return Language::Italian;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "ja") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Japanese") == 0)
        return Language::Japanese;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "ko") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Korean") == 0)
        return Language::Korean;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "es-419") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Latin American Spanish") == 0)
        return Language::LatinAmericanSpanish;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "pl") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Polish") == 0)
        return Language::Polish;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "pt") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Portuguese") == 0)
        return Language::Portuguese;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "pt-BR") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Portuguese-Brazil") == 0)
        return Language::BrazilianPortuguese;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "ru") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Russian") == 0)
        return Language::Russian;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "es") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Spanish") == 0)
        return Language::Spanish;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "tr") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "Turkish") == 0)
        return Language::Turkish;
    return Language::Unknown;
}
}   // namespace ns_bnet_LanguageStringToEnum

// @f4 0x1425ad1f0
namespace ns_bnet_NameToCode {
extern void* bnet_NAMES[8];
extern int bnet_impl_StringUtil_Compare_char(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint8_t bnet_NameToCode();
};

uint8_t Cls::bnet_NameToCode()
{
    for (uint8_t i = 0; i < 8; ++i) {
        if (bnet_impl_StringUtil_Compare_char(bnet_NAMES[i], this) != 0) {
            return i;
        }
    }
    return 8;
}
}   // namespace ns_bnet_NameToCode

// @f4 0x1425afe90
namespace ns_bnet_UniquePtr_bnet_Job_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* memory);

class Callback
{
public:
    void* bnet_UniquePtr_bnet_Job_scalar_deleting_dtor(uint32_t flags);

    void* context;                  // 0x00
    void (*destroy)(void*);         // 0x08
};

void* Callback::bnet_UniquePtr_bnet_Job_scalar_deleting_dtor(uint32_t flags)
{
    if (destroy)
        destroy(context);
    context = 0;
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace ns_bnet_UniquePtr_bnet_Job_scalar_deleting_dtor

// @f4 0x1425afed0
namespace ns_bnet_EmptyTerminationCB_scalar_deleting_dtor {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI bnetEmptyTerminationCB; REASONED destroys the object and conditionally releases its storage.
void* DeletebnetEmptyTerminationCB(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_EmptyTerminationCB_scalar_deleting_dtor

// @f4 0x1425aff00
namespace ns_bnet_InternalBNet_scalar_deleting_dtor {
void bnet_InternalBNet_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_InternalBNet_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_InternalBNet_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_InternalBNet_scalar_deleting_dtor

// @f4 0x1425b0280
namespace ns_bnet_GetBDKName {
extern void* BDKName;

void* bnet_GetBDKName()
{
    return BDKName;
}
}   // namespace ns_bnet_GetBDKName

// @f4 0x1425b0290
// Global pointer-sized value read by the getter.
extern void* bnet_Version_String;

// Returns the global value.
void* bnet_GetBDKVersion()
{
    return bnet_Version_String;
}

// @f4 0x1425ddff0
namespace ns_bnet_GetCompilePlatform {
// mov eax, 3. // src: reasoned name

int bnet_GetCompilePlatform(void)
{
    return 3;
}
}   // namespace ns_bnet_GetCompilePlatform

// @f4 0x1425de000
namespace ns_bnet_GetCurrentPlatform {
extern "C" {
    extern void* bnet_g_bnet;
}

extern "C" int32_t bnet_GetCurrentPlatform()
{
    void* p = bnet_g_bnet;
    if (p != nullptr)
    {
        return *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + 0x1c7d0);
    }

    return 3;
}
}   // namespace ns_bnet_GetCurrentPlatform

// @f4 0x1425de020
namespace ns_bnet_GetDefaultPlatform {
uint32_t bnet_GetDefaultPlatform()
{
    return 3;
}
}   // namespace ns_bnet_GetDefaultPlatform

// @f4 0x1425de660
namespace ns_bnet_MakeCallback_lambda_bcae189c {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char bnet_CallbackWrapper_vftable_lambda_bcae189c[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_bcae189c(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_bcae189c;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_bcae189c

// @f4 0x1425de6b0
namespace ns_bnet_MakeCallback_lambda_c211967a {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char bnet_CallbackWrapper_vftable_lambda_c211967a[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_c211967a(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_c211967a;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_c211967a

// @f4 0x1425df730
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI CallbackWrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteCallbackWrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}

// @f4 0x1425df760
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_c211967a {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_CallbackWrapper_scalar_deleting_dtor_lambda_c211967a(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_BaseCallback_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_c211967a

// @f4 0x1425e9800
namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryBoolean {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char bnet_impl_IPool_vftable[],bnet_IDynamicVariableDeleter_vftable[];
struct Object {const void* vtable0;const void* vtable8;Object* bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryBoolean(unsigned);};
Object* Object::bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryBoolean(unsigned flags){vtable8=bnet_impl_IPool_vftable;vtable0=bnet_IDynamicVariableDeleter_vftable;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryBoolean

// @f4 0x1425e9840
namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryFloat {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char bnet_impl_IPool_vftable[],bnet_IDynamicVariableDeleter_vftable[];
struct Object {const void* vtable0;const void* vtable8;Object* bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryFloat(unsigned);};
Object* Object::bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryFloat(unsigned flags){vtable8=bnet_impl_IPool_vftable;vtable0=bnet_IDynamicVariableDeleter_vftable;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryFloat

// @f4 0x1425e9880
namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryInteger {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char bnet_impl_IPool_vftable[],bnet_IDynamicVariableDeleter_vftable[];
struct Object {const void* vtable0;const void* vtable8;Object* bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryInteger(unsigned);};
Object* Object::bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryInteger(unsigned flags){vtable8=bnet_impl_IPool_vftable;vtable0=bnet_IDynamicVariableDeleter_vftable;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryInteger

// @f4 0x1425e98c0
namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryLong {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char bnet_impl_IPool_vftable[],bnet_IDynamicVariableDeleter_vftable[];
struct Object {const void* vtable0;const void* vtable8;Object* bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryLong(unsigned);};
Object* Object::bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryLong(unsigned flags){vtable8=bnet_impl_IPool_vftable;vtable0=bnet_IDynamicVariableDeleter_vftable;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryLong

// @f4 0x1425e9900
namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryString {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char bnet_impl_IPool_vftable[],bnet_IDynamicVariableDeleter_vftable[];
struct Object {const void* vtable0;const void* vtable8;Object* bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryString(unsigned);};
Object* Object::bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryString(unsigned flags){vtable8=bnet_impl_IPool_vftable;vtable0=bnet_IDynamicVariableDeleter_vftable;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntryPool_scalar_deleting_dtor_ConfigurationEntryString

// @f4 0x1425e9940
namespace ns_bnet_impl_FixedPool_432_50_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *bnet_impl_IPool_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *bnet_impl_FixedPool_432_50_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &bnet_impl_IPool_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_bnet_impl_FixedPool_432_50_scalar_deleting_dtor

// @f4 0x1425e9970
namespace ns_bnet_impl_FixedPool_152_50_scalar_deleting_dtor {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_impl_IPool_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_impl_FixedPool_152_50_scalar_deleting_dtor(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_impl_IPool_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedPool_152_50_scalar_deleting_dtor

// @f4 0x1425e99a0
namespace ns_bnet_impl_OneToManyObservable_scalar_deleting_dtor {
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_impl_OneToManyObservable_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_impl_OneToManyObservable_scalar_deleting_dtor

// @f4 0x1425e99d0
namespace ns_bnet_Configuration_scalar_deleting_dtor {
void bnet_Configuration_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_Configuration_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_Configuration_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_Configuration_scalar_deleting_dtor

// @f4 0x1425e9a00
namespace ns_bnet_ConfigurationEntry_scalar_deleting_dtor {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char bnet_ConfigurationEntry_vftable[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();Object* bnet_ConfigurationEntry_scalar_deleting_dtor(unsigned);};
Object* Object::bnet_ConfigurationEntry_scalar_deleting_dtor(unsigned flags){vtable=bnet_ConfigurationEntry_vftable;bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntry_scalar_deleting_dtor

// @f4 0x1425e9a40
namespace ns_bnet_ConfigurationEntryBoolean_scalar_deleting_dtor {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char bnet_ConfigurationEntry_vftable[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();Object* bnet_ConfigurationEntryBoolean_scalar_deleting_dtor(unsigned);};
Object* Object::bnet_ConfigurationEntryBoolean_scalar_deleting_dtor(unsigned flags){vtable=bnet_ConfigurationEntry_vftable;bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntryBoolean_scalar_deleting_dtor

// @f4 0x1425e9a80
namespace ns_bnet_ConfigurationEntryFloat_scalar_deleting_dtor {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char bnet_ConfigurationEntry_vftable[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();Object* bnet_ConfigurationEntryFloat_scalar_deleting_dtor(unsigned);};
Object* Object::bnet_ConfigurationEntryFloat_scalar_deleting_dtor(unsigned flags){vtable=bnet_ConfigurationEntry_vftable;bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntryFloat_scalar_deleting_dtor

// @f4 0x1425e9ac0
namespace ns_bnet_ConfigurationEntryInteger_scalar_deleting_dtor {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char bnet_ConfigurationEntry_vftable[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();Object* bnet_ConfigurationEntryInteger_scalar_deleting_dtor(unsigned);};
Object* Object::bnet_ConfigurationEntryInteger_scalar_deleting_dtor(unsigned flags){vtable=bnet_ConfigurationEntry_vftable;bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntryInteger_scalar_deleting_dtor

// @f4 0x1425e9b00
namespace ns_bnet_ConfigurationEntryLong_scalar_deleting_dtor {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char bnet_ConfigurationEntry_vftable[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();Object* bnet_ConfigurationEntryLong_scalar_deleting_dtor(unsigned);};
Object* Object::bnet_ConfigurationEntryLong_scalar_deleting_dtor(unsigned flags){vtable=bnet_ConfigurationEntry_vftable;bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace ns_bnet_ConfigurationEntryLong_scalar_deleting_dtor

// @f4 0x1425e9b40
namespace ns_bnet_ConfigurationEntryString_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* apMemory);

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* apMemory);   // allocator free routine

namespace bnet
{
    namespace _impl
    {
        template <class T>
        class OneToManyObservable
        {
        public:
            virtual ~OneToManyObservable();

            char observers[0x88];
        };
    }

    // Owned character buffer: begin, end and capacity pointers.
    class StringBuffer
    {
    public:
        ~StringBuffer()
        {
            if (pBegin)
            {
                bnet_impl_detail_ToValue_ctor_helper_address(pBegin);
                pBegin = 0;
                pEnd = 0;
                pCapacityEnd = 0;
            }
        }

        char* pBegin;         // 0x00
        char* pEnd;           // 0x08
        char* pCapacityEnd;   // 0x10
    };

    class ConfigurationEntry : public _impl::OneToManyObservable<ConfigurationEntry>
    {
    public:
        virtual ~ConfigurationEntry() {}
    };

    class ConfigurationEntryString : public ConfigurationEntry
    {
    public:
        void* bnet_ConfigurationEntryString_scalar_deleting_dtor(unsigned int auiFlags);   // scalar deleting destructor

        StringBuffer value;   // 0x90
    };

    void* ConfigurationEntryString::bnet_ConfigurationEntryString_scalar_deleting_dtor(unsigned int auiFlags)
    {
        this->ConfigurationEntryString::~ConfigurationEntryString();
        if (auiFlags & 1)
            FreeDefaultAlignedAllocation(this);
        return this;
    }
}
}   // namespace ns_bnet_ConfigurationEntryString_scalar_deleting_dtor

// @f4 0x1425e9bc0
namespace ns_bnet_IDynamicVariableDeleter_scalar_deleting_dtor {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_IDynamicVariableDeleter_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_IDynamicVariableDeleter_scalar_deleting_dtor(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_IDynamicVariableDeleter_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_IDynamicVariableDeleter_scalar_deleting_dtor

// @f4 0x1425e9bf0
namespace ns_bnet_impl_IPool_scalar_deleting_dtor {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_impl_IPool_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_impl_IPool_scalar_deleting_dtor(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_impl_IPool_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_impl_IPool_scalar_deleting_dtor

// @f4 0x1425e9c20
namespace ns_bnet_impl_RefCount_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* block);

extern void* bnet_impl_RefCount_vftable[]; // ??_7RefCount@_impl@bnet@@6B@

namespace bnet
{
    namespace _impl
    {
        // src: RTTI (bnet::_impl::RefCount: a vtable and an atomic count)
        struct RefCount
        {
            RefCount* bnet_impl_RefCount_scalar_deleting_dtor(uint32_t flags); // deleting destructor

            void**        vtable; // 0x00
            volatile long count;  // 0x08
        };

        // Reinstalls the vtable, reads the count atomically, then frees the object when bit 0 is set.
        RefCount* RefCount::bnet_impl_RefCount_scalar_deleting_dtor(uint32_t flags)
        {
            vtable = bnet_impl_RefCount_vftable;
            _InterlockedOr(&count, 0);
            if (flags & 1)
            {
                FreeDefaultAlignedAllocation(this);
            }
            return this;
        }
    }
}
}   // namespace ns_bnet_impl_RefCount_scalar_deleting_dtor

// @f4 0x1425e9c50
namespace ns_bnet_impl_SharedMutex_scalar_deleting_dtor {
extern void bnet_impl_Mutex_dtor(void*);
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet { namespace _impl {
class RefCount { public: virtual ~RefCount() { _InterlockedOr(&count,0); } long count; unsigned int reserved; };
class SharedMutex : public RefCount { public: unsigned __int64 storage[1]; virtual ~SharedMutex() { bnet_impl_Mutex_dtor(storage); } };
}}
void* bnet_impl_SharedMutex_scalar_deleting_dtor(bnet::_impl::SharedMutex* object,unsigned int flags) {
 object->bnet::_impl::SharedMutex::~SharedMutex();
 if(flags & 1) FreeDefaultAlignedAllocation(object);
 return object;
}
}   // namespace ns_bnet_impl_SharedMutex_scalar_deleting_dtor

// @f4 0x1425ee690
namespace ns_bnet_MakeCallback_lambda_9399aef1 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char bnet_CallbackWrapper_vftable_lambda_9399aef1[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_9399aef1(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_9399aef1;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_9399aef1

// @f4 0x1425ee6e0
namespace ns_bnet_MakeCallback_lambda_d7c73fab {
// Vtable installed on the callback wrapper.
extern "C" char bnet_CallbackWrapper_vftable_lambda_d7c73fab[];

struct CallbackBlock {
    void* vtable;            // 0x000
    int64_t value08;         // 0x008
    uint8_t value10;         // 0x010
    uint8_t reserved11[7];   // 0x011
    int64_t value18;         // 0x018
    int64_t value20;         // 0x020
    uint8_t reserved28[8];   // 0x028
    int64_t value30;         // 0x030
    uint8_t value38;         // 0x038
    uint8_t reserved39[0x207]; // 0x039
    int64_t value240;        // 0x240
    uint8_t value248;        // 0x248
};

// Scratch record whose flag is observed by the callback machinery.
struct CallbackScratch {
    volatile int flag;
    char reserved[8];
};

// src: reasoned name
CallbackBlock* bnet_MakeCallback_lambda_d7c73fab(CallbackBlock* self)
{
    self->value08 = -1;
    memset(&self->value10, 0, 1);
    self->value18 = 0;
    memset(&self->value20, 0xff, sizeof(self->value20));
    self->value30 = 0;
    self->value38 = 0;
    self->value240 = 0;
    self->value248 = 0;
    CallbackScratch scratch;
    scratch.flag = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_d7c73fab;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_d7c73fab

// @f4 0x1425f30f0
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_9399aef1 {
struct CallbackWrapper
{
    const void* dispatch;
};

extern const void* bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

CallbackWrapper* bnet_CallbackWrapper_scalar_deleting_dtor_lambda_9399aef1(CallbackWrapper* callback, uint32_t deletionFlags)
{
    callback->dispatch = bnet_BaseCallback_vftable;
    if (deletionFlags & 1)
        operator_delete_BGSAIWorldLocation(callback);
    return callback;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_9399aef1

// @f4 0x1425f3120
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_d7c73fab {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *bnet_BaseCallback_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *bnet_CallbackWrapper_scalar_deleting_dtor_lambda_d7c73fab(UnkObject *object, unsigned char flags)
{
    object->vftable = &bnet_BaseCallback_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_d7c73fab

// @f4 0x1425f3150
namespace ns_bnet_Caller_scalar_deleting_dtor_NetworkLoop {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallerVoidCdeclBnetNetworkLoopBnetNetworkLoop; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallerVoidCdeclBnetNetworkLoopBnetNetworkLoop(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_Caller_scalar_deleting_dtor_NetworkLoop

// @f4 0x1425f3180
namespace ns_bnet_ConfigurationVariable_int_scalar_deleting_dtor {
void bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_ConfigurationVariable_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_ConfigurationVariable_int_scalar_deleting_dtor

// @f4 0x1425f31b0
namespace ns_bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_scalar_deleting_dtor {
namespace bnet
{
    class ConfigurationEntry;

    namespace _impl
    {
        template<class Entry> class OneToManyObserver;
    }
}

typedef bnet::_impl::OneToManyObserver<bnet::ConfigurationEntry> ConfigurationObserver;

void bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_dtor(ConfigurationObserver* observer);
void operator_delete_BGSAIWorldLocation(void* storage);

ConfigurationObserver* bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_scalar_deleting_dtor(ConfigurationObserver* observer, uint32_t flags)
{
    bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_dtor(observer);
    if (flags & 1)
    {
        operator_delete_BGSAIWorldLocation(observer);
    }
    return observer;
}
}   // namespace ns_bnet_impl_OneToManyObserver_bnet_ConfigurationEntry_scalar_deleting_dtor

// @f4 0x1425f31e0
namespace ns_bnet_UniquePtr_bnet_BaseCallback_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" Cls* bnet_UniquePtr_bnet_BaseCallback_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    void (*fn)(void*) = self->unk08;
    if (fn != nullptr) {
        fn(self->unk00);
    }
    self->unk00 = nullptr;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_bnet_BaseCallback_scalar_deleting_dtor

// @f4 0x1425f32e0
namespace ns_bnet_IHeap_scalar_deleting_dtor {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_IHeap_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_IHeap_scalar_deleting_dtor(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_IHeap_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_IHeap_scalar_deleting_dtor

// @f4 0x1425f3310
namespace ns_bnet_IHttpConnectionProvider_scalar_deleting_dtor {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_IHttpConnectionProvider_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_IHttpConnectionProvider_scalar_deleting_dtor(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_IHttpConnectionProvider_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_IHttpConnectionProvider_scalar_deleting_dtor

// @f4 0x1425f3340
namespace ns_bnet_Network_scalar_deleting_dtor {
void bnet_Network_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_Network_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_Network_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_Network_scalar_deleting_dtor

// @f4 0x1425f3370
namespace ns_bnet_Thread_scalar_deleting_dtor {
void bnet_Thread_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_Thread_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_Thread_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_Thread_scalar_deleting_dtor

// @f4 0x1425f8e50
extern char bnet_CallbackWrapper_vftable_lambda_ede56f28[];

typedef volatile int32_t vint32;

struct WrapperLayout {
    void* vptr;
    int64_t f08;
    uint8_t f10;
    int64_t f18;
    int64_t f20;
    char pad28[8];
    int64_t f30;
    uint8_t f38;
    char pad39[0x240 - 0x39];
    int64_t f240;
    uint8_t f248;
};

WrapperLayout* bnet_MakeCallback_lambda_ede56f28(WrapperLayout* self) {
    uint8_t local[16];
    vint32* pl = (vint32*)(void*)local;
    *pl = 0;
    self->f08 = -1;
    self->f10 = 0;
    self->f18 = 0;
    int64_t* pf = &self->f20; *pf = -1;
    self->f30 = 0;
    self->f38 = 0;
    self->f240 = 0;
    self->f248 = 0;
    self->vptr = bnet_CallbackWrapper_vftable_lambda_ede56f28;
    return self;
}

// @f4 0x1425f9f90
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_ede56f28 {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_CallbackWrapper_scalar_deleting_dtor_lambda_ede56f28(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_BaseCallback_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_ede56f28

// @f4 0x1425f9fc0
namespace ns_bnet_Caller_scalar_deleting_dtor_InternalBNet {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallerVoidCdeclBnetInternalBNetBnetInternalBNet; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallerVoidCdeclBnetInternalBNetBnetInternalBNet(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_Caller_scalar_deleting_dtor_InternalBNet

// @f4 0x1425fc320
namespace ns_bnet_Composite_bnet_ta_NonThreadSafe_scalar_deleting_dtor {
namespace bnet {
class Job;
template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}
namespace bnet_ProducerConsumerQueue_QueueInternal_dtor {
struct QueueBuffer { char storage[24]; ~QueueBuffer(); };
}
struct JobQueue : bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
    uintptr_t activeBuffer;
    bnet_ProducerConsumerQueue_QueueInternal_dtor::QueueBuffer buffers[2];
};
namespace bnet_detail_Composite_dtor {
class WorkerBase {
    char threadState[0xe0];
public:
    ~WorkerBase();
};
}
void FreeDefaultAlignedAllocation(void*);
// the worker with nothing of its own to destroy
struct WorkerThread : bnet_detail_Composite_dtor::WorkerBase {
    ~WorkerThread() {}
};

struct JobWorker : WorkerThread {
    JobQueue queue;
    JobWorker* bnet_Composite_bnet_ta_NonThreadSafe_scalar_deleting_dtor(unsigned flags);
};
JobWorker* JobWorker::bnet_Composite_bnet_ta_NonThreadSafe_scalar_deleting_dtor(unsigned flags) {
    this->~JobWorker();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace ns_bnet_Composite_bnet_ta_NonThreadSafe_scalar_deleting_dtor

// @f4 0x1425fc3a0
namespace ns_bnet_impl_Observable_scalar_deleting_dtor {
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void FreeDefaultAlignedAllocation(void*);
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(this); }
};
// src: RTTI Observable<AsyncOperation,BNetError> deleting destructor, 0x1425fc3a0
void* bnet_impl_Observable_scalar_deleting_dtor(ObservableStorage* object,unsigned int flags) { object->ObservableStorage::~ObservableStorage(); if(flags&1) FreeDefaultAlignedAllocation(object); return object; }
}   // namespace ns_bnet_impl_Observable_scalar_deleting_dtor

// @f4 0x1425fc400
namespace ns_bnet_Sequence_scalar_deleting_dtor_NonThreadSafe {
namespace bnet {
class Job;
template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}
namespace bnet_ProducerConsumerQueue_QueueInternal_dtor {
struct QueueBuffer { char storage[24]; ~QueueBuffer(); };
}
struct JobQueue : bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
    uintptr_t activeBuffer;
    bnet_ProducerConsumerQueue_QueueInternal_dtor::QueueBuffer buffers[2];
};
namespace bnet_detail_Composite_dtor {
class WorkerBase {
    char threadState[0xe0];
public:
    ~WorkerBase();
};
}
void FreeDefaultAlignedAllocation(void*);
// the worker with nothing of its own to destroy
struct WorkerThread : bnet_detail_Composite_dtor::WorkerBase {
    ~WorkerThread() {}
};

struct JobWorker : WorkerThread {
    JobQueue queue;
    JobWorker* bnet_Sequence_scalar_deleting_dtor_NonThreadSafe(unsigned flags);
};
JobWorker* JobWorker::bnet_Sequence_scalar_deleting_dtor_NonThreadSafe(unsigned flags) {
    this->~JobWorker();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace ns_bnet_Sequence_scalar_deleting_dtor_NonThreadSafe

// @f4 0x1425fc4b0
namespace ns_bnet_impl_AsyncOperation_scalar_deleting_dtor {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_impl_AsyncOperation_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_impl_AsyncOperation_scalar_deleting_dtor(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_impl_AsyncOperation_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_impl_AsyncOperation_scalar_deleting_dtor

// @f4 0x1425fc4e0
namespace ns_bnet_SuspendFlow_scalar_deleting_dtor {
void bnet_SuspendFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_SuspendFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_SuspendFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_SuspendFlow_scalar_deleting_dtor

// @f4 0x1425fd8f0
namespace ns_bnet_MakeCallback_lambda_4a6a5efa {
// Virtual table of the callback wrapper below (bnet::CallbackWrapper<...>::vftable).
extern "C" const void* bnet_CallbackWrapper_vftable_lambda_4a6a5efa[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, ...>
// src: PDB 1.10.155
struct CallbackObject {
    const void* vtable;   // +0x000
    int64_t operationId;  // +0x008
    bool dataSet;         // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1ff];
    int64_t field448;     // +0x448
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_4a6a5efa(CallbackObject* self, const int64_t* source) {
    VolLocal vl;
    self->operationId = -1;
    memset(&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_4a6a5efa;
    self->field448 = *source;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_4a6a5efa

// @f4 0x1425fd940
namespace ns_bnet_MakeCallback_lambda_934f5db8 {
// Virtual table of the callback wrapper below (bnet::CallbackWrapper<...>::vftable).
extern "C" const void* bnet_CallbackWrapper_vftable_lambda_934f5db8[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, ...>
// src: PDB 1.10.155
struct CallbackObject {
    const void* vtable;   // +0x000
    int64_t operationId;  // +0x008
    bool dataSet;         // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1ff];
    int64_t field448;     // +0x448
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_934f5db8(CallbackObject* self, const int64_t* source) {
    VolLocal vl;
    self->operationId = -1;
    memset(&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_934f5db8;
    self->field448 = *source;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_934f5db8

// @f4 0x1425fd990
namespace ns_bnet_MakeCallback_lambda_2a3d0974 {
void bnet_CallbackWrapper_ctor_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 bnet_MakeCallback_lambda_2a3d0974(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	bnet_CallbackWrapper_ctor_2(auiArg0, auiArg1, auiArg2, auiArg3, 0);
	return auiArg0;
}
}   // namespace ns_bnet_MakeCallback_lambda_2a3d0974

// @f4 0x1425ff960
namespace ns_bnet_Callback_scalar_deleting_dtor_SessionAuthResult {
// src: placeholder name bnet_Callback_scalar_deleting_dtor_SessionAuthResult (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_Callback_scalar_deleting_dtor_SessionAuthResult(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_SessionAuthResult

// @f4 0x1425ff9c0
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_4a6a5efa {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_CallbackWrapper_scalar_deleting_dtor_lambda_4a6a5efa(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_BaseCallback_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_4a6a5efa

// @f4 0x1425ff9f0
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_934f5db8 {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_CallbackWrapper_scalar_deleting_dtor_lambda_934f5db8(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_BaseCallback_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_934f5db8

// @f4 0x1425ffa20
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_2a3d0974 {
// src: placeholder name bnet_CallbackWrapper_scalar_deleting_dtor_lambda_2a3d0974 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackWrapper_scalar_deleting_dtor_lambda_2a3d0974(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_2a3d0974

// @f4 0x1425ffa80
namespace ns_bnet_ResumeFlow_scalar_deleting_dtor {
void bnet_ResumeFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_ResumeFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_ResumeFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_ResumeFlow_scalar_deleting_dtor

// @f4 0x1426087e0
namespace ns_bnet_MakeCallback_lambda_761a9567 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char bnet_CallbackWrapper_vftable_lambda_761a9567[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_761a9567(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_761a9567;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_761a9567

// @f4 0x142608830
namespace ns_bnet_MakeCallback_lambda_b03e91aa {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char bnet_CallbackWrapper_vftable_lambda_b03e91aa[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_b03e91aa(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_b03e91aa;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_b03e91aa

// @f4 0x142608880
namespace ns_bnet_MakeCallback_lambda_cb01a838 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char bnet_CallbackWrapper_vftable_lambda_cb01a838[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_cb01a838(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_cb01a838;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_cb01a838

// @f4 0x14260c740
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_761a9567 {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *bnet_BaseCallback_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *bnet_CallbackWrapper_scalar_deleting_dtor_lambda_761a9567(UnkObject *object, unsigned char flags)
{
    object->vftable = &bnet_BaseCallback_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_761a9567

// @f4 0x14260c770
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_b03e91aa {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_CallbackWrapper_scalar_deleting_dtor_lambda_b03e91aa(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_BaseCallback_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_b03e91aa

// @f4 0x14260c7a0
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_cb01a838 {
struct DispatchReleaser { const void* dispatch; };
extern const char bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* bnet_CallbackWrapper_scalar_deleting_dtor_lambda_cb01a838(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = bnet_BaseCallback_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_cb01a838

// @f4 0x14260c7d0
namespace ns_bnet_HttpHeader_scalar_deleting_dtor {
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

uint64_t bnet_HttpHeader_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x80);
    if (!(value181 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value181);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    }
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value611 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value611);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_BGSAIWorldLocation(arg1);
    }
    return arg1;
}
}   // namespace ns_bnet_HttpHeader_scalar_deleting_dtor

// @f4 0x14260c850
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_bnet_std {

// src: PC_PDB_2019 (operator delete)
void FreeDefaultAlignedAllocation(void* apMemory);

struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};


struct VoidHttpRequest : HttpRequestBase {
    virtual ~VoidHttpRequest()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    void* bnet_HttpRequest_scalar_deleting_dtor_bnet_std(unsigned int auiFlags);

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};

void* VoidHttpRequest::bnet_HttpRequest_scalar_deleting_dtor_bnet_std(unsigned int auiFlags)
{
    this->VoidHttpRequest::~VoidHttpRequest();
    if (auiFlags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}

}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_bnet_std

// @f4 0x14260c8d0
namespace ns_bnet_BaseHttpRequest_scalar_deleting_dtor {
void bnet_BaseHttpRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_BaseHttpRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_BaseHttpRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_BaseHttpRequest_scalar_deleting_dtor

// @f4 0x142614620
namespace ns_bnet_MakeCallback_lambda_52f20290 {
// Virtual table of the callback wrapper below (bnet::CallbackWrapper<...>::vftable).
extern "C" const void* bnet_CallbackWrapper_vftable_lambda_52f20290[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, ...>
// src: PDB 1.10.155
struct CallbackObject {
    const void* vtable;   // +0x000
    int64_t operationId;  // +0x008
    bool dataSet;         // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1ff];
    int64_t field448;     // +0x448
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_52f20290(CallbackObject* self, const int64_t* source) {
    VolLocal vl;
    self->operationId = -1;
    memset(&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_52f20290;
    self->field448 = *source;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_52f20290

// @f4 0x142614dd0
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_52f20290 {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *bnet_BaseCallback_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *bnet_CallbackWrapper_scalar_deleting_dtor_lambda_52f20290(UnkObject *object, unsigned char flags)
{
    object->vftable = &bnet_BaseCallback_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_52f20290

// @f4 0x142614e00
namespace ns_bnet_LogoutFlow_scalar_deleting_dtor {
void bnet_LogoutFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_LogoutFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_LogoutFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_LogoutFlow_scalar_deleting_dtor

// @f4 0x142616f10
namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_scalar_deleting_dtor {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackUnsignedInt64BnetHttpResponseInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackUnsignedInt64BnetHttpResponseInfo(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_scalar_deleting_dtor

// @f4 0x142616f40
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_ChunkedUploadFlow {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetChunkedUploadFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetChunkedUploadFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_ChunkedUploadFlow

// @f4 0x142616f70
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackUnsignedInt64BnetHttpResponseInfoBnetChunkedUploadFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackUnsignedInt64BnetHttpResponseInfoBnetChunkedUploadFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}

// @f4 0x142617020
namespace ns_bnet_ChunkedUploadFlow_scalar_deleting_dtor {
void bnet_ChunkedUploadFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_ChunkedUploadFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_ChunkedUploadFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_ChunkedUploadFlow_scalar_deleting_dtor

// @f4 0x142617050
namespace ns_bnet_UgcChunkUploadResult_scalar_deleting_dtor {
void bnet_UgcChunkUploadResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcChunkUploadResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcChunkUploadResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcChunkUploadResult_scalar_deleting_dtor

// @f4 0x14261bfb0
namespace ns_bnet_Callback_scalar_deleting_dtor_CdpFileInfoResult {
// src: PDB 1.10.155 ??_G?$Callback@V?$UniquePtr@VCdpFileInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z

void FreeDefaultAlignedAllocation(void* memory);

namespace bnet {

class CdpFileInfoResult;
class HttpResponseInfo;

// Holds one object and the release function that frees it.
template <class T>
class UniquePtr {
public:
    T* m_ptr;
    void (*m_release)(T*);

    ~UniquePtr() {
        if (m_release)
            m_release(m_ptr);
        m_ptr = 0;
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}

    static void operator delete(void* memory) { FreeDefaultAlignedAllocation(memory); }
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    UniquePtr<CdpFileInfoResult> m_result;

    virtual ~Callback() {}
};

}  // namespace bnet

template class bnet::Callback<bnet::UniquePtr<bnet::CdpFileInfoResult>, bnet::HttpResponseInfo>;
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_CdpFileInfoResult

// @f4 0x14261c020
namespace ns_bnet_Callback_scalar_deleting_dtor_CdpKeyResult {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class CdpKeyResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo>;

}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_CdpKeyResult

// @f4 0x14261c090
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_DownloadFlow {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetDownloadFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetDownloadFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_DownloadFlow

// @f4 0x14261c0c0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_CdpFileInfoResult {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_CdpFileInfoResult (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x14261c0c0)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *bnet_Callback_vftable_CdpFileInfoResult;
extern void *bnet_BaseCallback_vftable;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_CdpFileInfoResult(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_vftable_CdpFileInfoResult;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_CdpFileInfoResult

// @f4 0x14261c130
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_CdpKeyResult {
namespace bnet {

class CdpKeyResult;
class HttpResponseInfo;

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    T* ptr;                 // 0x00
    void (*deleter)(T*);    // 0x08
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    void* bnet_CallbackBind_scalar_deleting_dtor_CdpKeyResult(uint32_t flags);

    R m_data;                   // 0x18
};


}

// src: PC_PDB_2019 0x14261c130
template <class R, class A>
void* bnet::Callback<R, A>::bnet_CallbackBind_scalar_deleting_dtor_CdpKeyResult(uint32_t flags)
{
    this->Callback<R, A>::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}

namespace bnet {
template class Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo>;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_CdpKeyResult

// @f4 0x14261c1a0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_FileChunk_DownloadFlow {
// bnet_CallbackBind_scalar_deleting_dtor_FileChunk_DownloadFlow: scalar deleting destructor for bnet::Callback.  // src: reasoned

namespace bnet {

class FileChunk {};
class HttpResponseInfo {};

template<class T> class UniquePtr {
    T* m_ptr;
public:
    ~UniquePtr() {}
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template<class T, class U> class Callback : public BaseCallback {
    char m_pad[0x10];
    void* m_arg;
    void (*m_fn)(void*);
protected:
    virtual ~Callback();
};

} // namespace bnet

void FreeDefaultAlignedAllocation(void*);

template<class T, class U>
bnet::Callback<T, U>::~Callback()
{
    if (m_fn)
        m_fn(m_arg);
    m_arg = 0;
}

// Force instantiation of the concrete destructor
template bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo>::~Callback();
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_FileChunk_DownloadFlow

// @f4 0x14261c210
namespace ns_bnet_DownloadFlow_scalar_deleting_dtor {
void bnet_DownloadFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_DownloadFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_DownloadFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_DownloadFlow_scalar_deleting_dtor

// @f4 0x14261c240
namespace ns_bnet_FileChunk_scalar_deleting_dtor {
void __fastcall bnet_FileChunk_dtor(void *thisPtr);
void __fastcall operator_delete_BGSAIWorldLocation(void *ptr);

void *__fastcall bnet_FileChunk_scalar_deleting_dtor(void *thisPtr, int flags)
{
	bnet_FileChunk_dtor(thisPtr);
	if (flags & 1)
	{
		operator_delete_BGSAIWorldLocation(thisPtr);
	}
	return thisPtr;
}
}   // namespace ns_bnet_FileChunk_scalar_deleting_dtor

// @f4 0x14261f570
namespace ns_bnet_FileDownloader_scalar_deleting_dtor {
void bnet_FileDownloader_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_FileDownloader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_FileDownloader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_FileDownloader_scalar_deleting_dtor

// @f4 0x142622d90
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_UgcContent {
void bnet_impl_FixedVector_dtor_UgcContent(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_impl_FixedVector_scalar_deleting_dtor_UgcContent(void* apArg1, int apArg2)
{
    bnet_impl_FixedVector_dtor_UgcContent(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_UgcContent

// @f4 0x142622dc0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcPagedContentListResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcPagedContentListResult

// @f4 0x142622ec0
namespace ns_bnet_MediaImage_scalar_deleting_dtor {
void bnet_MediaImage_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_MediaImage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_MediaImage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_MediaImage_scalar_deleting_dtor

// @f4 0x142622ef0
namespace ns_bnet_MediaImageFile_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct bnet_MediaImageFile_scalar_deleting_dtor_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bnet_MediaImageFile_scalar_deleting_dtor_Struct* bnet_MediaImageFile_scalar_deleting_dtor(bnet_MediaImageFile_scalar_deleting_dtor_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(bnet_impl_detail_ToValue_ctor_helper_address);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_MediaImageFile_scalar_deleting_dtor

// @f4 0x142622f40
namespace ns_bnet_MediaLink_scalar_deleting_dtor {
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

uint64_t bnet_MediaLink_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (!(value181 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value181);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value521 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value521);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_BGSAIWorldLocation(arg1);
    }
    return arg1;
}
}   // namespace ns_bnet_MediaLink_scalar_deleting_dtor

// @f4 0x142622fe0
namespace ns_bnet_UgcBrowseRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcBrowseRequest_scalar_deleting_dtor

// @f4 0x142623060
namespace ns_bnet_UgcContent_scalar_deleting_dtor {
void bnet_UgcContent_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcContent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcContent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcContent_scalar_deleting_dtor

// @f4 0x142623090
namespace ns_bnet_UgcPagedContentListResult_scalar_deleting_dtor {
// VS2012 CRT aligned-allocation free (direct call, C++ mangled).
void FreeDefaultAlignedAllocation(void*);

// Stand-in (Q5 flagged until include/ has the class): object + release callback.
struct Cls {
    void* f00;              // +0x00 object handed to the callback
    void (*cb)(void*);      // +0x08 release callback (null checked)

    Cls* bnet_UgcPagedContentListResult_scalar_deleting_dtor(int flags);
};

Cls* Cls::bnet_UgcPagedContentListResult_scalar_deleting_dtor(int flags)
{
    if (cb) {
        cb(f00);
    }
    f00 = 0;
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace ns_bnet_UgcPagedContentListResult_scalar_deleting_dtor

// @f4 0x1426230d0
namespace ns_bnet_UgcReleaseNote_scalar_deleting_dtor {
void bnet_UgcReleaseNote_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcReleaseNote_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcReleaseNote_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcReleaseNote_scalar_deleting_dtor

// @f4 0x142624ad0
namespace ns_bnet_UgcArgLessRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcArgLessRequest_scalar_deleting_dtor

// @f4 0x142625e40
namespace ns_bnet_Count_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct bnet_MediaImageFile_scalar_deleting_dtor_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bnet_MediaImageFile_scalar_deleting_dtor_Struct* bnet_Count_scalar_deleting_dtor(bnet_MediaImageFile_scalar_deleting_dtor_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(bnet_impl_detail_ToValue_ctor_helper_address);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_Count_scalar_deleting_dtor

// @f4 0x142625e90
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_Count {
extern void bnet_impl_FixedVector_ClearStaticBuffer_Count(void*);
extern void std_vector_clear_Count(void*);
extern void std_vector_Tidy_Count(void*);

struct SBase {
    ~SBase() {
        std_vector_Tidy_Count(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            bnet_impl_FixedVector_ClearStaticBuffer_Count(this);
        } else {
            std_vector_clear_Count(this);
        }
        f18 = nullptr;
    }
};

void* bnet_impl_FixedVector_scalar_deleting_dtor_Count(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_Count

// @f4 0x142625ef0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Count {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Count

// @f4 0x142625f70
namespace ns_bnet_UgcCategoryCountRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcCategoryCountRequest_scalar_deleting_dtor

// @f4 0x1426281d0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcType {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcType

// @f4 0x142628250
namespace ns_bnet_UgcUploadRequest_scalar_deleting_dtor {
void bnet_UgcUploadRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcUploadRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcUploadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcUploadRequest_scalar_deleting_dtor

// @f4 0x142628280
namespace ns_bnet_UgcContentUploadRequest_scalar_deleting_dtor {
void bnet_UgcUploadRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcContentUploadRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcUploadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcContentUploadRequest_scalar_deleting_dtor

// @f4 0x142628e60
namespace ns_bnet_UgcImageUploadRequest_scalar_deleting_dtor {
void bnet_UgcUploadRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcImageUploadRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcUploadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcImageUploadRequest_scalar_deleting_dtor

// @f4 0x142628e90
namespace ns_bnet_BuildUrl_char {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace UploadImageFile
{
// src: PDB 1.10.155 0x142628e90
Url BuildUrl(const char* mediaId)
{
    Url url("/ugc-content/upload-image");
    bnet_Url_AppendQuery(&url, "media_id", mediaId);
    return url;
}
}
}
}   // namespace ns_bnet_BuildUrl_char

// @f4 0x142629040
namespace ns_bnet_UgcAddVideoRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcAddVideoRequest_scalar_deleting_dtor

// @f4 0x142629be0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UniquePtr_UgcContent {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UniquePtr_UgcContent

// @f4 0x142629c60
namespace ns_bnet_UgcContentRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcContentRequest_scalar_deleting_dtor

// @f4 0x14262a9e0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcUploadDetails {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcUploadDetails

// @f4 0x14262aa60
namespace ns_bnet_UgcContentUploadDetailsRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcContentUploadDetailsRequest_scalar_deleting_dtor

// @f4 0x14262aae0
namespace ns_bnet_UgcUploadDetails_scalar_deleting_dtor {
void bnet_UgcUploadDetails_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcUploadDetails_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcUploadDetails_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcUploadDetails_scalar_deleting_dtor

// @f4 0x14262cab0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcCreationResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

struct Member_14262cab0 {
    ~Member_14262cab0();   // 0x14260c2a0
};

struct Base_14262cab0 {
    virtual ~Base_14262cab0();   // 0x14260c030
};

struct HttpRequest_14262cab0 : public Base_14262cab0 {
    char unk08[0x215d0];
    Member_14262cab0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262cab0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262cab0(HttpRequest_14262cab0* p, unsigned int flags) {
    p->HttpRequest_14262cab0::~HttpRequest_14262cab0();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcCreationResult

// @f4 0x14262cb60
namespace ns_bnet_UgcCreationRequest_scalar_deleting_dtor {

struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};


struct HttpRequestLayout : HttpRequestBase {
    virtual ~HttpRequestLayout()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};

void* bnet_UgcCreationRequest_scalar_deleting_dtor(HttpRequestLayout* self, unsigned int flags)
{
    self->HttpRequestLayout::~HttpRequestLayout();
    if (flags & 1)
        operator delete(self);
    return self;
}

}   // namespace ns_bnet_UgcCreationRequest_scalar_deleting_dtor

// @f4 0x14262d300
void bnet_PlatformEnumToString();

void bnet_ToString_Platform(void)
{
    bnet_PlatformEnumToString();
    return;
}

// @f4 0x14262de20
namespace ns_bnet_UgcEditRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcEditRequest_scalar_deleting_dtor

// @f4 0x14262e290
namespace ns_bnet_UgcFlagRequest_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* p);
void bnet_impl_JsonBuilder_dtor(void* p);
void bnet_BaseHttpRequest_dtor(void* p);

namespace bnet_std {
struct void_t {};
}

namespace bnet {

class HttpResponseInfo {};

template <typename R, typename A>
class Callback {
public:
    void* pObj;
    void (*pDestroy)(void*);
};

class __declspec(novtable) HttpRequestBase {
public:
    virtual ~HttpRequestBase() {
        bnet_BaseHttpRequest_dtor(this);
    }
    uint8_t pad08[0x215d0];
};

class HttpRequestMember {
public:
    uint8_t data[0x1070];
    ~HttpRequestMember() {
        bnet_impl_JsonBuilder_dtor(this);
    }
};

template <typename CallbackT>
class HttpRequest : public HttpRequestBase {
public:
    HttpRequestMember member;
    CallbackT callback;

    virtual ~HttpRequest() {
        if (callback.pDestroy) {
            callback.pDestroy(callback.pObj);
        }
        callback.pObj = 0;
    }

    static void operator delete(void* p) {
        FreeDefaultAlignedAllocation(p);
    }
};

}  // namespace bnet

// src: RTTI (scalar deleting destructor of bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>>)
void* bnet_UgcFlagRequest_scalar_deleting_dtor(
    bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >* self,
    unsigned int flags) {
    self->bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::~HttpRequest();
    if (flags & 1) {
        bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::operator delete(self);
    }
    return self;
}
}   // namespace ns_bnet_UgcFlagRequest_scalar_deleting_dtor

// @f4 0x14262e6e0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcContent_25 {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcContent_25

// @f4 0x14262e760
namespace ns_bnet_UgcListContentRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcListContentRequest_scalar_deleting_dtor

// @f4 0x14262fc80
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcListCategoriesResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcListCategoriesResult

// @f4 0x14262fd00
namespace ns_bnet_UgcListCategoriesRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcListCategoriesRequest_scalar_deleting_dtor

// @f4 0x14262fd80
namespace ns_bnet_UgcListCategoriesResult_scalar_deleting_dtor {
// src: reasoned. Scalar deleting destructor of the Bethesda.net library's
// bnet::_impl::FixedVector<FixedString<64>, 40> (callee names from the PDB): empties the vector (dropping the static
// buffer when nothing is in use), destroys the std::vector base and frees the object when asked to.

void FreeDefaultAlignedAllocation(void* apMemory);   // operator delete
void std_vector_Tidy_FixedString_64(void* apVector);                  // std::vector<...>::_Tidy (shared COMDAT)

namespace std
{
    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector
    {
    public:
        ~vector() { std_vector_Tidy_FixedString_64(this); }

        bool empty() const { return _Myfirst == _Mylast; }
        void clear();

        T* _Myfirst;   // 00
        T* _Mylast;    // 08
        T* _Myend;     // 10
    };
}

namespace bnet
{
namespace _impl
{
    // src: PC_PDB_2019 (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    };

    // src: PC_PDB_2019 (bnet::_impl::FixedString<N, ?, ?, Alloc>, reduced)
    template <int N, int A, int B, class Alloc>
    class FixedString
    {
    };

    // src: PC_PDB_2019 (bnet::_impl::FixedVector<T, N, ?, Alloc>, reduced)
    template <class T, int N, int A, class Alloc>
    class FixedVector : public std::vector<T, Alloc>
    {
    public:
        ~FixedVector() { Clear(); }

        void Clear()
        {
            if (this->empty())
                ClearStaticBuffer();
            else
                this->clear();
            m_staticCount = 0;
        }

        FixedVector* bnet_UgcListCategoriesResult_scalar_deleting_dtor(unsigned int auiFlags)
        {
            FixedVector* self = this;
            self->~FixedVector();
            if (auiFlags & 1)
                FreeDefaultAlignedAllocation(self);
            return self;
        }

    private:
        void ClearStaticBuffer();

        unsigned __int64 m_staticCount;   // 18
    };

    typedef FixedString<64, 1, 1, StdAllocator<char> > FixedString64;
    template FixedVector<FixedString64, 40, 1, StdAllocator<FixedString64> >*
        FixedVector<FixedString64, 40, 1, StdAllocator<FixedString64> >::bnet_UgcListCategoriesResult_scalar_deleting_dtor(unsigned int);
}
}
}   // namespace ns_bnet_UgcListCategoriesResult_scalar_deleting_dtor

// @f4 0x142631f30
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_32_16 {
extern void bnet_impl_FixedVector_ClearStaticBuffer_32_16(void*);
extern void std_vector_clear_FixedString_32(void*);
extern void std_vector_Tidy_FixedString_32(void*);

struct SBase {
    ~SBase() {
        std_vector_Tidy_FixedString_32(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            bnet_impl_FixedVector_ClearStaticBuffer_32_16(this);
        } else {
            std_vector_clear_FixedString_32(this);
        }
        f18 = nullptr;
    }
};

void* bnet_impl_FixedVector_scalar_deleting_dtor_32_16(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_32_16

// @f4 0x142631f90
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_32_16 {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_32_16

// @f4 0x142632010
namespace ns_bnet_UgcListDlcRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcListDlcRequest_scalar_deleting_dtor

// @f4 0x1426323d0
namespace ns_bnet_BuildUrl_GlobalInfo {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class GlobalInfo;
}

const char* bnet_GlobalInfo_GetProduct(const bnet::GlobalInfo& info);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListDlcFile
{
// src: PDB 1.10.155 0x1426323d0
Url BuildUrl(const GlobalInfo& info)
{
    Url url("/ugc-static/list/dlc/");
    bnet_Url_AppendPath(&url, bnet_GlobalInfo_GetProduct(info));
    return url;
}
}
}
}   // namespace ns_bnet_BuildUrl_GlobalInfo

// @f4 0x142633da0
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_Platform {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* data;
    void* end;
    void* unk10;
    void* unk18;
};

extern "C" Cls* bnet_impl_FixedVector_scalar_deleting_dtor_Platform(Cls* self, uint32_t flags)
{
    void* p = self->data;
    if (p != self->end) {
        self->end = p;
    }
    self->unk18 = nullptr;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p);
        self->data = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_Platform

// @f4 0x142633e00
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Platform {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Platform

// @f4 0x142634440
namespace ns_bnet_PlatformStringToEnum {
extern int __fastcall bnet_impl_StringUtil_AsciiCaseCompare(const char* s1, const char* s2);
extern const char str_WINDOWS[];
extern const char str_LINUX[];
extern const char str_BNET[];
extern const char str_NINTENDONETWORK[];
extern const char str_ANDROID[];
extern const char str_XB1[];
extern const char str_PS4[];
extern const char str_GOOGLEPLAY[];
extern const char str_XBOXLIVE[];
extern const char str_PLAYSTATIONNETWORK[];
extern const char str_APPLEGAMECENTER[];
extern const char str_IOS[];

int64_t __fastcall bnet_PlatformStringToEnum(char* platformString)  // src: PDB 1.10.155 (bnet::PlatformStringToEnum)
{

    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_GOOGLEPLAY) == 0)  // "GOOGLEPLAY"
        return 0;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_XBOXLIVE) == 0)  // "XBOXLIVE"
        return 1;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_PLAYSTATIONNETWORK) == 0)  // "PLAYSTATIONNETWORK"
        return 2;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_WINDOWS) == 0)  // "WINDOWS"
        return 3;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_APPLEGAMECENTER) == 0)  // "APPLEGAMECENTER"
        return 4;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_LINUX) == 0)  // "LINUX"
        return 5;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_BNET) == 0)  // "BNET"
        return 6;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_NINTENDONETWORK) == 0)  // "NINTENDONETWORK"
        return 7;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_ANDROID) == 0)  // "ANDROID"
        return 0;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_XB1) == 0)  // "XB1"
        return 1;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_PS4) == 0)  // "PS4"
        return 2;
    if (bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_WINDOWS) == 0)  // "WINDOWS"
        return 3;
    int result = bnet_impl_StringUtil_AsciiCaseCompare(platformString, str_IOS) == 0 ? 4 : 8;  // "IOS"
    return result;
}
}   // namespace ns_bnet_PlatformStringToEnum

// @f4 0x142635cb0
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_128_8 {
extern void bnet_impl_FixedVector_ClearStaticBuffer_128_8(void*);
extern void std_vector_clear_FixedString_128(void*);
extern void std_vector_Tidy_FixedString_128(void*);

struct SBase {
    ~SBase() {
        std_vector_Tidy_FixedString_128(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            bnet_impl_FixedVector_ClearStaticBuffer_128_8(this);
        } else {
            std_vector_clear_FixedString_128(this);
        }
        f18 = nullptr;
    }
};

void* bnet_impl_FixedVector_scalar_deleting_dtor_128_8(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_128_8

// @f4 0x142635d10
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_128_8 {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_128_8

// @f4 0x142637780
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_UgcAuthor {
extern void bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor(void*);
extern void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear(void*);
extern void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy(void*);

struct SBase {
    ~SBase() {
        std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor(this);
        } else {
            std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear(this);
        }
        f18 = nullptr;
    }
};

void* bnet_impl_FixedVector_scalar_deleting_dtor_UgcAuthor(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_UgcAuthor

// @f4 0x1426377e0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcAuthor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcAuthor

// @f4 0x142637860
namespace ns_bnet_UgcAuthor_scalar_deleting_dtor {
// src: reasoned name -- destroys a three-pointer holder through a registered
// cleanup callback and optionally releases the holder's own storage.
void FreeDefaultAlignedAllocation(void* ptr);

typedef void (*CleanupFn)(void*);
extern CleanupFn bnet_impl_detail_ToValue_ctor_helper_address;

class Holder {
public:
    void* object;
    void* field08;
    void* field10;

    Holder* destroy(uint32_t flags);
};

Holder* Holder::destroy(uint32_t flags)
{
    if (this->object) {
        bnet_impl_detail_ToValue_ctor_helper_address(this->object);
        this->object = nullptr;
        this->field08 = nullptr;
        this->field10 = nullptr;
    }
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace ns_bnet_UgcAuthor_scalar_deleting_dtor

// @f4 0x1426378b0
namespace ns_bnet_UgcListFollowedAuthorRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcListFollowedAuthorRequest_scalar_deleting_dtor

// @f4 0x142638c20
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_UgcNotification {
void bnet_impl_FixedVector_dtor_UgcNotification(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_impl_FixedVector_scalar_deleting_dtor_UgcNotification(void* apArg1, int apArg2)
{
    bnet_impl_FixedVector_dtor_UgcNotification(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_UgcNotification

// @f4 0x142638c50
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcNotification {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcNotification

// @f4 0x142638cd0
namespace ns_bnet_UgcListNotificationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcListNotificationRequest_scalar_deleting_dtor

// @f4 0x142638d50
namespace ns_bnet_UgcNotification_scalar_deleting_dtor {
void bnet_UgcNotification_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcNotification_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcNotification_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcNotification_scalar_deleting_dtor

// @f4 0x14263b6f0
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_10_16 {
extern void bnet_impl_FixedVector_ClearStaticBuffer_10_16(void*);
extern void std_vector_clear_FixedString_10(void*);
extern void std_vector_Tidy_FixedString_10(void*);

struct SBase {
    ~SBase() {
        std_vector_Tidy_FixedString_10(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            bnet_impl_FixedVector_ClearStaticBuffer_10_16(this);
        } else {
            std_vector_clear_FixedString_10(this);
        }
        f18 = nullptr;
    }
};

void* bnet_impl_FixedVector_scalar_deleting_dtor_10_16(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_10_16

// @f4 0x14263b750
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_10_16 {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_10_16

// @f4 0x14263b7d0
namespace ns_bnet_UgcListBlacklistedRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcListBlacklistedRequest_scalar_deleting_dtor

// @f4 0x14263bc40
namespace ns_bnet_BuildUrl_GlobalInfo_Platform {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum Platform : int;
const char* PlatformEnumToString(Platform platform);
}

namespace bnet
{
class GlobalInfo;
}

const char* bnet_GlobalInfo_GetProduct(const bnet::GlobalInfo& info);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WorkshopBlacklistFile
{
// src: PDB 1.10.155 0x14263bc40
Url BuildUrl(const GlobalInfo& info, Platform platform)
{
    Url url("/ugc-workshop/blacklist");
    bnet_Url_AppendQuery(&url, "platform", PlatformEnumToString(platform));
    bnet_Url_AppendQuery(&url, "product", bnet_GlobalInfo_GetProduct(info));
    return url;
}
}
}
}   // namespace ns_bnet_BuildUrl_GlobalInfo_Platform

// @f4 0x14263cb70
namespace ns_bnet_UgcListFeaturedContentRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcListFeaturedContentRequest_scalar_deleting_dtor

// @f4 0x14263cdf0
namespace ns_bnet_BuildUrl_Ugc {
// Builds the featured-content URL for the given path: starts from the path,
// then appends the product, the platform (the requested browse platform when
// set, the current platform otherwise) and the two Creation Club flags as
// query parameters.

namespace bnet
{
    enum Platform
    {
        PlatformUnknown
    };

    const char* PlatformEnumToString(Platform platform);
}

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* path) { bnet_Url_ctor_char(path); }
    ~bnet_Url_dtor();

    void bnet_Url_ctor_char(const char* path); // bnet_Url_dtor constructor (src: PDB 1.10.155)
    void bnet_Url_AppendQuery(const char* key, const char* value); // AppendQuery (src: PDB 1.10.155)

private:
    char m_url[0xfc0];
    bool m_queryStarted;
    char m_querySeparator;
    uint8_t unknown0fc2[6];
};

class GlobalInfo
{
public:
    const char* bnet_GlobalInfo_GetProduct() const; // GetProduct (src: PDB 1.10.155)
};

struct OptionalPlatform
{
    bnet::Platform m_data;
    bool m_hasData;
};

// View of an OptionalPlatform whose data member refers to the original
// storage instead of copying the platform value.
struct OptionalPlatformRef
{
    const bnet::Platform& m_data;
    bool m_hasData;

    OptionalPlatformRef(const OptionalPlatform& other) : m_data(other.m_data), m_hasData(other.m_hasData) {}
};

struct FeaturedParams
{
    bool CreationClubMod;
    bool CreationClubStudioOwner;
    OptionalPlatform BrowsePlatform;
};

bnet::Platform bnet_GetCurrentPlatform(); // GetCurrentPlatform (src: PDB 1.10.155)

bnet_Url_dtor bnet_BuildUrl_Ugc(const GlobalInfo& info, const char* path, const FeaturedParams& params)
{
    bnet_Url_dtor url(path);
    url.bnet_Url_AppendQuery("product", info.bnet_GlobalInfo_GetProduct());

    bnet::Platform platform = bnet_GetCurrentPlatform();
    OptionalPlatformRef browsePlatform = params.BrowsePlatform;
    if (browsePlatform.m_hasData)
        platform = browsePlatform.m_data;

    url.bnet_Url_AppendQuery("platform", bnet::PlatformEnumToString(platform));
    url.bnet_Url_AppendQuery("cc_mods", params.CreationClubMod ? "true" : "false");
    url.bnet_Url_AppendQuery("cc_studio_owner", params.CreationClubStudioOwner ? "true" : "false");
    return url;
}
}   // namespace ns_bnet_BuildUrl_Ugc

// @f4 0x14263ced0
namespace ns_bnet_BuildUrl_GlobalInfo_char_Platform {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);
extern const char str_product[];
extern const char str_platform[];

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum Platform : int;
const char* PlatformEnumToString(Platform platform);
}

namespace bnet
{
class GlobalInfo;
}

const char* bnet_GlobalInfo_GetProduct(const bnet::GlobalInfo& info);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ProductPlatformFile
{
// src: PDB 1.10.155 0x14263ced0
Url BuildUrl(const GlobalInfo& info, const char* basePath, Platform platform)
{
    Url url(basePath);
    bnet_Url_AppendQuery(&url, str_product, bnet_GlobalInfo_GetProduct(info));
    bnet_Url_AppendQuery(&url, str_platform, PlatformEnumToString(platform));
    return url;
}
}
}
}   // namespace ns_bnet_BuildUrl_GlobalInfo_char_Platform

// @f4 0x14263d550
namespace ns_bnet_UgcListByEntitlementIdsRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcListByEntitlementIdsRequest_scalar_deleting_dtor

// @f4 0x14263dca0
namespace ns_bnet_UgcNotificationAcknowledgeRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcNotificationAcknowledgeRequest_scalar_deleting_dtor

// @f4 0x14263de40
namespace ns_bnet_UgcPreviewUploadRequest_scalar_deleting_dtor {
void bnet_UgcUploadRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcPreviewUploadRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcUploadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcPreviewUploadRequest_scalar_deleting_dtor

// @f4 0x14263df60
namespace ns_bnet_UgcQueryRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcQueryRequest_scalar_deleting_dtor

// @f4 0x14263e1d0
namespace ns_bnet_UgcRateRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcRateRequest_scalar_deleting_dtor

// @f4 0x14263ea00
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcReleaseNote {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UgcReleaseNote

// @f4 0x14263ea80
namespace ns_bnet_UgcAddReleaseNoteRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcAddReleaseNoteRequest_scalar_deleting_dtor

// @f4 0x14263f710
namespace ns_bnet_UgcUpdateReleaseNoteRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcUpdateReleaseNoteRequest_scalar_deleting_dtor

// @f4 0x14263f990
namespace ns_bnet_UgcRemoveReleaseNoteRequest_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* a_ptr);

namespace bnet_std { struct void_t {}; }

namespace bnet
{
	class HttpResponseInfo;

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

	template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace ns_bnet_UgcRemoveReleaseNoteRequest_scalar_deleting_dtor

// @f4 0x1426427b0
namespace ns_bnet_Job_scalar_deleting_dtor {
extern const void* const bnet_Job_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI bnetJob; REASONED destroys the object and conditionally releases its storage.
void* DeletebnetJob(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_Job_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_Job_scalar_deleting_dtor

// @f4 0x142643780
namespace ns_bnet_AcquirableFreeLessHeap_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

namespace bnet {
struct IHeap {
    virtual void slot0();
    virtual void slot1();
    virtual ~IHeap() {}
};

struct FreeLessHeap : IHeap {
    void* backing;
    virtual ~FreeLessHeap() { bnet_impl_detail_ToValue_ctor_helper(backing); }
};

// src: RTTI
struct __declspec(novtable) AcquirableFreeLessHeap : IHeap {
    FreeLessHeap heap;
    virtual ~AcquirableFreeLessHeap() {}
    AcquirableFreeLessHeap* bnet_AcquirableFreeLessHeap_scalar_deleting_dtor(uint32_t flags);
};
}

bnet::AcquirableFreeLessHeap* bnet::AcquirableFreeLessHeap::bnet_AcquirableFreeLessHeap_scalar_deleting_dtor(uint32_t flags)
{
    this->AcquirableFreeLessHeap::~AcquirableFreeLessHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_bnet_AcquirableFreeLessHeap_scalar_deleting_dtor

// @f4 0x1426437f0
namespace ns_bnet_FreeLessHeap_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

namespace bnet {
struct IHeap {
    virtual void slot0();
    virtual void slot1();
    virtual ~IHeap() {}
};

struct FreeLessHeap : IHeap {
    void* backing;
    virtual ~FreeLessHeap() { bnet_impl_detail_ToValue_ctor_helper(backing); }
    FreeLessHeap* bnet_FreeLessHeap_scalar_deleting_dtor(uint32_t flags);
};
}

bnet::FreeLessHeap* bnet::FreeLessHeap::bnet_FreeLessHeap_scalar_deleting_dtor(uint32_t flags)
{
    this->FreeLessHeap::~FreeLessHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_bnet_FreeLessHeap_scalar_deleting_dtor

// @f4 0x142645d80
namespace ns_bnet_operator_ne {
// An optional 32-bit value.
struct bnet_operator_ne_Optional
{
    uint32_t value;   // 0x00
    bool     engaged; // 0x04
};

// Reasoned: whether a value differs from an optional (an empty optional differs from everything).
bool bnet_operator_ne(const uint32_t* value, const bnet_operator_ne_Optional* optional)
{
    if (optional->engaged)
        return *value != optional->value;
    return true;
}
}   // namespace ns_bnet_operator_ne

// @f4 0x142646760
namespace ns_bnet_NetworkLoop_scalar_deleting_dtor {
void bnet_NetworkLoop_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_NetworkLoop_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_NetworkLoop_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_NetworkLoop_scalar_deleting_dtor

// @f4 0x142649d60
void bnet_CallbackWrapper_ctor_4(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 bnet_MakeCallback_lambda_588386b9(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	bnet_CallbackWrapper_ctor_4(auiArg0, auiArg1, auiArg2, auiArg3, 0);
	return auiArg0;
}

// @f4 0x14264a5f0
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_588386b9 {
// src: placeholder name bnet_CallbackWrapper_scalar_deleting_dtor_lambda_588386b9 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackWrapper_scalar_deleting_dtor_lambda_588386b9(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_588386b9

// @f4 0x14264a650
namespace ns_bnet_UserProcessor_scalar_deleting_dtor {
void bnet_UserProcessor_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UserProcessor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UserProcessor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UserProcessor_scalar_deleting_dtor

// @f4 0x14264c060
namespace ns_bnet_GetWeakUser {
std::weak_ptr<int> bnet_GetWeakUser(const std::weak_ptr<int>& other)
{
    return other;
}
}   // namespace ns_bnet_GetWeakUser

// @f4 0x14264c610
namespace ns_bnet_SessionAuthTypeStringToEnum {
int bnet_impl_StringUtil_AsciiCaseCompare(const char* name, const char* candidate);

namespace bnet
{
    // enumerator names are reasoned from the strings; the PDB has only the enum name
    enum SessionAuthType
    {
        SessionAuthType_Basic = 0,
        SessionAuthType_Anonymous = 1,
        SessionAuthType_LegalDocs = 2
    };

    struct NullOptT {};

    // class and method names from PDB 1.10.155 symbols
    namespace detail
    {
        template <class T>
        class Optional
        {
        public:
            Optional(NullOptT) : hasData(false) {}
            Optional(const T& a_value) : hasData(true) { new (&data) T(a_value); }  // Q14: placement new gives the flag-then-value store order
            ~Optional() { DestroyData(); }
            bool HasData() const { return hasData; }

        private:
            void DestroyData() { hasData = false; }

            T data;
            bool hasData;
        };
    }

    template <class T, int N>
    class Optional : public detail::Optional<T>
    {
    public:
        Optional(NullOptT a_null) : detail::Optional<T>(a_null) {}
        Optional(const T& a_value) : detail::Optional<T>(a_value) {}
    };

    Optional<SessionAuthType, 1> SessionAuthTypeStringToEnum(const char* name);
}

// src: PDB 1.10.155 symbol bnet::SessionAuthTypeStringToEnum
bnet::Optional<bnet::SessionAuthType, 1> bnet::SessionAuthTypeStringToEnum(const char* name)
{
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "basic") == 0)
        return SessionAuthType_Basic;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "anonymous") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "anonymous-account") == 0)
        return SessionAuthType_Anonymous;
    if (bnet_impl_StringUtil_AsciiCaseCompare(name, "legal documents") == 0 || bnet_impl_StringUtil_AsciiCaseCompare(name, "legal-docs") == 0)
        return SessionAuthType_LegalDocs;
    return NullOptT();
}
}   // namespace ns_bnet_SessionAuthTypeStringToEnum

// @f4 0x14264ca30
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_bool {
// HttpRequest vftable installed while the base subobjects are destroyed.  // src: PDB 1.10.155
extern const unsigned char bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_vftable[];

extern "C" {
// MemoryManager deallocation used by the deleting destructor path.
void operator_delete_BGSAIWorldLocation(void* block);
// bnet::BaseHttpRequest::~BaseHttpRequest  // src: PDB 1.10.155
void bnet_BaseHttpRequest_dtor(void* self);
// bnet::_impl::JsonBuilder::~JsonBuilder  // src: PDB 1.10.155
void bnet_impl_JsonBuilder_dtor(void* self);
}

// bnet::HttpRequest<bnet::Callback<bool,bnet::HttpResponseInfo>> layout.  // src: PDB 1.10.155
struct HttpRequest {
    const unsigned char* vftable;                       // 0x0000
    char pad0[0x215d8 - 0x08];                          // 0x0008
    char jsonBuilder[0x22648 - 0x215d8];                // 0x215d8
    void* callbackArgument;                             // 0x22648
    void* callbackFunction;                             // 0x22650
};

// bnet::HttpRequest<bnet::Callback<bool,bnet::HttpResponseInfo>>::`scalar deleting destructor'  // src: PDB 1.10.155
HttpRequest* bnet_HttpRequest_scalar_deleting_dtor_bool(HttpRequest* self, int flags)
{
    try {
        self->vftable = bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_vftable;

        void (*callback)(void*) = (void (*)(void*))self->callbackFunction;
        if (callback != nullptr)
            callback(self->callbackArgument);
        self->callbackArgument = nullptr;

        bnet_impl_JsonBuilder_dtor(&self->jsonBuilder);
        __nop();
        bnet_BaseHttpRequest_dtor(self);

        if ((flags & 1) != 0)
            operator_delete_BGSAIWorldLocation(self);

        return self;
    } catch (...) {
        operator_delete_BGSAIWorldLocation(self);
        throw;
    }
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_bool

// @f4 0x14264cab0
namespace ns_bnet_AcceptLegalDocumentsRequest_scalar_deleting_dtor {
namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        ~HttpRequestBase_bnet_BaseHttpRequest_dtor();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_bnet_impl_JsonBuilder_dtor
    {
    public:
        ~Buffer_bnet_impl_JsonBuilder_dtor();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        virtual ~HttpRequest();
        void* bnet_AcceptLegalDocumentsRequest_scalar_deleting_dtor(uint32_t flags);

        Buffer_bnet_impl_JsonBuilder_dtor buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template <typename T>
    void* HttpRequest<T>::bnet_AcceptLegalDocumentsRequest_scalar_deleting_dtor(uint32_t flags)
    {
        this->HttpRequest<T>::~HttpRequest();
        if (flags & 1)
            operator delete(this);
        return this;
    }

    template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace ns_bnet_AcceptLegalDocumentsRequest_scalar_deleting_dtor

// @f4 0x14264ef50
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_ListLegalDocumentsFlow {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetListLegalDocumentsFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetListLegalDocumentsFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264eff0
namespace ns_bnet_ListLegalDocumentsFlow_scalar_deleting_dtor {
void bnet_ListLegalDocumentsFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_ListLegalDocumentsFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_ListLegalDocumentsFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_ListLegalDocumentsFlow_scalar_deleting_dtor

// @f4 0x142650720
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_AccountLinkingResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_AccountLinkingResult

// @f4 0x1426507a0
namespace ns_bnet_AccountLinkingRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_AccountLinkingRequest_scalar_deleting_dtor

// @f4 0x142650820
namespace ns_bnet_AccountLinkingResult_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* allocation);
void operator_delete_BGSAIWorldLocation(void* allocation);

struct Buffer
{
    void* storage;
    size_t size;
    size_t capacity;

    void Release()
    {
        if (storage)
        {
            bnet_impl_detail_ToValue_ctor_helper(storage);
            storage = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Workspace
{
    Buffer primary;
    uint8_t workspaceState[0x460];
    Buffer scratch;

    Workspace* bnet_AccountLinkingResult_scalar_deleting_dtor(uint32_t deletionFlags);
};

Workspace* Workspace::bnet_AccountLinkingResult_scalar_deleting_dtor(uint32_t deletionFlags)
{
    scratch.Release();
    primary.Release();
    if (deletionFlags & 1)
        operator_delete_BGSAIWorldLocation(this);
    return this;
}
}   // namespace ns_bnet_AccountLinkingResult_scalar_deleting_dtor

// @f4 0x142652d40
namespace ns_bnet_Callback_scalar_deleting_dtor_BeamUserData {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class BeamUserData;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<BeamUserData>, HttpResponseInfo>;

}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_BeamUserData

// @f4 0x142652db0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_LegalDocument_AccountQuickCreateFlow {
// bnet_CallbackBind_scalar_deleting_dtor_FixedVector_AccountQuickCreateFlow  // src: reasoned

void FreeDefaultAlignedAllocation(void*);

namespace bnet {

class LegalDocument {};

namespace _impl {
template<class T> class StdAllocator {};
template<class T, int N, int M, class A> class FixedVector {};
}

template<class T> class UniquePtr {
    T* p;
public:
    ~UniquePtr();
};

class HttpResponseInfo {};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template<class T, class U> class Callback : public BaseCallback {
    void* m_pad0;
    void* m_pad1;
    void* m_arg;
    void (*m_fn)(void*);
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
private:
    virtual ~Callback() {
        if (m_fn) m_fn(m_arg);
        m_arg = 0;
    }
};

} // namespace bnet

template class bnet::Callback<
    bnet::UniquePtr< bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >,
    bnet::HttpResponseInfo>;
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_LegalDocument_AccountQuickCreateFlow

// @f4 0x142652e20
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BeamUserData {
namespace bnet
{
    class BaseCallback
    {
    public:
        virtual ~BaseCallback() {}
    };

    class BeamUserData;
    class HttpResponseInfo;

    template <class T>
    class UniquePtr
    {
    };

    template <class R, class A>
    class Callback : public BaseCallback
    {
    public:
        virtual ~Callback()
        {
            if (m_cleanup)
                m_cleanup(m_object);
            m_object = 0;
        }

        void* bnet_CallbackBind_scalar_deleting_dtor_BeamUserData(uint32_t flags);

        char pad08[0x10];
        void* m_object;                 // 0x18
        void (*m_cleanup)(void*);       // 0x20
    };

    typedef Callback<UniquePtr<BeamUserData>, HttpResponseInfo> BeamCallback;
}

void* bnet::BeamCallback::bnet_CallbackBind_scalar_deleting_dtor_BeamUserData(uint32_t flags)
{
    this->Callback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BeamUserData

// @f4 0x142652e90
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_LegalDocument {
void bnet_impl_FixedVector_dtor_LegalDocument(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_impl_FixedVector_scalar_deleting_dtor_LegalDocument(void* apArg1, int apArg2)
{
    bnet_impl_FixedVector_dtor_LegalDocument(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_LegalDocument

// @f4 0x142652ec0
namespace ns_bnet_AccountQuickCreateFlow_scalar_deleting_dtor {
void bnet_AccountQuickCreateFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_AccountQuickCreateFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AccountQuickCreateFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_AccountQuickCreateFlow_scalar_deleting_dtor

// @f4 0x142652f60
namespace ns_bnet_LegalDocument_scalar_deleting_dtor {
void bnet_LegalDocument_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_LegalDocument_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_LegalDocument_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_LegalDocument_scalar_deleting_dtor

// @f4 0x142653de0
namespace ns_bnet_MakeCallback_AnonymousAuthenticationFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_AnonymousAuthenticationFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_AnonymousAuthenticationFlow;
    }
};

CallbackBind bnet_MakeCallback_AnonymousAuthenticationFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_AnonymousAuthenticationFlow

// @f4 0x142654500
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_AnonymousAuthenticationFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_AnonymousAuthenticationFlow (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_AnonymousAuthenticationFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_AnonymousAuthenticationFlow

// @f4 0x142654560
namespace ns_bnet_AnonymousAuthenticationFlow_scalar_deleting_dtor {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_AnonymousAuthenticationFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_AnonymousAuthenticationFlow_scalar_deleting_dtor

// @f4 0x142654ef0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAnonymousCreateFlow {
// `scalar deleting destructor' of bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>
// (written out by hand: the compiler-generated one cannot be named per address).
void FreeDefaultAlignedAllocation(void* p); // operator delete
void bnet_SessionAuthResult_dtor(void* self);             // destroys the stored result

namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

struct CallbackResult
{
    ~CallbackResult() { bnet_SessionAuthResult_dtor(this); }
    void* data[2];
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackResult result;
};

}

void* bnet_CallbackBind_scalar_deleting_dtor_SessionAnonymousCreateFlow(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* p, unsigned int flags)
{
    p->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAnonymousCreateFlow

// @f4 0x142654f50
namespace ns_bnet_SessionAnonymousCreateFlow_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void* allocation);

namespace bnet {
class AuthenticationFlow {
public:
    void bnet_AuthenticationFlow_dtor();
    AuthenticationFlow* bnet_SessionAnonymousCreateFlow_scalar_deleting_dtor(uint32_t deleteFlags);
};

AuthenticationFlow* AuthenticationFlow::bnet_SessionAnonymousCreateFlow_scalar_deleting_dtor(uint32_t deleteFlags)
{
    bnet_AuthenticationFlow_dtor();
    if (deleteFlags & 1) {
        operator_delete_BGSAIWorldLocation(this);
    }
    return this;
}
}
}   // namespace ns_bnet_SessionAnonymousCreateFlow_scalar_deleting_dtor

// @f4 0x142655960
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionQuickCreateFlow {
// `scalar deleting destructor' of bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>
// (written out by hand: the compiler-generated one cannot be named per address).
void FreeDefaultAlignedAllocation(void* p); // operator delete
void bnet_SessionAuthResult_dtor(void* self);             // destroys the stored result

namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

struct CallbackResult
{
    ~CallbackResult() { bnet_SessionAuthResult_dtor(this); }
    void* data[2];
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackResult result;
};

}

void* bnet_CallbackBind_scalar_deleting_dtor_SessionQuickCreateFlow(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* p, unsigned int flags)
{
    p->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionQuickCreateFlow

// @f4 0x1426559c0
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_SessionQuickCreateFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142655cd0
namespace ns_bnet_AccountDeletionRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_AccountDeletionRequest_scalar_deleting_dtor

// @f4 0x142655f90
namespace ns_bnet_AddFingerprintRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_AddFingerprintRequest_scalar_deleting_dtor

// @f4 0x142656260
namespace ns_bnet_IsAccountLinkableRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_IsAccountLinkableRequest_scalar_deleting_dtor

// @f4 0x142656880
namespace ns_bnet_MakeCallback_UserCredentialsAuthenticationFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_UserCredentialsAuthenticationFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_SessionAuthResult_UserCredentialsAuthenticationFlow;
    }
};

CallbackBind bnet_MakeCallback_UserCredentialsAuthenticationFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_UserCredentialsAuthenticationFlow

// @f4 0x142657830
namespace ns_bnet_Callback_scalar_deleting_dtor_BeamAuthResult {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class BeamAuthResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo>;

}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_BeamAuthResult

// @f4 0x1426578a0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_UserCredentialsAuthenticationFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_UserCredentialsAuthenticationFlow (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426578a0)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *bnet_Callback_vftable_BeamAuthResult;
extern void *bnet_BaseCallback_vftable;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_UserCredentialsAuthenticationFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_vftable_BeamAuthResult;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657910
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult_UserCredentialsAuthenticationFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult_UserCredentialsAuthenticationFlow (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult_UserCredentialsAuthenticationFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142657970
namespace ns_bnet_UserCredentialsAuthenticationFlow_scalar_deleting_dtor {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UserCredentialsAuthenticationFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UserCredentialsAuthenticationFlow_scalar_deleting_dtor

// @f4 0x1426582c0
namespace ns_bnet_MakeCallback_bnet_std_ExternalAuthenticationFlow {
namespace bnet_std
{
	struct void_t
	{
	};
}

namespace bnet
{
	class BaseCallback
	{
	public:
		virtual ~BaseCallback() {}
	};

	template <unsigned N>
	class FixedString
	{
	public:
		FixedString() : length(0) { buffer[0] = 0; }

		unsigned long long length;  // 00
		char buffer[N];             // 08
	};

	class HttpResponseInfo
	{
	public:
		HttpResponseInfo() : body(0), statusCode(-1) {}

		void* body;                 // 00
		long long statusCode;       // 08
		void* unk10;                // 10
		FixedString<0x200> url;     // 18
		void* unk220;               // 220
		FixedString<0x200> error;   // 228
	};

	template <class R, class A>
	class Callback : public BaseCallback
	{
	public:
		Callback() : code(-1), done(false) {}

		virtual void Invoke() = 0;

		long long code;             // 08
		bool done;                  // 10
		R result;                   // 11
		A info;                     // 18
	};

	class ExternalAuthenticationFlow;

	template <class C, class T>
	class CallbackBind : public C
	{
	public:
		typedef void (T::*Method)(long long, bool*, void*, void*);

		CallbackBind(T* a_object, Method a_method) : object(a_object), method(a_method) {}

		virtual void Invoke();

		T* object;                  // 448
		Method method;              // 450
	};

	class __multiple_inheritance ExternalAuthenticationFlow;
}

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> ExternalAuthenticationFlowCallback;

// Builds the bound HTTP-response callback for ExternalAuthenticationFlow and returns it by value
// (the caller's return slot is constructed in place; the dead [rsp] dword is its constructed flag).
ExternalAuthenticationFlowCallback bnet_MakeCallback_bnet_std_ExternalAuthenticationFlow(bnet::ExternalAuthenticationFlow* a_object, ExternalAuthenticationFlowCallback::Method a_method)
{
	return ExternalAuthenticationFlowCallback(a_object, a_method);
}
}   // namespace ns_bnet_MakeCallback_bnet_std_ExternalAuthenticationFlow

// @f4 0x142658320
namespace ns_bnet_MakeCallback_SessionAuthResult_ExternalAuthenticationFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_ExternalAuthenticationFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_SessionAuthResult_ExternalAuthenticationFlow;
    }
};

CallbackBind bnet_MakeCallback_SessionAuthResult_ExternalAuthenticationFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x142659910
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_ExternalAuthenticationFlow {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetExternalAuthenticationFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetExternalAuthenticationFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_ExternalAuthenticationFlow

// @f4 0x142659940
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_ExternalAuthenticationFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_ExternalAuthenticationFlow (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x142659940)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *bnet_Callback_vftable_BeamAuthResult;
extern void *bnet_BaseCallback_vftable;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_ExternalAuthenticationFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_vftable_BeamAuthResult;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x1426599b0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult_ExternalAuthenticationFlow {
extern void bnet_SessionAuthResult_dtor(void*);

namespace bnet {

class SessionAuthResult {};
class HttpResponseInfo {};

struct CallbackMember {
    ~CallbackMember() {
        bnet_SessionAuthResult_dtor(this);
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template <typename TResult, typename TResponse>
class Callback : public BaseCallback {
public:
    uint64_t m_unk08;
    uint64_t m_unk10;
    CallbackMember m_member;

    virtual ~Callback() {}
};

} // namespace bnet

void* bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult_ExternalAuthenticationFlow(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* obj, unsigned int flags) {
    obj->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1) {
        ::operator delete(obj);
    }
    return obj;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x14265a340
namespace ns_bnet_MakeCallback_GameCodeAuthenticationFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameCodeAuthenticationFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_GameCodeAuthenticationFlow;
    }
};

CallbackBind bnet_MakeCallback_GameCodeAuthenticationFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_GameCodeAuthenticationFlow

// @f4 0x14265aa20
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameCodeAuthenticationFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_GameCodeAuthenticationFlow (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_GameCodeAuthenticationFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameCodeAuthenticationFlow

// @f4 0x14265aa80
namespace ns_bnet_GameCodeAuthenticationFlow_scalar_deleting_dtor {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_GameCodeAuthenticationFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_GameCodeAuthenticationFlow_scalar_deleting_dtor

// @f4 0x14265c1d0
namespace ns_bnet_Callback_scalar_deleting_dtor_UpgradeTokenResult {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class UpgradeTokenResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<UpgradeTokenResult>, HttpResponseInfo>;

}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_UpgradeTokenResult

// @f4 0x14265c240
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_UnlinkAccountFlow {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUnlinkAccountFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUnlinkAccountFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_UnlinkAccountFlow

// @f4 0x14265c270
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UpgradeTokenResult {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_UpgradeTokenResult (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x14265c270)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *bnet_Callback_vftable_UpgradeTokenResult;
extern void *bnet_BaseCallback_vftable;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_UpgradeTokenResult(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_vftable_UpgradeTokenResult;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UpgradeTokenResult

// @f4 0x14265c2e0
namespace ns_bnet_UnlinkAccountFlow_scalar_deleting_dtor {
void bnet_UnlinkAccountFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UnlinkAccountFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UnlinkAccountFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UnlinkAccountFlow_scalar_deleting_dtor

// @f4 0x14265cca0
namespace ns_bnet_UsernameValidationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UsernameValidationRequest_scalar_deleting_dtor

// @f4 0x14265d160
namespace ns_bnet_VerifyFingerprintRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_VerifyFingerprintRequest_scalar_deleting_dtor

// @f4 0x14265d460
namespace ns_bnet_VerifyLinkRequest_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* a_ptr);

namespace bnet_std { struct void_t {}; }

namespace bnet
{
	class HttpResponseInfo;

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

	template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace ns_bnet_VerifyLinkRequest_scalar_deleting_dtor

// @f4 0x14265def0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_TwitchAccountInfoResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_TwitchAccountInfoResult

// @f4 0x14265df70
namespace ns_bnet_TwitchAccountInfoRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_TwitchAccountInfoRequest_scalar_deleting_dtor

// @f4 0x14265dff0
namespace ns_bnet_TwitchAccountInfoResult_scalar_deleting_dtor {
void bnet_TwitchAccountInfoResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_TwitchAccountInfoResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_TwitchAccountInfoResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_TwitchAccountInfoResult_scalar_deleting_dtor

// @f4 0x14265e830
namespace ns_bnet_CheckEmailRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_CheckEmailRequest_scalar_deleting_dtor

// @f4 0x14265e9f0
namespace ns_bnet_BuildUrl_char_2 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CheckEmailFile
{
// src: PDB 1.10.155 0x14265e9f0
Url BuildUrl(const char* email)
{
    Url url("/accounts/check_email");
    bnet_Url_AppendPath(&url, email);
    return url;
}
}
}
}   // namespace ns_bnet_BuildUrl_char_2

// @f4 0x14265ec70
namespace ns_bnet_RecoverPasswordRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_RecoverPasswordRequest_scalar_deleting_dtor

// @f4 0x14265ecf0
namespace ns_bnet_RecoverUsernameRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_RecoverUsernameRequest_scalar_deleting_dtor

// @f4 0x14265f020
namespace ns_bnet_ResendVerificationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_ResendVerificationRequest_scalar_deleting_dtor

// @f4 0x14265f1c0
namespace ns_bnet_BuildUrl_char_3 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ResendVerification
{
// src: PDB 1.10.155 0x14265f1c0
Url BuildUrl(const char* account)
{
    Url url("/accounts/resend_verification");
    bnet_Url_AppendPath(&url, account);
    return url;
}
}
}
}   // namespace ns_bnet_BuildUrl_char_3

// @f4 0x14265f9d0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_SessionValidateResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_SessionValidateResult

// @f4 0x14265fad0
namespace ns_bnet_SessionValidateResult_scalar_deleting_dtor {
void bnet_SessionValidateResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_SessionValidateResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_SessionValidateResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_SessionValidateResult_scalar_deleting_dtor

// @f4 0x142660830
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_AccountInfoResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_AccountInfoResult

// @f4 0x1426608b0
namespace ns_bnet_AccountInfoRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_AccountInfoRequest_scalar_deleting_dtor

// @f4 0x142660930
namespace ns_bnet_AccountInfoResult_scalar_deleting_dtor {
void bnet_AccountInfoResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_AccountInfoResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AccountInfoResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_AccountInfoResult_scalar_deleting_dtor

// @f4 0x142661280
namespace ns_bnet_MakeCallback_ExternalAccountInfo {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet
{
class ExternalAccountInfo {};

namespace _impl
{
template <class T>
class StdAllocator {};

template <class T, int N, int M, class Alloc>
class FixedVector {};
}

template <class T>
class UniquePtr {};

class HttpResponseInfo {};
class RetrieveExternalAccountJob {};

struct MethodPtr
{
    char raw[16];
};

class FixedString512
{
public:
    void* pHeap;          // +0x000
    bool  bSet;           // +0x008
    char  szBuf[0x1ff];   // +0x009

    FixedString512() : pHeap(0), bSet(false) {}
};

// no virtuals: the error fields live in their own base
class CallbackState
{
public:
    int64_t m_errorCode;  // +0x030
    int64_t m_unk38;      // +0x038

    CallbackState() : m_errorCode(-1) {}
};

class CallbackCore
{
public:
    virtual ~CallbackCore();

    int64_t m_requestId;  // +0x008
    bool    m_hasResult;  // +0x010
    void*   m_ptr18;      // +0x018
    void*   m_ptr20;      // +0x020
    void*   m_ptr28;      // +0x028

    CallbackCore()
        : m_requestId(-1)
        , m_hasResult(false)
        , m_ptr18(0)
        , m_ptr20(0)
        , m_ptr28(0)
    {
    }
};

template <class TResult, class TInfo>
class Callback : public CallbackCore, public CallbackState
{
public:
    FixedString512 m_str1;   // +0x040
    char           m_pad248[8]; // +0x248
    FixedString512 m_str2;   // +0x250
};

template <class TCallback, class TOwner>
class CallbackBind : public TCallback
{
public:
    TOwner*   m_owner;    // +0x458
    MethodPtr m_method;   // +0x460

    CallbackBind(TOwner* apOwner, MethodPtr aMethod)
        : m_method(aMethod)
    {
        m_owner = apOwner;
    }

    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<
    bnet::Callback<
        bnet::UniquePtr<bnet::ExternalAccountInfo>,
        bnet::HttpResponseInfo>,
    bnet::RetrieveExternalAccountJob>
    AuthLegalDocsCallbackBind;

// src: RTTI (bnet::CallbackBind for AuthenticationFlow)
AuthLegalDocsCallbackBind bnet_MakeCallback_ExternalAccountInfo(bnet::RetrieveExternalAccountJob* apOwner, bnet::MethodPtr aMethod)
{
    return AuthLegalDocsCallbackBind(apOwner, aMethod);
}
}   // namespace ns_bnet_MakeCallback_ExternalAccountInfo

// @f4 0x142661f20
namespace ns_bnet_BaseCallbackJob_scalar_deleting_dtor {
void bnet_BaseCallbackJob_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_BaseCallbackJob_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_BaseCallbackJob_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_BaseCallbackJob_scalar_deleting_dtor

// @f4 0x142661f50
namespace ns_bnet_Callback_scalar_deleting_dtor_ExternalAccountInfo {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class ExternalAccountInfo;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>;

}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_ExternalAccountInfo

// @f4 0x142661fc0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_ExternalAccountInfo {
namespace bnet {

class ExternalAccountInfo;
class HttpResponseInfo;
class RetrieveExternalAccountJob;
template <class T> class UniquePtr {};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    char pad08[0x10];
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback()
    {
        if (cleanup)
            cleanup(context);
        context = 0;
    }
    void* context;           // 0x18
    void (*cleanup)(void*);  // 0x20
    char pad28[0x420];
};

template <class C, class T>
class CallbackBind : public C
{
public:
    virtual ~CallbackBind() {}
    void* bnet_CallbackBind_scalar_deleting_dtor_ExternalAccountInfo(unsigned int flags);
    void* object;
};

template <class C, class T>
void* CallbackBind<C, T>::bnet_CallbackBind_scalar_deleting_dtor_ExternalAccountInfo(unsigned int flags)
{
    this->CallbackBind::~CallbackBind();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class CallbackBind<Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, RetrieveExternalAccountJob>;

}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_ExternalAccountInfo

// @f4 0x142662030
namespace ns_bnet_CallbackSequence_scalar_deleting_dtor {
void bnet_BaseCallbackJob_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_CallbackSequence_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_BaseCallbackJob_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_CallbackSequence_scalar_deleting_dtor

// @f4 0x142662060
namespace ns_bnet_RetrieveExternalAccountJob_scalar_deleting_dtor {
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_BaseCallbackJob_dtor(void*);
struct RootStorage {  unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; ~RootStorage(){bnet_BaseCallbackJob_dtor(this);} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(this); }
};
struct Record:public RootStorage { ObservableStorage operation; };
extern void FreeDefaultAlignedAllocation(void*);
// src: RTTI RetrieveExternalAccountJob deleting destructor, 0x142662060
void* bnet_RetrieveExternalAccountJob_scalar_deleting_dtor(Record* object,unsigned int flags){object->~Record();if(flags&1)FreeDefaultAlignedAllocation(object);return object;}
}   // namespace ns_bnet_RetrieveExternalAccountJob_scalar_deleting_dtor

// @f4 0x1426658d0
namespace ns_bnet_operator_lt {
// src: PC_PDB_2019 0x1426658d0 (declaration types; members are read and written at byte offsets)

int bnet_impl_StringUtil_Compare_char(const char*, const char*);

struct DynFixedString
{
    char* m_dynBegin;
    uint64_t m_size;
    char* m_dynEnd;
    uint64_t m_reserved;
    char m_fixed[8];

    const char* c_str() const { return m_dynEnd - m_dynBegin == 0 ? m_fixed : m_dynBegin; }
};

struct Entry
{
    uint8_t pad0[0x48];
    DynFixedString m_name;
};

bool bnet_operator_lt(const Entry* a, const Entry* b)
{
    return bnet_impl_StringUtil_Compare_char(a->m_name.c_str(), b->m_name.c_str()) < 0;
}
}   // namespace ns_bnet_operator_lt

// @f4 0x142665930
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_ExternalIdAccountInfo {
void bnet_impl_FixedVector_dtor_ExternalIdAccountInfo(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_impl_FixedVector_scalar_deleting_dtor_ExternalIdAccountInfo(void* apArg1, int apArg2)
{
    bnet_impl_FixedVector_dtor_ExternalIdAccountInfo(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_ExternalIdAccountInfo

// @f4 0x142665960
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_ExternalIdAccountInfo {
void FreeDefaultAlignedAllocation(void* memory);

namespace bnet {

// The request state shared by every HTTP request type (destroyed out of line).
struct BaseHttpRequestState {
    virtual ~BaseHttpRequestState();

    uint8_t requestData[0x215d0]; // +0x08
};

// The parsed response (destroyed out of line).
struct HttpResponseState_bnet_impl_JsonBuilder_dtor {
    ~HttpResponseState_bnet_impl_JsonBuilder_dtor();

    uint8_t responseData[0x1070]; // +0x00
};

struct HttpRequestExternalIdAccounts : BaseHttpRequestState {
    virtual ~HttpRequestExternalIdAccounts() {
        if (release) {
            release(userData);
        }
        userData = 0;
    }
    void* bnet_HttpRequest_scalar_deleting_dtor_FixedVector(unsigned int flags);

    HttpResponseState_bnet_impl_JsonBuilder_dtor response;       // +0x215D8
    void* userData;                   // +0x22648
    void (*release)(void* data);      // +0x22650, called with the user data when the request goes away
};

// Scalar deleting destructor.
void* HttpRequestExternalIdAccounts::bnet_HttpRequest_scalar_deleting_dtor_FixedVector(unsigned int flags)
{
    this->HttpRequestExternalIdAccounts::~HttpRequestExternalIdAccounts();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}

} // namespace bnet
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_ExternalIdAccountInfo

// @f4 0x1426659e0
namespace ns_bnet_ExternalIdAccountInfo_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" Cls* bnet_ExternalIdAccountInfo_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    void* p48 = self->unk48;
    if (p48 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(p48);
        self->unk48 = nullptr;
        self->unk50 = nullptr;
        self->unk58 = nullptr;
    }
    void* p00 = self->unk00;
    if (p00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(p00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_ExternalIdAccountInfo_scalar_deleting_dtor

// @f4 0x142665a50
namespace ns_bnet_ExternalServiceRetrieveAccountRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_ExternalServiceRetrieveAccountRequest_scalar_deleting_dtor

// @f4 0x1426660f0
namespace ns_bnet_BuildUrl_AuthScheme {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum AuthScheme
{
    AuthScheme_Xb1,
    AuthScheme_Ps4,
    AuthScheme_Steam,
    AuthScheme_Google
};
}

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace SecondaryIdsFile
{
// src: PDB 1.10.155 0x1426660f0
Url BuildUrl(AuthScheme scheme)
{
    Url url("/accounts/external_service/scheme");
    const char* name;
    switch (scheme)
    {
    case AuthScheme_Xb1: name = "xb1"; break;
    case AuthScheme_Ps4: name = "ps4"; break;
    case AuthScheme_Steam: name = "steam"; break;
    case AuthScheme_Google: name = "google"; break;
    default: name = ""; break;
    }
    bnet_Url_AppendPath(&url, name);
    bnet_Url_AppendPath(&url, "secondary_ids");
    return url;
}
}
}
}   // namespace ns_bnet_BuildUrl_AuthScheme

// @f4 0x1426667a0
namespace ns_bnet_ToString_AuthScheme {
extern char str_empty;
extern char str_ps4;
extern char str_xb1;

const char *bnet_ToString_AuthScheme(int kind)
{
    switch (kind)
    {
    case 0:
        return &str_xb1;
    case 1:
        return &str_ps4;
    case 2:
        return "steam";
    case 3:
        return "google";
    default:
        return &str_empty;
    }
}
}   // namespace ns_bnet_ToString_AuthScheme

// @f4 0x142667fd0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_FixedString_2000 {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_FixedString_2000

// @f4 0x142668050
namespace ns_bnet_AccountUpgradeAnonymousToQuickRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_AccountUpgradeAnonymousToQuickRequest_scalar_deleting_dtor

// @f4 0x142668850
namespace ns_bnet_MakeCallback_GameAccountLinkFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountLinkFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_GameAccountLinkFlow;
    }
};

CallbackBind bnet_MakeCallback_GameAccountLinkFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_GameAccountLinkFlow

// @f4 0x142668f50
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountLinkFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_GameAccountLinkFlow (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_GameAccountLinkFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountLinkFlow

// @f4 0x142668fb0
namespace ns_bnet_GameAccountLinkFlow_scalar_deleting_dtor {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_GameAccountLinkFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_GameAccountLinkFlow_scalar_deleting_dtor

// @f4 0x142669310
namespace ns_bnet_MakeCallback_GameAccountLinkConflictResolveFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountLinkConflictResolveFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_GameAccountLinkConflictResolveFlow;
    }
};

CallbackBind bnet_MakeCallback_GameAccountLinkConflictResolveFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_GameAccountLinkConflictResolveFlow

// @f4 0x1426699c0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountLinkConflictResolveFlow {
namespace bnet {

class HttpResponseInfo;
class SessionAuthResult;

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
    char pad08[0x10];
};

class Target_bnet_SessionAuthResult_dtor
{
public:
    ~Target_bnet_SessionAuthResult_dtor();
    char data[0x20];
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    void* bnet_CallbackBind_scalar_deleting_dtor_GameAccountLinkConflictResolveFlow(uint32_t flags);
    Target_bnet_SessionAuthResult_dtor m_target;      // 0x18
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionAuthCallback;

}

// Scalar deleting destructor.
template <>
void* bnet::SessionAuthCallback::bnet_CallbackBind_scalar_deleting_dtor_GameAccountLinkConflictResolveFlow(uint32_t flags)
{
    this->bnet::SessionAuthCallback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountLinkConflictResolveFlow

// @f4 0x142669a20
namespace ns_bnet_GameAccountLinkConflictResolveFlow_scalar_deleting_dtor {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_GameAccountLinkConflictResolveFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_GameAccountLinkConflictResolveFlow_scalar_deleting_dtor

// @f4 0x142669d80
namespace ns_bnet_MakeCallback_GameAccountExternalLinkConflictResolveFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountExternalLinkConflictResolveFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_GameAccountExternalLinkConflictResolveFlow;
    }
};

CallbackBind bnet_MakeCallback_GameAccountExternalLinkConflictResolveFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_GameAccountExternalLinkConflictResolveFlow

// @f4 0x14266a430
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalLinkConflictResolveFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalLinkConflictResolveFlow (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalLinkConflictResolveFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalLinkConflictResolveFlow

// @f4 0x14266a490
namespace ns_bnet_GameAccountExternalLinkConflictResolveFlow_scalar_deleting_dtor {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_GameAccountExternalLinkConflictResolveFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_GameAccountExternalLinkConflictResolveFlow_scalar_deleting_dtor

// @f4 0x14266a900
namespace ns_bnet_MakeCallback_GameAccountUserCredentialsAuthenticationFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow;
    }
};

CallbackBind bnet_MakeCallback_GameAccountUserCredentialsAuthenticationFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b610
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x14266b610)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *bnet_Callback_vftable_BeamAuthResult;
extern void *bnet_BaseCallback_vftable;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_vftable_BeamAuthResult;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266b680
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult

// @f4 0x14266b6e0
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_GameAccountUserCredentialsAuthenticationFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x14266bd70
namespace ns_bnet_MakeCallback_bnet_std_GameAccountExternalAuthenticationFlow {
// src: RTTI (bnet::CallbackBind over bnet::Callback<void, HttpResponseInfo>, bound to GameAccountExternalAuthenticationFlow)
// Builds a callback bind: the member-function pointer is copied in, the flow reference is kept for the call.

extern void* bnet_CallbackBind_vftable_bnet_std_GameAccountExternalAuthenticationFlow;

struct MemberFuncPtr {
    uint64_t address;
    uint64_t adjustment;
};

struct FixedBufferA {
    uint64_t length;
    char data[0x208];

    FixedBufferA() : length(0) {
        data[0] = 0;
    }
};

struct FixedBufferB {
    uint64_t length;
    char data[0x200];

    FixedBufferB() : length(0) {
        data[0] = 0;
    }
};

struct HttpResponseInfo {
    int64_t field20;
    uint64_t field28;
    FixedBufferA bufferA;
    FixedBufferB bufferB;

    HttpResponseInfo()
        : field20(-1)
    {
    }
};

struct CallbackBase {
    void* vtable;
    int64_t field08;
    uint8_t field10;
    uint64_t field18;
    HttpResponseInfo response;

    CallbackBase()
        : field08(-1),
          field10(0),
          field18(0)
    {
    }
};

struct CallbackBind : public CallbackBase {
    void* flow;
    MemberFuncPtr method;

    CallbackBind(void* inFlow, MemberFuncPtr inMethod)
        : flow(inFlow),
          method(inMethod)
    {
        vtable = &bnet_CallbackBind_vftable_bnet_std_GameAccountExternalAuthenticationFlow;
    }

    ~CallbackBind();
};

CallbackBind bnet_MakeCallback_bnet_std_GameAccountExternalAuthenticationFlow(void* flow, MemberFuncPtr method)
{
    return CallbackBind(flow, method);
}
}   // namespace ns_bnet_MakeCallback_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266bdd0
namespace ns_bnet_MakeCallback_SessionAuthResult_GameAccountExternalAuthenticationFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow;
    }
};

CallbackBind bnet_MakeCallback_SessionAuthResult_GameAccountExternalAuthenticationFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266c9d0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_GameAccountExternalAuthenticationFlow {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetGameAccountExternalAuthenticationFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetGameAccountExternalAuthenticationFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266ca00
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult_GameAccountExternalAuthenticationFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalAuthenticationFlow (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalAuthenticationFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266d160
namespace ns_bnet_MakeCallback_GameAccountExternalLinkFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountExternalLinkFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_GameAccountExternalLinkFlow;
    }
};

CallbackBind bnet_MakeCallback_GameAccountExternalLinkFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_GameAccountExternalLinkFlow

// @f4 0x14266d890
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalLinkFlow {
namespace bnet {

class HttpResponseInfo;
class SessionAuthResult;

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
    char pad08[0x10];
};

class Target_bnet_SessionAuthResult_dtor
{
public:
    ~Target_bnet_SessionAuthResult_dtor();
    char data[0x20];
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback();
    void* bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalLinkFlow(uint32_t flags);
    Target_bnet_SessionAuthResult_dtor m_target;      // 0x18
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionAuthCallback;

}

template <>
bnet::SessionAuthCallback::~Callback()
{
}

// src: PC_PDB_2019 0x14266d890 (deleting destructor)
template <>
void* bnet::SessionAuthCallback::bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalLinkFlow(uint32_t flags)
{
    this->bnet::SessionAuthCallback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>;
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountExternalLinkFlow

// @f4 0x14266d8f0
namespace ns_bnet_GameAccountExternalLinkFlow_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* memory);

// Account-link flow object of the online service layer.
struct ExternalLinkFlow
{
    void bnet_AuthenticationFlow_dtor();
    ExternalLinkFlow* bnet_GameAccountExternalLinkFlow_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the flow and frees it when asked to.
ExternalLinkFlow* ExternalLinkFlow::bnet_GameAccountExternalLinkFlow_scalar_deleting_dtor(uint32_t flags)
{
    bnet_AuthenticationFlow_dtor();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace ns_bnet_GameAccountExternalLinkFlow_scalar_deleting_dtor

// @f4 0x14266dc50
namespace ns_bnet_MakeCallback_GameAccountGameCodeAuthenticationFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_GameAccountGameCodeAuthenticationFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_GameAccountGameCodeAuthenticationFlow;
    }
};

CallbackBind bnet_MakeCallback_GameAccountGameCodeAuthenticationFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266e330
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountGameCodeAuthenticationFlow {
namespace bnet {

class HttpResponseInfo;
class SessionAuthResult;

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
    char pad08[0x10];
};

class Target_bnet_SessionAuthResult_dtor
{
public:
    ~Target_bnet_SessionAuthResult_dtor();
    char data[0x20];
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback();
    void* bnet_CallbackBind_scalar_deleting_dtor_GameAccountGameCodeAuthenticationFlow(uint32_t flags);
    Target_bnet_SessionAuthResult_dtor m_target;      // 0x18
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionAuthCallback;

}

template <>
bnet::SessionAuthCallback::~Callback()
{
}

// src: PC_PDB_2019 0x14266e330 (deleting destructor)
template <>
void* bnet::SessionAuthCallback::bnet_CallbackBind_scalar_deleting_dtor_GameAccountGameCodeAuthenticationFlow(uint32_t flags)
{
    this->bnet::SessionAuthCallback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>;
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266e390
namespace ns_bnet_GameAccountGameCodeAuthenticationFlow_scalar_deleting_dtor {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_GameAccountGameCodeAuthenticationFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_GameAccountGameCodeAuthenticationFlow_scalar_deleting_dtor

// @f4 0x14266e6e0
namespace ns_bnet_MakeCallback_SessionResumeFlow {
extern "C" {
    extern void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_SessionResumeFlow[];
    void bnet_SessionAuthResult_ctor_2(void*);
}

struct MemFnPtr {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj {
    uint8_t buf[0xA28];
    InnerObj() { bnet_SessionAuthResult_ctor_2(this); }
    ~InnerObj();
};

struct SubA {
    uint64_t f0;
    uint64_t f8;
    SubA() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf() : ptr(0), flag(0) {}
};

struct CallbackBase {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj inner;
    SubA subA;
    SubBuf subB;
    SubBuf subC;

    CallbackBase()
        : vftable(bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase();
};

struct CallbackBind : CallbackBase {
    void* target;
    MemFnPtr fn;

    CallbackBind(void* t, MemFnPtr f) : CallbackBase(), target(t), fn(f) {
        vftable = bnet_CallbackBind_vftable_SessionResumeFlow;
    }
};

CallbackBind bnet_MakeCallback_SessionResumeFlow(void* target, MemFnPtr fn) {
    return CallbackBind(target, fn);
}
}   // namespace ns_bnet_MakeCallback_SessionResumeFlow

// @f4 0x14266edb0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionResumeFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_SessionResumeFlow (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_SessionResumeFlow(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_SessionResumeFlow

// @f4 0x14266ee10
namespace ns_bnet_SessionResumeFlow_scalar_deleting_dtor {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_SessionResumeFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_SessionResumeFlow_scalar_deleting_dtor

// @f4 0x14266f140
namespace ns_bnet_MakeCallback_NewGameSessionFlow {
namespace bnet_std
{
	struct void_t
	{
	};
}

namespace bnet
{
	class BaseCallback
	{
	public:
		virtual ~BaseCallback() {}
	};

	template <unsigned N>
	class FixedString
	{
	public:
		FixedString() : length(0) { buffer[0] = 0; }

		unsigned long long length;  // 00
		char buffer[N];             // 08
	};

	class HttpResponseInfo
	{
	public:
		HttpResponseInfo() : body(0), statusCode(-1) {}

		void* body;                 // 00
		long long statusCode;       // 08
		void* unk10;                // 10
		FixedString<0x200> url;     // 18
		void* unk220;               // 220
		FixedString<0x200> error;   // 228
	};

	template <class R, class A>
	class Callback : public BaseCallback
	{
	public:
		Callback() : code(-1), done(false) {}

		virtual void Invoke() = 0;

		long long code;             // 08
		bool done;                  // 10
		R result;                   // 11
		A info;                     // 18
	};

	class NewGameSessionFlow;

	template <class C, class T>
	class CallbackBind : public C
	{
	public:
		typedef void (T::*Method)(long long, bool*, void*, void*);

		CallbackBind(T* a_object, Method a_method) : object(a_object), method(a_method) {}

		virtual void Invoke();

		T* object;                  // 448
		Method method;              // 450
	};

	class __multiple_inheritance NewGameSessionFlow;
}

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::NewGameSessionFlow> NewGameSessionFlowCallback;

// Builds the bound HTTP-response callback for NewGameSessionFlow and returns it by value
// (the caller's return slot is constructed in place; the dead [rsp] dword is its constructed flag).
NewGameSessionFlowCallback bnet_MakeCallback_NewGameSessionFlow(bnet::NewGameSessionFlow* a_object, NewGameSessionFlowCallback::Method a_method)
{
	return NewGameSessionFlowCallback(a_object, a_method);
}
}   // namespace ns_bnet_MakeCallback_NewGameSessionFlow

// @f4 0x14266fab0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_NewGameSessionFlow {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetNewGameSessionFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetNewGameSessionFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_NewGameSessionFlow

// @f4 0x14266fae0
namespace ns_bnet_NewGameSessionFlow_scalar_deleting_dtor {
void bnet_NewGameSessionFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_NewGameSessionFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_NewGameSessionFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_NewGameSessionFlow_scalar_deleting_dtor

// @f4 0x142671350
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Vector {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Vector

// @f4 0x1426713d0
namespace ns_bnet_impl_Vector_bnet_Entitlements_Item_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* block);

// Releases memory obtained from the engine's allocator.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

struct Item;
void bnet_Entitlements_Item_dtor(Item* item) throw();

// One stored item; its contents are opaque here and are torn down by the engine's own code.
struct Item {
    ~Item() throw() { bnet_Entitlements_Item_dtor(this); }

    uint64_t storage[0xA3];
};

// Ends the item at the given place, if there is one.
inline void Destroy(Item* item) throw()
{
    if (item) {
        item->~Item();
    }
}

// Ends every item in a range.
inline void DestroyRange(Item* first, Item* last) throw()
{
    for (; first != last; ++first) {
        Destroy(first);
    }
}

// A growable array of items: first element, one past the last, and end of storage.
struct ItemVector {
    ~ItemVector() throw()
    {
        if (first) {
            DestroyRange(first, last);
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }

    void operator delete(void* block) { FreeDefaultAlignedAllocation(block); }

    Item* first;
    Item* last;
    Item* end;
};

// The function at this address is the one the compiler writes for deleting an ItemVector: it runs the destructor
// above and frees the object when asked to.  Nothing else in this file uses the class, so the template below exists
// only to have that function emitted; it is not game code.
template <class Tag>
void EmitDelete(ItemVector* vector)
{
    delete vector;
}

template void EmitDelete<int>(ItemVector*);
}   // namespace ns_bnet_impl_Vector_bnet_Entitlements_Item_scalar_deleting_dtor

// @f4 0x142673a20
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_ConsumeResponse {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_ConsumeResponse

// @f4 0x142677590
namespace ns_bnet_CodeToHttpErrorCategory {
enum ResultClass {
    Success,
    TransportFailure,
    RequestFailure,
    HttpFailure
};

enum HttpErrorGroup {
    General,
    ClientError,
    ServerError
};

static inline unsigned __int64 makeResult(ResultClass category, HttpErrorGroup group, unsigned detail) {
    return (static_cast<unsigned __int64>(category) << 48) |
           (static_cast<unsigned>(group) << 16) | detail;
}

// src: REASONED from HTTP status codes and their encoded return categories
unsigned __int64 ClassifyHttpResult(int status, int transportResult) {
    switch (transportResult) {
    case -102: return makeResult(TransportFailure, General, 10);
    case -101: return makeResult(TransportFailure, General, 9);
    }

    switch (status) {
    case 400: return makeResult(HttpFailure, ClientError, 0);
    case 401: return makeResult(HttpFailure, ClientError, 1);
    case 403: return makeResult(HttpFailure, ClientError, 3);
    case 404: return makeResult(RequestFailure, General, 5);
    case 405: return makeResult(HttpFailure, ClientError, 5);
    case 406: return makeResult(HttpFailure, ClientError, 6);
    case 407: return makeResult(HttpFailure, ClientError, 7);
    case 408: return makeResult(HttpFailure, ClientError, 8);
    case 409: return makeResult(HttpFailure, ClientError, 9);
    case 429: return makeResult(HttpFailure, ClientError, 29);
    case 431: return makeResult(HttpFailure, ClientError, 31);
    case 500: return makeResult(HttpFailure, ServerError, 0);
    case 501: return makeResult(HttpFailure, ServerError, 1);
    case 502: return makeResult(HttpFailure, ServerError, 2);
    case 503: return makeResult(HttpFailure, ServerError, 3);
    case 504: return makeResult(HttpFailure, ServerError, 4);
    case 599: return makeResult(HttpFailure, ServerError, 99);
    }
    switch (status / 100) {
    case 2: return makeResult(Success, General, 0);
    case 4: return makeResult(RequestFailure, General, 0);
    case 5: return makeResult(RequestFailure, General, 1);
    default: return makeResult(TransportFailure, General, 0);
    }
}
}   // namespace ns_bnet_CodeToHttpErrorCategory

// @f4 0x142677800
bool bnet_IsFriendCodeError(uint64_t arg1)
{
    return (0xfff7000000000000ULL + arg1) <= 0xffffffffffffULL;
}

// @f4 0x142677820
namespace ns_bnet_IsFriendCodeSuccess {
// Reports whether the value lies in one small tag range.  src: reasoned name
bool bnet_IsFriendCodeSuccess(uint64_t value)
{
    return value - 1 > 0x9fffffffffffeull && value < 0xa000000000007ull;
}
}   // namespace ns_bnet_IsFriendCodeSuccess

// @f4 0x142677850
namespace ns_bnet_StatusCodeToBeamError {
extern "C" uint64_t bnet_StatusCodeToGlobalBeamError(uint32_t a);
extern "C" uint64_t bnet_CodeToHttpErrorCategory(uint32_t a, uint32_t b);

extern "C" uint64_t bnet_StatusCodeToBeamError(uint32_t a, uint32_t b)
{
    uint64_t r = bnet_StatusCodeToGlobalBeamError(a);
    if (r == 0x1000000000000ULL) {
        if (a == 0xcb) {
            return r;
        }
        return bnet_CodeToHttpErrorCategory(a, b);
    }
    return r;
}
}   // namespace ns_bnet_StatusCodeToBeamError

// @f4 0x1426778a0
namespace ns_bnet_StatusCodeToCdpError {
// src: reasoned name (HttpStatusToResult). Battle.net HTTP layer: maps an HTTP status (203, 400, 401, 403, 404) and the request kind to a
// result code (category 0xC in the top bits); every other combination is handed to the generic mapper.

unsigned __int64 bnet_CodeToHttpErrorCategory(int aHttpStatus, int aContext);

unsigned __int64 HttpStatusToResult(int aHttpStatus, int aContext, int aRequestKind)
{
    switch (aHttpStatus)
    {
    case 203:
        switch (aRequestKind)
        {
        case 0:
        case 2:
        case 3:
            return 0x2000000000000ULL;
        case 1:
            return 0xC000000000007ULL;
        }
        break;
    case 400:
        switch (aRequestKind)
        {
        case 0:
            return 0xC000000000000ULL;
        case 1:
            return 0xC000000000004ULL;
        case 2:
            return 0xC000000000008ULL;
        case 3:
            return 0xC000000000009ULL;
        }
        break;
    case 401:
        switch (aRequestKind)
        {
        case 0:
        case 2:
        case 3:
            return 0xC000000000001ULL;
        case 1:
            return 0xC000000000005ULL;
        }
        break;
    case 403:
        switch (aRequestKind)
        {
        case 0:
        case 2:
        case 3:
            return 0xC000000000002ULL;
        case 1:
            return 0xC000000000006ULL;
        }
        break;
    case 404:
        return 0xC000000000003ULL;
    }
    return bnet_CodeToHttpErrorCategory(aHttpStatus, aContext);
}
}   // namespace ns_bnet_StatusCodeToCdpError

// @f4 0x1426779a0
namespace ns_bnet_StatusCodeToCustomHttpRequestError {
unsigned __int64 __cdecl ClassifyHttpResult(int result, int code);

// src: reasoned tail-call wrapper for ClassifyHttpResult at 0x142677590
unsigned __int64 __cdecl ClassifyHttpResultThunk(int result, int code)
{
    return ClassifyHttpResult(result, code);
}
}   // namespace ns_bnet_StatusCodeToCustomHttpRequestError

// @f4 0x1426779b0
namespace ns_bnet_StatusCodeToGlobalBeamError {
struct ServiceErrorMapper {
    uint64_t bnet_StatusCodeToGlobalBeamError(int error);
};

uint64_t ServiceErrorMapper::bnet_StatusCodeToGlobalBeamError(int error) {
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 200:
        case 20000:
        case 20100: result = 0; break;
        case 6001: result = (uint64_t(4) << 48) | 49; break;
        case 20302: result = (uint64_t(4) << 48) | 2; break;
        case 20301: result = (uint64_t(4) << 48) | 1; break;
        case 20300: result = (uint64_t(4) << 48) | 0; break;
        case 40000: result = (uint64_t(4) << 48) | 3; break;
        case 40001: result = (uint64_t(4) << 48) | 4; break;
        case 40002: result = (uint64_t(4) << 48) | 5; break;
        case 40003: result = (uint64_t(4) << 48) | 6; break;
        case 40004: result = (uint64_t(4) << 48) | 7; break;
        case 40005: result = (uint64_t(4) << 48) | 8; break;
        case 40100: result = (uint64_t(4) << 48) | 9; break;
        case 40101: result = (uint64_t(4) << 48) | 10; break;
        case 40103: result = (uint64_t(4) << 48) | 11; break;
        case 40104: result = (uint64_t(4) << 48) | 12; break;
        case 40105: result = (uint64_t(4) << 48) | 13; break;
        case 40106: result = (uint64_t(4) << 48) | 14; break;
        case 40107: result = (uint64_t(4) << 48) | 15; break;
        case 40108: result = (uint64_t(4) << 48) | 16; break;
        case 40109: result = (uint64_t(4) << 48) | 17; break;
        case 40110: result = (uint64_t(4) << 48) | 18; break;
        case 40111: result = (uint64_t(4) << 48) | 19; break;
        case 40112: result = (uint64_t(4) << 48) | 20; break;
        case 40113: result = (uint64_t(4) << 48) | 21; break;
        case 40114: result = (uint64_t(4) << 48) | 22; break;
        case 40300: result = (uint64_t(4) << 48) | 23; break;
        case 40500: result = (uint64_t(4) << 48) | 28; break;
        case 40402: result = (uint64_t(4) << 48) | 27; break;
        case 404:
        case 40401: result = (uint64_t(4) << 48) | 26; break;
        case 40400: result = (uint64_t(4) << 48) | 25; break;
        case 40301: result = (uint64_t(4) << 48) | 24; break;
        case 40900: result = (uint64_t(4) << 48) | 29; break;
        case 40929: result = (uint64_t(5) << 48) | 21; break;
        case 40901: result = (uint64_t(4) << 48) | 30; break;
        case 40910: result = (uint64_t(4) << 48) | 31; break;
        case 40911: result = (uint64_t(4) << 48) | 32; break;
        case 40912: result = (uint64_t(4) << 48) | 33; break;
        case 40913: result = (uint64_t(4) << 48) | 34; break;
        case 40914: result = (uint64_t(4) << 48) | 35; break;
        case 40915: result = (uint64_t(4) << 48) | 36; break;
        case 40916: result = (uint64_t(4) << 48) | 37; break;
        case 40917: result = (uint64_t(4) << 48) | 38; break;
        case 40918: result = (uint64_t(4) << 48) | 39; break;
        case 40919: result = (uint64_t(4) << 48) | 40; break;
        case 40920: result = (uint64_t(4) << 48) | 41; break;
        case 41200: result = (uint64_t(4) << 48) | 42; break;
        case 50001: result = (uint64_t(4) << 48) | 47; break;
        case 50000: result = (uint64_t(4) << 48) | 46; break;
        case 42900: result = (uint64_t(4) << 48) | 45; break;
        case 42202: result = (uint64_t(4) << 48) | 44; break;
        case 42201: result = (uint64_t(4) << 48) | 43; break;
        }
    }
    return result;
}
}   // namespace ns_bnet_StatusCodeToGlobalBeamError

// @f4 0x142677ee0
namespace ns_bnet_StatusCodeToGlobalCloudSaveError {
uint64_t bnet_StatusCodeToGlobalCloudSaveError(void* unusedContext, int32_t code) {
    uint64_t result = 0x0001000000000000ULL;
    if (code != 0) {
        switch (code) {
        case 0x4269:
            result = 0x000b000000000001ULL;
            break;
        case 0x426a:
            result = 0x000b000000000002ULL;
            break;
        case 0x426b:
            result = 0x000b000000000003ULL;
            break;
        case 0x42cd:
            result = 0x000b000000000004ULL;
            break;
        case 0x42ce:
        case 0x4334:
        case 0x4397:
            result = 0x000b000000000005ULL;
            break;
        case 0x42cf:
            result = 0x000b000000000006ULL;
            break;
        case 0x42d0:
            result = 0x000b000000000007ULL;
            break;
        case 0x42d1:
        case 0x4332:
        case 0x4396:
            result = 0x000b000000000008ULL;
            break;
        case 0x42d2:
        case 0x4331:
        case 0x4395:
            result = 0x000b000000000009ULL;
            break;
        case 0x4333:
            result = 0x000b00000000000aULL;
            break;
        default:
            break;
        }
    }
    return result;
}
}   // namespace ns_bnet_StatusCodeToGlobalCloudSaveError

// @f4 0x1426780d0
namespace ns_bnet_StatusCodeToGlobalEntitlementError {
struct InternetErrorMapper {
    uint64_t bnet_StatusCodeToGlobalEntitlementError(int error);
};

uint64_t InternetErrorMapper::bnet_StatusCodeToGlobalEntitlementError(int error) {
    const uint64_t internetError = uint64_t(6) << 48;
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 12000: result = internetError | 0; break;
        case 12001: result = internetError | 1; break;
        case 12002: result = internetError | 2; break;
        case 12003: result = internetError | 3; break;
        case 12004: result = internetError | 4; break;
        case 12005: result = internetError | 5; break;
        case 12006: result = internetError | 6; break;
        case 12007: result = internetError | 7; break;
        case 12008: result = internetError | 8; break;
        case 12009: result = internetError | 9; break;
        case 12010: result = internetError | 10; break;
        case 12011: result = internetError | 11; break;
        case 12012: result = internetError | 12; break;
        case 12013: result = internetError | 13; break;
        case 12014: result = internetError | 14; break;
        case 12015: result = internetError | 15; break;
        case 12016: result = internetError | 16; break;
        case 12017: result = internetError | 17; break;
        case 12018: result = internetError | 18; break;
        case 12019: result = internetError | 19; break;
        case 12020: result = internetError | 20; break;
        case 12021: result = internetError | 21; break;
        case 12022: result = internetError | 22; break;
        case 12023: result = internetError | 23; break;
        case 12024: result = internetError | 24; break;
        case 12025: result = internetError | 25; break;
        case 12026: result = internetError | 26; break;
        case 12027: result = internetError | 27; break;
        case 12028: result = internetError | 28; break;
        case 12029: result = internetError | 29; break;
        case 12030: result = internetError | 30; break;
        case 12031: result = internetError | 31; break;
        case 12032: result = internetError | 32; break;
        case 12033: result = internetError | 33; break;
        case 12034: result = internetError | 34; break;
        case 12035: result = internetError | 35; break;
        case 12036: result = internetError | 36; break;
        case 12037: result = internetError | 37; break;
        case 12038: result = internetError | 38; break;
        case 12039: result = internetError | 39; break;
        case 12040: result = internetError | 40; break;
        case 12041: result = internetError | 41; break;
        case 12042: result = internetError | 42; break;
        case 12043: result = internetError | 43; break;
        case 12044: result = internetError | 44; break;
        case 12045: result = internetError | 45; break;
        case 12046: result = internetError | 26; break;
        case 12047: result = internetError | 46; break;
        case 12048: result = internetError | 47; break;
        case 12049: result = internetError | 48; break;
        case 12050: result = internetError | 49; break;
        case 12051: result = internetError | 50; break;
        case 12052: result = internetError | 51; break;
        case 12053: result = internetError | 52; break;
        case 12054: result = internetError | 53; break;
        case 12055: result = internetError | 54; break;
        case 12056: result = internetError | 55; break;
        case 12057: result = internetError | 56; break;
        case 12058: result = internetError | 57; break;
        case 12059: result = internetError | 58; break;
        case 12060: result = internetError | 59; break;
        case 12061: result = internetError | 60; break;
        case 12062: result = internetError | 61; break;
        case 12063: result = internetError | 62; break;
        case 12064: result = internetError | 63; break;
        case 12065: result = internetError | 64; break;
        case 12066: result = internetError | 65; break;
        case 12067: result = internetError | 66; break;
        case 12068: result = internetError | 67; break;
        case 12069: result = internetError | 68; break;
        case 12070: result = internetError | 69; break;
        case 12071: result = internetError | 70; break;
        case 12072: result = internetError | 71; break;
        case 12073: result = internetError | 72; break;
        case 12074: result = internetError | 73; break;
        case 12075: result = internetError | 74; break;
        case 12076: result = internetError | 75; break;
        case 12077: result = internetError | 76; break;
        case 12078: result = internetError | 77; break;
        case 12079: result = internetError | 78; break;
        case 12080: result = internetError | 79; break;
        case 12081: result = internetError | 80; break;
        case 12082: result = internetError | 81; break;
        case 12083: result = internetError | 82; break;
        case 12084: result = internetError | 83; break;
        }
    }
    return result;
}
}   // namespace ns_bnet_StatusCodeToGlobalEntitlementError

// @f4 0x142678700
namespace ns_bnet_StatusCodeToGlobalFriendsError {
struct ServiceErrorMapper {
    uint64_t bnet_StatusCodeToGlobalFriendsError(int error);
};

uint64_t ServiceErrorMapper::bnet_StatusCodeToGlobalFriendsError(int error) {
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 15000: result = (uint64_t(9) << 48) | 0; break;
        case 15001: result = (uint64_t(9) << 48) | 1; break;
        case 15002: result = (uint64_t(9) << 48) | 2; break;
        case 15003: result = (uint64_t(9) << 48) | 3; break;
        case 15004: result = (uint64_t(9) << 48) | 4; break;
        case 15005: result = (uint64_t(9) << 48) | 5; break;
        case 15006: result = (uint64_t(9) << 48) | 6; break;
        case 15007: result = (uint64_t(9) << 48) | 7; break;
        case 15008: result = (uint64_t(9) << 48) | 8; break;
        case 15009: result = (uint64_t(9) << 48) | 9; break;
        case 15010: result = (uint64_t(9) << 48) | 10; break;
        case 15011: result = (uint64_t(9) << 48) | 11; break;
        case 15012: result = (uint64_t(9) << 48) | 12; break;
        case 15013: result = (uint64_t(9) << 48) | 13; break;
        case 15014: result = (uint64_t(9) << 48) | 14; break;
        case 15015: result = (uint64_t(9) << 48) | 15; break;
        case 15016: result = (uint64_t(9) << 48) | 16; break;
        case 15017: result = (uint64_t(9) << 48) | 17; break;
        case 15018: result = (uint64_t(9) << 48) | 18; break;
        case 15019: result = (uint64_t(9) << 48) | 19; break;
        case 15020: result = (uint64_t(9) << 48) | 20; break;
        case 15021: result = (uint64_t(9) << 48) | 21; break;
        case 15022: result = (uint64_t(9) << 48) | 22; break;
        case 15023: result = (uint64_t(9) << 48) | 23; break;
        case 15024: result = (uint64_t(9) << 48) | 24; break;
        case 15025: result = (uint64_t(9) << 48) | 25; break;
        case 15027: result = (uint64_t(9) << 48) | 26; break;
        case 15028: result = (uint64_t(9) << 48) | 27; break;
        case 15029: result = (uint64_t(9) << 48) | 28; break;
        case 15030: result = (uint64_t(9) << 48) | 29; break;
        case 15031: result = (uint64_t(9) << 48) | 30; break;
        case 15032: result = (uint64_t(9) << 48) | 31; break;
        case 15033: result = (uint64_t(9) << 48) | 32; break;
        case 15034: result = (uint64_t(9) << 48) | 33; break;
        case 15035: result = (uint64_t(9) << 48) | 34; break;
        case 15036: result = (uint64_t(9) << 48) | 35; break;
        case 15037: result = (uint64_t(9) << 48) | 36; break;
        case 15038: result = (uint64_t(9) << 48) | 37; break;
        case 15039: result = (uint64_t(9) << 48) | 38; break;
        case 15041: result = (uint64_t(9) << 48) | 39; break;
        case 15042: result = (uint64_t(9) << 48) | 40; break;
        case 15043: result = (uint64_t(9) << 48) | 41; break;
        case 15045: result = (uint64_t(9) << 48) | 42; break;
        case 15046: result = (uint64_t(9) << 48) | 43; break;
        case 15047: result = (uint64_t(9) << 48) | 44; break;
        case 15048: result = (uint64_t(9) << 48) | 45; break;
        case 15049: result = (uint64_t(9) << 48) | 46; break;
        case 15050: result = (uint64_t(9) << 48) | 47; break;
        case 15051: result = (uint64_t(9) << 48) | 48; break;
        case 15052: result = (uint64_t(9) << 48) | 49; break;
        case 15053: result = (uint64_t(9) << 48) | 50; break;
        case 15054: result = (uint64_t(9) << 48) | 51; break;
        case 15055: result = (uint64_t(9) << 48) | 52; break;
        case 15056: result = (uint64_t(9) << 48) | 53; break;
        case 15057: result = (uint64_t(9) << 48) | 54; break;
        case 15058: result = (uint64_t(9) << 48) | 55; break;
        case 15059: result = (uint64_t(9) << 48) | 56; break;
        case 15060: result = (uint64_t(9) << 48) | 57; break;
        case 15061:
        case 15062: result = (uint64_t(9) << 48) | 58; break;
        case 15063: result = (uint64_t(9) << 48) | 59; break;
        case 15064: result = (uint64_t(9) << 48) | 60; break;
        case 15065: result = (uint64_t(9) << 48) | 61; break;
        case 15066: result = (uint64_t(9) << 48) | 62; break;
        case 15067: result = (uint64_t(9) << 48) | 63; break;
        case 15068: result = (uint64_t(9) << 48) | 64; break;
        case 15082: result = (uint64_t(9) << 48) | 65; break;
        case 16001:
        case 16002:
        case 16003:
        case 16004:
        case 16005:
        case 16006:
        case 16008:
        case 16011: result = (uint64_t(10) << 48) | 1; break;
        case 16009: result = (uint64_t(10) << 48) | 3; break;
        case 16010: result = (uint64_t(10) << 48) | 4; break;
        case 16012: result = (uint64_t(10) << 48) | 5; break;
        case 16013: result = (uint64_t(10) << 48) | 6; break;
        }
    }
    return result;
}
}   // namespace ns_bnet_StatusCodeToGlobalFriendsError

// @f4 0x142678cc0
namespace ns_bnet_StatusCodeToGlobalNotificationError {
extern "C" uint64_t bnet_StatusCodeToGlobalNotificationError(uint32_t input, uint32_t comparison)
{
    uint64_t result = 0x1000000000000ULL;

    if (comparison == 0x4650)
    {
        result = 0;
    }

    return result;
}
}   // namespace ns_bnet_StatusCodeToGlobalNotificationError

// @f4 0x142678ce0
namespace ns_bnet_StatusCodeToGlobalPresenceError {
// src: reasoned from disassembly
uint64_t bnet_StatusCodeToGlobalPresenceError(int unused, int32_t code) {
    if (code) {
        switch (code) {
        case 0x4a3c:
            return 0xd000000000000ULL;
        case 0x4aa5:
            return 0xd000000000001ULL;
        case 0x4aa7:
            return 0xd000000000002ULL;
        case 0x4aa8:
            return 0xd000000000003ULL;
        case 0x4aaa:
            return 0xd000000000004ULL;
        case 0x4e21:
            return 0ULL;
        }
    }
    return 0x1000000000000ULL;
}
}   // namespace ns_bnet_StatusCodeToGlobalPresenceError

// @f4 0x142678d60
namespace ns_bnet_StatusCodeToGlobalUgcError {
struct ServiceErrorMapper {
    uint64_t bnet_StatusCodeToGlobalUgcError(int error);
};

uint64_t ServiceErrorMapper::bnet_StatusCodeToGlobalUgcError(int error) {
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 5007: result = (uint64_t(7) << 48) | 0; break;
        case 5008: result = (uint64_t(7) << 48) | 1; break;
        case 5009: result = (uint64_t(7) << 48) | 2; break;
        case 5050: result = (uint64_t(7) << 48) | 3; break;
        case 5051: result = (uint64_t(7) << 48) | 4; break;
        case 5052: result = (uint64_t(7) << 48) | 5; break;
        case 5054:
        case 5056: result = (uint64_t(7) << 48) | 6; break;
        case 5055: result = (uint64_t(7) << 48) | 7; break;
        case 5058: result = (uint64_t(7) << 48) | 8; break;
        case 5059: result = (uint64_t(7) << 48) | 9; break;
        case 5060: result = (uint64_t(7) << 48) | 10; break;
        case 5061: result = (uint64_t(7) << 48) | 11; break;
        case 5062: result = (uint64_t(7) << 48) | 12; break;
        case 13001:
        case 13007:
        case 13013:
        case 13017:
        case 13020: result = (uint64_t(7) << 48) | 14; break;
        case 13002: result = (uint64_t(7) << 48) | 15; break;
        case 13004:
        case 13010: result = (uint64_t(7) << 48) | 16; break;
        case 13005:
        case 13008:
        case 13037: result = (uint64_t(7) << 48) | 17; break;
        case 13011:
        case 13021:
        case 13024:
        case 13029:
        case 13033: result = (uint64_t(7) << 48) | 18; break;
        case 13014:
        case 13018: result = (uint64_t(7) << 48) | 19; break;
        case 13015: result = (uint64_t(7) << 48) | 20; break;
        case 13019: result = (uint64_t(7) << 48) | 21; break;
        case 13023: result = (uint64_t(7) << 48) | 22; break;
        case 13025:
        case 13030: result = (uint64_t(7) << 48) | 23; break;
        case 13026: result = (uint64_t(7) << 48) | 24; break;
        case 13028: result = (uint64_t(7) << 48) | 25; break;
        case 13032: result = (uint64_t(7) << 48) | 26; break;
        case 13034: result = (uint64_t(7) << 48) | 27; break;
        case 13036: result = (uint64_t(7) << 48) | 28; break;
        case 13039: result = (uint64_t(7) << 48) | 29; break;
        case 13040: result = (uint64_t(7) << 48) | 30; break;
        case 13042: result = (uint64_t(7) << 48) | 31; break;
        case 13043: result = (uint64_t(7) << 48) | 32; break;
        case 13044: result = (uint64_t(7) << 48) | 33; break;
        case 13045: result = (uint64_t(7) << 48) | 34; break;
        case 13046: result = (uint64_t(7) << 48) | 35; break;
        case 13047: result = (uint64_t(7) << 48) | 36; break;
        case 13048: result = (uint64_t(7) << 48) | 37; break;
        case 13049: result = (uint64_t(7) << 48) | 38; break;
        case 13050: result = (uint64_t(7) << 48) | 39; break;
        case 13051: result = (uint64_t(7) << 48) | 40; break;
        case 13052: result = (uint64_t(7) << 48) | 41; break;
        case 13053: result = (uint64_t(7) << 48) | 42; break;
        case 13054: result = (uint64_t(7) << 48) | 43; break;
        case 13055: result = (uint64_t(7) << 48) | 44; break;
        case 13056: result = (uint64_t(7) << 48) | 45; break;
        case 13057: result = (uint64_t(7) << 48) | 46; break;
        case 13058: result = (uint64_t(7) << 48) | 47; break;
        case 13061: result = (uint64_t(7) << 48) | 48; break;
        case 13062: result = (uint64_t(7) << 48) | 49; break;
        case 13063: result = (uint64_t(7) << 48) | 50; break;
        case 13064: result = (uint64_t(7) << 48) | 51; break;
        case 13065: result = (uint64_t(7) << 48) | 52; break;
        case 13066: result = (uint64_t(7) << 48) | 53; break;
        case 13067: result = (uint64_t(7) << 48) | 54; break;
        case 13068: result = (uint64_t(7) << 48) | 55; break;
        case 13069: result = (uint64_t(7) << 48) | 56; break;
        case 13070: result = (uint64_t(7) << 48) | 57; break;
        case 13071: result = (uint64_t(7) << 48) | 58; break;
        case 13072: result = (uint64_t(7) << 48) | 59; break;
        case 13073: result = (uint64_t(7) << 48) | 60; break;
        case 13074: result = (uint64_t(7) << 48) | 61; break;
        case 13075: result = (uint64_t(7) << 48) | 62; break;
        case 13076: result = (uint64_t(7) << 48) | 63; break;
        case 13077: result = (uint64_t(7) << 48) | 64; break;
        case 13078: result = (uint64_t(7) << 48) | 65; break;
        case 13079: result = (uint64_t(7) << 48) | 66; break;
        case 13080: result = (uint64_t(7) << 48) | 67; break;
        case 13081: result = (uint64_t(7) << 48) | 68; break;
        case 13082: result = (uint64_t(7) << 48) | 69; break;
        case 13083: result = (uint64_t(7) << 48) | 70; break;
        case 13084: result = (uint64_t(7) << 48) | 71; break;
        case 13085: result = (uint64_t(7) << 48) | 72; break;
        case 13086: result = (uint64_t(7) << 48) | 73; break;
        case 13087: result = (uint64_t(7) << 48) | 74; break;
        case 13088: result = (uint64_t(7) << 48) | 75; break;
        case 13089: result = (uint64_t(7) << 48) | 76; break;
        case 13090: result = (uint64_t(7) << 48) | 77; break;
        case 13091: result = (uint64_t(7) << 48) | 78; break;
        case 13092: result = (uint64_t(7) << 48) | 79; break;
        case 13093: result = (uint64_t(7) << 48) | 80; break;
        case 13094: result = (uint64_t(7) << 48) | 81; break;
        case 13095: result = (uint64_t(7) << 48) | 82; break;
        case 13096: result = (uint64_t(7) << 48) | 83; break;
        case 13097: result = (uint64_t(7) << 48) | 84; break;
        case 13098: result = (uint64_t(7) << 48) | 85; break;
        case 13101: result = (uint64_t(7) << 48) | 86; break;
        case 13102: result = (uint64_t(7) << 48) | 87; break;
        case 13103: result = (uint64_t(7) << 48) | 88; break;
        case 13106: result = (uint64_t(7) << 48) | 89; break;
        case 13500: result = (uint64_t(7) << 48) | 90; break;
        case 13000:
        case 13003:
        case 13006:
        case 13009:
        case 13012:
        case 13016:
        case 13022:
        case 13027:
        case 13031:
        case 13035:
        case 13038:
        case 13041:
        case 13501: result = (uint64_t(7) << 48) | 13; break;
        case 13502: result = (uint64_t(7) << 48) | 91; break;
        case 13503: result = (uint64_t(7) << 48) | 92; break;
        case 13504: result = (uint64_t(7) << 48) | 93; break;
        case 13563: result = (uint64_t(7) << 48) | 94; break;
        case 13567: result = (uint64_t(7) << 48) | 95; break;
        case 13568: result = (uint64_t(7) << 48) | 96; break;
        case 13569: result = (uint64_t(7) << 48) | 97; break;
        case 13571: result = (uint64_t(7) << 48) | 98; break;
        case 13572: result = (uint64_t(7) << 48) | 99; break;
        case 13573: result = (uint64_t(7) << 48) | 100; break;
        case 13574: result = (uint64_t(7) << 48) | 101; break;
        case 14034: result = (uint64_t(7) << 48) | 102; break;
        }
    }
    return result;
}
}   // namespace ns_bnet_StatusCodeToGlobalUgcError

// @f4 0x142679670
namespace ns_bnet_StatusCodeToGlobalUslError {
// src: PC_PDB_2019 0x142679670
unsigned long long LocalFn(void* unused, int code) {
    unsigned long long res = 0x1000000000000ULL;
    if (code) {
        switch (code) {
        case 0x7d0: res = 0ULL; break;
        case 0xbb8: res = 0x5000000000000ULL; break;
        case 0xfa0: res = 0x5000000000001ULL; break;
        case 0x1388: res = 0x5000000000002ULL; break;
        case 0x1389: res = 0x5000000000003ULL; break;
        case 0x138c: res = 0x5000000000004ULL; break;
        case 0x138e: res = 0x5000000000005ULL; break;
        case 0x1770: res = 0x5000000000006ULL; break;
        case 0x1776: res = 0x5000000000007ULL; break;
        case 0x1777: res = 0x5000000000008ULL; break;
        case 0x2328: res = 0x5000000000009ULL; break;
        case 0x2710: res = 0x500000000000aULL; break;
        case 0x2711: res = 0x500000000000bULL; break;
        case 0x2712: res = 0x500000000000cULL; break;
        case 0x29cc: res = 0x500000000000dULL; break;
        case 0x29cd: res = 0x500000000000eULL; break;
        case 0x2af8: res = 0x500000000000fULL; break;
        case 0x36c2: res = 0x5000000000012ULL; break;
        case 0x36c6: res = 0x5000000000013ULL; break;
        case 0x36cb: res = 0x5000000000010ULL; break;
        case 0x36cc: res = 0x5000000000011ULL; break;
        case 0x36cd: res = 0x5000000000014ULL; break;
        default: break;
        }
    }
    return res;
}
}   // namespace ns_bnet_StatusCodeToGlobalUslError

// @f4 0x142679860
namespace ns_bnet_StatusCodeToGlobalVCCSError {
unsigned __int64 bnet_StatusCodeToGlobalVCCSError(void*, int status) {
    unsigned __int64 result = 0x1000000000000ULL;
    if (status) {
        switch (status) {
        case 19001:
        case 19002:
            result = 0xe000000000000ULL;
            break;
        case 19003:
            result = 0xe000000000001ULL;
            break;
        case 20002:
            result = 0x10000000000003ULL;
            break;
        case 20007:
            result = 0x10000000000002ULL;
            break;
        case 21001:
            result = 0xf000000000000ULL;
            break;
        case 21005:
            result = 0xf000000000001ULL;
            break;
        case 21006:
            result = 0xf000000000002ULL;
            break;
        case 21010:
            result = 0xf000000000003ULL;
            break;
        case 22001:
            result = 0x10000000000000ULL;
            break;
        case 22002:
            result = 0x10000000000001ULL;
            break;
        case 23001:
            result = 0x11000000000000ULL;
            break;
        case 23002:
            result = 0x11000000000001ULL;
            break;
        case 23003:
            result = 0x11000000000002ULL;
            break;
        case 23101:
            result = 0x11000000000003ULL;
            break;
        case 23102:
            result = 0x11000000000004ULL;
            break;
        case 23103:
            result = 0x11000000000005ULL;
            break;
        case 23104:
            result = 0x11000000000006ULL;
            break;
        case 23106:
            result = 0x11000000000007ULL;
            break;
        case 24001:
            result = 0x12000000000000ULL;
            break;
        case 24002:
            result = 0x12000000000001ULL;
            break;
        case 24003:
            result = 0x12000000000002ULL;
            break;
        case 24004:
        case 24006:
            result = 0x12000000000003ULL;
            break;
        case 24005:
            result = 0x12000000000004ULL;
            break;
        case 24007:
            result = 0x12000000000005ULL;
            break;
        case 24008:
        case 24012:
            result = 0x12000000000006ULL;
            break;
        case 24009:
            result = 0x12000000000007ULL;
            break;
        case 24010:
            result = 0x12000000000008ULL;
            break;
        case 24011:
            result = 0x12000000000009ULL;
            break;
        case 24013:
            result = 0x1200000000000aULL;
            break;
        case 24014:
            result = 0x1200000000000bULL;
            break;
        case 24015:
            result = 0x1200000000000cULL;
            break;
        }
    }
    return result;
}
}   // namespace ns_bnet_StatusCodeToGlobalVCCSError

// @f4 0x142679b40
namespace ns_bnet_StatusCodeToGspError {
extern "C" uint64_t bnet_StatusCodeToGlobalUslError(int first, int second);
extern "C" uint64_t bnet_CodeToHttpErrorCategory(int first, int second);

namespace bnet {

enum BNetError : uint64_t {
    BNET_ERROR_SENTINEL = 0x1000000000000ULL
};

static inline BNetError MapSecondStatus(int second)
{
    switch (second) {
    case 1:
        return static_cast<BNetError>(0x24000000000002ULL);
    case 4:
        return static_cast<BNetError>(0x24000000000003ULL);
    case 13:
        return static_cast<BNetError>(0x24000000000004ULL);
    case 15:
        return static_cast<BNetError>(0x24000000000005ULL);
    default:
        return BNET_ERROR_SENTINEL;
    }
}

static inline BNetError MapHttpStatus(int first)
{
    switch (first) {
    case 401:
        return static_cast<BNetError>(0x24000000000000ULL);
    case 403:
        return static_cast<BNetError>(0x24000000000001ULL);
    case 404:
        return static_cast<BNetError>(0x24000000000006ULL);
    default:
        return BNET_ERROR_SENTINEL;
    }
}

// src: PDB 1.10.155
BNetError StatusCodeToGspError(int first, int second)
{
    BNetError r = static_cast<BNetError>(bnet_StatusCodeToGlobalUslError(first, second));
    if (r != BNET_ERROR_SENTINEL) {
        return r;
    }
    r = MapSecondStatus(second);
    if (r != BNET_ERROR_SENTINEL) {
        return r;
    }
    r = MapHttpStatus(first);
    if (r != BNET_ERROR_SENTINEL) {
        return r;
    }
    return static_cast<BNetError>(bnet_CodeToHttpErrorCategory(first, second));
}

} // namespace bnet
}   // namespace ns_bnet_StatusCodeToGspError

// @f4 0x142679c70
extern "C" uint64_t bnet_StatusCodeToGlobalBeamError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_StatusCodeToGlobalUslError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_StatusCodeToGlobalEntitlementError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_StatusCodeToGlobalFriendsError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_StatusCodeToGlobalCloudSaveError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_StatusCodeToGlobalUgcError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_StatusCodeToGlobalPresenceError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_CodeToHttpErrorCategory(uint32_t a, uint32_t b);

extern "C" uint64_t bnet_StatusCodeToUslError(uint32_t a, uint32_t b)
{
    const uint64_t sentinel = 0x1000000000000ULL;
    uint64_t r;

    r = bnet_StatusCodeToGlobalBeamError(a, b);
    if (r != sentinel) {
        return r;
    }
    r = bnet_StatusCodeToGlobalUslError(a, b);
    if (r != sentinel) {
        return r;
    }
    r = bnet_StatusCodeToGlobalEntitlementError(a, b);
    if (r != sentinel) {
        return r;
    }
    r = bnet_StatusCodeToGlobalFriendsError(a, b);
    if (r != sentinel) {
        return r;
    }
    r = bnet_StatusCodeToGlobalCloudSaveError(a, b);
    if (r != sentinel) {
        return r;
    }
    r = bnet_StatusCodeToGlobalUgcError(a, b);
    if (r != sentinel) {
        return r;
    }
    if (b == 0x4650U) {
        return 0;
    }
    r = bnet_StatusCodeToGlobalPresenceError(a, b);
    if (r != sentinel) {
        return r;
    }
    if (b == 0x186a8U || b == 0x186b2U) {
        return 0x13000000000008ULL;
    }
    return bnet_CodeToHttpErrorCategory(a, b);
}

// @f4 0x142679d60
namespace ns_bnet_StatusCodeToVCCSError {
extern "C" uint64_t bnet_StatusCodeToGlobalBeamError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_StatusCodeToGlobalUslError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_StatusCodeToGlobalVCCSError(uint32_t a, uint32_t b);
extern "C" uint64_t bnet_CodeToHttpErrorCategory(uint32_t a, uint32_t b);

extern "C" uint64_t bnet_StatusCodeToVCCSError(uint32_t a, uint32_t b)
{
    const uint64_t sentinel = 0x1000000000000ULL;
    uint64_t result = bnet_StatusCodeToGlobalBeamError(a, b);
    if (result != sentinel) {
        return result;
    }
    result = bnet_StatusCodeToGlobalUslError(a, b);
    if (result != sentinel) {
        return result;
    }
    result = bnet_StatusCodeToGlobalVCCSError(a, b);
    if (result != sentinel) {
        return result;
    }
    return bnet_CodeToHttpErrorCategory(a, b);
}
}   // namespace ns_bnet_StatusCodeToVCCSError

// @f4 0x142679dc0
const char* bnet_ToString_BNetError(uint64_t resultCode)
{
    switch (resultCode) {
    case 0x0000000000000000ull: return "Success";
    case 0x0001000000000000ull: return "Unknown";
    case 0x0001000000000001ull: return "SystemInactive";
    case 0x0001000000000002ull: return "InvalidArgument";
    case 0x0001000000000007ull: return "IntegerOverflow";
    case 0x0001000000000008ull: return "CannotUseWithBeamAuth";
    case 0x0001000000000009ull: return "ResponseStatusParseError";
    case 0x000100000000000Aull: return "ResponseHeaderParseError";
    case 0x0001000000000006ull: return "InProgress";
    case 0x0001000000000003ull: return "Internal";
    case 0x0001000000000004ull: return "InternalJsonParserError";
    case 0x0001000000000005ull: return "OutOfMemory";
    case 0x0002000000000000ull: return "ClientError";
    case 0x0002000000000005ull: return "DataNotFound";
    case 0x0002000000000006ull: return "DataInconsistency";
    case 0x0002000000000001ull: return "ServerError";
    case 0x0002000000000002ull: return "UnknownStatus";
    case 0x0002000000000003ull: return "UserExpired";
    case 0x0002000000000004ull: return "HeartbeatFailure";
    case 0x0003000000000000ull: return "InvalidURL";
    case 0x0003000000000001ull: return "UnrecognizedUrlScheme";
    case 0x0003000000000002ull: return "UnknownMethod";
    case 0x0003000000000003ull: return "UnknownAuthType";
    case 0x0003000000000004ull: return "AlreadyConnected";
    case 0x0003000000000005ull: return "CannotConnect";
    case 0x0003000000000006ull: return "Timeout";
    case 0x0003000000000007ull: return "DnsError";
    case 0x0003000000000008ull: return "Cancelled";
    case 0x0003000000000009ull: return "InvalidServerResponse";
    case 0x0003000000010000ull: return "HttpBadRequest";
    case 0x0003000000010001ull: return "NotAuthorized";
    case 0x0003000000010003ull: return "AccessForbidden";
    case 0x0003000000010005ull: return "MethodNotAllowed";
    case 0x0003000000010006ull: return "HttpNotAcceptable";
    case 0x0003000000010007ull: return "ProxyAuthenticationRequired";
    case 0x0003000000010008ull: return "RequestTimeout";
    case 0x0003000000010009ull: return "ResourceConflict";
    case 0x000300000001001Dull: return "TooManyRequests";
    case 0x0003000000020001ull: return "NotImplemented";
    case 0x0003000000020000ull: return "InternalServerError";
    case 0x000300000001001Full: return "HeaderFieldsTooLarge";
    case 0x0003000000020002ull: return "BadGateway";
    case 0x0003000000020063ull: return "NetworkConnectionTimeout";
    case 0x0003000000020004ull: return "GatewayTimeout";
    case 0x0003000000020003ull: return "ServiceUnavailable";
    case 0x0004000000000000ull: return "BeamOtpRequired";
    case 0x0004000000000001ull: return "BeamLegalDocumentAcceptanceRequired";
    case 0x0004000000000002ull: return "BeamOutsideGracePeriod";
    case 0x0004000000000003ull: return "BeamBadRequest";
    case 0x0004000000000004ull: return "BeamInvalidJson";
    case 0x0004000000000005ull: return "BeamMissingJsonParameters";
    case 0x0004000000000006ull: return "BeamRequiredDataMissing";
    case 0x0004000000000007ull: return "BeamDataMismatch";
    case 0x0004000000000008ull: return "BeamApiCommunicationError";
    case 0x0004000000000009ull: return "BeamUnauthorized";
    case 0x000400000000000Aull: return "BeamInvalidData";
    case 0x000400000000000Bull: return "BeamInvalidAccessToken";
    case 0x000400000000000Cull: return "BeamInvalidOrMissingAccessApiKey";
    case 0x000400000000000Dull: return "BeamInvalidOrMissingServerApiKey";
    case 0x000400000000000Eull: return "BeamInvalidServerApiKeyPermission";
    case 0x000400000000000Full: return "BeamNoServerApiKeyPermission";
    case 0x0004000000000010ull: return "BeamInvalidServerApiKeyForRemoteAddress";
    case 0x0004000000000011ull: return "BeamAccountIsGloballyBanned";
    case 0x0004000000000012ull: return "BeamAccountIsBannedFromProduct";
    case 0x0004000000000013ull: return "BeamAccountIsNotCoppaCompliant";
    case 0x0004000000000014ull: return "BeamIncorrectPassword";
    case 0x0004000000000015ull: return "BeamAccountisBannedFromProductWithExpiration";
    case 0x0004000000000016ull: return "BeamInvalidCredentials";
    case 0x0004000000000017ull: return "BeamForbidden";
    case 0x0004000000000018ull: return "BeamDeviceBlocked";
    case 0x0004000000000019ull: return "BeamUnknownEndpoint";
    case 0x000400000000001Aull: return "BeamObjectNotFound";
    case 0x000400000000001Bull: return "BeamUnkownAccount";
    case 0x000400000000001Cull: return "BeamMethodNotAllowed";
    case 0x000400000000001Dull: return "BeamConflict";
    case 0x000400000000001Eull: return "BeamObjectAlreadyExists";
    case 0x000400000000001Full: return "BeamUsernameAlreadyTaken";
    case 0x0004000000000020ull: return "BeamEmailAddressAlreadyTaken";
    case 0x0004000000000021ull: return "BeamInvalidUsername";
    case 0x0004000000000022ull: return "BeamInvalidPassword";
    case 0x0004000000000023ull: return "BeamInvalidEmailAddress";
    case 0x0004000000000024ull: return "BeamInvalidLegalDocumentIds";
    case 0x0004000000000025ull: return "BeamInvalidCountry";
    case 0x0004000000000026ull: return "BeamInvalidCoppaCompliant";
    case 0x0004000000000027ull: return "BeamInvalidSecretAnswer1";
    case 0x0004000000000028ull: return "BeamInvalidSecretAnswer2";
    case 0x0004000000000029ull: return "BeamInvalidLanguage";
    case 0x000400000000002Aull: return "BeamErrorVerifyingExternalAuthentication";
    case 0x000400000000002Bull: return "BeamUnprocessableEntity";
    case 0x000400000000002Cull: return "BeamInvalidObjectData";
    case 0x000400000000002Dull: return "BeamTooManyRequests";
    case 0x000400000000002Eull: return "BeamServerError";
    case 0x000400000000002Full: return "BeamOperationalError";
    case 0x0004000000000030ull: return "BeamVerificationResendFailure";
    case 0x0004000000000031ull: return "BeamInvalidRequest";
    case 0x0005000000000000ull: return "UslMaintenance";
    case 0x0005000000000001ull: return "UslServiceDisabled";
    case 0x0005000000000002ull: return "UslParameterInvalidOrMissing";
    case 0x0005000000000003ull: return "UslProfanityOrInvalidHeaderOrParameter";
    case 0x0005000000000004ull: return "UslInvalidInputReceived";
    case 0x0005000000000005ull: return "UslSyntaxErrorInJson";
    case 0x0005000000000006ull: return "UslInvalidUrl";
    case 0x0005000000000007ull: return "UslServiceRateExceeded";
    case 0x0005000000000008ull: return "UslUserRateExceeded";
    case 0x0005000000000009ull: return "UslInternalOrCommunicationError";
    case 0x000500000000000Aull: return "UslCouldNotInitializeMemcached";
    case 0x000500000000000Bull: return "UslFailedToSetStatusInMemcached";
    case 0x000500000000000Cull: return "UslFailedToGetStatusInMemcached";
    case 0x000500000000000Dull: return "UslInternalConnectionError";
    case 0x000500000000000Eull: return "UslInternalServerError";
    case 0x000500000000000Full: return "UslInvalidCaptcha";
    case 0x0005000000000010ull: return "UslUsernameAlreadyTaken";
    case 0x0005000000000011ull: return "UslEmailAlreadyTaken";
    case 0x0005000000000012ull: return "UslInvalidCredentials";
    case 0x0005000000000013ull: return "UslObjectNotFound";
    case 0x0005000000000014ull: return "UslErrorVerifyingExternalAuthentication";
    case 0x0005000000000015ull: return "UslGameAccountsLinkConflictError";
    case 0x0006000000000000ull: return "EntAccessNotAllowed";
    case 0x0006000000000001ull: return "EntEmptyResultList";
    case 0x0006000000000002ull: return "EntPublisherNotFound";
    case 0x0006000000000003ull: return "EntPublisherNull";
    case 0x0006000000000004ull: return "EntPublisherNameNotUnique";
    case 0x0006000000000005ull: return "EntPublisherNameInvalid";
    case 0x0006000000000006ull: return "EntPublisherDescriptionInvalid";
    case 0x0006000000000007ull: return "EntFranchiseNotFound";
    case 0x0006000000000008ull: return "EntFranchiseNull";
    case 0x0006000000000009ull: return "EntFranchiseAndPublisherNameCombinationNotUnique";
    case 0x000600000000000Aull: return "EntFranchiseNameInvalid";
    case 0x000600000000000Bull: return "EntFranchiseDescriptionInvalid";
    case 0x000600000000000Cull: return "EntFranchisePublisherNull";
    case 0x000600000000000Dull: return "EntProductNotFound";
    case 0x000600000000000Eull: return "EntProductNull";
    case 0x000600000000000Full: return "EntProductAndFranchiseNameCombinationNotUnique";
    case 0x0006000000000010ull: return "EntProductNameInvalid";
    case 0x0006000000000011ull: return "EntProductDescriptionInvalid";
    case 0x0006000000000012ull: return "EntProductFranchiseNull";
    case 0x0006000000000013ull: return "EntCategoryNotFound";
    case 0x0006000000000014ull: return "EntCategoryNull";
    case 0x0006000000000015ull: return "EntCategoryNameNotUnique";
    case 0x0006000000000016ull: return "EntCategoryNameInvalid";
    case 0x0006000000000017ull: return "EntCategoryDescriptionInvalid";
    case 0x0006000000000018ull: return "EntEntitlementNotFound";
    case 0x0006000000000019ull: return "EntEntitlementNotActive";
    case 0x000600000000001Aull: return "EntEntitlementNull";
    case 0x000600000000001Bull: return "EntEntitlementProductDoesNotBelongToFranchise";
    case 0x000600000000001Cull: return "EntEntitlementFranchiseDoesNotBelongToPublisher";
    case 0x000600000000001Dull: return "EntEntitlementBusinessIdNotUnique";
    case 0x000600000000001Eull: return "EntEntitlementNotUnique";
    case 0x000600000000001Full: return "EntEntitlementNameNotValid";
    case 0x0006000000000020ull: return "EntEntitlementDescriptionNotValid";
    case 0x0006000000000021ull: return "EntEntitlementPlatformNotValid";
    case 0x0006000000000022ull: return "EntEntitlementBusinessIdNotValid";
    case 0x0006000000000023ull: return "EntEntitlementPublisherNull";
    case 0x0006000000000024ull: return "EntEntitlementFranchiseNull";
    case 0x0006000000000025ull: return "EntEntitlementProductNull";
    case 0x0006000000000026ull: return "EntEntitlementCategoryNull";
    case 0x0006000000000027ull: return "EntEntitlementStatusNotChangeable";
    case 0x0006000000000028ull: return "EntEntitlementMappingNotFound";
    case 0x0006000000000029ull: return "EntEntitlementMappingNull";
    case 0x000600000000002Aull: return "EntEntitlementMappingBuidNull";
    case 0x000600000000002Bull: return "EntEntitlementMappingExistAndActive";
    case 0x000600000000002Cull: return "EntBuildAndEntitlementCombinationNotUnique";
    case 0x000600000000002Dull: return "EntBuidNotValid";
    case 0x000600000000002Eull: return "EntEntitlementInactive";
    case 0x000600000000002Full: return "EntKeycodeNotFound";
    case 0x0006000000000030ull: return "EntKeycodeNull";
    case 0x0006000000000031ull: return "EntKeycodeAlreadyInUse";
    case 0x0006000000000032ull: return "EntKeycodeInactive";
    case 0x0006000000000033ull: return "EntDatabaseNotSupported";
    case 0x0006000000000034ull: return "EntKeycodeNotInStored";
    case 0x0006000000000035ull: return "EntKeybatchNotFound";
    case 0x0006000000000036ull: return "EntKeybatchNull";
    case 0x0006000000000037ull: return "EntKeybatchPublisherMissing";
    case 0x0006000000000038ull: return "EntKeybatchFormatMissing";
    case 0x0006000000000039ull: return "EntKeybatchFormatNotValid";
    case 0x000600000000003Aull: return "EntKeybatchSizeRestrictedTo10Millions";
    case 0x000600000000003Bull: return "EntKeybatchSizeMissing";
    case 0x000600000000003Cull: return "EntRequestedSizeLowerThanStoredSize";
    case 0x000600000000003Dull: return "EntKeybatchStartDateAfterEndDate";
    case 0x000600000000003Eull: return "EntKeybatchSizeZeroOrLess";
    case 0x000600000000003Full: return "EntKeybatchComplatedLessThanZero";
    case 0x0006000000000040ull: return "EntKeybatchGenerationNotPossible";
    case 0x0006000000000041ull: return "EntKeybatchDescriptionNotValid";
    case 0x0006000000000042ull: return "EntRedemptionNotValid";
    case 0x0006000000000043ull: return "EntRedemptionAlreadyRevoked";
    case 0x0006000000000044ull: return "EntRedemptionStartDateNotReached";
    case 0x0006000000000045ull: return "EntRedemptionEndDateReached";
    case 0x0006000000000046ull: return "EntRestrictionSetStartDatePrecedingEndDate";
    case 0x0006000000000047ull: return "EntRestrictionSetPublisherNull";
    case 0x0006000000000048ull: return "EntRestrictionSetNameNotUnique";
    case 0x0006000000000049ull: return "EntRestrictionSetDescriptionNotValid";
    case 0x000600000000004Aull: return "EntRestrictionSetNameNotValid";
    case 0x000600000000004Bull: return "EntRestrictionSetNotFound";
    case 0x000600000000004Cull: return "EntRestrictionSetNull";
    case 0x000600000000004Dull: return "EntLoginNull";
    case 0x000600000000004Eull: return "EntLoginEmailNotUnique";
    case 0x000600000000004Full: return "EntLoginNotFound";
    case 0x0006000000000050ull: return "EntLoginNameNotValid";
    case 0x0006000000000051ull: return "EntLoginDescriptionNotValid";
    case 0x0006000000000052ull: return "EntLoginPassNotValid";
    case 0x0006000000000053ull: return "EntLoginEmailNotValid";
    case 0x0007000000000000ull: return "UgcContentIdNotFound";
    case 0x0007000000000001ull: return "UgcInvalidToken";
    case 0x0007000000000002ull: return "UgcMaximumMediaReached";
    case 0x0007000000000003ull: return "UgcInsufficientDataProvidedToInitiateUpload";
    case 0x0007000000000004ull: return "UgcUploadAlreadyInProgressForContent";
    case 0x0007000000000005ull: return "UgcUploadNotStartedForContent";
    case 0x0007000000000006ull: return "UgcUploadedPartCountNotMatchExpectedCount";
    case 0x0007000000000007ull: return "UgcChecksumFailure";
    case 0x0007000000000008ull: return "UgcInvalidActionOnNonActiveUpload";
    case 0x0007000000000009ull: return "UgcValidationError";
    case 0x000700000000000Aull: return "UgcModDataBackendUploadError";
    case 0x000700000000000Bull: return "UgcImageOrMediaBackendUploadError";
    case 0x000700000000000Cull: return "UgcFileReconstructionFailed";
    case 0x000700000000000Dull: return "UgcRequestInvalid";
    case 0x000700000000000Eull: return "UgcUserNotAllowedToAccessContent";
    case 0x000700000000000Full: return "UgcContentNameIsNotUnique";
    case 0x0007000000000010ull: return "UgcUserNotAllowedToAccessUserInfo";
    case 0x0007000000000011ull: return "UgcContentDoesNotExist";
    case 0x0007000000000012ull: return "UgcUserDoesNotExist";
    case 0x0007000000000013ull: return "UgcContentOrSubscriptionDoesNotExist";
    case 0x0007000000000014ull: return "UgcUserAlreadySubscribedToContent";
    case 0x0007000000000015ull: return "UgcUserNotSubscribedToContent";
    case 0x0007000000000016ull: return "UgcUserNotAllowedToCreateContent";
    case 0x0007000000000017ull: return "UgcUsernameOrEmailAddressAlreadyInUse";
    case 0x0007000000000018ull: return "UgcAccountCreationNotAllowed";
    case 0x0007000000000019ull: return "UgcUserNotAllowedToCreateAccounts";
    case 0x000700000000001Aull: return "UgcUserNotAllowedToManageSubscriptions";
    case 0x000700000000001Bull: return "UgcSubscriptioAlreadyExistsOrMaxSubscriptionReached";
    case 0x000700000000001Cull: return "UgcUserNotAllowedToManageProperties";
    case 0x000700000000001Dull: return "UgcUserNotAllowedToGetNotifications";
    case 0x000700000000001Eull: return "UgcInboxDoesNotExist";
    case 0x000700000000001Full: return "UgcUserNotAllowedTomarkNotificationAsRead";
    case 0x0007000000000020ull: return "UgcNotificationDoesNotExist";
    case 0x0007000000000021ull: return "UgcAddReleaseNotesBadRequest";
    case 0x0007000000000022ull: return "UgcAddReleaseNotesUnauthorized";
    case 0x0007000000000023ull: return "UgcAddReleaseNotesNotFound";
    case 0x0007000000000024ull: return "UgcGetReleaseNotesBadRequest";
    case 0x0007000000000025ull: return "UgcGetReleaseNotesUnauthorized";
    case 0x0007000000000026ull: return "UgcGetReleaseNotesNotFound";
    case 0x0007000000000027ull: return "UgcMediaEditBadRequest";
    case 0x0007000000000028ull: return "UgcMediaEditUnauthorized";
    case 0x0007000000000029ull: return "UgcMediaEditNotFound";
    case 0x000700000000002Aull: return "UgcFollowContentBadRequest";
    case 0x000700000000002Bull: return "UgcFollowContentUnauthorized";
    case 0x000700000000002Cull: return "UgcFollowContentNotFound";
    case 0x000700000000002Dull: return "UgcUnfollowContentBadRequest";
    case 0x000700000000002Eull: return "UgcUnfollowContentUnauthorized";
    case 0x000700000000002Full: return "UgcUnfollowContentNotFound";
    case 0x0007000000000030ull: return "UgcListFollowedContentBadRequest";
    case 0x0007000000000031ull: return "UgcListFollowedContentUnauthorized";
    case 0x0007000000000032ull: return "UgcListFollowedContentNotFound";
    case 0x0007000000000033ull: return "UgcFollowAuthorBadRequest";
    case 0x0007000000000034ull: return "UgcFollowAuthorUnauthorized";
    case 0x0007000000000035ull: return "UgcFollowAuthorNotFound";
    case 0x0007000000000036ull: return "UgcUserAlreadyFollowingAuthor";
    case 0x0007000000000037ull: return "UgcUnfollowAuthorBadRequest";
    case 0x0007000000000038ull: return "UgcUnfollowAuthorUnauthorized";
    case 0x0007000000000039ull: return "UgcUnfollowAuthorNotFound";
    case 0x000700000000003Aull: return "UgcUserNotFollowingAuthor";
    case 0x000700000000003Bull: return "UgcListFollowedAuthorBadRequest";
    case 0x000700000000003Cull: return "UgcListFollowedAuthorUnauthorized";
    case 0x000700000000003Dull: return "UgcListFollowedAuthorNotFound";
    case 0x000700000000003Eull: return "UgcRateContentBadRequest";
    case 0x000700000000003Full: return "UgcRateContentUnauthorized";
    case 0x0007000000000040ull: return "UgcRateContentNotFound";
    case 0x0007000000000041ull: return "UgcGetRatingBadRequest";
    case 0x0007000000000042ull: return "UgcGetRatingUnauthorized";
    case 0x0007000000000043ull: return "UgcGetRatingNotFound";
    case 0x0007000000000044ull: return "UgcCreateNotificationBadRequest";
    case 0x0007000000000045ull: return "UgcCreateNotificationUnauthorized";
    case 0x0007000000000046ull: return "UgcCreateNotificationNotFound";
    case 0x0007000000000047ull: return "UgcGetNotificationsBadRequest";
    case 0x0007000000000048ull: return "UgcGetNotificationsUnauthorized";
    case 0x0007000000000049ull: return "UgcGetNotificationsNotFound";
    case 0x000700000000004Aull: return "UgcReadNotificationBadRequest";
    case 0x000700000000004Bull: return "UgcReadNotificationUnauthorized";
    case 0x000700000000004Cull: return "UgcReadNotificationNotFound";
    case 0x000700000000004Dull: return "UgcGetCommentListBadRequest";
    case 0x000700000000004Eull: return "UgcGetCommentListUnauthorized";
    case 0x000700000000004Full: return "UgcGetCommentListNotFound";
    case 0x0007000000000050ull: return "UgcPostCommentListBadRequest";
    case 0x0007000000000051ull: return "UgcPostCommentListUnauthorized";
    case 0x0007000000000052ull: return "UgcPostCommentListNotFound";
    case 0x0007000000000053ull: return "UgcPostCommentConflict";
    case 0x0007000000000054ull: return "UgcSinglePlatformAllowed";
    case 0x0007000000000055ull: return "UgcModNotAvailable";
    case 0x0007000000000056ull: return "UgcRequiresSteamLinkedAccount";
    case 0x0007000000000057ull: return "UgcModCannotMarkPublic";
    case 0x0007000000000058ull: return "UgcWIPModeCannotBeRated";
    case 0x0007000000000059ull: return "UgcCommentDoesNotExist";
    case 0x000700000000005Aull: return "UgcUserNotAdmin";
    case 0x000700000000005Bull: return "UgcNotAuthenticated";
    case 0x000700000000005Cull: return "UgcAccessToModerateContentUnauthorized";
    case 0x000700000000005Dull: return "UgcContentNotInModeration";
    case 0x000700000000005Eull: return "UgcUnableToAccessContent";
    case 0x000700000000005Full: return "UgcRequiresValidCreationClubUser";
    case 0x0007000000000060ull: return "UgcMustBeSubscribedToRate";
    case 0x0007000000000061ull: return "UgcAuthorEmailNotCreationClubMember";
    case 0x0007000000000062ull: return "UgcAuthorEmailRequired";
    case 0x0007000000000063ull: return "UgcCannotSubscribeToCreationClubMod";
    case 0x0007000000000064ull: return "UgcCannotUnsubscribeFromCreationClubMod";
    case 0x0007000000000065ull: return "UgcPurchaseRequiredBeforeRating";
    case 0x0007000000000066ull: return "UgcInvalidAuthorEmail";
    case 0x0007000000000067ull: return "UgcUnknownImageSize";
    case 0x0007000000000068ull: return "IllegalOperationOnBriefContent";
    case 0x0007000000000069ull: return "NoFile";
    case 0x0008000000000000ull: return "NotificationTerminated";
    case 0x0008000000000001ull: return "NotificationResumed";
    case 0x0009000000000000ull: return "FriendsInternalServerError";
    case 0x0009000000000001ull: return "FriendsMissingHeader";
    case 0x0009000000000002ull: return "FriendsInvalidHeader";
    case 0x0009000000000003ull: return "FriendsMissingBodyField";
    case 0x0009000000000004ull: return "FriendsInvalidParameter";
    case 0x0009000000000005ull: return "FriendsMissingUrlParameter";
    case 0x0009000000000006ull: return "FriendsInvalidJsonBody";
    case 0x0009000000000007ull: return "FriendsConnectionErrorVerifyingBeamAccessToken";
    case 0x0009000000000008ull: return "FriendsUnspecifiedErrorVerifyingBeamAccessToken";
    case 0x0009000000000009ull: return "FriendsParameterDetailHasUnexpectedValue";
    case 0x000900000000000Aull: return "FriendsParameterStartKeysMustBeJsonObject";
    case 0x000900000000000Bull: return "FriendsParameterBuidsMustBeList";
    case 0x000900000000000Cull: return "FriendsParameterBuidsCannotBeEmptyList";
    case 0x000900000000000Dull: return "FriendsParameterBuidsMustBeJsonObject";
    case 0x000900000000000Eull: return "FriendsErrorCreatingFriendRequestForBuid";
    case 0x000900000000000Full: return "FriendsInvalidBuidFriendRequestNotSent";
    case 0x0009000000000010ull: return "FriendsPostOnPartyShouldNotHaveId";
    case 0x0009000000000011ull: return "FriendsUserCannotBlockUnblockSelf";
    case 0x0009000000000012ull: return "FriendsInvalidBuid";
    case 0x0009000000000013ull: return "FriendsDetailLevelDoesNotExist";
    case 0x0009000000000014ull: return "FriendsParameterMessagesMustBeList";
    case 0x0009000000000015ull: return "FriendsInternalErrorCreatingMessage";
    case 0x0009000000000016ull: return "FriendsParameterMessagesContainsInvalidMessage";
    case 0x0009000000000017ull: return "FriendsInvalidScheme";
    case 0x0009000000000018ull: return "FriendsInternalServiceError";
    case 0x0009000000000019ull: return "FriendsInvalidMethodOnEndpoint";
    case 0x000900000000001Aull: return "FriendsBlockedUsersNotMessaged";
    case 0x000900000000001Bull: return "FriendsPlatformDoesNotExist";
    case 0x000900000000001Cull: return "FriendsTornadoInternalError";
    case 0x000900000000001Dull: return "FriendsSearchTermTooShort";
    case 0x000900000000001Eull: return "FriendsUnspecifiedBeamError";
    case 0x000900000000001Full: return "FriendsMessageStatusDoesNotExist";
    case 0x0009000000000020ull: return "FriendsMessageDoesNotExist";
    case 0x0009000000000021ull: return "FriendsCanOnlyUpdateStatusOfOwnMessages";
    case 0x0009000000000022ull: return "FriendsInvalidMuid";
    case 0x0009000000000023ull: return "FriendsMultipleFailures";
    case 0x0009000000000024ull: return "FriendsDatabaseTimeout";
    case 0x0009000000000025ull: return "FriendsSessionIdNotFound";
    case 0x0009000000000026ull: return "FriendsMissingRequiredHeader";
    case 0x0009000000000027ull: return "FriendsParameterIdsMustBeStrings";
    case 0x0009000000000028ull: return "FriendsCanOnlyDeleteOwnMessages";
    case 0x0009000000000029ull: return "FriendsInternalTimeoutError";
    case 0x000900000000002Aull: return "FriendsInvalidProductId";
    case 0x000900000000002Bull: return "FriendsStatusTooLong";
    case 0x000900000000002Cull: return "FriendsNotAllowedOnNonFriends";
    case 0x000900000000002Dull: return "FriendsRefreshNotAllowForPlatform";
    case 0x000900000000002Eull: return "FriendsAlreadyFriend";
    case 0x000900000000002Full: return "FriendsBeamTimeout";
    case 0x0009000000000030ull: return "FriendsParameterStartKeysNotFound";
    case 0x0009000000000031ull: return "FriendsMissingRequiredBodyField";
    case 0x0009000000000032ull: return "FriendsBodyFieldMustBeString";
    case 0x0009000000000033ull: return "FriendsInvalidServerKey";
    case 0x0009000000000034ull: return "FriendsInvalidFacebookAppInfo";
    case 0x0009000000000035ull: return "FriendsUnregisteredFacebookApp";
    case 0x0009000000000036ull: return "FriendsOnlyOneArgumentAllowed";
    case 0x0009000000000037ull: return "FriendsActionNotAllowedOnOwnBuid";
    case 0x0009000000000038ull: return "FriendsConcurrentModification";
    case 0x0009000000000039ull: return "FriendsLimitOfMaxBatchReached";
    case 0x000900000000003Aull: return "FriendsBeamObjectNotFound";
    case 0x000900000000003Bull: return "FriendsFriendRequestNotFound";
    case 0x000900000000003Cull: return "FriendsFacebookAppAlreadyRegistered";
    case 0x000900000000003Dull: return "FriendsInvalidKeyId";
    case 0x000900000000003Eull: return "FriendsKeyIdNotFound";
    case 0x000900000000003Full: return "FriendsInvalidMessageInfo";
    case 0x0009000000000040ull: return "FriendsPrivacyRestriction";
    case 0x0009000000000041ull: return "FriendsFriendsLimitExceeded";
    case 0x000A000000000000ull: return "FriendsSuccess";
    case 0x000A000000000001ull: return "FriendsPartialSuccess";
    case 0x000A000000000002ull: return "FriendsBatchSuccess";
    case 0x000A000000000003ull: return "FriendsRequestCreated";
    case 0x000A000000000004ull: return "FriendsFriendshipCreated";
    case 0x000A000000000005ull: return "FriendsCreated";
    case 0x000A000000000006ull: return "FriendsNoContent";
    case 0x000B000000000000ull: return "CloudSaveNoFileToDownload";
    case 0x000B000000000001ull: return "CloudSaveDisabled";
    case 0x000B000000000002ull: return "CloudSaveInvalidConfiguration";
    case 0x000B000000000003ull: return "CloudSaveConfigurationDoesNotExist";
    case 0x000B000000000004ull: return "CloudSaveLimitExceeded";
    case 0x000B000000000005ull: return "CloudSaveInProgress";
    case 0x000B000000000006ull: return "CloudSaveRateLimitExceeded";
    case 0x000B000000000007ull: return "CloudSaveInvalidName";
    case 0x000B000000000008ull: return "CloudSaveInvalidId";
    case 0x000B000000000009ull: return "CloudSaveInvalidPlatform";
    case 0x000B00000000000Aull: return "CloudSaveFileVersionFieldEmpty";
    case 0x000C000000000000ull: return "CdpBadRequest";
    case 0x000C000000000001ull: return "CdpUnauthorized";
    case 0x000C000000000002ull: return "CdpForbidden";
    case 0x000C000000000003ull: return "CdpNotFound";
    case 0x000C000000000004ull: return "CdpInsecureRequestOrMissingAuth";
    case 0x000C000000000005ull: return "CdpAuthFailedOrMissingAuth";
    case 0x000C000000000006ull: return "CdpNotAuthorizedForThisEnvironment";
    case 0x000C000000000007ull: return "CdpNonEmptyAccountStatus";
    case 0x000C000000000008ull: return "CdpBranchNotAvailableOrNoBuildAssignedToBranch";
    case 0x000C000000000009ull: return "CdpFailedToRetrieveGamecodeFromOAuthNoClientIdSet";
    case 0x000D000000000000ull: return "PresenceUnauthorized";
    case 0x000D000000000005ull: return "PresenceInvalidStatusForUpdate";
    case 0x000D000000000004ull: return "PresenceCustomDataError";
    case 0x000D000000000003ull: return "PresenceNoGameStatusFoundForProduct";
    case 0x000D000000000002ull: return "PresenceInvalidJSONBody";
    case 0x000D000000000001ull: return "PresenceGameStatusNotFound";
    case 0x000E000000000000ull: return "VCCSMTXGenericPurchaseURLCreationFailed";
    case 0x000F000000000003ull: return "VCCSCatalogInvalidRowValues";
    case 0x000F000000000002ull: return "VCCSCatalogMissingArguments";
    case 0x000F000000000001ull: return "VCCSCatalogItemNotFound";
    case 0x000F000000000000ull: return "VCCSCatalogNotFound";
    case 0x000E000000000001ull: return "VCCSMTXGenericUnauthorizedCatalog";
    case 0x0010000000000000ull: return "VCCSWalletInvalidCurrencyId";
    case 0x0010000000000003ull: return "VCCSWalletInsufficientBalance";
    case 0x0010000000000002ull: return "VCCSWalletDuplicateTransactionId";
    case 0x0010000000000001ull: return "VCCSWalletMissingArguments";
    case 0x0011000000000000ull: return "VCCSFulfillmentNotFound";
    case 0x0011000000000001ull: return "VCCSFulfillmentIncomplete";
    case 0x0011000000000002ull: return "VCCSFulfillmentAlreadyFulfilledAndActive";
    case 0x0011000000000003ull: return "VCCSFulfillmentInvalidPlatform";
    case 0x0011000000000004ull: return "VCCSFulfillmentInvalidToken";
    case 0x0011000000000005ull: return "VCCSFulfillmentPS4ServiceUnavailable";
    case 0x0011000000000006ull: return "VCCSFulfillmentCatalogNotFound";
    case 0x0011000000000007ull: return "VCCSFulfillmentXboxProductIdNotSet";
    case 0x0012000000000000ull: return "VCCSMTXCatalogItemNotFound";
    case 0x0012000000000001ull: return "VCCSMTXCatalogPriceNotFound";
    case 0x0012000000000002ull: return "VCCSMTXCatalogItemNotPublished";
    case 0x0012000000000003ull: return "VCCSMTXNotFound";
    case 0x0012000000000004ull: return "VCCSMTXCatalogNotPublished";
    case 0x0012000000000005ull: return "VCCSMTXDatabaseConflict";
    case 0x0012000000000006ull: return "VCCSMTXCurrencyMissingArguments";
    case 0x0012000000000007ull: return "VCCSMTXCurrencyIdInvalid";
    case 0x0012000000000008ull: return "VCCSMTXUserWalletNotFound";
    case 0x0012000000000009ull: return "VCCSMTXUserWalletInsufficientBalance";
    case 0x001200000000000Aull: return "VCCSMTXFulfillmentNotFound";
    case 0x001200000000000Bull: return "VCCSMTXFulfillItemAlreadyFulfilledAndActive";
    case 0x001200000000000Cull: return "VCCSMTXDuplicateTransactionId";
    case 0x0013000000000008ull: return "TitleStorageNotFound";
    case 0x0016000000000000ull: return "DecompressionError";
    case 0x0015000000000000ull: return "DecryptionError";
    case 0x0014000000000000ull: return "GeoIpFailedToRetrieveInformation";
    case 0x0017000000000000ull: return "InvalidDownloader";
    case 0x0017000000000001ull: return "InvalidUploader";
    case 0x0017000000000002ull: return "IllegalFileOperation";
    case 0x0017000000000003ull: return "NotFound";
    case 0x0017000000000004ull: return "InvalidBranchStructure";
    case 0x0017000000000005ull: return "FileError";
    case 0x0017000000000006ull: return "InvalidChunkSize";
    case 0x0017000000000007ull: return "InvalidFileSize";
    case 0x0018000000000000ull: return "InternalSocketFailure";
    case 0x0019000000000003ull: return "InternalWebSocketDecodeExtraSizeMismatch";
    case 0x0019000000000002ull: return "InternalWebSocketInvalidHandshake";
    case 0x0019000000000001ull: return "InternalWebSocketClosed";
    case 0x0019000000000000ull: return "InternalWebSocketFailure";
    case 0x0018000000000001ull: return "InternalSocketTerminated";
    case 0x001A000000000000ull: return "InternalWindowsNotEnoughMemory";
    case 0x001A000000000001ull: return "InternalWindowsInsufficientBuffer";
    case 0x001A000000000002ull: return "InternalWindowsInvalidHandle";
    case 0x001A000000000003ull: return "InternalWindowsNoMoreFiles";
    case 0x001A000000000004ull: return "InternalWindowsNoMoreItems";
    case 0x001A000000000005ull: return "InternalWindowsNotSupported";
    case 0x001A000000000006ull: return "InternalWindowsInvalidArgument";
    case 0x001B000000000000ull: return "InternalWinHttpOutOfHandles";
    case 0x001B000000000001ull: return "InternalWinHttpInternalError";
    case 0x001B000000000002ull: return "InternalWinHttpInvalidOption";
    case 0x001B000000000003ull: return "InternalWinHttpOptionNotSettable";
    case 0x001B000000000004ull: return "InternalWinHttpShutdown";
    case 0x001B000000000005ull: return "InternalWinHttpLoginFailure";
    case 0x001B000000000006ull: return "InternalWinHttpIncorrectHandleType";
    case 0x001B000000000007ull: return "InternalWinHttpIncorrectHandleState";
    case 0x001B000000000008ull: return "InternalWinHttpConnectionError";
    case 0x001B000000000009ull: return "InternalWinHttpResendRequest";
    case 0x001B00000000000Aull: return "InternalWinHttpClientAuthCertNeeded";
    case 0x001B00000000000Bull: return "InternalWinHttpCannotCallBeforeOpen";
    case 0x001B00000000000Cull: return "InternalWinHttpCannotCallBeforeSend";
    case 0x001B00000000000Dull: return "InternalWinHttpCannotCallAfterSend";
    case 0x001B00000000000Eull: return "InternalWinHttpCannotCallAfterOpen";
    case 0x001B00000000000Full: return "InternalWinHttpHeaderNotFound";
    case 0x001B000000000010ull: return "InternalWinHttpInvalidServerResponse";
    case 0x001B000000000011ull: return "InternalWinHttpInvalidHeader";
    case 0x001B000000000012ull: return "InternalWinHttpInvalidQueryRequest";
    case 0x001B000000000013ull: return "InternalWinHttpHeaderAlreadyExists";
    case 0x001B000000000014ull: return "InternalWinHttpRedirectFailed";
    case 0x001B000000000015ull: return "InternalWinHttpAutoProxyServiceError";
    case 0x001B000000000016ull: return "InternalWinHttpBadAutoProxyScript";
    case 0x001B000000000017ull: return "InternalWinHttpUnableToDownloadScript";
    case 0x001B000000000018ull: return "InternalWinHttpUnhandledScriptType";
    case 0x001B000000000019ull: return "InternalWinHttpScriptExecutionError";
    case 0x001B00000000001Aull: return "InternalWinHttpNotInitialized";
    case 0x001B00000000001Bull: return "InternalWinHttpSecureFailure";
    case 0x001B00000000001Cull: return "InternalWinHttpSecureCertDateInvalid";
    case 0x001B00000000001Dull: return "InternalWinHttpSecureCertCnInvalid";
    case 0x001B00000000001Eull: return "InternalWinHttpSecureInvalidCa";
    case 0x001B00000000001Full: return "InternalWinHttpSecureCertRevFailed";
    case 0x001B000000000020ull: return "InternalWinHttpSecureChannelError";
    case 0x001B000000000021ull: return "InternalWinHttpSecureInvalidCert";
    case 0x001B000000000022ull: return "InternalWinHttpSecureCertRevoked";
    case 0x001B000000000023ull: return "InternalWinHttpSecureCertWrongUsage";
    case 0x001B000000000024ull: return "InternalWinHttpAutoDetectionFailed";
    case 0x001B000000000025ull: return "InternalWinHttpHeaderCountExceeded";
    case 0x001B000000000026ull: return "InternalWinHttpHeaderSizeOverflow";
    case 0x001B000000000027ull: return "InternalWinHttpChunkedEncodingHeaderSizeOverflow";
    case 0x001B000000000028ull: return "InternalWinHttpResponseDrainOverflow";
    case 0x001B000000000029ull: return "InternalWinHttpClientCertNoPrivateKey";
    case 0x001B00000000002Aull: return "InternalWinHttpClientCertNoAccessKey";
    case 0x001C000000000000ull: return "InternalWSAInvalidHandle";
    case 0x001C000000000001ull: return "InternalWSANotEnoughMemory";
    case 0x001C000000000002ull: return "InternalWSAInvalidParameter";
    case 0x001C000000000003ull: return "InternalWSAEIntr";
    case 0x001C000000000004ull: return "InternalWSAEAccess";
    case 0x001C000000000005ull: return "InternalWSAEFault";
    case 0x001C000000000006ull: return "InternalWSAEInval";
    case 0x001C000000000007ull: return "InternalWSAEMFile";
    case 0x001C000000000008ull: return "InternalWSAEWouldBlock";
    case 0x001C000000000009ull: return "InternalWSAEInProgress";
    case 0x001C00000000000Aull: return "InternalWSAEAlready";
    case 0x001C00000000000Bull: return "InternalWSAENotSock";
    case 0x001C00000000000Cull: return "InternalWSAEMsgSize";
    case 0x001C00000000000Dull: return "InternalWSAEPrototype";
    case 0x001C00000000000Eull: return "InternalWSAEProtoNoSupport";
    case 0x001C00000000000Full: return "InternalWSAESocktNosupport";
    case 0x001C000000000010ull: return "InternalWSAEAFNoSupport";
    case 0x001C000000000011ull: return "InternalWSAEAddrInUse";
    case 0x001C000000000012ull: return "InternalWSAEAddrNotAvail";
    case 0x001C000000000013ull: return "InternalWSAENetDown";
    case 0x001C000000000014ull: return "InternalWSAENetUnreach";
    case 0x001C000000000015ull: return "InternalWSAEConnAborted";
    case 0x001C000000000016ull: return "InternalWSAEConnReset";
    case 0x001C000000000017ull: return "InternalWSAENoBufS";
    case 0x001C000000000018ull: return "InternalWSAEIsConn";
    case 0x001C000000000019ull: return "InternalWSAETimedOut";
    case 0x001C00000000001Aull: return "InternalWSAEConnRefused";
    case 0x001C00000000001Bull: return "InternalWSANotInitialized";
    case 0x001C00000000001Cull: return "InternalWSAEInvalidProcTable";
    case 0x001C00000000001Dull: return "InternalWSAEInvalidProvider";
    case 0x001C00000000001Eull: return "InternalWSAEProviderFailedInit";
    case 0x001C00000000001Full: return "InternalWSATypeNotFound";
    case 0x001C000000000020ull: return "InternalWSAHostNotFound";
    case 0x001C000000000021ull: return "InternalWSATryAgain";
    case 0x001C000000000022ull: return "InternalWSANoRecovery";
    case 0x001C000000000023ull: return "InternalWSANoData";
    case 0x001D000000000000ull: return "InternalWSecurityIContextExpired";
    case 0x001D000000000001ull: return "InternalWSecurityIRenegotiate";
    case 0x001D000000000002ull: return "InternalWSecurityEInsufficientMemory";
    case 0x001D000000000003ull: return "InternalWSecurityEInvalidHandle";
    case 0x001D000000000004ull: return "InternalWSecurityEUnsupportedFunction";
    case 0x001D000000000005ull: return "InternalWSecurityETargetUnknown";
    case 0x001D000000000006ull: return "InternalWSecurityEInternalError";
    case 0x001D000000000007ull: return "InternalWSecurityESecPackageNotfound";
    case 0x001D000000000008ull: return "InternalWSecurityENotOwner";
    case 0x001D000000000009ull: return "InternalWSecurityEInvalidToken";
    case 0x001D00000000000Aull: return "InternalWSecurityEQoPNotSupported";
    case 0x001D00000000000Bull: return "InternalWSecurityELogonDenied";
    case 0x001D00000000000Cull: return "InternalWSecurityEUnknownCredentials";
    case 0x001D00000000000Dull: return "InternalWSecurityENoCredentials";
    case 0x001D00000000000Eull: return "InternalWSecurityEMessageAltered";
    case 0x001D00000000000Full: return "InternalWSecurityEOutOfSequence";
    case 0x001D000000000010ull: return "InternalWSecurityENoAuthenticatingAuthority";
    case 0x001D000000000011ull: return "InternalWSecurityEContextExpired";
    case 0x001D000000000012ull: return "InternalWSecurityEIncompleteMessage";
    case 0x001D000000000013ull: return "InternalWSecurityEBufferTooSmall";
    case 0x001D000000000014ull: return "InternalWSecurityEWrongPrincipal";
    case 0x001D000000000015ull: return "InternalWSecurityEUntrustedRoot";
    case 0x001D000000000016ull: return "InternalWSecurityEDecryptFailure";
    case 0x001D000000000017ull: return "InternalWSecurityEAlgorithmMismatch";
    case 0x001D000000000018ull: return "InternalWSecurityECryptoSystemInvalid";
    case 0x001D000000000019ull: return "InternalWSecurityEApplicationProtocolMismatch";
    case 0x001E000000000000ull: return "UserFunctionError";
    case 0x001E000000000002ull: return "DurangoXboxLiveUserNotSignedIn";
    case 0x001E000000000001ull: return "DurangoXboxLiveUserInvalid";
    case 0x001F000000000000ull: return "InternalDurangoUnknown";
    case 0x001F000000000001ull: return "InternalDurangoUnexpected";
    case 0x001F000000000002ull: return "InternalDurangoFail";
    case 0x001F000000000003ull: return "InternalDurangoInvalidArg";
    case 0x001F000000000004ull: return "InternalDurangoAccessDenied";
    case 0x001F000000000005ull: return "InternalDurangoOutOfBounds";
    case 0x001F000000000006ull: return "InternalDurangoIllegalMethodCall";
    case 0x001F000000000007ull: return "InternalDurangoINetNoSession";
    case 0x001F000000000008ull: return "InternalDurangoINetDataNotAvailable";
    case 0x001F000000000009ull: return "InternalDurangoINetDownloadFailure";
    case 0x001F00000000000Aull: return "InternalDurangoINetAuthenticationRequired";
    case 0x001F00000000000Bull: return "InternalDurangoINetNoValidMedia";
    case 0x001F00000000000Cull: return "InternalDurangoINetInvalidRequest";
    case 0x001F00000000000Dull: return "InternalDurangoINetUnknownProtocol";
    case 0x001F00000000000Eull: return "InternalDurangoINetSecurityProblem";
    case 0x001F00000000000Full: return "InternalDurangoINetCannotLoadData";
    case 0x001F000000000010ull: return "InternalDurangoINetCannotInstantiateObject";
    case 0x001F000000000012ull: return "InternalDurangoINetInvalidCertificate";
    case 0x001F000000000013ull: return "InternalDurangoINetRedirectFailed";
    case 0x001F000000000014ull: return "InternalDurangoINetRedirectToDir";
    case 0x001F000000000015ull: return "InternalDurangoINetInternetOperationCancelled";
    case 0x001F000000000016ull: return "InternalDurangoINetInternetOperationTimeout";
    case 0x001F000000000017ull: return "InternalDurangoINetInternetBadURL";
    case 0x001F000000000018ull: return "InternalDurangoINetInternetInternetServiceUnavailable";
    case 0x001F000000000019ull: return "InternalDurangoINetUnknownClose";
    case 0x0020000000000000ull: return "OrbisMissingNpAuthTokenForSession";
    case 0x0020000000000001ull: return "OrbisMissingNpAuthTokenForVCCS";
    case 0x0021000000000000ull: return "InternalOrbisInvalid";
    case 0x0021000000000001ull: return "InternalOrbisShutdownInProgress";
    case 0x0021000000000002ull: return "InternalOrbisMissingEnvironment";
    case 0x0021000000000003ull: return "InternalOrbisUserServiceNotInitialized";
    case 0x0021000000000004ull: return "InternalOrbisUserServiceOperationNotSupported";
    case 0x0021000000000005ull: return "InternalOrbisNpUserSignedOut";
    case 0x0021000000000006ull: return "InternalOrbisNpRequestMax";
    case 0x0021000000000007ull: return "InternalOrbisNpGetAuthorizationError";
    case 0x0021000000000008ull: return "InternalOrbisNetEIntr";
    case 0x0021000000000009ull: return "InternalOrbisNetEBadF";
    case 0x002100000000000Aull: return "InternalOrbisNetENotEmpty";
    case 0x002100000000000Bull: return "InternalOrbisNetEFault";
    case 0x002100000000000Cull: return "InternalOrbisNetEInval";
    case 0x002100000000000Dull: return "InternalOrbisNetEMFile";
    case 0x002100000000000Eull: return "InternalOrbisNetEPipe";
    case 0x002100000000000Full: return "InternalOrbisNetEAgain";
    case 0x0021000000000010ull: return "InternalOrbisNetEProtoType";
    case 0x0021000000000011ull: return "InternalOrbisNetEProtoNoSupport";
    case 0x0021000000000012ull: return "InternalOrbisNetEAddrInUse";
    case 0x0021000000000013ull: return "InternalOrbisNetEAddrNotAvail";
    case 0x0021000000000014ull: return "InternalOrbisNetENetDown";
    case 0x0021000000000015ull: return "InternalOrbisNetENetUnreach";
    case 0x0021000000000016ull: return "InternalOrbisNetEConnAborted";
    case 0x0021000000000017ull: return "InternalOrbisNetEConnReset";
    case 0x0021000000000018ull: return "InternalOrbisNetENotConn";
    case 0x0021000000000019ull: return "InternalOrbisNetETimedOut";
    case 0x002100000000001Aull: return "InternalOrbisNetEHostDown";
    case 0x002100000000001Bull: return "InternalOrbisNetEHostUnreach";
    case 0x002100000000001Cull: return "InternalOrbisNetEnFile";
    case 0x002100000000001Dull: return "InternalOrbisNetENameTooLong";
    case 0x002100000000001Eull: return "InternalOrbisNetConnectionRefused";
    case 0x002100000000001Full: return "InternalOrbisNetEAdHoc";
    case 0x0021000000000020ull: return "InternalOrbisNetEInactiveDisabled";
    case 0x0021000000000021ull: return "InternalOrbisNetResolverEInternal";
    case 0x0021000000000022ull: return "InternalOrbisNetResolverEBusy";
    case 0x0021000000000023ull: return "InternalOrbisNetResolverENoSpace";
    case 0x0021000000000024ull: return "InternalOrbisNetResolverEPacket";
    case 0x0021000000000025ull: return "InternalOrbisNetResolverENoDNS";
    case 0x0021000000000026ull: return "InternalOrbisNetResolverETimedOut";
    case 0x0021000000000027ull: return "InternalOrbisNetResolverENoSupport";
    case 0x0021000000000028ull: return "InternalOrbisNetResolverEFormat";
    case 0x0021000000000029ull: return "InternalOrbisNetResolverEServerFailure";
    case 0x002100000000002Aull: return "InternalOrbisNetResolverENoHost";
    case 0x002100000000002Bull: return "InternalOrbisNetResolverENotImplement";
    case 0x002100000000002Cull: return "InternalOrbisNetResolverEServerRefused";
    case 0x002100000000002Dull: return "InternalOrbisNetResolverENoRecord";
    case 0x002100000000002Eull: return "InternalOrbisNetResolverEAlignment";
    case 0x002100000000002Full: return "InternalOrbisSslOutOfSize";
    case 0x0021000000000030ull: return "InternalOrbisHttpAlreadyInit";
    case 0x0021000000000031ull: return "InternalOrbisHttpBeforeInit";
    case 0x0021000000000032ull: return "InternalOrbisHttpBusy";
    case 0x0021000000000033ull: return "InternalOrbisHttpInvalidId";
    case 0x0021000000000034ull: return "InternalOrbisHttpInvalidVersion";
    case 0x0021000000000035ull: return "InternalOrbisHttpSsl";
    case 0x0021000000000036ull: return "InternalOrbisHttpEAgain";
    case 0x0021000000000037ull: return "InternalOrbisHttpProxy";
    case 0x0021000000000038ull: return "InternalOrbisHttpOutOfSize";
    case 0x0021000000000039ull: return "InternalOrbisHttpInvalidValue";
    case 0x002100000000003Aull: return "InternalOrbisHttpInvalidCert";
    case 0x002100000000003Bull: return "InternalOrbisHttpBeforeSend";
    case 0x002100000000003Cull: return "InternalOrbisHttpAfterSend";
    case 0x002100000000003Dull: return "InternalOrbisHttpReadByHead";
    case 0x002100000000003Eull: return "InternalOrbisHttpErrorTooLargeResponseHeader";
    case 0x00210000005A1000ull: return "InternalOrbisSysModuleInvalidValue";
    case 0x00210000005A10FFull: return "InternalOrbisSysModuleFatal";
    case 0x00210000005A1001ull: return "InternalOrbisSysModuleUnloaded";
    case 0x0022000000000000ull: return "InternalPOSIXError";
    case 0x0022000000000001ull: return "InternalPOSIXErrorEPERM";
    case 0x0022000000000002ull: return "InternalPOSIXErrorENOENT";
    case 0x0022000000000003ull: return "InternalPOSIXErrorESRCH";
    case 0x0022000000000004ull: return "InternalPOSIXErrorEINTR";
    case 0x0022000000000005ull: return "InternalPOSIXErrorEIO";
    case 0x0022000000000006ull: return "InternalPOSIXErrorENXIO";
    case 0x0022000000000007ull: return "InternalPOSIXErrorE2BIG";
    case 0x0022000000000008ull: return "InternalPOSIXErrorENOEXEC";
    case 0x0022000000000009ull: return "InternalPOSIXErrorEBADF";
    case 0x0022000000000010ull: return "InternalPOSIXErrorECHILD";
    case 0x0022000000000011ull: return "InternalPOSIXErrorEAGAIN";
    case 0x0022000000000012ull: return "InternalPOSIXErrorENOMEM";
    case 0x0022000000000013ull: return "InternalPOSIXErrorEACCES";
    case 0x0022000000000014ull: return "InternalPOSIXErrorEFAULT";
    case 0x0022000000000015ull: return "InternalPOSIXErrorENOTBLK";
    case 0x0022000000000016ull: return "InternalPOSIXErrorEBUSY";
    case 0x0022000000000017ull: return "InternalPOSIXErrorEEXIST";
    case 0x0022000000000018ull: return "InternalPOSIXErrorEXDEV";
    case 0x0022000000000019ull: return "InternalPOSIXErrorENODEV";
    case 0x0022000000000020ull: return "InternalPOSIXErrorENOTDIR";
    case 0x0022000000000021ull: return "InternalPOSIXErrorEISDIR";
    case 0x0022000000000022ull: return "InternalPOSIXErrorEINVAL";
    case 0x0022000000000023ull: return "InternalPOSIXErrorENFILE";
    case 0x0022000000000024ull: return "InternalPOSIXErrorEMFILE";
    case 0x0022000000000025ull: return "InternalPOSIXErrorENOTTY";
    case 0x0022000000000026ull: return "InternalPOSIXErrorETXTBSY";
    case 0x0022000000000027ull: return "InternalPOSIXErrorEFBIG";
    case 0x0022000000000028ull: return "InternalPOSIXErrorENOSPC";
    case 0x0022000000000029ull: return "InternalPOSIXErrorESPIPE";
    case 0x0022000000000030ull: return "InternalPOSIXErrorEROFS";
    case 0x0022000000000031ull: return "InternalPOSIXErrorEMLINK";
    case 0x0022000000000032ull: return "InternalPOSIXErrorEPIPE";
    case 0x0022000000000033ull: return "InternalPOSIXErrorEDOM";
    case 0x0022000000000034ull: return "InternalPOSIXErrorERANGE";
    case 0x0022000000000100ull: return "InternalPOSIXErrorEADDRINUSE";
    case 0x0022000000000101ull: return "InternalPOSIXErrorEADDRNOTAVAIL";
    case 0x0022000000000102ull: return "InternalPOSIXErrorEAFNOSUPPORT";
    case 0x0022000000000103ull: return "InternalPOSIXErrorEALREADY";
    case 0x0022000000000104ull: return "InternalPOSIXErrorEBADMSG";
    case 0x0022000000000105ull: return "InternalPOSIXErrorECANCELED";
    case 0x0022000000000106ull: return "InternalPOSIXErrorECONNABORTED";
    case 0x0022000000000107ull: return "InternalPOSIXErrorECONNREFUSED";
    case 0x0022000000000108ull: return "InternalPOSIXErrorECONNRESET";
    case 0x0022000000000109ull: return "InternalPOSIXErrorEDESTADDRREQ";
    case 0x0022000000000110ull: return "InternalPOSIXErrorEHOSTUNREACH";
    case 0x0022000000000111ull: return "InternalPOSIXErrorEIDRM";
    case 0x0022000000000112ull: return "InternalPOSIXErrorEINPROGRESS";
    case 0x0022000000000113ull: return "InternalPOSIXErrorEISCONN";
    case 0x0022000000000114ull: return "InternalPOSIXErrorELOOP";
    case 0x0022000000000115ull: return "InternalPOSIXErrorEMSGSIZE";
    case 0x0022000000000116ull: return "InternalPOSIXErrorENETDOWN";
    case 0x0022000000000117ull: return "InternalPOSIXErrorENETRESET";
    case 0x0022000000000118ull: return "InternalPOSIXErrorENETUNREACH";
    case 0x0022000000000119ull: return "InternalPOSIXErrorENOBUFS";
    case 0x0022000000000120ull: return "InternalPOSIXErrorENODATA";
    case 0x0022000000000121ull: return "InternalPOSIXErrorENOLINK";
    case 0x0022000000000122ull: return "InternalPOSIXErrorENOMSG";
    case 0x0022000000000123ull: return "InternalPOSIXErrorENOPROTOOPT";
    case 0x0022000000000124ull: return "InternalPOSIXErrorENOSR";
    case 0x0022000000000125ull: return "InternalPOSIXErrorENOSTR";
    case 0x0022000000000126ull: return "InternalPOSIXErrorENOTCONN";
    case 0x0022000000000127ull: return "InternalPOSIXErrorENOTRECOVERABLE";
    case 0x0022000000000128ull: return "InternalPOSIXErrorENOTSOCK";
    case 0x0022000000000129ull: return "InternalPOSIXErrorENOTSUP";
    case 0x0022000000000130ull: return "InternalPOSIXErrorEOPNOTSUPP";
    case 0x0022000000000131ull: return "InternalPOSIXErrorEOTHER";
    case 0x0022000000000132ull: return "InternalPOSIXErrorEOVERFLOW";
    case 0x0022000000000133ull: return "InternalPOSIXErrorEOWNERDEAD";
    case 0x0022000000000134ull: return "InternalPOSIXErrorEPROTO";
    case 0x0022000000000135ull: return "InternalPOSIXErrorEPROTONOSUPPORT";
    case 0x0022000000000136ull: return "InternalPOSIXErrorEPROTOTYPE";
    case 0x0022000000000137ull: return "InternalPOSIXErrorETIME";
    case 0x0022000000000138ull: return "InternalPOSIXErrorETIMEDOUT";
    case 0x0022000000000140ull: return "InternalPOSIXErrorEWOULDBLOCK";
    case 0x0022000100000001ull: return "InternalPOSIXErrorEAI_ADDRFAMILY";
    case 0x0022000100000002ull: return "InternalPOSIXErrorEAI_AGAIN";
    case 0x0022000100000003ull: return "InternalPOSIXErrorEAI_BADFLAGS";
    case 0x0022000100000004ull: return "InternalPOSIXErrorEAI_FAIL";
    case 0x0022000100000005ull: return "InternalPOSIXErrorEAI_FAMILY";
    case 0x0022000100000006ull: return "InternalPOSIXErrorEAI_MEMORY";
    case 0x0022000100000007ull: return "InternalPOSIXErrorEAI_NODATA";
    case 0x0022000100000008ull: return "InternalPOSIXErrorEAI_NONAME";
    case 0x0022000100000009ull: return "InternalPOSIXErrorEAI_SERVICE";
    case 0x0022000100000010ull: return "InternalPOSIXErrorEAI_SOCKTYPE";
    case 0x0022000100000011ull: return "InternalPOSIXErrorEAI_SYSTEM";
    case 0x0022000100000012ull: return "InternalPOSIXErrorEAI_BADHINTS";
    case 0x0022000100000013ull: return "InternalPOSIXErrorEAI_PROTOCOL";
    case 0x0022000100000014ull: return "InternalPOSIXErrorEAI_OVERFLOW";
    case 0x0023000000000000ull: return "InternalMacError";
    case 0x0023000000000003ull: return "InternalMacUnexpectedStreamEndError";
    case 0x0023000000000002ull: return "InternalMacHttpParseError";
    case 0x0023000000000001ull: return "InternalMacCreateError";
    case 0x0023000000050000ull: return "InternalMacStreamSOCKSError";
    case 0x0023000000050002ull: return "InternalMacStreamSOCKSErrorBadState";
    case 0x0023000000050001ull: return "InternalMacStreamSOCKSErrorBadResponseAddr";
    case 0x0023000000050003ull: return "InternalMacStreamSOCKSErrorUnknownClientVersion";
    case 0x002300000005025Dull: return "InternalMacStreamSOCKSResponseErrorIdConflict";
    case 0x002300000005025Cull: return "InternalMacStreamSOCKSResponseErrorIdentdFailed";
    case 0x002300000005025Bull: return "InternalMacStreamSOCKSResponseErrorRequestFailed";
    case 0x0023000000050200ull: return "InternalMacStreamSOCKSResponseError";
    case 0x0023000000050100ull: return "InternalMacStreamSOCKSVersionCodeError";
    case 0x0023000000050300ull: return "InternalMacStreamSOCKSUserPassError";
    case 0x0023000000060000ull: return "InternalMacStreamNetDBError";
    case 0x0023000000050400ull: return "InternalMacStreamSOCKSMethodError";
    case 0x0023000100009800ull: return "InternalMacSSLProtocol";
    case 0x0023000100009801ull: return "InternalMacSSLNegotiation";
    case 0x0023000100009802ull: return "InternalMacSSLFatalAlert";
    case 0x0023000100009803ull: return "InternalMacSSLWouldBlock";
    case 0x0023000100009804ull: return "InternalMacSSLSessionNotFound";
    case 0x0023000100009805ull: return "InternalMacSSLClosedGraceful";
    case 0x0023000100009806ull: return "InternalMacSSLClosedAbort";
    case 0x0023000100009807ull: return "InternalMacSSLXCertChainInvalid";
    case 0x0023000100009808ull: return "InternalMacSSLBadCert";
    case 0x0023000100009809ull: return "InternalMacSSLCrypto";
    case 0x0023000100009810ull: return "InternalMacSSLInternal";
    case 0x0023000100009811ull: return "InternalMacSSLModuleAttach";
    case 0x0023000100009812ull: return "InternalMacSSLUnknownRootCert";
    case 0x0023000100009813ull: return "InternalMacSSLNoRootCert";
    case 0x0023000100009814ull: return "InternalMacSSLCertExpired";
    case 0x0023000100009815ull: return "InternalMacSSLCertNotYetValid";
    case 0x0023000100009816ull: return "InternalMacSSLClosedNoNotify";
    case 0x0023000100009817ull: return "InternalMacSSLBufferOverflow";
    case 0x0023000100009818ull: return "InternalMacSSLBadCipherSuite";
    case 0x0023000100009819ull: return "InternalMacSSLPeerUnexpectedMsg";
    case 0x0023000100009820ull: return "InternalMacSSLPeerBadRecordMac";
    case 0x0023000100009821ull: return "InternalMacSSLPeerDecryptionFail";
    case 0x0023000100009822ull: return "InternalMacSSLPeerRecordOverflow";
    case 0x0023000100009823ull: return "InternalMacSSLPeerDecompressFail";
    case 0x0023000100009824ull: return "InternalMacSSLPeerHandshakeFail";
    case 0x0023000100009825ull: return "InternalMacSSLPeerBadCert";
    case 0x0023000100009826ull: return "InternalMacSSLPeerUnsupportedCert";
    case 0x0023000100009827ull: return "InternalMacSSLPeerCertRevoked";
    case 0x0023000100009828ull: return "InternalMacSSLPeerCertExpired";
    case 0x0023000100009829ull: return "InternalMacSSLPeerCertUnknown";
    case 0x0023000100009830ull: return "InternalMacSSLIllegalParam";
    case 0x0023000100009831ull: return "InternalMacSSLPeerUnknownCA";
    case 0x0023000100009832ull: return "InternalMacSSLPeerAccessDenied";
    case 0x0023000100009833ull: return "InternalMacSSLPeerDecodeError";
    case 0x0023000100009834ull: return "InternalMacSSLPeerDecryptError";
    case 0x0023000100009835ull: return "InternalMacSSLPeerExportRestriction";
    case 0x0023000100009836ull: return "InternalMacSSLPeerProtocolVersion";
    case 0x0023000100009837ull: return "InternalMacSSLPeerInsufficientSecurity";
    case 0x0023000100009838ull: return "InternalMacSSLPeerInternalError";
    case 0x0023000100009839ull: return "InternalMacSSLPeerUserCancelled";
    case 0x0023000100009840ull: return "InternalMacSSLPeerNoRenegotiation";
    case 0x0023000100009841ull: return "InternalMacSSLServerAuthCompleted";
    case 0x0023000100009842ull: return "InternalMacSSLClientCertRequested";
    case 0x0023000100009843ull: return "InternalMacSSLHostNameMismatch";
    case 0x0023000100009844ull: return "InternalMacSSLConnectionRefused";
    case 0x0023000100009845ull: return "InternalMacSSLDecryptionFail";
    case 0x0023000100009846ull: return "InternalMacSSLBadRecordMac";
    case 0x0023000100009847ull: return "InternalMacSSLRecordOverflow";
    case 0x0023000100009848ull: return "InternalMacSSLBadConfiguration";
    case 0x0023000100009849ull: return "InternalMacSSLLast";
    case 0x0024000000000000ull: return "GspInvalidSessionToken";
    case 0x0024000000000001ull: return "GspForbidden";
    case 0x0024000000000002ull: return "GspInvalidData";
    case 0x0024000000000003ull: return "GspInvalidDataOperation";
    case 0x0024000000000004ull: return "GspMaxProfileFiles";
    case 0x0024000000000005ull: return "GspUnprocessableRequestBody";
    case 0x0024000000000006ull: return "GspNotFound";
    case 0x0025000000000000ull: return "InternalLinuxError";
    case 0x0025000000000001ull: return "InternalLinuxUnsupportedProtocol";
    case 0x0025000000000002ull: return "InternalLinuxFailedInit";
    case 0x0025000000000003ull: return "InternalLinuxURLMalformed";
    case 0x0025000000000004ull: return "InternalLinuxCouldntResolveProxy";
    case 0x0025000000000005ull: return "InternalLinuxCouldntResolveHost";
    case 0x0025000000000006ull: return "InternalLinuxCouldntConnect";
    case 0x0025000000000007ull: return "InternalLinuxUnexpectedServerReply";
    case 0x0025000000000008ull: return "InternalLinuxRemoteAccessDenied";
    case 0x0025000000000009ull: return "InternalLinuxHttp2Error";
    case 0x002500000000000Aull: return "InternalLinuxQuoteError";
    case 0x002500000000000Bull: return "InternalLinuxHttpReturnedError";
    case 0x002500000000000Cull: return "InternalLinuxOutOfMemory";
    case 0x002500000000000Dull: return "InternalLinuxOperationTimeout";
    case 0x002500000000000Eull: return "InternalLinuxRangeError";
    case 0x002500000000000Full: return "InternalLinuxHttpPostError";
    case 0x0025000000000011ull: return "InternalLinuxSSLConnectError";
    case 0x0025000000000012ull: return "InternalLinuxFunctionNotFound";
    case 0x0025000000000013ull: return "InternalLinuxAbortedByCallback";
    case 0x0025000000000014ull: return "InternalLinuxBadFunctionError";
    case 0x0025000000000015ull: return "InternalLinuxInterfaceFailed";
    case 0x0025000000000016ull: return "InternalLinuxTooManyRedirects";
    case 0x0025000000000017ull: return "InternalLinuxPeerFailedVerification";
    case 0x0025000000000018ull: return "InternalLinuxSendError";
    case 0x0025000000000019ull: return "InternalLinuxReceiveError";
    case 0x002500000000001Aull: return "InternalLinuxSSLCertProblem";
    case 0x002500000000001Bull: return "InternalLinuxSSLCipher";
    case 0x002500000000001Cull: return "InternalLinuxSSLCACert";
    case 0x002500000000001Dull: return "InternalLinuxInvalidContentEncoding";
    case 0x002500000000001Eull: return "InternalLinuxSendFailRewind";
    case 0x002500000000001Full: return "InternalLinuxSSLEngineInitFailed";
    case 0x0025000000000020ull: return "InternalLinuxLoginDenied";
    case 0x0025000000000021ull: return "InternalLinuxConversionFailed";
    case 0x0025000000000022ull: return "InternalLinuxConversionRequired";
    case 0x0025000000000023ull: return "InternalLinuxSSLCACertInvalid";
    case 0x0025000000000024ull: return "InternalLinuxSSLShutdownFailed";
    case 0x0025000000000025ull: return "InternalLinuxSSLCRLInvalid";
    case 0x0025000000000026ull: return "InternalLinuxSSLIssuerError";
    case 0x0025000000000027ull: return "InternalLinuxNoConnectionAvailable";
    case 0x0025000000000028ull: return "InternalLinuxPinnedPublicKeyDoesntMatch";
    case 0x0025000000000029ull: return "InternalLinuxInvalidCertStatus";
    case 0x002500000000002Aull: return "InternalLinuxHTTP2StreamError";
    case 0x0026000000000000ull: return "GenericLoggingTooManyMessages";
    case 0x0026000000000001ull: return "GenericLoggingZeroMessages";
    default: return "Missing enum name";
    }
}

// @f4 0x14267f1e0
namespace ns_bnet_CheckRandom {
// bnet_CheckRandom  // src: reasoned

extern "C" double real_41efffffffe00000;
extern "C" double real_3ff0000000000000;
extern "C" double bnet_CheckRandom_data;
extern "C" double bnet_CheckRandom_data_2;

bool bnet_CheckRandom(double x)
{
    unsigned int r = std::_Random_device();
    double denom = real_41efffffffe00000 - 0.0 + real_3ff0000000000000;
    double value = (double)r / denom * (bnet_CheckRandom_data_2 - bnet_CheckRandom_data) + bnet_CheckRandom_data;
    return x >= value;
}
}   // namespace ns_bnet_CheckRandom

// @f4 0x14267f4e0
namespace ns_bnet_GetDelayDuration {
namespace std {
    __declspec(dllimport) unsigned int _Random_device();
}

extern double real_41efffffffe00000;
extern double real_3ff0000000000000;

struct RandomState {
    uint8_t unk00[0x1a810];
    double lowerBound;
    double upperBound;
};

extern RandomState* bnet_g_bnet;

uint64_t bnet_GetDelayDuration()
{
    RandomState* state = bnet_g_bnet;
    double low = state->lowerBound;
    double high = state->upperBound;
    unsigned int randomBits = std::_Random_device();
    double fraction = (double)randomBits;
    double divisor = real_41efffffffe00000 - 0.0 + real_3ff0000000000000;
    double value = fraction / divisor * (high - low) + low;
    return (uint64_t)value;
}
}   // namespace ns_bnet_GetDelayDuration

// @f4 0x1426822d0
namespace ns_bnet_ElementNode_scalar_deleting_dtor {
struct Object {
    char pad00[0x28];
    char member[8];  // 28
};
void bnet_impl_Array_clear_ElementNode_CustomArrayAllocator(void* member, void* value);
void operator_delete_BGSAIWorldLocation(void* memory);

// Destroys the member at +0x28 (bnet_impl_Array_clear_ElementNode_CustomArrayAllocator), freeing the object when flags bit 0 is set.
Object* bnet_ElementNode_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    bnet_impl_Array_clear_ElementNode_CustomArrayAllocator(object->member, 0);
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_ElementNode_scalar_deleting_dtor

// @f4 0x142685200
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Balance {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Balance

// @f4 0x142689090
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_UgcMtxPurchaseFlow {
extern const void* const bnet_BaseCallback_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUgcMtxPurchaseFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUgcMtxPurchaseFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bnet_BaseCallback_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_UgcMtxPurchaseFlow

// @f4 0x142689130
namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_32_0 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);   // free routine
void FreeDefaultAlignedAllocation(void* p);

struct Buffer
{
    Buffer() : data(0), size(0), capacity(0) {}
    ~Buffer()
    {
        if (data)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }

    void* bnet_impl_FixedString_scalar_deleting_dtor_32_0(uint32_t flags);

    void* data;
    uint64_t size;
    uint64_t capacity;
};

void* Buffer::bnet_impl_FixedString_scalar_deleting_dtor_32_0(uint32_t flags)
{
    this->~Buffer();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_32_0

// @f4 0x142689180
namespace ns_bnet_UgcMtxPurchaseFlow_scalar_deleting_dtor {
void bnet_UgcMtxPurchaseFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcMtxPurchaseFlow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcMtxPurchaseFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcMtxPurchaseFlow_scalar_deleting_dtor

// @f4 0x14268c1e0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Catalog_Item {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Catalog_Item

// @f4 0x142690ce0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_ListItemsResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_ListItemsResult

// @f4 0x142690d60
namespace ns_bnet_impl_Vector_bnet_VCCS_Catalog_Item_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);   // free routine
void FreeDefaultAlignedAllocation(void* p);

struct Elem { char data[0x4bd8]; };

void bnet_VCCS_Catalog_Item_dtor(Elem* e) throw();

struct Vec
{
    ~Vec() throw()
    {
        if (first)
        {
            Elem* last = this->last;
            for (Elem* p = first; p != last; ++p)
            {
                if (p)
                    bnet_VCCS_Catalog_Item_dtor(p);
            }
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            this->last = 0;
            end = 0;
        }
    }
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }

    void* bnet_impl_Vector_bnet_VCCS_Catalog_Item_scalar_deleting_dtor(uint32_t flags);

    Elem* first;
    Elem* last;
    Elem* end;
};

void* Vec::bnet_impl_Vector_bnet_VCCS_Catalog_Item_scalar_deleting_dtor(uint32_t flags)
{
    this->~Vec();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_bnet_impl_Vector_bnet_VCCS_Catalog_Item_scalar_deleting_dtor

// @f4 0x142693b40
namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_CMS {
void bnet_impl_FixedVector_dtor_CMS(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_impl_FixedVector_scalar_deleting_dtor_CMS(void* apArg1, int apArg2)
{
    bnet_impl_FixedVector_dtor_CMS(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_impl_FixedVector_scalar_deleting_dtor_CMS

// @f4 0x142693b70
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_CMS {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_CMS

// @f4 0x142695b10
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Status {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_Status

// @f4 0x1426973f0
namespace ns_bnet_SessionLogoutRequest_scalar_deleting_dtor {
namespace bnet_std { struct void_t; }

namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        ~HttpRequestBase_bnet_BaseHttpRequest_dtor();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_bnet_impl_JsonBuilder_dtor
    {
    public:
        ~Buffer_bnet_impl_JsonBuilder_dtor();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        virtual ~HttpRequest();
        void* bnet_SessionLogoutRequest_scalar_deleting_dtor(uint32_t flags);

        Buffer_bnet_impl_JsonBuilder_dtor buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template <typename T>
    void* HttpRequest<T>::bnet_SessionLogoutRequest_scalar_deleting_dtor(uint32_t flags)
    {
        this->HttpRequest<T>::~HttpRequest();
        if (flags & 1)
            operator delete(this);
        return this;
    }

    template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace ns_bnet_SessionLogoutRequest_scalar_deleting_dtor

// @f4 0x142697610
namespace ns_bnet_UgcCancelUploadRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcCancelUploadRequest_scalar_deleting_dtor

// @f4 0x142697880
namespace ns_bnet_UgcChunkedUploadCompletionRequest_scalar_deleting_dtor {

void FreeDefaultAlignedAllocation(void* ptr);

namespace bnet
{
struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};

struct JsonBuilder {
    ~JsonBuilder();

    char data[0x1070];
};

struct Request : HttpRequestBase {
    virtual ~Request()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};
}

// src: reasoned 0x142697880
void* bnet_UgcChunkedUploadCompletionRequest_scalar_deleting_dtor(bnet::Request* obj, int flags)
{
    obj->bnet::Request::~Request();
    if (flags & 1)
        FreeDefaultAlignedAllocation(obj);
    return obj;
}

}   // namespace ns_bnet_UgcChunkedUploadCompletionRequest_scalar_deleting_dtor

// @f4 0x142697d20
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_uint64 {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_uint64

// @f4 0x142697da0
namespace ns_bnet_UgcChunkedUploadInitiationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_UgcChunkedUploadInitiationRequest_scalar_deleting_dtor

// @f4 0x1426987b0
namespace ns_bnet_UgcChunkUploadRequest_scalar_deleting_dtor {

void FreeDefaultAlignedAllocation(void* block);

struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};


struct Target : HttpRequestBase {
    virtual ~Target()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};

Target* bnet_UgcChunkUploadRequest_scalar_deleting_dtor(Target* self, int flag)
{
    self->Target::~Target();
    if (flag & 1)
        FreeDefaultAlignedAllocation(self);
    return self;
}

}   // namespace ns_bnet_UgcChunkUploadRequest_scalar_deleting_dtor

// @f4 0x14269ae00
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_CdpFileInfoResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_CdpFileInfoResult

// @f4 0x14269ae80
namespace ns_bnet_CdpChunk_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);
struct Object {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};
void operator_delete_BGSAIWorldLocation(void* memory);

// Frees the object's block (through the function at 0x1465a34c0), freeing the object when flags bit 0 is set.
Object* bnet_CdpChunk_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    if (object->first) {
        bnet_impl_detail_ToValue_ctor_helper(object->first);
        object->first = 0;
        object->last = 0;
        object->end = 0;
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_CdpChunk_scalar_deleting_dtor

// @f4 0x14269aed0
namespace ns_bnet_CdpFileInfoRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_CdpFileInfoRequest_scalar_deleting_dtor

// @f4 0x14269af50
namespace ns_bnet_CdpFileInfoResult_scalar_deleting_dtor {
void bnet_CdpFileInfoResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_CdpFileInfoResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_CdpFileInfoResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_CdpFileInfoResult_scalar_deleting_dtor

// @f4 0x14269d3f0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_CdpKeyResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_CdpKeyResult

// @f4 0x14269d470
namespace ns_bnet_CdpKeyRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_CdpKeyRequest_scalar_deleting_dtor

// @f4 0x14269d4f0
namespace ns_bnet_CdpKeyResult_scalar_deleting_dtor {
void bnet_CdpKeyResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_CdpKeyResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_CdpKeyResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_CdpKeyResult_scalar_deleting_dtor

// @f4 0x14269e820
namespace ns_bnet_Parallel_scalar_deleting_dtor_NonThreadSafe {
namespace bnet {
class Job;
template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}
namespace bnet_ProducerConsumerQueue_QueueInternal_dtor {
struct QueueBuffer { char storage[24]; ~QueueBuffer(); };
}
struct JobQueue : bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
    uintptr_t activeBuffer;
    bnet_ProducerConsumerQueue_QueueInternal_dtor::QueueBuffer buffers[2];
};
namespace bnet_detail_Composite_dtor {
class WorkerBase {
    char threadState[0xe0];
public:
    ~WorkerBase();
};
}
void FreeDefaultAlignedAllocation(void*);
// the worker with nothing of its own to destroy
struct WorkerThread : bnet_detail_Composite_dtor::WorkerBase {
    ~WorkerThread() {}
};

struct JobWorker : WorkerThread {
    JobQueue queue;
    JobWorker* bnet_Parallel_scalar_deleting_dtor_NonThreadSafe(unsigned flags);
};
JobWorker* JobWorker::bnet_Parallel_scalar_deleting_dtor_NonThreadSafe(unsigned flags) {
    this->~JobWorker();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace ns_bnet_Parallel_scalar_deleting_dtor_NonThreadSafe

// @f4 0x14269e8a0
namespace ns_bnet_BaseFileDownloader_scalar_deleting_dtor {
void bnet_BaseFileDownloader_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_BaseFileDownloader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_BaseFileDownloader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_BaseFileDownloader_scalar_deleting_dtor

// @f4 0x1426ac580
namespace ns_bnet_UgcComment_scalar_deleting_dtor {
void bnet_UgcComment_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UgcComment_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UgcComment_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UgcComment_scalar_deleting_dtor

// @f4 0x1426b6ed0
namespace ns_bnet_HttpTransport_scalar_deleting_dtor {
void bnet_HttpTransport_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_HttpTransport_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_HttpTransport_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_HttpTransport_scalar_deleting_dtor

// @f4 0x1426b6f00
namespace ns_bnet_WinHttpTransport_scalar_deleting_dtor {
void bnet_WinHttpTransport_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_WinHttpTransport_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_WinHttpTransport_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_WinHttpTransport_scalar_deleting_dtor

// @f4 0x1426b9c80
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_SessionAuthResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

struct Member_1426b9c80 {
    ~Member_1426b9c80();   // 0x14260c2a0
};

struct Base_1426b9c80 {
    virtual ~Base_1426b9c80();   // 0x14260c030
};

struct HttpRequest_1426b9c80 : public Base_1426b9c80 {
    char unk08[0x215d0];
    Member_1426b9c80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9c80() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426b9c80(HttpRequest_1426b9c80* p, unsigned int flags) {
    p->HttpRequest_1426b9c80::~HttpRequest_1426b9c80();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_SessionAuthResult

// @f4 0x1426b9d00
namespace ns_bnet_SessionRefreshRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

struct Member_1426b9d00 {
    ~Member_1426b9d00();   // 0x14260c2a0
};

struct Base_1426b9d00 {
    virtual ~Base_1426b9d00();   // 0x14260c030
};

struct HttpRequest_1426b9d00 : public Base_1426b9d00 {
    char unk08[0x215d0];
    Member_1426b9d00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9d00() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426b9d00(HttpRequest_1426b9d00* p, unsigned int flags) {
    p->HttpRequest_1426b9d00::~HttpRequest_1426b9d00();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_SessionRefreshRequest_scalar_deleting_dtor

// @f4 0x1426b9ff0
namespace ns_bnet_SessionResumeRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

struct Member_1426b9ff0 {
    ~Member_1426b9ff0();   // 0x14260c2a0
};

struct Base_1426b9ff0 {
    virtual ~Base_1426b9ff0();   // 0x14260c030
};

struct HttpRequest_1426b9ff0 : public Base_1426b9ff0 {
    char unk08[0x215d0];
    Member_1426b9ff0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9ff0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426b9ff0(HttpRequest_1426b9ff0* p, unsigned int flags) {
    p->HttpRequest_1426b9ff0::~HttpRequest_1426b9ff0();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_SessionResumeRequest_scalar_deleting_dtor

// @f4 0x1426ba3f0
namespace ns_bnet_ListRequiredUrl_Legal {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const bnet_Url_dtor& other);
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum Platform : int;
enum Country : int;
}

Url bnet_ListRequiredUrl(const char* basePath, bnet::Platform platform, const char* language, bnet::Country country);

namespace bnet
{
namespace Legal
{
// A format name, kept in its own buffer unless it outgrows it.
class DocumentFormat
{
public:
    const char* first;
    const char* last;
    const char* limit;
    uint64_t length;
    char local[1];
};
}
}

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListRequiredFile
{
// src: PDB 1.10.155 0x1426ba3f0
Url ListRequiredUrl(const char* const basePath, Platform platform, const char* const language, const Legal::DocumentFormat& format, Country country)
{
    Url url = bnet_ListRequiredUrl(basePath, platform, language, country);
    const char* name = format.first;
    if (format.limit - name == 0)
        name = format.local;
    bnet_Url_AppendQuery(&url, "format", name);
    return url;
}
}
}
}   // namespace ns_bnet_ListRequiredUrl_Legal

// @f4 0x1426ba450
namespace ns_bnet_ListRequiredUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const bnet_Url_dtor& other);
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum Platform : int;
enum Country : int;
}

Url bnet_ListRequiredUrl_2(const char* basePath, bnet::Platform platform, bnet::Country country);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListRequiredFile
{
// src: PDB 1.10.155 0x1426ba450
Url ListRequiredUrl(const char* const basePath, Platform platform, const char* const language, Country country)
{
    Url url = bnet_ListRequiredUrl_2(basePath, platform, country);
    bnet_Url_AppendQuery(&url, "language", language);
    return url;
}
}
}
}   // namespace ns_bnet_ListRequiredUrl

// @f4 0x1426ba4b0
namespace ns_bnet_ListRequiredUrl_2 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_QuerySeparator(Url* url, const char* text, char separator);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text, char separator) { bnet_Url_ctor_QuerySeparator(this, text, separator); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum Platform : int;
enum Country : int;
const char* PlatformEnumToString(Platform platform);
}

const char* bnet_CountryEnumToString(bnet::Country country);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListRequiredFile
{
// src: PDB 1.10.155 0x1426ba4b0
Url ListRequiredUrl(const char* const basePath, Platform platform, Country country)
{
    Url url(basePath, '&');
    bnet_Url_AppendQuery(&url, "platform", PlatformEnumToString(platform));
    bnet_Url_AppendQuery(&url, "country", bnet_CountryEnumToString(country));
    return url;
}
}
}
}   // namespace ns_bnet_ListRequiredUrl_2

// @f4 0x1426badc0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_FileChunk_LegalDocument {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_FileChunk_LegalDocument (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426badc0)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *bnet_Callback_vftable_FileChunk;
extern void *bnet_BaseCallback_vftable;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_FileChunk_LegalDocument(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_vftable_FileChunk;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_FileChunk_LegalDocument

// @f4 0x1426bae30
namespace ns_bnet_LegalDocumentContent_scalar_deleting_dtor {
void bnet_impl_PooledBuffer_clear(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_LegalDocumentContent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_impl_PooledBuffer_clear(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_LegalDocumentContent_scalar_deleting_dtor

// @f4 0x1426bbee0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_LegalDocument {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_LegalDocument

// @f4 0x1426bbf60
namespace ns_bnet_ListRequiredLegalDocumentsRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_ListRequiredLegalDocumentsRequest_scalar_deleting_dtor

// @f4 0x1426bd2b0
namespace ns_bnet_MakeCallback_lambda_bfa368bf {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char bnet_CallbackWrapper_vftable_lambda_bfa368bf[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_lambda_bfa368bf(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = bnet_CallbackWrapper_vftable_lambda_bfa368bf;
    return self;
}
}   // namespace ns_bnet_MakeCallback_lambda_bfa368bf

// @f4 0x1426bd300
namespace ns_bnet_MakeCallback_FixedString {
// bnet_MakeCallback_FixedString: builds the callback that AuthenticationFlow binds to one of its member functions for a request
// whose result is a 40-character string, and returns it by value. Everything is constructed in place in the caller's
// return slot: the Callback base (request id, done flag, its vtable), the string (an empty std::vector, size 0,
// terminated inline buffer, end = begin), the response status, code and the two response buffers, then the owner,
// the 16-byte pointer-to-member and the derived vtable. The FixedString header is the layout the move ctor
// (0x1426a90a0) and the N=9 twin's copy ctor (0x14261ad70) show: vector begin/end/capacity, uiExtra, inline buffer.
namespace bnet { namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
};
template <int N, int A, int B, class Allocator>
class FixedString {
public:
    FixedString() : m_vec(), uiExtra(0) { cInline[0] = 0; m_vec.clear(); }

    std::vector<char, Allocator> m_vec;   // 0x00
    uint64_t uiExtra;                     // 0x18
    char cInline[N];                      // 0x20
};

} }

namespace bnet {

template <int N>
class HttpBuffer {
public:
    HttpBuffer() : uiSize(0) { cData[0] = 0; }

    uint64_t uiSize;      // 0x00
    char cData[N];        // 0x08
};

class HttpResponseInfo {
public:
    HttpResponseInfo() : headers(), body() {}

    HttpBuffer<0x200> headers;   // 0x00
    uint64_t pad280;
    HttpBuffer<0x200> body;      // 0x208
};

namespace _impl {

}  // namespace _impl

template <class Result, class Info>
class Callback
{
public:
    Callback() : iRequestID(-1), bDone(false), result(), iStatus(0), iCode(-1), info() {}
    virtual ~Callback() {}
    virtual void Invoke() {}

    int64_t iRequestID;   // 0x08
    bool bDone;           // 0x10
    Result result;        // 0x18
    uint64_t iStatus;     // 0x60
    int64_t iCode;        // 0x68
    uint64_t pad70;
    Info info;            // 0x78
};

class AuthenticationFlow;

template <class CallbackT, class Owner>
class CallbackBind : public CallbackT {
public:
    typedef void (Owner::*Handler)(CallbackT&);

    CallbackBind(Owner* apOwner, Handler apHandler) : pOwner(apOwner), pHandler(apHandler) {}
    virtual void Invoke() { (pOwner->*pHandler)(*this); }

    Owner* pOwner;      // 0x490
    Handler pHandler;   // 0x498
};

class AuthenticationFlowBase1 { public: virtual ~AuthenticationFlowBase1(); };
class AuthenticationFlowBase2 { public: virtual ~AuthenticationFlowBase2(); };
class AuthenticationFlow : public AuthenticationFlowBase1, public AuthenticationFlowBase2 {
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>, bnet::AuthenticationFlow> TokenCallbackBind;

TokenCallbackBind bnet_MakeCallback_FixedString(bnet::AuthenticationFlow* apOwner, TokenCallbackBind::Handler apHandler)
{
    return TokenCallbackBind(apOwner, apHandler);
}
}   // namespace ns_bnet_MakeCallback_FixedString

// @f4 0x1426bd390
namespace ns_bnet_MakeCallback_FixedVector {
namespace bnet
{
class LegalDocument {};

namespace _impl
{
template <class T>
class StdAllocator {};

template <class T, int N, int M, class Alloc>
class FixedVector {};
}

template <class T>
class UniquePtr {};

class HttpResponseInfo {};
class AuthenticationFlow {};

struct MethodPtr
{
    char raw[16];
};

class FixedString512
{
public:
    void* pHeap;          // +0x000
    bool  bSet;           // +0x008
    char  szBuf[0x1ff];   // +0x009

    FixedString512() : pHeap(0), bSet(false) {}
};

// no virtuals: the error fields live in their own base
class CallbackState
{
public:
    int64_t m_errorCode;  // +0x030
    int64_t m_unk38;      // +0x038

    CallbackState() : m_errorCode(-1) {}
};

class CallbackCore
{
public:
    virtual ~CallbackCore();

    int64_t m_requestId;  // +0x008
    bool    m_hasResult;  // +0x010
    void*   m_ptr18;      // +0x018
    void*   m_ptr20;      // +0x020
    void*   m_ptr28;      // +0x028

    CallbackCore()
        : m_requestId(-1)
        , m_hasResult(false)
        , m_ptr18(0)
        , m_ptr20(0)
        , m_ptr28(0)
    {
    }
};

template <class TResult, class TInfo>
class Callback : public CallbackCore, public CallbackState
{
public:
    FixedString512 m_str1;   // +0x040
    char           m_pad248[8]; // +0x248
    FixedString512 m_str2;   // +0x250
};

template <class TCallback, class TOwner>
class CallbackBind : public TCallback
{
public:
    TOwner*   m_owner;    // +0x458
    MethodPtr m_method;   // +0x460

    CallbackBind(TOwner* apOwner, MethodPtr aMethod)
        : m_method(aMethod)
    {
        m_owner = apOwner;
    }

    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<
    bnet::Callback<
        bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >,
        bnet::HttpResponseInfo>,
    bnet::AuthenticationFlow>
    AuthLegalDocsCallbackBind;

// src: RTTI (bnet::CallbackBind for AuthenticationFlow)
AuthLegalDocsCallbackBind bnet_MakeCallback_FixedVector(bnet::AuthenticationFlow* apOwner, bnet::MethodPtr aMethod)
{
    return AuthLegalDocsCallbackBind(apOwner, aMethod);
}
}   // namespace ns_bnet_MakeCallback_FixedVector

// @f4 0x1426bf440
namespace ns_bnet_Callback_scalar_deleting_dtor_FixedString_40 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::`scalar deleting destructor' (written out by hand)
void FreeDefaultAlignedAllocation(void* p); // operator delete
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

namespace bnet {

namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString;
}

class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

// The stored result's heap block.
struct CallbackBuffer
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackBuffer result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> LocalCallback;

void* bnet_Callback_scalar_deleting_dtor_FixedString(LocalCallback* p, unsigned int flags)
{
    p->LocalCallback::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_FixedString_40

// @f4 0x1426bf4b0
namespace ns_bnet_Callback_scalar_deleting_dtor_CdpAuthenticationResult {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class CdpAuthenticationResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<CdpAuthenticationResult>, HttpResponseInfo>;

}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_CdpAuthenticationResult

// @f4 0x1426bf520
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_FixedString_40 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::`scalar deleting destructor' (written out by hand)
void FreeDefaultAlignedAllocation(void* p); // operator delete
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

namespace bnet {

namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString;
}

class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

// The stored result's heap block.
struct CallbackBuffer
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackBuffer result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> LocalCallback;

void* bnet_CallbackBind_scalar_deleting_dtor_FixedString(LocalCallback* p, unsigned int flags)
{
    p->LocalCallback::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_FixedString_40

// @f4 0x1426bf590
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_LegalDocument_AuthenticationFlow {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_FixedVector_5 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426bf590)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *bnet_Callback_vftable_LegalDocument;
extern void *bnet_BaseCallback_vftable;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_FixedVector_5(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_vftable_LegalDocument;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_LegalDocument_AuthenticationFlow

// @f4 0x1426bf600
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_CdpAuthenticationResult {
// src: placeholder name bnet_CallbackBind_scalar_deleting_dtor_CdpAuthenticationResult (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426bf600)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *bnet_Callback_vftable_CdpAuthenticationResult;
extern void *bnet_BaseCallback_vftable;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *bnet_CallbackBind_scalar_deleting_dtor_CdpAuthenticationResult(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_vftable_CdpAuthenticationResult;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_CdpAuthenticationResult

// @f4 0x1426bf670
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_bfa368bf {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *bnet_BaseCallback_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *bnet_CallbackWrapper_scalar_deleting_dtor_lambda_bfa368bf(UnkObject *object, unsigned char flags)
{
    object->vftable = &bnet_BaseCallback_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_lambda_bfa368bf

// @f4 0x1426bf6a0
namespace ns_bnet_AccountResult_scalar_deleting_dtor {
struct Callback
{
    void* data;                 // +0
    void (*pfnRelease)(void*);  // +8

    ~Callback()
    {
        if (pfnRelease)
            pfnRelease(data);
        data = 0;
    }
};

class Holder
{
public:
    void* bnet_AccountResult_scalar_deleting_dtor(uint32_t flags);

    Callback first;       // 0x00
    Callback second;      // 0x10
};

void* Holder::bnet_AccountResult_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_bnet_AccountResult_scalar_deleting_dtor

// @f4 0x1426bf710
namespace ns_bnet_AuthenticationFlow_scalar_deleting_dtor {
// The authentication flow base object. Only the members this unit needs are declared.
// src: RTTI (?AVAuthenticationFlow@bnet@@)
namespace bnet {
class AuthenticationFlow {
public:
    // src: RTTI vtable slot 0, a scalar deleting destructor: it runs the flow's
    // destructor body and then frees the object when the low flag bit is set.
    void* Destroy(unsigned int flags);
};
}

// Tears down the flow's members and restores its base subobjects.  src: RTTI vtable owner
void bnet_AuthenticationFlow_dtor(bnet::AuthenticationFlow* flow);
// Releases a block returned by the engine's default aligned allocator.
void FreeDefaultAlignedAllocation(void* block);

void* bnet::AuthenticationFlow::Destroy(unsigned int flags)
{
    bnet_AuthenticationFlow_dtor(this);
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace ns_bnet_AuthenticationFlow_scalar_deleting_dtor

// @f4 0x1426c1520
namespace ns_bnet_ProgressPerTask {
extern "C" void* bnet_GlobalInfo_GetProduct(void* self);

struct Vtbl {
    virtual bool Query(int type);
};

struct Cls {
    Vtbl* vtbl;
};

extern "C" float bnet_ProgressPerTask(void* arg, Vtbl* vtbl)
{
    int count = 1;
    for (int i = 0; i < 5; ++i) {
        int type;
        switch (i) {
        case 0: type = 1; break;
        case 1: type = 2; break;
        case 2: type = 8; break;
        case 3: type = 5; break;
        case 4: type = 0xa; break;
        default: type = 0x14; break;
        }
        if (vtbl->Query(type)) {
            ++count;
        }
    }
    if (vtbl->Query(1)) {
        uint8_t* p = static_cast<uint8_t*>(bnet_GlobalInfo_GetProduct(arg));
        if (p[0x588] == 0) {
            --count;
        }
    }
    if (vtbl->Query(8)) {
        ++count;
    }
    return 1.0f / static_cast<float>(count);
}
}   // namespace ns_bnet_ProgressPerTask

// @f4 0x1426c1ed0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_BeamUserData {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_BeamUserData

// @f4 0x1426c1f50
namespace ns_bnet_BeamQuickCreationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_BeamQuickCreationRequest_scalar_deleting_dtor

// @f4 0x1426c26e0
namespace ns_bnet_AnonymousAuthRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_AnonymousAuthRequest_scalar_deleting_dtor

// @f4 0x1426c2890
namespace ns_bnet_SessionAnonymousAccountCreateRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_SessionAnonymousAccountCreateRequest_scalar_deleting_dtor

// @f4 0x1426c2c10
namespace ns_bnet_SessionQuickCreateRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_SessionQuickCreateRequest_scalar_deleting_dtor

// @f4 0x1426c2e70
namespace ns_bnet_SessionAuthRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_SessionAuthRequest_scalar_deleting_dtor

// @f4 0x1426c31e0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_BeamAuthResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_BeamAuthResult

// @f4 0x1426c3260
namespace ns_bnet_BeamUserCredentialsAuthenticationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_BeamUserCredentialsAuthenticationRequest_scalar_deleting_dtor

// @f4 0x1426c35d0
namespace ns_bnet_BeamExternalAuthenticationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_BeamExternalAuthenticationRequest_scalar_deleting_dtor

// @f4 0x1426c3870
namespace ns_bnet_SessionExternalAuthRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_SessionExternalAuthRequest_scalar_deleting_dtor

// @f4 0x1426c41c0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UpgradeTokenResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_UpgradeTokenResult

// @f4 0x1426c4240
namespace ns_bnet_TokenUpgradeRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_TokenUpgradeRequest_scalar_deleting_dtor

// @f4 0x1426c42c0
namespace ns_bnet_UpgradeTokenResult_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct bnet_MediaImageFile_scalar_deleting_dtor_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bnet_MediaImageFile_scalar_deleting_dtor_Struct* bnet_UpgradeTokenResult_scalar_deleting_dtor(bnet_MediaImageFile_scalar_deleting_dtor_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(bnet_impl_detail_ToValue_ctor_helper_address);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_UpgradeTokenResult_scalar_deleting_dtor

// @f4 0x1426c4bd0
namespace ns_bnet_AccountUnlinkingRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_AccountUnlinkingRequest_scalar_deleting_dtor

// @f4 0x1426c61c0
namespace ns_bnet_BeamUserData_scalar_deleting_dtor {
void bnet_BeamUserData_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_BeamUserData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_BeamUserData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_BeamUserData_scalar_deleting_dtor

// @f4 0x1426c6db0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_ExternalAccountInfo {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_ExternalAccountInfo

// @f4 0x1426c6e30
namespace ns_bnet_ExternalAccountInfo_scalar_deleting_dtor {
void bnet_ExternalAccountInfo_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_ExternalAccountInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_ExternalAccountInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_ExternalAccountInfo_scalar_deleting_dtor

// @f4 0x1426c6e60
namespace ns_bnet_RetrieveExternalAccountRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_RetrieveExternalAccountRequest_scalar_deleting_dtor

// @f4 0x1426c7720
namespace ns_bnet_GameAccountLinkRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_GameAccountLinkRequest_scalar_deleting_dtor

// @f4 0x1426c7980
namespace ns_bnet_GameAccountLinkConflictResolveRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_GameAccountLinkConflictResolveRequest_scalar_deleting_dtor

// @f4 0x1426c7bd0
namespace ns_bnet_GameAccountExternalLinkConflictResolveRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_GameAccountExternalLinkConflictResolveRequest_scalar_deleting_dtor

// @f4 0x1426c7e30
namespace ns_bnet_GameAccountAuthenticationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_GameAccountAuthenticationRequest_scalar_deleting_dtor

// @f4 0x1426c80d0
namespace ns_bnet_GameAccountExternalAuthRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_GameAccountExternalAuthRequest_scalar_deleting_dtor

// @f4 0x1426c83a0
namespace ns_bnet_GameAccountExternalLinkRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_GameAccountExternalLinkRequest_scalar_deleting_dtor

// @f4 0x1426cf5e0
void bnet_impl_FixedVector_dtor_Entitlements(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_impl_FixedVector_scalar_deleting_dtor_Entitlements(void* apArg1, int apArg2)
{
    bnet_impl_FixedVector_dtor_Entitlements(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x1426da140
namespace ns_bnet_SessionTokenRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_SessionTokenRequest_scalar_deleting_dtor

// @f4 0x1426daba0
namespace ns_bnet_impl_FixedPool_163840_3_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *bnet_impl_IPool_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *bnet_impl_FixedPool_163840_3_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &bnet_impl_IPool_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_bnet_impl_FixedPool_163840_3_scalar_deleting_dtor

// @f4 0x1426dc5a0
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_CdpAuthenticationResult {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_CdpAuthenticationResult

// @f4 0x1426dc620
namespace ns_bnet_CdpAuthenticationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_CdpAuthenticationRequest_scalar_deleting_dtor

// @f4 0x1426dc6a0
namespace ns_bnet_CdpAuthenticationResult_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_MediaImageFile_scalar_deleting_dtor_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bnet_MediaImageFile_scalar_deleting_dtor_Struct* bnet_CdpAuthenticationResult_scalar_deleting_dtor(bnet_MediaImageFile_scalar_deleting_dtor_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(bnet_impl_detail_ToValue_ctor_helper);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_bnet_CdpAuthenticationResult_scalar_deleting_dtor

// @f4 0x1426dd2b0
namespace ns_bnet_InternalUser_scalar_deleting_dtor {
void bnet_InternalUser_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_InternalUser_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_InternalUser_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_InternalUser_scalar_deleting_dtor

// @f4 0x1426dd2e0
namespace ns_bnet_User_scalar_deleting_dtor {
void bnet_User_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_User_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_User_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_User_scalar_deleting_dtor

// @f4 0x1426dd800
namespace ns_bnet_HttpRequest_scalar_deleting_dtor_FixedString_40 {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_HttpRequest_scalar_deleting_dtor_FixedString_40

// @f4 0x1426dd880
namespace ns_bnet_SessionResumeTokenRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_SessionResumeTokenRequest_scalar_deleting_dtor

// @f4 0x1426ddfa0
namespace ns_bnet_BeamAuthenticationRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_BeamAuthenticationRequest_scalar_deleting_dtor
