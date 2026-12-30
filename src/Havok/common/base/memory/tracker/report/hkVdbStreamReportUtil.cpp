// Functions of Havok/common/base/memory/tracker/report/hkVdbStreamReportUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkTrackerScanSnapshot.h"

// @f4 0x141a9d920  Havok/common/base/memory/tracker/report/hkVdbStreamReportUtil.cpp:16
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);

void writeModuleInfo(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = hkOstream_operator_shl_char_2((uint64_t)(argument2), (uint64_t)("Module( str=r\'\'\'"));
  value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(argument1));
  hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)("\'\'\' )\n"));
  return;
}

// @f4 0x141a9d960  Havok/common/base/memory/tracker/report/hkVdbStreamReportUtil.cpp:32
namespace ns_writeStackTrace {
struct Inner {
    void** array;
};

struct Context {
    void* builder;
    Inner* inner;
    int32_t index;
};

struct StringRange {
    char* begin;
    char* end;
};

extern char str_Location_loc;
extern char str_str_r;
extern char str_empty_65;

int hkString_lastIndexOf(char* buffer, uint8_t radix, void** values, int64_t index);
void* hkOstream_operator_shl_char_2(void* builder, const char* text);
void* hkOstream_operator_shl_uint64(void* builder, void* item);
void* operator_shl(void* builder, const StringRange* range);

void writeStackTrace(char* text, Context* context)
{
    void** values = context->inner->array;
    int64_t index = context->index;
    void* item = values[index];

    int length = hkString_lastIndexOf(text, 10, values, index);

    StringRange subText;
    subText.begin = text;
    subText.end = text + length;

    void* builder = hkOstream_operator_shl_char_2(context->builder, &str_Location_loc);
    builder = hkOstream_operator_shl_uint64(builder, item);
    builder = hkOstream_operator_shl_char_2(builder, &str_str_r);
    builder = operator_shl(builder, &subText);
    hkOstream_operator_shl_char_2(builder, &str_empty_65);

    ++context->index;
}
}   // namespace ns_writeStackTrace

// @f4 0x141a9da00  Havok/common/base/memory/tracker/report/hkVdbStreamReportUtil.cpp:42
extern const char str_empty_66[];

class hkOstream
{
public:
    hkOstream& operator<<(const char* text);
    int write(const char* buf, int nbytes);
};


const char* hkString_strChr(const char* s, int c);   // hkString::strRchr

// src: PC_PDB_2019 0x141a9da00
void _writeMemorySystemStats(const hkTrackerScanSnapshot* scanSnapshot, hkOstream* stream)
{
    const char* stats = scanSnapshot->getMemorySystemStatistics();
    if (stats)
    {
        const char* eol = hkString_strChr(stats, '\n');
        while (eol)
        {
            *stream << "Statistics( str='";
            stream->write(stats, (int)(eol - stats));
            *stream << str_empty_66;
            stats = eol + 1;
            eol = hkString_strChr(stats, '\n');
        }
    }
}

// @f4 0x141a9db40  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkTrackerScanSnapshot_Block_int(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141a9db70  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkTrackerTypeTreeNode_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141a9dbf0  Havok/common/base/container/pointermap/hkpointermap.h:191
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};


template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141a9dbf0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hkTrackerTypeTreeNode;

typedef const hkTrackerTypeTreeNode* ConstNodePtr;

template hkResult hkPointerMap<ConstNodePtr, int, hkContainerHeapAllocator>::get(ConstNodePtr key, int* out) const;
