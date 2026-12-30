// BSFaceGenBaseMorphExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class BSFixedString;
class BSTriShape;
class NiPoint3;
class NiRTTI;

class BSFaceGenBaseMorphExtraData : public NiExtraData
{
public:
    virtual ~BSFaceGenBaseMorphExtraData();
    virtual const NiRTTI *GetRTTI() const;
    void AllocateBaseVerts();
    void ResetAllBaseVertices(BSTriShape *);
    static const BSFixedString &Tag();
    static void InitSDM();
    static void KillSDM();

    NiPoint3 *pBaseVerts;   // 0x18
    unsigned int iVertsCount;   // 0x20
    unsigned int iVertsModelCount;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FreeBaseVerts();
};   // 0x28
