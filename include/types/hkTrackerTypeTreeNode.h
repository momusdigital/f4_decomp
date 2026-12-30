// hkTrackerTypeTreeNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkSubString.h"

class hkBool;
class hkOstream;

class hkTrackerTypeTreeNode
{
public:
    // src: PC_PDB_2019
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_POINTER,
        TYPE_REFERENCE,
        TYPE_CLASS_TEMPLATE,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_UINT8,
        TYPE_UINT16,
        TYPE_UINT32,
        TYPE_UINT64,
        TYPE_FLOAT32,
        TYPE_FLOAT64,
        TYPE_BOOL,
        TYPE_VOID,
        TYPE_NAMED,
        TYPE_ENUM,
        TYPE_CLASS,
        TYPE_ARRAY,
        TYPE_INT_VALUE,
        TYPE_END,
    };

    hkBool isNamedType(const char *) const;
    hkBool isNamedType() const;
    static void dumpType(const hkTrackerTypeTreeNode *, hkOstream &);
    void dumpType(hkOstream &) const;

    int m_type;   // 0x0
    hkSubString m_name;   // 0x8
    int m_dimension;   // 0x18
    const hkTrackerTypeTreeNode *m_contains;   // 0x20
    const hkTrackerTypeTreeNode *m_next;   // 0x28
};   // 0x30
