// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x141482280  VC/utility:138
namespace ns_std_pair_Json_Value_CZString_Json_Value_ctor_jsoncpp {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            CZString(const CZString& other);
            ~CZString();
            char padding[0x10];
        };

        Value(const Value& other);
        ~Value();
        char padding[0x28];
    };
}

struct std_pair_Json_Value_CZString_Json_Value_ctor
{
    Json::Value::CZString first;
    Json::Value second;

    std_pair_Json_Value_CZString_Json_Value_ctor(const Json::Value::CZString& val1, Json::Value&& val2, void** formal);
};

std_pair_Json_Value_CZString_Json_Value_ctor::std_pair_Json_Value_CZString_Json_Value_ctor(const Json::Value::CZString& _Val1, Json::Value&& _Val2, void** formal)
    : first(_Val1), second(_Val2)
{
}
}   // namespace ns_std_pair_Json_Value_CZString_Json_Value_ctor_jsoncpp

// @f4 0x1414825f0  VC/iomanip:277
struct Fn
{
    void (*m_pfn)(void* a1, void* a2);  // 0x00
    void* m_pArg;                        // 0x08
};

void* std_operator_cast_char_std_char_traits_char_int64(void* self, Fn* fn)
{
    void* p;
    if (self == NULL)
        p = self;
    else
        p = (char*)self + *(int*)(*(char**)self + 4);
    fn->m_pfn(p, fn->m_pArg);
    return self;
}

// @f4 0x141482850  VC/xtree:2233
struct PathNode;

struct PathHolder {
    PathNode* node;
};

bool std_Equal(PathNode* node, PathHolder* holder, PathNode* other);

struct PathKey {
    PathHolder* holder;
    uint64_t id;
};

// Whether two keys refer to the same node and id.
bool std_operator_eq_Tmap_traits(const PathKey* key, const PathKey* other) {
    if (key->id == other->id) {
        PathHolder* otherHolder = other->holder;
        PathHolder* holder = key->holder;
        if (std_Equal(holder->node, holder, otherHolder->node)) {
            return true;
        }
    }
    return false;
}

// @f4 0x141482a10  VC/utility:234
struct Key { char pad[0x10]; char second[8]; };

bool Json_Value_CZString_operator_lt(const Key* a, const Key* b);
bool Json_Value_operator_lt(const void* a, const void* b);

bool std_operator_Json_Value_CZString_const_Json_Value(const Key* a, const Key* b)
{
    if (Json_Value_CZString_operator_lt(a, b) || (!Json_Value_CZString_operator_lt(b, a) && Json_Value_operator_lt(a->second, b->second)))
        return true;
    return false;
}

// @f4 0x141482a70  VC/string:228
int std_basic_string_char_std_char_traits_char_std_allocator_char_compare_basic_string(void* a, void* b);

// src: reasoned; true when std_basic_string_char_std_char_traits_char_std_allocator_char_compare_basic_string returns a negative value (a less-than comparison). Name unknown.
bool std_operator_char_std_char_traits_char_std_allocator_char(void* a, void* b)
{
    return std_basic_string_char_std_char_traits_char_std_allocator_char_compare_basic_string(a, b) < 0;
}

// @f4 0x141482b70  VC/xmemory0:22
namespace ns_std_Allocate_Json_Value_jsoncpp {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_Value_jsoncpp(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_Value_jsoncpp

// @f4 0x141482bb0  VC/xmemory0:22
namespace ns_std_Allocate_Json_OurReader_ErrorInfo_jsoncpp {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_OurReader_ErrorInfo_jsoncpp(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_OurReader_ErrorInfo_jsoncpp

// @f4 0x141482bf0  VC/xmemory0:22
namespace ns_std_Allocate_Json_Reader_ErrorInfo_jsoncpp {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_Reader_ErrorInfo_jsoncpp(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_Reader_ErrorInfo_jsoncpp

// @f4 0x141482c30  VC/xmemory0:22
namespace ns_std_Allocate_Json_Value_jsoncpp_2 {
void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element
{
    void* data;
};

Element* std_Allocate_Json_Value_jsoncpp_2(size_t _Count)
{
    Element* result = 0;
    if (_Count != 0)
    {
        if (_Count <= 0x1fffffffffffffffULL)
            result = (Element*)AllocateDefaultAlignedBytes(_Count * sizeof(Element));
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace ns_std_Allocate_Json_Value_jsoncpp_2

// @f4 0x141482c70  VC/xmemory0:22
namespace ns_std_Allocate_Json_PathArgument_jsoncpp {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 8-byte element
struct Element {
    char data[8];
};

// src: reasoned (std::_Allocate<T> for a 8-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Json_PathArgument_jsoncpp(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Json_PathArgument_jsoncpp

// @f4 0x141482cb0  VC/xmemory0:22
namespace ns_std_Allocate_std_Tree_node_std_pair_Json_Value_CZString_Json_Value_void {
namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

extern "C" void* operator_new(size_t bytes);

// std_Allocate_std_Tree_node_std_pair_Json_Value_CZString_Json_Value_void: allocates an array of 0x58-byte records from the engine's
// aligned-byte allocator.  src: reasoned name
void* std_Allocate_std_Tree_node_std_pair_Json_Value_CZString_Json_Value_void(size_t _Count)
{
    void* block = nullptr;
    if (_Count == 0)
        ;
    else if (_Count > (size_t)-1 / 0x58 || (block = operator_new(_Count * 0x58)) == nullptr)
        std::_Xbad_alloc();
    return block;
}
}   // namespace ns_std_Allocate_std_Tree_node_std_pair_Json_Value_CZString_Json_Value_void

// @f4 0x141482cf0  VC/xmemory0:22
namespace ns_std_Allocate_Tree_node_basic_string {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_Tree_node_basic_string(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_Tree_node_basic_string

// @f4 0x141482d30  VC/xmemory0:22
namespace ns_std_Allocate_Json_OurReader_StructuredError {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct StructuredError {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
StructuredError* std_Allocate_Json_OurReader_StructuredError(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(StructuredError) < _Count || (p = operator_new(_Count * sizeof(StructuredError))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<StructuredError*>(p);
}
}   // namespace ns_std_Allocate_Json_OurReader_StructuredError

// @f4 0x141482d70  VC/xmemory0:22
namespace ns_std_Allocate_Json_Reader_StructuredError {
void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct StructuredError
{
    char data[0x30];
};

StructuredError* std_Allocate_Json_Reader_StructuredError(size_t _Count)
{
    StructuredError* result = 0;
    if (_Count != 0)
    {
        if (_Count <= 0x555555555555555ULL)
            result = (StructuredError*)AllocateDefaultAlignedBytes(_Count * sizeof(StructuredError));
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace ns_std_Allocate_Json_Reader_StructuredError

// @f4 0x141482db0  VC/xmemory0:22
namespace ns_std_Allocate_std_Container_proxy {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct _Container_proxy {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
_Container_proxy* std_Allocate_std_Container_proxy(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(_Container_proxy) < _Count || (p = operator_new(_Count * sizeof(_Container_proxy))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<_Container_proxy*>(p);
}
}   // namespace ns_std_Allocate_std_Container_proxy

// @f4 0x141482df0  VC/xmemory0:22
namespace ns_std_Allocate_basic_string_char_traits {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Allocate_basic_string_char_traits(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Allocate_basic_string_char_traits

// @f4 0x141482e30  VC/xmemory0:22
namespace ns_std_Allocate_Json_OurReader_ErrorInfo_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct ErrorInfo {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
ErrorInfo* std_Allocate_Json_OurReader_ErrorInfo_jsoncpp_2(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(ErrorInfo) < _Count || (p = operator_new(_Count * sizeof(ErrorInfo))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<ErrorInfo*>(p);
}
}   // namespace ns_std_Allocate_Json_OurReader_ErrorInfo_jsoncpp_2

// @f4 0x141482e70  VC/xmemory0:22
namespace ns_std_Allocate_Json_Reader_ErrorInfo_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct ErrorInfo {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
ErrorInfo* std_Allocate_Json_Reader_ErrorInfo_jsoncpp_2(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(ErrorInfo) < _Count || (p = operator_new(_Count * sizeof(ErrorInfo))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<ErrorInfo*>(p);
}
}   // namespace ns_std_Allocate_Json_Reader_ErrorInfo_jsoncpp_2

// @f4 0x141482eb0  VC/xmemory0:22
namespace ns_std_Allocate_Json_PathArgument_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct PathArgument {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
PathArgument* std_Allocate_Json_PathArgument_jsoncpp_2(unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(PathArgument) < _Count || (p = operator_new(_Count * sizeof(PathArgument))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<PathArgument*>(p);
}
}   // namespace ns_std_Allocate_Json_PathArgument_jsoncpp_2

// @f4 0x142adf680  VC/xmemory0:590
void atexit_std_Error_objects_int_Generic_object_jsoncpp();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_jsoncpp);
}

// @f4 0x142adf690  VC/xmemory0:590
void atexit_std_Error_objects_int_Iostream_object_jsoncpp();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_jsoncpp);
}

// @f4 0x142adf6a0  VC/xmemory0:590
void atexit_std_Error_objects_int_System_object_jsoncpp();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_jsoncpp);
}

// @f4 0x142adf6b0  VC/xlocmon:232
extern void* std_num_put_id_char;

void init_std_num_put_id_char_jsoncpp()
{
    std_num_put_id_char = 0;
}

// @f4 0x142adf6c0  VC/xlocmon:232
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_jsoncpp()
{
    std_num_put_id_wchar_t = 0;
}

// @f4 0x142adf6d0  jsoncpp/src/lib_json/jsoncpp.cpp:2414
extern uint64_t Json_kNullRef;
extern uint64_t Json_Value_null;

void init_Json_Value_null()
{
    Json_Value_null = Json_kNullRef;
}

// @f4 0x142adf6e0  jsoncpp/src/lib_json/jsoncpp.cpp:2415
extern uint64_t Json_Value_null;
extern uint64_t Json_Value_nullRef;

void init_Json_Value_nullRef()
{
    Json_Value_nullRef = Json_Value_null;
}
