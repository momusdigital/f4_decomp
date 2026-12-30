// hkDefaultMemoryTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkCriticalSection.h"
#include "types/hkFreeList.h"
#include "types/hkMemoryTracker.h"

class hkClass;

class hkDefaultMemoryTracker : public hkMemoryTracker
{
public:
    virtual ~hkDefaultMemoryTracker();
    virtual void onNewReferencedObject(const char *, unsigned __int64, void *);
    virtual void onDeleteReferencedObject(void *);
    virtual void onNewObject(const char *, unsigned __int64, void *);
    virtual void onDeleteObject(void *);
    virtual void onNewRaw(const char *, unsigned __int64, void *);
    virtual void onDeleteRaw(void *);
    virtual void clearTypeDefinitions();
    virtual void *findTypeDefinition(const char *);
    virtual unsigned __int64 getTypeDefinitions(void **);
    virtual const hkClass *getClassType() const;
    void *_addClassAlloc(const char *, unsigned __int64, void *, int);
    void _removeClassAlloc(void *);

    hkBool m_trackingEnabled;   // 0x8
    __declspec(align(8)) uint8_t m_deletedMap[0x10];   // hkPointerMap<void *,int,hkDefaultMemoryTrackerAllocator>, 0x10
    __declspec(align(8)) uint8_t m_createdMap[0x10];   // hkPointerMap<void *,hkDefaultMemoryTracker::ClassAlloc *,hkDefaultMemoryTrackerAllocator>, 0x20
    hkFreeList m_classAllocFreeList;   // 0x30
    __declspec(align(8)) uint8_t m_classAllocMap[0x10];   // hkPointerMap<void *,hkDefaultMemoryTracker::ClassAlloc *,hkDefaultMemoryTrackerAllocator>, 0xa0
    __declspec(align(8)) uint8_t m_nameTypeMap[0x18];   // hkStringMap<hkMemoryTracker::TypeDefinition const *,hkDefaultMemoryTrackerAllocator>, 0xb0
    void *m_assertOnRemove;   // const hkDefaultMemoryTracker::ClassAlloc *, 0xc8
    hkCriticalSection m_criticalSection;   // 0xd0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *findClassAlloc(void *) const;
    void setAssertRemoveAlloc(void *);
    void clearTrackingHistory();
};   // 0xf8
