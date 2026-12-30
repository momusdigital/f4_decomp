// hkLoader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hkRootLevelContainer;
class hkStreamReader;
class hkTypeInfoRegistry;

class hkLoader : public hkReferencedObject
{
public:
    virtual ~hkLoader();
    virtual hkRootLevelContainer *load(const char *);
    virtual hkRootLevelContainer *load(hkStreamReader *);
    virtual hkRootLevelContainer *load(const char *, hkTypeInfoRegistry *);
    virtual hkRootLevelContainer *load(hkStreamReader *, hkTypeInfoRegistry *);
    virtual void *load(const char *, const hkClass &);
    virtual void *load(hkStreamReader *, const hkClass &);
    virtual void *load(const char *, const hkClass &, hkTypeInfoRegistry *);
    virtual void *load(hkStreamReader *, const hkClass &, hkTypeInfoRegistry *);

    __declspec(align(8)) uint8_t m_loadedData[0x10];   // hkArray<hkResource *,hkContainerHeapAllocator>, 0x10
};   // 0x20
