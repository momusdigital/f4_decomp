// BSMultiIndexTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/BSShaderProperty.h"
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/BSTriShape.h"

class BSShaderProperty;
class NiCloningProcess;
class NiObject;

class BSFadeNode;
class BSMultiIndexTriShape : public BSTriShape
{
public:
    virtual ~BSMultiIndexTriShape();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSMultiIndexTriShape *, NiCloningProcess &);

    void *pAltIndexBuffer;   // BSGraphics::IndexBuffer *, 0x170
    unsigned int uiAltPrimCount;   // 0x178
    __declspec(align(4)) uint8_t MaterialProjection[0x40];   // DirectX::XMFLOAT4X4, 0x17c
    NiPointer<BSShaderProperty> spAdditionalShaderProperty;   // 0x1c0
    bool bUseAdditionalTriList;   // 0x1c8
    NiColorA fMaterialParams;   // 0x1cc
    float fMaterialScale;   // 0x1dc
    float fNormalDampener;   // 0x1e0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddAdditionalTriList(unsigned int, void *);
    void RemoveAdditionalTriList();
    void CloneAdditionalShaderProperty(BSShaderProperty *);
    const NiPointer<BSShaderProperty> &QAdditionalShaderProperty() const;
    void SetAdditionalShaderProperty(BSShaderProperty *);
    void SetFadeNode(BSFadeNode *);
};   // 0x1f0
