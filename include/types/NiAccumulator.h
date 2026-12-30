// NiAccumulator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class BSGeometry;
class NiBound;
class NiCamera;
class NiRTTI;
class NiVisibleArray;

class NiCloningProcess;
class NiAccumulator : public NiObject
{
public:
    virtual ~NiAccumulator();
    virtual void StartAccumulating(const NiCamera *);
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray(NiVisibleArray &);
    virtual void StartGroupingAlphas(const NiBound &, bool);
    virtual void StopGroupingAlphas();
    virtual bool RegisterObject(BSGeometry *);
    virtual const NiRTTI *GetRTTI() const;

    const NiCamera *m_pkCamera;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiAccumulator *, NiCloningProcess &);
    bool IsAccumulating() const;
};   // 0x18
