#pragma once
#include "f4_common.h"

// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (TESRegionData)
class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual void unknown008();
    virtual void unknown010();
    virtual uint32_t unknown018() const;   // the kind of region data
};
