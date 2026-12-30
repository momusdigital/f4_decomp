// hkResourceContainer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkResourceBase.h"

class hkClass;
class hkResourceHandle;
class hkResourceMap;
struct hkResult;

class hkStringBuf;
class hkResourceContainer : public hkResourceBase
{
public:
    virtual ~hkResourceContainer();
    virtual hkResourceHandle *createResource(const char *, void *, const hkClass *);
    virtual void destroyResource(hkResourceHandle *);
    virtual int getNumResources();
    virtual hkResourceHandle *findResourceByName(const char *, const hkClass *, const hkResourceHandle *) const;
    virtual hkResourceContainer *getParent();
    virtual hkResourceContainer *createContainer(const char *);
    virtual void destroyContainer(hkResourceContainer *);
    virtual int getNumContainers();
    virtual hkResourceContainer *findContainerByName(const char *, const hkResourceContainer *) const;
    virtual hkResult parentTo(hkResourceContainer *);
    virtual void tryToResolveLinks(hkResourceMap &);
    virtual int getType() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void getPath(hkStringBuf &);
};   // 0x10
