// hkRelocationInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;

class hkRelocationInfo
{
public:
    void addLocal(int, int);
    void addGlobal(int, void *, const hkClass *, unsigned int);
    void addFinish(int, const char *);
    void addImport(int, const char *);

    __declspec(align(8)) uint8_t m_local[0x10];   // hkArray<hkRelocationInfo::Local,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_global[0x10];   // hkArray<hkRelocationInfo::Global,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_finish[0x10];   // hkArray<hkRelocationInfo::Finish,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_imports[0x10];   // hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>, 0x30
    void *m_pool;   // hkStorageStringMap<int,hkContainerHeapAllocator> *, 0x40
};   // 0x48
