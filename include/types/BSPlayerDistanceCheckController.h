// BSPlayerDistanceCheckController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTimeController.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    virtual ~BSPlayerDistanceCheckController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    float GetCheckDistance(unsigned int) const;
    void SetCheckDistance(float, unsigned int);
    virtual void Update(NiUpdateData &);

    float fCheckDistance[2];   // 0x48
    float fLastDistance;   // 0x50
    void *pfnCallback;   // function *, 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *GetCallback();
    void SetCallback(void *);
};   // 0x60
