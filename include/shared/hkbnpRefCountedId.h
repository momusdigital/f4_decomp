#pragma once
#include "f4_common.h"

template <class Id>
struct hkbnpRefCountedId : hkReferencedObject {
    Id m_id;
};
