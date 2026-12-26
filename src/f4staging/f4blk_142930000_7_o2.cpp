// src/f4staging/f4blk_142930000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937000
namespace f4m_142937000 {
// src: reasoned name

void FUN_142937d7c();
void* FUN_142937014();

void* FUN_142937000()
{
    FUN_142937d7c();
    return FUN_142937014();
}
}   // namespace f4m_142937000

// @f4 0x142937308
namespace f4m_142937308 {
__declspec(noreturn) void terminate();

int FUN_142937308(void** exceptionInfo)
{
    uint32_t code = *(uint32_t*)(*exceptionInfo);
    if (code == 0xe06d7363)
    {
        terminate();
    }
    return 0;
}
}   // namespace f4m_142937308

// @f4 0x142937324
namespace f4m_142937324 {
static int ArrayUnwindFilter(void* pExPtrs)
{
    if (pExPtrs) {
        std::terminate();
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

// src: PC_PDB_2019 0x142937324
void __ArrayUnwind(void* ptr, unsigned __int64 size, int count, void (*pDtor)(void*))
{
    __try {
        while (--count >= 0) {
            ptr = (char*)ptr - size;
            (*pDtor)(ptr);
        }
    } __except (ArrayUnwindFilter(GetExceptionInformation())) {
    }
}
}   // namespace f4m_142937324

// @f4 0x142937370
namespace f4m_142937370 {
extern "C" void __cdecl __crt_debugger_hook(int reserved);
extern "C" LONG __cdecl __crtUnhandledException(EXCEPTION_POINTERS* pointers);
extern "C" void __cdecl __crtTerminateProcess(UINT code);
extern int DAT_146734d60;

// Reports the unhandled exception (with the debugger hook), then terminates with STATUS_STACK_BUFFER_OVERRUN.
void FUN_142937370(EXCEPTION_POINTERS* pointers)
{
    DAT_146734d60 = IsDebuggerPresent();
    __crt_debugger_hook(1);
    __crtUnhandledException(pointers);
    if (!DAT_146734d60) {
        __crt_debugger_hook(1);
    }
    __crtTerminateProcess(0xC0000409);
}
}   // namespace f4m_142937370

// @f4 0x142937490
namespace f4m_142937490 {
struct Value {
    uint64_t x;
};

void* FUN_1429374a4(uint64_t);

void* FUN_142937490(Value v)
{
    return FUN_1429374a4(8);
}
}   // namespace f4m_142937490

// @f4 0x142937690
namespace f4m_142937690 {
struct Record_142937690 {
    char pad00[0x38];
    void* extra;  // 38
};
void FUN_1429376b0(void* b, Record_142937690* record, void* extra);

// Runs FUN_1429376b0 for the record and answers 1.
uint32_t FUN_142937690(void* a, void* b, void* c, Record_142937690* record)
{
    FUN_1429376b0(b, record, record->extra);
    return 1;
}
}   // namespace f4m_142937690

// @f4 0x142937c20
namespace f4m_142937c20 {
__declspec(noreturn) void FUN_142937ec8();

// Terminates (FUN_142937ec8) on a C++ exception (magic 0x19930520..22 or 0x1994000); otherwise 0.
LONG __CxxUnhandledExceptionFilter(EXCEPTION_POINTERS* pointers)
{
    EXCEPTION_RECORD* record = pointers->ExceptionRecord;
    if (record->ExceptionCode == 0xE06D7363 && record->NumberParameters == 4) {
        DWORD magic = static_cast<DWORD>(record->ExceptionInformation[0]);
        if (magic - 0x19930520 <= 2 || magic == 0x1994000) {
            FUN_142937ec8();
        }
    }
    return 0;
}
}   // namespace f4m_142937c20

// @f4 0x142937c58
namespace f4m_142937c58 {
uint64_t FUN_142937ef2(uint64_t);

extern unsigned char DAT_142937c20[];

uint32_t FUN_142937c58()
{
    FUN_142937ef2(reinterpret_cast<uintptr_t>(DAT_142937c20));
    return 0;
}
}   // namespace f4m_142937c58

// @f4 0x142937c84
namespace f4m_142937c84 {
int FUN_142937c84()
{
    return 0;
}
}   // namespace f4m_142937c84

// @f4 0x142937ca0
namespace f4m_142937ca0 {
extern "C" void* FUN_142937ca0(void* self, uint64_t value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint8_t* header = base + *reinterpret_cast<int32_t*>(base + 0x3C);
    uint16_t count = *reinterpret_cast<uint16_t*>(header + 6);
    uint8_t* entry = header + 0x18 + *reinterpret_cast<uint16_t*>(header + 0x14);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t start = *reinterpret_cast<uint32_t*>(entry + 0xC);
        if (value >= start) {
            uint32_t end = start + *reinterpret_cast<uint32_t*>(entry + 8);
            if (value < end) {
                return entry;
            }
        }
        entry += 0x28;
    }
    return nullptr;
}
}   // namespace f4m_142937ca0

// @f4 0x142937cf0
namespace f4m_142937cf0 {
extern "C" uint8_t DAT_140000000[];
extern "C" int _ValidateImageBase(void *);
extern "C" uint64_t _FindPESection(void *, uint64_t);

uint32_t FUN_142937cf0(uint8_t *argument1)
{
  int value1;
  uint64_t value2;

  __try {
    value1 = _ValidateImageBase((void *)(DAT_140000000));
    if (value1 == 0) {
      return 0;
    }
    value2 = _FindPESection((void *)(DAT_140000000), (uint64_t)(argument1 - DAT_140000000));
    if (value2 == 0) {
      return 0;
    }
    uint32_t flags = *(uint32_t *)(value2 + 0x24);
    return (flags & 0x80000000) == 0;
  } __except (GetExceptionCode() == STATUS_ACCESS_VIOLATION) {
    return 0;
  }
}
}   // namespace f4m_142937cf0

// @f4 0x142937d40
namespace f4m_142937d40 {
// True when the image at base is a valid PE32+ image (MZ, PE and optional-header magic 0x20b).
int FUN_142937d40(const char* base)
{
    if (*reinterpret_cast<const uint16_t*>(base) != 0x5A4D) {
        return 0;
    }
    const char* headers = base + *reinterpret_cast<const int32_t*>(base + 0x3c);
    if (*reinterpret_cast<const uint32_t*>(headers) != 0x4550) {
        return 0;
    }
    return *reinterpret_cast<const uint16_t*>(headers + 0x18) == 0x20B;
}
}   // namespace f4m_142937d40
