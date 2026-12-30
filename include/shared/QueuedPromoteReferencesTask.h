#pragma once
#include "f4_common.h"

// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};
