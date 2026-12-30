// Functions of bnet/DataMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <algorithm>
#include <cstring>
#include <new>
#include <type_traits>
#include <vector>
#include <stdlib.h>

// @f4 0x142681e90

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    void* first;
    void* last;
    void* limit;
};

struct SubObject
{
    ~SubObject();
};

struct ManagedObject
{
    HeapVector block;
    uint8_t unk18[0x17a0];
    SubObject subObject;    // +0x17b8
};

void bnet_DataMap_dtor(ManagedObject* object, uint64_t first, uint64_t second, uint64_t third)
{
    object->~ManagedObject();
}


// @f4 0x142682dd0
namespace ns_bnet_DataMap_GetRoot {
struct Object {
    char pad00[0x1790];
    char member[1];  // 1790
};
void bnet_DataMap_Initialize(Object* object);

// Runs bnet_DataMap_Initialize and returns the member at +0x1790.
void* bnet_DataMap_GetRoot(Object* object)
{
    bnet_DataMap_Initialize(object);
    return object->member;
}
}   // namespace ns_bnet_DataMap_GetRoot

// @f4 0x1426cd9f0
namespace ns_bnet_DataMap_ctor {
// src: reasoned name. Builds a request record: its text (a fixed 6000-byte string that moves to the heap when it
// grows past it), a count set to 1 and a zeroed parameter block whose last pointer is taken from the caller.

// src: shared symbol map (DynFixedString: a fixed 6000-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString
{
public:
    DynFixedString(const char* str, size_t len) : uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        Append(str, len);
    }
    ~DynFixedString() {}

    void Append(const char* str, size_t len);

    std::vector<char> kHeap;   // +000
    size_t uiLength;           // +018
    char cBuffer[6000];        // +020
};

// The zeroed parameter block of the record.
struct RequestParams
{
    RequestParams() : pUnk00(0), pUnk08(0), pUnk10(0), pUnk18(0), pUnk20(0), pUnk28(0), pUnk30(0), pContext(0), bDone(false) {}

    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    void* pUnk18;
    void* pUnk20;
    void* pUnk28;
    void* pUnk30;
    void* pContext;   // +38
    bool bDone;       // +40
};

class Request
{
public:
    Request(const char* str, size_t len, void* const& arContext);

    DynFixedString kText;     // +0000
    int32_t iCount;                     // +1790
    RequestParams kParams;    // +1798
};

Request::Request(const char* str, size_t len, void* const& arContext) :
    kText(str, len),
    iCount(1)
{
    kParams.pContext = arContext;
}
}   // namespace ns_bnet_DataMap_ctor

// @f4 0x1426cdc20
namespace ns_bnet_DataMap_Initialize {
// src: PC_PDB_2019 0x1426cdc20 (declaration types; jRead callee name from the PDB)

struct jReadElement
{
    int dataType;
    int elements;
    int bytelen;
    void* pValue;
};

namespace bnet
{
    struct ElementNode;
}

__int64 jRead(char* pJson, char* pQuery, jReadElement* pResult, bnet::ElementNode* pNode);

struct DynFixedString
{
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    size_t m_size;
    char m_buffer[6000];

    size_t capacity() const { return m_capacityEnd - m_begin; }
    bool dynamic() const { return capacity() != 0; }
    char* c_str() { return dynamic() ? m_begin : m_buffer; }
};

struct LocalElementNode
{
    int type;
    uint64_t data[8];
};

struct bnet_DataMap_Initialize
{
    DynFixedString m_body;
    LocalElementNode m_root;
    bool m_parsed;

    void Parse();
};

void bnet_DataMap_Initialize::Parse()
{
    if (!m_parsed) {
        m_parsed = true;
        char query = 0;
        jReadElement element;
        jRead(m_body.c_str(), &query, &element, (bnet::ElementNode*)&m_root);
    }
}
}   // namespace ns_bnet_DataMap_Initialize
