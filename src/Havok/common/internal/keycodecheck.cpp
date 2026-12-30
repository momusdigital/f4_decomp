// Functions of Havok/common/internal/keycodecheck in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417c26c0  Havok/common/internal/keycodecheck.cxx:176
namespace ns_hknpProcessFlyingColors {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1417c26c0

extern "C" {
    void hkErrorMessage(const char* message);
    hkLong hkGetSystemTime();
}

extern const char HK_PHYSICS_KEYCODE[]; // the embedded keycode string
extern const char str_Product_hknp_Key_Code_is_invalid_or_is_f[]; // the invalid-key message string
extern const char str_Product_hknp_Key_Code_has_expired_or_is[]; // the expired-key message string

// ours: reads one hexadecimal digit (inlined by the compiler at its call sites, as in the game)
static inline int hexCharToInt(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

// ours: finds a character in a string (inlined by the compiler at its call sites, as in the game)
static inline const char* findChar(const char* s, char c) {
    while (s && *s && *s != c) {
        ++s;
    }
    return s;
}

// ours: a 64-bit absolute value (inlined by the compiler at its call sites, as in the game)
static inline int64_t abs(int64_t v) {
    return v < 0 ? -v : v;
}

extern "C" int hknpProcessFlyingColors(hkBool& flyingColors) {
    const char* keycode = HK_PHYSICS_KEYCODE;

    flyingColors = false;
    int result = 0;

    uint32_t rawVal;
    uint32_t clientHash;
    bool keyValid = false;

    if (keycode[0] == '0' && keycode[1] == 'x') {
        clientHash = 0xffffffffu;
        rawVal = 0xffffffffu;
        int digit = hexCharToInt(keycode[2]);
        const char* cursor = keycode + 3;
        while (digit >= 0) {
            rawVal = rawVal * 16 + digit;
            digit = hexCharToInt(*cursor++);
        }

        char sep = cursor[-1];
        if (sep == ':' || (sep == '-' && cursor[0] == '0' && cursor[1] == 'x')) {
            digit = hexCharToInt(cursor[2]);
            cursor += 3;
            while (digit >= 0) {
                clientHash = clientHash * 16 + digit;
                digit = hexCharToInt(*cursor++);
            }
            keyValid = (rawVal != 0 && clientHash != 0);
        }
    }

    if (!keyValid) {
        hkErrorMessage(str_Product_hknp_Key_Code_is_invalid_or_is_f);
        return 1;
    }

    bool isEval = (static_cast<uint32_t>(rawVal) >> 31) & 1;

    const char* dot = findChar(keycode, '.');
    if (!dot) {
        hkErrorMessage(str_Product_hknp_Key_Code_is_invalid_or_is_f);
        return 1;
    }
    ++dot;
    dot = findChar(dot, '.');
    if (!dot) {
        hkErrorMessage(str_Product_hknp_Key_Code_is_invalid_or_is_f);
        return 1;
    }

    const char* clientID = dot + 1;
    int expiryVal = static_cast<int>((static_cast<uint32_t>(rawVal) ^ 0xe57db6cau) & 0x7fffffffu);

    if (isEval) {
        int64_t ltime = hkGetSystemTime() >> 8;
        int64_t timeRemaining = static_cast<int64_t>(expiryVal) - ltime;
        if (ltime < 0x50e0d5) {
            hkErrorMessage(str_Product_hknp_Key_Code_has_expired_or_is);
            return 2;
        }
        if (static_cast<int64_t>(expiryVal) < ltime) {
            hkErrorMessage(str_Product_hknp_Key_Code_has_expired_or_is);
            return 2;
        }
        if (timeRemaining > 0 && timeRemaining < 3375) result = 3;
    }

    size_t dateOffset = 22;
    if (isEval) {
        dateOffset = 11;
    }
    int date[3] = { 0, 0, 0 };
    int64_t i = 0;
    int* cur = date;
    const char* dateStr = keycode + dateOffset;
    for (; i < 10; ++i) {
        if (dateStr[i] == '.') {
            break;
        }
        if (dateStr[i] == '-') {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + (dateStr[i] - '0');
    }

    date[0] -= 1970;

    int daysBeforeMonth[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] / 400 + date[0] * 365 - date[0] / 100 + date[0] / 4;
    int64_t totalDays = static_cast<int64_t>(days) + daysBeforeMonth[date[1] - 1] + (date[2] - 1);
    int64_t totalFromStr = (totalDays * 86400) >> 8;

    if (abs(totalFromStr - static_cast<int64_t>(expiryVal)) > 1012) {
        hkErrorMessage(str_Product_hknp_Key_Code_has_expired_or_is);
        return 2;
    }

    if (!isEval) {
        uint32_t total = 0;
        if (*clientID != '\0') {
            do {
                ++clientID;
                total = total * 23 + static_cast<int>(*clientID);
            } while (*clientID != '\0');
        }
        total ^= 0xe57db6cau;
        total &= 0x7fffffffu;
        if (static_cast<uint32_t>(clientHash) != total) {
            hkErrorMessage(str_Product_hknp_Key_Code_is_invalid_or_is_f);
            return 1;
        }
    }

    flyingColors = true;
    return result;
}
}   // namespace ns_hknpProcessFlyingColors

// @f4 0x1417c2af0  Havok/common/internal/keycodecheck.cxx:365
// src: PC_PDB_2019 0x1417c2af0
extern "C" void hknpCheckKeycode()
{
}

// @f4 0x1417c2b00  Havok/common/internal/keycodecheck.cxx:67
const char* findChar_hknpInternal(const char* text, char value)
{
    while (text != NULL && *text != 0 && *text != value)
        ++text;
    return text;
}

// @f4 0x1417c2b20  Havok/common/internal/keycodecheck.cxx:91
namespace ns_getExpiryValueFromStr_hknpInternal {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Parses a "YYYY-MM-DD" date string (stopping at '.' or 10 characters) into a day count since 1970-01-01.
// src: PC_PDB_2019 0x1417c2b20
__int64 getExpiryValueFromStr(const char* s)
{
    int date[3] = { 0, 0, 0 };
    int* cur = date;
    for (int64_t i = 0; i < 10; ++i)
    {
        if (s[i] == '.')
        {
            break;
        }
        if (s[i] == '-')
        {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + s[i] - '0';
    }

    date[0] -= 1970;
    int cumulative[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] * 365 + date[0] / 400 - date[0] / 100 + date[0] / 4;
    return static_cast<__int64>(days) + cumulative[date[1] - 1] + (date[2] - 1);
}
}   // namespace ns_getExpiryValueFromStr_hknpInternal

// @f4 0x142034e10  Havok/common/internal/keycodecheck.cxx:176
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: PC_PDB_2019 0x142034e10

extern "C" {
    void hkErrorMessage(const char* message);
    hkLong hkGetSystemTime();
}

extern const char HK_ANIMATION_KEYCODE[]; // the embedded keycode string
extern const char str_Product_hka_Key_Code_is_invalid_or_is_fo[]; // the invalid-key message string
extern const char str_Product_hka_Key_Code_has_expired_or_is_f[]; // the expired-key message string

// ours: reads one hexadecimal digit (inlined by the compiler at its call sites, as in the game)
static inline int hexDigit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

// ours: finds a character in a string (inlined by the compiler at its call sites, as in the game)
static inline const char* findChar(const char* s, char c) {
    while (s && *s && *s != c) {
        ++s;
    }
    return s;
}

// ours: a 64-bit absolute value (inlined by the compiler at its call sites, as in the game)
static inline int64_t hkAbs64(int64_t v) {
    return v < 0 ? -v : v;
}

extern "C" int hkaProcessFlyingColors(hkBool& flyingColors) {
    const char* keycode = HK_ANIMATION_KEYCODE;

    flyingColors = false;
    int result = 0;

    uint32_t rawVal;
    uint32_t clientHash;
    bool keyValid = false;

    if (keycode[0] == '0' && keycode[1] == 'x') {
        clientHash = 0xffffffffu;
        rawVal = 0xffffffffu;
        int digit = hexDigit(keycode[2]);
        const char* cursor = keycode + 3;
        while (digit >= 0) {
            rawVal = rawVal * 16 + digit;
            digit = hexDigit(*cursor++);
        }

        char sep = cursor[-1];
        if (sep == ':' || (sep == '-' && cursor[0] == '0' && cursor[1] == 'x')) {
            digit = hexDigit(cursor[2]);
            cursor += 3;
            while (digit >= 0) {
                clientHash = clientHash * 16 + digit;
                digit = hexDigit(*cursor++);
            }
            keyValid = (rawVal != 0 && clientHash != 0);
        }
    }

    if (!keyValid) {
        hkErrorMessage(str_Product_hka_Key_Code_is_invalid_or_is_fo);
        return 1;
    }

    bool isEval = (static_cast<uint32_t>(rawVal) >> 31) & 1;

    const char* dot = findChar(keycode, '.');
    if (!dot) {
        hkErrorMessage(str_Product_hka_Key_Code_is_invalid_or_is_fo);
        return 1;
    }
    ++dot;
    dot = findChar(dot, '.');
    if (!dot) {
        hkErrorMessage(str_Product_hka_Key_Code_is_invalid_or_is_fo);
        return 1;
    }

    const char* clientID = dot + 1;
    int expiryVal = static_cast<int>((static_cast<uint32_t>(rawVal) ^ 0x25c5cf86u) & 0x7fffffffu);

    if (isEval) {
        int64_t currentTime = hkGetSystemTime() >> 8;
        int64_t timeRemaining = static_cast<int64_t>(expiryVal) - currentTime;
        if (currentTime < 0x50e0d5) {
            hkErrorMessage(str_Product_hka_Key_Code_has_expired_or_is_f);
            return 2;
        }
        if (static_cast<int64_t>(expiryVal) < currentTime) {
            hkErrorMessage(str_Product_hka_Key_Code_has_expired_or_is_f);
            return 2;
        }
        if (timeRemaining > 0 && timeRemaining < 3375) result = 3;
    }

    size_t dateOffset = 22;
    if (isEval) {
        dateOffset = 11;
    }
    int date[3] = { 0, 0, 0 };
    int64_t i = 0;
    int* cur = date;
    const char* dateStr = keycode + dateOffset;
    for (; i < 10; ++i) {
        if (dateStr[i] == '.') {
            break;
        }
        if (dateStr[i] == '-') {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + (dateStr[i] - '0');
    }

    date[0] -= 1970;

    int daysBeforeMonth[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] / 400 + date[0] * 365 - date[0] / 100 + date[0] / 4;
    int64_t totalDays = static_cast<int64_t>(days) + daysBeforeMonth[date[1] - 1] + (date[2] - 1);
    int64_t totalFromStr = (totalDays * 86400) >> 8;

    if (hkAbs64(totalFromStr - static_cast<int64_t>(expiryVal)) > 1012) {
        hkErrorMessage(str_Product_hka_Key_Code_has_expired_or_is_f);
        return 2;
    }

    if (!isEval) {
        uint32_t total = 0;
        if (*clientID != '\0') {
            do {
                ++clientID;
                total = total * 23 + static_cast<int>(*clientID);
            } while (*clientID != '\0');
        }
        total ^= 0x25c5cf86u;
        total &= 0x7fffffffu;
        if (static_cast<uint32_t>(clientHash) != total) {
            hkErrorMessage(str_Product_hka_Key_Code_is_invalid_or_is_fo);
            return 1;
        }
    }

    flyingColors = true;
    return result;
}

// @f4 0x142035240  Havok/common/internal/keycodecheck.cxx:365
// Empty stub: returns immediately without touching any state.
void hkaCheckKeycode_hkaProcessFlyingColors() {
}

// @f4 0x142035250  Havok/common/internal/keycodecheck.cxx:67
char* findChar_hkaProcessFlyingColors(char* text, char stop) {
    while (text && *text && *text != stop) ++text;
    return text;
}

// @f4 0x142035270  Havok/common/internal/keycodecheck.cxx:91
namespace ns_getExpiryValueFromStr_hkaProcessFlyingColors {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Parses a "YYYY-MM-DD" date string (stopping at '.' or 10 characters) into a day count since 1970-01-01.
// src: PC_PDB_2019 0x142035270
__int64 getExpiryValueFromStr(const char* s)
{
    int date[3] = { 0, 0, 0 };
    int* cur = date;
    for (int64_t i = 0; i < 10; ++i)
    {
        if (s[i] == '.')
        {
            break;
        }
        if (s[i] == '-')
        {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + s[i] - '0';
    }

    date[0] -= 1970;
    int cumulative[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] * 365 + date[0] / 400 - date[0] / 100 + date[0] / 4;
    return static_cast<__int64>(days) + cumulative[date[1] - 1] + (date[2] - 1);
}
}   // namespace ns_getExpiryValueFromStr_hkaProcessFlyingColors
