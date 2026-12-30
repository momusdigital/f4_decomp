#pragma once
#include "f4_common.h"

struct ChildInfo {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};
