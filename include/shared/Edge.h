#pragma once
#include "f4_common.h"
#include "shared/Triangle.h"

struct Edge {
    Triangle* m_triangle;
    int32_t m_index;

    __forceinline Edge() {}
    __forceinline Edge(Triangle* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge link() const {
        Triangle* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge next() const {
        return Edge(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge prev() const {
        return Edge(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};
