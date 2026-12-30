// QueuedPromoteLocationReferencesTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/QueuedPromoteReferencesTask.h"

class BGSLocation;

class QueuedPromoteLocationReferencesTask : public QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteLocationReferencesTask();

    BGSLocation *pLocation;   // 0x78
};   // 0x80
