// BSMultiBoundNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSNiNode.h"

class BSMultiBound;
class BSMultiBoundRoom;
class NiAVObject;
class NiBound;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSMultiBoundNode : public BSNiNode
{
public:
    virtual ~BSMultiBoundNode();
    virtual BSMultiBoundRoom *GetMultiBoundRoom();
    virtual bool QPointWithin(const NiPoint3 &);
    virtual int CheckBound(const NiBound &);
    virtual int CheckBound(const BSMultiBound &);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSMultiBoundNode *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual void OnVisible(NiCullingProcess &);
    void SetMultiBound(BSMultiBound *);
    void SetCullingMode(int);
    virtual void UpdateWorldBound();
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateUpwardPass(NiUpdateData &);
    static BSMultiBoundNode *FindMultiboundNode(NiAVObject *);

    NiPointer<BSMultiBound> spMultiBound;   // 0x140
    int CullingMode;   // 0x148
    float fLastAccumTime;   // 0x14c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    int QCullingMode();
    int QCullResult();
};   // 0x150
