// Functions of Havok/common/base/reflection/typetree/hkTrackerTypeTreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/hkSubString.h"

// @f4 0x141ab9c30  Havok/common/base/reflection/typetree/hkTrackerTypeTreeNode.cpp:24
struct StateHolder
{
    uint32_t state;
};

bool* hkTrackerTypeTreeNode_isNamedType(StateHolder* holder, bool* out)
{
    uint32_t state = holder->state;
    if ((state - 0x10) <= 2 || state == 3)
        *out = true;
    else
        *out = false;
    return out;
}

// @f4 0x141ab9c60  Havok/common/base/reflection/typetree/hkTrackerTypeTreeNode.cpp:29
namespace ns_hkTrackerTypeTreeNode_isNamedType_char {
// src: PC_PDB_2019 0x141ab9c60

class hkBool
{
public:
    char m_bool;

    operator bool() const { return m_bool != 0; }
};

class hkSubString
{
public:
    const char* m_string;
    int m_length;

    hkBool operator==(char const* str) const;
};

class hkTrackerTypeTreeNode
{
public:
    int m_type;
    int unk04;
    hkSubString m_name;
    int m_dimension;
    int unk1c;
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;

    hkBool isNamedType() const;
    hkBool isNamedType(char const* name) const;
};

hkBool hkTrackerTypeTreeNode::isNamedType(char const* name) const
{
    hkBool result;
    result.m_bool = (this->isNamedType() && (this->m_name == name)) ? 1 : 0;
    return result;
}
}   // namespace ns_hkTrackerTypeTreeNode_isNamedType_char

// @f4 0x141ab9cd0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeNode.cpp:34
hkOstream& operator<<(hkOstream&, const hkSubString&);
class hkTrackerTypeTreeNode {
public:
    enum Type { TYPE_UNKNOWN, TYPE_POINTER, TYPE_REFERENCE, TYPE_CLASS_TEMPLATE, TYPE_INT8, TYPE_INT16, TYPE_INT32, TYPE_INT64, TYPE_UINT8, TYPE_UINT16, TYPE_UINT32, TYPE_UINT64, TYPE_FLOAT32, TYPE_FLOAT64, TYPE_BOOL, TYPE_VOID, TYPE_NAMED, TYPE_ENUM, TYPE_CLASS, TYPE_ARRAY, TYPE_INT_VALUE };
    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;
    void dumpType(hkOstream& stream) const;
};

// src: PC_PDB_2019 0x141ab9cd0
void hkTrackerTypeTreeNode::dumpType(hkOstream& stream) const
{
    switch (m_type) {
    case TYPE_UNKNOWN: stream << "(Unknown)"; break;
    case TYPE_POINTER: m_contains->dumpType(stream); stream << "*"; break;
    case TYPE_REFERENCE: m_contains->dumpType(stream); stream << "&"; break;
    case TYPE_CLASS_TEMPLATE:
        stream << m_name;
        stream << '<';
        for (const hkTrackerTypeTreeNode* p = m_contains; p; p = p->m_next) {
            if (p != m_contains) stream << ',';
            p->dumpType(stream);
        }
        stream << '>';
        break;
    case TYPE_INT8: stream << "int8"; break;
    case TYPE_INT16: stream << "int16"; break;
    case TYPE_INT32: stream << "int32"; break;
    case TYPE_INT64: stream << "int64"; break;
    case TYPE_UINT8: stream << "uint8"; break;
    case TYPE_UINT16: stream << "uint16"; break;
    case TYPE_UINT32: stream << "uint32"; break;
    case TYPE_UINT64: stream << "uint64"; break;
    case TYPE_FLOAT32: stream << "float32"; break;
    case TYPE_FLOAT64: stream << "float64"; break;
    case TYPE_BOOL: stream << "bool"; break;
    case TYPE_VOID: stream << "void"; break;
    case TYPE_NAMED:
    case TYPE_ENUM:
    case TYPE_CLASS: stream << m_name; break;
    case TYPE_ARRAY:
        m_contains->dumpType(stream);
        stream << "[" << m_dimension << "]";
        break;
    case TYPE_INT_VALUE: stream << m_dimension; break;
    }
}

// @f4 0x141ab9fc0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeNode.cpp:16
namespace ns_hkTrackerTypeTreeNode_ctor {
struct hkTrackerTypeTreeNode;

struct hkTrackerTypeTreeNode
{
    int m_type; // +0x0
    uint8_t pad4[0x4];
    void* m_name_m_start; // +0x8
    void* m_name_m_end; // +0x10
    int m_dimension; // +0x18
    uint8_t pad1c[0x4];
    hkTrackerTypeTreeNode* m_contains; // +0x20
    hkTrackerTypeTreeNode* m_next; // +0x28
};


hkTrackerTypeTreeNode* hkTrackerTypeTreeNode_ctor(hkTrackerTypeTreeNode* apArg1, int type)
{
    apArg1->m_type = type;
    apArg1->m_name_m_start = 0;
    apArg1->m_name_m_end = 0;
    apArg1->m_dimension = 0;
    apArg1->m_contains = 0;
    apArg1->m_next = 0;
    return apArg1;
}
}   // namespace ns_hkTrackerTypeTreeNode_ctor

// @f4 0x141ab9ff0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeNode.cpp:157
extern void hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkTrackerTypeTreeNode_dumpType(void);

void hkTrackerTypeTreeNode_dumpType_2(int64_t node,uint64_t stream)
{
  if (node == 0) {
    hkOstream_operator_shl_char_2((uint64_t)(stream), (uint64_t)("(Unknown)"));
    return;
  }
  hkTrackerTypeTreeNode_dumpType();
  return;
}

// @f4 0x141aba010  Havok/common/base/container/substring/hkSubString.h:50
namespace ns_hkSubString_empty {
struct hkSubString;

struct hkSubString
{
    void* m_start; // +0x0
    void* m_end; // +0x8
    int empty();
};


int hkSubString::empty()
{
    m_start = 0;
    m_end = 0;
    return 0;
}
}   // namespace ns_hkSubString_empty
