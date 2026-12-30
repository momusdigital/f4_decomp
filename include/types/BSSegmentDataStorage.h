// BSSegmentDataStorage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"
#include "NiPointer.h"

class BSGeometrySegmentData;
class NiRTTI;

class BSFixedString;
class BSSubIndexTriShape;
class NiCloningProcess;
class BSSegmentDataStorage : public NiExtraData
{
public:
    virtual ~BSSegmentDataStorage();
    virtual const NiRTTI *GetRTTI() const;

    NiPointer<BSGeometrySegmentData> spSegmentData;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSSegmentDataStorage *, NiCloningProcess &);
    void ApplyTo(BSSubIndexTriShape *) const;
    static void Restore(BSSubIndexTriShape *);
    static bool HasExtra(BSSubIndexTriShape *);
    static const BSFixedString &Tag();
};   // 0x20
