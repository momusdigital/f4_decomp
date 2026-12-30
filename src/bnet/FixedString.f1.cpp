// Functions of bnet/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdexcept>

// @f4 0x142620720
namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64 {
extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_impl_detail_FixedString_Append_wchar_t_256_uint64(void* self, const wchar_t* src, size_t len) throw(...);
size_t bnet_impl_StringUtil_WCharToChar(char* dst, size_t dstCap, const wchar_t* src, size_t srcLen) throw(...);
void bnet_impl_detail_FixedString_resize_char_256(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, ...);
}

struct FixedWStringBase {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    FixedWStringBase() : heap(0), cap(0) {}
    ~FixedWStringBase() {
        if (heap) {
            bnet_impl_detail_ToValue_ctor_helper(heap);
        }
    }
};

struct FixedWStringTmp : FixedWStringBase {
    size_t len;
    wchar_t inlineBuf[256];

    FixedWStringTmp(const wchar_t* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        bnet_impl_detail_FixedString_Append_wchar_t_256_uint64(this, s, n);
    }
    ~FixedWStringTmp() {}
    const wchar_t* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct LocalFixedString {
    char* heap;
    char* end;
    char* cap;
    size_t len;
    char inlineBuf[1];

    char* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignWChar(const wchar_t* src, size_t srcLen);
};

// Converts a wide-character string to UTF-8 and assigns it into this fixed-buffer string.
// src: reasoned name
void LocalFixedString::AssignWChar(const wchar_t* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedWStringTmp tmp(src, srcLen);
    size_t req = bnet_impl_StringUtil_WCharToChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
            } else {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::WCharToChar() count failed");
            }
        }
    } else {
        bnet_impl_detail_FixedString_resize_char_256(this, req);
        if (bnet_impl_StringUtil_WCharToChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
                } else {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::WCharToChar() failed");
                }
            }
        }
    }
}
}   // namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64

// @f4 0x1426b8440
namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64 {
extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_impl_detail_FixedString_Append_wchar_t_128(void* self, const wchar_t* src, size_t len) throw(...);
size_t bnet_impl_StringUtil_WCharToChar(char* dst, size_t dstCap, const wchar_t* src, size_t srcLen) throw(...);
void bnet_impl_detail_FixedString_resize_char_128(void* self, size_t newLen) throw(...);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, ...);
}

struct FixedWStringBase {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    FixedWStringBase() : heap(0), cap(0) {}
    ~FixedWStringBase() {
        if (heap) {
            bnet_impl_detail_ToValue_ctor_helper(heap);
        }
    }
};

struct FixedWStringTmp : FixedWStringBase {
    size_t len;
    wchar_t inlineBuf[128];

    FixedWStringTmp(const wchar_t* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        bnet_impl_detail_FixedString_Append_wchar_t_128(this, s, n);
    }
    ~FixedWStringTmp() {}
    const wchar_t* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct LocalFixedString {
    char* heap;
    char* end;
    char* cap;
    size_t len;
    char inlineBuf[1];

    char* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignWChar(const wchar_t* src, size_t srcLen);
};

// Converts a wide-character string to UTF-8 and assigns it into this fixed-buffer string.
// src: reasoned name
void LocalFixedString::AssignWChar(const wchar_t* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedWStringTmp tmp(src, srcLen);
    size_t req = bnet_impl_StringUtil_WCharToChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
            } else {
                bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::WCharToChar() count failed");
            }
        }
    } else {
        bnet_impl_detail_FixedString_resize_char_128(this, req);
        if (bnet_impl_StringUtil_WCharToChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
                } else {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(5, "FixedString Error: StringUtil::WCharToChar() failed");
                }
            }
        }
    }
}
}   // namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64
