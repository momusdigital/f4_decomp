// BSPSysStripUpdateModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class BSPSysStripUpdateModifier : public NiPSysModifier
{
public:
    virtual ~BSPSysStripUpdateModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool IsEqual(NiObject *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);

    float fUpdateDeltaTime;   // 0x30
};   // 0x38
