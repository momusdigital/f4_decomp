// hkMemoryResourceContainer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkResourceContainer.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkResourceContainer;
class hkResourceHandle;
struct hkResult;
class hkStringBuf;

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    virtual ~hkMemoryResourceContainer();
    virtual const char *getName(hkStringBuf &) const;
    virtual hkResourceHandle *findResourceByName(const char *, const hkClass *, const hkResourceHandle *) const;
    virtual void destroyResource(hkResourceHandle *);
    virtual hkResourceContainer *getParent();
    virtual hkResourceContainer *createContainer(const char *);
    virtual void destroyContainer(hkResourceContainer *);
    virtual int getNumContainers();
    virtual hkResult parentTo(hkResourceContainer *);
    virtual hkResourceContainer *findContainerByName(const char *, const hkResourceContainer *) const;

    hkStringPtr m_name;   // 0x10
    hkMemoryResourceContainer *m_parent;   // 0x18
    __declspec(align(8)) uint8_t m_resourceHandles[0x10];   // hkArray<hkRefPtr<hkMemoryResourceHandle>,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_children[0x10];   // hkArray<hkRefPtr<hkMemoryResourceContainer>,hkContainerHeapAllocator>, 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x40
