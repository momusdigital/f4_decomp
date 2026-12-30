// NiNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/BSTAtomicValue.h"
#include "shared/NiTObjectArray.h"

class BSFixedString;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;
class PerformOpFunc;

class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject *, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject *);
    virtual void DetachChild(NiAVObject *);
    virtual void DetachChild(NiAVObject *, NiPointer<NiAVObject> &);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject> &);
    virtual void SetAt(unsigned int, NiAVObject *);
    virtual void SetAt(unsigned int, NiAVObject *, NiPointer<NiAVObject> &);
    virtual void UpdateUpwardPass(NiUpdateData &);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiNode *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    unsigned int GetArrayCount() const;
    unsigned int GetChildCount() const;
    void DetachAllChildren();
    virtual void PerformOp(PerformOpFunc &);
    NiAVObject *GetAt(unsigned int) const;
    NiAVObject *GetAtChecked(unsigned int) const;
    virtual NiAVObject *GetObjectByName(const BSFixedString &);
    virtual void UpdateControllers(NiUpdateData &);
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateRigidDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateTransformAndBounds(NiUpdateData &);
    virtual void UpdateTransforms(NiUpdateData &);
    virtual void OnVisible(NiCullingProcess &);
    void CompactChildArray();
    virtual void SetSelectiveUpdateFlags(bool &, bool, bool &);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual const NiNode *IsNode() const;
    virtual NiNode *IsNode();

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    BSTAtomicValue<unsigned int> DirtyState;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool SameTopology(NiAVObject *, NiAVObject *);
};   // 0x140
