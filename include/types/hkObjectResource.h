// hkObjectResource: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkResource.h"
#include "types/hkVariant.h"

class hkTypeInfoRegistry;

class hkClassNameRegistry;
class hkObjectResource : public hkResource
{
public:
    virtual ~hkObjectResource();
    virtual void *stealContentsPointer(const char *, const hkTypeInfoRegistry *);
    virtual const char *getName() const;
    virtual void *getContentsPointer(const char *, const hkTypeInfoRegistry *) const;
    virtual const char *getContentsTypeName() const;

    hkVariant m_topLevelObject;   // 0x10
    __declspec(align(8)) uint8_t m_classRegistry[0x8];   // hkRefPtr<hkClassNameRegistry const >, 0x20
    __declspec(align(8)) uint8_t m_typeRegistry[0x8];   // hkRefPtr<hkTypeInfoRegistry const >, 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setClassNameRegistry(const hkClassNameRegistry *);
    void setTypeInfoRegistry(const hkTypeInfoRegistry *);
};   // 0x30
