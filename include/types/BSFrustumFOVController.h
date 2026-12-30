// BSFrustumFOVController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFloatInterpController.h"

class NiRTTI;
class NiStream;
class NiUpdateData;

class BSFrustumFOVController : public NiFloatInterpController
{
public:
    virtual ~BSFrustumFOVController();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void Update(NiUpdateData &);
};   // 0x50
