// hkbSymbolLinker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkStringPtr;
class hkbSymbolIdMap;

class hkbSymbolLinker
{
public:
    hkbSymbolIdMap *link(const hkStringPtr *, int);
    hkbSymbolIdMap *link(const char **, int);

    __declspec(align(8)) uint8_t m_idToNameMap[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_nameToIdMap[0x18];   // hkStringMap<int,hkContainerHeapAllocator>, 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int addSymbol(const char *);
    void addSymbols(const hkStringPtr *, int);
    void addSymbols(const char **, int);
};   // 0x28
