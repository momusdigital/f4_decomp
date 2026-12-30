// BSLightingShaderPropertyFloatController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFloatInterpController.h"

class NiCloningProcess;
class NiObject;
class NiUpdateData;

class BSLightingShaderPropertyFloatController : public NiFloatInterpController
{
public:
    virtual ~BSLightingShaderPropertyFloatController();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void Update(NiUpdateData &);
    virtual const char *GetCtlrID();
    virtual void GetTargetFloatValue(float &);

    unsigned int uiType;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSLightingShaderPropertyFloatController *, NiCloningProcess &);
    static NiObject *CreateObject();
    unsigned int QType() const;
    void SetType(unsigned int);
    static void InitSDM();
    float *QTarget() const;
};   // 0x58
