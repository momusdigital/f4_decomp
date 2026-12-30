// hkMemoryResourceHandle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkResourceHandle.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkStringBuf;

class hkMemoryResourceHandle : public hkResourceHandle
{
public:
    virtual ~hkMemoryResourceHandle();
    virtual const char *getName(hkStringBuf &) const;
    virtual void setName(const char *);
    virtual void setObject(void *, const hkClass *);
    virtual void removeExternalLink(const char *);
    virtual void clearExternalLinks();

    __declspec(align(8)) uint8_t m_variant[0x8];   // hkRefVariant, 0x10
    hkStringPtr m_name;   // 0x18
    __declspec(align(8)) uint8_t m_references[0x10];   // hkArray<hkMemoryResourceHandle::ExternalLink,hkContainerHeapAllocator>, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30
