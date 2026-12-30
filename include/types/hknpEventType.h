// hknpEventType: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpEventType
{
public:
    // src: PC_PDB_2019
    enum Enum
    {
        TRIGGER,
        MANIFOLD_STATUS,
        MANIFOLD_PROCESSED,
        CONTACT_IMPULSE,
        CONTACT_IMPULSE_CLIPPED,
        BINARY_BODY_DEBUG_EVENT,
        USER_BINARY_0,
        USER_BINARY_1,
        USER_BINARY_2,
        USER_BINARY_3,
        END_OF_BINARY_BODY_EVENT,
        BODY_ACTIVATION,
        BODY_EXITED_BROAD_PHASE,
        LINEAR_INTEGRATION_CLIPPED,
        BODY_BREACHED_EXPANDED_AABB,
        UNARY_BODY_DEBUG_EVENT,
        USER_UNARY_0,
        USER_UNARY_1,
        USER_UNARY_2,
        USER_UNARY_3,
        END_OF_UNARY_BODY_EVENTS,
        CONSTRAINT_FORCE,
        CONSTRAINT_FORCE_EXCEEDED,
        RESERVED_0,
        RESERVED_1,
        RESERVED_2,
        RESERVED_3,
    };

};   // 0x1
