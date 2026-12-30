// hkMeshBody: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkMatrix4f;
struct hkMeshBoneIndexMapping;
class hkMeshShape;
class hkMeshVertexBuffer;
struct hkResult;
class hkStringPtr;

class hkMeshBody : public hkReferencedObject
{
public:
    virtual ~hkMeshBody();
    virtual const hkMeshShape *getMeshShape() const;
    virtual void getTransform(hkMatrix4f &) const;
    virtual void setTransform(const hkMatrix4f &);
    virtual hkMeshVertexBuffer *getVertexBuffer(int);
    virtual int getNumIndexedTransforms();
    virtual void setIndexedTransforms(int, const hkMatrix4f *, int);
    virtual void getIndexedTransforms(int, hkMatrix4f *, int);
    virtual void getIndexedInverseTransforms(int, hkMatrix4f *, int);
    virtual const short *getIndexTransformsOrder() const;
    virtual const hkStringPtr *getIndexTransformNames() const;
    virtual const hkMeshBoneIndexMapping *getIndexMappings() const;
    virtual int getNumIndexMappings() const;
    virtual hkResult setPickingData(int, void *);
    virtual void completeUpdate();
    virtual void completeUpdate(const hkMatrix4f &);
    virtual const char *getName() const;
    virtual void setName(const char *);
};   // 0x10
