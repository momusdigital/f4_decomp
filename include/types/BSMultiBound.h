// BSMultiBound: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"

class BSMultiBoundShape;
class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSMultiBound : public NiObject
{
public:
    virtual ~BSMultiBound();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LinkObject(NiStream &);
    void SetShape(BSMultiBoundShape *);
    bool GetPointWithin(const NiPoint3 &) const;

    unsigned int uiBoundFrameCount;   // 0x10
    NiPointer<BSMultiBoundShape> spShape;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSMultiBound *, NiCloningProcess &);
    static NiObject *CreateObject();
    unsigned int QBoundFrameCount();
    int QCullResult();
};   // 0x20
