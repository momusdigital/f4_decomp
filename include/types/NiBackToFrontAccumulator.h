// NiBackToFrontAccumulator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiAccumulator.h"

class BSGeometry;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiBackToFrontAccumulator : public NiAccumulator
{
public:
    virtual ~NiBackToFrontAccumulator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    void SortObjectsByDepth(int, int);

    __declspec(align(8)) uint8_t m_kItems[0x18];   // NiTPointerList<BSGeometry *>, 0x18
    int m_iNumItems;   // 0x30
    int m_iMaxItems;   // 0x34
    BSGeometry **m_ppkItems;   // 0x38
    float *m_pfDepths;   // 0x40
    int m_iCurrItem;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiBackToFrontAccumulator *, NiCloningProcess &);
};   // 0x50
