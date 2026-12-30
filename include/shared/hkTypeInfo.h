#pragma once
#include "f4_common.h"

// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void finishLoadedObjectWithoutTracker(void *, int) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const char *getTypeName() const;
    const void *getVtable() const;
};
