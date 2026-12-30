// hkMeshMaterial: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkMeshTexture;
class hkMeshVertexBuffer;
struct hkResult;
class hkVector4f;
struct hkVertexFormat;

class hkMeshMaterial : public hkReferencedObject
{
public:
    virtual ~hkMeshMaterial();
    virtual hkResult createCompatibleVertexFormat(const hkVertexFormat &, hkVertexFormat &);
    virtual hkMeshVertexBuffer *createCompatibleVertexBuffer(hkMeshVertexBuffer *);
    virtual bool isCompatible(const hkMeshVertexBuffer *);
    virtual bool equals(const hkMeshMaterial *);
    virtual void setName(const char *);
    virtual const char *getName() const;
    virtual int getNumTextures() const;
    virtual hkMeshTexture *getTexture(int) const;
    virtual void addTexture(hkMeshTexture *);
    virtual void setTexture(int, hkMeshTexture *);
    virtual void getColors(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const;
    virtual void setColors(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    virtual unsigned __int64 getUserData() const;
    virtual void setUserData(unsigned __int64);
    virtual float getTesselationFactor() const;
    virtual void setTesselationFactor(float);
    virtual float getDisplacementAmount() const;
    virtual void setDisplacementAmount(float);
};   // 0x10
