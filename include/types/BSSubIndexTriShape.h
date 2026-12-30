// BSSubIndexTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSTriShape.h"

class BSGeometrySegmentData;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSSubIndexTriShape : public BSTriShape
{
public:
    virtual ~BSSubIndexTriShape();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    virtual void *GetCustomIndexBuffer() const;
    virtual BSGeometrySegmentData *GetSegmentData() const;
    void AdjustSegmentData(const unsigned int, const unsigned int, const unsigned int, const bool);

    NiPointer<BSGeometrySegmentData> spSegmentData;   // 0x170
    void *pCustomIndexBuffer;   // BSGraphics::IndexBuffer *, 0x178
    unsigned int uiNumCustomIndices;   // 0x180

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSSubIndexTriShape *, NiCloningProcess &);
    void KillCustomIndexBuffer();
    unsigned int QNumCustomIndices() const;
};   // 0x190
