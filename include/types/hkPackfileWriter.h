// hkPackfileWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hkVtableClassRegistry;

class hkPackfileWriter : public hkReferencedObject
{
public:
    virtual ~hkPackfileWriter();
    virtual void setContentsWithRegistry(const void *, const hkClass &, const hkVtableClassRegistry *, void *);
    virtual void setContents(const void *, const hkClass &, void *);
    virtual void addImport(const void *, const char *);
    virtual void addExport(const void *, const char *);
    virtual void save();
    virtual void addSection(const char *);
    virtual void setSectionForPointer(const void *, const char *);
    virtual void setSectionForClass(const hkClass &, const char *);
    unsigned int findSectionFor(const void *, const hkClass &, const char *);
    void addObject(const void *, const hkClass &, const hkVtableClassRegistry *, void *, const char *);
    void addPendingWrite(const void *, const hkClass &, const void *, const hkClass &, const char *);
    int notDuplicateMetaData(const void *, const hkClass *);
    unsigned int sectionTagToIndex(const char *);

    __declspec(align(8)) uint8_t m_pendingWrites[0x10];   // hkArray<hkPackfileWriter::PendingWrite,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_knownObjects[0x10];   // hkPointerMap<void const *,int,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_imports[0x10];   // hkPointerMap<void const *,char const *,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_exports[0x10];   // hkPointerMap<void const *,char const *,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_knownClasses[0x18];   // hkStringMap<hkClass const *,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_replacements[0x10];   // hkPointerMap<void const *,void const *,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_knownSections[0x10];   // hkArray<char *,hkContainerHeapAllocator>, 0x78
    __declspec(align(8)) uint8_t m_sectionTagToIndex[0x18];   // hkStringMap<int,hkContainerHeapAllocator>, 0x88
    __declspec(align(8)) uint8_t m_objectsWithUnregisteredClass[0x10];   // hkArray<hkVariant,hkContainerHeapAllocator>, 0xa0
    int m_contentsPtrPWIndex;   // 0xb0
    int m_contentsClassPWIndex;   // 0xb4
    int m_numDataInstances;   // 0xb8
    int m_numClassInstances;   // 0xbc
    __declspec(align(8)) uint8_t m_sectionOverrideByPointer[0x10];   // hkPointerMap<void const *,unsigned int,hkContainerHeapAllocator>, 0xc0
    __declspec(align(8)) uint8_t m_sectionOverrideByType[0x18];   // hkStringMap<unsigned int,hkContainerHeapAllocator>, 0xd0
    __declspec(align(8)) uint8_t m_pwIndexesFromReferencedPointer[0x28];   // hkSerializeMultiMap<void const *,int,hkPointerMap<void const *,int,hkContainerHeapAllocato, 0xe8
    __declspec(align(8)) uint8_t m_startOptions[0x28];   // hkPackfileWriter::Options, 0x110

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void getCurrentVersion(char *, int);
};   // 0x138
