// Functions of Havok/behavior/internal/hkbBehaviorInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "fields/hkbBehaviorGraph.h"

// @f4 0x141881380  Havok/behavior/internal/hkbBehaviorInternal.cpp:32
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t HK_flyingcolors_behavior;
extern void hkbBehaviorGraph_requestUpdateActiveNodes(uint64_t, uint64_t, uint64_t, uint8_t);
extern void hkbBehaviorGraph_clearAllJobs(uint64_t);
extern void hkbBehaviorGraph_discardUnusedStateListenerClones(uint64_t);
extern void hkbBehaviorGraph_cleanupOrphanedNodes(uint64_t);
extern uint64_t hkbProcessFlyingColors_hkbBehaviorInternal(uint64_t);
extern void hkbUtils_collectActiveNodes(uint64_t, uint64_t);
extern uint64_t hkbWorld_getListeners(uint64_t);

void hkbBehaviorGraph_updateActiveNodes(int64_t self,int64_t *context)
{
  int64_t value1;
  int64_t *listeners;
  int64_t value3;
  int64_t value4;
  int index;
  int64_t value6;

  index = 0;
  if (((fields::hkbBehaviorGraph *)self)->m_updateActiveNodesForEnable_m_bool != '\0') {
    value4 = 0;
    value6 = (int64_t)*(int *)(*(int64_t *)&((fields::hkbBehaviorGraph *)self)->m_activeNodes + 8);
    if (0 < value6) {
      do {
        value3 = *(int64_t *)(**(int64_t * *)&((fields::hkbBehaviorGraph *)self)->m_activeNodes + value4 * 8);
        if ((value3 != 0) && (value1 = *(int64_t *)(value3 + 8), *(char *)(value1 + 0x29) != '\0')) {
          context[2] = *(int64_t *)(value3 + 0x10);
          hkbBehaviorGraph_requestUpdateActiveNodes((uint64_t)(self), (uint64_t)(context), (uint64_t)(value1), (uint8_t)(1));
          *(uint8_t *)(value1 + 0x29) = 0;
        }
        value4 = value4 + 1;
      } while (value4 < value6);
    }
    *(uint8_t *)&((fields::hkbBehaviorGraph *)self)->m_updateActiveNodesForEnable_m_bool = 0;
    context[2] = 0;
  }
  if ((HK_flyingcolors_behavior != '\0') || (hkbProcessFlyingColors_hkbBehaviorInternal((uint64_t)(&HK_flyingcolors_behavior)), HK_flyingcolors_behavior != '\0')) {
    *(uint32_t *)(*(int64_t *)&((fields::hkbBehaviorGraph *)self)->m_activeNodes + 8) = 0;
    hkbUtils_collectActiveNodes((uint64_t)(context), (uint64_t)(*(uint64_t *)&((fields::hkbBehaviorGraph *)self)->m_activeNodes));
    hkbBehaviorGraph_cleanupOrphanedNodes((uint64_t)(self));
    *(uint8_t *)&((fields::hkbBehaviorGraph *)self)->m_updateActiveNodes_m_bool = 0;
    hkbBehaviorGraph_discardUnusedStateListenerClones((uint64_t)(self));
    value4 = *(int64_t *)(*context + 0xa0);
    if ((value4 != 0) && (value6 = hkbWorld_getListeners((uint64_t)(value4)), 0 < *(int *)(value6 + 8))) {
      value6 = 0;
      do {
        listeners = (int64_t *)hkbWorld_getListeners((uint64_t)(value4));
        ((Callback2V)(*(uint64_t *)(**(int64_t **)(value6 + *listeners) + 0x20)))((uint64_t)(*(int64_t **)(value6 + *listeners)), (uint64_t)(*context));
        index = index + 1;
        value6 = value6 + 8;
        value3 = hkbWorld_getListeners((uint64_t)(value4));
      } while (index < *(int *)(value3 + 8));
    }
    hkbBehaviorGraph_clearAllJobs((uint64_t)(self));
  }
  return;
}

// @f4 0x1418814d0  Havok/common/internal/keycodecheck.cxx:176
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: PC_PDB_2019 0x1418814d0

extern "C" {
    void hkErrorMessage(const char* message);
    hkLong hkGetSystemTime();
}

extern const char HK_BEHAVIOR_KEYCODE[]; // the embedded keycode string
extern const char str_Product_hkb_Key_Code_is_invalid_or_is_fo[]; // the invalid-key message string
extern const char str_Product_hkb_Key_Code_has_expired_or_is_f[]; // the expired-key message string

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

extern "C" int hkbProcessFlyingColors(hkBool& flyingColors) {
    const char* keycode = HK_BEHAVIOR_KEYCODE;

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
        hkErrorMessage(str_Product_hkb_Key_Code_is_invalid_or_is_fo);
        return 1;
    }

    bool isEval = (static_cast<uint32_t>(rawVal) >> 31) & 1;

    const char* dot = findChar(keycode, '.');
    if (!dot) {
        hkErrorMessage(str_Product_hkb_Key_Code_is_invalid_or_is_fo);
        return 1;
    }
    ++dot;
    dot = findChar(dot, '.');
    if (!dot) {
        hkErrorMessage(str_Product_hkb_Key_Code_is_invalid_or_is_fo);
        return 1;
    }

    const char* clientID = dot + 1;
    int expiryVal = static_cast<int>((static_cast<uint32_t>(rawVal) ^ 0xeeb647bdu) & 0x7fffffffu);

    if (isEval) {
        int64_t currentTime = hkGetSystemTime() >> 8;
        int64_t timeRemaining = static_cast<int64_t>(expiryVal) - currentTime;
        if (currentTime < 0x50e0d5) {
            hkErrorMessage(str_Product_hkb_Key_Code_has_expired_or_is_f);
            return 2;
        }
        if (static_cast<int64_t>(expiryVal) < currentTime) {
            hkErrorMessage(str_Product_hkb_Key_Code_has_expired_or_is_f);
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
        hkErrorMessage(str_Product_hkb_Key_Code_has_expired_or_is_f);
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
        total ^= 0xeeb647bdu;
        total &= 0x7fffffffu;
        if (static_cast<uint32_t>(clientHash) != total) {
            hkErrorMessage(str_Product_hkb_Key_Code_is_invalid_or_is_fo);
            return 1;
        }
    }

    flyingColors = true;
    return result;
}

// @f4 0x141881930  Havok/common/internal/keycodecheck.cxx:91
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Parses a "YYYY-MM-DD" date string (stopping at '.' or 10 characters) into a day count since 1970-01-01.
// src: PC_PDB_2019 0x141881930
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
