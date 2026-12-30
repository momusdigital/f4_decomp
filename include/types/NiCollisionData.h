// NiCollisionData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiCollisionObject.h"

class NiAVObject;
class NiBoundingVolume;
class NiCloningProcess;
class NiOBBRoot;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiNode;
class NiCollisionData : public NiCollisionObject
{
public:
    // src: PC_PDB_2019
    enum PropagationMode
    {
        PROPAGATE_ON_SUCCESS,
        PROPAGATE_ON_FAILURE,
        PROPAGATE_ALWAYS,
        PROPAGATE_NEVER,
        PROPAGATIONMODE_POS,
    };

    // src: PC_PDB_2019
    enum CollisionMode
    {
        USE_OBB,
        USE_TRI,
        USE_ABV,
        NOTEST,
        USE_NIBOUND,
        COLLISIONMODE_POS,
    };

    virtual ~NiCollisionData();
    virtual NiPoint3 GetVelocity();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    void CreateWorldVertices();
    void UpdateWorldVertices();
    const NiPoint3 *GetWorldVertices() const;
    const NiPoint3 &GetWorldVelocity() const;
    int GetPropagationMode() const;
    int GetCollisionMode() const;
    virtual void Convert(unsigned int, void *);
    void SetModelSpaceABV(NiBoundingVolume *);
    NiBoundingVolume *GetModelSpaceABV() const;
    NiBoundingVolume *GetWorldSpaceABV() const;
    void CreateOBB(int);
    bool TestOBBCollisions(float, NiCollisionData *, NiAVObject *, NiAVObject *, int, int);
    int FindOBBCollisions(float, NiCollisionData *, NiAVObject *, NiAVObject *, NiAVObject *, NiAVObject *, int, int, bool &);
    bool GetWorldTriangle(unsigned short, NiPoint3 *&, NiPoint3 *&, NiPoint3 *&);
    static int GetCollisionTestType(NiAVObject *, NiAVObject *);

    NiPoint3 m_kLocalVelocity;   // 0x18
    NiPoint3 m_kWorldVelocity;   // 0x24
    int m_ePropagationMode;   // 0x30
    int m_eCollisionMode;   // 0x34
    NiBoundingVolume *m_pkModelABV;   // 0x38
    NiBoundingVolume *m_pkWorldABV;   // 0x40
    NiOBBRoot *m_pkOBBRoot;   // 0x48
    void *m_pfnCollideCallback;   // function *, 0x50
    void *m_pvCollideCallbackData;   // 0x58
    NiPoint3 *m_pkWorldVertex;   // 0x60
    NiPoint3 *m_pkWorldNormal;   // 0x68
    bool m_bWorldVerticesNeedUpdate;   // 0x70
    bool m_bWorldNormalsNeedUpdate;   // 0x71
    unsigned short m_usNumVertices;   // 0x72
    unsigned short m_usNumTriangles;   // 0x74
    bool m_bAuxCallbacks;   // 0x76

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiCollisionData *, NiCloningProcess &);
    void DestroyWorldVertices();
    void MarkVerticesAsChanged();
    void CreateWorldNormals();
    void UpdateWorldNormals();
    void DestroyWorldNormals();
    void MarkNormalsAsChanged();
    void SetPropagationMode(int);
    void SetCollisionMode(int);
    int TestCollisionProcessing(int, int);
    void DestroyOBB();
    NiNode *FindAncestorWithCollisionData(NiAVObject *);
    static void SetPrecacheAttributes(NiAVObject *, int);
};   // 0x78
