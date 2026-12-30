// hknpEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkCommand.h"

struct hknpManifoldProcessedEvent;

struct hknpEvent : public hkCommand
{
public:
    const hknpManifoldProcessedEvent &asManifoldProcessedEvent() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool isUnaryEvent() const;
    bool isBinaryEvent() const;
};   // 0x6
