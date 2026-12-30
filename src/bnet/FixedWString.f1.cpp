// Functions of bnet/FixedWString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>

// @f4 0x1425a75e0
namespace ns_bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64 {
// src: PC_PDB_2019 (callee symbols and argument roles)

struct Output
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

struct FixedString
{
    uint64_t unk00;
    uint64_t unk08;
    char buffer[0x28];

    void Append(const char* src, uint64_t len);
};

namespace bnet
{
enum LoggerSeverity
{
    LOG_SEV_NONE = 0,
    LOG_SEV_ERROR = 4
};

class BdkMemoryLogT;

class Logger
{
public:
    template <class T>
    static void Log(LoggerSeverity severity, const char* format, ...);
};
}

extern "C" uint64_t bnet_Logger_s_logFct;
extern "C" int bnet_Logger_s_minSeverity;
extern "C" int bnet_Logger_s_maxDetail;
extern "C" char str_FixedString_Error_StringUtil_CharToWChar_2[];
extern "C" char str_FixedString_Error_StringUtil_CharToWChar[];
extern "C" char str_FixedString_Error_StringUtil_CharToWChar_3[];

uint64_t Convert(wchar_t* out, uint64_t capacity, const char* src, uint64_t len);
extern "C" void bnet_impl_detail_FixedString_resize_40_0(Output* output, uint64_t value);

static void ReportFailure(int64_t result, const char* shortFormat, const char* buffer)
{
    if (bnet_Logger_s_maxDetail >= 1)
        bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)(result + 6),
            str_FixedString_Error_StringUtil_CharToWChar, buffer);
    else
        bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)(result + 6),
            shortFormat);
}

void bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(Output* output, const char* source, uint64_t length)
{
    output->unk08 = 0;
    output->unk10 = 0;

    if (length == 0)
        return;

    FixedString context;
    context.unk08 = 0;
    context.buffer[0] = 0;
    context.Append(source, length);

    uint64_t value = Convert(nullptr, 0, context.buffer, length);
    if (value == -1)
    {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 5)
            ReportFailure(value, str_FixedString_Error_StringUtil_CharToWChar_2, context.buffer);
    }
    else
    {
        bnet_impl_detail_FixedString_resize_40_0(output, value);
        uint64_t next = Convert((wchar_t*)&output->unk10, value + 1, context.buffer, length);
        if (next == -1)
        {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 5)
                ReportFailure(next, str_FixedString_Error_StringUtil_CharToWChar_3, context.buffer);
        }
    }
}
}   // namespace ns_bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64

// @f4 0x14260edc0
namespace ns_bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64 {
extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_impl_detail_FixedString_Append_2000_uint64(void* self, const char* src, size_t len) throw(...);
size_t bnet_impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void bnet_impl_detail_FixedString_resize_wchar_t_2000(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, ...);
}

struct FixedStringBase {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase() : heap(0), cap(0) {}
    ~FixedStringBase() {
        if (heap) {
            bnet_impl_detail_ToValue_ctor_helper(heap);
        }
    }
};
struct FixedStringTmp : FixedStringBase {
    size_t len;
    char inlineBuf[2000];
    FixedStringTmp(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        bnet_impl_detail_FixedString_Append_2000_uint64(this, s, n);
    }
    ~FixedStringTmp() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString::AssignChar(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp tmp(src, srcLen);
    size_t req = bnet_impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        bnet_impl_detail_FixedString_resize_wchar_t_2000(this, req);
        if (bnet_impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace ns_bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64

// @f4 0x14260efa0
namespace ns_bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64 {
extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_impl_detail_FixedString_Append_150_uint64(void* self, const char* src, size_t len) throw(...);
size_t bnet_impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void bnet_impl_detail_FixedString_resize_wchar_t_150(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, ...);
}

struct FixedStringBase {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase() : heap(0), cap(0) {}
    ~FixedStringBase() {
        if (heap) {
            bnet_impl_detail_ToValue_ctor_helper(heap);
        }
    }
};
struct FixedStringTmp : FixedStringBase {
    size_t len;
    char inlineBuf[160];
    FixedStringTmp(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        bnet_impl_detail_FixedString_Append_150_uint64(this, s, n);
    }
    ~FixedStringTmp() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString::AssignChar(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp tmp(src, srcLen);
    size_t req = bnet_impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        bnet_impl_detail_FixedString_resize_wchar_t_150(this, req);
        if (bnet_impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace ns_bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64

// @f4 0x1426287e0
namespace ns_bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64 {
extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_impl_detail_FixedString_Append_4048_uint64(void* self, const char* src, size_t len) throw(...);
size_t bnet_impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void bnet_impl_detail_FixedString_resize_wchar_t_4048(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, ...);
}

struct FixedStringBase {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase() : heap(0), cap(0) {}
    ~FixedStringBase() {
        if (heap) {
            bnet_impl_detail_ToValue_ctor_helper(heap);
        }
    }
};
struct FixedStringTmp : FixedStringBase {
    size_t len;
    char inlineBuf[4048];
    FixedStringTmp(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        bnet_impl_detail_FixedString_Append_4048_uint64(this, s, n);
    }
    ~FixedStringTmp() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString::AssignChar(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp tmp(src, srcLen);
    size_t req = bnet_impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        bnet_impl_detail_FixedString_resize_wchar_t_4048(this, req);
        if (bnet_impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace ns_bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64

// @f4 0x142645630
namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64 {
extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_impl_detail_FixedString_Append_128_uint64(void* self, const char* src, size_t len) throw(...);
size_t bnet_impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void bnet_impl_detail_FixedString_resize_wchar_t_128(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, ...);
}

struct FixedStringBase {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase() : heap(0), cap(0) {}
    ~FixedStringBase() {
        if (heap) {
            bnet_impl_detail_ToValue_ctor_helper(heap);
        }
    }
};
struct FixedStringTmp : FixedStringBase {
    size_t len;
    char inlineBuf[128];
    FixedStringTmp(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        bnet_impl_detail_FixedString_Append_128_uint64(this, s, n);
    }
    ~FixedStringTmp() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString::AssignChar(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp tmp(src, srcLen);
    size_t req = bnet_impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        bnet_impl_detail_FixedString_resize_wchar_t_128(this, req);
        if (bnet_impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64

// @f4 0x142648b60
namespace ns_bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64 {
extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_impl_detail_FixedString_Append_49_uint64(void* self, const char* src, size_t len) throw(...);
size_t bnet_impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void bnet_impl_detail_FixedString_resize_wchar_t_49(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, ...);
}

struct FixedStringBase {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase() : heap(0), cap(0) {}
    ~FixedStringBase() {
        if (heap) {
            bnet_impl_detail_ToValue_ctor_helper(heap);
        }
    }
};
struct FixedStringTmp : FixedStringBase {
    size_t len;
    char inlineBuf[64];
    FixedStringTmp(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        bnet_impl_detail_FixedString_Append_49_uint64(this, s, n);
    }
    ~FixedStringTmp() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString::AssignChar(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp tmp(src, srcLen);
    size_t req = bnet_impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        bnet_impl_detail_FixedString_resize_wchar_t_49(this, req);
        if (bnet_impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace ns_bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64

// @f4 0x14269ea90
namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64 {
extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_impl_detail_FixedString_Append_256_uint64(void* self, const char* src, size_t len) throw(...);
size_t bnet_impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void bnet_impl_detail_FixedString_resize_wchar_t_256(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, ...);
}

struct FixedStringBase {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase() : heap(0), cap(0) {}
    ~FixedStringBase() {
        if (heap) {
            bnet_impl_detail_ToValue_ctor_helper(heap);
        }
    }
};
struct FixedStringTmp : FixedStringBase {
    size_t len;
    char inlineBuf[256];
    FixedStringTmp(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        bnet_impl_detail_FixedString_Append_256_uint64(this, s, n);
    }
    ~FixedStringTmp() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString::AssignChar(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp tmp(src, srcLen);
    size_t req = bnet_impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        bnet_impl_detail_FixedString_resize_wchar_t_256(this, req);
        if (bnet_impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64
