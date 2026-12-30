// hkResourceHandle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkResourceBase.h"

class hkClass;
class hkResourceMap;

class hkResourceHandle : public hkResourceBase
{
public:
    virtual ~hkResourceHandle();
    virtual void setName(const char *);
    virtual void *getObject() const;
    virtual const hkClass *getClass() const;
    virtual void setObject(void *, const hkClass *);
    virtual void addExternalLink(const char *, const char *);
    virtual void removeExternalLink(const char *);
    virtual void getExternalLinks();
    virtual void clearExternalLinks();
    virtual void tryToResolveLinks(hkResourceMap &);
    virtual int getType() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10
