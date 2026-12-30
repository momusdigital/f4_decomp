// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <ctype.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141a10f10  Havok/script/vm/debugger/Breakpoint.cpp:43
namespace ns_hkbInternal_hks_Breakpoint_SameFileAs {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// hkbInternal::hks::as_lower (0x141a13270)
static char hkbInternal_hks_as_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

// hkbInternal::hks::same_char (0x141a13290)
static int hkbInternal_hks_same_char(char a, char b)
{
    if (hkbInternal_hks_as_lower(a) == hkbInternal_hks_as_lower(b))
        return 1;
    if (a == '\\' && b == '/')
        return 1;
    if (a == '/' && b == '\\')
        return 1;
    return 0;
}

class Breakpoint
{
public:
    enum bpStates
    {
    };
    enum expressionTypes
    {
    };

    bool SameFileAs(const char* file) const;

    char m_file[512];
    char m_expression[512];
    Breakpoint* m_next;
    Breakpoint* m_nextInChain;
    lua_State* m_coroutine;
    int m_targetHitCount;
    int m_hitCount;
    int m_line;
    int m_refCount;
    bpStates m_bpState;
    expressionTypes m_hitCountExpression;
};

// src: PC_PDB_2019 0x141a10f10
bool Breakpoint::SameFileAs(const char* file) const
{
    if (*file == '@')
        ++file;
    const char* mine = m_file;
    while (hkbInternal_hks_same_char(*mine, *file))
    {
        if (*mine == 0)
            return true;
        ++mine;
        ++file;
    }
    return false;
}
}
}
}   // namespace ns_hkbInternal_hks_Breakpoint_SameFileAs

// @f4 0x141a13290  Havok/script/vm/debugger/Breakpoint.cpp:35
namespace ns_hkbInternal_hks_same_char {
namespace hkbInternal
{
namespace hks
{
// hkbInternal::hks::as_lower (0x141a13270)
static char hkbInternal_hks_as_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

// src: PC_PDB_2019 0x141a13290
int same_char(char a, char b)
{
    if (hkbInternal_hks_as_lower(a) == hkbInternal_hks_as_lower(b))
        return 1;
    if (a == '\\' && b == '/')
        return 1;
    if (a == '/' && b == '\\')
        return 1;
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_same_char

// @f4 0x141a151b0  Havok/script/vm/luaplus/luastate_dumpobject.cpp:305
namespace ns_hkbInternal_LuaPlus_LuaState_DumpObject {
// src: PC_PDB_2019 0x141a151b0

namespace hkbInternal {

struct HksObject;

union HksValue {
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

struct lua_State {
    unsigned char pad00[0x48];
    HksObject* top; // m_apistack.top at +0x48
};

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int nparams;
    int ishksfunc;
    int linedefined;
    int lastlinedefined;
    char short_src[512];
    int callstack_level;
    int is_tail_call;
};

int lua_getinfo(lua_State* L, const char* what, lua_Debug* ar);
float hks_obj_tonumber(lua_State* L, const HksObject* obj);
const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
const void* hks_obj_topointer(const HksObject* obj);

namespace LuaPlus {

class LuaState;
class LuaObject;

class LuaStateOutFile {
public:
    virtual ~LuaStateOutFile();
    virtual bool Open(const char* fileName);
    virtual void Close();
    virtual void Print(const char* format, ...);

    void Indent(unsigned int indentLevel);

    void* m_file;
    bool m_fileOwner;
};

void luaI_addquotedbinary(LuaStateOutFile& file, const char* s, size_t l);
void WriteKey(LuaStateOutFile* file, LuaObject* key);

class LuaObject {
public:
    LuaObject() : m_state(0), m_next(0) {
        m_object.t = 0;
        m_object.v.native = 0;
    }
    LuaObject(LuaState* state);
    LuaObject(const LuaObject& src);
    ~LuaObject();
    LuaObject& operator=(const LuaObject& src);

    LuaObject hkbInternal_LuaPlus_LuaObject_operator_index_int(int key) const;
    void AssignNil(LuaState* state);
    size_t ObjLen() const;
    bool GetBoolean() const;

    LuaState* GetState() const { return m_state; }
    int Type() const { return static_cast<int>(m_object.t & 0xF); }
    bool IsNil() const { return (m_object.t & 0xF) == 0; }
    bool IsBoolean() const { return (m_object.t & 0xF) == 1; }
    bool IsLightUserData() const { return (m_object.t & 0xF) == 2; }
    bool IsNumber() const { return (m_object.t & 0xF) == 3; }
    bool IsString() const { return (m_object.t & 0xF) == 4; }
    bool IsTable() const { return (m_object.t & 0xF) == 5 || (m_object.t & 0xF) == 12; }
    bool IsUserData() const { return (m_object.t & 0xF) == 7; }
    bool IsFunction() const {
        int t = static_cast<int>(m_object.t & 0xF);
        return t == 9 || t == 10;
    }

    float GetNumber() const {
        return hks_obj_tonumber(reinterpret_cast<lua_State*>(m_state), &m_object);
    }
    const char* GetString() {
        return hks_obj_tolstring(reinterpret_cast<lua_State*>(m_state), &m_object, 0);
    }
    void Push() const {
        lua_State* L = reinterpret_cast<lua_State*>(m_state);
        HksObject* top = L->top;
        *top = m_object;
        L->top = top + 1;
    }

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

struct KeyValue {
    LuaObject key;
    LuaObject value;
};

template <class T>
class SimpleList {
public:
    struct CNode {
        CNode* pNext;
        CNode* pPrev;
        T data;
    };

    SimpleList() : m_pHead(0), m_pTail(0) {}
    ~SimpleList();

    void AddTail(const T& item) {
        CNode* pNewNode = new CNode(item);
        pNewNode->pPrev = m_pTail;
        pNewNode->pNext = 0;
        if (m_pTail) {
            m_pTail->pNext = pNewNode;
        } else {
            m_pHead = pNewNode;
        }
        m_pTail = pNewNode;
    }

    void Sort();

    CNode* m_pHead;
    CNode* m_pTail;
};

template <>
struct SimpleList<KeyValue>::CNode {
    CNode(const KeyValue& d) : data(d) {}
    CNode* pNext;
    CNode* pPrev;
    KeyValue data;
};

class LuaTableIterator {
public:
    LuaTableIterator(LuaObject& tableObj, bool doReset = true)
        : m_table(tableObj)
        , m_key(tableObj.GetState())
        , m_value(tableObj.GetState())
        , m_finished(false)
    {
        if (doReset) {
            m_key.AssignNil(m_table.GetState());
            Next();
        }
    }

    void Next();
    operator bool() const { return m_finished; }
    LuaObject& GetKey() { return m_key; }
    LuaObject& GetValue() { return m_value; }

    LuaObject m_table;
    LuaObject m_key;
    LuaObject m_value;
    bool m_finished;
};

class LuaState {
public:
    enum DumpObjectFlags {
        DUMP_ALPHABETICAL = 0x00000001,
        DUMP_WRITEALL     = 0x00000002,
        DUMP_POINTERS     = 0x00000004,
    };

    bool DumpObject(LuaStateOutFile& file, LuaObject& key, LuaObject& value,
                    unsigned int flags, int indentLevel, unsigned int maxIndentLevel);
};


// @f4-second-body
template <>
void SimpleList<KeyValue>::Sort() {
    if (m_pHead && m_pTail) {
        CNode* p = m_pHead;
        m_pHead = m_pTail;
        m_pTail = p;
    }
}

// @f4-second-body
template <>
SimpleList<KeyValue>::~SimpleList() {
    while (m_pHead) {
        CNode* p = m_pHead;
        m_pHead = m_pHead->pNext;
        delete p;
    }
    m_pTail = 0;
}

bool LuaState::DumpObject(LuaStateOutFile& file, LuaObject& key, LuaObject& value,
                          unsigned int flags, int indentLevel, unsigned int maxIndentLevel)
{
    bool alreadyIndented = (flags & 0xF0000000) != 0;
    flags &= 0x0FFFFFFF;

    int type = value.Type();
    if (type != 0) {
        if ((!alreadyIndented && (type == 2 || type == 7)) || type == 9 || type == 10) {
            if (flags & DUMP_WRITEALL) {
                if (!key.IsNil()) {
                    if (type == 7 || type == 2) {
                        file.Print("-- ");
                        WriteKey(&file, &key);
                        file.Print(" = '!!!USERDATA!!!'\r\n");
                        return true;
                    } else if (type >= 9 && type <= 10) {
                        lua_Debug ar;
                        value.Push();
                        lua_getinfo(reinterpret_cast<lua_State*>(this), ">S", &ar);
                        file.Print("-- ");
                        WriteKey(&file, &key);
                        file.Print(" = '!!!FUNCTION!!! %s %d'\r\n", ar.source, ar.linedefined);
                        return true;
                    } else {
                        file.Print("-- ");
                        WriteKey(&file, &key);
                        file.Print(" = '!!!HKS_CFUNCTION!!!'\r\n");
                        return true;
                    }
                }
            }
            return false;
        }
        const unsigned int indentSpaces = (indentLevel == -1) ? 0 : indentLevel;

        if (!alreadyIndented) {
            if (static_cast<unsigned int>(indentLevel) < maxIndentLevel) {
                file.Indent(indentSpaces);
            } else {
                file.Print(" ");
            }

            if (!key.IsNil()) {
                WriteKey(&file, &key);
                file.Print(" = ");
            }
        }

        type = value.Type();
        if (type == 1) {
            file.Print("%s", value.GetBoolean() ? "true" : "false");
        } else if (type == 3) {
            file.Print("%0.8g", static_cast<double>(value.GetNumber()));
        } else if (type == 4) {
            size_t len = value.ObjLen();
            const char* str = value.GetString();
            luaI_addquotedbinary(file, str, len);
        } else if (type == 5 || type == 12) {
            if (indentLevel != -1) {
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                    file.Indent(indentSpaces);
                }
                if (flags & DUMP_POINTERS) {
                    file.Print("{ --%8x\r\n", hks_obj_topointer(&value.m_object));
                } else {
                    file.Print("{");
                }
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                }
            }

            int num = 1;
            bool wroteComma = false;
            bool hasSequential = false;
            {
                LuaObject value1 = value.hkbInternal_LuaPlus_LuaObject_operator_index_int(1);
                LuaObject value2 = value.hkbInternal_LuaPlus_LuaObject_operator_index_int(2);
                if (!value1.IsNil() && !value2.IsNil()) {
                    bool first = true;
                    bool done = false;
                    for (; !done; ++num) {
                        LuaObject value3 = value.hkbInternal_LuaPlus_LuaObject_operator_index_int(num);
                        if (value3.IsNil()) {
                            break;
                        }
                        if (!first && indentLevel != -1) {
                            file.Print(",");
                            if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                                file.Print("\r\n");
                            }
                        }
                        LuaObject nilObj(this);
                        DumpObject(file, nilObj, value3, flags, indentLevel + 1, maxIndentLevel);
                        first = false;
                    }
                }
            }

            if (num > 1) {
                hasSequential = true;
            }

            if (flags & DUMP_ALPHABETICAL) {
                SimpleList<KeyValue> keys;
                for (LuaTableIterator it(value); it; it.Next()) {
                    const int& keyType = it.GetKey().Type();
                    if (keyType == 3 && hasSequential) {
                        float f = it.GetKey().GetNumber();
                        int i = static_cast<int>(f);
                        if (f == static_cast<float>(i) && i >= 1 && i < num) {
                            continue;
                        }
                    }
                    KeyValue info;
                    info.key = it.GetKey();
                    info.value = it.GetValue();
                    keys.AddTail(info);
                }

                keys.Sort();

                if (keys.m_pHead != 0) {
                    if (hasSequential && indentLevel != -1) {
                        file.Print(", ");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                            file.Print("\r\n");
                        }
                        wroteComma = true;
                    }
                }

                for (SimpleList<KeyValue>::CNode* pos = keys.m_pHead; pos; ) {
                    SimpleList<KeyValue>::CNode* cur = pos;
                    pos = pos->pNext;
                    KeyValue& kv = cur->data;
                    bool ret = DumpObject(file, kv.key, kv.value, flags, indentLevel + 1, maxIndentLevel);
                    if (indentLevel != -1 && ret) {
                        file.Print(",");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                            file.Print("\r\n");
                        }
                    }
                }
            } else {
                for (LuaTableIterator it(value); it; it.Next()) {
                    const int& keyType = it.GetKey().Type();
                    if (keyType == 3 && hasSequential) {
                        float f = it.GetKey().GetNumber();
                        int i = static_cast<int>(f);
                        if (f == static_cast<float>(i) && i >= 1 && i < num) {
                            continue;
                        }
                    }
                    if (hasSequential && !value.IsNil() && !wroteComma) {
                        if (indentLevel != -1) {
                            file.Print(", ");
                            if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                                file.Print("\r\n");
                            }
                        }
                        wroteComma = true;
                    }
                    bool ret = DumpObject(file, it.GetKey(), it.GetValue(), flags, indentLevel + 1, maxIndentLevel);
                    if (ret && indentLevel != -1) {
                        file.Print(",");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                            file.Print("\r\n");
                        }
                    }
                }
            }

            if (hasSequential && !wroteComma && indentLevel != -1) {
                file.Print(",");
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                }
            }

            file.Indent(indentSpaces);
            if (indentLevel == 0) {
                file.Print("}");
                if (maxIndentLevel > 1) {
                    file.Print("\r\n\r\n");
                }
            } else if (indentLevel > 0) {
                file.Print("}");
            }
        }

        if (indentLevel == 0 && maxIndentLevel != 0) {
            file.Print("\r\n");
        }

        return true;
    }
    return false;
}

} // namespace LuaPlus
} // namespace hkbInternal
}   // namespace ns_hkbInternal_LuaPlus_LuaState_DumpObject

// @f4 0x141a18600  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:2789
#pragma push_macro("CHUNK_ALIGN_MASK")
#pragma push_macro("CHUNK_OVERHEAD")
#pragma push_macro("CINUSE_BIT")
#pragma push_macro("FENCEPOST_HEAD")
#pragma push_macro("FLAG_BITS")
#pragma push_macro("FOUR_SIZE_T_SIZES")
#pragma push_macro("INUSE_BITS")
#pragma push_macro("MALLOC_ALIGNMENT")
#pragma push_macro("MIN_CHUNK_SIZE")
#pragma push_macro("NSMALLBINS")
#pragma push_macro("NTREEBINS")
#pragma push_macro("PINUSE_BIT")
#pragma push_macro("SIZE_T_BITSIZE")
#pragma push_macro("SIZE_T_ONE")
#pragma push_macro("SIZE_T_SIZE")
#pragma push_macro("SMALLBIN_SHIFT")
#pragma push_macro("TOP_FOOT_SIZE")
#pragma push_macro("TREEBIN_SHIFT")
#pragma push_macro("TWO_SIZE_T_SIZES")
#pragma push_macro("align_offset")
#pragma push_macro("chunk2mem")
#pragma push_macro("chunk_plus_offset")
#pragma push_macro("chunksize")
#pragma push_macro("clear_pinuse")
#pragma push_macro("compute_tree_index")
#pragma push_macro("idx2bit")
#pragma push_macro("insert_chunk")
#pragma push_macro("insert_large_chunk")
#pragma push_macro("insert_small_chunk")
#pragma push_macro("is_small")
#pragma push_macro("leftshift_for_tree_index")
#pragma push_macro("mark_smallmap")
#pragma push_macro("mark_treemap")
#pragma push_macro("pad_request")
#pragma push_macro("set_foot")
#pragma push_macro("set_free_with_pinuse")
#pragma push_macro("set_size_and_pinuse_of_free_chunk")
#pragma push_macro("set_size_and_pinuse_of_inuse_chunk")
#pragma push_macro("small_index")
#pragma push_macro("smallbin_at")
#pragma push_macro("smallmap_is_marked")
#pragma push_macro("treebin_at")
#pragma push_macro("treemap_is_marked")
namespace ns_hkbInternal_hks_dlmalloc_add_segment {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.4 (malloc_chunk)
            struct malloc_chunk
            {
                size_t prev_foot;         // 0x00
                size_t head;              // 0x08
                malloc_chunk* fd;         // 0x10
                malloc_chunk* bk;         // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_tree_chunk)
            struct malloc_tree_chunk
            {
                size_t prev_foot;                 // 0x00
                size_t head;                      // 0x08
                malloc_tree_chunk* fd;            // 0x10
                malloc_tree_chunk* bk;            // 0x18
                malloc_tree_chunk* child[2];      // 0x20
                malloc_tree_chunk* parent;        // 0x30
                unsigned int index;               // 0x38
            };

            // src: dlmalloc 2.8.4 (malloc_segment)
            struct malloc_segment
            {
                char* base;               // 0x00
                size_t size;              // 0x08
                malloc_segment* next;     // 0x10
                unsigned int sflags;      // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_state, 64-bit, no locks; offsets from the game code)
            struct malloc_state
            {
                unsigned int smallmap;          // 0x00
                unsigned int treemap;           // 0x04
                size_t dvsize;                  // 0x08
                size_t topsize;                 // 0x10
                char* least_addr;               // 0x18
                malloc_chunk* dv;               // 0x20
                malloc_chunk* top;              // 0x28
                size_t trim_check;              // 0x30
                size_t release_checks;          // 0x38
                size_t magic;                   // 0x40
                malloc_chunk* smallbins[(32 + 1) * 2];   // 0x48
                malloc_tree_chunk* treebins[32];         // 0x258
                size_t footprint;               // 0x358
                size_t max_footprint;           // 0x360
                unsigned int mflags;            // 0x368
                malloc_segment seg;             // 0x370
            };
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_chunk;
using hkbInternal::hks::dlmalloc::malloc_tree_chunk;
using hkbInternal::hks::dlmalloc::malloc_segment;
using hkbInternal::hks::dlmalloc::malloc_state;

typedef malloc_chunk* mchunkptr;
typedef malloc_chunk* sbinptr;
typedef malloc_tree_chunk* tchunkptr;
typedef malloc_tree_chunk* tbinptr;
typedef malloc_segment* msegmentptr;
typedef malloc_state* mstate;
typedef unsigned int bindex_t;
typedef unsigned int binmap_t;
typedef unsigned int flag_t;

// src: dlmalloc 2.8.4 (malloc_params)
struct malloc_params
{
    volatile size_t magic;    // 0x00 (volatile as declared in malloc-2.8.4.c:2477)
    size_t page_size;         // 0x08
    size_t granularity;       // 0x10
    size_t mmap_threshold;    // 0x18
    size_t trim_threshold;    // 0x20
    flag_t default_mflags;    // 0x28
};

extern malloc_params mparams;   // hkbInternal::hks::dlmalloc::mparams (file-static)

// src: dlmalloc 2.8.4 (the chunk and bin macros this function uses, from malloc-2.8.4.c; the build has no run-time
// checks, so the RTCHECK branches are left out)
#define SIZE_T_SIZE             (sizeof(size_t))
#define SIZE_T_BITSIZE          (sizeof(size_t) << 3)
#define SIZE_T_ONE              ((size_t)1)
#define TWO_SIZE_T_SIZES        (SIZE_T_SIZE << 1)
#define FOUR_SIZE_T_SIZES       (SIZE_T_SIZE << 2)
#define MALLOC_ALIGNMENT        ((size_t)8U)
#define CHUNK_ALIGN_MASK        (MALLOC_ALIGNMENT - SIZE_T_ONE)
#define CHUNK_OVERHEAD          (SIZE_T_SIZE)
#define MIN_CHUNK_SIZE          ((sizeof(malloc_chunk) + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define TOP_FOOT_SIZE           (0x48)
#define PINUSE_BIT              (SIZE_T_ONE)
#define CINUSE_BIT              (SIZE_T_ONE << 1)
#define INUSE_BITS              (PINUSE_BIT | CINUSE_BIT)
#define FLAG_BITS               (PINUSE_BIT | CINUSE_BIT | (SIZE_T_ONE << 2))
#define FENCEPOST_HEAD          (INUSE_BITS | SIZE_T_SIZE)
#define NTREEBINS               (32U)
#define SMALLBIN_SHIFT          (3U)
#define TREEBIN_SHIFT           (8U)
#define NSMALLBINS              (32U)
#define align_offset(A) ((((size_t)(A) & CHUNK_ALIGN_MASK) == 0) ? 0 : ((MALLOC_ALIGNMENT - ((size_t)(A) & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK))
#define pad_request(req)        (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define chunk2mem(p)            ((void*)((char*)(p) + TWO_SIZE_T_SIZES))
#define chunksize(p)            ((p)->head & ~(FLAG_BITS))
#define chunk_plus_offset(p, s) ((mchunkptr)(((char*)(p)) + (s)))
#define clear_pinuse(p)         ((p)->head &= ~PINUSE_BIT)
#define set_foot(p, s)          (((mchunkptr)((char*)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) ((p)->head = (s | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))
#define set_size_and_pinuse_of_inuse_chunk(M, p, s) ((p)->head = (s | PINUSE_BIT | CINUSE_BIT))
#define is_small(s)             (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s)          ((s) >> SMALLBIN_SHIFT)
#define smallbin_at(M, i)       ((sbinptr)((char*)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i)        (&((M)->treebins[i]))
#define idx2bit(i)              ((binmap_t)(1) << (i))
#define mark_smallmap(M, i)     ((M)->smallmap |= idx2bit(i))
#define smallmap_is_marked(M, i) ((M)->smallmap & idx2bit(i))
#define mark_treemap(M, i)      ((M)->treemap |= idx2bit(i))
#define treemap_is_marked(M, i) ((M)->treemap & idx2bit(i))
#define leftshift_for_tree_index(i) ((i == NTREEBINS - 1) ? 0 : ((SIZE_T_BITSIZE - SIZE_T_ONE) - (((i) >> 1) + TREEBIN_SHIFT - 2)))

// The library's block macros, each on one line.
#define compute_tree_index(S, I) { size_t X = S >> TREEBIN_SHIFT; if (X == 0) I = 0; else if (X > 0xFFFF) I = NTREEBINS - 1; else { unsigned int K; _BitScanReverse((unsigned long*)&K, (unsigned long)X); I = (bindex_t)((K << 1) + ((S >> (K + (TREEBIN_SHIFT - 1)) & 1))); } }
#define insert_small_chunk(M, P, S) { bindex_t I = (bindex_t)small_index(S); mchunkptr B = smallbin_at(M, I); mchunkptr F = B; if (!smallmap_is_marked(M, I)) mark_smallmap(M, I); else F = B->fd; B->fd = P; F->bk = P; P->fd = F; P->bk = B; }
#define insert_large_chunk(M, X, S) { tbinptr* H; bindex_t I; compute_tree_index(S, I); H = treebin_at(M, I); X->index = I; X->child[0] = X->child[1] = 0; if (!treemap_is_marked(M, I)) { mark_treemap(M, I); *H = X; X->parent = (tchunkptr)H; X->fd = X->bk = X; } else { tchunkptr T = *H; size_t K = S << leftshift_for_tree_index(I); for (;;) { if (chunksize(T) != S) { tchunkptr* C = &(T->child[(K >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1]); K <<= 1; if (*C != 0) T = *C; else { *C = X; X->parent = T; X->fd = X->bk = X; break; } } else { tchunkptr F = T->fd; T->fd = F->bk = X; X->fd = F; X->bk = T; X->parent = 0; break; } } } }
#define insert_chunk(M, P, S) if (is_small(S)) insert_small_chunk(M, P, S) else { tchunkptr TP = (tchunkptr)(P); insert_large_chunk(M, TP, S); }

// hkbInternal::hks::dlmalloc::init_top (file-static): makes a chunk the top chunk.
static void hkbInternal_hks_dlmalloc_init_top(mstate m, mchunkptr p, size_t psize)
{
    // Ensure alignment
    size_t offset = align_offset(chunk2mem(p));
    p = (mchunkptr)((char*)p + offset);
    psize -= offset;

    m->top = p;
    m->topsize = psize;
    p->head = psize | PINUSE_BIT;
    // set size of fake trailing chunk holding overhead space only once
    chunk_plus_offset(p, psize)->head = TOP_FOOT_SIZE;
    m->trim_check = mparams.trim_threshold; // reset on each update
}

// hkbInternal::hks::dlmalloc::segment_holding (file-static): the segment that holds an address, or 0.
static msegmentptr hkbInternal_hks_dlmalloc_segment_holding(mstate m, char* addr)
{
    msegmentptr sp = &m->seg;
    for (;;)
    {
        if (addr >= sp->base && addr < sp->base + sp->size)
            return sp;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// hkbInternal::hks::dlmalloc::add_segment (dlmalloc's): adds a new segment and makes it the top, keeping the rest
// of the old top as a free chunk. It is file-static in the game, so it keeps its placeholder name here.
// src: PC_PDB_2019 0x141a18600
void hkbInternal_hks_dlmalloc_add_segment(mstate m, char* tbase, size_t tsize, flag_t mmapped)
{
    // Determine locations and sizes of segment, fenceposts, old top
    char* old_top = (char*)m->top;
    msegmentptr oldsp = hkbInternal_hks_dlmalloc_segment_holding(m, old_top);
    char* old_end = oldsp->base + oldsp->size;
    size_t ssize = pad_request(sizeof(malloc_segment));
    char* rawsp = old_end - (ssize + FOUR_SIZE_T_SIZES + CHUNK_ALIGN_MASK);
    size_t offset = align_offset(chunk2mem(rawsp));
    char* asp = rawsp + offset;
    char* csp = (asp < (old_top + MIN_CHUNK_SIZE)) ? old_top : asp;
    mchunkptr sp = (mchunkptr)csp;
    msegmentptr ss = (msegmentptr)(chunk2mem(sp));
    mchunkptr tnext = chunk_plus_offset(sp, ssize);
    mchunkptr p = tnext;
    int nfences = 0;

    // reset top to new space
    hkbInternal_hks_dlmalloc_init_top(m, (mchunkptr)tbase, tsize - TOP_FOOT_SIZE);

    // Set up segment record
    set_size_and_pinuse_of_inuse_chunk(m, sp, ssize);
    *ss = m->seg; // Push current record
    m->seg.base = tbase;
    m->seg.size = tsize;
    m->seg.sflags = mmapped;
    m->seg.next = ss;

    // Insert trailing fenceposts
    for (;;)
    {
        mchunkptr nextp = chunk_plus_offset(p, SIZE_T_SIZE);
        p->head = FENCEPOST_HEAD;
        ++nfences;
        if ((char*)(&(nextp->head)) < old_end)
            p = nextp;
        else
            break;
    }

    // Insert the rest of old top into a bin as an ordinary free chunk
    if (csp != old_top)
    {
        mchunkptr q = (mchunkptr)old_top;
        size_t psize = csp - old_top;
        mchunkptr tn = chunk_plus_offset(q, psize);
        set_free_with_pinuse(q, psize, tn);
        insert_chunk(m, q, psize);
    }
}
}   // namespace ns_hkbInternal_hks_dlmalloc_add_segment
#pragma pop_macro("CHUNK_ALIGN_MASK")
#pragma pop_macro("CHUNK_OVERHEAD")
#pragma pop_macro("CINUSE_BIT")
#pragma pop_macro("FENCEPOST_HEAD")
#pragma pop_macro("FLAG_BITS")
#pragma pop_macro("FOUR_SIZE_T_SIZES")
#pragma pop_macro("INUSE_BITS")
#pragma pop_macro("MALLOC_ALIGNMENT")
#pragma pop_macro("MIN_CHUNK_SIZE")
#pragma pop_macro("NSMALLBINS")
#pragma pop_macro("NTREEBINS")
#pragma pop_macro("PINUSE_BIT")
#pragma pop_macro("SIZE_T_BITSIZE")
#pragma pop_macro("SIZE_T_ONE")
#pragma pop_macro("SIZE_T_SIZE")
#pragma pop_macro("SMALLBIN_SHIFT")
#pragma pop_macro("TOP_FOOT_SIZE")
#pragma pop_macro("TREEBIN_SHIFT")
#pragma pop_macro("TWO_SIZE_T_SIZES")
#pragma pop_macro("align_offset")
#pragma pop_macro("chunk2mem")
#pragma pop_macro("chunk_plus_offset")
#pragma pop_macro("chunksize")
#pragma pop_macro("clear_pinuse")
#pragma pop_macro("compute_tree_index")
#pragma pop_macro("idx2bit")
#pragma pop_macro("insert_chunk")
#pragma pop_macro("insert_large_chunk")
#pragma pop_macro("insert_small_chunk")
#pragma pop_macro("is_small")
#pragma pop_macro("leftshift_for_tree_index")
#pragma pop_macro("mark_smallmap")
#pragma pop_macro("mark_treemap")
#pragma pop_macro("pad_request")
#pragma pop_macro("set_foot")
#pragma pop_macro("set_free_with_pinuse")
#pragma pop_macro("set_size_and_pinuse_of_free_chunk")
#pragma pop_macro("set_size_and_pinuse_of_inuse_chunk")
#pragma pop_macro("small_index")
#pragma pop_macro("smallbin_at")
#pragma pop_macro("smallmap_is_marked")
#pragma pop_macro("treebin_at")
#pragma pop_macro("treemap_is_marked")

// @f4 0x141a18870  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:2844
#pragma push_macro("CINUSE")
#pragma push_macro("FLAG4")
#pragma push_macro("FLAG_BITS")
#pragma push_macro("MALLOC_ALIGNMENT")
#pragma push_macro("MAX_RELEASE_CHECK_RATE")
#pragma push_macro("PREV_INUSE")
#pragma push_macro("SEG_IMMUTABLE")
#pragma push_macro("SIZE_T_SIZE")
#pragma push_macro("TOP_FOOT_SIZE")
#pragma push_macro("USE_MMAP_BIT")
#pragma push_macro("chunk2mem")
#pragma push_macro("chunk_plus_offset")
#pragma push_macro("mem2chunk")
#pragma push_macro("next_chunk")
namespace ns_hkbInternal_hks_dlmalloc_sys_alloc {
// src: reasoned - dlmalloc 2.8 types and macros of hkbInternal::hks::dlmalloc,
// offsets checked against the code.
#define SIZE_T_SIZE 8
#define MALLOC_ALIGNMENT 8
#define TOP_FOOT_SIZE 72
#define PREV_INUSE 1
#define CINUSE 2
#define FLAG4 4
#define FLAG_BITS (PREV_INUSE | CINUSE | FLAG4)
#define USE_MMAP_BIT 1
#define MAX_RELEASE_CHECK_RATE 4095
#define SEG_IMMUTABLE 8

namespace hkbInternal
{
namespace hks
{
namespace dlmalloc
{

struct malloc_chunk;
struct malloc_tree_chunk;
struct malloc_segment;

struct malloc_chunk
{
  unsigned __int64 prev_foot;
  unsigned __int64 head;
  malloc_chunk* fd;
  malloc_chunk* bk;
};

struct malloc_tree_chunk
{
  unsigned __int64 prev_foot;
  unsigned __int64 head;
  malloc_tree_chunk* fd;
  malloc_tree_chunk* bk;
  malloc_tree_chunk* child[2];
  malloc_tree_chunk* parent;
  unsigned int index;
};

struct malloc_segment
{
  char* base;
  unsigned __int64 size;
  malloc_segment* next;
  unsigned int sflags;
};

struct malloc_state
{
  unsigned int smallmap;
  unsigned int treemap;
  unsigned __int64 dvsize;
  unsigned __int64 topsize;
  char* least_addr;
  malloc_chunk* dv;
  malloc_chunk* top;
  unsigned __int64 trim_check;
  unsigned __int64 release_checks;
  unsigned __int64 magic;
  malloc_chunk* smallbins[66];
  malloc_tree_chunk* treebins[32];
  unsigned __int64 footprint;
  unsigned __int64 max_footprint;
  unsigned int mflags;
  malloc_segment seg;
};

typedef malloc_state* mstate;
typedef malloc_segment* msegmentptr;
typedef malloc_chunk* mchunkptr;

#define chunk2mem(p) ((void*)((char*)(p) + 2 * SIZE_T_SIZE))
#define mem2chunk(mem) ((mchunkptr)((char*)(mem) - 2 * SIZE_T_SIZE))
#define chunk_plus_offset(p, s) ((mchunkptr)((char*)(p) + (s)))
#define next_chunk(p) ((mchunkptr)(((char*)(p)) + ((p)->head & ~FLAG_BITS)))

extern volatile unsigned __int64 mparams;  // mparams.magic (volatile in dlmalloc's malloc_params)
extern unsigned __int64 mparams_granularity;  // mparams.granularity
extern unsigned __int64 mparams_mmap_threshold;  // mparams.mmap_threshold

void* hks_mmap(mstate m, unsigned __int64 size);
void* prepend_alloc(mstate m, char* newbase, char* oldbase, unsigned __int64 nb);

void hkbInternal_hks_dlmalloc_init_mparams();                                                      // init_mparams
void* mmap_alloc(mstate m, unsigned __int64 nb);                        // mmap_alloc
void hkbInternal_hks_dlmalloc_init_top(mstate m, mchunkptr p, unsigned __int64 s);              // init_top
void hkbInternal_hks_dlmalloc_add_segment(mstate m, char* base, unsigned __int64 size, unsigned int sflags);  // add_segment

// @f4-second-body 0x141a18270
// init_bins: every small bin starts as an empty list pointing at itself.
static void hkbInternal_hks_dlmalloc_init_bins(mstate m)
{
  for (unsigned int i = 0; i < 32; ++i)
  {
    mchunkptr bin = (mchunkptr)(&m->smallbins[i << 1]);
    bin->fd = bin->bk = bin;
  }
}

// src: PC_PDB_2019 0x141a18870
void* sys_alloc(mstate m, unsigned __int64 nb)
{
  char* tbase = (char*)-1;
  unsigned __int64 tsize = 0;
  unsigned int mmap_flag = 0;

  if (mparams == 0)
    hkbInternal_hks_dlmalloc_init_mparams();

  // Large requests of an initialized mspace go straight to a mapping.
  if ((m->mflags & USE_MMAP_BIT) != 0 && nb >= mparams_mmap_threshold && m->topsize != 0)
  {
    void* mem = mmap_alloc(m, nb);
    if (mem != 0)
      return mem;
  }

  // dlmalloc tries MORECORE first; this build only maps.
  if (tbase == (char*)-1)
  {
    unsigned __int64 rsize = (nb + mparams_granularity + TOP_FOOT_SIZE + MALLOC_ALIGNMENT - 1) & ~(mparams_granularity - 1);
    if (rsize > nb)
    {
      char* mp = (char*)hks_mmap(m, rsize);
      if (mp != (char*)-1)
      {
        tbase = mp;
        tsize = rsize;
        mmap_flag = USE_MMAP_BIT;
      }
    }
  }

  if (tbase != (char*)-1)
  {
    if ((m->footprint += tsize) > m->max_footprint)
      m->max_footprint = m->footprint;

    if (m->top == 0)
    {
      // First segment of this mspace: the mstate itself sits in a chunk of it.
      if (m->least_addr == 0 || tbase < m->least_addr)
        m->least_addr = tbase;
      m->magic = mparams;
      m->seg.base = tbase;
      m->seg.size = tsize;
      m->seg.sflags = mmap_flag;
      m->release_checks = MAX_RELEASE_CHECK_RATE;
      hkbInternal_hks_dlmalloc_init_bins(m);
      mchunkptr mn = next_chunk(mem2chunk(m));
      hkbInternal_hks_dlmalloc_init_top(m, mn, (unsigned __int64)((tbase + tsize) - (char*)mn) - TOP_FOOT_SIZE);
    }
    else
    {
      // The new mapping may continue an existing segment.
      msegmentptr s = &m->seg;
      while (s != 0 && tbase != s->base + s->size)
        s = s->next;

      if (s != 0 &&
          (s->sflags & SEG_IMMUTABLE) == 0 &&
          (s->sflags & USE_MMAP_BIT) == mmap_flag &&
          (char*)m->top >= s->base &&
          (char*)m->top < s->base + s->size)
      {
        s->size += tsize;
        hkbInternal_hks_dlmalloc_init_top(m, m->top, m->topsize + tsize);
      }
      else
      {
        if (tbase < m->least_addr)
          m->least_addr = tbase;

        // Or it may end where an existing segment starts.
        s = &m->seg;
        while (s != 0 && s->base != tbase + tsize)
          s = s->next;

        if (s != 0 && (s->sflags & SEG_IMMUTABLE) == 0 && (s->sflags & USE_MMAP_BIT) == mmap_flag)
        {
          char* base = s->base;
          s->size += tsize;
          s->base = tbase;
          return prepend_alloc(m, tbase, base, nb);
        }

        hkbInternal_hks_dlmalloc_add_segment(m, tbase, tsize, mmap_flag);
      }
    }

    if (nb < m->topsize)
    {
      mchunkptr p = m->top;
      unsigned __int64 rest = m->topsize - nb;
      m->topsize = rest;
      m->top = chunk_plus_offset(p, nb);
      m->top->head = rest | PREV_INUSE;
      p->head = nb | PREV_INUSE | CINUSE;
      return chunk2mem(p);
    }
  }

  return 0;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_sys_alloc
#pragma pop_macro("CINUSE")
#pragma pop_macro("FLAG4")
#pragma pop_macro("FLAG_BITS")
#pragma pop_macro("MALLOC_ALIGNMENT")
#pragma pop_macro("MAX_RELEASE_CHECK_RATE")
#pragma pop_macro("PREV_INUSE")
#pragma pop_macro("SEG_IMMUTABLE")
#pragma pop_macro("SIZE_T_SIZE")
#pragma pop_macro("TOP_FOOT_SIZE")
#pragma pop_macro("USE_MMAP_BIT")
#pragma pop_macro("chunk2mem")
#pragma pop_macro("chunk_plus_offset")
#pragma pop_macro("mem2chunk")
#pragma pop_macro("next_chunk")

// @f4 0x141a18e00  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3089
namespace ns_hkbInternal_hks_dlmalloc_sys_trim {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.4 (malloc_segment; offsets from the game code)
            struct malloc_segment
            {
                char* base;               // 0x00
                size_t size;              // 0x08
                malloc_segment* next;     // 0x10
                unsigned int sflags;      // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_state, the fields this function uses; offsets from the game code)
            struct malloc_state
            {
                char cData00[0x10];
                size_t topsize;           // 0x10
                char cData18[0x28 - 0x18];
                char* top;                // 0x28
                size_t trim_check;        // 0x30
                char cData38[0x358 - 0x38];
                size_t footprint;         // 0x358
                char cData360[0x370 - 0x360];
                malloc_segment seg;       // 0x370
            };

            // src: dlmalloc 2.8.4 (malloc_params)
            struct malloc_params
            {
                volatile size_t magic;    // 0x00 (volatile as declared in malloc-2.8.4.c:2477)
                size_t page_size;         // 0x08
                size_t granularity;       // 0x10
                size_t mmap_threshold;    // 0x18
                size_t trim_threshold;    // 0x20
            };

            int hks_unmap(malloc_state* m, void* ptr, size_t size);
            size_t release_unused_segments(malloc_state* m);
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_state;
using hkbInternal::hks::dlmalloc::malloc_segment;

extern hkbInternal::hks::dlmalloc::malloc_params mparams;   // hkbInternal::hks::dlmalloc::mparams (file-static)

int hkbInternal_hks_dlmalloc_init_mparams();   // hkbInternal::hks::dlmalloc::init_mparams (file-static)
void hkbInternal_hks_dlmalloc_init_top(malloc_state* m, char* p, size_t psize);   // hkbInternal::hks::dlmalloc::init_top (file-static)

// hkbInternal::hks::dlmalloc::segment_holding (file-static): the segment that holds an address, or 0.
static malloc_segment* hkbInternal_hks_dlmalloc_segment_holding(malloc_state* m, char* addr)
{
    malloc_segment* sp = &m->seg;
    for (;;)
    {
        if (addr >= sp->base && addr < sp->base + sp->size)
            return sp;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// hkbInternal::hks::dlmalloc::has_segment_link (file-static): whether a segment holds the list's own link (then it cannot be released).
static int hkbInternal_hks_dlmalloc_has_segment_link(malloc_state* m, malloc_segment* ss)
{
    malloc_segment* sp = &m->seg;
    for (;;)
    {
        if ((char*)sp >= ss->base && (char*)sp < ss->base + ss->size)
            return 1;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// hkbInternal::hks::dlmalloc::sys_trim (dlmalloc's): gives unused memory at the top back to the system. It is
// file-static in the game, so it carries no decorated name and keeps its placeholder name here.
// src: PC_PDB_2019 0x141a18e00
int hkbInternal_hks_dlmalloc_sys_trim(malloc_state* m, size_t pad)
{
    size_t released = 0;
    (void)(mparams.magic != 0 || hkbInternal_hks_dlmalloc_init_mparams());
    if (pad < (size_t)-128 && m->top != 0)
    {
        pad += 0x48;
        if (m->topsize > pad)
        {
            size_t unit = mparams.granularity;
            size_t extra = ((m->topsize - pad + (unit - 1)) / unit - 1) * unit;
            malloc_segment* sp = hkbInternal_hks_dlmalloc_segment_holding(m, m->top);
            if (!(sp->sflags & 8))
            {
                if (sp->sflags & 1)
                {
                    if (sp->size >= extra && !hkbInternal_hks_dlmalloc_has_segment_link(m, sp))
                    {
                        size_t newsize = sp->size - extra;
                        if (hkbInternal::hks::dlmalloc::hks_unmap(m, sp->base + newsize, extra) == 0)
                            released = extra;
                    }
                }
                if (released != 0)
                {
                    sp->size -= released;
                    m->footprint -= released;
                    hkbInternal_hks_dlmalloc_init_top(m, m->top, m->topsize - released);
                }
            }
        }
        released += hkbInternal::hks::dlmalloc::release_unused_segments(m);
        if (released == 0 && m->topsize > m->trim_check)
            m->trim_check = (size_t)-1;
    }
    return (released != 0) ? 1 : 0;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_sys_trim

// @f4 0x141a194f0  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3272
namespace ns_hkbInternal_hks_dlmalloc_internal_realloc {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.6 (malloc_chunk)
            struct malloc_chunk
            {
                size_t prev_foot;         // 0x00
                size_t head;              // 0x08
                malloc_chunk* fd;         // 0x10
                malloc_chunk* bk;         // 0x18
            };

            // src: dlmalloc 2.8.6 (malloc_state, the fields this function uses; offsets from the game code)
            struct malloc_state
            {
                char cData00[0x10];
                size_t topsize;           // 0x10
                char cData18[0x28 - 0x18];
                malloc_chunk* top;        // 0x28
            };

            // src: dlmalloc 2.8.6 (malloc_params)
            struct malloc_params
            {
                size_t magic;             // 0x00
                size_t page_size;         // 0x08
                size_t granularity;       // 0x10
                size_t mmap_threshold;    // 0x18
                size_t trim_threshold;    // 0x20
            };

            void* hks_mspace_malloc(void* msp, size_t bytes);
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_chunk;
using hkbInternal::hks::dlmalloc::malloc_state;

extern hkbInternal::hks::dlmalloc::malloc_params mparams;   // mparams

void hkbInternal_hks_dlmalloc_hks_mspace_free(malloc_state* m, void* mem);   // the allocator's free (unnamed in the symbols)

// The chunk macros of dlmalloc.
static const size_t PINUSE_BIT = 1;
static const size_t CINUSE_BIT = 2;
static const size_t INUSE_BITS = PINUSE_BIT | CINUSE_BIT;
static const size_t CHUNK_ALIGN_MASK = 7;
static const size_t MIN_CHUNK_SIZE = 0x20;
static const size_t MAX_REQUEST = (size_t)-128;

static inline size_t chunksize(const malloc_chunk* p) { return p->head & ~(size_t)7; }
static inline bool is_mmapped(const malloc_chunk* p) { return (p->head & INUSE_BITS) == 0; }
static inline size_t overhead_for(const malloc_chunk* p) { return is_mmapped(p) ? 16 : 8; }
static inline malloc_chunk* chunk_plus_offset(malloc_chunk* p, size_t s) { return (malloc_chunk*)((char*)p + s); }
static inline malloc_chunk* mem2chunk(void* mem) { return (malloc_chunk*)((char*)mem - 16); }
static inline void* chunk2mem(malloc_chunk* p) { return (char*)p + 16; }
static inline size_t request2size(size_t req) { return req < MIN_CHUNK_SIZE - 8 - 1 ? MIN_CHUNK_SIZE : (req + 8 + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK; }
static inline void set_inuse(malloc_chunk* p, size_t s)
{
    p->head = (p->head & PINUSE_BIT) | s | CINUSE_BIT;
    chunk_plus_offset(p, s)->head |= PINUSE_BIT;
}

static inline void set_inuse_and_pinuse(malloc_chunk* p, size_t s)
{
    p->head = s | PINUSE_BIT | CINUSE_BIT;
    chunk_plus_offset(p, s)->head |= PINUSE_BIT;
}

// mmap_resize (file-static, unnamed in the symbols): keeps a mapped chunk if it is big enough but not too big (no remapping here).
static malloc_chunk* hkbInternal_hks_dlmalloc_mmap_resize(malloc_state* m, malloc_chunk* oldp, size_t nb)
{
    size_t oldsize = chunksize(oldp);
    if ((nb >> 3) < 32)
        return 0;
    if (oldsize >= nb + sizeof(size_t) && (oldsize - nb) <= (mparams.granularity << 1))
        return oldp;
    return 0;
}

// hkbInternal::hks::dlmalloc::internal_realloc (dlmalloc's internal_realloc): shrinks in place, grows into the top
// chunk, or else allocates, copies and frees. It is file-static in the game, so it carries no decorated name and
// keeps its placeholder name here.
// src: PC_PDB_2019 0x141a194f0
void* hkbInternal_hks_dlmalloc_internal_realloc(malloc_state* m, void* oldmem, size_t bytes)
{
    if (bytes >= MAX_REQUEST)
        return 0;

    malloc_chunk* oldp = mem2chunk(oldmem);
    size_t oldsize = chunksize(oldp);
    malloc_chunk* next = chunk_plus_offset(oldp, oldsize);
    malloc_chunk* newp = 0;
    void* extra = 0;

    // Try to either shrink or extend into top. Else malloc-copy-free.
    size_t nb = request2size(bytes);
    if (is_mmapped(oldp))
        newp = hkbInternal_hks_dlmalloc_mmap_resize(m, oldp, nb);
    else if (oldsize >= nb)
    {
        // already big enough
        size_t rsize = oldsize - nb;
        newp = oldp;
        if (rsize >= MIN_CHUNK_SIZE)
        {
            malloc_chunk* remainder = chunk_plus_offset(newp, nb);
            set_inuse(newp, nb);
            set_inuse_and_pinuse(remainder, rsize);
            extra = chunk2mem(remainder);
        }
    }
    else if (next == m->top && oldsize + m->topsize > nb)
    {
        // Expand into top
        size_t newsize = oldsize + m->topsize;
        size_t newtopsize = newsize - nb;
        malloc_chunk* newtop = chunk_plus_offset(oldp, nb);
        set_inuse(oldp, nb);
        newtop->head = newtopsize | PINUSE_BIT;
        m->top = newtop;
        m->topsize = newtopsize;
        newp = oldp;
    }

    if (newp != 0)
    {
        if (extra != 0)
            hkbInternal_hks_dlmalloc_hks_mspace_free(m, extra);
        return chunk2mem(newp);
    }
    else
    {
        void* newmem = hkbInternal::hks::dlmalloc::hks_mspace_malloc(m, bytes);
        if (newmem != 0)
        {
            size_t oc = oldsize - overhead_for(oldp);
            memcpy(newmem, oldmem, (oc < bytes) ? oc : bytes);
            hkbInternal_hks_dlmalloc_hks_mspace_free(m, oldmem);
        }
        return newmem;
    }
}
}   // namespace ns_hkbInternal_hks_dlmalloc_internal_realloc

// @f4 0x141a196a0  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3360
namespace ns_hkbInternal_hks_dlmalloc_init_user_mstate {
namespace hkbInternal
{
    namespace hks
    {
        namespace dlmalloc
        {
            // src: dlmalloc 2.8.4 (malloc_chunk)
            struct malloc_chunk
            {
                size_t prev_foot;         // 0x00
                size_t head;              // 0x08
                malloc_chunk* fd;         // 0x10
                malloc_chunk* bk;         // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_segment)
            struct malloc_segment
            {
                char* base;               // 0x00
                size_t size;              // 0x08
                malloc_segment* next;     // 0x10
                unsigned int sflags;      // 0x18
            };

            // src: dlmalloc 2.8.4 (malloc_state, 64-bit, no locks; offsets from the game code), with three fields
            // the game's copy adds after exts (their names are not known)
            struct malloc_state
            {
                unsigned int smallmap;          // 0x00
                unsigned int treemap;           // 0x04
                size_t dvsize;                  // 0x08
                size_t topsize;                 // 0x10
                char* least_addr;               // 0x18
                malloc_chunk* dv;               // 0x20
                malloc_chunk* top;              // 0x28
                size_t trim_check;              // 0x30
                size_t release_checks;          // 0x38
                size_t magic;                   // 0x40
                malloc_chunk* smallbins[(32 + 1) * 2];   // 0x48
                void* treebins[32];             // 0x258
                size_t footprint;               // 0x358
                size_t max_footprint;           // 0x360
                unsigned int mflags;            // 0x368
                malloc_segment seg;             // 0x370
                void* extp;                     // 0x390
                size_t exts;                    // 0x398
                size_t uiExtra3a0;              // 0x3a0
                size_t uiStateSize;             // 0x3a8
                size_t uiInitialSize;           // 0x3b0
                char cData3b8[0x3d0 - 0x3b8];
            };

            // src: dlmalloc 2.8.4 (malloc_params)
            struct malloc_params
            {
                volatile size_t magic;    // 0x00 (volatile as declared in malloc-2.8.4.c:2477)
                size_t page_size;         // 0x08
                size_t granularity;       // 0x10
                size_t mmap_threshold;    // 0x18
                size_t trim_threshold;    // 0x20
                unsigned int default_mflags;   // 0x28
            };
        }
    }
}

using hkbInternal::hks::dlmalloc::malloc_chunk;
using hkbInternal::hks::dlmalloc::malloc_state;

extern hkbInternal::hks::dlmalloc::malloc_params mparams;   // hkbInternal::hks::dlmalloc::mparams (file-static)

void hkbInternal_hks_dlmalloc_init_top(malloc_state* m, malloc_chunk* p, size_t psize);   // hkbInternal::hks::dlmalloc::init_top (file-static)

// The chunk macros of dlmalloc.
static const size_t PINUSE_BIT = 1;
static const size_t CINUSE_BIT = 2;
static const size_t CHUNK_ALIGN_MASK = 7;
static const size_t MALLOC_ALIGNMENT = 8;
static const size_t TOP_FOOT_SIZE = 0x48;
static const size_t MAX_RELEASE_CHECK_RATE = 4095;
static const unsigned int USE_NONCONTIGUOUS_BIT = 4;

static inline size_t align_offset(const void* a)
{
    return ((size_t)a & CHUNK_ALIGN_MASK) == 0 ? 0 : ((MALLOC_ALIGNMENT - ((size_t)a & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK);
}
static inline void* chunk2mem(void* p) { return (char*)p + 16; }
static inline malloc_chunk* mem2chunk(void* mem) { return (malloc_chunk*)((char*)mem - 16); }
// Q14: the game aligns on the block address itself (the same low bits as its chunk2mem).
static inline malloc_chunk* align_as_chunk(char* a) { return (malloc_chunk*)(a + align_offset(a)); }
static inline size_t pad_request(size_t req) { return (req + 8 + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK; }
static inline malloc_chunk* smallbin_at(malloc_state* m, unsigned int i) { return (malloc_chunk*)&m->smallbins[i << 1]; }

// hkbInternal::hks::dlmalloc::init_bins (file-static): links every small bin to itself.
static void hkbInternal_hks_dlmalloc_init_bins(malloc_state* m)
{
    for (unsigned int i = 0; i < 32; ++i)
    {
        malloc_chunk* bin = smallbin_at(m, i);
        bin->fd = bin->bk = bin;
    }
}

// hkbInternal::hks::dlmalloc::init_user_mstate (dlmalloc's): builds an allocator state at the start of a
// caller-supplied block. It is file-static in the game, so it carries no decorated name and keeps its placeholder
// name here.
// src: PC_PDB_2019 0x141a196a0
malloc_state* hkbInternal_hks_dlmalloc_init_user_mstate(char* tbase, size_t tsize)
{
    size_t msize = pad_request(sizeof(malloc_state));
    malloc_chunk* mn;
    malloc_chunk* msp = align_as_chunk(tbase);
    malloc_state* m = (malloc_state*)(chunk2mem(msp));
    memset(m, 0, msize);
    // Q14: both parameters are read into locals here, before the stores, as the game's code does.
    const size_t magic = mparams.magic;
    const unsigned int mflags = mparams.default_mflags;
    msp->head = (msize | PINUSE_BIT | CINUSE_BIT);
    m->seg.base = m->least_addr = tbase;
    m->seg.size = m->footprint = m->max_footprint = tsize;
    m->magic = magic;
    m->release_checks = MAX_RELEASE_CHECK_RATE;
    m->mflags = mflags | USE_NONCONTIGUOUS_BIT;
    m->extp = 0;
    m->exts = 0;
    m->uiExtra3a0 = 0;
    m->uiStateSize = msize;
    m->uiInitialSize = tsize;
    hkbInternal_hks_dlmalloc_init_bins(m);
    // next_chunk(mem2chunk(m)), written out (Q14: the order of the additions).
    mn = (malloc_chunk*)((char*)m - 16 + (mem2chunk(m)->head & ~(size_t)7));
    hkbInternal_hks_dlmalloc_init_top(m, mn, (size_t)((tbase + tsize) - (char*)mn) - TOP_FOOT_SIZE);
    return m;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_init_user_mstate

// @f4 0x141a1baa0  Havok/script/vm/virtualmachine/kstable/table.cpp:712
namespace ns_hkbInternal_hks_HashTable_getByString {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

extern const HksObject hkbInternal_hks_NilValue;   // the shared nil object

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks pointer hash (0x141a36e80)
static unsigned int hkbInternal_hks_STRING_HASH(unsigned int mask, const void* p)
{
    unsigned __int64 h = reinterpret_cast<unsigned __int64>(p);
    return static_cast<unsigned int>((((h >> 3) ^ h) >> 5 ^ h) & mask);
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getByString(HksObject key) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

inline InternString* stringOf(HksObject obj)
{
    return obj.v.str;
}

inline bool sameKey(HksObject a, HksObject b)
{
    return typeOf(a) == typeOf(b) && a.v.ptr == b.v.ptr;
}

// src: PC_PDB_2019 0x141a1baa0
HksObject HashTable::getByString(HksObject key) const
{
    Node* hashPart = m_hashPart;
    if (hashPart)
    {
        Node* node = &hashPart[hkbInternal_hks_STRING_HASH(m_mask, stringOf(key))];
        do
        {
            if (sameKey(node->m_key, key))
                return node->m_value;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_getByString

// @f4 0x141a1bb70  Havok/script/vm/virtualmachine/kstable/table.cpp:638
namespace ns_hkbInternal_hks_HashTable_getByNumber {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

extern const HksObject hkbInternal_hks_NilValue;   // the shared nil object

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks::HASH_INTEGER (0x141a36e40)
static unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int mask, int key)
{
    return mask & key;
}

// hkbInternal::hks::HASH_NUMBER (0x141a36e50)
static unsigned int hkbInternal_hks_HASH_NUMBER(unsigned int mask, float number)
{
    return hkbInternal_hks_HASH_INTEGER(mask, static_cast<int>(number));
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getByNumber(float number) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline float numberOf(HksObject obj)
{
    return obj.v.number;
}

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 0x141a1bb70
HksObject HashTable::getByNumber(float number) const
{
    if (m_arrayPart)
    {
        int k = static_cast<int>(number);
        if (static_cast<float>(k) == number)
        {
            unsigned int index = k - 1;
            if (index < m_arraySize)
                return m_arrayPart[index];
        }
    }
    Node* hashPart = m_hashPart;
    if (hashPart)
    {
        Node* node = &hashPart[hkbInternal_hks_HASH_NUMBER(m_mask, number)];
        do
        {
            if (typeOf(node->m_key) == 3 && numberOf(node->m_key) == number)
                return node->m_value;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_getByNumber

// @f4 0x141a1bfa0  Havok/script/vm/virtualmachine/kstable/table.cpp:615
namespace ns_hkbInternal_hks_HashTable_getNext {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

namespace hks
{
enum
{
    TNIL = 0,
    TNUMBER = 3
};

struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks array index of a key (0x141a36d30)
static int hkbInternal_hks_toIntIndex(const HksObject* key)
{
    if ((key->t & 0xf) == TNUMBER)
    {
        int k = static_cast<int>(key->v.number);
        if (static_cast<float>(k) == key->v.number)
            return k;
    }
    return -1;
}

class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getNext(HksObject* key);

protected:
    HksObject getNextArray(HksObject* key) const;
    HksObject getNextHash(HksObject* key) const;

public:
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

// src: PC_PDB_2019 0x141a1bfa0
HksObject HashTable::getNext(HksObject* key)
{
    if ((key->t & 0xf) == TNIL)
        return getNextArray(key);
    if (m_arraySize)
    {
        int k = hkbInternal_hks_toIntIndex(key);
        if (k > 0 && static_cast<unsigned int>(k - 1) < m_arraySize)
            return getNextArray(key);
    }
    return getNextHash(key);
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_getNext

// @f4 0x141a1c170  Havok/script/vm/virtualmachine/kstable/table.cpp:748
namespace ns_hkbInternal_hks_HashTable_getArrayValue {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

extern const HksObject hkbInternal_hks_NilValue;   // the shared nil object

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks integer hash (0x141a36e40)
static unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int mask, int key)
{
    return mask & key;
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getArrayValue(int k) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline float numberOf(HksObject obj)
{
    return obj.v.number;
}

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 0x141a1c170
HksObject HashTable::getArrayValue(int k) const
{
    unsigned int index = k - 1;
    if (index < m_arraySize)
        return m_arrayPart[index];
    Node* hashPart = m_hashPart;
    if (hashPart)
    {
        Node* node = &hashPart[hkbInternal_hks_HASH_INTEGER(m_mask, k)];
        do
        {
            if (typeOf(node->m_key) == 3 && numberOf(node->m_key) == static_cast<float>(k))
                return node->m_value;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_getArrayValue

// @f4 0x141a1c540  Havok/script/vm/virtualmachine/kstable/table.cpp:1278
namespace ns_hkbInternal_hks_HashTable_findKeyIntegerPosition {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks integer hash (0x141a36e40)
static unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int mask, int key)
{
    return mask & key;
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    Node* findKeyIntegerPosition(int kvalue) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline float numberOf(HksObject obj)
{
    return obj.v.number;
}

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 0x141a1c540
HashTable::Node* HashTable::findKeyIntegerPosition(int kvalue) const
{
    Node* hashPart = m_hashPart;
    Node* node = &hashPart[hkbInternal_hks_HASH_INTEGER(m_mask, kvalue)];
    do
    {
        if (typeOf(node->m_key) == 3 && numberOf(node->m_key) == static_cast<float>(kvalue))
            return node;
        node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
    } while (node);
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_findKeyIntegerPosition

// @f4 0x141a1c5c0  Havok/script/vm/virtualmachine/kstable/table.cpp:1295
namespace ns_hkbInternal_hks_HashTable_findKeyStringPosition {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks pointer hash (0x141a36e80)
static unsigned int hkbInternal_hks_STRING_HASH(unsigned int mask, const void* p)
{
    unsigned __int64 h = reinterpret_cast<unsigned __int64>(p);
    return static_cast<unsigned int>((((h >> 3) ^ h) >> 5 ^ h) & mask);
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    Node* findKeyStringPosition(InternString* const kvalue) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline bool isStringKey(HksObject key, InternString* const kvalue)
{
    return (key.t & 0xf) == 4 && key.v.str == kvalue;
}

// src: PC_PDB_2019 0x141a1c5c0
HashTable::Node* HashTable::findKeyStringPosition(InternString* const kvalue) const
{
    if (m_mask + 1 != 0)
    {
        Node* hashPart = m_hashPart;
        Node* node = &hashPart[hkbInternal_hks_STRING_HASH(m_mask, kvalue)];
        do
        {
            if (isStringKey(node->m_key, kvalue))
                return node;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return 0;
}

}
}
}   // namespace ns_hkbInternal_hks_HashTable_findKeyStringPosition

// @f4 0x141a1c640  Havok/script/vm/virtualmachine/kstable/table.cpp:1078
namespace ns_hkbInternal_hks_HashTable_insertNewKey {
namespace hkbInternal
{
// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    float number;
    void* ptr;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

struct lua_State;

namespace hks
{
// src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
class GenericChunkHeader
{
  public:
    uint64_t m_flags;
    uint64_t m_next;
};

// src: PC_PDB_2019 hkbInternal::hks::GarbageCollector
class GarbageCollector
{
  public:
    void saveTableValue(const HksObject* apValue);
    void clearTableValue();
    void writeBarrier(const GenericChunkHeader* apChunk, const HksObject* apObject);
    void barrier(const GenericChunkHeader* apChunk, const HksObject* apObject)
    {
        if (m_phase == 1)
            writeBarrier(apChunk, apObject);
    }

    char m_header[0x60];
    int m_phase;
};

// src: PC_PDB_2019 hkbInternal::hks::HksGlobal
struct HksGlobal
{
    char m_header[0x58];
    GarbageCollector m_collector;
};

unsigned int HASH_HKS_OBJECT(unsigned int auiMask, const HksObject* apObject);
}
}

inline int HksTypeOf(hkbInternal::HksObject aObject) { return aObject.t & 0xf; }

// Hashes an integer key.
static unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int auiMask, int aiValue)
{
    return auiMask & aiValue;
}

// Hashes a number key by its integer value.
static unsigned int hkbInternal_hks_HASH_NUMBER(unsigned int auiMask, float afValue)
{
    return hkbInternal_hks_HASH_INTEGER(auiMask, static_cast<int>(afValue));
}

// Hashes a reference key by address.
static unsigned int hkbInternal_hks_GENERIC_HASH(unsigned int auiMask, const void* apValue)
{
    return static_cast<unsigned int>(reinterpret_cast<uint64_t>(apValue) >> 3) * 0x9e3779b1 & auiMask;
}

// Hashes a string key by address.
static unsigned int hkbInternal_hks_STRING_HASH(unsigned int auiMask, const void* apValue)
{
    uint64_t p = reinterpret_cast<uint64_t>(apValue);
    return static_cast<unsigned int>((((p >> 3) ^ p) >> 5 ^ p) & auiMask);
}

// src: PC_PDB_2019 hkbInternal::hks::HASH_HKS_OBJECT
unsigned int hkbInternal::hks::HASH_HKS_OBJECT(unsigned int auiMask, const HksObject* apObject)
{
    switch (apObject->t & 0xf)
    {
    case 3:
        return hkbInternal_hks_HASH_NUMBER(auiMask, apObject->v.number);
    case 4:
        return hkbInternal_hks_STRING_HASH(auiMask, apObject->v.ptr);
    default:
        return hkbInternal_hks_GENERIC_HASH(auiMask, apObject->v.ptr);
    }
}

// Hashes a key held by value.
static unsigned int hkbInternal_hks_HASH_HKS_REGISTER(unsigned int auiMask, hkbInternal::HksObject aObject)
{
    switch (HksTypeOf(aObject))
    {
    case 3:
        return hkbInternal_hks_HASH_NUMBER(auiMask, aObject.v.number);
    case 4:
        return hkbInternal_hks_STRING_HASH(auiMask, aObject.v.ptr);
    default:
        return hkbInternal_hks_GENERIC_HASH(auiMask, aObject.v.ptr);
    }
}

namespace hkbInternal
{
namespace hks
{

struct Metatable;

// src: PC_PDB_2019 hkbInternal::hks::HashTable
class HashTable : public GenericChunkHeader
{
  public:
    // src: PC_PDB_2019 hkbInternal::hks::HashTable::Node
    class Node
    {
      public:
        HksObject m_key;
        HksObject m_value;
    };

  protected:
    Node* insertNewKey(lua_State* s, const HksObject* key, const HksObject* value, int& arrayPos);
    Node* findFreePlace();
    void doRehash(lua_State* s, const HksObject* key);

    // The collision chain and the insertion-order links are kept in three pointer arrays laid out in front of the hash
    // part, from the nearest: the chain, the previous node and the next node.
    Node* getNextNodeInChain(const Node* apNode) { return *(reinterpret_cast<Node**>(m_hashPart) - ((apNode - m_hashPart) + 1)); }
    void setNextNodeInChain(const Node* apNode, Node* apNext) { *(reinterpret_cast<Node**>(m_hashPart) - ((apNode - m_hashPart) + 1)) = apNext; }
    Node* getPrevIterNode(const Node* apNode) { return (reinterpret_cast<Node**>(m_hashPart) - ((m_mask + 1) + (apNode - m_hashPart)))[-1]; }
    void setPrevIterNode(const Node* apNode, Node* apPrev) { (reinterpret_cast<Node**>(m_hashPart) - ((m_mask + 1) + (apNode - m_hashPart)))[-1] = apPrev; }
    Node* getNextIterNode(const Node* apNode) { return (reinterpret_cast<Node**>(m_hashPart) - ((m_mask * 2 + 2) + (apNode - m_hashPart)))[-1]; }
    void setNextIterNode(const Node* apNode, Node* apNext) { (reinterpret_cast<Node**>(m_hashPart) - ((m_mask * 2 + 2) + (apNode - m_hashPart)))[-1] = apNext; }

  public:
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};
}

// src: PC_PDB_2019 hkbInternal::lua_State
struct lua_State
{
    char m_header[0x10];
    hks::HksGlobal* m_global;
};
}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// The shared nil value.
extern HksObject hkbInternal_hks_NilValue;

// src: PC_PDB_2019 hkbInternal::hks::HashTable::insertNewKey
HashTable::Node* HashTable::insertNewKey(lua_State* s, const HksObject* key, const HksObject* value, int& arrayPos)
{
    for (;;)
    {
        // Q14: the hash part is read once for the main position and again for the test below.
        Node* hashPart = m_hashPart;
        Node* mp = hashPart ? &hashPart[HASH_HKS_OBJECT(m_mask, key)] : 0;
        if (!m_hashPart || HksTypeOf(mp->m_key) != 0)
        {
            Node* n = findFreePlace();
            if (!n)
            {
                s->m_global->m_collector.saveTableValue(value);
                doRehash(s, key);
                s->m_global->m_collector.clearTableValue();
                if ((key->t & 0xf) == 3)
                {
                    int k = static_cast<int>(key->v.number);
                    if (static_cast<float>(k) == key->v.number && k > 0 && static_cast<unsigned int>(k - 1) < m_arraySize)
                    {
                        arrayPos = k - 1;
                        return 0;
                    }
                }
                continue;
            }

            Node* othern = &m_hashPart[hkbInternal_hks_HASH_HKS_REGISTER(m_mask, mp->m_key)];
            if (othern != mp)
            {
                while (getNextNodeInChain(othern) != mp)
                    othern = getNextNodeInChain(othern);
                setNextNodeInChain(othern, n);
                *n = *mp;
                setNextNodeInChain(n, getNextNodeInChain(mp));

                Node* pPrev = getPrevIterNode(mp);
                Node* pNext = getNextIterNode(mp);
                setPrevIterNode(n, pPrev);
                setNextIterNode(n, pNext);
                if (pPrev)
                    setNextIterNode(pPrev, n);
                if (pNext)
                    setPrevIterNode(pNext, n);
                if (m_lastNode == mp)
                    m_lastNode = n;
                setPrevIterNode(mp, 0);
                setNextIterNode(mp, 0);

                if (n < mp && HksTypeOf(n->m_value) != 0)
                {
                    HksObject key_object = n->m_key;
                    HksObject val_object = n->m_value;
                    s->m_global->m_collector.barrier(this, &key_object);
                    s->m_global->m_collector.barrier(this, &val_object);
                }
                setNextNodeInChain(mp, 0);
                mp->m_value = hkbInternal_hks_NilValue;
            }
            else
            {
                setNextNodeInChain(n, getNextNodeInChain(mp));
                setNextNodeInChain(mp, n);
                mp = n;
            }
        }

        // Q14: the key is copied through a local.
        HksObject newKey = *key;
        mp->m_key = newKey;
        if (m_lastNode)
        {
            setPrevIterNode(mp, m_lastNode);
            setNextIterNode(m_lastNode, mp);
        }
        m_lastNode = mp;
        return mp;
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_insertNewKey

// @f4 0x141a1caa0  Havok/script/vm/virtualmachine/kstable/table.cpp:1320
namespace ns_hkbInternal_hks_HashTable_doRehash {
// src: reasoned name (hks log2 table: ceil(log2(x + 1)) of one byte)
extern const unsigned char s_log_2[256];

namespace hkbInternal
{
// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        unsigned __int64 native;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TNIL = 0,
    TNUMBER = 3
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

struct Metatable;
struct HashTable;
struct HksGlobal;

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PC_PDB_2019 name (hkbInternal::hks::GarbageCollector); only the phase is laid out
class GarbageCollector
{
public:
    void tableRehashBarrier(HashTable* t);

    unsigned char unknown000[0x60];
    int m_gcPhase;   // +0x60 (reasoned name: 1 while tables are being marked)
};

// src: reasoned layout (the global state holds the collector at +0x58)
struct HksGlobal
{
    unsigned char unknown000[0x58];
    GarbageCollector m_collector;
};
}

// src: PC_PDB_2019 name (hkbInternal::lua_State); only the global pointer is laid out
struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;   // +0x10
};

namespace hks
{
// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : public ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

    bool isUsedForReffing(lua_State* s) const;

protected:
    void doRehash(lua_State* s, const HksObject* key);
    void resize(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    unsigned int computeNewArraySize(unsigned int* const slicedIntCount, unsigned int& arraySize);
    inline unsigned int countArrayKeys(unsigned int* const slicedIntCount);
    inline void countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount);

public:
    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: reasoned name (hks toIntIndex 0x141a36d30: the array index a number key stands for, else -1; matches the kept copy)
// @f4-second-body 0x141a36d30
static int hkbInternal_hks_toIntIndex(const HksObject* key)
{
    if ((key->t & 0xf) == TNUMBER)
    {
        int k = static_cast<int>(key->v.number);
        if (static_cast<float>(k) == key->v.number)
            return k;
    }
    return -1;
}

// src: reasoned name (ceil(log2(x)) through the byte table, as Lua's ceillog2)
inline unsigned int ceilLog2(unsigned int x)
{
    x--;
    int l = 0;
    while (x >= 256)
    {
        l += 8;
        x >>= 8;
    }
    return l + s_log_2[x];
}

// src: PC_PDB_2019 name hkbInternal::hks::updateIntegerCounts (0x141a36da0); a function of this unit, defined with its
// body (matches the kept copy) so the caller sees its register use; named by address because the checker refuses a
// second non-inline definition under the map name
// Q14: file static: only then does VS2012 use its register footprint at the call in countHashKeys as the game's code
// does (an external definition under the map name leaves 41 rows)
// @f4-second-body 0x141a36da0
static bool hkbInternal_hks_updateIntegerCounts(const HksObject* key, int* slicedIntCount)
{
    int k = hkbInternal_hks_toIntIndex(key);
    if (k > 0 && k <= 0x1000000)
    {
        slicedIntCount[ceilLog2(k)]++;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 name (HashTable::countArrayKeys, kept copy 0x141a4d590): Lua's numusearray
inline unsigned int HashTable::countArrayKeys(unsigned int* const slicedIntCount)
{
    unsigned int arrayKeyCount = 0;
    unsigned int i = 1;
    unsigned int lg = 0;
    for (unsigned int ttlg = 1; lg < 24; ++lg, ttlg *= 2)
    {
        unsigned int lc = 0;
        unsigned int lim = ttlg;
        if (lim > m_arraySize)
        {
            lim = m_arraySize;
            if (i > lim)
                break;
        }
        for (; i <= lim; ++i)
        {
            if (getBasicType(m_arrayPart[i - 1]) != TNIL)
                ++lc;
        }
        slicedIntCount[lg] += lc;
        arrayKeyCount += lc;
    }
    return arrayKeyCount;
}

// src: PC_PDB_2019 name (HashTable::countHashKeys, kept copy 0x141a4d630; body as its verified source)
inline void HashTable::countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount)
{
    unsigned int keyCount = 0;
    unsigned int intKeyCount = 0;
    unsigned int i = m_mask + 1;
    // Q14: the node is indexed at each use (as in the verified kept copy)
    while (i--)
    {
        if (getBasicType(m_hashPart[i].m_value) != TNIL)
        {
            if (getBasicType(m_hashPart[i].m_key) == TNUMBER)
            {
                HksObject object = m_hashPart[i].m_key;
                // the PDB declares the counts unsigned here and int in updateIntegerCounts
                if (hkbInternal_hks_updateIntegerCounts(&object, reinterpret_cast<int*>(slicedIntCount)))
                    ++intKeyCount;
            }
            ++keyCount;
        }
    }
    pintKeyCount = intKeyCount;
    pkeyCount = keyCount;
}

// @f4-second-body 0x141a1cfc0
unsigned int HashTable::computeNewArraySize(unsigned int* const slicedIntCount, unsigned int& arraySize)
{
    unsigned int a = 0;
    unsigned int na = 0;
    unsigned int n = 0;
    unsigned int i;
    unsigned int twotoi;
    for (i = 0, twotoi = 1; twotoi / 2 < arraySize; i++, twotoi *= 2)
    {
        if (slicedIntCount[i] > 0)
        {
            a += slicedIntCount[i];
            if (a > twotoi / 2)
            {
                n = twotoi;
                na = a;
            }
        }
        if (a == arraySize)
            break;
    }
    arraySize = n;
    return na;
}

// src: PC_PDB_2019 0x141a1caa0
void HashTable::doRehash(lua_State* s, const HksObject* key)
{
    if (!isUsedForReffing(s))
    {
        unsigned int slicedIntCount[25];
        memset(slicedIntCount, 0, sizeof(slicedIntCount));
        unsigned int arraySize = countArrayKeys(slicedIntCount);
        unsigned int totalKeys = arraySize;
        unsigned int intKeyCount;
        unsigned int keyCount;
        countHashKeys(slicedIntCount, intKeyCount, keyCount);
        arraySize += intKeyCount;
        totalKeys += keyCount;
        if (hkbInternal_hks_updateIntegerCounts(key, reinterpret_cast<int*>(slicedIntCount)))
            ++arraySize;
        ++totalKeys;
        const unsigned int newArraySize = computeNewArraySize(slicedIntCount, arraySize);
        resize(s, arraySize, totalKeys - newArraySize);
    }
    else
    {
        resize(s, m_arraySize, m_mask + 2);
    }
    GarbageCollector& gc = s->m_global->m_collector;
    if (gc.m_gcPhase == 1)
        gc.tableRehashBarrier(this);
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_doRehash

// @f4 0x141a21760  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:969
namespace ns_hkbInternal_hks_Parser_parsePrimaryExpression {
namespace hkbInternal {
struct lua_State;

namespace hks {
class CompilerStateInterface;
class InternString;

class CompilerTokens {};
class BinOperatorEnum {};
class UnOperatorEnum {};

// src: PC_PDB_2019 0x141a2bfe0
class CompilerToken
{
public:
    int m_id;
    InternString* m_string;
};

// The lexer's members before the current token are not in the facts; they are named by their offsets.
class CompilerLexer
{
public:
    void readToken();
    const CompilerToken& getCurrentToken() const;

    void* m_pUnknown00;   // 0x00
    void* m_pUnknown08;   // 0x08
    void* m_pUnknown10;   // 0x10
    void* m_pUnknown18;   // 0x18
    void* m_pUnknown20;   // 0x20
    void* m_pUnknown28;   // 0x28
    void* m_pUnknown30;   // 0x30
    void* m_pUnknown38;   // 0x38
    void* m_pUnknown40;   // 0x40
    void* m_pUnknown48;   // 0x48
    void* m_pUnknown50;   // 0x50
    void* m_pUnknown58;   // 0x58
    CompilerToken m_currentToken;   // 0x60
};

// src: reasoned name (unnamed member of the same unit, hkbScriptInternal.cpp, kept out of line under /Ob1: the
// lexer's current token; its kept copy 0x141a1ecf0 is lea rax,[rcx+0x60] / ret).
// Q14: defined here (not only declared) because the game's unit saw this body: the compiler then knows the call
// writes no memory and keeps m_lexer in a register across it at the switch, as the game does.
// @f4-second-body 0x141a1ecf0
const CompilerToken& CompilerLexer::getCurrentToken() const
{
    return m_currentToken;
}

// src: PC_PDB_2019 (vftable ??_7CompilerParseAcceptor; slot names and signatures from its override in Preprocessor,
// ??_7Preprocessor 0x142df7738)
class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();   // slot 0
    virtual void onParseStart() = 0;   // slot 1 (+0x8)
    virtual void onParseEnd() = 0;   // slot 2 (+0x10)
    virtual void onEnterBlock(int) = 0;   // slot 3 (+0x18)
    virtual void onLeaveBlock() = 0;   // slot 4 (+0x20)
    virtual void onIfBranch() = 0;   // slot 5 (+0x28)
    virtual void onIfThenStart() = 0;   // slot 6 (+0x30)
    virtual void onIfThenEnd() = 0;   // slot 7 (+0x38)
    virtual void onIfStart() = 0;   // slot 8 (+0x40)
    virtual void onElseifStart() = 0;   // slot 9 (+0x48)
    virtual void onElseStart() = 0;   // slot 10 (+0x50)
    virtual void onElseEnd() = 0;   // slot 11 (+0x58)
    virtual void onIfEnd() = 0;   // slot 12 (+0x60)
    virtual void onWhileStart() = 0;   // slot 13 (+0x68)
    virtual void onWhileEnd() = 0;   // slot 14 (+0x70)
    virtual void onWhileConditionStart() = 0;   // slot 15 (+0x78)
    virtual void onWhileConditionEnd() = 0;   // slot 16 (+0x80)
    virtual void onWhileBodyStart() = 0;   // slot 17 (+0x88)
    virtual void onWhileBodyEnd() = 0;   // slot 18 (+0x90)
    virtual void onForStart() = 0;   // slot 19 (+0x98)
    virtual void onForEnd() = 0;   // slot 20 (+0xa0)
    virtual void onForBody() = 0;   // slot 21 (+0xa8)
    virtual void onForBodyStart() = 0;   // slot 22 (+0xb0)
    virtual void onForBodyEnd() = 0;   // slot 23 (+0xb8)
    virtual void onForNumericStart(unsigned int) = 0;   // slot 24 (+0xc0)
    virtual void onForNumericEnd() = 0;   // slot 25 (+0xc8)
    virtual void onForNumericIterator(InternString*) = 0;   // slot 26 (+0xd0)
    virtual void onForNumericInitValueStart() = 0;   // slot 27 (+0xd8)
    virtual void onForNumericInitValueEnd() = 0;   // slot 28 (+0xe0)
    virtual void onForNumericLimitValueStart() = 0;   // slot 29 (+0xe8)
    virtual void onForNumericLimitValueEnd() = 0;   // slot 30 (+0xf0)
    virtual void onForNumericStepValueStart() = 0;   // slot 31 (+0xf8)
    virtual void onForNumericStepValueEnd() = 0;   // slot 32 (+0x100)
    virtual void onForNumericDefaultStep() = 0;   // slot 33 (+0x108)
    virtual void onForListStart() = 0;   // slot 34 (+0x110)
    virtual void onForListEnd() = 0;   // slot 35 (+0x118)
    virtual void onForListIteratorsStart() = 0;   // slot 36 (+0x120)
    virtual void onForListIteratorsEnd() = 0;   // slot 37 (+0x128)
    virtual void onForListIterator(InternString*) = 0;   // slot 38 (+0x130)
    virtual void onForListIterSourceStart() = 0;   // slot 39 (+0x138)
    virtual void onForListIterSourceEnd(unsigned int) = 0;   // slot 40 (+0x140)
    virtual void onRepeatStart() = 0;   // slot 41 (+0x148)
    virtual void onRepeatEnd() = 0;   // slot 42 (+0x150)
    virtual void onRepeatBodyStart() = 0;   // slot 43 (+0x158)
    virtual void onRepeatBodyEnd() = 0;   // slot 44 (+0x160)
    virtual void onRepeatConditionalStart() = 0;   // slot 45 (+0x168)
    virtual void onRepeatConditionalEnd() = 0;   // slot 46 (+0x170)
    virtual void onFunctionStart() = 0;   // slot 47 (+0x178)
    virtual void onFunctionEnd(unsigned int) = 0;   // slot 48 (+0x180)
    virtual void onFunctionFirstName(InternString*) = 0;   // slot 49 (+0x188)
    virtual void onFunctionNameField(InternString*) = 0;   // slot 50 (+0x190)
    virtual void onFunctionNeedsSelf(InternString*) = 0;   // slot 51 (+0x198)
    virtual void onFunctionArglistStart() = 0;   // slot 52 (+0x1a0)
    virtual void onFunctionArglistEnd() = 0;   // slot 53 (+0x1a8)
    virtual void onFunctionParam(InternString*) = 0;   // slot 54 (+0x1b0)
    virtual void onFunctionParamVararg() = 0;   // slot 55 (+0x1b8)
    virtual void onFunctionArglistEmpty() = 0;   // slot 56 (+0x1c0)
    virtual void onFunctionBodyStart() = 0;   // slot 57 (+0x1c8)
    virtual void onFunctionBodyEnd() = 0;   // slot 58 (+0x1d0)
    virtual void onFunctionCall() = 0;   // slot 59 (+0x1d8)
    virtual void onLocalFunctionStart() = 0;   // slot 60 (+0x1e0)
    virtual void onLocalFunctionName(InternString*) = 0;   // slot 61 (+0x1e8)
    virtual void onLocalFunctionEnd() = 0;   // slot 62 (+0x1f0)
    virtual void onLocalDefStart() = 0;   // slot 63 (+0x1f8)
    virtual void onLocalDefEnd() = 0;   // slot 64 (+0x200)
    virtual void onLocalDefined(InternString*) = 0;   // slot 65 (+0x208)
    virtual void onLocalDefAssignmentStart() = 0;   // slot 66 (+0x210)
    virtual void onLocalDefAssignmentEnd(unsigned int) = 0;   // slot 67 (+0x218)
    virtual void onLocalDefNoAssignment() = 0;   // slot 68 (+0x220)
    virtual void onReturnEmpty() = 0;   // slot 69 (+0x228)
    virtual void onReturnListStart() = 0;   // slot 70 (+0x230)
    virtual void onReturnListEnd(unsigned int) = 0;   // slot 71 (+0x238)
    virtual void onBreak() = 0;   // slot 72 (+0x240)
    virtual void onPrefixSubExpressionStart() = 0;   // slot 73 (+0x248)
    virtual void onPrefixSubExpressionEnd() = 0;   // slot 74 (+0x250)
    virtual void onPrefixIdent(InternString*) = 0;   // slot 75 (+0x258)
    virtual void onFieldSeparator() = 0;   // slot 76 (+0x260)
    virtual void onField(InternString*) = 0;   // slot 77 (+0x268)
    virtual void onIndexStart() = 0;   // slot 78 (+0x270)
    virtual void onIndexEnd() = 0;   // slot 79 (+0x278)
    virtual void onFunctionArgumentsStart() = 0;   // slot 80 (+0x280)
    virtual void onFunctionArgumentsEnd(unsigned int) = 0;   // slot 81 (+0x288)
    virtual void onFunctionArgumentsEmpty() = 0;   // slot 82 (+0x290)
    virtual void onFunctionArgumentsTable() = 0;   // slot 83 (+0x298)
    virtual void onFunctionArgumentsLiteral(InternString*) = 0;   // slot 84 (+0x2a0)
    virtual void onFunctionArgumentsListStart() = 0;   // slot 85 (+0x2a8)
    virtual void onFunctionArgumentsListEnd() = 0;   // slot 86 (+0x2b0)
    virtual void onFunctionBodystatStart(int, unsigned int) = 0;   // slot 87 (+0x2b8)
    virtual void onFunctionBodystatEnd() = 0;   // slot 88 (+0x2c0)
    virtual void onFunctionNameParsed() = 0;   // slot 89 (+0x2c8)
    virtual void onConstructorStart() = 0;   // slot 90 (+0x2d0)
    virtual void onConstructorEnd() = 0;   // slot 91 (+0x2d8)
    virtual void onConstructorNextField() = 0;   // slot 92 (+0x2e0)
    virtual void onConstructorListFieldStart() = 0;   // slot 93 (+0x2e8)
    virtual void onConstructorListFieldEnd() = 0;   // slot 94 (+0x2f0)
    virtual void onRecordFieldStart() = 0;   // slot 95 (+0x2f8)
    virtual void onRecordFieldEnd() = 0;   // slot 96 (+0x300)
    virtual void onRecordFieldIdent(InternString*) = 0;   // slot 97 (+0x308)
    virtual void onRecordFieldAssignment() = 0;   // slot 98 (+0x310)
    virtual void onExpressionStart() = 0;   // slot 99 (+0x318)
    virtual void onExpressionEnd() = 0;   // slot 100 (+0x320)
    virtual void onExpressionNumber(float) = 0;   // slot 101 (+0x328)
    virtual void onExpressionString(InternString*) = 0;   // slot 102 (+0x330)
    virtual void onExpressionIntLiteral(unsigned __int64, int) = 0;   // slot 103 (+0x338)
    virtual void onExpressionNil() = 0;   // slot 104 (+0x340)
    virtual void onExpressionTrue() = 0;   // slot 105 (+0x348)
    virtual void onExpressionFalse() = 0;   // slot 106 (+0x350)
    virtual void onExpressionDots() = 0;   // slot 107 (+0x358)
    virtual void onExpressionListNext() = 0;   // slot 108 (+0x360)
    virtual void onSingleExpressionStart() = 0;   // slot 109 (+0x368)
    virtual void onSingleExpressionEnd() = 0;   // slot 110 (+0x370)
    virtual void onSubexpressionStart() = 0;   // slot 111 (+0x378)
    virtual void onUnaryOperatorStart(unsigned int) = 0;   // slot 112 (+0x380)
    virtual void onUnaryOperatorEnd(unsigned int) = 0;   // slot 113 (+0x388)
    virtual void onInfixOperatorStart(unsigned int) = 0;   // slot 114 (+0x390)
    virtual void onInfixOperatorEnd(unsigned int) = 0;   // slot 115 (+0x398)
    virtual void onSubexpressionEnd() = 0;   // slot 116 (+0x3a0)
    virtual void onExpressionIndexStart() = 0;   // slot 117 (+0x3a8)
    virtual void onExpressionIndexEnd() = 0;   // slot 118 (+0x3b0)
    virtual void onPrimaryExpressionStart() = 0;   // slot 119 (+0x3b8)
    virtual void onPrimaryExpressionEnd() = 0;   // slot 120 (+0x3c0)
    virtual void onSelfCall(InternString*) = 0;   // slot 121 (+0x3c8)
    virtual void onAssignmentStart(unsigned int) = 0;   // slot 122 (+0x3d0)
    virtual void onAssignmentEnd(unsigned int) = 0;   // slot 123 (+0x3d8)
    virtual void onAssignmentNextStart() = 0;   // slot 124 (+0x3e0)
};

// src: PC_PDB_2019 (layout, 0x38 bytes)
class Parser : CompilerTokens, BinOperatorEnum, UnOperatorEnum
{
protected:
    void parsePrimaryExpression(int& isExpressionCall);
    void parsePrefixExpression();
    void parseField();
    void parseIndex();
    void parseFunctionArguments();
    void checkCurrentToken(int expected);

    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
}
}


namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a21760
void Parser::parsePrimaryExpression(int& isExpressionCall)
{
    m_acceptor->onPrimaryExpressionStart();
    parsePrefixExpression();

    for (;;)
    {
        switch (m_lexer->getCurrentToken().m_id)
        {
        case ':':
        {
            m_lexer->readToken();
            checkCurrentToken(0x400022);
            InternString* name = m_lexer->getCurrentToken().m_string;
            m_lexer->readToken();
            m_acceptor->onSelfCall(name);
            parseFunctionArguments();
            isExpressionCall = 1;
            break;
        }
        case '.':
            parseField();
            isExpressionCall = 0;
            break;
        case '[':
            m_acceptor->onExpressionIndexStart();
            parseIndex();
            m_acceptor->onExpressionIndexEnd();
            isExpressionCall = 0;
            break;
        case '(':
        case '{':
        case 0x400023:
            m_acceptor->onFunctionCall();
            parseFunctionArguments();
            isExpressionCall = 1;
            break;
        default:
            return m_acceptor->onPrimaryExpressionEnd();
        }
    }
}

}
}
}   // namespace ns_hkbInternal_hks_Parser_parsePrimaryExpression

// @f4 0x141a262f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3481
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_resolveVariable {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0
    };

    namespace hks
    {
        class InternString;
        class StructProto;

        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            class iterator
            {
            public:
                T* get() const { return m_ptr; }

                T* prev()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data)
                        {
                            m_node = m_node->m_prev;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data + (N - 1);
                                --m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                            }
                        }
                        else
                        {
                            --m_ptr;
                            --m_index;
                        }
                    }
                    return m_ptr;
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            T& operator[](unsigned int index) const
            {
                const unsigned int block = index / N;
                const unsigned int offset = index % N;
                if (m_size / N == block)
                    return m_current->m_data[offset];
                Node* node = m_head;
                for (unsigned int i = 0; i < block; ++i)
                    node = node->m_next;
                return node->m_data[offset];
            }

            iterator getEndIterator();

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };


        template <typename T, int N, int M>
        typename HksDynamicVector<T, N, M>::iterator HksDynamicVector<T, N, M>::getEndIterator()
        {
            iterator it;
            it.m_vector = this;
            if (m_top)
            {
                it.m_node = m_current;
                it.m_ptr = m_end;
                it.m_index = m_size;
                it.prev();
            }
            else
            {
                it.m_node = 0;
                it.m_ptr = 0;
                it.m_index = 0;
            }
            return it;
        }

        template <typename T, int N, int M>
        class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
        {
        };

        template <typename T, int N>
        class HksStaticVector
        {
        public:
            HksStaticVector() : m_data(m_storage), m_top(m_storage - 1) {}

            T m_storage[N];
            T* m_data;
            T* m_top;
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            enum ExpressionKind
            {
                EXP_VOID = 0,
                EXP_LOCAL = 6
            };

            class ExpDescription
            {
            public:
                ExpDescription(ExpressionKind kind, int info, HksObjectType type, const StructProto* proto)
                    : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(type), m_inferredProto(proto)
                {
                    m_data.m_s.m_info = info;
                }

                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                    } m_s;
                    void* m_ptr;
                    char m_raw[0x30];
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                HksObjectType m_inferredType;
                const StructProto* m_inferredProto;
            };

            class BlockState
            {
            public:
                int m_breakList;
                int m_hasUpvalue;
                int m_isBreakable;
                unsigned short m_numActiveLocals;
            };

            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    HksObjectType m_type;
                    const StructProto* m_proto;
                    void* m_extra;
                };

                int findLocalVar(InternString* name);
                ExpressionKind resolveVariable(InternString* name, ExpDescription& exp, int isLocal);

                char m_header[0x260];
                HksDynamicDestructVector<BlockState, 16, 2> m_localBlocks;
                char m_pad3a8[0xf70 - 0x3a8];
                HksDynamicVector<TypeInfo, 16, 2> m_localVarsTyping;
            };
        };

        // src: PC_PDB_2019 0x141a262f0
        CodeGenerator::ExpressionKind CodeGenerator::FunctionGenerationState::resolveVariable(InternString* name, ExpDescription& exp, int isLocal)
        {
            int i = findLocalVar(name);
            if (i >= 0)
            {
                const TypeInfo& type = m_localVarsTyping[i];
                new (&exp) ExpDescription(EXP_LOCAL, i, type.m_type, type.m_proto);
                if (!isLocal)
                {
                    HksDynamicVector<BlockState, 16, 2>::iterator it = m_localBlocks.getEndIterator();
                    BlockState* bl = it.get();
                    while (bl && bl->m_numActiveLocals > i)
                        bl = it.prev();
                    if (bl)
                        bl->m_hasUpvalue = 1;
                }
                return EXP_LOCAL;
            }
            return EXP_VOID;
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_resolveVariable

// @f4 0x141a361a0  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:108
namespace ns_hkbInternal_hks_HeapVisualizer_pre_HashTable {
namespace hkbInternal
{
struct HksFile;
struct lua_State;

namespace hks
{
class InternString;
class HashTable;
struct Metatable;
}

struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        hks::InternString* str;
        float number;
    } v;
};

namespace hks
{
enum
{
    TNIL = 0,
    TSTRING = 4
};

enum Metamethod
{
    TM_MODE = 0
};

struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

class InternString : public GenericChunkHeader
{
public:
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

class HashTable : public ChunkHeader
{
public:
    HksObject getNext(HksObject* key);

    Metatable* m_meta;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod event);

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

inline InternString* stringOf(HksObject obj)
{
    return obj.v.str;
}

// hkbInternal::hks::heavy (0x141a36740): does the value refer to a collectable object. A file-static of the same unit
// in the original (it has no entry in the shared symbol map), so it is defined here; the caller relies on its register
// use (r8 stays live across the call), as the game's code does.
static bool hkbInternal_hks_heavy(const HksObject* o)
{
    unsigned int type = o->t & 0xf;
    return (type >= 4 && type <= 10) || type == 12;
}

class Visitor
{
public:
    virtual ~Visitor();

protected:
    virtual void pre(HashTable* obj);

    unsigned char m_unk08[0x18 - 8];
};

class HeapVisualizer : public Visitor
{
protected:
    virtual void pre(HashTable* obj);

private:
    void write(const char* format, ...);
    void print_object_start(void* obj, const char* type);
    void print_link(void* obj, const char* name);
    void print_field_link(int index, void* obj, bool weak);

    HksFile* m_file;
    lua_State* m_root;
};

// src: PC_PDB_2019 0x141a361a0
void HeapVisualizer::pre(HashTable* obj)
{
    print_object_start(obj, "HashTable");
    if (obj->m_meta)
        print_link(obj->m_meta, "(metatable)");

    // Q14: the locals live in an inner block, so the closing write() is a tail call as in the game
    {
        unsigned int mode = 0;
        HksObject key;
        HksObject value;
        key.t = TNIL;
        int index = 1;
        if (obj->m_meta)
        {
            HksObject modeObj = HKS_METATABLE_GET(m_root, obj->m_meta, TM_MODE);
            if (typeOf(modeObj) == TSTRING)
            {
                InternString* modeString = stringOf(modeObj);
                unsigned __int64 length = modeString->m_lengthbits & 0x3fffffffffffffffull;
                for (const char* p = modeString->m_data; length > 0; ++p, --length)
                {
                    if (*p == 'k')
                        mode |= 2;
                    else if (*p == 'v')
                        mode |= 1;
                }
            }
        }
        bool weakKeys = (mode >> 1) & 1;
        bool weakValues = mode & 1;
        while (((value = obj->getNext(&key)).t & 0xf) != TNIL)
        {
            if (hkbInternal_hks_heavy(&key) || hkbInternal_hks_heavy(&value))
            {
                if (hkbInternal_hks_heavy(&key))
                    print_field_link(index, key.v.ptr, weakKeys);
                if (hkbInternal_hks_heavy(&value))
                    print_field_link(index, value.v.ptr, weakValues);
                ++index;
            }
        }
    }
    write("\t</object>\n");
}
}
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_HashTable

// @f4 0x141a36490  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:188
namespace ns_hkbInternal_hks_HeapVisualizer_pre_HksClosure {
extern const char str_upvalues_count_d[];   // the closure's upvalue-count line format
extern const char str_object_2[];   // the object end line

namespace hkbInternal
{
struct HksFile;

struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
    } v;
};

struct lua_State
{
    unsigned char m_header[0x70];
    HksObject globals;
};

namespace hks
{
class HashTable;

struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

struct Method : ChunkHeader
{
    unsigned short m_numUpvals;
};

struct UpValue : ChunkHeader
{
    unsigned char m_unk10[0x20 - 0x10];
    HksObject* m_v;
};

struct HksClosure : ChunkHeader
{
    struct MethodCache
    {
        unsigned char m_data[0x17];
    };

    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    MethodCache m_cache;
    UpValue* m_upvalues[1];
};

// hkbInternal::hks::heavy (0x141a36740): does the value refer to a collectable object
static bool hkbInternal_hks_heavy(const HksObject* o)
{
    unsigned int type = o->t & 0xf;
    return (type >= 4 && type <= 10) || type == 12;
}

class Visitor
{
public:
    virtual ~Visitor();

protected:
    virtual void pre(HksClosure* obj);

    unsigned char m_unk08[0x18 - 8];
};

class HeapVisualizer : public Visitor
{
protected:
    virtual void pre(HksClosure* obj);

private:
    void write(const char* format, ...);
    void print_object_start(void* obj, const char* type);
    void print_link(void* obj, const char* name);

    HksFile* m_file;
    lua_State* m_root;
};

// src: PC_PDB_2019 0x141a36490
void HeapVisualizer::pre(HksClosure* obj)
{
    print_object_start(obj, "HksClosure");
    write(str_upvalues_count_d, obj->m_method->m_numUpvals);
    print_link(obj->m_method, "method");
    for (int i = 0; i < obj->m_method->m_numUpvals; ++i)
    {
        HksObject* v = obj->m_upvalues[i]->m_v;
        if (hkbInternal_hks_heavy(v))
            print_link(v->v.ptr, "upvalue");
    }
    if (obj->m_env != m_root->globals.v.ptr)
        print_link(obj->m_env, "environment");
    write(str_object_2);
}
}
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_HksClosure

// @f4 0x141a36da0  Havok/script/vm/virtualmachine/kstable/table.cpp:224
namespace ns_hkbInternal_hks_updateIntegerCounts {
extern const unsigned char s_log_2[256];   // hks log2 table: ceil(log2(x + 1)) of one byte

namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

namespace hks
{
enum
{
    TNUMBER = 3
};

// hkbInternal::hks toIntIndex (0x141a36d30): the array index a number key stands for, else -1
static int hkbInternal_hks_toIntIndex(const HksObject* key)
{
    if ((key->t & 0xf) == TNUMBER)
    {
        int k = static_cast<int>(key->v.number);
        if (static_cast<float>(k) == key->v.number)
            return k;
    }
    return -1;
}

inline unsigned int ceilLog2(unsigned int x)
{
    x--;
    int l = 0;
    while (x >= 256)
    {
        l += 8;
        x >>= 8;
    }
    return l + s_log_2[x];
}

// src: PC_PDB_2019 0x141a36da0
bool updateIntegerCounts(const HksObject* key, int* slicedIntCount)
{
    int k = hkbInternal_hks_toIntIndex(key);
    if (0 < k && k <= 0x1000000)
    {
        slicedIntCount[ceilLog2(k)]++;
        return true;
    }
    return false;
}
}
}
}   // namespace ns_hkbInternal_hks_updateIntegerCounts

// @f4 0x141a3a260  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:733
namespace ns_hkbInternal_hks_debug_inspect {

extern const char str_d_2[];
extern const char str_raw[];
extern const char str_empty[];
extern const char str_empty_11[];
extern const char str_R_2[];
extern const char str_d[];
extern const char str_empty_7[];
extern const char str_empty_12[];

namespace hkbInternal
{
	struct lua_State;

	struct hksInstruction
	{
		unsigned int code;
	};

	namespace hks
	{
		struct HashTable;
		struct HksClosure;
		struct Method;
		struct HkStack;
	}

	union HksValue
	{
		hks::HksClosure* closure;
		hks::HashTable* table;
		void* ptr;
		float number;
		unsigned int native;
		int boolean;
	};

	struct HksObject
	{
		unsigned int t;
		HksValue v;
	};

	namespace hks
	{
		struct ApiStack
		{
			HksObject* top;
			HksObject* base;
			HksObject* alloc_top;
			HksObject* bottom;
		};

		class CallStack
		{
		public:
			struct ActivationRecord;

			ActivationRecord* m_records;
			ActivationRecord* m_lastrecord;
			ActivationRecord* m_current;
			const hksInstruction* m_current_lua_pc;
			const hksInstruction* m_hook_return_addr;
			int m_hook_level;

			void growApiStack(lua_State* s, int extra);
		};

		struct ChunkHeader
		{
			uint64_t m_header0;
			uint64_t m_header8;
		};

		struct Method : public ChunkHeader
		{
			template <class T> struct Array
			{
				unsigned int size;
				T* data;
			};

			struct DebugInfo
			{
				unsigned int line_defined;
				unsigned int last_line_defined;
				Array<unsigned int> lineInfo;
			};

			unsigned short num_upvals;
			unsigned short m_numRegisters;
			unsigned char num_params;
			unsigned char m_flags;
			Array<const hksInstruction> instructions;
			Array<HksObject> constants;
			Array<Method*> children;
			DebugInfo* m_debug;
		};

		struct HksClosure : public ChunkHeader
		{
			Method* m_method;
		};

		struct HksOpcodeDesc
		{
			int unk00;
			int opMode;
			int flag;
			int modeB;
			int modeC;
			int unk14;
			const char* name;
			uint64_t unk20;
			uint64_t unk28;
		};
	}

	struct lua_State : public hks::ChunkHeader
	{
		uint64_t unk10;
		hks::CallStack m_callStack;
		hks::ApiStack m_apistack;
		uint64_t unk68;
		uint64_t unk70;
		hks::HashTable* m_global;
	};

	void hksi_luaL_checktype(lua_State* s, int narg, int t);
	int hksi_luaL_error(lua_State* s, const char* fmt, ...);
	const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* def, unsigned __int64* len);
	void hksi_lua_createtable(lua_State* s, int narr, int nrec);
	void hks_obj_rawseti(lua_State* s, const HksObject* tbl, int key, const HksObject* value);
	void hksi_lua_call(lua_State* s, int nargs, int nresults);
	void hksi_hksL_checktable(lua_State* s, int narg);
	void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
	const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);
	void hksi_lua_concat(lua_State* s, int n);
	void hksi_lua_setfield(lua_State* s, int idx, const char* k);
	void hksi_hks_pushnamedcclosure(lua_State* s, int (*func)(lua_State*), int n, const char* functionName, int treatClosureAsFuncForProf);

	// hkbInternal::hks_obj_topointer
	const void* hks_obj_topointer(const HksObject* obj);

	namespace hks
	{
		HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* globals);
		void inspectPrintRK(lua_State* s, HkStack* m, unsigned int v, unsigned __int64* sc);
		int debug_inspect(lua_State* s);
	}
}

extern const char str_nil[];
extern const char str_empty_41[];

namespace hkbInternal
{
	namespace hks
	{
		struct InternString
		{
			uint64_t m_header0;
			uint64_t m_lengthbits;
			uint32_t m_hash;
			char m_data[4];
		};
	}

	const char* hks_obj_tolstring(lua_State* s, HksObject* o, unsigned __int64* len);
}

// Q14: stand-in body of the same-unit callee that prints one constant
void hkbInternal_hks_inspectPrintConstant(hkbInternal::lua_State* s, hkbInternal::HksObject k, unsigned __int64* sc)
{
	using namespace hkbInternal;
	unsigned int type = k.t & 0xf;
	if (type == 0)
	{
		hksi_lua_pushlstring(s, str_nil, 3);
		++*sc;
	}
	else if (type == 3)
	{
		HksObject* top = s->m_apistack.top;
		top->v.native = k.v.native;
		top->t = 3;
		s->m_apistack.top = top + 1;
		if (top >= s->m_apistack.base)
			hks_obj_tolstring(s, top, 0);
		++*sc;
	}
	else if (type == 4)
	{
		hks::InternString* str = (hks::InternString*)k.v.ptr;
		if ((str->m_lengthbits & 0x3fffffffffffffffull) <= 8)
		{
			hksi_lua_pushfstring(s, "'%s'", str->m_data);
			++*sc;
		}
		else
		{
			hksi_lua_pushlstring(s, str_empty_41, 1);
			++*sc;
			hksi_lua_pushlstring(s, ((hks::InternString*)k.v.ptr)->m_data, 8);
			++*sc;
			hksi_lua_pushlstring(s, "...'", 4);
			++*sc;
		}
	}
	else if (type == 1)
	{
		if (k.v.boolean)
			hksi_lua_pushlstring(s, "true", 4);
		else
			hksi_lua_pushlstring(s, "false", 5);
		++*sc;
	}
	else if (type == 2)
	{
		hksi_lua_pushfstring(s, "LightUserData: %x", k.v.ptr);
	}
}

// Q14: stand-in body of the same-unit callee hkbInternal::hks::inspectPrintKBx
void hkbInternal_hks_inspectPrintKBx(hkbInternal::lua_State* s, hkbInternal::hks::Method* m, unsigned int v, unsigned __int64* sc)
{
	hkbInternal::hksi_lua_pushfstring(s, ", K(%d)#", v);
	++*sc;
	hkbInternal_hks_inspectPrintConstant(s, m->constants.data[v], sc);
}

namespace hkbInternal { namespace hks {
	struct HkStack : public ChunkHeader
	{
		uint64_t unk10;
		uint64_t unk18;
		uint64_t unk20;
		uint64_t unk28;
		HksObject* constants;
	};

	// Q14: stand-in body of the same-unit callee
	void inspectPrintRK(lua_State* s, HkStack* m, unsigned int v, unsigned __int64* sc)
	{
		hksi_lua_pushlstring(s, ", ", 2);
		++*sc;
		if (v >= 0x100)
		{
			hksi_lua_pushfstring(s, "K(%d)#", v & 0xff);
			++*sc;
			hkbInternal_hks_inspectPrintConstant(s, m->constants[v & 0xff], sc);
		}
		else
		{
			hksi_lua_pushfstring(s, "R(%d)", v);
			++*sc;
		}
	}
}}

extern const hkbInternal::hks::HksOpcodeDesc hkbInternal_hks_s_opcodeDesc[];

namespace hkbInternal { namespace hks {

	// Q14: instruction field accessors of the script VM; each field is read as a 16-bit value
	static inline unsigned short getOpcode(const hksInstruction* pc) { return (unsigned short)((pc->code >> 25) & 0x7f); }
	static inline unsigned short getArgA(const hksInstruction* pc) { return (unsigned short)(pc->code & 0xff); }
	static inline unsigned short getArgB(const hksInstruction* pc) { return (unsigned short)((pc->code >> 17) & 0xff); }
	static inline unsigned short getArgB9(const hksInstruction* pc) { return (unsigned short)((pc->code >> 17) & 0x1ff); }
	static inline unsigned short getArgC(const hksInstruction* pc) { return (unsigned short)((pc->code >> 8) & 0xff); }
	static inline unsigned short getArgC9(const hksInstruction* pc) { return (unsigned short)((pc->code >> 8) & 0x1ff); }
	static inline unsigned int getArgBx(const hksInstruction* pc) { return (pc->code >> 8) & 0x1ffff; }

	// Q14: stand-ins for the interpreter's inline stack helpers
	static inline void pushnil(lua_State* s)
	{
		HksObject* top = s->m_apistack.top;
		top->t = 0;
		s->m_apistack.top = top + 1;
	}

	static inline void pushstring(lua_State* s, const char* str)
	{
		if (str == 0)
			pushnil(s);
		else
			hksi_lua_pushlstring(s, str, strlen(str));
	}

	static inline void pushnumber(lua_State* s, unsigned int n)
	{
		HksObject* top = s->m_apistack.top;
		top->t = 3;
		top->v.number = (float)n;
		s->m_apistack.top = top + 1;
	}

	static inline void pushobject(lua_State* s, const HksObject& o)
	{
		HksObject* top = s->m_apistack.top;
		*top = o;
		s->m_apistack.top = top + 1;
	}

	static inline void rawseti(lua_State* s, int n)
	{
		HksObject* top = s->m_apistack.top;
		hks_obj_rawseti(s, top - 2, n, top - 1);
		--s->m_apistack.top;
	}

	// src: PC_PDB_2019 0x141a3a260
	int debug_inspect(lua_State* s)
	{
		hksi_luaL_checktype(s, 1, 6);
		if (s->m_apistack.base >= s->m_apistack.top || (s->m_apistack.base->t & 0xf) != 9)
			hksi_luaL_error(s, "Lua closure expected.");
		if (s->m_apistack.top + 50 > s->m_apistack.alloc_top)
			s->m_callStack.growApiStack(s, 50);
		HksClosure* cl = s->m_apistack.base >= s->m_apistack.top ? 0 : (HksClosure*)hks_obj_topointer(s->m_apistack.base);
		Method* m = cl->m_method;
		const char* opts = hksi_luaL_optlstring(s, 2, str_d_2, 0);
		{
			HksObject* t = s->m_apistack.top;
			HksObject* newtop = s->m_apistack.base + 2;
			while (t < newtop)
			{
				t->t = 0;
				++t;
			}
			s->m_apistack.top = newtop;
		}
		hksi_lua_createtable(s, 0, 0);
		for (int optIndex = 0; opts[optIndex]; ++optIndex)
		{
			switch (opts[optIndex])
			{
			case 'r':
			{
				HksObject funcObj;
				funcObj.v.closure = createHksClosure(s, m, s->m_global);
				funcObj.t = 9;
				pushobject(s, funcObj);
				hksi_lua_setfield(s, 3, str_raw);
				break;
			}
			case 'l':
				if (m->m_debug)
				{
					hksi_lua_createtable(s, m->m_debug->lineInfo.size, 0);
					for (unsigned __int64 i = 0; i < m->m_debug->lineInfo.size; ++i)
					{
						pushnumber(s, m->m_debug->lineInfo.data[i]);
						rawseti(s, (int)i + 1);
					}
				}
				else
				{
					hksi_lua_createtable(s, 0, 0);
				}
				hksi_lua_setfield(s, 3, "lineinfo");
				break;
			case 'c':
				hksi_lua_createtable(s, 0, 0);
				for (unsigned __int64 i = 0; i < m->children.size; ++i)
				{
					hksi_hks_pushnamedcclosure(s, debug_inspect, 0, "debug_inspect", 0);
					HksObject funcObj;
					funcObj.v.closure = createHksClosure(s, m->children.data[i], s->m_global);
					funcObj.t = 9;
					pushobject(s, funcObj);
					pushobject(s, s->m_apistack.base[1]);
					hksi_lua_call(s, 2, 1);
					hksi_hksL_checktable(s, -1);
					rawseti(s, (int)i);
				}
				hksi_lua_setfield(s, 3, "children");
				break;
			case 'b':
			case 'd':
			{
				if (opts[optIndex] == 'b')
					hksi_lua_createtable(s, 0, 0);
				else
					hksi_lua_pushlstring(s, str_empty, 0);
				for (const hksInstruction* pc = m->instructions.data; (unsigned __int64)(pc - m->instructions.data) < m->instructions.size; ++pc)
				{
					size_t op = getOpcode(pc);
					const HksOpcodeDesc* info = &hkbInternal_hks_s_opcodeDesc[op];
					if (info->opMode == 0 && (info->modeB == 2 || info->modeB == 4))
						pushstring(s, hkbInternal_hks_s_opcodeDesc[op & ~1].name);
					else
						pushstring(s, info->name);
					hksi_lua_pushlstring(s, str_empty_11, 1);
					unsigned __int64 sc = 2;
					if (info->flag)
					{
						hksi_lua_pushlstring(s, str_R_2, 2);
						sc = 3;
					}
					hksi_lua_pushfstring(s, str_d, getArgA(pc));
					++sc;
					if (info->flag)
					{
						hksi_lua_pushlstring(s, str_empty_7, 1);
						++sc;
					}
					if (info->opMode == 0)
					{
						if (info->modeB == 1)
						{
							hksi_lua_pushfstring(s, ", %d", getArgB(pc));
							++sc;
						}
						else if (info->modeB == 2)
						{
							hksi_lua_pushfstring(s, ", %d", getArgB9(pc));
							++sc;
						}
						else if (info->modeB == 3)
						{
							hksi_lua_pushfstring(s, ", R(%d)", getArgB(pc));
							++sc;
						}
						else if (info->modeB == 4)
							inspectPrintRK(s, (HkStack*)m, getArgB9(pc), &sc);
						else if (info->modeB == 5)
							inspectPrintRK(s, (HkStack*)m, ((pc->code & 0x1fe0000) | (1u << 25)) >> 17, &sc);

						if (info->modeC == 1)
						{
							hksi_lua_pushfstring(s, ", %d", getArgC(pc));
							++sc;
						}
						else if (info->modeC == 2)
						{
							hksi_lua_pushfstring(s, ", %d", getArgC9(pc));
							++sc;
						}
						else if (info->modeC == 3)
						{
							hksi_lua_pushfstring(s, ", R(%d)", getArgC(pc));
							++sc;
						}
						else if (info->modeC == 4)
							inspectPrintRK(s, (HkStack*)m, getArgC9(pc), &sc);
						else if (info->modeC == 5)
							inspectPrintRK(s, (HkStack*)m, (getArgC(pc)) | (1u << 8), &sc);
					}
					else if (info->opMode == 1)
					{
						if (info->modeB == 5)
							hkbInternal_hks_inspectPrintKBx(s, m, getArgBx(pc), &sc);
						else if (info->modeB != 0)
						{
							hksi_lua_pushfstring(s, ", %d", getArgBx(pc));
							++sc;
						}
					}
					else if (info->modeB != 0)
					{
						hksi_lua_pushfstring(s, ", %d", (getArgBx(pc)) - 0xffff);
						++sc;
					}
					if (opts[optIndex] == 'd')
					{
						hksi_lua_pushlstring(s, str_empty_12, 1);
						++sc;
					}
					hksi_lua_concat(s, (int)sc);
					if (opts[optIndex] == 'b')
						rawseti(s, (int)(pc - m->instructions.data) + 1);
					else
						hksi_lua_concat(s, 2);
				}
				if (opts[optIndex] == 'b')
					hksi_lua_setfield(s, 3, "bytecode");
				else
					hksi_lua_setfield(s, 3, "disassembly");
				break;
			}
			}
		}
		return 1;
	}
}}
}   // namespace ns_hkbInternal_hks_debug_inspect

// @f4 0x141a3f1d0  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:510
namespace ns_hkbInternal_hks_parse_pattern {
namespace hkbInternal {
struct lua_State;
void *lua_newuserdata(lua_State *, size_t);

namespace hks {
enum RegexOpcode {
  Any = 256,
  CharClass = 277,
  Balanced,
  End,
  Start,
  Greedy,
  GreedyPlus,
  Minimal,
  Optional,
  BackReference,
  OpenCapture,
  CloseCapture
};
struct Bitmap256 {
  unsigned words[8];
};
struct State {
  int op, value;
  union {
    const Bitmap256 *bitmap;
    int *delimiters;
  };
  State *out0, *out1;
  int num_captures;
};
struct rg_state : State {};
struct PendingLinks {
  State **first, **second;
};

extern const char s_original[20];
extern const short s_replace[20];
extern const Bitmap256 alls;
extern const Bitmap256 *const predefined_sets[20];
State *create_repeat(lua_State *, State **, State *, State *, int, State *);

// @f4-second-body 0x141a3fad0
static __declspec(noinline) State *hkbInternal_hks_rg_new_state(lua_State *s, State **cursor, int op, int value,
                            State *limit) {
  State *state = (*cursor)++;
  state->op = op;
  state->bitmap = 0;
  state->out0 = 0;
  state->out1 = 0;
  state->value = value;
  return state;
}
// @f4-second-body 0x141a3fb90
static __declspec(noinline) int hkbInternal_hks_check_capture(State *state, int capture) {
  int opened = 0, closed = 0;
  for (; state; state = state->out0) {
    if (state->op == OpenCapture && state->value == capture)
      opened = 1;
    if (state->op == CloseCapture && state->value == capture) {
      closed = 1;
      break;
    }
  }
  return opened & closed;
}
// @f4-second-body 0x141a3fb00
static __declspec(noinline) int hkbInternal_hks_parse_predefined_character_set(char code) {
  for (int i = 0; i < 20; ++i)
    if (code == s_original[i])
      return s_replace[i];
  return code;
}
// @f4-second-body 0x141a3fbe0
static __declspec(noinline) void hkbInternal_hks_patchout_handling(PendingLinks *links, State *state, State **first,
                          State **second) {
  if (links->first)
    *links->first = state;
  if (links->second)
    *links->second = state;
  links->first = first;
  links->second = second;
}
// @f4-second-body 0x141a3f9a0
static __declspec(noinline) void hkbInternal_hks_bitmap_clear(Bitmap256 *bitmap) {
  memset(bitmap, 0, sizeof(*bitmap));
}
// @f4-second-body 0x141a3fa00
static __declspec(noinline) void hkbInternal_hks_bitmap_set(Bitmap256 *bitmap, int code) {
  int word = int(size_t(code) / 32);
  bitmap->words[word] |= 1u << (code & 31);
}
void bitmap_set_range(Bitmap256 *bitmap, int first, int last);
// @f4-second-body 0x141a3f9c0
static __declspec(noinline) void hkbInternal_hks_bitmap_union(Bitmap256 *dst, const Bitmap256 *src) {
  for (int i = 0; i < 8; ++i)
    dst->words[i] |= src->words[i];
}
void bitmap_negate(Bitmap256 *dst, const Bitmap256 *src);
static inline char current(const char *p, const char *end) {
  if (p <= end)
    return *p;
  return 0;
}
static inline bool followedBy(const char *p, const char *end, char ch) {
  if (p >= end)
    return false;
  return p[1] == ch;
}

// src: PC_PDB_2019 0x141a3f1d0
rg_state *parse_pattern(lua_State *s, const char *unsafePattern, size_t len, int plain,
                        char *buffer) {
  State *captures[10];
  PendingLinks outlist;
  outlist.second = 0;
  int count = 0, open = 0;
  const char *end = unsafePattern + len;
  size_t bytes = len * sizeof(State) + 168;
  char *storage = buffer;
  if (!storage || bytes > 2088)
    storage = static_cast<char *>(lua_newuserdata(s, bytes));
  State *limit = reinterpret_cast<State *>(storage + bytes);
  buffer = storage;
  State **cursor = reinterpret_cast<State **>(&buffer);
  rg_state *start =
      static_cast<rg_state *>(hkbInternal_hks_rg_new_state(s, cursor, Start, 0, limit));
  if (!plain && current(unsafePattern, end) == '^') {
    start->value = 1;
    ++unsafePattern;
  }
  State *last = start;
  outlist.first = &start->out0;
  size_t depth = 0;
  int repeatable = 0;
  while (unsafePattern < end) {
    unsigned char ch = plain ? 'x' : current(unsafePattern, end);
    switch (ch) {
    case '%': {
      if (++unsafePattern >= end)
        return 0;
      if (isdigit(*unsafePattern)) {
        int capture = *unsafePattern - '0';
        if (!hkbInternal_hks_check_capture(start, capture))
          return 0;
        last = hkbInternal_hks_rg_new_state(s, cursor, BackReference, capture, limit);
      } else {
        int code = hkbInternal_hks_parse_predefined_character_set(*unsafePattern);
        if (code > Any) {
          last = hkbInternal_hks_rg_new_state(s, cursor, CharClass, 0, limit);
          last->bitmap = predefined_sets[code - 257];
        } else if (code == 'b') {
          if (++unsafePattern == end)
            return 0;
          last = hkbInternal_hks_rg_new_state(s, cursor, Balanced, 0, limit);
          int *pair = reinterpret_cast<int *>(buffer);
          buffer += sizeof(int) * 2;
          last->delimiters = pair;
          last->delimiters[0] = current(unsafePattern, end);
          ++unsafePattern;
          last->delimiters[1] = current(unsafePattern, end);
        } else {
          // An escaped ordinary character uses the literal transition.
          goto literal;
        }
      }
      hkbInternal_hks_patchout_handling(&outlist, last, &last->out0, 0);
      ++unsafePattern;
      repeatable = 1;
      break;
    }
    case '(':
      last = hkbInternal_hks_rg_new_state(s, cursor, OpenCapture, ++count, limit);
      hkbInternal_hks_patchout_handling(&outlist, last, &last->out0, 0);
      if (followedBy(unsafePattern, end, ')')) {
        unsafePattern += 2;
      } else {
        ++open;
        captures[depth++] = last;
        ++unsafePattern;
      }
      repeatable = 0;
      break;
    case ')':
      if (!depth)
        return 0;
      --open;
      last = hkbInternal_hks_rg_new_state(s, cursor, CloseCapture, captures[--depth]->value,
                           limit);
      hkbInternal_hks_patchout_handling(&outlist, last, &last->out0, 0);
      ++unsafePattern;
      repeatable = 0;
      break;
    case '.':
      last = hkbInternal_hks_rg_new_state(s, cursor, Any, 0, limit);
      hkbInternal_hks_patchout_handling(&outlist, last, &last->out0, 0);
      ++unsafePattern;
      repeatable = 1;
      break;
    case '[': {
      int first = -1;
      int range = 0;
      last = hkbInternal_hks_rg_new_state(s, cursor, CharClass, 0, limit);
      hkbInternal_hks_patchout_handling(&outlist, last, &last->out0, 0);
      Bitmap256 *set = reinterpret_cast<Bitmap256 *>(buffer);
      buffer += sizeof(Bitmap256);
      last->bitmap = set;
      hkbInternal_hks_bitmap_clear(set);
      ++unsafePattern;
      if (current(unsafePattern, end) == '^') {
        last->value = 1;
        ++unsafePattern;
      }
      do {
        switch (current(unsafePattern, end)) {
        case '-':
          if (first != -1) {
            range = 1;
            break;
          }
          // A leading hyphen is a literal in the class.
          goto member;
        case '%': {
          if (++unsafePattern >= end)
            return 0;
          int code = hkbInternal_hks_parse_predefined_character_set(*unsafePattern++);
          if (code < Any) {
            if (range == 1) {
              bitmap_set_range(set, first, code);
              range = 0;
              first = -1;
            } else if (current(unsafePattern, end) == '-') {
              first = code;
            } else {
              hkbInternal_hks_bitmap_set(set, code);
            }
          } else {
            if (range == 1)
              return 0;
            if (code == Any)
              hkbInternal_hks_bitmap_union(set, &alls);
            else
              hkbInternal_hks_bitmap_union(set, predefined_sets[code - 257]);
          }
          continue;
        }
        default:
        member:
          if (range == 1) {
            bitmap_set_range(set, first, current(unsafePattern, end));
            range = 0;
            first = -1;
          } else if (followedBy(unsafePattern, end, '-')) {
            first = *unsafePattern;
          } else {
            hkbInternal_hks_bitmap_set(set, current(unsafePattern, end));
          }
          break;
        }
        ++unsafePattern;
      } while (unsafePattern < end && *unsafePattern != ']');
      if (range == 1) {
        hkbInternal_hks_bitmap_set(set, first);
        hkbInternal_hks_bitmap_set(set, '-');
      }
      if (unsafePattern >= end)
        return 0;
      if (last->value)
        bitmap_negate(set, set);
      ++unsafePattern;
      repeatable = 1;
      break;
    }
    case '*':
    case '-': {
      // A quantifier without an atom matches itself.
      if (!repeatable)
        goto literal;
      State *repeat = create_repeat(s, cursor, start, last,
                                    ch == '*' ? Greedy : Minimal, limit);
      outlist.first = &repeat->out0;
      outlist.second = 0;
      repeat->out1 = last;
      last->out0 = repeat;
      last = repeat;
      int count = 0, open = 0;
      ++unsafePattern;
      repeatable = 0;
      break;
    }
    case '+': {
      // A plus without an atom matches itself.
      if (!repeatable)
        goto literal;
      State *repeat = hkbInternal_hks_rg_new_state(s, cursor, GreedyPlus, 0, limit);
      repeat->out1 = last;
      hkbInternal_hks_patchout_handling(&outlist, repeat, &repeat->out0, 0);
      last = repeat;
      ++unsafePattern;
      repeatable = 0;
      break;
    }
    case '?': {
      // A question mark without an atom matches itself.
      if (!repeatable)
        goto literal;
      State *repeat = create_repeat(s, cursor, start, last, Optional, limit);
      outlist.first = &last->out0;
      outlist.second = &repeat->out1;
      repeat->out0 = last;
      last = repeat;
      ++unsafePattern;
      repeatable = 0;
      break;
    }
    case '$':
      if (unsafePattern + 1 == end) {
        start->value |= 2;
        ++unsafePattern;
        repeatable = 0;
        break;
      }
      // Only a trailing dollar sign anchors the pattern.
    default:
    literal:
      last = hkbInternal_hks_rg_new_state(s, cursor, static_cast<unsigned char>(*unsafePattern), 0, limit);
      hkbInternal_hks_patchout_handling(&outlist, last, &last->out0, 0);
      ++unsafePattern;
      repeatable = 1;
      break;
    }
  }
  if (open)
    return 0;
  hkbInternal_hks_patchout_handling(&outlist, hkbInternal_hks_rg_new_state(s, cursor, End, 0, limit), 0, 0);
  start->num_captures = count;
  return start;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_parse_pattern

// @f4 0x141a3fc10  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:428
namespace ns_hkbInternal_hks_create_repeat {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// A node of a compiled string pattern (40 bytes).
struct State
{
    int type;
    int arg;
    void* data;
    State* next;
    State* alt;
    void* extra;
};

// hkbInternal::hks::findPrevious (0x141a3fb40): the state whose next is current
static State* hkbInternal_hks_findPrevious(State* start, State* current)
{
    State* p = start;
    while (p->next != current)
        p = p->next;
    return p;
}

// hkbInternal::hks::findRPrevious (0x141a3fb70): the state whose alternative is current, if any
static State* hkbInternal_hks_findRPrevious(State* start, State* current)
{
    State* p = start;
    while (p && p->alt != current)
        p = p->next;
    return p;
}

// hkbInternal::hks::rg_new_state (0x141a3fad0)
static State* hkbInternal_hks_rg_new_state(lua_State* s, State** fsp, int type, int arg, State* end_fsp)
{
    State* state = *fsp;
    *fsp = state + 1;
    state->type = type;
    state->data = 0;
    state->next = 0;
    state->alt = 0;
    state->arg = arg;
    return state;
}

// src: PC_PDB_2019 0x141a3fc10
State* create_repeat(lua_State* s, State** fsp, State* start, State* current, int type, State* end_fsp)
{
    State* previous = hkbInternal_hks_findPrevious(start, current);
    State* rprevious = hkbInternal_hks_findRPrevious(start, current);
    State* repeat = hkbInternal_hks_rg_new_state(s, fsp, type, 0, end_fsp);
    previous->next = repeat;
    if (rprevious)
        rprevious->alt = repeat;
    return repeat;
}
}
}
}   // namespace ns_hkbInternal_hks_create_repeat

// @f4 0x141a3fc80  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:869
namespace ns_hkbInternal_hks_match {
namespace hkbInternal {
namespace hks {
enum state_type {
  Any = 256,
  CharClass = 277,
  Balanced,
  End,
  Greedy = 281,
  GreedyPlus,
  Minimal,
  Optional,
  BackReference,
  OpenCapture,
  CloseCapture
};
struct rg_state {
  state_type op;
  int value;
  unsigned *r;
  rg_state *out0, *out1;
};
struct RegexCapture {
  int startp, endp;
};
struct match_stack {
  size_t index;
  rg_state *repeat;
};
// @f4-second-body 0x141a3fab0
static int hkbInternal_hks_bitmap_test(const unsigned *m, int c) {
  int word = static_cast<int>(size_t(c) / 32);
  return (m[word] >> (c & 31)) & 1;
}

// src: PC_PDB_2019 0x141a3fc80
int match(rg_state *start, const char *p, size_t index, size_t len,
          RegexCapture *c) {
  match_stack ms[100];
  int depth = 0;
  int retryMinimal = 0;
  size_t anchored = unsigned(start->value) & 2u;
  rg_state *item = start->out0;
  state_type op = item->op;
  for (;;) {
    int failed = 0;
    switch (op) {
    case End:
      if (anchored && op == End && index != len)
        break;
      for (int i = depth; i != 0;)
        ms[--i].repeat->value = 0;
      return int(index);
    case Balanced: {
      int nesting = 1;
      char open = static_cast<char>(item->r[0]),
          close = static_cast<char>(item->r[1]);
      if (static_cast<unsigned char>(p[index]) != open)
        break;
      while (++index < len) {
        if (p[index] == close) {
          if (nesting == 1) {
            nesting = 0;
            break;
          }
          --nesting;
        } else if (p[index] == open)
          ++nesting;
      }
      failed = nesting;
      goto consume; // Advance past the closing delimiter only on success.
    }
    case Greedy:
    case GreedyPlus:
      if (item->value)
        ++item->value;
      else {
        item->value = 1;
        ms[depth].repeat = item;
        ms[depth++].index = index;
      }
      item = item->out1;
      op = item->op;
      continue;
    case Minimal:
      if (item->value) {
        ms[depth - 1].index = index;
        retryMinimal = false;
        item = item->out0;
        op = item->op;
        continue;
      }
      item->value = 1;
      // Fall through to save the alternative on the first visit.
    case Optional:
      ms[depth].repeat = item;
      ms[depth++].index = index;
      item = item->out0;
      op = item->op;
      continue;
    case BackReference: {
      RegexCapture &capture = c[ptrdiff_t(item->value) - 1];
      size_t length = capture.endp - capture.startp;
      if (index + length > len || memcmp(p + capture.startp, p + index, length))
        break;
      index += length;
      item = item->out0;
      op = item->op;
      continue;
    }
    case OpenCapture: {
      RegexCapture &capture = c[ptrdiff_t(item->value) - 1];
      capture.startp = int(index);
      capture.endp = -1;
      item = item->out0;
      op = item->op;
      continue;
    }
    case CloseCapture:
      c[item->value - 1].endp = int(index);
      item = item->out0;
      op = item->op;
      continue;
    case CharClass:
      failed = !hkbInternal_hks_bitmap_test(item->r, static_cast<unsigned char>(p[index]));
      goto consume; // A class match shares the literal advance.
    case Any:
      goto consume; // A wildcard only needs the end check.
    default:
      failed = static_cast<unsigned char>(p[index]) != op;
    consume:
      if (!failed && index != len) {
        ++index;
        item = item->out0;
        op = item->op;
        continue;
      }
    }
    for (;;) {
      if (depth == 0)
        return -1;
      match_stack &state = ms[depth - 1];
      rg_state *saved = state.repeat;
      if (saved->op == Greedy || saved->op == GreedyPlus) {
        index = state.index + saved->value - 1;
        rg_state *next = saved->out0;
        op = next->op;
        if (saved->value == 1) {
          saved->value = 0;
          --depth;
        } else
          --saved->value;
        item = next;
        break;
      }
      if (saved->op == Minimal) {
        if (retryMinimal) {
          retryMinimal = false;
          saved->value = 0;
          --depth;
          continue;
        }
        item = saved->out1;
        op = item->op;
        index = state.index;
        retryMinimal = true;
      } else {
        item = saved->out1;
        op = item->op;
        index = state.index;
        --depth;
      }
      break;
    }
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_match

// @f4 0x141a45290  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:192
namespace ns_hkbInternal_hks_BytecodeWriter_dumpVector_hkbInternal_hksInstruction {
namespace hkbInternal
{
struct lua_State;
struct hksInstruction
{
    unsigned int code;
};
namespace hks
{
struct HashTable;
// hkbInternal::hks::endianSwap (0x141a1e050)
static void hkbInternal_hks_endianSwap(void* data, unsigned __int64 size)
{
    unsigned char* p = static_cast<unsigned char*>(data);
    unsigned char c;
    switch (size)
    {
    case 8:
        c = p[0]; p[0] = p[7]; p[7] = c;
        c = p[1]; p[1] = p[6]; p[6] = c;
        c = p[2]; p[2] = p[5]; p[5] = c;
        c = p[3]; p[3] = p[4]; p[4] = c;
        break;
    case 4:
        c = p[0]; p[0] = p[3]; p[3] = c;
        c = p[1]; p[1] = p[2]; p[2] = c;
        break;
    case 2:
        c = p[0]; p[0] = p[1]; p[1] = c;
        break;
    }
}


class BytecodeWriter
{
protected:
    void dumpSize(unsigned __int64 size);
    void dumpBlock(const void* block, unsigned __int64 size);
    void writeAlignmentBytes();

    template <class T>
    void dumpScalar(T value)
    {
        dumpBlock(&value, sizeof(T));
    }

    template <class T>
    void dumpVector(const T* vector, unsigned __int64 numElements, int align);

    lua_State* m_state;
    void* m_writer;
    void* m_writerData;
    const int m_stripLevel;
    int m_swapEndian;
    int m_status;
    HashTable* m_prototypesTable;
    int m_seenPrototypes;
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a45290
template <>
void BytecodeWriter::dumpVector<hksInstruction>(const hksInstruction* vector, unsigned __int64 numElements, int align)
{
    dumpSize(numElements);
    if (align)
        writeAlignmentBytes();
    if (m_swapEndian)
    {
        for (; numElements; --numElements, ++vector)
        {
            hksInstruction toWrite = *vector;
            hkbInternal_hks_endianSwap(&toWrite, sizeof(toWrite));
            dumpScalar(toWrite);
        }
    }
    else
    {
        dumpBlock(vector, numElements * sizeof(hksInstruction));
    }
}
}
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpVector_hkbInternal_hksInstruction

// @f4 0x141a4d630  Havok/script/vm/virtualmachine/kstable/table.cpp:1522
namespace ns_hkbInternal_hks_HashTable_countHashKeys {
// src: reasoned name (hks log2 table: ceil(log2(x + 1)) of one byte)
extern const unsigned char s_log_2[256];

namespace hkbInternal
{
// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        unsigned __int64 native;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TNIL = 0,
    TNUMBER = 3
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

struct Metatable;

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : public ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

protected:
    void countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount);

public:
    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: reasoned name (hks toIntIndex 0x141a36d30: the array index a number key stands for, else -1; matches the kept copy)
static int hkbInternal_hks_toIntIndex(const HksObject* key)
{
    if ((key->t & 0xf) == TNUMBER)
    {
        int k = static_cast<int>(key->v.number);
        if (static_cast<float>(k) == key->v.number)
            return k;
    }
    return -1;
}

// src: reasoned name (ceil(log2(x)) through the byte table, as Lua's ceillog2)
inline unsigned int ceilLog2(unsigned int x)
{
    x--;
    int l = 0;
    while (x >= 256)
    {
        l += 8;
        x >>= 8;
    }
    return l + s_log_2[x];
}

// src: PC_PDB_2019 name hkbInternal::hks::updateIntegerCounts (0x141a36da0, ?updateIntegerCounts@hks@hkbInternal@@YA_NPEBUHksObject@2@PEAH@Z);
// a function of this unit, defined with its body (matches the kept copy) so the caller sees its register use;
// named by address because the checker refuses a second non-inline definition under the map name
static bool hkbInternal_hks_updateIntegerCounts(const HksObject* key, int* slicedIntCount)
{
    int k = hkbInternal_hks_toIntIndex(key);
    if (k > 0 && k <= 0x1000000)
    {
        slicedIntCount[ceilLog2(k)]++;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141a4d630
void HashTable::countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount)
{
    unsigned int keyCount = 0;
    unsigned int intKeyCount = 0;
    unsigned int i = m_mask + 1;
    // Q14: the node is indexed at each use (a Node* local takes rcx for the node and keeps slicedIntCount in rdx)
    while (i--)
    {
        if (getBasicType(m_hashPart[i].m_value) != TNIL)
        {
            if (getBasicType(m_hashPart[i].m_key) == TNUMBER)
            {
                HksObject object = m_hashPart[i].m_key;
                // the PDB declares the counts unsigned here and int in updateIntegerCounts
                if (hkbInternal_hks_updateIntegerCounts(&object, reinterpret_cast<int*>(slicedIntCount)))
                    ++intKeyCount;
            }
            ++keyCount;
        }
    }
    pintKeyCount = intKeyCount;
    pkeyCount = keyCount;
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_countHashKeys

// @f4 0x142c0c000  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:347
#pragma push_macro("GET_OPCODE")
#pragma push_macro("GET_OPERAND_A")
#pragma push_macro("GET_OPERAND_B")
#pragma push_macro("GET_OPERAND_BX")
#pragma push_macro("GET_OPERAND_C")
#pragma push_macro("GET_OPERAND_SBX")
namespace ns_hkbInternal_hks_execute_1 {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method, function, parameter and layout names of the stand-in types and helpers in this file)
namespace hkbInternal {

struct lua_State;
struct HksObject;

enum HksObjectType
{
    TANY = -2, TNONE = -1, TNIL = 0, TBOOLEAN = 1, TLIGHTUSERDATA = 2, TNUMBER = 3, TSTRING = 4, TTABLE = 5,
    TFUNCTION = 6, TUSERDATA = 7, TTHREAD = 8, TIFUNCTION = 9, TCFUNCTION = 10, TUI64 = 11, TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct hksInstruction
{
    unsigned int code;
};

namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
class StructInst;
class StructProto;
class InternString;
struct Method;
struct Metatable;
class UpValue;
}

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

enum Opcode
{
    HKS_OPCODE_GETFIELD, HKS_OPCODE_TEST, HKS_OPCODE_CALL_I, HKS_OPCODE_CALL_C, HKS_OPCODE_EQ, HKS_OPCODE_EQ_BK,
    HKS_OPCODE_GETGLOBAL, HKS_OPCODE_MOVE, HKS_OPCODE_SELF, HKS_OPCODE_RETURN, HKS_OPCODE_GETTABLE_S,
    HKS_OPCODE_GETTABLE_N, HKS_OPCODE_GETTABLE, HKS_OPCODE_LOADBOOL, HKS_OPCODE_TFORLOOP, HKS_OPCODE_SETFIELD,
    HKS_OPCODE_SETTABLE_S, HKS_OPCODE_SETTABLE_S_BK, HKS_OPCODE_SETTABLE_N, HKS_OPCODE_SETTABLE_N_BK,
    HKS_OPCODE_SETTABLE, HKS_OPCODE_SETTABLE_BK, HKS_OPCODE_TAILCALL_I, HKS_OPCODE_TAILCALL_C, HKS_OPCODE_TAILCALL_M,
    HKS_OPCODE_LOADK, HKS_OPCODE_LOADNIL, HKS_OPCODE_SETGLOBAL, HKS_OPCODE_JMP, HKS_OPCODE_CALL_M, HKS_OPCODE_CALL,
    HKS_OPCODE_INTRINSIC_INDEX, HKS_OPCODE_INTRINSIC_NEWINDEX, HKS_OPCODE_INTRINSIC_SELF,
    HKS_OPCODE_INTRINSIC_INDEX_LITERAL, HKS_OPCODE_INTRINSIC_NEWINDEX_LITERAL, HKS_OPCODE_INTRINSIC_SELF_LITERAL,
    HKS_OPCODE_TAILCALL, HKS_OPCODE_GETUPVAL, HKS_OPCODE_SETUPVAL, HKS_OPCODE_ADD, HKS_OPCODE_ADD_BK, HKS_OPCODE_SUB,
    HKS_OPCODE_SUB_BK, HKS_OPCODE_MUL, HKS_OPCODE_MUL_BK, HKS_OPCODE_DIV, HKS_OPCODE_DIV_BK, HKS_OPCODE_MOD,
    HKS_OPCODE_MOD_BK, HKS_OPCODE_POW, HKS_OPCODE_POW_BK, HKS_OPCODE_NEWTABLE, HKS_OPCODE_UNM, HKS_OPCODE_NOT,
    HKS_OPCODE_LEN, HKS_OPCODE_LT, HKS_OPCODE_LT_BK, HKS_OPCODE_LE, HKS_OPCODE_LE_BK, HKS_OPCODE_CONCAT,
    HKS_OPCODE_TESTSET, HKS_OPCODE_FORPREP, HKS_OPCODE_FORLOOP, HKS_OPCODE_SETLIST, HKS_OPCODE_CLOSE,
    HKS_OPCODE_CLOSURE, HKS_OPCODE_VARARG, HKS_OPCODE_TAILCALL_I_R1, HKS_OPCODE_CALL_I_R1, HKS_OPCODE_SETUPVAL_R1,
    HKS_OPCODE_TEST_R1, HKS_OPCODE_NOT_R1, HKS_OPCODE_GETFIELD_R1, HKS_OPCODE_SETFIELD_R1, HKS_OPCODE_NEWSTRUCT,
    HKS_OPCODE_DATA, HKS_OPCODE_SETSLOTN, HKS_OPCODE_SETSLOTI, HKS_OPCODE_SETSLOT, HKS_OPCODE_SETSLOTS,
    HKS_OPCODE_SETSLOTMT, HKS_OPCODE_CHECKTYPE, HKS_OPCODE_CHECKTYPES, HKS_OPCODE_GETSLOT, HKS_OPCODE_GETSLOTMT,
    HKS_OPCODE_SELFSLOT, HKS_OPCODE_SELFSLOTMT, HKS_OPCODE_GETFIELD_MM, HKS_OPCODE_CHECKTYPE_D, HKS_OPCODE_GETSLOT_D,
    HKS_OPCODE_GETGLOBAL_MEM, HKS_OPCODE_MAX
};

enum Metamethod
{
    M_MODE, M_INDEX, M_NEWINDEX, M_ADD, M_SUB, M_MUL, M_DIV, M_MOD, M_POW, M_CONCAT, M_LEN, M_UNM, M_LE, M_EQ, M_LT,
    M_GC, M_CALL, M_VIZ, M_SELF, N_METAMETHODS
};

enum AllocTypes
{
    Alloc_Upvalue = 0x12
};

class GenericChunkHeader
{
public:
    void setBlack() { m_flags |= 1; }

    unsigned __int64 m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

class InternString : public GenericChunkHeader
{
public:
    unsigned __int64 getLength() const { return m_lengthbits & 0x3fffffffffffffffui64; }
    const char* getData() const { return m_data; }

    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

struct Metatable
{
    StructInst* toStruct() const { return (StructInst*)((unsigned __int64)this & ~1ui64); }

    static Metatable* make(const HksObject* obj);
};

struct HashTable : public ChunkHeader
{
    class Node
    {
    public:
        HksObject get_key() const { return m_key; }
        HksObject get_value() const { return m_value; }

        HksObject m_key;
        HksObject m_value;
    };

    Node* getHashPart() const { return m_hashPart; }
    unsigned int getMask() const { return m_mask; }
    const Node* getNextNodeInChain(const Node* node) const { return ((const Node* const*)m_hashPart)[-1 - (node - m_hashPart)]; }

    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    HksObject getByString(const HksObject key) const;
    HksObject getValue(const HksObject* key) const;
    void arrayInserts(lua_State* s, unsigned int start, unsigned int end, HksObject* values);
    unsigned int contiguousArraySize() const;
    void setArraySize(lua_State* s, unsigned int size);
    HksObject getNext(HksObject* key);
    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;
    HksObject getArrayValue(int k) const;
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

struct cclosure : public ChunkHeader
{
    int (*m_function)(lua_State*);
    HashTable* m_env;
    short m_numUpvalues;
    short m_flags;
    InternString* m_name;
    HksObject m_upvalues[1];
};

class UpValue : public ChunkHeader
{
public:
    HksObject m_storage;
    HksObject* loc;
    UpValue* m_next;
};

struct Method : public ChunkHeader
{
    template <class T>
    struct Array
    {
        unsigned int size;
        T* data;
    };
    struct DebugInfo;

    unsigned short num_upvals;
    unsigned short m_numRegisters;
    unsigned char num_params;
    unsigned char m_flags;
    Array<const hksInstruction> instructions;
    Array<HksObject> constants;
    Array<Method*> children;
    DebugInfo* m_debug;
};

struct HksClosure : public ChunkHeader
{
#pragma pack(push, 1)
    struct MethodCache
    {
        const HksObject* consts;
        const hksInstruction* inst;
        unsigned short m_numRegisters;
        unsigned char m_flags;
        unsigned char num_params;
    };
#pragma pack(pop)

    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    MethodCache m_cache;
    UpValue* m_upvalues[1];
};

enum StructSlotType
{
    HKS_SLOT_NORMAL, HKS_SLOT_META, HKS_SLOT_BACKING, HKS_SLOT_PADDING
};

class StructSlot
{
public:
    InternString* getName() const { return m_name; }
    unsigned short getProtoIndex() const { return m_protoIndex; }
    const StructProto* getProto(lua_State* s) const;

    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

class StructProto
{
public:
    InternString* getName() const { return m_name; }
    unsigned short getIndex() const { return m_protoIndex; }
    const StructSlot* getSlot(unsigned int index) const { return &m_slots[index]; }

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

namespace StructUtil {
const StructProto* findProto(lua_State* s, unsigned int index);
StructInst* newInstance(lua_State* s, const StructProto* proto, unsigned int arraySize, unsigned int hashSize);
void throwTypeError(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, const HksObject* actual, const char* fmt, ...);
void throwTypeError(lua_State* s, const StructSlot* expected, const HksObject* actual, const char* fmt, ...);

inline unsigned int posIndexToSlotIndex(unsigned int index) { return (unsigned int)(index / sizeof(HksValue) * 7 + index % sizeof(HksValue) - 1); }
inline unsigned __int64 posIndexToTypeOffset(unsigned int index) { return (index & ~(sizeof(HksValue) - 1)) * sizeof(HksValue) + (index & (sizeof(HksValue) - 1)); }
}

class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const { return (const StructProto*)m_slotStorage[1].ptr; }
    unsigned char* getStart() const { return (unsigned char*)m_slotStorage; }
    Metatable* getMetatable() const { return (Metatable*)m_slotStorage[2].ptr; }
    HashTable* getBackTable() const { return m_slotStorage[3].table; }
    HksObjectType getValueTypePosOffset(const unsigned int offset) const
    {
        return (HksObjectType)getStart()[StructUtil::posIndexToTypeOffset(offset)];
    }
    void setValueTypePosOffset(const unsigned int offset, HksObjectType type) { getStart()[StructUtil::posIndexToTypeOffset(offset)] = (unsigned char)type; }
    HksValue getValuePosOffset(const unsigned int offset) const { return m_slotStorage[offset]; }
    HksObject getPosOffset(const unsigned int offset) const;
    HksObject getArrayValue(int k) const;
    unsigned int getArraySize() const;

    template <int barrier>
    void setHksObjectPosOffset(lua_State* s, const unsigned int offset, const HksObject* obj);
    HashTable* ensureBackTableForArrayInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, int index);
    HksObject getValue(const HksObject* key) const;
    HksObject getByString(const HksObject key) const;
    HksObject getNext(HksObject* key) const;
    void struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const;
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
    void insertString(lua_State* s, InternString* key, const HksObject* value);

    HksValue m_slotStorage[2];
};

class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        short m_tailCallDepth;
        short m_numVarargs;
        int m_numExpectedReturns;
    };

    void popRecord(ActivationRecord* record) { m_current = record - 1; }
    void growApiStack(lua_State* s, int extra);
    HksObject* functionReturn(lua_State* s, int numReturnValues, HksObject* results, bool restoreTop, HksClosure*& out_func, const hksInstruction*& out_pc);
    void functionTailCall(lua_State* s, HksObject* function, HksObject* top);
    template <int isLua>
    HksObject* functionCall(lua_State* s, int numReturns, HksObject* function, HksObject* top, const hksInstruction* pc);
    template <int restoreTop>
    HksObject* cFunctionReturn(lua_State* s, int numReturnValues);
    int getCurrentNumVarArgs() const { return m_current->m_numVarargs; }

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

class GarbageCollector
{
public:
    void writeBarrierNewObject(UpValue* _new);
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);

    uint8_t unk00[0x60];
    int m_phase;
    uint8_t unk64[0xec];
};

struct UserData : public ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

class StaticStringCache
{
public:
    HksObject getRegister(int index) { return m_objects[index]; }

    HksObject m_objects[41];
};

struct ProtoList
{
    StructProto** m_protoList;
    unsigned short m_protoSize;
    unsigned short m_protoAllocSize;
};

struct HksGlobal
{
    uint8_t unk000[0x58];
    GarbageCollector m_collector;
    uint8_t unk1a8[0x20];
    HksObject m_registry;
    ProtoList m_protoList;
    uint8_t unk1e8[0x20];
    StaticStringCache m_staticStringCache;
    uint8_t unk498[0x110];
};

struct CallSite;
}

struct lua_State : public hks::ChunkHeader
{
    enum Status
    {
        NEW = 1, RUNNING = 2, YIELDED = 3, DEAD_ERROR = 4
    };

    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
};

int hksi_luaL_error(lua_State* s, const char* fmt, ...);
const char* hksi_lua_typename(lua_State* s, int type);
void hksi_lua_concat(lua_State* s, int n);

namespace ktl {
template <class T>
inline T kmin(const T a, const T b) { return a < b ? a : b; }
template <class T>
inline T kmin(const T a, const T b, const T c) { return kmin(kmin(a, b), c); }
}

// Values cross these helpers by value: a register copy of an object, or the object made from one.
inline HksObject MakeRegister(const HksObject object) { return object; }
inline HksObject MakeObject(const HksObject reg) { return reg; }
inline HksObject MakeRegister(const HksObjectType type, const HksValue value)
{
    HksObject reg;
    reg.t = type & 0xf;
    reg.v = value;
    return reg;
}
inline HksObjectType RegType(const HksObject reg) { return (HksObjectType)(reg.t & 0xf); }
inline void* RegPointer(const HksObject reg) { return reg.v.ptr; }
inline hks::HashTable* RegTable(const HksObject reg) { return (hks::HashTable*)RegPointer(reg); }
inline hks::StructInst* RegStruct(const HksObject reg) { return (hks::StructInst*)RegPointer(reg); }
inline hks::UserData* RegUserdata(const HksObject reg) { return (hks::UserData*)RegPointer(reg); }
inline hks::InternString* RegString(const HksObject reg) { return (hks::InternString*)RegPointer(reg); }
inline void hks_obj_newnil(HksObject* ret) { ret->t = TNIL; }
inline void hks_obj_newnumber(float n, HksObject* ret)
{
    ret->v.number = n;
    ret->t = TNUMBER;
}
inline int hks_obj_toboolean(const HksObject* obj)
{
    HksObjectType type = (HksObjectType)(obj->t & 0xf);
    if (type == TNIL || (type == TBOOLEAN && obj->v.boolean == 0))
        return 0;
    return 1;
}

namespace hks {
inline bool string_equal(const HksObject a, const HksObject b)
{
    return (a.t & 0xf) == (b.t & 0xf) && a.v.str == b.v.str;
}
inline HksObject* R_A(unsigned int inst, HksObject* fp) { return fp + ((unsigned short)inst & 0xff); }
inline HksObject* R_B(unsigned int inst, HksObject* fp) { return fp + ((inst >> 17) & 0xff); }
inline HksObject* R_C(unsigned int inst, HksObject* fp) { return fp + ((inst >> 8) & 0xff); }
inline const HksObject* K_BX(unsigned int inst, const HksObject* consts) { return consts + ((inst >> 8) & 0x1ffff); }
// Q14: the named steps of RK_B and RK_C are kept for the bytes (the PDB lists no locals here); written as one expression 3574 of 13068 bytes differ.
inline const HksObject* RK_B(unsigned int inst, const HksObject* consts, HksObject* fp)
{
    const int index = (inst >> 17) & 0x1ff;
    const bool isConstant = index >= 256;
    const unsigned int constantIndex = index & 0xff;
    const int registerIndex = index;
    const HksObject* object = isConstant ? &consts[constantIndex] : &fp[registerIndex];
    return object;
}
inline const HksObject* RK_C(unsigned int inst, const HksObject* consts, HksObject* fp)
{
    const int index = (inst >> 8) & 0x1ff;
    const bool isConstant = index >= 256;
    const unsigned int constantIndex = index & 0xff;
    const int registerIndex = index;
    const HksObject* object = isConstant ? &consts[constantIndex] : &fp[registerIndex];
    return object;
}

extern HksObject hkbInternal_hks_NilValue; // src: PDB 1.10.155 hkbInternal::hks::NilValue
inline HksObject StructInst::getArrayValue(int k) const
{
    if (getBackTable())
        return getBackTable()->getArrayValue(k);
    return hkbInternal_hks_NilValue;
}
inline unsigned int StructInst::getArraySize() const
{
    return getBackTable() ? getBackTable()->contiguousArraySize() : 0;
}
inline HksObject StructInst::getPosOffset(const unsigned int offset) const
{
    return MakeRegister(getValueTypePosOffset(offset), getValuePosOffset(offset));
}

inline HksObject*& S_API_STACK_TOP(lua_State* s) { return s->m_apistack.top; }
inline HksObject*& S_API_STACK_BASE(lua_State* s) { return s->m_apistack.base; }
inline HksObject S_API_STACK_POP(lua_State* s)
{
    HksObject obj = *(S_API_STACK_TOP(s) - 1);
    --S_API_STACK_TOP(s);
    return obj;
}
inline void S_API_STACK_PUSH(lua_State* s, const HksObject& obj1, const HksObject& obj2, const HksObject& obj3)
{
    HksObject* top = S_API_STACK_TOP(s);
    HksObject o1 = obj1;
    HksObject o2 = obj2;
    HksObject o3 = obj3;
    top[0] = o1;
    top[1] = o2;
    top[2] = o3;
    S_API_STACK_TOP(s) = top + 3;
}
inline bool stateCheckStack(lua_State* s, int extra) { return s->m_apistack.top + extra > s->m_apistack.alloc_top; }

HksObject gettable_event_outofline_table(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_outofline_struct(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_outofline_other(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_table(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_struct(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_other(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_tail(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, const HksObject h, unsigned int counter);
void settable_event_outofline(lua_State* s, const HksObject table, const HksObject* key, const HksObject* value, const hksInstruction* PC, unsigned int counter);
void settable_event_outofline_string(lua_State* s, const HksObject table, InternString* key, const HksObject* value, const hksInstruction* PC, unsigned int counter);

// Q14: forced inline, as the game inlines it at every call here; left to the compiler 10833 of 13068 bytes differ.
__forceinline HksObject gettable_event(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        {
            HksObject v = RegTable(table)->getValue(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_outofline_table(s, table, key, PC, counter);
    }
    else if (RegType(table) == TSTRUCT)
    {
        {
            HksObject v = RegStruct(table)->getValue(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_outofline_struct(s, table, key, PC, counter);
    }
    return gettable_event_outofline_other(s, table, key, PC, counter);
}

// Q14: forced inline, as the game inlines it at every call here; left to the compiler 11582 of 13068 bytes differ.
__forceinline HksObject gettable_event_string(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        {
            HksObject v = RegTable(table)->getByString(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_string_outofline_table(s, table, key, PC, counter);
    }
    else if (RegType(table) == TSTRUCT)
    {
        {
            HksObject v = RegStruct(table)->getByString(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_string_outofline_struct(s, table, key, PC, counter);
    }
    return gettable_event_string_outofline_other(s, table, key, PC, counter);
}

inline void settable_event(lua_State* s, const HksObject table, const HksObject* key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        HashTable* t = RegTable(table);
        if (!t->m_meta)
        {
            t->tableInsert(s, key, value);
            return;
        }
    }
    else if (RegType(table) == TSTRUCT)
    {
        StructInst* st = RegStruct(table);
        if (!st->getMetatable())
        {
            st->insert(s, key, value);
            return;
        }
    }
    settable_event_outofline(s, table, key, value, PC, counter);
}

inline void settable_event_string(lua_State* s, const HksObject table, InternString* key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        HashTable* t = RegTable(table);
        if (!t->m_meta)
        {
            t->insertString(s, key, value);
            return;
        }
    }
    else if (RegType(table) == TSTRUCT)
    {
        StructInst* st = RegStruct(table);
        if (!st->getMetatable())
        {
            st->insertString(s, key, value);
            return;
        }
    }
    settable_event_outofline_string(s, table, key, value, PC, counter);
}

int stringToNumber(const char* str, unsigned __int64 length, float& result);
inline int tonumber(const HksObject* o, float* dd)
{
    HksObjectType type = (HksObjectType)(o->t & 0xf);
    if (type == TNUMBER)
    {
        *dd = o->v.number;
        return 0;
    }
    if (type == TSTRING)
    {
        float temp;
        if (stringToNumber(o->v.str->getData(), o->v.str->getLength(), temp))
        {
            *dd = temp;
            return 0;
        }
    }
    return 1;
}

inline int equalTObject(const HksObject* o1, const HksObject* o2)
{
    HksObjectType type = (HksObjectType)(o1->t & 0xf);
    if (type != (o2->t & 0xf))
        return 0;
    switch (type)
    {
    case TNIL:
        return 1;
    case TBOOLEAN:
        return o1->v.boolean == o2->v.boolean;
    case TNUMBER:
        return o1->v.number == o2->v.number;
    default:
        return o1->v.ptr == o2->v.ptr;
    }
}

inline void GC_WRITE_BARRIER(GarbageCollector& gc, const ChunkHeader* to, const HksObject* from)
{
    if (gc.m_phase == 1)
        gc.writeBarrier(to, from);
}
inline void GarbageCollector::writeBarrierNewObject(UpValue* _new)
{
    if (m_phase == 1)
        _new->setBlack();
}

// Q14: forced inline, as the game inlines it at every call here; left to the compiler 2484 of 13068 bytes differ.
__forceinline int callCFunction(lua_State* s, const cclosure* cc)
{
    int (*const function)(lua_State*) = cc->m_function;
    if (++s->m_numberOfCCalls > 128)
        hksi_luaL_error(s, "C stack overflow: too many (%d) nested C function calls.\n", 128);
    int n = function(s);
    --s->m_numberOfCCalls;
    return n;
}

struct OpcodeAdd { static const char* name; static const Metamethod metamethod = M_ADD; static float go(float a, float b) { return a + b; } };
struct OpcodeSub { static const char* name; static const Metamethod metamethod = M_SUB; static float go(float a, float b) { return a - b; } };
struct OpcodeMul { static const char* name; static const Metamethod metamethod = M_MUL; static float go(float a, float b) { return a * b; } };
struct OpcodeDiv { static const char* name; static const Metamethod metamethod = M_DIV; static float go(float a, float b) { return a / b; } };
struct OpcodeMod { static const char* name; static const Metamethod metamethod = M_MOD; static float go(float a, float b) { return a - floorf(a / b) * b; } };
struct OpcodePow { static const char* name; static const Metamethod metamethod = M_POW; static float go(float a, float b) { return powf(a, b); } };
struct OpcodeUnm { static const char* name; static const Metamethod metamethod = M_UNM; static float go(float a, float) { return -a; } };

inline HksObject* CallStack::functionReturn(lua_State* s, int numReturnValues, HksObject* results, bool restoreTop, HksClosure*& out_func, const hksInstruction*& out_pc)
{
    ActivationRecord* record = m_current;
    unsigned int numExpected = record->m_numExpectedReturns;
    unsigned int numReturns = ktl::kmin<unsigned int>((unsigned int)(s->m_apistack.top - results), numReturnValues, numExpected);
    HksObject* destination = s->m_apistack.base - (record->m_numVarargs + 1);
    for (unsigned int i = 0; i < numReturns; ++i)
        destination[i] = results[i];
    HksObject* base = record->m_base;
    HksClosure* func = 0;
    if (restoreTop)
        func = base[-1].v.closure;
    HksObject* top;
    if (numExpected != -1)
    {
        if (restoreTop)
            top = base + func->m_cache.m_numRegisters + record->m_numVarargs;
        else
            top = destination + numExpected;
        for (HksObject* result = destination + numReturns; result < top; ++result)
            hks_obj_newnil(result);
    }
    else
        top = destination + numReturns;
    out_func = func;
    out_pc = record->m_returnAddress;
    s->m_apistack.base = base;
    s->m_apistack.top = top;
    popRecord(record);
    return base;
}

inline UpValue* closureGetUpValue(const HksClosure* closure, int n) { return closure->m_upvalues[n]; }
inline void closureSetUpValue(HksClosure* closure, int n, UpValue* upval) { closure->m_upvalues[n] = upval; }

// src: PDB 1.10.155 hkbInternal::hks::floatingpointbyte2uint
static unsigned int hkbInternal_hks_floatingpointbyte2uint(unsigned char input)
{
    if ((input & 0xf8) == 0)
        return input & 7;
    return ((input & 7) + 8) * (1 << ((input >> 3) - 1));
}

// src: PDB 1.10.155 hkbInternal::hks::STRING_HASH
static unsigned int hkbInternal_hks_STRING_HASH(const unsigned int mask, InternString* str)
{
    unsigned __int64 p = (unsigned __int64)str;
    return (unsigned int)((((p >> 3) ^ p) >> 5 ^ p) & mask);
}

HksObject HashTable::getByString(const HksObject key) const
{
    if (Node* hashPart = getHashPart())
    {
        const Node* node = &hashPart[hkbInternal_hks_STRING_HASH(getMask(), RegString(key))];
        do
        {
            if (string_equal(node->get_key(), key))
                return node->get_value();
            node = getNextNodeInChain(node);
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m);

const StructProto* StructUtil::findProto(lua_State* s, unsigned int index)
{
    return s->m_global->m_protoList.m_protoList[index - 1];
}

inline Metatable* Metatable::make(const HksObject* obj)
{
    const int type = obj->t & 0xf;
    if (type == TNIL)
        return 0;
    if (type == TSTRUCT)
        return (Metatable*)((unsigned __int64)obj->v.tstruct | 1);
    return (Metatable*)obj->v.table;
}

// Q14: forced inline, as the game has it inlined in hkbInternal_hks_getBinaryHandler; left to the compiler that function is 111 bytes instead of 257.
__forceinline Metatable* getmetatable(lua_State* s, const HksObject* object)
{
    const int type = RegType(*object);
    switch (type)
    {
    case TTABLE:
        return RegTable(*object)->m_meta;
    case TSTRUCT:
        return RegStruct(*object)->getMetatable();
    case TUSERDATA:
        return RegUserdata(*object)->m_meta;
    default:
    {
        HksObject meta;
        meta = s->m_global->m_registry.v.table->getByString(s->m_global->m_staticStringCache.getRegister(type + 27));
        return Metatable::make(&meta);
    }
    }
}

// src: PDB 1.10.155 hkbInternal::hks::getBinaryHandler
static HksObject hkbInternal_hks_getBinaryHandler(lua_State* s, const HksObject* op, Metamethod event)
{
    Metatable* meta = getmetatable(s, op);
    if (!meta)
        return hkbInternal_hks_NilValue;
    return HKS_METATABLE_GET(s, meta, event);
}

HksObject getcomphandler(lua_State* s, const HksObject* op1, const HksObject* op2, Metamethod event)
{
    if ((op1->t & 0xf) != (op2->t & 0xf))
        return hkbInternal_hks_NilValue;
    const HksObject handler1 = hkbInternal_hks_getBinaryHandler(s, op1, event);
    if (RegType(handler1) == TNIL)
        return hkbInternal_hks_NilValue;
    const HksObject handler2 = hkbInternal_hks_getBinaryHandler(s, op2, event);
    if (RegType(handler2) == TNIL || ((handler1.t ^ handler2.t) & 0xf) != 0 || handler1.v.native != handler2.v.native)
        return hkbInternal_hks_NilValue;
    return handler1;
}
}
}

// Operand fields of an instruction word.
#define GET_OPCODE(insn) ((unsigned short)((insn) >> 25) & 0x7fu)
#define GET_OPERAND_A(insn) ((unsigned short)(insn) & 0xff)
#define GET_OPERAND_B(insn) ((insn) >> 17 & 0xff)
#define GET_OPERAND_C(insn) ((insn) >> 8 & 0xff)
#define GET_OPERAND_BX(insn) ((insn) >> 8 & 0x1ffff)
#define GET_OPERAND_SBX(insn) ((int)GET_OPERAND_BX(insn) - 0xffff)

void hkbLuaInterpreterCheck(hkbInternal::lua_State* s);

namespace hkbInternal {
int vm_intern_inext(lua_State* s);
int vm_intern_next(lua_State* s);
int hks_next_placeholder(lua_State* s); // src: PDB 1.10.155 hkbInternal::hks_next_placeholder
void hksi_lua_settop(lua_State* s, int index); // src: PDB 1.10.155 hkbInternal::hksi_lua_settop

namespace hks {
void callBinaryHandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op, const hksInstruction* pc);
template <class Op>
HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC)
{
    float a;
    float b;
    if (tonumber(&left, &a) == 0 && tonumber(&right, &b) == 0)
    {
        HksObject result;
        hks_obj_newnumber(Op::go(a, b), &result);
        return result;
    }
    if (stateCheckStack(s, 3))
        s->m_callStack.growApiStack(s, 3);
    callBinaryHandler(s, &left, &right, Op::metamethod, Op::name, PC);
    return S_API_STACK_POP(s);
}
HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* arg_end);
void closePendingUpvalues(lua_State* s, HksObject* lfp);
int compareString(InternString* o1, InternString* o2);
HksObject getrelhandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op);
HksObject getcomphandler(lua_State* s, const HksObject* op1, const HksObject* op2, Metamethod event);
void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* pc);
HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* globals);
void* getMemoryNoSweep(lua_State* s, unsigned __int64 size, AllocTypes allocType);
}
}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// src: PDB 1.10.155 hkbInternal::hks::execute<1>, the interpreter loop
int hkbInternal_hks_execute_1(lua_State* s, const hksInstruction* init_pc, int call_depth)
{
    hkbLuaInterpreterCheck(s);

    HksObject* base = S_API_STACK_BASE(s);
    HksClosure* closure = base[-1].v.closure;
    const HksObject* consts = closure->m_cache.consts;
    HksObject* call_top = 0;
    HksObject* tailcall_top = 0;
    HksObject* cache;
    const hksInstruction* pc = init_pc;

    HksObject R1 = MakeRegister(hkbInternal_hks_NilValue);
    for (;;)
    {
        unsigned int insn = pc->code;
        ++pc;
        HksObject* ra = R_A(insn, base);
        switch (GET_OPCODE(insn))
        {
        case HKS_OPCODE_GETFIELD:
            R1 = MakeRegister(*R_B(insn, base));
        case HKS_OPCODE_GETFIELD_R1:
        {
            int c = GET_OPERAND_C(insn);
            const HksObject result = MakeRegister(gettable_event_string(s, R1, MakeRegister(consts[c]), pc, 0x20));
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            R1 = result;
            pc += 2;
            break;
        }
        case HKS_OPCODE_GETFIELD_MM:
        {
            const HksObject object = MakeRegister(*R_B(insn, base));
            int c = GET_OPERAND_C(insn);
            const HksObject result = MakeRegister(gettable_event_string(s, object, MakeRegister(consts[c]), pc, 0x20));
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            R1 = result;
            pc += 2;
            break;
        }
        case HKS_OPCODE_CHECKTYPE:
        {
            unsigned int expected = GET_OPERAND_BX(insn);
            unsigned int actual = ra->t & 0xf;
            if (actual != TNIL && actual != expected)
            {
                StructUtil::throwTypeError(s, (HksObjectType)expected, 0, ra, "Type check failed:");
                break;
            }
            continue;
        }
        case HKS_OPCODE_CHECKTYPES:
        {
            const StructProto* proto = StructUtil::findProto(s, GET_OPERAND_BX(insn));
            unsigned int actual = ra->t & 0xf;
            if (actual != TNIL && (actual != TSTRUCT || ra->v.tstruct->getProto() != proto))
                StructUtil::throwTypeError(s, TSTRUCT, proto, ra, "Type check failed:");
            continue;
        }
        case HKS_OPCODE_GETSLOT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            *ra = inst->getPosOffset(position);
            continue;
        }
        case HKS_OPCODE_SELFSLOT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            ra[1] = *rb;
            *ra = inst->getPosOffset(position);
            continue;
        }
        case HKS_OPCODE_SELFSLOTMT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            ra[1] = *rb;
            const hksInstruction* end = pc + count + 1;
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ++pc;
                if (position != 0 && inst->getValueTypePosOffset(position) != TNIL)
                {
                    *ra = inst->getPosOffset(position);
                    goto selfslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                    goto selfslotmt_nil;
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if ((next.t & 0xf) == TNIL)
                    goto selfslotmt_nil;
                inst = next.v.tstruct;
            }
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                ++pc;
                *ra = inst->getPosOffset(position);
            }
            goto selfslotmt_done;
        selfslotmt_nil:
            hks_obj_newnil(ra);
        selfslotmt_done:
            pc = end;
            continue;
        }
        case HKS_OPCODE_GETTABLE_S:
        case HKS_OPCODE_GETTABLE_N:
        case HKS_OPCODE_GETTABLE:
        {
            const HksObject object = MakeRegister(*R_B(insn, base));
            const HksObject* key = RK_C(insn, consts, base);
            HksObject value = gettable_event(s, object, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = value;
            pc += 2;
            continue;
        }
        case HKS_OPCODE_GETSLOTMT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            const hksInstruction* end = pc + count + 1;
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ++pc;
                if (position != 0 && inst->getValueTypePosOffset(position) != TNIL)
                {
                    *ra = inst->getPosOffset(position);
                    goto getslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                    goto getslotmt_nil;
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if ((next.t & 0xf) == TNIL)
                    goto getslotmt_nil;
                inst = next.v.tstruct;
            }
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                ++pc;
                *ra = inst->getPosOffset(position);
            }
            goto getslotmt_done;
        getslotmt_nil:
            hks_obj_newnil(ra);
        getslotmt_done:
            pc = end;
            continue;
        }
        case HKS_OPCODE_SETSLOTMT:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = (insn >> 17) & 0xf;
            const HksObject* value = RK_C(insn, consts, base);
            StructInst* inst = ra->v.tstruct;
            unsigned int expected = (insn >> 21) & 0xf;
            const StructProto* proto = 0;
            if (expected == TSTRUCT)
            {
                proto = StructUtil::findProto(s, GET_OPERAND_BX(pc->code));
                ++pc;
            }
            const hksInstruction* end = pc + count + 1;
            unsigned int actual = value->t & 0xf;
            if (expected != TNIL && actual != TNIL && (expected != actual || (expected == TSTRUCT && value->v.tstruct->getProto() != proto)))
                StructUtil::throwTypeError(s, (HksObjectType)expected, proto, value, "Invalid type on assignment of in instance of '%s': ", inst->getProto()->getName()->getData());
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int slotPosition = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ++pc;
                if (slotPosition != 0 && inst->getValueTypePosOffset(slotPosition) != TNIL)
                {
                    inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                    goto setslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                {
                    if (slotPosition != 0)
                    {
                        inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                        goto setslotmt_done;
                    }
                    hksi_luaL_error(s, "attempt to set a non-existant slot on a structure");
                }
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if ((next.t & 0xf) == TNIL && slotPosition != 0)
                {
                    inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                    goto setslotmt_done;
                }
                if ((next.t & 0xf) == TNIL)
                    hksi_luaL_error(s, "attempt to set a non-existant slot on a structure");
                inst = next.v.tstruct;
            }
            inst->setHksObjectPosOffset<1>(s, GET_OPERAND_A(pc->code), value);
        setslotmt_done:
            pc = end;
            continue;
        }
        case HKS_OPCODE_MOVE:
            R1 = MakeRegister(*R_B(insn, base));
            *ra = MakeObject(R1);
            continue;
        case HKS_OPCODE_ADD:
        case HKS_OPCODE_ADD_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeAdd::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeAdd>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_SUB:
        case HKS_OPCODE_SUB_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeSub::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeSub>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_MUL:
        case HKS_OPCODE_MUL_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeMul::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeMul>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_DIV:
        case HKS_OPCODE_DIV_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeDiv::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeDiv>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_MOD:
        case HKS_OPCODE_MOD_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            float dividend = left->v.number;
            float divisor = right->v.number;
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeMod::go(dividend, divisor), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeMod>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_POW:
        case HKS_OPCODE_POW_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodePow::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodePow>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_UNM:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNUMBER)
            {
                hks_obj_newnumber(OpcodeUnm::go(rb->v.number, 0.0f), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeUnm>(s, *rb, *rb, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_SETSLOTN:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            ra->v.tstruct->setValueTypePosOffset(position, TNIL);
            continue;
        }
        case HKS_OPCODE_SETSLOTS:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = R_C(insn, base);
            unsigned int position = GET_OPERAND_B(insn);
            StructInst* inst = ra->v.tstruct;
            unsigned int protoIndex = GET_OPERAND_BX(pc->code);
            ++pc;
            unsigned int actual = value->t & 0xf;
            if (actual == TNIL || (actual == TSTRUCT && value->v.tstruct->getProto()->getIndex() == protoIndex))
                inst->setHksObjectPosOffset<1>(s, position, value);
            else
            {
                const StructSlot* slot = inst->getProto()->getSlot(StructUtil::posIndexToSlotIndex(position));
                StructUtil::throwTypeError(s, TSTRUCT, StructUtil::findProto(s, slot->getProtoIndex()), value, "Type check failed on assigning to slot '%s' of structure '%s':", slot->getName()->getData(), inst->getProto()->getName()->getData());
            }
            continue;
        }
        case HKS_OPCODE_SETSLOT:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = RK_C(insn, consts, base);
            unsigned int position = GET_OPERAND_B(insn);
            StructInst* inst = ra->v.tstruct;
            unsigned int expected = GET_OPERAND_BX(pc->code);
            ++pc;
            unsigned int actual = value->t & 0xf;
            if (actual == TNIL || actual == expected)
                inst->setHksObjectPosOffset<1>(s, position, value);
            else
            {
                const StructSlot* slot = inst->getProto()->getSlot(StructUtil::posIndexToSlotIndex(position));
                StructUtil::throwTypeError(s, slot, value, "Type check failed on assigning to slot '%s' of structure '%s':", slot->getName()->getData(), inst->getProto()->getName()->getData());
            }
            continue;
        }
        case HKS_OPCODE_SETSLOTI:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = RK_C(insn, consts, base);
            unsigned int position = GET_OPERAND_B(insn);
            ra->v.tstruct->setHksObjectPosOffset<1>(s, position, value);
            continue;
        }
        case HKS_OPCODE_SETFIELD:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_SETFIELD_R1:
        {
            const HksObject* value = RK_C(insn, consts, base);
            int b = GET_OPERAND_B(insn);
            settable_event_string(s, R1, consts[b].v.str, value, pc, 0x20);
            base = S_API_STACK_BASE(s);
            continue;
        }
        case HKS_OPCODE_SETTABLE_S:
        case HKS_OPCODE_SETTABLE_S_BK:
        case HKS_OPCODE_SETTABLE_N:
        case HKS_OPCODE_SETTABLE_N_BK:
        case HKS_OPCODE_SETTABLE:
        case HKS_OPCODE_SETTABLE_BK:
        {
            const HksObject* key = RK_B(insn, consts, base);
            const HksObject* value = RK_C(insn, consts, base);
            settable_event(s, MakeRegister(*ra), key, value, pc, 0x20);
            base = S_API_STACK_BASE(s);
            continue;
        }
        call_ifunction:
        {
            unsigned int nargs = GET_OPERAND_B(insn);
            int nresults = GET_OPERAND_C(insn) - 1;
            HksObject* arg_end;
            if (call_top)
            {
                arg_end = call_top;
                call_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            ++call_depth;
            closure = ra->v.closure;
            base = s->m_callStack.functionCall<1>(s, nresults, ra, arg_end, pc);
            consts = closure->m_cache.consts;
            pc = closure->m_cache.inst;
            continue;
        }
        call_cfunction:
        {
            unsigned int nargs = GET_OPERAND_B(insn);
            int nresults = GET_OPERAND_C(insn) - 1;
            HksObject* arg_end;
            if (call_top)
            {
                arg_end = call_top;
                call_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            const cclosure* cc = ra->v.cClosure;
            s->m_callStack.functionCall<0>(s, nresults, ra, arg_end, pc);
            int n = callCFunction(s, cc);
            if (n < 0)
                return n;
            base = s->m_callStack.cFunctionReturn<1>(s, n);
            continue;
        }
        case HKS_OPCODE_CALL_I:
        case HKS_OPCODE_CALL_I_R1:
        case HKS_OPCODE_CALL_C:
        case HKS_OPCODE_CALL_M:
        case HKS_OPCODE_CALL:
            switch ((HksObjectType)(ra->t & 0xf))
            {
            case TIFUNCTION:
                R1 = MakeRegister(*ra);
                goto call_ifunction;
            case TCFUNCTION:
                goto call_cfunction;
            default:
            {
                unsigned int nargs = GET_OPERAND_B(insn);
                HksObject* arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
                call_top = non_function_call(s, ra, arg_end);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
                int type = ra->t & 0xf;
                if (type == TIFUNCTION)
                {
                    R1 = MakeRegister(*ra);
                    goto call_ifunction;
                }
                if (type == TCFUNCTION)
                    goto call_cfunction;
                hksi_luaL_error(s, "function expected instead of %s", hksi_lua_typename(s, type));
                break;
            }
            }
            continue;
        case HKS_OPCODE_RETURN:
        {
            if (closure->m_mayHaveUpvalues)
                closePendingUpvalues(s, base);
            int nresults = GET_OPERAND_B(insn) - 1;
            if (call_depth > 0)
            {
                --call_depth;
                base = s->m_callStack.functionReturn(s, nresults, ra, true, closure, pc);
                consts = closure->m_cache.consts;
                continue;
            }
            if (nresults != -1)
            {
                S_API_STACK_TOP(s) = R_A(insn, base) + nresults;
                return nresults;
            }
            return (int)(S_API_STACK_TOP(s) - R_A(insn, base));
        }
        case HKS_OPCODE_GETGLOBAL_MEM:
        {
            cache = (HksObject*)K_BX(pc->code, consts);
            if (cache->t == closure->m_env->m_version && cache->v.table == closure->m_env)
            {
                R1 = MakeRegister(cache[1]);
                *ra = MakeObject(R1);
                ++pc;
                continue;
            }
            cache->v.table = 0;
            ++pc;
            goto getglobal_lookup;
        }
        case HKS_OPCODE_GETGLOBAL:
        {
            cache = (HksObject*)K_BX(pc->code, consts);
            ++pc;
        getglobal_lookup:
            const HksObject key = MakeRegister(*K_BX(insn, consts));
            HashTable* env = closure->m_env;
            R1 = env->getByString(key);
            if (RegType(R1) != TNIL)
            {
                cache[0].t = closure->m_env->m_version;
                cache[0].v.table = closure->m_env;
                cache[1] = R1;
                *ra = R1;
                continue;
            }
            cache->v.table = 0;
            Metatable* meta = env->m_meta;
            if (meta)
            {
                const HksObject handler = HKS_METATABLE_GET(s, meta, M_INDEX);
                if (RegType(handler) == TNIL)
                {
                    hks_obj_newnil(ra);
                    continue;
                }
                HksValue table;
                table.table = env;
                const HksObject result = gettable_event_string_outofline_tail(s, MakeRegister(TTABLE, table), key, pc, handler, 0x20);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = result;
                R1 = result;
            }
            else
                hks_obj_newnil(ra);
            continue;
        }
        case HKS_OPCODE_LOADK:
            *ra = *K_BX(insn, consts);
            continue;
        case HKS_OPCODE_LT:
        case HKS_OPCODE_LT_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            const HksObject bv = *left;
            const HksObject cv = *right;
            int expected = GET_OPERAND_A(insn);
            int matches;
            if ((RegType(*left) == TNUMBER) & (RegType(*right) == TNUMBER))
                matches = (left->v.number < right->v.number) == expected;
            else if ((RegType(*left) == TSTRING) & (RegType(*right) == TSTRING))
                matches = (compareString(RegString(*left), RegString(*right)) < 0) == expected;
            else
            {
                const HksObject handler = getrelhandler(s, left, right, M_LT, "<");
                if (stateCheckStack(s, 3))
                    s->m_callStack.growApiStack(s, 3);
                S_API_STACK_PUSH(s, handler, bv, cv);
                vm_call_internal(s, (void*)2, 1, pc);
                base = S_API_STACK_BASE(s);
                const HksObject result = S_API_STACK_POP(s);
                matches = hks_obj_toboolean(&result) == expected;
            }
            if (matches)
            {
                pc += GET_OPERAND_SBX(pc->code) + 1;
            }
            else
            {
                ++pc;
            }
            continue;
        }
        case HKS_OPCODE_JMP:
            pc += GET_OPERAND_SBX(insn);
            continue;
        case HKS_OPCODE_TEST:
            R1 = *ra;
        case HKS_OPCODE_TEST_R1:
        {
            int expected = GET_OPERAND_C(insn);
            if (hks_obj_toboolean(&R1) == expected)
            {
                pc += GET_OPERAND_SBX(pc->code) + 1;
            }
            else
            {
                ++pc;
            }
            continue;
        }
        case HKS_OPCODE_GETUPVAL:
        {
            const HksObject* value = closureGetUpValue(closure, GET_OPERAND_B(insn))->loc;
            *ra = *value;
            R1 = *value;
            continue;
        }
        case HKS_OPCODE_SETUPVAL:
            R1 = *ra;
        case HKS_OPCODE_SETUPVAL_R1:
        {
            UpValue* uv = closureGetUpValue(closure, GET_OPERAND_B(insn));
            *uv->loc = R1;
            GC_WRITE_BARRIER(s->m_global->m_collector, uv, uv->loc);
            continue;
        }
        case HKS_OPCODE_EQ:
        case HKS_OPCODE_EQ_BK:
        {
            const HksObject bv = *RK_B(insn, consts, base);
            const HksObject cv = *RK_C(insn, consts, base);
            int expected = GET_OPERAND_A(insn);
            int equal = 0;
            unsigned int bt = bv.t & 0xf;
            if (equalTObject(&bv, &cv))
                equal = 1;
            else if (bt == (cv.t & 0xf))
            {
                switch (bt)
                {
                case TTABLE:
                case TUSERDATA:
                case TSTRUCT:
                {
                    const HksObject handler = getcomphandler(s, &bv, &cv, M_EQ);
                    if (RegType(handler) != TNIL)
                    {
                        if (stateCheckStack(s, 3))
                            s->m_callStack.growApiStack(s, 3);
                        S_API_STACK_PUSH(s, handler, bv, cv);
                        vm_call_internal(s, (void*)2, 1, pc);
                        base = S_API_STACK_BASE(s);
                        const HksObject result = S_API_STACK_POP(s);
                        equal = hks_obj_toboolean(&result);
                    }
                }
                }
            }
            if (equal == expected)
            {
                pc += GET_OPERAND_SBX(pc->code) + 1;
            }
            else
            {
                ++pc;
            }
            continue;
        }
        case HKS_OPCODE_TFORLOOP:
        {
            int nresults = GET_OPERAND_C(insn);
            HksObject* control;
            if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == vm_intern_inext)
            {
                int index = (int)ra[2].v.number + 1;
                HksObject res;
                if ((ra[1].t & 0xf) == TTABLE)
                    res = ra[1].v.table->getArrayValue(index);
                else
                    res = ra[1].v.tstruct->getArrayValue(index);
                ra[4] = res;
                if ((res.t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[2]);
                else
                    ra[2].v.number += 1.0f;
                control = &ra[3];
                *control = ra[2];
            }
            else if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == vm_intern_next)
            {
                HksObject value;
                if ((ra[1].t & 0xf) == TTABLE)
                    value = ra[1].v.table->getNext(&ra[2]);
                else
                    value = ra[1].v.tstruct->getNext(&ra[2]);
                if ((value.t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[2]);
                control = &ra[3];
                ra[3] = ra[2];
                ra[4] = value;
            }
            else if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == hks_next_placeholder)
            {
                control = &ra[3];
                if ((ra[1].t & 0xf) == TTABLE)
                    ra[1].v.table->hksNext(ra[2], ra[3], ra[4]);
                else
                    ra[1].v.tstruct->struct_next_implementation(ra[2], ra[3], ra[4]);
                if ((ra[2].t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[3]);
            }
            else
            {
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    ra = R_A(insn, S_API_STACK_BASE(s));
                }
                S_API_STACK_PUSH(s, ra[0], ra[1], ra[2]);
                vm_call_internal(s, (void*)2, nresults, pc);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
                for (int i = nresults - 1; i >= 0; --i)
                    ra[3 + i] = S_API_STACK_POP(s);
                control = &ra[3];
                ra[2] = *control;
            }
            if ((control->t & 0xf) != TNIL)
            {
                pc += GET_OPERAND_SBX(pc->code) + 1;
            }
            else
            {
                ++pc;
            }
            continue;
        }
        case HKS_OPCODE_FORPREP:
        {
            float init = 0.0f;
            float limit = 0.0f;
            float step = 0.0f;
            if (tonumber(&ra[0], &init) || tonumber(&ra[1], &limit) || tonumber(&ra[2], &step))
                hksi_luaL_error(s, "number expected for loop variables");
            float count = (limit - init) / step;
            if (count < 0.0f)
                count = -1.0f;
            if (1073741824.0f - count < 0.0f)
                count = -1.0f;
            ra[1].t = TLIGHTUSERDATA;
            ra[2].t = TNUMBER;
            ra[1].v.ptr = (void*)(__int64)((int)count + 1);
            ra[2].v.number = step;
            hks_obj_newnumber(init - step, &ra[0]);
            hks_obj_newnumber(init, &ra[3]);
            pc += GET_OPERAND_SBX(insn);
            insn = pc->code;
            ++pc;
            ra = R_A(insn, base);
        }
        case HKS_OPCODE_FORLOOP:
        {
            int count = ra[1].v.native;
            float next = ra[2].v.number + ra[0].v.number;
            if (count > 0)
            {
                --count;
                HksValue* value = &ra[1].v;
                value->ptr = (void*)(__int64)count;
                pc += GET_OPERAND_SBX(insn);
                hks_obj_newnumber(next, &ra[0]);
                hks_obj_newnumber(next, &ra[3]);
            }
            continue;
        }
        case HKS_OPCODE_LOADBOOL:
        {
            HksValue* value = &ra->v;
            value->boolean = GET_OPERAND_B(insn);
            ra->t = TBOOLEAN;
            int skipped = GET_OPERAND_C(insn);
            pc += skipped;
            continue;
        }
        case HKS_OPCODE_LE:
        case HKS_OPCODE_LE_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            int expected = GET_OPERAND_A(insn);
            int matches;
            if ((RegType(*left) == TNUMBER) & (RegType(*right) == TNUMBER))
                matches = (left->v.number <= right->v.number) == expected;
            else if ((RegType(*left) == TSTRING) & (RegType(*right) == TSTRING))
                matches = (compareString(RegString(*left), RegString(*right)) <= 0) == expected;
            else
            {
                const HksObject handler = getcomphandler(s, left, right, M_LE);
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    base = S_API_STACK_BASE(s);
                    left = RK_B(insn, consts, base);
                    right = RK_C(insn, consts, base);
                }
                if ((handler.t & 0xf) != TNIL)
                {
                    S_API_STACK_PUSH(s, handler, *left, *right);
                    vm_call_internal(s, (void*)2, 1, pc);
                    base = S_API_STACK_BASE(s);
                    const HksObject result = S_API_STACK_POP(s);
                    matches = hks_obj_toboolean(&result) == expected;
                }
                else
                {
                    const HksObject lessHandler = getrelhandler(s, left, right, M_LT, "<");
                    base = S_API_STACK_BASE(s);
                    left = RK_B(insn, consts, base);
                    right = RK_C(insn, consts, base);
                    S_API_STACK_PUSH(s, lessHandler, *right, *left);
                    vm_call_internal(s, (void*)2, 1, pc);
                    base = S_API_STACK_BASE(s);
                    const HksObject result = S_API_STACK_POP(s);
                    matches = !hks_obj_toboolean(&result) == expected;
                }
            }
            if (matches)
            {
                pc += GET_OPERAND_SBX(pc->code) + 1;
            }
            else
            {
                ++pc;
            }
            continue;
        }
        case HKS_OPCODE_NEWTABLE:
        {
            HksValue value;
            value.table = HashTable::Create(s, hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_B(insn)), hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_C(insn)));
            HksValue* target = &ra->v;
            *target = value;
            ra->t = TTABLE;
            R1 = MakeRegister(TTABLE, value);
            continue;
        }
        case HKS_OPCODE_NEWSTRUCT:
        {
            unsigned int protoIndex = GET_OPERAND_BX(pc->code);
            ++pc;
            const StructProto* proto = StructUtil::findProto(s, protoIndex);
            HksValue value;
            value.tstruct = StructUtil::newInstance(s, proto, hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_B(insn)), hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_C(insn)));
            HksValue* target = &ra->v;
            *target = value;
            ra->t = TSTRUCT;
            R1 = MakeRegister(TSTRUCT, value);
            continue;
        }
        case HKS_OPCODE_SELF:
        {
            const HksObject* rb = R_B(insn, base);
            const HksObject object = MakeRegister(*rb);
            const HksObject key = MakeRegister(*RK_C(insn, consts, base));
            ra[1] = MakeObject(*rb);
            const HksObject result = gettable_event_string(s, object, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            R1 = MakeRegister(result);
            continue;
        }
        case HKS_OPCODE_NOT:
            R1 = *R_B(insn, base);
        case HKS_OPCODE_NOT_R1:
        {
            HksValue* value = &ra->v;
            value->boolean = !hks_obj_toboolean(&R1);
            ra->t = TBOOLEAN;
            continue;
        }
        case HKS_OPCODE_LEN:
        {
            const HksObject* rb = R_B(insn, base);
            switch ((HksObjectType)(rb->t & 0xf))
            {
            case TTABLE:
                hks_obj_newnumber((float)rb->v.table->contiguousArraySize(), ra);
                continue;
            case TSTRUCT:
                hks_obj_newnumber((float)rb->v.tstruct->getArraySize(), ra);
                continue;
            case TSTRING:
                hks_obj_newnumber((float)(int)rb->v.str->getLength(), ra);
                continue;
            default:
            {
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    rb = R_B(insn, S_API_STACK_BASE(s));
                }
                HksObject nilValue = hkbInternal_hks_NilValue;
                callBinaryHandler(s, rb, &nilValue, M_LEN, "#", pc);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = S_API_STACK_POP(s);
                continue;
            }
            }
        }
        tailcall_ifunction:
        {
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end;
            if (tailcall_top)
            {
                arg_end = tailcall_top;
                tailcall_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            if (closure->m_mayHaveUpvalues)
                closePendingUpvalues(s, base);
            closure = ra->v.closure;
            s->m_callStack.functionTailCall(s, ra, arg_end);
            consts = closure->m_cache.consts;
            pc = closure->m_cache.inst;
            base = S_API_STACK_BASE(s);
            continue;
        }
        tailcall_cfunction:
        {
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end;
            if (tailcall_top)
            {
                arg_end = tailcall_top;
                tailcall_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            const cclosure* cc = ra->v.cClosure;
            s->m_callStack.functionCall<0>(s, -1, ra, arg_end, pc);
            int n = callCFunction(s, cc);
            if (n < 0)
                return n;
            base = s->m_callStack.cFunctionReturn<1>(s, n);
            continue;
        }
        case HKS_OPCODE_TAILCALL_I:
        case HKS_OPCODE_TAILCALL_I_R1:
        case HKS_OPCODE_TAILCALL_C:
        case HKS_OPCODE_TAILCALL_M:
        case HKS_OPCODE_TAILCALL:
            switch ((HksObjectType)(ra->t & 0xf))
            {
            case TIFUNCTION:
                R1 = *ra;
                goto tailcall_ifunction;
            case TCFUNCTION:
                goto tailcall_cfunction;
            default:
            {
                unsigned int nargs = GET_OPERAND_B(insn);
                HksObject* arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
                tailcall_top = non_function_call(s, ra, arg_end);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
                int type = ra->t & 0xf;
                if (type == TIFUNCTION)
                {
                    R1 = *ra;
                    goto tailcall_ifunction;
                }
                if (type == TCFUNCTION)
                    goto tailcall_cfunction;
                hksi_luaL_error(s, "function expected instead of %s", hksi_lua_typename(s, type));
                break;
            }
            }
            continue;
        case HKS_OPCODE_SETLIST:
        {
            int n = GET_OPERAND_B(insn);
            int block = (insn >> 8) & 0x1ff;
            HashTable* table;
            if ((ra->t & 0xf) == TTABLE)
                table = ra->v.table;
            else
                table = ra->v.tstruct->ensureBackTableForArrayInsert(s, 0, 0, 0);
            if (block == 0)
            {
                block = GET_OPERAND_BX(pc->code);
                ++pc;
            }
            int first = (block - 1) * 50;
            if (n == 0)
            {
                n = (int)(S_API_STACK_TOP(s) - (ra + 1));
                table->setArraySize(s, first + n);
            }
            table->arrayInserts(s, first + 1, first + n, ra + 1);
            hksi_lua_settop(s, closure->m_cache.m_numRegisters);
            continue;
        }
        case HKS_OPCODE_LOADNIL:
        {
            HksObject* last = R_B(insn, base);
            for (; ra <= last; ++ra)
                hks_obj_newnil(ra);
            continue;
        }
        case HKS_OPCODE_SETGLOBAL:
        {
            const HksObject* key = K_BX(insn, consts);
            HksValue value;
            value.table = closure->m_env;
            settable_event_string(s, MakeRegister(TTABLE, value), key->v.str, ra, pc, 0x20);
            base = S_API_STACK_BASE(s);
            continue;
        }
        case HKS_OPCODE_TESTSET:
        {
            const HksObject* rb = R_B(insn, base);
            int expected = GET_OPERAND_C(insn);
            if (hks_obj_toboolean(rb) == expected)
            {
                *ra = *rb;
                pc += GET_OPERAND_SBX(pc->code) + 1;
            }
            else
            {
                ++pc;
            }
            continue;
        }
        case HKS_OPCODE_CONCAT:
        {
            unsigned int a = GET_OPERAND_A(insn);
            int first = GET_OPERAND_B(insn);
            int last = GET_OPERAND_C(insn);
            int n = last - first + 1;
            if (stateCheckStack(s, n))
            {
                s->m_callStack.growApiStack(s, n);
                base = S_API_STACK_BASE(s);
            }
            memcpy(S_API_STACK_TOP(s), base + first, n * sizeof(HksObject));
            S_API_STACK_TOP(s) += n;
            hksi_lua_concat(s, n);
            base = S_API_STACK_BASE(s);
            base[a] = S_API_STACK_POP(s);
            continue;
        }
        case HKS_OPCODE_CLOSE:
            closePendingUpvalues(s, ra);
            continue;
        case HKS_OPCODE_CLOSURE:
        {
            int index = GET_OPERAND_BX(insn);
            HksClosure* created = createHksClosure(s, closure->m_method->children.data[index], closure->m_env);
            ra->t = TIFUNCTION;
            ra->v.closure = created;
            for (unsigned int i = 0; i < created->m_method->num_upvals; ++i)
                closureSetUpValue(created, i, 0);
            for (unsigned int i = 0; i < created->m_method->num_upvals; ++i)
            {
                unsigned int capture = pc->code;
                ++pc;
                int source = GET_OPERAND_BX(capture);
                UpValue* uv;
                if (GET_OPERAND_A(capture) == 1)
                {
                    for (uv = s->pending; uv; uv = uv->m_next)
                    {
                        if (uv->loc == base + source)
                            break;
                    }
                    if (!uv)
                    {
                        closure->m_mayHaveUpvalues = 1;
                        uv = (UpValue*)getMemoryNoSweep(s, sizeof(UpValue), Alloc_Upvalue);
                        memset(&uv->m_storage, 0, sizeof(UpValue) - sizeof(ChunkHeader));
                        uv->loc = base + source;
                        uv->m_next = s->pending;
                        s->m_global->m_collector.writeBarrierNewObject(uv);
                        s->pending = uv;
                    }
                }
                else
                    uv = closureGetUpValue(closure, source);
                GC_WRITE_BARRIER(s->m_global->m_collector, created, uv->loc);
                closureSetUpValue(created, i, uv);
            }
            continue;
        }
        case HKS_OPCODE_VARARG:
        {
            unsigned int count = GET_OPERAND_B(insn);
            unsigned int available = s->m_callStack.getCurrentNumVarArgs();
            unsigned int copied = ktl::kmin<unsigned int>(available, count - 1);
            int needed = (int)(ra + copied - S_API_STACK_TOP(s));
            if (needed > 0 && stateCheckStack(s, needed))
            {
                s->m_callStack.growApiStack(s, needed);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
            }
            const HksObject* source = base - available - 1;
            HksObject* destination = ra;
            for (unsigned int i = 0; i < copied; ++i)
                *destination++ = *source++;
            for (__int64 i = (int)copied; i < (int)count; ++i)
                hks_obj_newnil(&ra[i]);
            if (count == 0)
                S_API_STACK_TOP(s) = ra + copied;
            continue;
        }
        }
    }
}
}   // namespace ns_hkbInternal_hks_execute_1
#pragma pop_macro("GET_OPCODE")
#pragma pop_macro("GET_OPERAND_A")
#pragma pop_macro("GET_OPERAND_B")
#pragma pop_macro("GET_OPERAND_BX")
#pragma pop_macro("GET_OPERAND_C")
#pragma pop_macro("GET_OPERAND_SBX")

// @f4 0x142c0f310  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:347
#pragma push_macro("ADVANCE_INSTRUCTION_POINTER")
#pragma push_macro("CHECK_INSTRUCTION_POINTER")
#pragma push_macro("GET_OPCODE")
#pragma push_macro("GET_OPERAND_CK")
namespace ns_hkbInternal_hks_execute_2 {
struct lua_Debug;

// src: PDB 1.10.155 (class, struct, union, enumeration, member, method, parameter and layout names of the stand-in types)
namespace hkbInternal {

struct lua_State;
struct HksObject;

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct hksInstruction
{
    unsigned int code;
};

namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
class StructInst;
class StructProto;
class InternString;
struct Method;
struct Metatable;
class UpValue;
}

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    int t;
    HksValue v;
};

namespace hks {

enum Opcode
{
    HKS_OPCODE_GETFIELD = 0,
    HKS_OPCODE_TEST = 1,
    HKS_OPCODE_CALL_I = 2,
    HKS_OPCODE_CALL_C = 3,
    HKS_OPCODE_EQ = 4,
    HKS_OPCODE_EQ_BK = 5,
    HKS_OPCODE_GETGLOBAL = 6,
    HKS_OPCODE_MOVE = 7,
    HKS_OPCODE_SELF = 8,
    HKS_OPCODE_RETURN = 9,
    HKS_OPCODE_GETTABLE_S = 10,
    HKS_OPCODE_GETTABLE_N = 11,
    HKS_OPCODE_GETTABLE = 12,
    HKS_OPCODE_LOADBOOL = 13,
    HKS_OPCODE_TFORLOOP = 14,
    HKS_OPCODE_SETFIELD = 15,
    HKS_OPCODE_SETTABLE_S = 16,
    HKS_OPCODE_SETTABLE_S_BK = 17,
    HKS_OPCODE_SETTABLE_N = 18,
    HKS_OPCODE_SETTABLE_N_BK = 19,
    HKS_OPCODE_SETTABLE = 20,
    HKS_OPCODE_SETTABLE_BK = 21,
    HKS_OPCODE_TAILCALL_I = 22,
    HKS_OPCODE_TAILCALL_C = 23,
    HKS_OPCODE_TAILCALL_M = 24,
    HKS_OPCODE_LOADK = 25,
    HKS_OPCODE_LOADNIL = 26,
    HKS_OPCODE_SETGLOBAL = 27,
    HKS_OPCODE_JMP = 28,
    HKS_OPCODE_CALL_M = 29,
    HKS_OPCODE_CALL = 30,
    HKS_OPCODE_INTRINSIC_INDEX = 31,
    HKS_OPCODE_INTRINSIC_NEWINDEX = 32,
    HKS_OPCODE_INTRINSIC_SELF = 33,
    HKS_OPCODE_INTRINSIC_INDEX_LITERAL = 34,
    HKS_OPCODE_INTRINSIC_NEWINDEX_LITERAL = 35,
    HKS_OPCODE_INTRINSIC_SELF_LITERAL = 36,
    HKS_OPCODE_TAILCALL = 37,
    HKS_OPCODE_GETUPVAL = 38,
    HKS_OPCODE_SETUPVAL = 39,
    HKS_OPCODE_ADD = 40,
    HKS_OPCODE_ADD_BK = 41,
    HKS_OPCODE_SUB = 42,
    HKS_OPCODE_SUB_BK = 43,
    HKS_OPCODE_MUL = 44,
    HKS_OPCODE_MUL_BK = 45,
    HKS_OPCODE_DIV = 46,
    HKS_OPCODE_DIV_BK = 47,
    HKS_OPCODE_MOD = 48,
    HKS_OPCODE_MOD_BK = 49,
    HKS_OPCODE_POW = 50,
    HKS_OPCODE_POW_BK = 51,
    HKS_OPCODE_NEWTABLE = 52,
    HKS_OPCODE_UNM = 53,
    HKS_OPCODE_NOT = 54,
    HKS_OPCODE_LEN = 55,
    HKS_OPCODE_LT = 56,
    HKS_OPCODE_LT_BK = 57,
    HKS_OPCODE_LE = 58,
    HKS_OPCODE_LE_BK = 59,
    HKS_OPCODE_CONCAT = 60,
    HKS_OPCODE_TESTSET = 61,
    HKS_OPCODE_FORPREP = 62,
    HKS_OPCODE_FORLOOP = 63,
    HKS_OPCODE_SETLIST = 64,
    HKS_OPCODE_CLOSE = 65,
    HKS_OPCODE_CLOSURE = 66,
    HKS_OPCODE_VARARG = 67,
    HKS_OPCODE_TAILCALL_I_R1 = 68,
    HKS_OPCODE_CALL_I_R1 = 69,
    HKS_OPCODE_SETUPVAL_R1 = 70,
    HKS_OPCODE_TEST_R1 = 71,
    HKS_OPCODE_NOT_R1 = 72,
    HKS_OPCODE_GETFIELD_R1 = 73,
    HKS_OPCODE_SETFIELD_R1 = 74,
    HKS_OPCODE_NEWSTRUCT = 75,
    HKS_OPCODE_DATA = 76,
    HKS_OPCODE_SETSLOTN = 77,
    HKS_OPCODE_SETSLOTI = 78,
    HKS_OPCODE_SETSLOT = 79,
    HKS_OPCODE_SETSLOTS = 80,
    HKS_OPCODE_SETSLOTMT = 81,
    HKS_OPCODE_CHECKTYPE = 82,
    HKS_OPCODE_CHECKTYPES = 83,
    HKS_OPCODE_GETSLOT = 84,
    HKS_OPCODE_GETSLOTMT = 85,
    HKS_OPCODE_SELFSLOT = 86,
    HKS_OPCODE_SELFSLOTMT = 87,
    HKS_OPCODE_GETFIELD_MM = 88,
    HKS_OPCODE_CHECKTYPE_D = 89,
    HKS_OPCODE_GETSLOT_D = 90,
    HKS_OPCODE_GETGLOBAL_MEM = 91,
    HKS_OPCODE_MAX = 92
};

enum Metamethod
{
    M_MODE,
    M_INDEX,
    M_NEWINDEX,
    M_ADD,
    M_SUB,
    M_MUL,
    M_DIV,
    M_MOD,
    M_POW,
    M_CONCAT,
    M_LEN,
    M_UNM,
    M_LE,
    M_EQ,
    M_LT,
    M_GC,
    M_CALL,
    M_VIZ,
    M_SELF,
    N_METAMETHODS
};

enum AllocTypes
{
    Alloc_Upvalue = 0x12
};

class GenericChunkHeader
{
public:
    void setBlack() { m_flags |= 1; }

    unsigned __int64 m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

class InternString : public GenericChunkHeader
{
public:
    unsigned __int64 getLength() const { return m_lengthbits & 0x3fffffffffffffffui64; }
    const char* getData() const { return m_data; }

    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

struct Metatable
{
    StructInst* toStruct() const { return (StructInst*)((unsigned __int64)this & ~1ui64); }

    static Metatable* make(const HksObject* object);
};

struct HashTable : public ChunkHeader
{
    class Node
    {
    public:
        HksObject get_key() const { return m_key; }
        HksObject get_value() const { return m_value; }

        HksObject m_key;
        HksObject m_value;
    };

    Node* getHashPart() const { return m_hashPart; }
    unsigned int getMask() const { return m_mask; }
    const Node* getNextNodeInChain(const Node* node) const { return ((const Node* const*)m_hashPart)[-1 - (node - m_hashPart)]; }

    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    HksObject getByString(const HksObject key) const;
    HksObject getValue(const HksObject* key) const;
    void arrayInserts(lua_State* s, unsigned int start, unsigned int end, HksObject* values);
    unsigned int contiguousArraySize() const;
    void setArraySize(lua_State* s, unsigned int size);
    HksObject getNext(HksObject* key);
    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;
    HksObject getArrayValue(int k) const;
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

struct cclosure : public ChunkHeader
{
    int (*m_function)(lua_State*);
    HashTable* m_env;
    short m_numUpvalues;
    short m_flags;
    InternString* m_name;
    HksObject m_upvalues[1];
};

class UpValue : public ChunkHeader
{
public:
    HksObject m_storage;
    HksObject* loc;
    UpValue* m_next;
};

struct Method : public ChunkHeader
{
    template <class T>
    struct Array
    {
        unsigned int size;
        T* data;
    };
    struct DebugInfo;

    unsigned short num_upvals;
    unsigned short m_numRegisters;
    unsigned char num_params;
    unsigned char m_flags;
    Array<const hksInstruction> instructions;
    Array<HksObject> constants;
    Array<Method*> children;
    DebugInfo* m_debug;
};

struct HksClosure : public ChunkHeader
{
// The game reads this cache unaligned, directly behind the flag byte at offset 0x20.
#pragma pack(push, 1)
    struct MethodCache
    {
        const HksObject* consts;
        const hksInstruction* inst;
        unsigned short m_numRegisters;
        unsigned char m_flags;
        unsigned char num_params;
    };
#pragma pack(pop)

    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    MethodCache m_cache;
    UpValue* m_upvalues[1];
};

enum StructSlotType
{
    HKS_SLOT_NORMAL,
    HKS_SLOT_META,
    HKS_SLOT_BACKING,
    HKS_SLOT_PADDING
};

class StructSlot
{
public:
    InternString* getName() const { return m_name; }
    unsigned short getProtoIndex() const { return m_protoIndex; }
    const StructProto* getProto(lua_State* s) const;

    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

class StructProto
{
public:
    InternString* getName() const { return m_name; }
    unsigned short getIndex() const { return m_protoIndex; }
    const StructSlot* getSlot(unsigned int index) const { return &m_slots[index]; }

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

namespace StructUtil {
const StructProto* findProto(lua_State* s, unsigned int index);
StructInst* newInstance(lua_State* s, const StructProto* proto, unsigned int arraySize, unsigned int hashSize);
void throwTypeError(lua_State* s, HksObjectType type, const StructProto* proto, const HksObject* obj, const char* msg, ...);
void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* obj, const char* msg, ...);

inline unsigned int posIndexToSlotIndex(unsigned int index) { return (unsigned int)(index / sizeof(HksValue) * 7 + index % sizeof(HksValue) - 1); }
inline unsigned __int64 posIndexToTypeOffset(unsigned int index)
{
    const unsigned __int64 offset = (index & ~(sizeof(HksValue) - 1)) * sizeof(HksValue) + (index & (sizeof(HksValue) - 1));
    return offset;
}
}

class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const { return (const StructProto*)m_slotStorage[1].ptr; }
    unsigned char* getStart() const { return (unsigned char*)m_slotStorage; }
    Metatable* getMetatable() const { return (Metatable*)m_slotStorage[2].ptr; }
    HashTable* getBackTable() const { return m_slotStorage[3].table; }
    HksObjectType getValueTypePosOffset(const unsigned int offset) const { return (HksObjectType)getStart()[StructUtil::posIndexToTypeOffset(offset)]; }
    void setValueTypePosOffset(const unsigned int offset, HksObjectType type) { getStart()[StructUtil::posIndexToTypeOffset(offset)] = (unsigned char)type; }
    HksValue getValuePosOffset(const unsigned int offset) const
    {
        const HksValue value = m_slotStorage[offset];
        return value;
    }
    HksObject getPosOffset(const unsigned int offset) const;
    HksObject getArrayValue(int k) const;
    unsigned int getArraySize() const;

    template <int barrier>
    void setHksObjectPosOffset(lua_State* s, const unsigned int offset, const HksObject* obj);
    HashTable* ensureBackTableForArrayInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, int index);
    HksObject getValue(const HksObject* key) const;
    HksObject getByString(const HksObject key) const;
    HksObject getNext(HksObject* key) const;
    void struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const;
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
    void insertString(lua_State* s, InternString* key, const HksObject* value);

    HksValue m_slotStorage[2];
};

class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        short m_tailCallDepth;
        short m_numVarargs;
        int m_numExpectedReturns;
    };

    void popRecord(ActivationRecord* record) { m_current = record - 1; }
    void growApiStack(lua_State* s, int extra);
    HksObject* functionReturn(lua_State* s, int numReturnValues, HksObject* results, bool restoreTop, HksClosure*& out_func, const hksInstruction*& out_pc);
    void functionTailCall(lua_State* s, HksObject* function, HksObject* top);
    template <int isLua>
    HksObject* functionCall(lua_State* s, int numReturns, HksObject* function, HksObject* top, const hksInstruction* pc);
    template <int restoreTop>
    HksObject* cFunctionReturn(lua_State* s, int numReturnValues);
    int getCurrentNumVarArgs() const { return m_current->m_numVarargs; }

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

class GarbageCollector
{
public:
    void writeBarrierNewObject(UpValue* _new);
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);

    uint8_t unk00[0x60];
    int m_phase;
    uint8_t unk64[0xec];
};

struct UserData : public ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

class StaticStringCache
{
public:
    HksObject getRegister(int index) { return m_objects[index]; }

    HksObject m_objects[41];
};

struct HksGlobal
{
    uint8_t unk000[0x58];
    GarbageCollector m_collector;
    uint8_t unk1a8[0x20];
    HksObject m_registry;
    const StructProto** m_structProtos; // offset 0x1d8, indexed by prototype number minus one
    uint8_t unk1e0[0x28];
    StaticStringCache m_staticStringCache;
    uint8_t unk498[0x110];
};

struct DebugHook
{
    void (*m_callback)(lua_State*, lua_Debug*);
    int m_mask;
    int m_count;
    int m_counter;
    bool m_inuse;
    const hksInstruction* m_prevPC;
};

struct CallSite;
}

struct lua_State : public hks::ChunkHeader
{
    enum Status
    {
        NEW = 1,
        RUNNING = 2,
        YIELDED = 3,
        DEAD_ERROR = 4
    };

    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
};

int hksi_luaL_error(lua_State* s, const char* fmt, ...);
const char* hksi_lua_typename(lua_State* s, int type);
void hksi_lua_concat(lua_State* s, int n);
}

namespace hkbInternal {
namespace ktl {
template <class T>
inline T kmin(const T a, const T b) { return a < b ? a : b; }
template <class T>
inline T kmin(const T a, const T b, const T c) { return kmin(kmin(a, b), c); }
}

// Values cross these helpers by value: a register copy of an object, or the object made from one.
// Q14: the result is built in a named local in each of them; the number of named values in the interpreter loop decides its stack slots.
inline HksObject MakeRegister(const HksObject object)
{
    HksObject reg;
    reg = object;
    return reg;
}
inline HksObject MakeObject(const HksObject reg)
{
    HksObject object;
    object = reg;
    return object;
}
inline HksObject MakeRegister(const HksObjectType type, const HksValue value)
{
    HksObject reg;
    reg.t = type & 0xf;
    reg.v = value;
    return reg;
}
inline HksObject MakeNumber(const float val)
{
    HksObject reg;
    reg.v.number = val;
    reg.t = TNUMBER;
    return reg;
}
inline HksObjectType RegType(const HksObject reg) { return (HksObjectType)(reg.t & 0xf); }
inline void* RegPointer(const HksObject reg) { return reg.v.ptr; }
inline hks::HashTable* RegTable(const HksObject reg) { return (hks::HashTable*)RegPointer(reg); }
inline hks::StructInst* RegStruct(const HksObject reg) { return (hks::StructInst*)RegPointer(reg); }
inline hks::UserData* RegUserdata(const HksObject reg) { return (hks::UserData*)RegPointer(reg); }
inline hks::InternString* RegString(const HksObject reg) { return (hks::InternString*)RegPointer(reg); }
inline int RegToBoolean(const HksObject reg)
{
    if (RegType(reg) == TNIL || (RegType(reg) == TBOOLEAN && reg.v.boolean == 0))
        return 0;
    return 1;
}
inline void hks_obj_newnil(HksObject* ret) { ret->t = TNIL; }
inline void hks_obj_newnumber(float n, HksObject* ret)
{
    ret->t = TNUMBER;
    ret->v.number = n;
}
inline int hks_obj_toboolean(const HksObject* obj)
{
    HksObjectType type = (HksObjectType)(obj->t & 0xf);
    if (type == TNIL || (type == TBOOLEAN && obj->v.boolean == 0))
        return 0;
    return 1;
}

namespace hks {
inline bool string_equal(const HksObject a, const HksObject b)
{
    return RegType(a) == RegType(b) && a.v.str == b.v.str;
}
// Q14: the operand helpers name the index and the element they return; those names decide the operand order of the number tests.
inline HksObject* R_A(unsigned int inst, HksObject* fp)
{
    int index = (unsigned short)inst & 0xff;
    HksObject* operand = fp + index;
    return operand;
}
inline HksObject* R_B(unsigned int inst, HksObject* fp) { return fp + ((inst >> 17) & 0xff); }
inline HksObject* R_C(unsigned int inst, HksObject* fp) { return fp + ((inst >> 8) & 0xff); }
inline const HksObject* K_BX(unsigned int inst, const HksObject* consts)
{
    const HksObject* constant = consts + ((inst >> 8) & 0x1ffff);
    return constant;
}
inline const HksObject* RK_B(unsigned int inst, const HksObject* consts, HksObject* fp)
{
    const int index = (inst >> 17) & 0x1ff;
    const HksObject* operand;
    if (index >= 0x100)
    {
        const int constantIndex = index & 0xff;
        const HksObject* constant = consts + constantIndex;
        operand = constant;
    }
    else
    {
        const HksObject* reg = fp + index;
        operand = reg;
    }
    return operand;
}
inline const HksObject* RK_C(unsigned int inst, const HksObject* consts, HksObject* fp)
{
    const int index = (inst >> 8) & 0x1ff;
    const HksObject* operand;
    if (index >= 0x100)
    {
        const int constantIndex = index & 0xff;
        const HksObject* constant = consts + constantIndex;
        operand = constant;
    }
    else
    {
        const HksObject* reg = fp + index;
        operand = reg;
    }
    return operand;
}

extern const HksObject hkbInternal_hks_NilValue; // src: PDB 1.10.155 hkbInternal::hks::NilValue
inline HksObject StructInst::getArrayValue(int k) const
{
    if (getBackTable())
        return getBackTable()->getArrayValue(k);
    return hkbInternal_hks_NilValue;
}
inline unsigned int StructInst::getArraySize() const
{
    return getBackTable() ? getBackTable()->contiguousArraySize() : 0;
}
inline HksObject StructInst::getPosOffset(const unsigned int offset) const
{
    return MakeRegister(getValueTypePosOffset(offset), getValuePosOffset(offset));
}

inline HksObject*& S_API_STACK_TOP(lua_State* s) { return s->m_apistack.top; }
inline HksObject*& S_API_STACK_BASE(lua_State* s) { return s->m_apistack.base; }
inline HksObject S_API_STACK_POP(lua_State* s)
{
    HksObject obj = *(S_API_STACK_TOP(s) - 1);
    --S_API_STACK_TOP(s);
    return obj;
}
inline void S_API_STACK_PUSH(lua_State* s, const HksObject& obj1, const HksObject& obj2, const HksObject& obj3)
{
    HksObject* top = S_API_STACK_TOP(s);
    HksObject o1 = obj1;
    HksObject o2 = obj2;
    HksObject o3 = obj3;
    top[0] = o1;
    top[1] = o2;
    top[2] = o3;
    S_API_STACK_TOP(s) = top + 3;
}
inline bool stateCheckStack(lua_State* s, int extra)
{
    const HksObject* top = s->m_apistack.top + extra;
    return top > s->m_apistack.alloc_top;
}

// @f4-second-body 0x141a36e80
// src: reasoned name, the pointer hash next to hkbInternal::hks::HASH_NUMBER
static unsigned int hkbInternal_hks_STRING_HASH(unsigned int mask, unsigned __int64 key)
{
    return (unsigned int)((((key >> 3 ^ key) >> 5) ^ key) & mask);
}

// @f4-second-body 0x141a1baa0
HksObject HashTable::getByString(const HksObject key) const
{
    if (m_hashPart)
    {
        const Node* node = &m_hashPart[hkbInternal_hks_STRING_HASH(m_mask, (unsigned __int64)RegPointer(key))];
        do
        {
            if (string_equal(node->get_key(), key))
                return node->get_value();
            node = getNextNodeInChain(node);
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}

// @f4-second-body 0x141a0df00
const StructProto* StructUtil::findProto(lua_State* s, unsigned int index)
{
    return s->m_global->m_structProtos[index - 1];
}

HksObject gettable_event_outofline_table(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_outofline_struct(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_outofline_other(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_table(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_struct(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_other(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_tail(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, const HksObject h, unsigned int counter);
void settable_event_outofline(lua_State* s, const HksObject table, const HksObject* key, const HksObject* value, const hksInstruction* PC, unsigned int counter);
void settable_event_outofline_string(lua_State* s, const HksObject table, InternString* key, const HksObject* value, const hksInstruction* PC, unsigned int counter);

int stringToNumber(const char* str, unsigned __int64 length, float& result);
inline int tonumber(const HksObject* o, float* dd)
{
    HksObjectType type = (HksObjectType)(o->t & 0xf);
    if (type == TNUMBER)
    {
        *dd = o->v.number;
        return 0;
    }
    if (type == TSTRING)
    {
        float temp;
        if (stringToNumber(o->v.str->getData(), o->v.str->getLength(), temp))
        {
            *dd = temp;
            return 0;
        }
    }
    return 1;
}

inline int equalTObject(const HksObject* o1, const HksObject* o2)
{
    HksObjectType type = (HksObjectType)(o1->t & 0xf);
    if (type != (o2->t & 0xf))
        return 0;
    switch (type)
    {
    case TNIL:
        return 1;
    case TBOOLEAN:
        return o1->v.boolean == o2->v.boolean;
    case TNUMBER:
        return o1->v.number == o2->v.number;
    default:
        return o1->v.ptr == o2->v.ptr;
    }
}

inline void GC_WRITE_BARRIER(GarbageCollector& gc, const ChunkHeader* to, const HksObject* from)
{
    if (gc.m_phase == 1)
        gc.writeBarrier(to, from);
}
inline void GarbageCollector::writeBarrierNewObject(UpValue* _new)
{
    if (m_phase == 1)
        _new->setBlack();
}

// One arithmetic operator: its metamethod, the symbol named in error messages, and the operation.
struct OpcodeAdd { static const Metamethod event = M_ADD; static const char* name; static float go(float a, float b) { return a + b; } };
struct OpcodeSub { static const Metamethod event = M_SUB; static const char* name; static float go(float a, float b) { return a - b; } };
struct OpcodeMul { static const Metamethod event = M_MUL; static const char* name; static float go(float a, float b) { return a * b; } };
struct OpcodeDiv { static const Metamethod event = M_DIV; static const char* name; static float go(float a, float b) { return a / b; } };
struct OpcodeMod { static const Metamethod event = M_MOD; static const char* name; static float go(float a, float b) { const float quotient = floorf(a / b); return a - quotient * b; } };
struct OpcodePow { static const Metamethod event = M_POW; static const char* name; static float go(float a, float b) { return powf(a, b); } };
struct OpcodeUnm { static const Metamethod event = M_UNM; static const char* name; static float go(float a, float) { return -a; } };

inline HksObject* CallStack::functionReturn(lua_State* s, int numReturnValues, HksObject* results, bool restoreTop, HksClosure*& out_func, const hksInstruction*& out_pc)
{
    ActivationRecord* record = m_current;
    unsigned int numExpected = record->m_numExpectedReturns;
    unsigned int numReturns = ktl::kmin<unsigned int>((unsigned int)(s->m_apistack.top - results), numReturnValues, numExpected);
    HksObject* destination = s->m_apistack.base - (record->m_numVarargs + 1);
    for (unsigned int i = 0; i < numReturns; ++i)
        destination[i] = results[i];
    HksObject* base = record->m_base;
    HksClosure* func = 0;
    if (restoreTop)
        func = base[-1].v.closure;
    HksObject* top;
    if (numExpected != -1)
    {
        if (restoreTop)
            top = base + func->m_cache.m_numRegisters + record->m_numVarargs;
        else
            top = destination + numExpected;
        for (HksObject* result = destination + numReturns; result < top; ++result)
            hks_obj_newnil(result);
    }
    else
        top = destination + numReturns;
    out_func = func;
    out_pc = record->m_returnAddress;
    s->m_apistack.base = base;
    s->m_apistack.top = top;
    popRecord(record);
    return base;
}

inline UpValue* closureGetUpValue(const HksClosure* closure, int n) { return closure->m_upvalues[n]; }
inline void closureSetUpValue(HksClosure* closure, int n, UpValue* upval) { closure->m_upvalues[n] = upval; }

// @f4-second-body 0x141a31e40
// src: PDB 1.10.155 hkbInternal::hks::floatingpointbyte2uint
static unsigned int hkbInternal_hks_floatingpointbyte2uint(unsigned char x)
{
    if ((x & 0xf8) == 0)
        return x & 7;
    return (1 << ((x >> 3) - 1)) * ((x & 7) + 8);
}

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m);

inline Metatable* Metatable::make(const HksObject* object)
{
    Metatable* meta;
    const int type = object->t & 0xf;
    if (type == TNIL)
        meta = 0;
    else if (type == TSTRUCT)
        meta = (Metatable*)((unsigned __int64)object->v.tstruct | 1);
    else
        meta = (Metatable*)object->v.table;
    return meta;
}

// @f4-second-body 0x141a32180
// src: PDB 1.10.155 hkbInternal::hks::getBinaryHandler
static HksObject hkbInternal_hks_getBinaryHandler(lua_State* s, const HksObject* op, Metamethod event)
{
    Metatable* meta;
    const int type = RegType(*op);
    switch (type)
    {
    case TTABLE:
        meta = RegTable(*op)->m_meta;
        break;
    case TSTRUCT:
        meta = RegStruct(*op)->getMetatable();
        break;
    case TUSERDATA:
        meta = RegUserdata(*op)->m_meta;
        break;
    default:
    {
        HksObject object;
        object = s->m_global->m_registry.v.table->getByString(s->m_global->m_staticStringCache.getRegister(type + 27));
        meta = Metatable::make(&object);
    }
    }
    if (!meta)
        return hkbInternal_hks_NilValue;
    return HKS_METATABLE_GET(s, meta, event);
}

// @f4-second-body 0x141a2ffa0
HksObject getcomphandler(lua_State* s, const HksObject* op1, const HksObject* op2, Metamethod event)
{
    if ((op1->t & 0xf) != (op2->t & 0xf))
        return hkbInternal_hks_NilValue;
    const HksObject handler1 = hkbInternal_hks_getBinaryHandler(s, op1, event);
    if (RegType(handler1) == TNIL)
        return hkbInternal_hks_NilValue;
    const HksObject handler2 = hkbInternal_hks_getBinaryHandler(s, op2, event);
    if (RegType(handler2) == TNIL || ((handler1.t ^ handler2.t) & 0xf) != 0 || handler1.v.native != handler2.v.native)
        return hkbInternal_hks_NilValue;
    return handler1;
}
}
}

// Operand fields of an instruction word.
// Q14: some of them name their result, for the same reason as the helpers above.
#define GET_OPCODE(insn) ((unsigned char)((insn) >> 25) & 0x7fu)
inline unsigned int GET_OPERAND_A(unsigned int insn)
{
    const unsigned int operand = (unsigned short)insn & 0xff;
    return operand;
}
inline unsigned int GET_OPERAND_B(unsigned int insn) { return ((insn) >> 17 & 0xff); }
inline unsigned int GET_OPERAND_C(unsigned int insn) { return ((insn) >> 8 & 0xff); }
#define GET_OPERAND_CK(insn) ((insn) >> 8 & 0x1ff)
inline unsigned int GET_OPERAND_BX(unsigned int insn) { return ((insn) >> 8 & 0x1ffff); }
inline int GET_OPERAND_SBX(unsigned int insn)
{
    const int offset = (int)GET_OPERAND_BX(insn) - 0xffff;
    return offset;
}

void hkbLuaInterpreterCheck(hkbInternal::lua_State* s);

namespace hkbInternal {
int vm_intern_inext(lua_State* s);
int vm_intern_next(lua_State* s);
int hks_next_placeholder(lua_State* s); // src: PDB 1.10.155 hkbInternal::hks_next_placeholder
void hksi_lua_settop(lua_State* s, int index); // src: PDB 1.10.155 hkbInternal::hksi_lua_settop

namespace hks {
HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* arg_end);
void closePendingUpvalues(lua_State* s, HksObject* lfp);
int compareString(InternString* o1, InternString* o2);
HksObject getrelhandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op);
HksObject getcomphandler(lua_State* s, const HksObject* op1, const HksObject* op2, Metamethod event);
void callBinaryHandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op, const hksInstruction* pc);
// The body equals the kept copies for all seven operators (0x141a45b80 to 0x141a463b0).
template <class Op>
HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC)
{
    float leftNumber;
    float rightNumber;
    if (!tonumber(&left, &leftNumber) && !tonumber(&right, &rightNumber))
        return MakeNumber(Op::go(leftNumber, rightNumber));
    if (stateCheckStack(s, 3))
        s->m_callStack.growApiStack(s, 3);
    callBinaryHandler(s, &left, &right, Op::event, Op::name, PC);
    return S_API_STACK_POP(s);
}
void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* pc);
HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* globals);
void* getMemoryNoSweep(lua_State* s, unsigned __int64 size, AllocTypes allocType);
}
}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// The instruction pointer has to stay inside the code of the running method, on an instruction boundary.
// Q14: the end of the code and the result are named; the number of named values decides stack slots and operand order.
inline bool instructionPointerIsInvalid(const HksClosure* closure, const hksInstruction* pc)
{
    if (pc < closure->m_method->instructions.data)
        return true;
    const hksInstruction* end = closure->m_method->instructions.data + closure->m_method->instructions.size;
    const bool invalid = pc > end || ((unsigned __int64)pc - (unsigned __int64)closure->m_method->instructions.data) % sizeof(hksInstruction) != 0;
    return invalid;
}
#define CHECK_INSTRUCTION_POINTER() if (instructionPointerIsInvalid(closure, pc)) { hksi_luaL_error(s, "VM Kernel error: invalid instruction pointer."); return 0; }
#define ADVANCE_INSTRUCTION_POINTER(count) pc += (count); CHECK_INSTRUCTION_POINTER()

// src: PDB 1.10.155 hkbInternal::hks::execute<2>, the interpreter loop with every instruction pointer checked
int hkbInternal_hks_execute_2(lua_State* s, const hksInstruction* init_pc, int call_depth)
{
    hkbLuaInterpreterCheck(s);

    HksObject* base = S_API_STACK_BASE(s);
    HksClosure* closure = base[-1].v.closure;
    const HksObject* consts = closure->m_cache.consts;
    HksObject* cache;
    HksObject* call_top = 0;
    HksObject* tailcall_top = 0;
    const hksInstruction* pc = init_pc;
    CHECK_INSTRUCTION_POINTER();

    HksObject R1 = MakeRegister(hkbInternal_hks_NilValue);
    // Q14: a handler ends with "continue" or "break" with the same meaning; the choice decides which exits share code.
    for (;;)
    {
        unsigned int insn = pc->code;
        ADVANCE_INSTRUCTION_POINTER(1);
        HksObject* ra = R_A(insn, base);
        switch (GET_OPCODE(insn))
        {
        case HKS_OPCODE_GETFIELD:
            R1 = MakeRegister(*R_B(insn, base));
        case HKS_OPCODE_GETFIELD_R1:
        {
            int c = GET_OPERAND_C(insn);
            const HksObject key = MakeRegister(consts[c]);
            HksObject result;
            if (RegType(R1) == TTABLE)
            {
                HksObject found = RegTable(R1)->getByString(key);
                if (RegType(found) != TNIL)
                    result = found;
                else
                    result = gettable_event_string_outofline_table(s, R1, key, pc, 0x20);
            }
            else if (RegType(R1) == TSTRUCT)
            {
                HksObject found = RegStruct(R1)->getByString(key);
                if (RegType(found) != TNIL)
                    result = found;
                else
                    result = gettable_event_string_outofline_struct(s, R1, key, pc, 0x20);
            }
            else
                result = gettable_event_string_outofline_other(s, R1, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            R1 = result;
            ADVANCE_INSTRUCTION_POINTER(2);
            break;
        }
        case HKS_OPCODE_GETFIELD_MM:
        {
            // Q14: the operand is read into a register first and made an object after the key, as for a by-value parameter.
            const HksObject source = MakeRegister(*R_B(insn, base));
            int c = GET_OPERAND_C(insn);
            const HksObject key = MakeRegister(consts[c]);
            const HksObject object = MakeObject(source);
            HksObject result;
            if (RegType(object) == TTABLE)
            {
                HksObject found = RegTable(object)->getByString(key);
                if (RegType(found) != TNIL)
                    result = found;
                else
                    result = gettable_event_string_outofline_table(s, object, key, pc, 0x20);
            }
            else if (RegType(object) == TSTRUCT)
            {
                HksObject found = RegStruct(object)->getByString(key);
                if (RegType(found) != TNIL)
                    result = found;
                else
                    result = gettable_event_string_outofline_struct(s, object, key, pc, 0x20);
            }
            else
                result = gettable_event_string_outofline_other(s, object, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            R1 = result;
            ADVANCE_INSTRUCTION_POINTER(2);
            break;
        }
        case HKS_OPCODE_CHECKTYPE:
        {
            unsigned int expected = GET_OPERAND_BX(insn);
            unsigned int actual = ra->t & 0xf;
            if (actual != TNIL && actual != expected)
            {
                StructUtil::throwTypeError(s, (HksObjectType)expected, 0, ra, "Type check failed:");
            }
            break;
        }
        case HKS_OPCODE_CHECKTYPES:
        {
            const StructProto* proto = StructUtil::findProto(s, GET_OPERAND_BX(insn));
            unsigned int actual = ra->t & 0xf;
            if (actual == TNIL || (actual == TSTRUCT && ra->v.tstruct->getProto() == proto))
                continue;
            {
                StructUtil::throwTypeError(s, TSTRUCT, proto, ra, "Type check failed:");
            }
            break;
        }
        case HKS_OPCODE_GETSLOT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            *ra = inst->getPosOffset(position);
            break;
        }
        case HKS_OPCODE_SELFSLOT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            ra[1] = *rb;
            *ra = inst->getPosOffset(position);
            continue;
        }
        case HKS_OPCODE_SELFSLOTMT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            ra[1] = *rb;
            const hksInstruction* end = pc + count + 1;
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                if (position != 0 && inst->getValueTypePosOffset(position) != TNIL)
                {
                    *ra = inst->getPosOffset(position);
                    goto selfslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                    goto selfslotmt_nil;
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if ((next.t & 0xf) == TNIL)
                    goto selfslotmt_nil;
                inst = next.v.tstruct;
            }
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                *ra = inst->getPosOffset(position);
            }
            goto selfslotmt_done;
        selfslotmt_nil:
            hks_obj_newnil(ra);
        selfslotmt_done:
            pc = end;
            CHECK_INSTRUCTION_POINTER();
            continue;
        }
        case HKS_OPCODE_GETTABLE_S:
        case HKS_OPCODE_GETTABLE_N:
        case HKS_OPCODE_GETTABLE:
        {
            const HksObject source = MakeRegister(*R_B(insn, base));
            const HksObject* key = RK_C(insn, consts, base);
            const HksObject object = MakeObject(source);
            HksObject value;
            if (RegType(object) == TTABLE)
            {
                HksObject found = RegTable(object)->getValue(key);
                if (RegType(found) != TNIL)
                    value = found;
                else
                    value = gettable_event_outofline_table(s, object, key, pc, 0x20);
            }
            else if (RegType(object) == TSTRUCT)
            {
                HksObject found = RegStruct(object)->getValue(key);
                if (RegType(found) != TNIL)
                    value = found;
                else
                    value = gettable_event_outofline_struct(s, object, key, pc, 0x20);
            }
            else
                value = gettable_event_outofline_other(s, object, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = value;
            ADVANCE_INSTRUCTION_POINTER(2);
            continue;
        }
        case HKS_OPCODE_GETSLOTMT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            const hksInstruction* end = pc + count + 1;
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                if (position != 0 && inst->getValueTypePosOffset(position) != TNIL)
                {
                    *ra = inst->getPosOffset(position);
                    goto getslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                    goto getslotmt_nil;
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if ((next.t & 0xf) == TNIL)
                    goto getslotmt_nil;
                inst = next.v.tstruct;
            }
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                *ra = inst->getPosOffset(position);
            }
            goto getslotmt_done;
        getslotmt_nil:
            hks_obj_newnil(ra);
        getslotmt_done:
            pc = end;
            CHECK_INSTRUCTION_POINTER();
            continue;
        }
        case HKS_OPCODE_SETSLOTMT:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = (insn >> 17) & 0xf;
            const HksObject* value = RK_C(insn, consts, base);
            StructInst* inst = ra->v.tstruct;
            unsigned int expected = (insn >> 21) & 0xf;
            const StructProto* proto = 0;
            if (expected == TSTRUCT)
            {
                proto = StructUtil::findProto(s, GET_OPERAND_BX(pc->code));
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            const hksInstruction* end = pc + count + 1;
            unsigned int actual = value->t & 0xf;
            if (expected != TNIL && actual != TNIL && (expected != actual || (expected == TSTRUCT && value->v.tstruct->getProto() != proto)))
                StructUtil::throwTypeError(s, (HksObjectType)expected, proto, value, "Invalid type on assignment of in instance of '%s': ", inst->getProto()->getName()->getData());
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int slotPosition = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                if (slotPosition != 0 && inst->getValueTypePosOffset(slotPosition) != TNIL)
                {
                    inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                    goto setslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                {
                    if (slotPosition != 0)
                    {
                        inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                        goto setslotmt_done;
                    }
                    hksi_luaL_error(s, "attempt to set a non-existant slot on a structure");
                }
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if ((next.t & 0xf) == TNIL && slotPosition != 0)
                {
                    inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                    goto setslotmt_done;
                }
                if ((next.t & 0xf) == TNIL)
                    hksi_luaL_error(s, "attempt to set a non-existant slot on a structure");
                inst = next.v.tstruct;
            }
            inst->setHksObjectPosOffset<1>(s, GET_OPERAND_A(pc->code), value);
        setslotmt_done:
            pc = end;
            CHECK_INSTRUCTION_POINTER();
            continue;
        }
        case HKS_OPCODE_MOVE:
            R1 = MakeRegister(*R_B(insn, base));
            *ra = MakeObject(R1);
            continue;
        case HKS_OPCODE_ADD:
        case HKS_OPCODE_ADD_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeAdd::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeAdd>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_SUB:
        case HKS_OPCODE_SUB_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeSub::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeSub>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_MUL:
        case HKS_OPCODE_MUL_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeMul::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeMul>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_DIV:
        case HKS_OPCODE_DIV_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeDiv::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeDiv>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_MOD:
        case HKS_OPCODE_MOD_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            float dividend = left->v.number;
            float divisor = right->v.number;
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                // Q14: value before type, after the inlined rounding.
                ra->v.number = OpcodeMod::go(dividend, divisor);
                ra->t = TNUMBER;
                continue;
            }
            HksObject result = operator_outofline<OpcodeMod>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_POW:
        case HKS_OPCODE_POW_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodePow::go(left->v.number, right->v.number), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodePow>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_UNM:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNUMBER)
            {
                hks_obj_newnumber(OpcodeUnm::go(rb->v.number, 0.0f), ra);
                continue;
            }
            HksObject result = operator_outofline<OpcodeUnm>(s, *rb, *rb, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            continue;
        }
        case HKS_OPCODE_SETSLOTN:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            ra->v.tstruct->setValueTypePosOffset(position, TNIL);
            continue;
        }
        case HKS_OPCODE_SETSLOTS:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = R_C(insn, base);
            unsigned int position = GET_OPERAND_B(insn);
            StructInst* inst = ra->v.tstruct;
            unsigned int protoIndex = GET_OPERAND_BX(pc->code);
            ADVANCE_INSTRUCTION_POINTER(1);
            unsigned int actual = value->t & 0xf;
            if (actual == TNIL || (actual == TSTRUCT && value->v.tstruct->getProto()->getIndex() == protoIndex))
                inst->setHksObjectPosOffset<1>(s, position, value);
            else
            {
                const StructProto* expectedProto = inst->getProto();
                const char* ownerName = expectedProto->getName()->getData();
                const StructSlot* slot = expectedProto->getSlot(StructUtil::posIndexToSlotIndex(position));
                const StructProto* slotProto = StructUtil::findProto(s, slot->getProtoIndex());
                StructUtil::throwTypeError(s, TSTRUCT, slotProto, value, "Type check failed on assigning to slot '%s' of structure '%s':", slot->getName()->getData(), ownerName);
            }
            continue;
        }
        case HKS_OPCODE_SETSLOT:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = RK_C(insn, consts, base);
            unsigned int position = GET_OPERAND_B(insn);
            StructInst* inst = ra->v.tstruct;
            unsigned int expected = GET_OPERAND_BX(pc->code);
            ADVANCE_INSTRUCTION_POINTER(1);
            unsigned int actual = value->t & 0xf;
            if (actual == TNIL || actual == expected)
                inst->setHksObjectPosOffset<1>(s, position, value);
            else
            {
                const StructProto* expectedProto = inst->getProto();
                const char* ownerName = expectedProto->getName()->getData();
                const StructSlot* slot = expectedProto->getSlot(StructUtil::posIndexToSlotIndex(position));
                StructUtil::throwTypeError(s, slot, value, "Type check failed on assigning to slot '%s' of structure '%s':", slot->getName()->getData(), ownerName);
            }
            break;
        }
        case HKS_OPCODE_SETSLOTI:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = RK_C(insn, consts, base);
            unsigned int position = GET_OPERAND_B(insn);
            ra->v.tstruct->setHksObjectPosOffset<1>(s, position, value);
            continue;
        }
        case HKS_OPCODE_SETFIELD:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_SETFIELD_R1:
        {
            const HksObject* value = RK_C(insn, consts, base);
            int b = GET_OPERAND_B(insn);
            // Q14: the direct stores are written out here and in the two other handlers that store, with an exit each in the first two;
            // as a helper the compiler keeps them out of line in this function.
            const HksObject table = MakeObject(R1);
            InternString* key = consts[b].v.str;
            if (RegType(table) == TTABLE)
            {
                HashTable* t = RegTable(table);
                if (!t->m_meta)
                {
                    t->insertString(s, key, value);
                    base = S_API_STACK_BASE(s);
                    break;
                }
            }
            else if (RegType(table) == TSTRUCT)
            {
                StructInst* st = RegStruct(table);
                if (!st->getMetatable())
                {
                    st->insertString(s, key, value);
                    base = S_API_STACK_BASE(s);
                    break;
                }
            }
            settable_event_outofline_string(s, table, key, value, pc, 0x20);
            base = S_API_STACK_BASE(s);
            break;
        }
        case HKS_OPCODE_SETTABLE_S:
        case HKS_OPCODE_SETTABLE_S_BK:
        case HKS_OPCODE_SETTABLE_N:
        case HKS_OPCODE_SETTABLE_N_BK:
        case HKS_OPCODE_SETTABLE:
        case HKS_OPCODE_SETTABLE_BK:
        {
            const HksObject* key = RK_B(insn, consts, base);
            const HksObject* value = RK_C(insn, consts, base);
            const HksObject table = *ra;
            if (RegType(table) == TTABLE)
            {
                HashTable* t = RegTable(table);
                if (!t->m_meta)
                {
                    t->tableInsert(s, key, value);
                    base = S_API_STACK_BASE(s);
                    continue;
                }
            }
            else if (RegType(table) == TSTRUCT)
            {
                StructInst* st = RegStruct(table);
                if (!st->getMetatable())
                {
                    st->insert(s, key, value);
                    base = S_API_STACK_BASE(s);
                    continue;
                }
            }
            settable_event_outofline(s, table, key, value, pc, 0x20);
            base = S_API_STACK_BASE(s);
            continue;
        }
        case HKS_OPCODE_CALL_I:
        case HKS_OPCODE_CALL_I_R1:
        case HKS_OPCODE_CALL_C:
        case HKS_OPCODE_CALL_M:
        case HKS_OPCODE_CALL:
            switch (ra->t & 0xf)
            {
            case TIFUNCTION:
                R1 = MakeRegister(*ra);
                goto call_ifunction_r1;
            case TCFUNCTION:
                goto call_cfunction;
            default:
            {
                unsigned int nargs = GET_OPERAND_B(insn);
                HksObject* arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
                call_top = non_function_call(s, ra, arg_end);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
                int type = ra->t & 0xf;
                if (type == TIFUNCTION)
                {
                    R1 = MakeRegister(*ra);
                    goto call_ifunction_r1;
                }
                if (type == TCFUNCTION)
                    goto call_cfunction;
                hksi_luaL_error(s, "function expected instead of %s", hksi_lua_typename(s, type));
                continue;
            }
            }
            continue;
        // The labels are shared by the direct and the resolved calls.
        call_cfunction:
        {
            unsigned int nargs = GET_OPERAND_B(insn);
            int nresults = GET_OPERAND_C(insn) - 1;
            HksObject* arg_end;
            if (call_top)
            {
                arg_end = call_top;
                call_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            const cclosure* cc = ra->v.cClosure;
            s->m_callStack.functionCall<0>(s, nresults, ra, arg_end, pc);
            int (*const function)(lua_State*) = cc->m_function;
            if (++s->m_numberOfCCalls > 128)
                hksi_luaL_error(s, "C stack overflow: too many (%d) nested C function calls.\n", 128);
            int n = function(s);
            --s->m_numberOfCCalls;
            if (n < 0)
                return n;
            base = s->m_callStack.cFunctionReturn<1>(s, n);
            continue;
        }
        call_ifunction_r1:
        {
            unsigned int nargs = GET_OPERAND_B(insn);
            int nresults = GET_OPERAND_C(insn) - 1;
            HksObject* arg_end;
            if (call_top)
            {
                arg_end = call_top;
                call_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            ++call_depth;
            closure = ra->v.closure;
            base = s->m_callStack.functionCall<1>(s, nresults, ra, arg_end, pc);
            consts = closure->m_cache.consts;
            pc = closure->m_cache.inst;
            CHECK_INSTRUCTION_POINTER();
            continue;
        }
        case HKS_OPCODE_RETURN:
        {
            if (closure->m_mayHaveUpvalues)
                closePendingUpvalues(s, base);
            int nresults = GET_OPERAND_B(insn) - 1;
            if (call_depth > 0)
            {
                --call_depth;
                base = s->m_callStack.functionReturn(s, nresults, ra, true, closure, pc);
                consts = closure->m_cache.consts;
                CHECK_INSTRUCTION_POINTER();
                continue;
            }
            if (nresults != -1)
            {
                S_API_STACK_TOP(s) = R_A(insn, base) + nresults;
                return nresults;
            }
            return (int)(S_API_STACK_TOP(s) - R_A(insn, base));
        }
        case HKS_OPCODE_GETGLOBAL_MEM:
        {
            cache = (HksObject*)K_BX(pc->code, consts);
            if (cache->t == closure->m_env->m_version && cache->v.table == closure->m_env)
            {
                R1 = MakeRegister(cache[1]);
                *ra = MakeObject(R1);
                ADVANCE_INSTRUCTION_POINTER(1);
                continue;
            }
            cache->v.table = 0;
            ADVANCE_INSTRUCTION_POINTER(1);
            goto getglobal_lookup;
        }
        case HKS_OPCODE_GETGLOBAL:
        {
            cache = (HksObject*)K_BX(pc->code, consts);
            ADVANCE_INSTRUCTION_POINTER(1);
        getglobal_lookup: // also reached when the cached value is out of date
            const HksObject key = MakeRegister(*K_BX(insn, consts));
            HashTable* env = closure->m_env;
            R1 = env->getByString(key);
            if (RegType(R1) != TNIL)
            {
                cache->t = closure->m_env->m_version;
                cache->v.table = closure->m_env;
                // Q14: written through the pointer, which keeps this store ordered before the one to the register.
                *(cache + 1) = MakeObject(R1);
                *ra = MakeObject(R1);
                continue;
            }
            cache->v.table = 0;
            Metatable* meta = env->m_meta;
            if (meta)
            {
                const HksObject handler = MakeRegister(HKS_METATABLE_GET(s, meta, M_INDEX));
                if (RegType(handler) == TNIL)
                {
                    hks_obj_newnil(ra);
                    continue;
                }
                HksValue table;
                table.table = env;
                const HksObject result = gettable_event_string_outofline_tail(s, MakeRegister(TTABLE, table), key, pc, handler, 0x20);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = result;
                R1 = MakeRegister(result);
            }
            else
                hks_obj_newnil(ra);
            continue;
        }
        case HKS_OPCODE_LOADK:
            *ra = *K_BX(insn, consts);
            continue;
        case HKS_OPCODE_LT:
        case HKS_OPCODE_LT_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            const HksObject bv = *left;
            const HksObject cv = *right;
            int expected = GET_OPERAND_A(insn);
            int matches;
            if ((RegType(*left) == TNUMBER) & (RegType(*right) == TNUMBER))
                matches = (left->v.number < right->v.number) == expected;
            else if ((RegType(*left) == TSTRING) & (RegType(*right) == TSTRING))
                matches = (compareString(RegString(*left), RegString(*right)) < 0) == expected;
            else
            {
                const HksObject handler = getrelhandler(s, left, right, M_LT, "<");
                if (stateCheckStack(s, 3))
                    s->m_callStack.growApiStack(s, 3);
                S_API_STACK_PUSH(s, handler, bv, cv);
                vm_call_internal(s, (void*)2, 1, pc);
                base = S_API_STACK_BASE(s);
                const HksObject result = S_API_STACK_POP(s);
                matches = hks_obj_toboolean(&result) == expected;
            }
            if (matches)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            continue;
        }
        case HKS_OPCODE_JMP:
            ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(insn));
            break;
        case HKS_OPCODE_TEST:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_TEST_R1:
        {
            int expected = GET_OPERAND_C(insn);
            if (RegToBoolean(R1) == expected)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_GETUPVAL:
        {
            const HksObject* value = closureGetUpValue(closure, GET_OPERAND_B(insn))->loc;
            *ra = *value;
            R1 = MakeRegister(*value);
            break;
        }
        case HKS_OPCODE_SETUPVAL:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_SETUPVAL_R1:
        {
            UpValue* uv = closureGetUpValue(closure, GET_OPERAND_B(insn));
            *uv->loc = MakeObject(R1);
            GC_WRITE_BARRIER(s->m_global->m_collector, uv, uv->loc);
            break;
        }
        case HKS_OPCODE_EQ:
        case HKS_OPCODE_EQ_BK:
        {
            const HksObject bv = *RK_B(insn, consts, base);
            const HksObject cv = *RK_C(insn, consts, base);
            int expected = GET_OPERAND_A(insn);
            int equal = 0;
            unsigned int bt = bv.t & 0xf;
            if (equalTObject(&bv, &cv))
                equal = 1;
            else if (bt == (cv.t & 0xf))
            {
                switch (bt)
                {
                case TTABLE:
                case TUSERDATA:
                case TSTRUCT:
                {
                    const HksObject handler = getcomphandler(s, &bv, &cv, M_EQ);
                    if (RegType(handler) != TNIL)
                    {
                        if (stateCheckStack(s, 3))
                            s->m_callStack.growApiStack(s, 3);
                        S_API_STACK_PUSH(s, handler, bv, cv);
                        vm_call_internal(s, (void*)2, 1, pc);
                        base = S_API_STACK_BASE(s);
                        const HksObject result = S_API_STACK_POP(s);
                        equal = hks_obj_toboolean(&result);
                    }
                }
                }
            }
            if (equal == expected)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            continue;
        }
        case HKS_OPCODE_TFORLOOP:
        {
            int nresults = GET_OPERAND_C(insn);
            HksObject* control;
            if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == vm_intern_inext)
            {
                int index = (int)ra[2].v.number + 1;
                HksObject res;
                if ((ra[1].t & 0xf) == TTABLE)
                    res = ra[1].v.table->getArrayValue(index);
                else
                    res = ra[1].v.tstruct->getArrayValue(index);
                ra[4] = res;
                if ((res.t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[2]);
                else
                    ra[2].v.number += 1.0f;
                control = &ra[3];
                *control = ra[2];
            }
            else if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == vm_intern_next)
            {
                HksObject value;
                if ((ra[1].t & 0xf) == TTABLE)
                    value = ra[1].v.table->getNext(&ra[2]);
                else
                    value = ra[1].v.tstruct->getNext(&ra[2]);
                if ((value.t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[2]);
                control = &ra[3];
                ra[3] = ra[2];
                ra[4] = value;
            }
            else if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == hks_next_placeholder)
            {
                control = &ra[3];
                if ((ra[1].t & 0xf) == TTABLE)
                    ra[1].v.table->hksNext(ra[2], ra[3], ra[4]);
                else
                    ra[1].v.tstruct->struct_next_implementation(ra[2], ra[3], ra[4]);
                if ((ra[2].t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[3]);
            }
            else
            {
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    ra = R_A(insn, S_API_STACK_BASE(s));
                }
                S_API_STACK_PUSH(s, ra[0], ra[1], ra[2]);
                vm_call_internal(s, (void*)2, nresults, pc);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
                for (int i = nresults - 1; i >= 0; --i)
                    ra[3 + i] = S_API_STACK_POP(s);
                control = &ra[3];
                ra[2] = *control;
            }
            if ((control->t & 0xf) != TNIL)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            continue;
        }
        case HKS_OPCODE_FORPREP:
        {
            float init = 0.0f;
            float limit = 0.0f;
            float step = 0.0f;
            if (tonumber(&ra[0], &init) || tonumber(&ra[1], &limit) || tonumber(&ra[2], &step))
                hksi_luaL_error(s, "number expected for loop variables");
            float count = (limit - init) / step;
            if (count < 0.0f)
                count = -1.0f;
            if (1073741824.0f - count < 0.0f)
                count = -1.0f;
            // Q14: iteration count first, then the step with its value before its type.
            ra[1].t = TLIGHTUSERDATA;
            ra[1].v.ptr = (void*)(__int64)((int)count + 1);
            ra[2].v.number = step;
            ra[2].t = TNUMBER;
            hks_obj_newnumber(init - step, &ra[0]);
            hks_obj_newnumber(init, &ra[3]);
            ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(insn));
            insn = pc->code;
            ADVANCE_INSTRUCTION_POINTER(1);
            ra = R_A(insn, base);
        }
        case HKS_OPCODE_FORLOOP:
        {
            int count = ra[1].v.native;
            float next = ra[2].v.number + ra[0].v.number;
            if (count > 0)
            {
                --count;
                ra[1].v.ptr = (void*)(__int64)count;
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(insn));
                hks_obj_newnumber(next, &ra[0]);
                hks_obj_newnumber(next, &ra[3]);
            }
            break;
        }
        case HKS_OPCODE_LOADBOOL:
        {
            // Q14: here and in the other handlers that write a value and its type separately, the register is addressed through R_A.
            R_A(insn, base)->v.boolean = GET_OPERAND_B(insn);
            R_A(insn, base)->t = TBOOLEAN;
            int skipped = GET_OPERAND_C(insn);
            ADVANCE_INSTRUCTION_POINTER(skipped);
            continue;
        }
        case HKS_OPCODE_LE:
        case HKS_OPCODE_LE_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            int expected = GET_OPERAND_A(insn);
            int matches;
            if ((RegType(*left) == TNUMBER) & (RegType(*right) == TNUMBER))
                matches = (left->v.number <= right->v.number) == expected;
            else if ((RegType(*left) == TSTRING) & (RegType(*right) == TSTRING))
                matches = (compareString(RegString(*left), RegString(*right)) <= 0) == expected;
            else
            {
                const HksObject handler = getcomphandler(s, left, right, M_LE);
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    base = S_API_STACK_BASE(s);
                    left = RK_B(insn, consts, base);
                    right = RK_C(insn, consts, base);
                }
                if ((handler.t & 0xf) != TNIL)
                {
                    S_API_STACK_PUSH(s, handler, *left, *right);
                    vm_call_internal(s, (void*)2, 1, pc);
                    base = S_API_STACK_BASE(s);
                    const HksObject result = S_API_STACK_POP(s);
                    matches = hks_obj_toboolean(&result) == expected;
                }
                else
                {
                    const HksObject lessHandler = getrelhandler(s, left, right, M_LT, "<");
                    base = S_API_STACK_BASE(s);
                    left = RK_B(insn, consts, base);
                    right = RK_C(insn, consts, base);
                    S_API_STACK_PUSH(s, lessHandler, *right, *left);
                    vm_call_internal(s, (void*)2, 1, pc);
                    base = S_API_STACK_BASE(s);
                    const HksObject result = S_API_STACK_POP(s);
                    matches = !hks_obj_toboolean(&result) == expected;
                }
            }
            if (matches)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            continue;
        }
        case HKS_OPCODE_NEWTABLE:
        {
            HksValue value;
            value.table = HashTable::Create(s, hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_B(insn)), hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_C(insn)));
            R_A(insn, base)->v = value;
            R_A(insn, base)->t = TTABLE;
            R1 = MakeRegister(TTABLE, value);
            continue;
        }
        case HKS_OPCODE_NEWSTRUCT:
        {
            unsigned int protoIndex = GET_OPERAND_BX(pc->code);
            ADVANCE_INSTRUCTION_POINTER(1);
            const StructProto* proto = StructUtil::findProto(s, protoIndex);
            HksValue value;
            value.tstruct = StructUtil::newInstance(s, proto, hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_B(insn)), hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_C(insn)));
            R_A(insn, base)->v = value;
            R_A(insn, base)->t = TSTRUCT;
            R1 = MakeRegister(TSTRUCT, value);
            continue;
        }
        case HKS_OPCODE_SELF:
        {
            const HksObject* rb = R_B(insn, base);
            const HksObject object = MakeRegister(*rb);
            const HksObject key = MakeRegister(*RK_C(insn, consts, base));
            ra[1] = MakeObject(object);
            HksObject result;
            if (RegType(object) == TTABLE)
            {
                HksObject found = RegTable(object)->getByString(key);
                if (RegType(found) != TNIL)
                    result = found;
                else
                    result = gettable_event_string_outofline_table(s, object, key, pc, 0x20);
            }
            else if (RegType(object) == TSTRUCT)
            {
                HksObject found = RegStruct(object)->getByString(key);
                if (RegType(found) != TNIL)
                    result = found;
                else
                    result = gettable_event_string_outofline_struct(s, object, key, pc, 0x20);
            }
            else
                result = gettable_event_string_outofline_other(s, object, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            R1 = MakeRegister(result);
            continue;
        }
        case HKS_OPCODE_NOT:
            R1 = *R_B(insn, base);
        case HKS_OPCODE_NOT_R1:
            R_A(insn, base)->v.boolean = !RegToBoolean(R1);
            R_A(insn, base)->t = TBOOLEAN;
            continue;
        case HKS_OPCODE_LEN:
        {
            const HksObject* rb = R_B(insn, base);
            switch (rb->t & 0xf)
            {
            case TTABLE:
                hks_obj_newnumber((float)rb->v.table->contiguousArraySize(), ra);
                continue;
            case TSTRUCT:
                hks_obj_newnumber((float)rb->v.tstruct->getArraySize(), ra);
                continue;
            case TSTRING:
                hks_obj_newnumber((float)(int)rb->v.str->getLength(), ra);
                continue;
            default:
            {
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    rb = R_B(insn, S_API_STACK_BASE(s));
                }
                HksObject nilValue = hkbInternal_hks_NilValue;
                callBinaryHandler(s, rb, &nilValue, M_LEN, "#", pc);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = S_API_STACK_POP(s);
                continue;
            }
            }
        }
        tailcall_ifunction:
        {
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end;
            if (tailcall_top)
            {
                arg_end = tailcall_top;
                tailcall_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            if (closure->m_mayHaveUpvalues)
                closePendingUpvalues(s, base);
            closure = ra->v.closure;
            s->m_callStack.functionTailCall(s, ra, arg_end);
            consts = closure->m_cache.consts;
            pc = closure->m_cache.inst;
            CHECK_INSTRUCTION_POINTER();
            base = S_API_STACK_BASE(s);
            continue;
        }
        tailcall_cfunction:
        {
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end;
            if (tailcall_top)
            {
                arg_end = tailcall_top;
                tailcall_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            const cclosure* cc = ra->v.cClosure;
            s->m_callStack.functionCall<0>(s, -1, ra, arg_end, pc);
            int (*const function)(lua_State*) = cc->m_function;
            if (++s->m_numberOfCCalls > 128)
                hksi_luaL_error(s, "C stack overflow: too many (%d) nested C function calls.\n", 128);
            int n = function(s);
            --s->m_numberOfCCalls;
            if (n < 0)
                return n;
            base = s->m_callStack.cFunctionReturn<1>(s, n);
            continue;
        }
        case HKS_OPCODE_TAILCALL_I:
        case HKS_OPCODE_TAILCALL_I_R1:
        case HKS_OPCODE_TAILCALL_C:
        case HKS_OPCODE_TAILCALL_M:
        case HKS_OPCODE_TAILCALL:
            switch (ra->t & 0xf)
            {
            case TIFUNCTION:
                R1 = *ra;
                goto tailcall_ifunction;
            case TCFUNCTION:
                goto tailcall_cfunction;
            default:
            {
                unsigned int nargs = GET_OPERAND_B(insn);
                HksObject* arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
                tailcall_top = non_function_call(s, ra, arg_end);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
                int type = ra->t & 0xf;
                if (type == TIFUNCTION)
                {
                    R1 = *ra;
                    goto tailcall_ifunction;
                }
                if (type == TCFUNCTION)
                    goto tailcall_cfunction;
                hksi_luaL_error(s, "function expected instead of %s", hksi_lua_typename(s, type));
                continue;
            }
            }
            continue;
        case HKS_OPCODE_SETLIST:
        {
            int n = GET_OPERAND_B(insn);
            int block = GET_OPERAND_CK(insn);
            HashTable* table;
            if ((ra->t & 0xf) == TTABLE)
                table = ra->v.table;
            else
                table = ra->v.tstruct->ensureBackTableForArrayInsert(s, 0, 0, 0);
            if (block == 0)
            {
                block = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            int first = (block - 1) * 50;
            if (n == 0)
            {
                n = (int)(S_API_STACK_TOP(s) - (ra + 1));
                table->setArraySize(s, first + n);
            }
            table->arrayInserts(s, first + 1, first + n, ra + 1);
            hksi_lua_settop(s, closure->m_cache.m_numRegisters);
            continue;
        }
        case HKS_OPCODE_LOADNIL:
        {
            HksObject* last = R_B(insn, base);
            for (; ra <= last; ++ra)
                hks_obj_newnil(ra);
            continue;
        }
        case HKS_OPCODE_SETGLOBAL:
        {
            InternString* key = K_BX(insn, consts)->v.str;
            HksValue value;
            value.table = closure->m_env;
            const HksObject table = MakeRegister(TTABLE, value);
            if (!RegTable(table)->m_meta)
                RegTable(table)->insertString(s, key, ra);
            else
                settable_event_outofline_string(s, table, key, ra, pc, 0x20);
            base = S_API_STACK_BASE(s);
            continue;
        }
        case HKS_OPCODE_TESTSET:
        {
            const HksObject* rb = R_B(insn, base);
            int expected = GET_OPERAND_C(insn);
            if (hks_obj_toboolean(rb) == expected)
            {
                *ra = *rb;
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            continue;
        }
        case HKS_OPCODE_CONCAT:
        {
            unsigned int a = GET_OPERAND_A(insn);
            int first = GET_OPERAND_B(insn);
            int last = GET_OPERAND_C(insn);
            int n = last - first + 1;
            if (stateCheckStack(s, n))
            {
                s->m_callStack.growApiStack(s, n);
                base = S_API_STACK_BASE(s);
            }
            memcpy(S_API_STACK_TOP(s), base + first, n * sizeof(HksObject));
            S_API_STACK_TOP(s) += n;
            hksi_lua_concat(s, n);
            base = S_API_STACK_BASE(s);
            base[a] = S_API_STACK_POP(s);
            continue;
        }
        case HKS_OPCODE_CLOSE:
            closePendingUpvalues(s, ra);
            continue;
        case HKS_OPCODE_CLOSURE:
        {
            int index = GET_OPERAND_BX(insn);
            HksClosure* created = createHksClosure(s, closure->m_method->children.data[index], closure->m_env);
            ra->t = TIFUNCTION;
            ra->v.closure = created;
            for (unsigned int i = 0; i < created->m_method->num_upvals; ++i)
                closureSetUpValue(created, i, 0);
            for (unsigned int i = 0; i < created->m_method->num_upvals; ++i)
            {
                unsigned int capture = pc->code;
                ADVANCE_INSTRUCTION_POINTER(1);
                int source = GET_OPERAND_BX(capture);
                UpValue* uv;
                if (GET_OPERAND_A(capture) == 1)
                {
                    for (uv = s->pending; uv; uv = uv->m_next)
                    {
                        if (uv->loc == base + source)
                            break;
                    }
                    if (!uv)
                    {
                        closure->m_mayHaveUpvalues = 1;
                        uv = (UpValue*)getMemoryNoSweep(s, sizeof(UpValue), Alloc_Upvalue);
                        memset(&uv->m_storage, 0, sizeof(UpValue) - sizeof(ChunkHeader));
                        uv->loc = base + source;
                        uv->m_next = s->pending;
                        s->m_global->m_collector.writeBarrierNewObject(uv);
                        s->pending = uv;
                    }
                }
                else
                    uv = closureGetUpValue(closure, source);
                GC_WRITE_BARRIER(s->m_global->m_collector, created, uv->loc);
                closureSetUpValue(created, i, uv);
            }
            continue;
        }
        case HKS_OPCODE_VARARG:
        {
            unsigned int count = GET_OPERAND_B(insn);
            unsigned int available = s->m_callStack.getCurrentNumVarArgs();
            unsigned int wanted = count - 1;
            unsigned int copied = ktl::kmin<unsigned int>(available, wanted);
            const HksObject* end = ra + copied;
            int needed = (int)(end - S_API_STACK_TOP(s));
            if (needed > 0 && stateCheckStack(s, needed))
            {
                s->m_callStack.growApiStack(s, needed);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
            }
            const HksObject* source = base - available - 1;
            HksObject* destination = ra;
            for (unsigned int i = 0; i < copied; ++i)
                *destination++ = *source++;
            for (__int64 i = (int)copied; i < (int)count; ++i)
                hks_obj_newnil(&ra[i]);
            if (count == 0)
                S_API_STACK_TOP(s) = ra + copied;
            break;
        }
        }
    }
}
}   // namespace ns_hkbInternal_hks_execute_2
#pragma pop_macro("ADVANCE_INSTRUCTION_POINTER")
#pragma pop_macro("CHECK_INSTRUCTION_POINTER")
#pragma pop_macro("GET_OPCODE")
#pragma pop_macro("GET_OPERAND_CK")

// @f4 0x142c12c10  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:347
#pragma push_macro("ADVANCE_INSTRUCTION_POINTER")
#pragma push_macro("CHECK_INSTRUCTION_POINTER")
#pragma push_macro("GET_OPCODE")
#pragma push_macro("GET_OPERAND_A")
#pragma push_macro("GET_OPERAND_B")
#pragma push_macro("GET_OPERAND_BX")
#pragma push_macro("GET_OPERAND_C")
#pragma push_macro("GET_OPERAND_CK")
#pragma push_macro("GET_OPERAND_SBX")
namespace ns_hkbInternal_hks_execute_0 {
struct lua_Debug;

// src: PDB 1.10.155 (class, struct, union, enumeration, member, method, parameter and layout names of the stand-in types)
namespace hkbInternal {

struct lua_State;
struct HksObject;

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct hksInstruction
{
    unsigned int code;
};

namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
class StructInst;
class StructProto;
class InternString;
struct Method;
struct Metatable;
class UpValue;
}

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

enum Opcode
{
    HKS_OPCODE_GETFIELD = 0,
    HKS_OPCODE_TEST = 1,
    HKS_OPCODE_CALL_I = 2,
    HKS_OPCODE_CALL_C = 3,
    HKS_OPCODE_EQ = 4,
    HKS_OPCODE_EQ_BK = 5,
    HKS_OPCODE_GETGLOBAL = 6,
    HKS_OPCODE_MOVE = 7,
    HKS_OPCODE_SELF = 8,
    HKS_OPCODE_RETURN = 9,
    HKS_OPCODE_GETTABLE_S = 10,
    HKS_OPCODE_GETTABLE_N = 11,
    HKS_OPCODE_GETTABLE = 12,
    HKS_OPCODE_LOADBOOL = 13,
    HKS_OPCODE_TFORLOOP = 14,
    HKS_OPCODE_SETFIELD = 15,
    HKS_OPCODE_SETTABLE_S = 16,
    HKS_OPCODE_SETTABLE_S_BK = 17,
    HKS_OPCODE_SETTABLE_N = 18,
    HKS_OPCODE_SETTABLE_N_BK = 19,
    HKS_OPCODE_SETTABLE = 20,
    HKS_OPCODE_SETTABLE_BK = 21,
    HKS_OPCODE_TAILCALL_I = 22,
    HKS_OPCODE_TAILCALL_C = 23,
    HKS_OPCODE_TAILCALL_M = 24,
    HKS_OPCODE_LOADK = 25,
    HKS_OPCODE_LOADNIL = 26,
    HKS_OPCODE_SETGLOBAL = 27,
    HKS_OPCODE_JMP = 28,
    HKS_OPCODE_CALL_M = 29,
    HKS_OPCODE_CALL = 30,
    HKS_OPCODE_INTRINSIC_INDEX = 31,
    HKS_OPCODE_INTRINSIC_NEWINDEX = 32,
    HKS_OPCODE_INTRINSIC_SELF = 33,
    HKS_OPCODE_INTRINSIC_INDEX_LITERAL = 34,
    HKS_OPCODE_INTRINSIC_NEWINDEX_LITERAL = 35,
    HKS_OPCODE_INTRINSIC_SELF_LITERAL = 36,
    HKS_OPCODE_TAILCALL = 37,
    HKS_OPCODE_GETUPVAL = 38,
    HKS_OPCODE_SETUPVAL = 39,
    HKS_OPCODE_ADD = 40,
    HKS_OPCODE_ADD_BK = 41,
    HKS_OPCODE_SUB = 42,
    HKS_OPCODE_SUB_BK = 43,
    HKS_OPCODE_MUL = 44,
    HKS_OPCODE_MUL_BK = 45,
    HKS_OPCODE_DIV = 46,
    HKS_OPCODE_DIV_BK = 47,
    HKS_OPCODE_MOD = 48,
    HKS_OPCODE_MOD_BK = 49,
    HKS_OPCODE_POW = 50,
    HKS_OPCODE_POW_BK = 51,
    HKS_OPCODE_NEWTABLE = 52,
    HKS_OPCODE_UNM = 53,
    HKS_OPCODE_NOT = 54,
    HKS_OPCODE_LEN = 55,
    HKS_OPCODE_LT = 56,
    HKS_OPCODE_LT_BK = 57,
    HKS_OPCODE_LE = 58,
    HKS_OPCODE_LE_BK = 59,
    HKS_OPCODE_CONCAT = 60,
    HKS_OPCODE_TESTSET = 61,
    HKS_OPCODE_FORPREP = 62,
    HKS_OPCODE_FORLOOP = 63,
    HKS_OPCODE_SETLIST = 64,
    HKS_OPCODE_CLOSE = 65,
    HKS_OPCODE_CLOSURE = 66,
    HKS_OPCODE_VARARG = 67,
    HKS_OPCODE_TAILCALL_I_R1 = 68,
    HKS_OPCODE_CALL_I_R1 = 69,
    HKS_OPCODE_SETUPVAL_R1 = 70,
    HKS_OPCODE_TEST_R1 = 71,
    HKS_OPCODE_NOT_R1 = 72,
    HKS_OPCODE_GETFIELD_R1 = 73,
    HKS_OPCODE_SETFIELD_R1 = 74,
    HKS_OPCODE_NEWSTRUCT = 75,
    HKS_OPCODE_DATA = 76,
    HKS_OPCODE_SETSLOTN = 77,
    HKS_OPCODE_SETSLOTI = 78,
    HKS_OPCODE_SETSLOT = 79,
    HKS_OPCODE_SETSLOTS = 80,
    HKS_OPCODE_SETSLOTMT = 81,
    HKS_OPCODE_CHECKTYPE = 82,
    HKS_OPCODE_CHECKTYPES = 83,
    HKS_OPCODE_GETSLOT = 84,
    HKS_OPCODE_GETSLOTMT = 85,
    HKS_OPCODE_SELFSLOT = 86,
    HKS_OPCODE_SELFSLOTMT = 87,
    HKS_OPCODE_GETFIELD_MM = 88,
    HKS_OPCODE_CHECKTYPE_D = 89,
    HKS_OPCODE_GETSLOT_D = 90,
    HKS_OPCODE_GETGLOBAL_MEM = 91,
    HKS_OPCODE_MAX = 92
};

enum Metamethod
{
    M_MODE,
    M_INDEX,
    M_NEWINDEX,
    M_ADD,
    M_SUB,
    M_MUL,
    M_DIV,
    M_MOD,
    M_POW,
    M_CONCAT,
    M_LEN,
    M_UNM,
    M_LE,
    M_EQ,
    M_LT,
    M_GC,
    M_CALL,
    M_VIZ,
    M_SELF,
    N_METAMETHODS
};

enum AllocTypes
{
    Alloc_Upvalue = 0x12
};

class GenericChunkHeader
{
public:
    void setBlack() { m_flags |= 1; }

    unsigned __int64 m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

class InternString : public GenericChunkHeader
{
public:
    unsigned __int64 getLength() const { return m_lengthbits & 0x3fffffffffffffffui64; }
    const char* getData() const { return m_data; }

    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

struct Metatable
{
    StructInst* toStruct() const { return (StructInst*)((unsigned __int64)this & ~1ui64); }

    static Metatable* make(const HksObject* object);
};

struct HashTable : public ChunkHeader
{
    class Node
    {
    public:
        HksObject get_key() const { return m_key; }
        HksObject get_value() const { return m_value; }

        HksObject m_key;
        HksObject m_value;
    };

    Node* getHashPart() const { return m_hashPart; }
    unsigned int getMask() const { return m_mask; }
    const Node* getNextNodeInChain(const Node* node) const { return ((const Node* const*)m_hashPart)[-1 - (node - m_hashPart)]; }

    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    void insertNumber(lua_State* s, float key, const HksObject* value);
    HksObject getByString(const HksObject key) const;
    HksObject getByNumber(float k) const;
    HksObject getValue(const HksObject* key) const;
    void arrayInserts(lua_State* s, unsigned int start, unsigned int end, HksObject* values);
    unsigned int contiguousArraySize() const;
    void setArraySize(lua_State* s, unsigned int size);
    HksObject getNext(HksObject* key);
    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;
    HksObject getArrayValue(int k) const;
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

struct cclosure : public ChunkHeader
{
    int (*m_function)(lua_State*);
    HashTable* m_env;
    short m_numUpvalues;
    short m_flags;
    InternString* m_name;
    HksObject m_upvalues[1];
};

class UpValue : public ChunkHeader
{
public:
    HksObject m_storage;
    HksObject* loc;
    UpValue* m_next;
};

struct Method : public ChunkHeader
{
    template <class T>
    struct Array
    {
        unsigned int size;
        T* data;
    };
    struct DebugInfo;

    unsigned short num_upvals;
    unsigned short m_numRegisters;
    unsigned char num_params;
    unsigned char m_flags;
    Array<const hksInstruction> instructions;
    Array<HksObject> constants;
    Array<Method*> children;
    DebugInfo* m_debug;
};

struct HksClosure : public ChunkHeader
{
#pragma pack(push, 1)
    struct MethodCache
    {
        const HksObject* consts;
        const hksInstruction* inst;
        unsigned short m_numRegisters;
        unsigned char m_flags;
        unsigned char num_params;
    };
#pragma pack(pop)

    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    MethodCache m_cache;
    UpValue* m_upvalues[1];
};

enum StructSlotType
{
    HKS_SLOT_NORMAL,
    HKS_SLOT_META,
    HKS_SLOT_BACKING,
    HKS_SLOT_PADDING
};

class StructSlot
{
public:
    InternString* getName() const { return m_name; }
    unsigned short getProtoIndex() const { return m_protoIndex; }
    const StructProto* getProto(lua_State* s) const;

    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

class StructProto
{
public:
    InternString* getName() const { return m_name; }
    unsigned short getIndex() const { return m_protoIndex; }
    const StructSlot* getSlot(unsigned int index) const { return &m_slots[index]; }

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

namespace StructUtil {
const StructProto* findProto(lua_State* s, unsigned int index);
StructInst* newInstance(lua_State* s, const StructProto* proto, unsigned int arraySize, unsigned int hashSize);
void throwTypeError(lua_State* s, HksObjectType type, const StructProto* proto, const HksObject* obj, const char* msg, ...);
void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* obj, const char* msg, ...);

inline unsigned int posIndexToSlotIndex(unsigned int index) { return (unsigned int)(index / sizeof(HksValue) * 7 + index % sizeof(HksValue) - 1); }
inline unsigned __int64 posIndexToTypeOffset(unsigned int index) { return (index & ~(sizeof(HksValue) - 1)) * sizeof(HksValue) + (index & (sizeof(HksValue) - 1)); }
}

class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const { return (const StructProto*)m_slotStorage[1].ptr; }
    unsigned char* getStart() const { return (unsigned char*)m_slotStorage; }
    Metatable* getMetatable() const { return (Metatable*)m_slotStorage[2].ptr; }
    HashTable* getBackTable() const { return m_slotStorage[3].table; }
    HksObjectType getValueTypePosOffset(const unsigned int offset) const { return (HksObjectType)getStart()[StructUtil::posIndexToTypeOffset(offset)]; }
    void setValueTypePosOffset(const unsigned int offset, HksObjectType type) { getStart()[StructUtil::posIndexToTypeOffset(offset)] = (unsigned char)type; }
    HksValue getValuePosOffset(const unsigned int offset) const { return m_slotStorage[offset]; }
    HksObject getPosOffset(const unsigned int offset) const;
    HksObject getArrayValue(int k) const;
    unsigned int getArraySize() const;

    template <int barrier>
    void setHksObjectPosOffset(lua_State* s, const unsigned int offset, const HksObject* obj);
    HashTable* ensureBackTableForArrayInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, int index);
    HksObject getValue(const HksObject* key) const;
    HksObject getByString(const HksObject key) const;
    HksObject getByNumber(float k) const;
    HksObject getNext(HksObject* key) const;
    void struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const;
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    void insertNumber(lua_State* s, float key, const HksObject* value);

    HksValue m_slotStorage[2];
};

class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        short m_tailCallDepth;
        short m_numVarargs;
        int m_numExpectedReturns;
    };

    void popRecord(ActivationRecord* record) { m_current = record - 1; }
    void growApiStack(lua_State* s, int extra);
    HksObject* functionReturn(lua_State* s, int numReturnValues, HksObject* results, bool restoreTop, HksClosure*& out_func, const hksInstruction*& out_pc);
    void functionTailCall(lua_State* s, HksObject* function, HksObject* top);
    template <int isLua>
    HksObject* functionCall(lua_State* s, int numReturns, HksObject* function, HksObject* top, const hksInstruction* pc);
    template <int restoreTop>
    HksObject* cFunctionReturn(lua_State* s, int numReturnValues);
    int getCurrentNumVarArgs() const { return m_current->m_numVarargs; }

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

class GarbageCollector
{
public:
    void writeBarrierNewObject(UpValue* _new);
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);

    uint8_t unk00[0x60];
    int m_phase;
    uint8_t unk64[0xec];
};

struct UserData : public ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

class StaticStringCache
{
public:
    HksObject getRegister(int index) { return m_objects[index]; }

    HksObject m_objects[41];
};

struct HksGlobal
{
    uint8_t unk000[0x58];
    GarbageCollector m_collector;
    uint8_t unk1a8[0x20];
    HksObject m_registry;
    StructProto** m_structProtos;
    uint8_t unk1e0[0x28];
    StaticStringCache m_staticStringCache;
    uint8_t unk498[0x110];
};

struct DebugHook
{
    void (*m_callback)(lua_State*, lua_Debug*);
    int m_mask;
    int m_count;
    int m_counter;
    bool m_inuse;
    const hksInstruction* m_prevPC;
};

struct CallSite;
}

struct lua_State : public hks::ChunkHeader
{
    enum Status
    {
        NEW = 1,
        RUNNING = 2,
        YIELDED = 3,
        DEAD_ERROR = 4
    };

    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
};

int hksi_luaL_error(lua_State* s, const char* fmt, ...);
const char* hksi_lua_typename(lua_State* s, int type);
void hksi_lua_concat(lua_State* s, int n);
}

namespace hkbInternal {
namespace ktl {
template <class T>
inline T kmin(const T a, const T b) { return a < b ? a : b; }
template <class T>
inline T kmin(const T a, const T b, const T c) { return kmin(kmin(a, b), c); }
}

// Values cross these helpers by value: a register copy of an object, or the object made from one.
inline HksObject MakeRegister(const HksObject object) { return object; }
inline HksObject MakeObject(const HksObject reg) { return reg; }
inline HksObject MakeRegister(const HksObjectType type, const HksValue value)
{
    HksObject reg;
    reg.t = type & 0xf;
    reg.v = value;
    return reg;
}
inline HksObject MakeNumber(const float val)
{
    HksObject reg;
    reg.v.number = val;
    reg.t = TNUMBER;
    return reg;
}
inline HksObjectType RegType(const HksObject reg) { return (HksObjectType)(reg.t & 0xf); }
inline void* RegPointer(const HksObject reg) { return reg.v.ptr; }
inline hks::HashTable* RegTable(const HksObject reg) { return (hks::HashTable*)RegPointer(reg); }
inline hks::StructInst* RegStruct(const HksObject reg) { return (hks::StructInst*)RegPointer(reg); }
inline hks::UserData* RegUserdata(const HksObject reg) { return (hks::UserData*)RegPointer(reg); }
inline hks::InternString* RegString(const HksObject reg) { return (hks::InternString*)RegPointer(reg); }
inline float RegNumber(const HksObject reg) { return reg.v.number; }
inline int RegBoolean(const HksObject reg) { return reg.v.boolean; }
inline void hks_obj_newnil(HksObject* ret) { ret->t = TNIL; }
inline void hks_obj_newboolean(int b, HksObject* ret)
{
    ret->t = TBOOLEAN;
    ret->v.boolean = b != 0;
}
inline void hks_obj_newnumber(float n, HksObject* ret)
{
    ret->v.number = n;
    ret->t = TNUMBER;
}
inline int hks_obj_toboolean(const HksObject* obj)
{
    HksObjectType type = (HksObjectType)(obj->t & 0xf);
    if (type == TNIL || (type == TBOOLEAN && obj->v.boolean == 0))
        return 0;
    return 1;
}

namespace hks {
inline bool string_equal(const HksObject a, const HksObject b)
{
    return RegType(a) == RegType(b) && a.v.str == b.v.str;
}
inline HksObject* R_A(unsigned int inst, HksObject* fp) { return fp + ((unsigned short)inst & 0xff); }
inline HksObject* R_B(unsigned int inst, HksObject* fp) { return fp + ((inst >> 17) & 0xff); }
inline HksObject* R_C(unsigned int inst, HksObject* fp) { return fp + ((inst >> 8) & 0xff); }
inline const HksObject* K_BX(unsigned int inst, const HksObject* consts) { return consts + ((inst >> 8) & 0x1ffff); }
// Q14: RK_B and RK_C are forced inline, as the game inlines them at every call in this loop.
__forceinline const HksObject* RK_B(unsigned int inst, const HksObject* consts, HksObject* fp)
{
    int index = (inst >> 17) & 0x1ff;
    const HksObject* object = index >= 0x100 ? consts + (index & 0xff) : fp + index;
    return object;
}
__forceinline const HksObject* RK_C(unsigned int inst, const HksObject* consts, HksObject* fp)
{
    int index = (inst >> 8) & 0x1ff;
    const HksObject* object = index >= 0x100 ? consts + (index & 0xff) : fp + index;
    return object;
}

inline int toboolean_reg(const HksObject o)
{
    if (RegType(o) == TNIL || (RegType(o) == TBOOLEAN && RegBoolean(o) == 0))
        return 0;
    return 1;
}
extern const HksObject hkbInternal_hks_NilValue; // src: PDB 1.10.155 hkbInternal::hks::NilValue
inline HksObject StructInst::getArrayValue(int k) const
{
    if (getBackTable())
        return getBackTable()->getArrayValue(k);
    return hkbInternal_hks_NilValue;
}
inline unsigned int StructInst::getArraySize() const
{
    return getBackTable() ? getBackTable()->contiguousArraySize() : 0;
}
inline HksObject StructInst::getByNumber(float k) const
{
    if (getBackTable())
        return getBackTable()->getByNumber(k);
    return hkbInternal_hks_NilValue;
}
inline HksObject StructInst::getPosOffset(const unsigned int offset) const
{
    return MakeRegister(getValueTypePosOffset(offset), getValuePosOffset(offset));
}

inline HksObject*& S_API_STACK_TOP(lua_State* s) { return s->m_apistack.top; }
inline HksObject*& S_API_STACK_BASE(lua_State* s) { return s->m_apistack.base; }
inline HksObject S_API_STACK_POP(lua_State* s)
{
    HksObject obj = *(S_API_STACK_TOP(s) - 1);
    --S_API_STACK_TOP(s);
    return obj;
}
inline void S_API_STACK_PUSH_KR(lua_State* s, const HksObject obj1, const HksObject obj2, const HksObject obj3)
{
    HksObject* top = S_API_STACK_TOP(s);
    top[0] = MakeObject(obj1);
    top[1] = MakeObject(obj2);
    top[2] = MakeObject(obj3);
    S_API_STACK_TOP(s) = top + 3;
}
inline void S_API_STACK_PUSH(lua_State* s, const HksObject& obj1, const HksObject& obj2, const HksObject& obj3)
{
    HksObject* top = S_API_STACK_TOP(s);
    HksObject o1 = obj1;
    HksObject o2 = obj2;
    HksObject o3 = obj3;
    top[0] = o1;
    top[1] = o2;
    top[2] = o3;
    S_API_STACK_TOP(s) = top + 3;
}
inline bool stateCheckStack(lua_State* s, int extra) { return s->m_apistack.top + extra > s->m_apistack.alloc_top; }

HksObject gettable_event_outofline_table(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_outofline_struct(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_outofline_other(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_table(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_struct(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_other(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_string_outofline_tail(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, const HksObject h, unsigned int counter);
void settable_event_outofline(lua_State* s, const HksObject table, const HksObject* key, const HksObject* value, const hksInstruction* PC, unsigned int counter);
void settable_event_outofline_string(lua_State* s, const HksObject table, InternString* key, const HksObject* value, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_table(lua_State* s, const HksObject table, float key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_struct(lua_State* s, const HksObject table, float key, const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_other(lua_State* s, const HksObject table, float key, const hksInstruction* PC, unsigned int counter);
void settable_event_outofline_number(lua_State* s, const HksObject table, float key, const HksObject* value, const hksInstruction* PC, unsigned int counter);
void specialize_getfield_for_struct(unsigned int* pc, const HksObject table, const HksObject key);
unsigned int SET_INSN_OPCODE(unsigned int insn, unsigned int opcode);

__forceinline HksObject gettable_event_number(lua_State* s, const HksObject table, float key, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        {
            HksObject v = RegTable(table)->getByNumber(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_number_outofline_table(s, table, key, PC, counter);
    }
    else if (RegType(table) == TSTRUCT)
    {
        {
            HksObject v = RegStruct(table)->getByNumber(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_number_outofline_struct(s, table, key, PC, counter);
    }
    return gettable_event_number_outofline_other(s, table, key, PC, counter);
}

__forceinline void settable_event_number(lua_State* s, const HksObject table, float key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        HashTable* t = RegTable(table);
        if (!t->m_meta)
        {
            t->insertNumber(s, key, value);
            return;
        }
    }
    else if (RegType(table) == TSTRUCT)
    {
        StructInst* st = RegStruct(table);
        if (!st->getMetatable())
        {
            st->insertNumber(s, key, value);
            return;
        }
    }
    settable_event_outofline_number(s, table, key, value, PC, counter);
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline HksObject gettable_event(lua_State* s, const HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        {
            HksObject v = RegTable(table)->getValue(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_outofline_table(s, table, key, PC, counter);
    }
    else if (RegType(table) == TSTRUCT)
    {
        {
            HksObject v = RegStruct(table)->getValue(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_outofline_struct(s, table, key, PC, counter);
    }
    return gettable_event_outofline_other(s, table, key, PC, counter);
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline HksObject gettable_event_string(lua_State* s, const HksObject table, const HksObject key, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        {
            HksObject v = RegTable(table)->getByString(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_string_outofline_table(s, table, key, PC, counter);
    }
    else if (RegType(table) == TSTRUCT)
    {
        {
            HksObject v = RegStruct(table)->getByString(key);
            if (RegType(v) != TNIL)
                return v;
        }
        return gettable_event_string_outofline_struct(s, table, key, PC, counter);
    }
    return gettable_event_string_outofline_other(s, table, key, PC, counter);
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline void settable_event(lua_State* s, const HksObject table, const HksObject* key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        HashTable* t = RegTable(table);
        if (!t->m_meta)
        {
            t->tableInsert(s, key, value);
            return;
        }
    }
    else if (RegType(table) == TSTRUCT)
    {
        StructInst* st = RegStruct(table);
        if (!st->getMetatable())
        {
            st->insert(s, key, value);
            return;
        }
    }
    settable_event_outofline(s, table, key, value, PC, counter);
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline void settable_event_string(lua_State* s, const HksObject table, InternString* key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (RegType(table) == TTABLE)
    {
        HashTable* t = RegTable(table);
        if (!t->m_meta)
        {
            t->insertString(s, key, value);
            return;
        }
    }
    else if (RegType(table) == TSTRUCT)
    {
        StructInst* st = RegStruct(table);
        if (!st->getMetatable())
        {
            st->insertString(s, key, value);
            return;
        }
    }
    settable_event_outofline_string(s, table, key, value, PC, counter);
}

int stringToNumber(const char* str, unsigned __int64 length, float& result);
inline int tonumber(const HksObject* o, float* dd)
{
    HksObjectType type = (HksObjectType)(o->t & 0xf);
    if (type == TNUMBER)
    {
        *dd = o->v.number;
        return 0;
    }
    if (type == TSTRING)
    {
        float temp;
        if (stringToNumber(o->v.str->getData(), o->v.str->getLength(), temp))
        {
            *dd = temp;
            return 0;
        }
    }
    return 1;
}

inline int equalTObject(const HksObject* o1, const HksObject* o2)
{
    HksObjectType type = (HksObjectType)(o1->t & 0xf);
    if (type != (o2->t & 0xf))
        return 0;
    switch (type)
    {
    case TNIL:
        return 1;
    case TBOOLEAN:
        return o1->v.boolean == o2->v.boolean;
    case TNUMBER:
        return o1->v.number == o2->v.number;
    default:
        return o1->v.ptr == o2->v.ptr;
    }
}

inline void GC_WRITE_BARRIER(GarbageCollector& gc, const ChunkHeader* to, const HksObject* from)
{
    if (gc.m_phase == 1)
        gc.writeBarrier(to, from);
}
inline void GarbageCollector::writeBarrierNewObject(UpValue* _new)
{
    if (m_phase == 1)
        _new->setBlack();
}

// Q14: forced inline, as the game inlines it at every call here.
__forceinline int callCFunction(lua_State* s, const cclosure* cc)
{
    int (*const function)(lua_State*) = cc->m_function;
    if (++s->m_numberOfCCalls > 128)
        hksi_luaL_error(s, "C stack overflow: too many (%d) nested C function calls.\n", 128);
    int n = function(s);
    --s->m_numberOfCCalls;
    return n;
}

// Symbols of the arithmetic operators for error messages.
extern const char* hkbInternal_hks_OpcodeAdd_name;
extern const char* hkbInternal_hks_OpcodeSub_name;
extern const char* hkbInternal_hks_OpcodeMul_name;
extern const char* hkbInternal_hks_OpcodeDiv_name;
extern const char* hkbInternal_hks_OpcodeMod_name;
extern const char* hkbInternal_hks_OpcodePow_name;
extern const char* hkbInternal_hks_OpcodeUnm_name;

struct OpcodeAdd
{
    enum { event = M_ADD };
    static float go(float a, float b) { return a + b; }
    static const char* name() { return hkbInternal_hks_OpcodeAdd_name; }
};
struct OpcodeSub
{
    enum { event = M_SUB };
    static float go(float a, float b) { return a - b; }
    static const char* name() { return hkbInternal_hks_OpcodeSub_name; }
};
struct OpcodeMul
{
    enum { event = M_MUL };
    static float go(float a, float b) { return a * b; }
    static const char* name() { return hkbInternal_hks_OpcodeMul_name; }
};
struct OpcodeDiv
{
    enum { event = M_DIV };
    static float go(float a, float b) { return a / b; }
    static const char* name() { return hkbInternal_hks_OpcodeDiv_name; }
};
struct OpcodeMod
{
    enum { event = M_MOD };
    static float go(float a, float b) { return a - floorf(a / b) * b; }
    static const char* name() { return hkbInternal_hks_OpcodeMod_name; }
};
struct OpcodePow
{
    enum { event = M_POW };
    static float go(float a, float b) { return powf(a, b); }
    static const char* name() { return hkbInternal_hks_OpcodePow_name; }
};
struct OpcodeUnm
{
    enum { event = M_UNM };
    static float go(float a, float) { return -a; }
    static const char* name() { return hkbInternal_hks_OpcodeUnm_name; }
};

void callBinaryHandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op, const hksInstruction* pc);

// Arithmetic on operands that are not both numbers: numeric strings first, then the metamethod.
// @f4-second-body 0x141a45b80
// @f4-second-body 0x141a45cd0
// @f4-second-body 0x141a45e20
// @f4-second-body 0x141a45fb0
// @f4-second-body 0x141a46100
// @f4-second-body 0x141a46260
// @f4-second-body 0x141a463b0
template <class Op>
HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC)
{
    float a;
    float b;
    if (tonumber(&left, &a) == 0 && tonumber(&right, &b) == 0)
        return MakeNumber(Op::go(a, b));
    if (stateCheckStack(s, 3))
        s->m_callStack.growApiStack(s, 3);
    callBinaryHandler(s, &left, &right, (Metamethod)Op::event, Op::name(), PC);
    return S_API_STACK_POP(s);
}

inline HksObject* CallStack::functionReturn(lua_State* s, int numReturnValues, HksObject* results, bool restoreTop, HksClosure*& out_func, const hksInstruction*& out_pc)
{
    ActivationRecord* record = m_current;
    unsigned int numExpected = record->m_numExpectedReturns;
    unsigned int numReturns = ktl::kmin<unsigned int>((unsigned int)(s->m_apistack.top - results), numReturnValues, numExpected);
    HksObject* destination = s->m_apistack.base - (record->m_numVarargs + 1);
    for (unsigned int i = 0; i < numReturns; ++i)
        destination[i] = results[i];
    HksObject* base = record->m_base;
    HksClosure* func = 0;
    if (restoreTop)
        func = base[-1].v.closure;
    HksObject* top;
    if (numExpected != -1)
    {
        if (restoreTop)
            top = base + func->m_cache.m_numRegisters + record->m_numVarargs;
        else
            top = destination + numExpected;
        for (HksObject* result = destination + numReturns; result < top; ++result)
            hks_obj_newnil(result);
    }
    else
        top = destination + numReturns;
    out_func = func;
    out_pc = record->m_returnAddress;
    s->m_apistack.base = base;
    s->m_apistack.top = top;
    popRecord(record);
    return base;
}

inline UpValue* closureGetUpValue(const HksClosure* closure, int n) { return closure->m_upvalues[n]; }
inline void closureSetUpValue(HksClosure* closure, int n, UpValue* upval) { closure->m_upvalues[n] = upval; }

}
}

namespace hkbInternal {
namespace hks {
// @f4-second-body 0x141a0df00
const StructProto* StructUtil::findProto(lua_State* s, unsigned int index)
{
    return s->m_global->m_structProtos[index - 1];
}

// Hash of a pointer that is aligned to eight bytes.
static unsigned int hkbInternal_hks_STRING_HASH(unsigned int mask, const void* pointer)
{
    unsigned __int64 bits = (unsigned __int64)pointer;
    return (unsigned int)((((bits >> 3 ^ bits) >> 5) ^ bits) & mask);
}
static unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int mask, int number)
{
    return mask & number;
}
// @f4-second-body 0x141a36e50
static unsigned int HASH_NUMBER(unsigned int mask, float number)
{
    return hkbInternal_hks_HASH_INTEGER(mask, (int)number);
}
// @f4-second-body 0x141a1baa0
HksObject HashTable::getByString(const HksObject key) const
{
    if (m_hashPart)
    {
        const Node* node = m_hashPart + hkbInternal_hks_STRING_HASH(m_mask, RegString(key));
        do
        {
            if (string_equal(node->m_key, key))
                return node->m_value;
            node = getNextNodeInChain(node);
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}
// @f4-second-body 0x141a1bb70
HksObject HashTable::getByNumber(float k) const
{
    if (m_arrayPart)
    {
        const int index = (int)k;
        if ((float)index == k)
        {
            const unsigned int arrayIndex = index - 1;
            if (arrayIndex < m_arraySize)
                return m_arrayPart[arrayIndex];
        }
    }
    if (m_hashPart)
    {
        const Node* node = m_hashPart + HASH_NUMBER(m_mask, k);
        do
        {
            const HksObject key = node->get_key();
            if (RegType(key) == TNUMBER && RegNumber(key) == k)
                return node->m_value;
            node = getNextNodeInChain(node);
        } while (node);
    }
    return hkbInternal_hks_NilValue;
}
}
}

namespace hkbInternal {
namespace hks {
// src: PDB 1.10.155 hkbInternal::hks::floatingpointbyte2uint
static unsigned int hkbInternal_hks_floatingpointbyte2uint(unsigned char input)
{
    if ((input & 0xf8) == 0)
        return input & 7;
    return ((input & 7) + 8) * (1 << ((input >> 3) - 1));
}
// @f4-second-body 0x141a31e70
// Puts back the instruction that specialize_getfield_for_struct replaced.
static void hkbInternal_hks_despecialize_from_struct(unsigned int* pc)
{
    const unsigned int original = pc[2];
    pc[1] = HKS_OPCODE_DATA << 25;
    pc[2] = HKS_OPCODE_DATA << 25;
    pc[0] = original;
}

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m);

inline Metatable* Metatable::make(const HksObject* object)
{
    const int type = object->t & 0xf;
    if (type == TNIL)
        return 0;
    if (type == TSTRUCT)
        return (Metatable*)((unsigned __int64)object->v.tstruct | 1);
    return (Metatable*)object->v.table;
}

inline Metatable* getmetatable(lua_State* s, const HksObject* object)
{
    const int type = RegType(*object);
    switch (type)
    {
    case TTABLE:
        return RegTable(*object)->m_meta;
    case TSTRUCT:
        return RegStruct(*object)->getMetatable();
    case TUSERDATA:
        return RegUserdata(*object)->m_meta;
    default:
    {
        HksObject meta;
        meta = s->m_global->m_registry.v.table->getByString(s->m_global->m_staticStringCache.getRegister(type + 27));
        return Metatable::make(&meta);
    }
    }
}

// src: PDB 1.10.155 hkbInternal::hks::getBinaryHandler
static HksObject hkbInternal_hks_getBinaryHandler(lua_State* s, const HksObject* op, Metamethod event)
{
    Metatable* meta = getmetatable(s, op);
    if (!meta)
        return hkbInternal_hks_NilValue;
    return HKS_METATABLE_GET(s, meta, event);
}

HksObject getcomphandler(lua_State* s, const HksObject* op1, const HksObject* op2, Metamethod event)
{
    if ((op1->t & 0xf) != (op2->t & 0xf))
        return hkbInternal_hks_NilValue;
    const HksObject handler1 = hkbInternal_hks_getBinaryHandler(s, op1, event);
    if (RegType(handler1) == TNIL)
        return hkbInternal_hks_NilValue;
    const HksObject handler2 = hkbInternal_hks_getBinaryHandler(s, op2, event);
    if (RegType(handler2) == TNIL || ((handler1.t ^ handler2.t) & 0xf) != 0 || handler1.v.native != handler2.v.native)
        return hkbInternal_hks_NilValue;
    return handler1;
}
}
}

// Operand fields of an instruction word.
#define GET_OPCODE(insn) ((unsigned short)((insn) >> 25) & 0x7fu)
#define GET_OPERAND_A(insn) ((unsigned short)(insn) & 0xff)
#define GET_OPERAND_B(insn) ((insn) >> 17 & 0xff)
#define GET_OPERAND_C(insn) ((insn) >> 8 & 0xff)
#define GET_OPERAND_CK(insn) ((insn) >> 8 & 0x1ff)
#define GET_OPERAND_BX(insn) ((insn) >> 8 & 0x1ffff)
#define GET_OPERAND_SBX(insn) ((int)GET_OPERAND_BX(insn) - 0xffff)

void hkbLuaInterpreterCheck(hkbInternal::lua_State* s);

namespace hkbInternal {
int vm_intern_inext(lua_State* s);
int vm_intern_next(lua_State* s);
int hks_next_placeholder(lua_State* s); // src: PDB 1.10.155 hkbInternal::hks_next_placeholder
void hksi_lua_settop(lua_State* s, int index); // src: PDB 1.10.155 hkbInternal::hksi_lua_settop

namespace hks {
HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* arg_end);
void closePendingUpvalues(lua_State* s, HksObject* lfp);
int compareString(InternString* o1, InternString* o2);
HksObject getrelhandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op);
HksObject getcomphandler(lua_State* s, const HksObject* op1, const HksObject* op2, Metamethod event);
void callBinaryHandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op, const hksInstruction* pc);
void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* pc);
HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* globals);
void* getMemoryNoSweep(lua_State* s, unsigned __int64 size, AllocTypes allocType);
}
}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// The instruction pointer has to stay inside the running method's code, on an instruction boundary.
// Q14: forced inline, as the game inlines it at every step of the secure loop.
__forceinline bool validInstructionPointer(const HksClosure* closure, const hksInstruction* pc)
{
    return pc >= closure->m_method->instructions.data && pc <= closure->m_method->instructions.data + closure->m_method->instructions.size && (pc - closure->m_method->instructions.data) % sizeof(hksInstruction) == 0;
}

// Byte code that is shared between states must not be rewritten; in the secure mode every step is checked as well.
enum BytecodeSharingMode
{
    BYTECODE_SHARING_OFF = 0,
    BYTECODE_SHARING_ON = 1,
    BYTECODE_SHARING_SECURE = 2
};

#define CHECK_INSTRUCTION_POINTER() if (sharing == BYTECODE_SHARING_SECURE) { if (!validInstructionPointer(closure, pc)) { hksi_luaL_error(s, "VM Kernel error: invalid instruction pointer."); return 0; } }
#define ADVANCE_INSTRUCTION_POINTER(count) pc += (count); CHECK_INSTRUCTION_POINTER()


// Runs byte code of the current closure until the call that started it returns.
int hkbInternal_hks_execute_0(lua_State* s, const hksInstruction* init_pc, int call_depth)
{
    const BytecodeSharingMode sharing = BYTECODE_SHARING_OFF;
    hkbLuaInterpreterCheck(s);

    HksObject* base = S_API_STACK_BASE(s);
    HksClosure* closure = base[-1].v.closure;
    const HksObject* consts = closure->m_cache.consts;
    HksObject* call_top = 0;
    HksObject* tailcall_top = 0;
    HksObject* cache;
    const hksInstruction* pc = init_pc;
    CHECK_INSTRUCTION_POINTER();

    HksObject R1 = MakeRegister(hkbInternal_hks_NilValue);
    for (;;)
    {
        unsigned int insn = pc->code;
        ADVANCE_INSTRUCTION_POINTER(1);
        HksObject* ra = R_A(insn, base);
        switch (GET_OPCODE(insn))
        {
        case HKS_OPCODE_GETFIELD:
            R1 = MakeRegister(*R_B(insn, base));
        case HKS_OPCODE_GETFIELD_R1:
        {
            int c = GET_OPERAND_C(insn);
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject key = MakeRegister(consts[c]);
                if (RegType(R1) == TSTRUCT)
                {
                    specialize_getfield_for_struct((unsigned int*)&pc[-1].code, R1, key);
                    ADVANCE_INSTRUCTION_POINTER(-1);
                    break;
                }
            }
            const HksObject result = MakeRegister(gettable_event_string(s, R1, MakeRegister(consts[c]), pc, 0x20));
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = MakeObject(result);
            R1 = result;
            ADVANCE_INSTRUCTION_POINTER(2);
            break;
        }
        case HKS_OPCODE_GETFIELD_MM:
        {
            const HksObject object = MakeRegister(*R_B(insn, base));
            int c = GET_OPERAND_C(insn);
            const HksObject result = MakeRegister(gettable_event_string(s, object, MakeRegister(consts[c]), pc, 0x20));
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = MakeObject(result);
            R1 = result;
            ADVANCE_INSTRUCTION_POINTER(2);
            break;
        }
        case HKS_OPCODE_CHECKTYPE:
        {
            unsigned int expected = GET_OPERAND_BX(insn);
            unsigned int actual = ra->t & 0xf;
            if (actual == TNIL || actual == expected)
                break;
            StructUtil::throwTypeError(s, (HksObjectType)expected, 0, ra, "Type check failed:");
            break;
        }
        case HKS_OPCODE_CHECKTYPES:
        {
            const StructProto* proto = StructUtil::findProto(s, GET_OPERAND_BX(insn));
            unsigned int actual = ra->t & 0xf;
            if (actual == TNIL || (actual == TSTRUCT && ra->v.tstruct->getProto() == proto))
                break;
            StructUtil::throwTypeError(s, TSTRUCT, proto, ra, "Type check failed:");
            break;
        }
        case HKS_OPCODE_GETSLOT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            *ra = MakeObject(inst->getPosOffset(position));
            break;
        }
        case HKS_OPCODE_SELFSLOT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            ra[1] = *rb;
            *ra = MakeObject(inst->getPosOffset(position));
            break;
        }
        case HKS_OPCODE_SELFSLOTMT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            ra[1] = *rb;
            const hksInstruction* end = pc + count + 1;
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                if (position != 0 && inst->getValueTypePosOffset(position) != TNIL)
                {
                    *ra = MakeObject(inst->getPosOffset(position));
                    goto selfslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                    goto selfslotmt_nil;
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if (RegType(next) == TNIL)
                    goto selfslotmt_nil;
                inst = RegStruct(next);
            }
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                *ra = MakeObject(inst->getPosOffset(position));
            }
            goto selfslotmt_done;
        selfslotmt_nil:
            hks_obj_newnil(ra);
        selfslotmt_done:
            pc = end;
            CHECK_INSTRUCTION_POINTER();
            break;
        }
        case HKS_OPCODE_GETTABLE_S:
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject* key = RK_C(insn, consts, base);
                if ((key->t & 0xf) != TSTRING)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_GETTABLE_N);
                    break;
                }
                const HksObject object = MakeRegister(*R_B(insn, base));
                HksObject value = gettable_event_string(s, object, MakeRegister(*key), pc, 0x20);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = MakeObject(value);
                ADVANCE_INSTRUCTION_POINTER(2);
                break;
            }
        case HKS_OPCODE_GETTABLE_N:
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject* key = RK_C(insn, consts, base);
                if ((key->t & 0xf) != TNUMBER)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_GETTABLE);
                    break;
                }
                float number = key->v.number;
                const HksObject object = MakeRegister(*R_B(insn, base));
                HksObject value = gettable_event_number(s, object, number, pc, 0x20);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = MakeObject(value);
                ADVANCE_INSTRUCTION_POINTER(2);
                break;
            }
        case HKS_OPCODE_GETTABLE:
        {
            const HksObject object = MakeRegister(*R_B(insn, base));
            const HksObject* key = RK_C(insn, consts, base);
            HksObject value = gettable_event(s, object, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = MakeObject(value);
            ADVANCE_INSTRUCTION_POINTER(2);
            break;
        }
        case HKS_OPCODE_GETSLOTMT:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            const hksInstruction* end = pc + count + 1;
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                if (position != 0 && inst->getValueTypePosOffset(position) != TNIL)
                {
                    *ra = MakeObject(inst->getPosOffset(position));
                    goto getslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                    goto getslotmt_nil;
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if (RegType(next) == TNIL)
                    goto getslotmt_nil;
                inst = RegStruct(next);
            }
            {
                unsigned int position = GET_OPERAND_A(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                *ra = MakeObject(inst->getPosOffset(position));
            }
            goto getslotmt_done;
        getslotmt_nil:
            hks_obj_newnil(ra);
        getslotmt_done:
            pc = end;
            CHECK_INSTRUCTION_POINTER();
            break;
        }
        case HKS_OPCODE_SETSLOTMT:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned __int64 count = (insn >> 17) & 0xf;
            const HksObject* value = RK_C(insn, consts, base);
            StructInst* inst = ra->v.tstruct;
            unsigned int expected = (insn >> 21) & 0xf;
            const StructProto* proto = 0;
            if (expected == TSTRUCT)
            {
                proto = StructUtil::findProto(s, GET_OPERAND_BX(pc->code));
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            const hksInstruction* end = pc + count + 1;
            unsigned int actual = value->t & 0xf;
            if (expected != TNIL && actual != TNIL && (expected != actual || (expected == TSTRUCT && value->v.tstruct->getProto() != proto)))
                StructUtil::throwTypeError(s, (HksObjectType)expected, proto, value, "Invalid type on assignment of in instance of '%s': ", inst->getProto()->getName()->getData());
            for (unsigned __int64 i = 0; i < count; ++i)
            {
                unsigned int slotPosition = GET_OPERAND_A(pc->code);
                unsigned int metaPosition = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
                if (slotPosition != 0 && inst->getValueTypePosOffset(slotPosition) != TNIL)
                {
                    inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                    goto setslotmt_done;
                }
                const Metatable* meta = inst->getMetatable();
                if (!meta)
                {
                    if (slotPosition != 0)
                    {
                        inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                        goto setslotmt_done;
                    }
                    hksi_luaL_error(s, "attempt to set a non-existant slot on a structure");
                }
                HksObject next = meta->toStruct()->getPosOffset(metaPosition);
                if (RegType(next) == TNIL && slotPosition != 0)
                {
                    inst->setHksObjectPosOffset<1>(s, slotPosition, value);
                    goto setslotmt_done;
                }
                if (RegType(next) == TNIL)
                    hksi_luaL_error(s, "attempt to set a non-existant slot on a structure");
                inst = RegStruct(next);
            }
            inst->setHksObjectPosOffset<1>(s, GET_OPERAND_A(pc->code), value);
        setslotmt_done:
            pc = end;
            CHECK_INSTRUCTION_POINTER();
            break;
        }
        case HKS_OPCODE_MOVE:
            R1 = MakeRegister(*R_B(insn, base));
            *ra = MakeObject(R1);
            break;
        case HKS_OPCODE_ADD:
        case HKS_OPCODE_ADD_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeAdd::go(left->v.number, right->v.number), ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeAdd>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_SUB:
        case HKS_OPCODE_SUB_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                float a = left->v.number;
                float b = right->v.number;
                float number = OpcodeSub::go(a, b);
                hks_obj_newnumber(number, ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeSub>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_MUL:
        case HKS_OPCODE_MUL_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                float number = OpcodeMul::go(left->v.number, right->v.number);
                hks_obj_newnumber(number, ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeMul>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_DIV:
        case HKS_OPCODE_DIV_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                float a = left->v.number;
                float b = right->v.number;
                float number = OpcodeDiv::go(a, b);
                hks_obj_newnumber(number, ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeDiv>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_MOD:
        case HKS_OPCODE_MOD_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            float a = left->v.number;
            float b = right->v.number;
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                hks_obj_newnumber(OpcodeMod::go(a, b), ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeMod>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_POW:
        case HKS_OPCODE_POW_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            if (((left->t & 0xf) == TNUMBER) & ((right->t & 0xf) == TNUMBER))
            {
                float a = left->v.number;
                float b = right->v.number;
                float number = OpcodePow::go(a, b);
                hks_obj_newnumber(number, ra);
                break;
            }
            HksObject result = operator_outofline<OpcodePow>(s, *left, *right, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_UNM:
        {
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNUMBER)
            {
                hks_obj_newnumber(OpcodeUnm::go(rb->v.number, 0.0f), ra);
                break;
            }
            HksObject result = operator_outofline<OpcodeUnm>(s, *rb, *rb, pc);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = result;
            break;
        }
        case HKS_OPCODE_SETSLOTN:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            ra->v.tstruct->setValueTypePosOffset(position, TNIL);
            break;
        }
        case HKS_OPCODE_SETSLOTS:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = R_C(insn, base);
            unsigned int position = GET_OPERAND_B(insn);
            StructInst* inst = ra->v.tstruct;
            unsigned int protoIndex = GET_OPERAND_BX(pc->code);
            ADVANCE_INSTRUCTION_POINTER(1);
            unsigned int actual = value->t & 0xf;
            if (actual == TNIL || (actual == TSTRUCT && value->v.tstruct->getProto()->getIndex() == protoIndex))
                inst->setHksObjectPosOffset<1>(s, position, value);
            else
            {
                const StructProto* expectedProto = inst->getProto();
                const char* ownerName = expectedProto->getName()->getData();
                const StructSlot* slot = expectedProto->getSlot(StructUtil::posIndexToSlotIndex(position));
                StructUtil::throwTypeError(s, TSTRUCT, StructUtil::findProto(s, slot->getProtoIndex()), value, "Type check failed on assigning to slot '%s' of structure '%s':", slot->getName()->getData(), ownerName);
            }
            break;
        }
        case HKS_OPCODE_SETSLOT:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = RK_C(insn, consts, base);
            unsigned int position = GET_OPERAND_B(insn);
            StructInst* inst = ra->v.tstruct;
            unsigned int expected = GET_OPERAND_BX(pc->code);
            ADVANCE_INSTRUCTION_POINTER(1);
            unsigned int actual = value->t & 0xf;
            if (actual == TNIL || actual == expected)
                inst->setHksObjectPosOffset<1>(s, position, value);
            else
            {
                const StructProto* expectedProto = inst->getProto();
                const char* ownerName = expectedProto->getName()->getData();
                const StructSlot* slot = expectedProto->getSlot(StructUtil::posIndexToSlotIndex(position));
                StructUtil::throwTypeError(s, slot, value, "Type check failed on assigning to slot '%s' of structure '%s':", slot->getName()->getData(), ownerName);
            }
            break;
        }
        case HKS_OPCODE_SETSLOTI:
        {
            if ((ra->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            const HksObject* value = RK_C(insn, consts, base);
            unsigned int position = GET_OPERAND_B(insn);
            ra->v.tstruct->setHksObjectPosOffset<1>(s, position, value);
            break;
        }
        case HKS_OPCODE_SETFIELD:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_SETFIELD_R1:
        {
            const HksObject* value = RK_C(insn, consts, base);
            int b = GET_OPERAND_B(insn);
            settable_event_string(s, R1, consts[b].v.str, value, pc, 0x20);
            base = S_API_STACK_BASE(s);
            break;
        }
        case HKS_OPCODE_SETTABLE_S:
        case HKS_OPCODE_SETTABLE_S_BK:
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject* key = RK_B(insn, consts, base);
                if ((key->t & 0xf) != TSTRING)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_SETTABLE_N);
                    break;
                }
                const HksObject* value = RK_C(insn, consts, base);
                settable_event_string(s, MakeRegister(*ra), key->v.str, value, pc, 0x20);
                base = S_API_STACK_BASE(s);
                break;
            }
        case HKS_OPCODE_SETTABLE_N:
        case HKS_OPCODE_SETTABLE_N_BK:
            if (sharing == BYTECODE_SHARING_OFF)
            {
                const HksObject* key = RK_B(insn, consts, base);
                if ((key->t & 0xf) != TNUMBER)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_SETTABLE);
                    break;
                }
                const HksObject* value = RK_C(insn, consts, base);
                settable_event_number(s, MakeRegister(*ra), key->v.number, value, pc, 0x20);
                base = S_API_STACK_BASE(s);
                break;
            }
        case HKS_OPCODE_SETTABLE:
        case HKS_OPCODE_SETTABLE_BK:
        {
            const HksObject* key = RK_B(insn, consts, base);
            const HksObject* value = RK_C(insn, consts, base);
            settable_event(s, MakeRegister(*ra), key, value, pc, 0x20);
            base = S_API_STACK_BASE(s);
            break;
        }
        case HKS_OPCODE_CALL_I:
            if (sharing != BYTECODE_SHARING_OFF)
                goto call_any;
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_CALL_I_R1:
            if (sharing != BYTECODE_SHARING_OFF)
                goto call_any;
        call_ifunction:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                if (RegType(R1) != TIFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_CALL_C);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            int nresults = GET_OPERAND_C(insn) - 1;
            HksObject* arg_end;
            if (call_top)
            {
                arg_end = call_top;
                call_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            ++call_depth;
            closure = ra->v.closure;
            base = s->m_callStack.functionCall<1>(s, nresults, ra, arg_end, pc);
            consts = closure->m_cache.consts;
            pc = closure->m_cache.inst;
            CHECK_INSTRUCTION_POINTER();
            break;
        }
        case HKS_OPCODE_CALL_C:
            if (sharing != BYTECODE_SHARING_OFF)
                goto call_any;
        call_cfunction:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                if ((ra->t & 0xf) != TCFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_CALL_M);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            int nresults = GET_OPERAND_C(insn) - 1;
            HksObject* arg_end;
            if (call_top)
            {
                arg_end = call_top;
                call_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            const cclosure* cc = ra->v.cClosure;
            s->m_callStack.functionCall<0>(s, nresults, ra, arg_end, pc);
            int n = callCFunction(s, cc);
            if (n < 0)
                return n;
            base = s->m_callStack.cFunctionReturn<1>(s, n);
            break;
        }
        case HKS_OPCODE_CALL_M:
            if (sharing != BYTECODE_SHARING_OFF)
                goto call_any;
        call_metamethod:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                unsigned int type = ra->t & 0xf;
                if (type == TIFUNCTION || type == TCFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_CALL);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            call_top = non_function_call(s, ra, arg_end);
            base = S_API_STACK_BASE(s);
            ra = R_A(insn, base);
            int newType = ra->t & 0xf;
            if (newType == TIFUNCTION)
            {
                R1 = MakeRegister(*ra);
                goto call_ifunction;
            }
            if (newType == TCFUNCTION)
                goto call_cfunction;
            hksi_luaL_error(s, "function expected instead of %s", hksi_lua_typename(s, newType));
            break;
        }
        case HKS_OPCODE_CALL:
        call_any:
            switch ((HksObjectType)(ra->t & 0xf))
            {
            case TIFUNCTION:
                R1 = MakeRegister(*ra);
                goto call_ifunction;
            case TCFUNCTION:
                goto call_cfunction;
            default:
                goto call_metamethod;
            }
        case HKS_OPCODE_RETURN:
        {
            if (closure->m_mayHaveUpvalues)
                closePendingUpvalues(s, base);
            int nresults = GET_OPERAND_B(insn) - 1;
            if (call_depth > 0)
            {
                --call_depth;
                base = s->m_callStack.functionReturn(s, nresults, ra, true, closure, pc);
                consts = closure->m_cache.consts;
                CHECK_INSTRUCTION_POINTER();
                break;
            }
            if (nresults != -1)
            {
                S_API_STACK_TOP(s) = R_A(insn, base) + nresults;
                return nresults;
            }
            return (int)(S_API_STACK_TOP(s) - R_A(insn, base));
        }
        case HKS_OPCODE_GETGLOBAL_MEM:
        {
            cache = (HksObject*)K_BX(pc->code, consts);
            if (cache->t == closure->m_env->m_version && cache->v.table == closure->m_env)
            {
                R1 = MakeRegister(cache[1]);
                *ra = MakeObject(R1);
                ADVANCE_INSTRUCTION_POINTER(1);
                break;
            }
            cache->v.table = 0;
            ADVANCE_INSTRUCTION_POINTER(1);
            goto getglobal_lookup;
        }
        case HKS_OPCODE_GETGLOBAL:
        {
            cache = (HksObject*)K_BX(pc->code, consts);
            ADVANCE_INSTRUCTION_POINTER(1);
        getglobal_lookup:
            const HksObject key = MakeRegister(*K_BX(insn, consts));
            HashTable* env = closure->m_env;
            R1 = env->getByString(key);
            if (RegType(R1) != TNIL)
            {
                cache->t = closure->m_env->m_version;
                cache->v.table = closure->m_env;
                *(cache + 1) = MakeObject(R1);
                *ra = MakeObject(R1);
                break;
            }
            cache->v.table = 0;
            Metatable* meta = env->m_meta;
            if (meta)
            {
                const HksObject handler = MakeRegister(HKS_METATABLE_GET(s, meta, M_INDEX));
                if (RegType(handler) == TNIL)
                {
                    hks_obj_newnil(ra);
                    break;
                }
                HksValue table;
                table.table = env;
                const HksObject result = gettable_event_string_outofline_tail(s, MakeRegister(TTABLE, table), key, pc, handler, 0x20);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = result;
                R1 = MakeRegister(result);
            }
            else
                hks_obj_newnil(ra);
            break;
        }
        case HKS_OPCODE_LOADK:
            *ra = *K_BX(insn, consts);
            break;
        case HKS_OPCODE_LT:
        case HKS_OPCODE_LT_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            const HksObject bv = MakeRegister(*left);
            const HksObject cv = MakeRegister(*right);
            int expected = GET_OPERAND_A(insn);
            int matches;
            if ((RegType(*left) == TNUMBER) & (RegType(*right) == TNUMBER))
                matches = (left->v.number < right->v.number) == expected;
            else if ((RegType(*left) == TSTRING) & (RegType(*right) == TSTRING))
                matches = (compareString(RegString(*left), RegString(*right)) < 0) == expected;
            else
            {
                const HksObject handler = getrelhandler(s, left, right, M_LT, "<");
                if (stateCheckStack(s, 3))
                    s->m_callStack.growApiStack(s, 3);
                S_API_STACK_PUSH(s, handler, bv, cv);
                vm_call_internal(s, (void*)2, 1, pc);
                base = S_API_STACK_BASE(s);
                const HksObject result = S_API_STACK_POP(s);
                matches = toboolean_reg(result) == expected;
            }
            if (matches)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_JMP:
            ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(insn));
            break;
        case HKS_OPCODE_TEST:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_TEST_R1:
        {
            int expected = GET_OPERAND_C(insn);
            if (toboolean_reg(R1) == expected)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_GETUPVAL:
        {
            const HksObject* value = closureGetUpValue(closure, GET_OPERAND_B(insn))->loc;
            *ra = *value;
            R1 = MakeRegister(*value);
            break;
        }
        case HKS_OPCODE_SETUPVAL:
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_SETUPVAL_R1:
        {
            UpValue* uv = closureGetUpValue(closure, GET_OPERAND_B(insn));
            *uv->loc = MakeObject(R1);
            GC_WRITE_BARRIER(s->m_global->m_collector, uv, uv->loc);
            break;
        }
        case HKS_OPCODE_EQ:
        case HKS_OPCODE_EQ_BK:
        {
            const HksObject bv = MakeRegister(*RK_B(insn, consts, base));
            const HksObject cv = MakeRegister(*RK_C(insn, consts, base));
            int expected = GET_OPERAND_A(insn);
            int equal = 0;
            unsigned int bt = bv.t & 0xf;
            if (equalTObject(&bv, &cv))
                equal = 1;
            else if (bt == (cv.t & 0xf))
            {
                switch (bt)
                {
                case TTABLE:
                case TUSERDATA:
                case TSTRUCT:
                {
                    const HksObject handler = getcomphandler(s, &bv, &cv, M_EQ);
                    if (RegType(handler) != TNIL)
                    {
                        if (stateCheckStack(s, 3))
                            s->m_callStack.growApiStack(s, 3);
                        S_API_STACK_PUSH(s, handler, bv, cv);
                        vm_call_internal(s, (void*)2, 1, pc);
                        base = S_API_STACK_BASE(s);
                        const HksObject result = S_API_STACK_POP(s);
                        equal = toboolean_reg(result);
                    }
                }
                }
            }
            if (equal == expected)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_TFORLOOP:
        {
            int nresults = GET_OPERAND_C(insn);
            HksObject* control;
            if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == vm_intern_inext)
            {
                int index = (int)ra[2].v.number + 1;
                HksObject res;
                if ((ra[1].t & 0xf) == TTABLE)
                    res = ra[1].v.table->getArrayValue(index);
                else
                    res = ra[1].v.tstruct->getArrayValue(index);
                ra[4] = res;
                if ((res.t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[2]);
                else
                    ra[2].v.number += 1.0f;
                control = &ra[3];
                *control = ra[2];
            }
            else if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == vm_intern_next)
            {
                HksObject value;
                if ((ra[1].t & 0xf) == TTABLE)
                    value = ra[1].v.table->getNext(&ra[2]);
                else
                    value = ra[1].v.tstruct->getNext(&ra[2]);
                if ((value.t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[2]);
                control = &ra[3];
                ra[3] = ra[2];
                ra[4] = value;
            }
            else if (nresults == 2 && (ra->t & 0xf) == TCFUNCTION && ra->v.cClosure->m_function == hks_next_placeholder)
            {
                control = &ra[3];
                if ((ra[1].t & 0xf) == TTABLE)
                    ra[1].v.table->hksNext(ra[2], ra[3], ra[4]);
                else
                    ra[1].v.tstruct->struct_next_implementation(ra[2], ra[3], ra[4]);
                if ((ra[2].t & 0xf) == TNIL)
                    hks_obj_newnil(&ra[3]);
            }
            else
            {
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    ra = R_A(insn, S_API_STACK_BASE(s));
                }
                S_API_STACK_PUSH(s, ra[0], ra[1], ra[2]);
                vm_call_internal(s, (void*)2, nresults, pc);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
                for (int i = nresults - 1; i >= 0; --i)
                    ra[3 + i] = S_API_STACK_POP(s);
                control = &ra[3];
                ra[2] = *control;
            }
            if ((control->t & 0xf) != TNIL)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_FORPREP:
        {
            float init = 0.0f;
            float limit = 0.0f;
            float step = 0.0f;
            if (tonumber(&ra[0], &init) || tonumber(&ra[1], &limit) || tonumber(&ra[2], &step))
                hksi_luaL_error(s, "number expected for loop variables");
            float count = (limit - init) / step;
            if (!(count >= 0.0f))
                count = -1.0f;
            if (!(1073741824.0f - count >= 0.0f))
                count = -1.0f;
            ra[2].v.number = step;
            ra[1].t = TLIGHTUSERDATA;
            ra[2].t = TNUMBER;
            ra[1].v.ptr = (void*)(__int64)((int)count + 1);
            hks_obj_newnumber(init - step, &ra[0]);
            hks_obj_newnumber(init, &ra[3]);
            ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(insn));
            insn = pc->code;
            ADVANCE_INSTRUCTION_POINTER(1);
            ra = R_A(insn, base);
        }
        case HKS_OPCODE_FORLOOP:
        {
            int count = ra[1].v.native;
            float next = ra[2].v.number + ra[0].v.number;
            if (count > 0)
            {
                --count;
                ra[1].v.ptr = (void*)(__int64)count;
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(insn));
                HksObject* index = &ra[0];
                index->t = TNUMBER;
                index->v.number = next;
                hks_obj_newnumber(next, &ra[3]);
            }
            break;
        }
        case HKS_OPCODE_LOADBOOL:
        {
            HksValue* value = &ra->v;
            value->boolean = GET_OPERAND_B(insn);
            ra->t = TBOOLEAN;
            int skipped = GET_OPERAND_C(insn);
            ADVANCE_INSTRUCTION_POINTER(skipped);
            break;
        }
        case HKS_OPCODE_LE:
        case HKS_OPCODE_LE_BK:
        {
            const HksObject* left = RK_B(insn, consts, base);
            const HksObject* right = RK_C(insn, consts, base);
            int expected = GET_OPERAND_A(insn);
            int matches;
            if ((RegType(*left) == TNUMBER) & (RegType(*right) == TNUMBER))
                matches = (left->v.number <= right->v.number) == expected;
            else if ((RegType(*left) == TSTRING) & (RegType(*right) == TSTRING))
                matches = (compareString(RegString(*left), RegString(*right)) <= 0) == expected;
            else
            {
                const HksObject handler = getcomphandler(s, left, right, M_LE);
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    base = S_API_STACK_BASE(s);
                    left = RK_B(insn, consts, base);
                    right = RK_C(insn, consts, base);
                }
                if (RegType(handler) != TNIL)
                {
                    S_API_STACK_PUSH(s, handler, *left, *right);
                    vm_call_internal(s, (void*)2, 1, pc);
                    base = S_API_STACK_BASE(s);
                    const HksObject result = S_API_STACK_POP(s);
                    matches = toboolean_reg(result) == expected;
                }
                else
                {
                    const HksObject lessHandler = getrelhandler(s, left, right, M_LT, "<");
                    base = S_API_STACK_BASE(s);
                    left = RK_B(insn, consts, base);
                    right = RK_C(insn, consts, base);
                    S_API_STACK_PUSH(s, lessHandler, *right, *left);
                    vm_call_internal(s, (void*)2, 1, pc);
                    base = S_API_STACK_BASE(s);
                    const HksObject result = S_API_STACK_POP(s);
                    matches = !toboolean_reg(result) == expected;
                }
            }
            if (matches)
            {
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_NEWTABLE:
        {
            HksValue value;
            value.table = HashTable::Create(s, hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_B(insn)), hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_C(insn)));
            HksValue* target = &ra->v;
            *target = value;
            ra->t = TTABLE;
            R1 = MakeRegister(TTABLE, value);
            break;
        }
        case HKS_OPCODE_NEWSTRUCT:
        {
            unsigned int protoIndex = GET_OPERAND_BX(pc->code);
            ADVANCE_INSTRUCTION_POINTER(1);
            const StructProto* proto = StructUtil::findProto(s, protoIndex);
            HksValue value;
            value.tstruct = StructUtil::newInstance(s, proto, hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_B(insn)), hkbInternal_hks_floatingpointbyte2uint(GET_OPERAND_C(insn)));
            HksValue* target = &ra->v;
            *target = value;
            ra->t = TSTRUCT;
            R1 = MakeRegister(TSTRUCT, value);
            break;
        }
        case HKS_OPCODE_SELF:
        {
            const HksObject* rb = R_B(insn, base);
            const HksObject object = MakeRegister(*rb);
            const HksObject key = MakeRegister(*RK_C(insn, consts, base));
            ra[1] = MakeObject(*rb);
            const HksObject result = gettable_event_string(s, object, key, pc, 0x20);
            base = S_API_STACK_BASE(s);
            *R_A(insn, base) = MakeObject(result);
            R1 = MakeRegister(result);
            break;
        }
        case HKS_OPCODE_NOT:
            R1 = MakeRegister(*R_B(insn, base));
        case HKS_OPCODE_NOT_R1:
        {
            HksValue* value = &ra->v;
            value->boolean = !toboolean_reg(R1);
            ra->t = TBOOLEAN;
            break;
        }
        case HKS_OPCODE_LEN:
        {
            const HksObject* rb = R_B(insn, base);
            switch ((HksObjectType)(rb->t & 0xf))
            {
            case TTABLE:
                hks_obj_newnumber((float)rb->v.table->contiguousArraySize(), ra);
                break;
            case TSTRUCT:
                hks_obj_newnumber((float)rb->v.tstruct->getArraySize(), ra);
                break;
            case TSTRING:
                hks_obj_newnumber((float)(int)rb->v.str->getLength(), ra);
                break;
            default:
            {
                if (stateCheckStack(s, 3))
                {
                    s->m_callStack.growApiStack(s, 3);
                    rb = R_B(insn, S_API_STACK_BASE(s));
                }
                HksObject nilValue = hkbInternal_hks_NilValue;
                callBinaryHandler(s, rb, &nilValue, M_LEN, "#", pc);
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = MakeObject(S_API_STACK_POP(s));
                break;
            }
            }
            break;
        }
        case HKS_OPCODE_TAILCALL_I:
            if (sharing != BYTECODE_SHARING_OFF)
                goto tailcall_any;
            R1 = MakeRegister(*ra);
        case HKS_OPCODE_TAILCALL_I_R1:
            if (sharing != BYTECODE_SHARING_OFF)
                goto tailcall_any;
        tailcall_ifunction:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                if (RegType(R1) != TIFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_TAILCALL_C);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end;
            if (tailcall_top)
            {
                arg_end = tailcall_top;
                tailcall_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            if (closure->m_mayHaveUpvalues)
                closePendingUpvalues(s, base);
            closure = ra->v.closure;
            s->m_callStack.functionTailCall(s, ra, arg_end);
            consts = closure->m_cache.consts;
            pc = closure->m_cache.inst;
            CHECK_INSTRUCTION_POINTER();
            base = S_API_STACK_BASE(s);
            break;
        }
        case HKS_OPCODE_TAILCALL_C:
            if (sharing != BYTECODE_SHARING_OFF)
                goto tailcall_any;
        tailcall_cfunction:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                if ((ra->t & 0xf) != TCFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_TAILCALL_M);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end;
            if (tailcall_top)
            {
                arg_end = tailcall_top;
                tailcall_top = 0;
            }
            else
                arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            const cclosure* cc = ra->v.cClosure;
            s->m_callStack.functionCall<0>(s, -1, ra, arg_end, pc);
            int n = callCFunction(s, cc);
            if (n < 0)
                return n;
            base = s->m_callStack.cFunctionReturn<1>(s, n);
            break;
        }
        case HKS_OPCODE_TAILCALL_M:
            if (sharing != BYTECODE_SHARING_OFF)
                goto tailcall_any;
        tailcall_metamethod:
        {
            if (sharing == BYTECODE_SHARING_OFF)
            {
                unsigned int type = ra->t & 0xf;
                if (type == TIFUNCTION || type == TCFUNCTION)
                {
                    --pc;
                    *const_cast<unsigned int*>(&pc->code) = SET_INSN_OPCODE(pc->code, HKS_OPCODE_TAILCALL);
                    break;
                }
            }
            unsigned int nargs = GET_OPERAND_B(insn);
            HksObject* arg_end = nargs == 0 ? S_API_STACK_TOP(s) : ra + nargs;
            tailcall_top = non_function_call(s, ra, arg_end);
            base = S_API_STACK_BASE(s);
            ra = R_A(insn, base);
            int newType = ra->t & 0xf;
            if (newType == TIFUNCTION)
            {
                R1 = MakeRegister(*ra);
                goto tailcall_ifunction;
            }
            if (newType == TCFUNCTION)
                goto tailcall_cfunction;
            hksi_luaL_error(s, "function expected instead of %s", hksi_lua_typename(s, newType));
            break;
        }
        case HKS_OPCODE_TAILCALL:
        tailcall_any:
            switch ((HksObjectType)(ra->t & 0xf))
            {
            case TIFUNCTION:
                R1 = MakeRegister(*ra);
                goto tailcall_ifunction;
            case TCFUNCTION:
                goto tailcall_cfunction;
            default:
                goto tailcall_metamethod;
            }
        case HKS_OPCODE_SETLIST:
        {
            int n = GET_OPERAND_B(insn);
            int block = GET_OPERAND_CK(insn);
            HashTable* table;
            if ((ra->t & 0xf) == TTABLE)
                table = ra->v.table;
            else
                table = ra->v.tstruct->ensureBackTableForArrayInsert(s, 0, 0, 0);
            if (block == 0)
            {
                block = GET_OPERAND_BX(pc->code);
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            int first = (block - 1) * 50;
            if (n == 0)
            {
                n = (int)(S_API_STACK_TOP(s) - (ra + 1));
                table->setArraySize(s, first + n);
            }
            table->arrayInserts(s, first + 1, first + n, ra + 1);
            hksi_lua_settop(s, closure->m_cache.m_numRegisters);
            break;
        }
        case HKS_OPCODE_LOADNIL:
        {
            HksObject* last = R_B(insn, base);
            for (; ra <= last; ++ra)
                hks_obj_newnil(ra);
            break;
        }
        case HKS_OPCODE_SETGLOBAL:
        {
            const HksObject* key = K_BX(insn, consts);
            HksValue value;
            value.table = closure->m_env;
            settable_event_string(s, MakeRegister(TTABLE, value), key->v.str, ra, pc, 0x20);
            base = S_API_STACK_BASE(s);
            break;
        }
        case HKS_OPCODE_TESTSET:
        {
            const HksObject* rb = R_B(insn, base);
            int expected = GET_OPERAND_C(insn);
            if (hks_obj_toboolean(rb) == expected)
            {
                *ra = *rb;
                ADVANCE_INSTRUCTION_POINTER(GET_OPERAND_SBX(pc->code) + 1);
            }
            else
            {
                ADVANCE_INSTRUCTION_POINTER(1);
            }
            break;
        }
        case HKS_OPCODE_CONCAT:
        {
            unsigned int a = GET_OPERAND_A(insn);
            int first = GET_OPERAND_B(insn);
            int last = GET_OPERAND_C(insn);
            int n = last - first + 1;
            if (stateCheckStack(s, n))
            {
                s->m_callStack.growApiStack(s, n);
                base = S_API_STACK_BASE(s);
            }
            memcpy(S_API_STACK_TOP(s), base + first, n * sizeof(HksObject));
            S_API_STACK_TOP(s) += n;
            hksi_lua_concat(s, n);
            base = S_API_STACK_BASE(s);
            base[a] = MakeObject(S_API_STACK_POP(s));
            break;
        }
        case HKS_OPCODE_CLOSE:
            closePendingUpvalues(s, ra);
            break;
        case HKS_OPCODE_CLOSURE:
        {
            int index = GET_OPERAND_BX(insn);
            HksClosure* created = createHksClosure(s, closure->m_method->children.data[index], closure->m_env);
            ra->t = TIFUNCTION;
            ra->v.closure = created;
            for (unsigned int i = 0; i < created->m_method->num_upvals; ++i)
                closureSetUpValue(created, i, 0);
            for (unsigned int i = 0; i < created->m_method->num_upvals; ++i)
            {
                unsigned int capture = pc->code;
                ADVANCE_INSTRUCTION_POINTER(1);
                int source = GET_OPERAND_BX(capture);
                UpValue* uv;
                if (GET_OPERAND_A(capture) == 1)
                {
                    for (uv = s->pending; uv; uv = uv->m_next)
                    {
                        if (uv->loc == base + source)
                            break;
                    }
                    if (!uv)
                    {
                        closure->m_mayHaveUpvalues = 1;
                        uv = (UpValue*)getMemoryNoSweep(s, sizeof(UpValue), Alloc_Upvalue);
                        memset(&uv->m_storage, 0, sizeof(UpValue) - sizeof(ChunkHeader));
                        uv->loc = base + source;
                        uv->m_next = s->pending;
                        s->m_global->m_collector.writeBarrierNewObject(uv);
                        s->pending = uv;
                    }
                }
                else
                    uv = closureGetUpValue(closure, source);
                GC_WRITE_BARRIER(s->m_global->m_collector, created, uv->loc);
                closureSetUpValue(created, i, uv);
            }
            break;
        }
        case HKS_OPCODE_VARARG:
        {
            unsigned int count = GET_OPERAND_B(insn);
            unsigned int available = s->m_callStack.getCurrentNumVarArgs();
            unsigned int copied = ktl::kmin<unsigned int>(available, count - 1);
            int needed = (int)(ra + copied - S_API_STACK_TOP(s));
            if (needed > 0 && stateCheckStack(s, needed))
            {
                s->m_callStack.growApiStack(s, needed);
                base = S_API_STACK_BASE(s);
                ra = R_A(insn, base);
            }
            const HksObject* source = base - available - 1;
            HksObject* destination = ra;
            for (unsigned int i = 0; i < copied; ++i)
                *destination++ = *source++;
            for (__int64 i = (int)copied; i < (int)count; ++i)
                hks_obj_newnil(&ra[i]);
            if (count == 0)
                S_API_STACK_TOP(s) = ra + copied;
            break;
        }
        case HKS_OPCODE_CHECKTYPE_D:
        {
            if (sharing != BYTECODE_SHARING_OFF)
                break;
            unsigned int actual = ra->t & 0xf;
            if (actual != TNIL && (actual != TSTRUCT || ra->v.tstruct->getProto() != StructUtil::findProto(s, GET_OPERAND_BX(insn))))
            {
                --pc;
                hkbInternal_hks_despecialize_from_struct((unsigned int*)&pc->code);
                break;
            }
            insn = pc->code;
            ADVANCE_INSTRUCTION_POINTER(1);
            ra = R_A(insn, base);
        }
        case HKS_OPCODE_GETSLOT_D:
        {
            if (sharing != BYTECODE_SHARING_OFF)
                break;
            const HksObject* rb = R_B(insn, base);
            if ((rb->t & 0xf) == TNIL)
                hksi_luaL_error(s, "attempt to index a nil value");
            unsigned int position = GET_OPERAND_C(insn);
            const StructInst* inst = rb->v.tstruct;
            if (inst->getValueTypePosOffset(position) == TNIL && inst->getProto()->m_hasMeta)
            {
                const StructSlot* slot = inst->getProto()->getSlot(StructUtil::posIndexToSlotIndex(position));
                HksObject key;
                key.v.str = slot->getName();
                key.t = TSTRING;
                const HksObject result = MakeRegister(gettable_event_outofline_struct(s, *rb, &key, pc, 0x20));
                base = S_API_STACK_BASE(s);
                *R_A(insn, base) = result;
                R1 = result;
            }
            else
            {
                R1 = MakeRegister(inst->getPosOffset(position));
                *ra = MakeObject(R1);
            }
            ADVANCE_INSTRUCTION_POINTER(1);
            break;
        }
        }
    }
}
}   // namespace ns_hkbInternal_hks_execute_0
#pragma pop_macro("ADVANCE_INSTRUCTION_POINTER")
#pragma pop_macro("CHECK_INSTRUCTION_POINTER")
#pragma pop_macro("GET_OPCODE")
#pragma pop_macro("GET_OPERAND_A")
#pragma pop_macro("GET_OPERAND_B")
#pragma pop_macro("GET_OPERAND_BX")
#pragma pop_macro("GET_OPERAND_C")
#pragma pop_macro("GET_OPERAND_CK")
#pragma pop_macro("GET_OPERAND_SBX")
