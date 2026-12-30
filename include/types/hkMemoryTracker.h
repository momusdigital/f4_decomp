// hkMemoryTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
struct hkSubString;

class hkBool;
class hkMemoryTracker
{
public:
    virtual void onNewReferencedObject(const char *, unsigned __int64, void *);
    virtual void onDeleteReferencedObject(void *);
    virtual void onNewObject(const char *, unsigned __int64, void *);
    virtual void onDeleteObject(void *);
    virtual void onNewRaw(const char *, unsigned __int64, void *);
    virtual void onDeleteRaw(void *);
    virtual void addTypeDefinition();
    virtual void clearTypeDefinitions();
    virtual void *findTypeDefinition(const char *);
    virtual const hkClass *getClassType() const;
    virtual unsigned __int64 getTypeDefinitions(void **);
    virtual ~hkMemoryTracker();
    void *findTypeDefinition(const hkSubString &);
    void *findClassDefinition(const char *);
    void *findClassDefinition(const hkSubString &);
    static hkMemoryTracker &getInstance();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkBool isBasicType(const hkSubString &);
};   // 0x8
