// hkMeshTexture: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkMeshTexture : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum Format
    {
        Unknown,
        PNG,
        TGA,
        BMP,
        DDS,
        RAW,
    };

    virtual ~hkMeshTexture();
    virtual void getData(unsigned char *&, int &, int &);
    virtual void setData(unsigned char *, int, int);
    virtual void *createSampler() const;
    virtual int getFormat() const;
    virtual const char *getFilename() const;
    virtual void setFilename(const char *);
    virtual bool getHasMipMaps() const;
    virtual void setHasMipMaps(bool);
    virtual int getFilterMode() const;
    virtual void setFilterMode(int);
    virtual int getUsageHint() const;
    virtual void setUsageHint(int);
    virtual int getTextureCoordChannel() const;
    virtual void setTextureCoordChannel(int);
    virtual bool isReadOnly() const;
    virtual bool equals(const hkMeshTexture *) const;
};   // 0x10
