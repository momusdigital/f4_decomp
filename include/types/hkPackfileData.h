// hkPackfileData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkResource.h"

class hkTypeInfoRegistry;

class hkClassNameRegistry;
class hkPackfileData : public hkResource
{
public:
    virtual ~hkPackfileData();
    virtual void callDestructors();
    virtual const char *getName() const;
    virtual void *getContentsPointer(const char *, const hkTypeInfoRegistry *) const;
    virtual const char *getContentsTypeName() const;
    void addAllocation(void *);
    void addChunk(void *, int, int);
    void removeExport(void *);
    void setContentsWithName(void *, const char *);
    unsigned int finishedObjects() const;

    void *m_topLevelObject;   // 0x10
    char *m_name;   // 0x18
    __declspec(align(8)) uint8_t m_trackedObjects[0x10];   // hkPointerMap<void *,char const *,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_trackedTypes[0x18];   // hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_packfileClassRegistry[0x8];   // hkRefPtr<hkClassNameRegistry const >, 0x48
    unsigned int m_destructorsEnabled;   // 0x50
    __declspec(align(8)) uint8_t m_memory[0x10];   // hkArray<void *,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_chunks[0x10];   // hkArray<hkPackfileData::Chunk,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_exports[0x10];   // hkArray<hkResource::Export,hkContainerHeapAllocator>, 0x78
    __declspec(align(8)) uint8_t m_imports[0x10];   // hkArray<hkResource::Import,hkContainerHeapAllocator>, 0x88
    __declspec(align(8)) uint8_t m_postFinishObjects[0x10];   // hkArray<hkVariant,hkContainerHeapAllocator>, 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setName(const char *);
    void addExport(const char *, void *);
    void addImport(const char *, void **);
    void setPackfileClassNameRegistry(const hkClassNameRegistry *);
};   // 0xa8
