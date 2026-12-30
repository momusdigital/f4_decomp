// hkTypeManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkFreeList.h"

class hkBool;

class hkOstream;
class hkTypeManager : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF,
    };

    virtual ~hkTypeManager();
    void *addClass(const char *);
    void removeClass(void *);
    void *getClass(const char *) const;
    hkBool isOwned(void *) const;
    void *copyType(void *);
    void garbageCollect();
    void *getSubType(int) const;
    void *makePointer(void *);
    void *makeArray(int);
    void *makeArray(void *);
    void *makeTuple(void *, int);
    void *getClassPointer(const char *);
    void *replaceParent(void *, void *);
    void *replaceTerminal(void *, void *);
    void *parseTypeExpression(const char *);
    void *getType(int, const char *, int);
    static int getLegacyType(void *, const char **, int &);
    void *_addBuiltIn(int);

    void *m_homogenousClass;   // hkTypeManager::Type *, 0x10
    void *m_builtInTypes[10];   // hkTypeManager::Type *, 0x18
    __declspec(align(8)) uint8_t m_classMap[0x18];   // hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_typeMultiMap[0x10];   // hkPointerMultiMap<unsigned int,hkTypeManager::Type *>, 0x80
    hkFreeList m_typeFreeList;   // 0x90

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void renameClass(const char *, const char *);
    static void appendTypeExpression(void *, hkOstream &);
    static int getTerminalLegacyType(void *, const char **);
};   // 0x100
