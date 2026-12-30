// BSEffectShaderPropertyFloatController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFloatInterpController.h"

class NiCloningProcess;
class NiObject;
class NiUpdateData;

class BSEffectShaderPropertyFloatController : public NiFloatInterpController
{
public:
    virtual ~BSEffectShaderPropertyFloatController();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual void Update(NiUpdateData &);

    unsigned int uiType;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSEffectShaderPropertyFloatController *, NiCloningProcess &);
    unsigned int QType() const;
    void SetType(unsigned int);
    static void InitSDM();
    float *QTarget() const;
};   // 0x58
