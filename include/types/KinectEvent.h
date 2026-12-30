// KinectEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/IDEvent.h"

class BSFixedString;
class KinectEvent : public IDEvent
{
public:
    virtual ~KinectEvent();

    BSFixedString strHeard;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Init(const BSFixedString &, const BSFixedString &);
};   // 0x40
