// BSLightingShaderPropertyColorController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPoint3InterpController.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiUpdateData;

class NiColor;
class BSLightingShaderPropertyColorController : public NiPoint3InterpController
{
public:
    virtual ~BSLightingShaderPropertyColorController();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool IsEqual(NiObject *);
    virtual void Update(NiUpdateData &);
    virtual void GetTargetPoint3Value(NiPoint3 &);

    unsigned int uiType;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSLightingShaderPropertyColorController *, NiCloningProcess &);
    static NiObject *CreateObject();
    unsigned int QType() const;
    void SetType(unsigned int);
    static void InitSDM();
    NiColor *QTarget() const;
};   // 0x58
