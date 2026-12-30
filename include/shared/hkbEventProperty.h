#pragma once
#include "f4_common.h"

class hkbEventPayload;
struct hkbEventProperty {
    int m_id;
    void* m_payload;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setPayload(hkbEventPayload *);
};
