// Functions of bsplatform/BSModsManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <cstring>

// @f4 0x1425947f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x200];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1ff);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* pSrc, size_t count) {
    if (pSrc) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, pSrc, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, pSrc, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
