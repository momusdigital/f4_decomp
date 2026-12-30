// Functions of crt/src/pesect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937ca0  VC/crt_bld/self_64_amd64/crt/src/pesect.c:86
extern "C" void* FindPESection(void* pImageBase, uint64_t rva)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(pImageBase);
    uint8_t* pNTHeader = base + *reinterpret_cast<int32_t*>(base + 0x3C);
    uint16_t count = *reinterpret_cast<uint16_t*>(pNTHeader + 6);
    uint8_t* pSection = pNTHeader + 0x18 + *reinterpret_cast<uint16_t*>(pNTHeader + 0x14);
    for (uint32_t iSection = 0; iSection < count; ++iSection) {
        uint32_t start = *reinterpret_cast<uint32_t*>(pSection + 0xC);
        if (rva >= start) {
            uint32_t end = start + *reinterpret_cast<uint32_t*>(pSection + 8);
            if (rva < end) {
                return pSection;
            }
        }
        pSection += 0x28;
    }
    return nullptr;
}

// @f4 0x142937cf0  VC/crt_bld/self_64_amd64/crt/src/pesect.c:143
extern "C" uint8_t lambda_1472f570_operator_call_helper[];
extern "C" int _ValidateImageBase(void *);
extern "C" uint64_t _FindPESection(void *, uint64_t);

uint32_t IsNonwritableInCurrentImage(uint8_t *pTarget)
{
  int validateImageBase;
  uint64_t pSection;

  __try {
    validateImageBase = _ValidateImageBase((void *)(lambda_1472f570_operator_call_helper));
    if (validateImageBase == 0) {
      return 0;
    }
    pSection = _FindPESection((void *)(lambda_1472f570_operator_call_helper), (uint64_t)(pTarget - lambda_1472f570_operator_call_helper));
    if (pSection == 0) {
      return 0;
    }
    uint32_t flags = *(uint32_t *)(pSection + 0x24);
    return (flags & 0x80000000) == 0;
  } __except (GetExceptionCode() == STATUS_ACCESS_VIOLATION) {
    return 0;
  }
}

// @f4 0x142937d40  VC/crt_bld/self_64_amd64/crt/src/pesect.c:38
// True when the image at base is a valid PE32+ image (MZ, PE and optional-header magic 0x20b).
int ValidateImageBase(const char* pImageBase)
{
    if (*reinterpret_cast<const uint16_t*>(pImageBase) != 0x5A4D) {
        return 0;
    }
    const char* pNTHeader = pImageBase + *reinterpret_cast<const int32_t*>(pImageBase + 0x3c);
    if (*reinterpret_cast<const uint32_t*>(pNTHeader) != 0x4550) {
        return 0;
    }
    return *reinterpret_cast<const uint16_t*>(pNTHeader + 0x18) == 0x20B;
}
