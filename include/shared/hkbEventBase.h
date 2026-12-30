#pragma once
#include "f4_common.h"

class hkbEventPayload;

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int getId() const;
    void setId(int);
    bool isValid() const;
    hkbEventPayload *getPayload() const;
};
