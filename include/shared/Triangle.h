#pragma once
#include "f4_common.h"

struct Triangle {
    Triangle* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};
