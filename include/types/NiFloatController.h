// NiFloatController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiTimeController.h"

class NiCloningProcess;
class NiFloatData;
class NiFloatKey;
class NiRTTI;
class NiUpdateData;

class NiFloatController : public NiTimeController
{
public:
    virtual ~NiFloatController();
    virtual const NiRTTI *GetRTTI() const;
    virtual void Update(NiUpdateData &);
    NiFloatData *GetFloatData();
    NiFloatKey *GetAnim(unsigned int &, int &, unsigned char &) const;
    void ReplaceAnim(unsigned int, NiFloatKey *, int);
    virtual void ProcessClone(NiCloningProcess &);

    unsigned int m_uiLastIdx;   // 0x48
    NiPointer<NiFloatData> m_spFloatData;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiFloatController *, NiCloningProcess &);
};   // 0x58
