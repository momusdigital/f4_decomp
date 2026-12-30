// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstddef>
#include <map>
#include <algorithm>
#include <sstream>
#include <string>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <deque>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <yvals.h>
#include <stddef.h>
#include <stdint.h>
#include <utility>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <cstdlib>
#include <xutility>
#include <vector>
#include <exception>
#include <iosfwd>
#include <stack>
#include <istream>
#include <ostream>
#include <algorithm> // min()
#include <cassert>
#include <cmath>
#include <cstddef> // size_t
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <set>
#include <type_traits>
#include <stdexcept>
#include <cstdint>
#include "shared/DispatchObject.h"
#include "shared/Less.h"
#include "shared/StringBuffer.h"
#include "shared/TwoPointers.h"
#include "shared/TargetStruct.h"
#include "enums/NV_COOLER_POLICY.h"

// @f4 0x141483090  VC/xtree:1645
struct Reference { void *value; };
void std_Tree_buy_Buynode_char(void *a, void *source);

void std_Tree_Buynode_if_nil_char(void *a, Reference unused, void *source)
{
    std_Tree_buy_Buynode_char(a, source);
}

// @f4 0x1414830b0  VC/xtree:1930
namespace ns_std_Tree_Copy {
struct Node {
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint8_t unk18;
    uint8_t unk19;
};

struct Object {
    Node* unk00;
    Node* unk08;
};

struct Context {
    Node* unk00;
    Node* unk08;
};

Node* std_Tree_Copy_nodes(Object* tree, Node* node, Node* root, uint32_t flag);

void std_Tree_Copy(Object* tree, Context* _Right, bool _Movefl)
{
    Node* root = tree->unk00;
    root->unk08 = std_Tree_Copy_nodes(tree, _Right->unk00->unk08, root, _Movefl);
    tree->unk08 = _Right->unk08;

    Node* node = tree->unk00;
    Node* current = node->unk08;
    if (current->unk19 == 0) {
        Node* next = current->unk00;
        while (next->unk19 == 0) {
            current = next;
            next = next->unk00;
        }
        node->unk00 = current;

        node = tree->unk00;
        current = node->unk08;
        next = current->unk10;
        while (next->unk19 == 0) {
            current = next;
            next = next->unk10;
        }
        node->unk10 = current;
        return;
    }

    tree->unk00->unk00 = tree->unk00;
    tree->unk00->unk10 = tree->unk00;
}
}   // namespace ns_std_Tree_Copy

// @f4 0x141483160  VC/xtree:1961
namespace ns_std_Tree_Copy_nodes {
// src: PC_PDB_2019 0x141483160
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,
//   std::less<Json::Value::CZString>,
//   std::allocator<std::pair<Json::Value::CZString const,Json::Value> >,0>
// >::_Copy_nodes<std::integral_constant<bool,0> >
// Original source file: CRT/lib_json/jsoncpp.cpp

typedef struct {
    void* _Left;     // +0x00
    void* _Parent;   // +0x08
    void* _Right;    // +0x10
    char  _Color;    // +0x18
    char  _Isnil;    // +0x19
    char  _pad[6];
    char  _Myval[8]; // +0x20
} TreeNode;

extern "C" void* std_Tree_buy_Buynode_pair_Json_Value_jsoncpp(void* self, void* value);
extern "C" void  std_Tree_Erase_Json(void* self, void* root);

void* std_Tree_Copy_nodes(void* self, void* _Rootnode, void* _Wherenode, char _Movefl)
{
    void* _Newroot = *(void**)self;
    TreeNode* root = (TreeNode*)_Rootnode;
    if (root->_Isnil == 0)
    {
        void* pnode = std_Tree_buy_Buynode_pair_Json_Value_jsoncpp(self, &root->_Myval);
        TreeNode* pn = (TreeNode*)pnode;
        pn->_Parent = _Wherenode;
        pn->_Color = root->_Color;
        if (((TreeNode*)_Newroot)->_Isnil)
            _Newroot = pnode;
        try
        {
            pn->_Left = std_Tree_Copy_nodes(self, root->_Left, pnode, _Movefl);
            pn->_Right = std_Tree_Copy_nodes(self, root->_Right, pnode, _Movefl);
        }
        catch (...)
        {
            std_Tree_Erase_Json(self, _Newroot);
            throw;
        }
    }
    return _Newroot;
}
}   // namespace ns_std_Tree_Copy_nodes

// @f4 0x141483200  VC/xtree:1949
namespace ns_std_Tree_Copy_or_move {
struct Source { void *value; };
struct Owner { void *slot[4]; Source source; };
struct Handle { Owner *owner; };
void std_Tree_buy_Buynode_pair_Json_Value_jsoncpp(void *a, Source *source);

void std_Tree_Copy_or_move(void *a, Handle _Rootnode)
{
    std_Tree_buy_Buynode_pair_Json_Value_jsoncpp(a, &_Rootnode.owner->source);
}
}   // namespace ns_std_Tree_Copy_or_move

// @f4 0x1414832a0  VC/xmemory0:79
namespace ns_std_Destroy_range_Json_OurReader {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void std_Destroy_range_Json_OurReader(uint8_t* _First, uint8_t* _Last)
{
    if (_First == _Last) {
        return;
    }
    uint8_t* p = _First + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            operator_delete_BGSAIWorldLocation(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != _Last);
}
}   // namespace ns_std_Destroy_range_Json_OurReader

// @f4 0x141483300  VC/xmemory0:87
namespace ns_std_Destroy_range_Json_OurReader_StructuredError_Nonscalar_ptr_iterator_tag {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void std_Destroy_range_Json_OurReader_StructuredError_Nonscalar_ptr_iterator_tag(uint8_t* _First, uint8_t* _Last)
{
    if (_First == _Last) {
        return;
    }
    uint8_t* p = _First + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            operator_delete_BGSAIWorldLocation(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != _Last);
}
}   // namespace ns_std_Destroy_range_Json_OurReader_StructuredError_Nonscalar_ptr_iterator_tag

// @f4 0x141483360  VC/xmemory0:79
namespace ns_std_Destroy_range_Json_Reader {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void std_Destroy_range_Json_Reader(uint8_t* _First, uint8_t* _Last)
{
    if (_First == _Last) {
        return;
    }
    uint8_t* p = _First + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            operator_delete_BGSAIWorldLocation(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != _Last);
}
}   // namespace ns_std_Destroy_range_Json_Reader

// @f4 0x1414833c0  VC/xmemory0:87
namespace ns_std_Destroy_range_Json_Reader_StructuredError_Nonscalar_ptr_iterator_tag {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void std_Destroy_range_Json_Reader_StructuredError_Nonscalar_ptr_iterator_tag(uint8_t* _First, uint8_t* _Last)
{
    if (_First == _Last) {
        return;
    }
    uint8_t* p = _First + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            operator_delete_BGSAIWorldLocation(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != _Last);
}
}   // namespace ns_std_Destroy_range_Json_Reader_StructuredError_Nonscalar_ptr_iterator_tag

// @f4 0x141483420  VC/xmemory0:79
namespace ns_std_Destroy_range_basic_string {
void FreeDefaultAlignedAllocation(void* memory);

// A std::string-like value with 16-byte inline storage.
struct InlineString {
    ~InlineString() {
        if (capacity >= 16) {
            FreeDefaultAlignedAllocation(storage.pointer);
        }
        capacity = 15;
        size = 0;
        storage.buffer[0] = 0;
    }

    union {
        char buffer[16];
        char* pointer;
    } storage;
    size_t size;
    size_t capacity;
};

// Destroys the strings in [first, last).
void std_Destroy_range_basic_string(InlineString* _First, InlineString* _Last) {
    for (; _First != _Last; ++_First) {
        _First->~InlineString();
    }
}
}   // namespace ns_std_Destroy_range_basic_string

// @f4 0x141483480  VC/xmemory0:87
namespace ns_std_Destroy_range_basic_string_char_char_traits_Nonscalar_ptr_iterator_tag {
void FreeDefaultAlignedAllocation(void* p);

struct String
{
    union
    {
        char buf[16];
        char* ptr;
    };
    uint64_t size;          // 0x10
    uint64_t capacity;      // 0x18

    void Tidy()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(ptr);
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
};

void std_Destroy_range_basic_string_char_char_traits_Nonscalar_ptr_iterator_tag(String* _First, String* _Last)
{
    for (; _First != _Last; ++_First)
        _First->Tidy();
}
}   // namespace ns_std_Destroy_range_basic_string_char_char_traits_Nonscalar_ptr_iterator_tag

// @f4 0x1414834e0  VC/xmemory0:79
namespace ns_std_Destroy_range_std_Wrap_alloc_std_allocator_Json_PathArgument_jsoncpp {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct PathArgument {
    void* data;
    uint64_t unk08;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void std_Destroy_range_std_Wrap_alloc_std_allocator_Json_PathArgument_jsoncpp(PathArgument* _First, PathArgument* _Last)
{
    if (_First == _Last) {
        return;
    }
    do {
        if (_First->capacity >= 0x10) {
            operator_delete_BGSAIWorldLocation(_First->data);
        }
        _First->capacity = 0xF;
        _First->size = 0;
        *reinterpret_cast<char*>(_First) = 0;
        _First = reinterpret_cast<PathArgument*>(reinterpret_cast<uint8_t*>(_First) + 0x28);
    } while (_First != _Last);
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_std_allocator_Json_PathArgument_jsoncpp

// @f4 0x141483540  VC/xmemory0:87
namespace ns_std_Destroy_range_std_Wrap_alloc_std_allocator_Json_PathArgument_Nonscalar_ptr_iterator_tag {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct PathArgument {
    void* data;
    uint64_t unk08;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void std_Destroy_range_std_Wrap_alloc_std_allocator_Json_PathArgument_Nonscalar_ptr_iterator_tag(PathArgument* _First, PathArgument* _Last)
{
    if (_First == _Last) {
        return;
    }
    do {
        if (_First->capacity >= 0x10) {
            operator_delete_BGSAIWorldLocation(_First->data);
        }
        _First->capacity = 0xF;
        _First->size = 0;
        *reinterpret_cast<char*>(_First) = 0;
        _First = reinterpret_cast<PathArgument*>(reinterpret_cast<uint8_t*>(_First) + 0x28);
    } while (_First != _Last);
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_std_allocator_Json_PathArgument_Nonscalar_ptr_iterator_tag

// @f4 0x1414835a0  VC/xutility:797
namespace ns_std_Distance2 {
struct Node {
    Node* _Left;
    Node* _Parent;
    Node* _Right;
    unsigned char _Color;
    unsigned char _Isnil;
};

static inline bool IsNil(Node* p) { return p->_Isnil != 0; }

static inline Node* Min(Node* p) {
    while (!IsNil(p->_Left))
        p = p->_Left;
    return p;
}

struct Iter {
    Node* _Ptr;
    Iter& operator++() {
        if (IsNil(_Ptr))
            ; // end() shouldn't be incremented, don't move
        else if (!IsNil(_Ptr->_Right))
            _Ptr = Min(_Ptr->_Right); // smallest of right subtree
        else {
            Node* _Pnode;
            while (!IsNil(_Pnode = _Ptr->_Parent) && _Ptr == _Pnode->_Right)
                _Ptr = _Pnode; // parent while right subtree
            _Ptr = _Pnode; // parent (head if end())
        }
        return *this;
    }
};

// src: PC_PDB_2019 0x1414835a0
void std_Distance2(Iter _First, Iter _Last, unsigned __int64& _Off, int) {
    for (; _First._Ptr != _Last._Ptr; ++_First)
        ++_Off;
}
}   // namespace ns_std_Distance2

// @f4 0x141483620  VC/xutility:830
namespace ns_std_Distance {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            const char* cstr_;
            int index_;
        };
        char data[0x18];
    };
}

typedef std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const Json::Value::CZString, Json::Value> > > > ObjectIterator;

// src: PC_PDB_2019 0x141483620
template void std::_Distance<ObjectIterator, unsigned __int64>(ObjectIterator _First, ObjectIterator _Last, unsigned __int64& _Off);
}   // namespace ns_std_Distance

// @f4 0x141483640  VC/xutility:2954
namespace ns_std_Equal {
// Node of the map that backs a JSON object. Only the fields the comparison
// touches are named; the mapped value is passed around by address.
struct JsonMapNode {
    JsonMapNode* left;       // +0x00
    JsonMapNode* parent;     // +0x08
    JsonMapNode* right;      // +0x10
    unsigned char color;     // +0x18
    unsigned char isNil;     // +0x19
    unsigned short pad0;     // +0x1a
    const char* cstr;        // +0x20  key text (null for integer keys)
    union {
        unsigned index;      // +0x28  integer key when cstr is null
        struct {
            unsigned policy : 2;
            unsigned length : 30;
        } bits;
    } storage;
    unsigned pad1;           // +0x2c
    char value[0x40];        // +0x30  mapped value

    unsigned keyLength() const { return storage.bits.length; }
};

struct TreeIter {
    JsonMapNode* ptr;
};

extern "C" int memcmp_2(__int64, __int64, unsigned __int64);
extern "C" bool Json_Value_operator_eq(void*, void*);

static inline void advance(JsonMapNode*& cur)
{
    if (cur->isNil == 0)
    {
        if (cur->right->isNil == 0)
        {
            JsonMapNode* p = cur->right;
            JsonMapNode* n = p->left;
            while (n->isNil == 0)
            {
                p = n;
                n = n->left;
            }
            cur = p;
        }
        else
        {
            JsonMapNode* parent = cur->parent;
            while (parent->isNil == 0 && cur == parent->right)
            {
                cur = parent;
                parent = parent->parent;
            }
            cur = parent;
        }
    }
}

// std::_Equal over the JSON object map's key/value pairs.
// src: PC_PDB_2019 0x141483640
bool std_Equal(TreeIter _First1, TreeIter _Last1, TreeIter _First2)
{
    while (_First1.ptr != _Last1.ptr)
    {
        JsonMapNode* node1 = _First1.ptr;
        JsonMapNode* node2 = _First2.ptr;

        const char* keyText = node1->cstr;
        unsigned otherStorage = node2->storage.index;
        bool keysEqual;
        if (keyText == nullptr)
        {
            keysEqual = (node1->storage.index == otherStorage);
        }
        else
        {
            unsigned length = node1->keyLength();
            if (length != (otherStorage >> 2))
                return false;
            keysEqual = (memcmp_2((__int64)keyText, (__int64)node2->cstr, (__int64)length) == 0);
        }
        if (!keysEqual)
            return false;
        if (!Json_Value_operator_eq(&node1->value, &node2->value))
            return false;

        advance(_First1.ptr);
        advance(_First2.ptr);
    }
    return true;
}
}   // namespace ns_std_Equal

// @f4 0x1414844d0  VC/xutility:3110
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace ns_std_Lexicographical_compare {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2 with exceptions off (JSON_USE_EXCEPTION 0), amalgamated into jsoncpp.cpp.
#define JSON_FAIL_MESSAGE(message) { std::ostringstream oss; oss << message; assert(false && oss.str().c_str()); abort(); }
#define JSON_ASSERT_MESSAGE(condition, message) if (!(condition)) { JSON_FAIL_MESSAGE(message); }

namespace Json
{
    typedef unsigned int ArrayIndex;

    enum ValueType
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    static inline void releaseStringValue(char* value) { free(value); }

    char* Json_duplicateStringValue(const char* value, size_t length);

    // duplicateStringValue
    static inline char* duplicateStringValue(const char* value, size_t length)
    {
        return Json_duplicateStringValue(value, length);
    }

    class Value
    {
    public:
        class CZString
        {
        public:
            enum DuplicationPolicy
            {
                noDuplication = 0,
                duplicate,
                duplicateOnCopy
            };

            CZString(ArrayIndex index) : cstr_(0), index_(index) {}
            CZString(char const* str, unsigned length, DuplicationPolicy allocate) : cstr_(str)
            {
                // allocate != duplicate
                storage_.policy_ = static_cast<DuplicationPolicy>(allocate & 0x3);
                storage_.length_ = length & 0x3FFFFFFF;
            }
            CZString(const CZString& other)
                : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                            ? duplicateStringValue(other.cstr_, other.storage_.length_)
                            : other.cstr_)
            {
                storage_.policy_ = (other.cstr_
                    ? (static_cast<DuplicationPolicy>(other.storage_.policy_) == noDuplication ? noDuplication : duplicate)
                    : static_cast<DuplicationPolicy>(other.storage_.policy_));
                storage_.length_ = other.storage_.length_;
            }
            ~CZString()
            {
                if (cstr_ && storage_.policy_ == duplicate)
                    releaseStringValue(const_cast<char*>(cstr_));
            }
            CZString& operator=(CZString other);

            bool operator==(const CZString& other) const
            {
                if (!cstr_)
                    return index_ == other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                if (this_len != other_len)
                    return false;
                int comp = memcmp(this->cstr_, other.cstr_, this_len);
                return comp == 0;
            }

            bool operator<(const CZString& other) const
            {
                if (!cstr_)
                    return index_ < other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                unsigned min_len = std::min(this_len, other_len);
                int comp = memcmp(this->cstr_, other.cstr_, min_len);
                if (comp < 0)
                    return true;
                if (comp > 0)
                    return false;
                return (this_len < other_len);
            }

        private:
            struct StringStorage
            {
                DuplicationPolicy policy_ : 2;
                unsigned length_ : 30;
            };

            const char* cstr_;
            union
            {
                ArrayIndex index_;
                StringStorage storage_;
            };
        };

        typedef std::map<CZString, Value> ObjectValues;

        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        Value(ValueType type = nullValue)
        {
            initBasic(type);
            switch (type)
            {
            case nullValue:
                break;
            case intValue:
            case uintValue:
                value_.int_ = 0;
                break;
            case realValue:
                value_.real_ = 0.0;
                break;
            case stringValue:
                value_.string_ = 0;
                break;
            case arrayValue:
            case objectValue:
                value_.map_ = new ObjectValues();
                break;
            case booleanValue:
                value_.bool_ = false;
                break;
            default:
                assert(false);
            }
        }
        Value(const Value& other);
        ~Value()
        {
            switch (type_)
            {
            case nullValue:
            case intValue:
            case uintValue:
            case realValue:
            case booleanValue:
                break;
            case stringValue:
                if (allocated_)
                    releaseStringValue(value_.string_);
                break;
            case arrayValue:
            case objectValue:
                delete value_.map_;
                break;
            default:
                assert(false);
            }

            if (comments_)
                delete[] comments_;
        }

        Value& operator=(Value other);
        bool operator<(const Value& other) const;

        ArrayIndex size() const;
        void clear();
        void resize(ArrayIndex newSize);
        Value& operator[](ArrayIndex index);

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

    private:
        union ValueHolder
        {
            __int64 int_;
            unsigned __int64 uint_;
            double real_;
            bool bool_;
            char* string_;
            ObjectValues* map_;
        } value_;
        ValueType type_ : 8;
        unsigned int allocated_ : 1;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}

// Value::nullRef
extern const Json::Value& Json_Value_nullRef;

typedef std::_Tree_unchecked_const_iterator<
    std::_Tree_val<std::_Tree_simple_types<std::pair<const Json::Value::CZString, Json::Value> > > >
    ObjectValuesUncheckedIterator;

// src: PC_PDB_2019 0x1414844d0
// std::lexicographical_compare over two Json::Value::ObjectValues, from Json::Value::operator<.
template bool std::_Lexicographical_compare<ObjectValuesUncheckedIterator, ObjectValuesUncheckedIterator>(
    ObjectValuesUncheckedIterator _First1, ObjectValuesUncheckedIterator _Last1,
    ObjectValuesUncheckedIterator _First2, ObjectValuesUncheckedIterator _Last2);
}   // namespace ns_std_Lexicographical_compare
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x141484820  VC/xutility:2464
namespace ns_std_Move_Deque_iterator_Deque_val_Deque_simple_types_Json_OurReader_ErrorInfo_Nonscalar_ptr_iterator_tag {
namespace Json {

// src: PC_PDB_2019 (jsoncpp)
class OurReader {
public:
    enum TokenType {
        tokenEndOfStream = 0
    };
    typedef const char* Location;

    class Token {
    public:
        TokenType type_;
        Location start_;
        Location end_;
    };

    // The error text: a std::string whose assignment copies the other string's text.
    class Message {
    public:
        Message& operator=(const Message& right)
        {
            if (this != &right)
                std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(right, 0, (size_t)-1);
            return *this;
        }
        // src: std::basic_string::assign(const basic_string&, size_type, size_type)
        Message& std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(const Message& right, size_t offset, size_t count);

        char* buffer[2];
        size_t size;
        size_t reserved;
    };

    class ErrorInfo {
    public:
        Token token_;
        Message message_;
        Location extra_;
    };
};

}  // namespace Json

// Iterator of a std::deque<Json::OurReader::ErrorInfo>: the checked iterator base and the element index.
class ErrorIterator : public std::_Iterator_base12 {
public:
    // src: std::_Deque_iterator::operator*
    Json::OurReader::ErrorInfo& std_Deque_iterator_operator_mul_OurReader() const;

    Json::OurReader::ErrorInfo& operator*() const { return std_Deque_iterator_operator_mul_OurReader(); }
    ErrorIterator& operator++()
    {
        ++_Myoff;
        return *this;
    }
    bool operator!=(const ErrorIterator& right) const { return _Myoff != right._Myoff; }

    size_t _Myoff;
};

// Moves the errors of [first, last) onto dest one by one and returns the end of the copy (std::_Move for
// deque iterators of Json::OurReader::ErrorInfo).
// src: PC_PDB_2019 0x141484820
ErrorIterator std_Move_OurReader(ErrorIterator _First, ErrorIterator _Last, ErrorIterator _Dest, std::_Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        *_Dest = std::move(*_First);
    return _Dest;
}
}   // namespace ns_std_Move_Deque_iterator_Deque_val_Deque_simple_types_Json_OurReader_ErrorInfo_Nonscalar_ptr_iterator_tag

// @f4 0x141484a60  VC/xutility:2464
namespace ns_std_Move_Deque_iterator_Deque_val_Deque_simple_types_Json_Reader_ErrorInfo_Nonscalar_ptr_iterator_tag {
uint8_t * std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(uint8_t *, uint8_t *, uint64_t, uint64_t);
uint64_t std_Deque_iterator_operator_mul_Reader(int64_t);

uint64_t * std_Move_Reader(uint64_t *_First,int64_t _Last,int64_t _Dest,int64_t *a4)
{
    uint64_t *v1;
    uint64_t *v2;

    if (*(int64_t *)(_Last + 0x10) != *(int64_t *)(_Dest + 0x10)) {
        do {
            v1 = (uint64_t *)std_Deque_iterator_operator_mul_Reader(_Last);
            v2 = (uint64_t *)std_Deque_iterator_operator_mul_Reader((int64_t)(a4));
            *v2 = *v1;
            v2[1] = v1[1];
            v2[2] = v1[2];
            if ((uint8_t *)(v2 + 3) != (uint8_t *)(v1 + 3)) {
                std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string((uint8_t *)(v2 + 3), (uint8_t *)(v1 + 3),0,0xffffffffffffffff);
            }
            v2[7] = v1[7];
            a4[2] = a4[2] + 1;
            *(int64_t *)(_Last + 0x10) = *(int64_t *)(_Last + 0x10) + 1;
        } while (*(int64_t *)(_Last + 0x10) != *(int64_t *)(_Dest + 0x10));
    }
    *_First = 0;
    _First[1] = 0;
    if ((int64_t *)*a4 != (int64_t *)0x0) {
        v1 = *(uint64_t **)*a4;
        if (v1 == (uint64_t *)0x0) {
            {
                std::_Lockit lock(3);
            }
            _First[2] = a4[2];
            return _First;
        }
        *_First = *v1;
    }
    _First[2] = a4[2];
    return _First;
}
}   // namespace ns_std_Move_Deque_iterator_Deque_val_Deque_simple_types_Json_Reader_ErrorInfo_Nonscalar_ptr_iterator_tag

// @f4 0x141484ee0  VC/xutility:2571
namespace ns_std_Move_backward_Reader_Nonscalar_ptr_iterator_tag {
// Task: reproduce std::_Move_backward for std::deque<Json::Reader::ErrorInfo>.
// src: PDB 1.10.155 (std::_Move_backward<...deque<Json::Reader::ErrorInfo>...>)
//
// Same instantiated element/iterator types as the library text, but the loop
// body is written out and the element fetch goes through the game's own
// out-of-line iterator dereference (std_Deque_iterator_operator_mul_Reader) instead of a second local
// instantiation of that member.


namespace Json {

class Reader {
public:
    enum TokenType {
        tokenNone = 0,
        tokenObjectBegin,
        tokenObjectEnd,
        tokenArrayBegin,
        tokenArrayEnd,
        tokenString,
        tokenNumber,
        tokenTrue,
        tokenFalse,
        tokenNull,
        tokenArraySeparator,
        tokenMemberSeparator,
        tokenComment,
        tokenError
    };

    struct Token {
        TokenType type_;
        const char* start_;
        const char* end_;
    };

    struct Location {
        Location() : line_(0), column_(0) {}
        Location(int line, int column) : line_(line), column_(column) {}

        int line_;
        int column_;
    };

    struct ErrorInfo {
        Token token_;
        std::string message_;
        Location location_;
    };
};

} // namespace Json

typedef std::deque<Json::Reader::ErrorInfo> ErrorInfoDeque;
typedef ErrorInfoDeque::iterator ErrorInfoIterator;

// src: PDB 1.10.155 (std::_Deque_iterator<...>::operator*)
extern Json::Reader::ErrorInfo& std_Deque_iterator_operator_mul_Reader(const ErrorInfoIterator& _Iter);

ErrorInfoIterator std_Move_backward_Deque_iterator(ErrorInfoIterator _First, ErrorInfoIterator _Last, ErrorInfoIterator _Dest) {
    while (!(_First == _Last)) {
        --_Last;
        Json::Reader::ErrorInfo& source = std_Deque_iterator_operator_mul_Reader(_Last);
        --_Dest;
        Json::Reader::ErrorInfo& target = std_Deque_iterator_operator_mul_Reader(_Dest);
        target = source;
    }
    return _Dest;
}
}   // namespace ns_std_Move_backward_Reader_Nonscalar_ptr_iterator_tag

// @f4 0x1414850e0  VC/vector:1557
namespace ns_std_vector_Umove_OurReader {
struct Tag
{
};

void* std_Uninit_move_OurReader(void* first, void* second, void* third, Tag* tagAddress, void* extra, Tag tag);

// Forwards the three arguments to std_Uninit_move_OurReader with an empty tag object.
void* std_vector_Umove_OurReader(void* self, void* _First, void* _Last, void* _Ptr)
{
    Tag _Alval;
    return std_Uninit_move_OurReader(_First, _Last, _Ptr, &_Alval, 0, _Alval);
}
}   // namespace ns_std_vector_Umove_OurReader

// @f4 0x141485120  VC/vector:1557
namespace ns_std_vector_Umove_Reader {
struct Tag
{
};
void std_Uninit_move_Reader(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_Reader(void* apThis, void* _First, void* _Last, void* _Ptr)
{
	Tag _Alval;
	std_Uninit_move_Reader(_First, _Last, _Ptr, &_Alval, 0, _Alval);
}
}   // namespace ns_std_vector_Umove_Reader

// @f4 0x141485160  VC/vector:1557
namespace ns_std_vector_Umove_basic_string {
struct Tag
{
};
void std_Uninit_move_basic_string(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_basic_string(void* apThis, void* _First, void* _Last, void* _Ptr)
{
	Tag _Alval;
	std_Uninit_move_basic_string(_First, _Last, _Ptr, &_Alval, 0, _Alval);
}
}   // namespace ns_std_vector_Umove_basic_string

// @f4 0x1414851a0  VC/vector:1557
namespace ns_std_vector_Umove_Json_PathArgument_jsoncpp_2 {
struct Tag
{
};
void std_Uninit_move_PathArgument(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_PathArgument(void* apThis, void* _First, void* _Last, void* _Ptr)
{
	Tag _Alval;
	std_Uninit_move_PathArgument(_First, _Last, _Ptr, &_Alval, 0, _Alval);
}
}   // namespace ns_std_vector_Umove_Json_PathArgument_jsoncpp_2

// @f4 0x1414851f0  VC/xmemory:401
uint64_t* std_Uninit_copy_Json_Value_Json_Value(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}

// @f4 0x141485220  VC/xmemory:401
uint64_t* std_Uninit_copy_Json_OurReader_ErrorInfo_Json_OurReader_ErrorInfo(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}

// @f4 0x141485250  VC/xmemory:401
uint64_t* std_Uninit_copy_Json_Reader_ErrorInfo_Json_Reader_ErrorInfo(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}

// @f4 0x141485280  VC/xmemory:659
void std_Uninit_def_fill_n_Json_Value_unsigned_int64_Json_Value(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}

// @f4 0x141485310  VC/xmemory:659
void std_Uninit_def_fill_n_Json_OurReader(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}

// @f4 0x141485340  VC/xmemory:623
namespace ns_std_Uninit_def_fill_n_Reader_int {
namespace Json {
namespace Reader {

class ErrorInfo
{
public:
    int token_;
    unsigned char pad_[20];
    std::string message_;
    const char* extra_;

    ErrorInfo() {}
};

}
}

void std_Wrap_alloc_destroy_Json_Reader_ErrorInfo_GlobalFunc_2(void*, Json::Reader::ErrorInfo*);

struct Allocator {
    void construct(Json::Reader::ErrorInfo* p) { ::new (p) Json::Reader::ErrorInfo(); }
    void destroy(Json::Reader::ErrorInfo* p) { std_Wrap_alloc_destroy_Json_Reader_ErrorInfo_GlobalFunc_2(this, p); }
};

void std_Uninit_def_fill_n_Reader_int(Json::Reader::ErrorInfo* _First, int _Count,
                   Allocator& _Al, Json::Reader::ErrorInfo*,
                   std::_Nonscalar_ptr_iterator_tag)
{
    Json::Reader::ErrorInfo* _Next = _First;
    try {
        for (; 0 < _Count; --_Count, ++_First)
            _Al.construct(_First);
    } catch (...) {
        for (; _Next != _First; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
}
}   // namespace ns_std_Uninit_def_fill_n_Reader_int

// @f4 0x1414853a0  VC/xmemory:659
void std_Uninit_def_fill_n_Json_Reader(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}

// @f4 0x1414853d0  VC/xmemory:426
namespace ns_std_Uninit_move_OurReader {
namespace Json { namespace OurReader {
struct StructuredError {
    unsigned __int64 a;
    unsigned __int64 b;
    std::string s;
    StructuredError() {}
    StructuredError(const StructuredError& o) : a(o.a), b(o.b), s(o.s) {}
    StructuredError(StructuredError&& o) : a(o.a), b(o.b), s(o.s) {}
};
}}
// src: PC_PDB_2019 0x1414853d0
template Json::OurReader::StructuredError* std::_Uninit_move<Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, std::allocator<Json::OurReader::StructuredError>, Json::OurReader::StructuredError>(Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, Json::OurReader::StructuredError*, std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> >&, Json::OurReader::StructuredError*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_move_OurReader

// @f4 0x141485460  VC/xmemory:426
namespace ns_std_Uninit_move_Reader {
namespace Json { namespace Reader {
struct StructuredError {
    unsigned __int64 a;
    unsigned __int64 b;
    std::string s;
    StructuredError() {}
    StructuredError(const StructuredError& o) : a(o.a), b(o.b), s(o.s) {}
    StructuredError(StructuredError&& o) : a(o.a), b(o.b), s(o.s) {}
};
}}
// src: PC_PDB_2019 0x141485460
template Json::Reader::StructuredError* std::_Uninit_move<Json::Reader::StructuredError*, Json::Reader::StructuredError*, std::allocator<Json::Reader::StructuredError>, Json::Reader::StructuredError>(Json::Reader::StructuredError*, Json::Reader::StructuredError*, Json::Reader::StructuredError*, std::_Wrap_alloc<std::allocator<Json::Reader::StructuredError> >&, Json::Reader::StructuredError*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_move_Reader

// @f4 0x1414855b0  VC/xmemory:426
namespace ns_std_Uninit_move_PathArgument {
namespace Json {
class PathArgument {
public:
    std::string key;
    unsigned int line;
    unsigned int column;
    PathArgument() {}
    PathArgument(const PathArgument& o) : key(o.key), line(o.line), column(o.column) {}
};
}
// src: PC_PDB_2019 0x1414855b0
template Json::PathArgument* std::_Uninit_move<Json::PathArgument*, Json::PathArgument*, std::allocator<Json::PathArgument>, Json::PathArgument>(Json::PathArgument*, Json::PathArgument*, Json::PathArgument*, std::_Wrap_alloc<std::allocator<Json::PathArgument> >&, Json::PathArgument*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_move_PathArgument

// @f4 0x141485640  VC/xmemory:458
uint64_t* std_Uninit_move_Json_PathArgument_Json_PathArgument_Json_PathArgument(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}

// @f4 0x141485670  VC/xmemory:414
uint64_t* std_Uninitialized_copy_Value(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}

// @f4 0x1414856a0  VC/xmemory:414
uint64_t* std_Uninitialized_copy_OurReader(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}

// @f4 0x1414856d0  VC/xmemory:414
uint64_t* std_Uninitialized_copy_Reader(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}

// @f4 0x141485700  VC/xmemory:668
void std_Uninitialized_default_fill_n_Value(uint64_t* dest, uint64_t count)
{
    while (count != 0) {
        *dest = 0;
        ++dest;
        --count;
    }
}

// @f4 0x141485730  VC/xmemory:668
void std_Uninitialized_default_fill_n_OurReader_ErrorInfo(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}

// @f4 0x141485760  VC/xmemory:668
void std_Uninitialized_default_fill_n_Reader_ErrorInfo(uint64_t* destination, uint64_t count)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        destination[index] = 0;
    }
}

// @f4 0x141485790  VC/xmemory:668
namespace ns_std_Uninitialized_default_fill_n_OurReader_int {
struct Tag
{
};
void std_Uninit_def_fill_n_OurReader_int(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_OurReader_int(void* _First, void* _Count, void* _Al)
{
	Tag kTag;
	std_Uninit_def_fill_n_OurReader_int(_First, _Count, _Al, 0, kTag);
}
}   // namespace ns_std_Uninitialized_default_fill_n_OurReader_int

// @f4 0x1414857b0  VC/xmemory:668
namespace ns_std_Uninitialized_default_fill_n_Reader_int {
struct Tag
{
};
void std_Uninit_def_fill_n_Reader_int(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_Reader_int(void* _First, void* _Count, void* _Al)
{
	Tag kTag;
	std_Uninit_def_fill_n_Reader_int(_First, _Count, _Al, 0, kTag);
}
}   // namespace ns_std_Uninitialized_default_fill_n_Reader_int

// @f4 0x1414857d0  VC/xmemory:471
uint64_t* std_Uninitialized_move_Json_PathArgument_jsoncpp(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    return (uint64_t*)memmove(destination, sourceBegin, count * sizeof(uint64_t)) + count;
}

// @f4 0x141485800  VC/xmemory:471
namespace ns_std_Uninitialized_move_OurReader {
struct Tag
{
};
void std_Uninit_move_OurReader(void* apA, void* apB, void* apC, void* apD, void* apE, Tag aTag);

void std_Uninitialized_move_OurReader(void* _First, void* _Last, void* _Dest, void* _Al)
{
	Tag kTag;
	std_Uninit_move_OurReader(_First, _Last, _Dest, _Al, 0, kTag);
}
}   // namespace ns_std_Uninitialized_move_OurReader

// @f4 0x141485820  VC/xmemory:471
namespace ns_std_Uninitialized_move_Reader {
// std_Uninitialized_move_Reader: passes its four arguments on to std_Uninit_move_Reader with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_Reader(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_Reader(void* _First, void* _Last, void* _Dest, void* _Al)
{
    Tag tag;
    std_Uninit_move_Reader(_First, _Last, _Dest, _Al, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_Reader

// @f4 0x141485840  VC/xmemory:471
namespace ns_std_Uninitialized_move_basic_string {
// std_Uninitialized_move_basic_string: passes its four arguments on to std_Uninit_move_basic_string with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_basic_string(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_basic_string(void* _First, void* _Last, void* _Dest, void* _Al)
{
    Tag tag;
    std_Uninit_move_basic_string(_First, _Last, _Dest, _Al, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_basic_string

// @f4 0x141485860  VC/xmemory:471
namespace ns_std_Uninitialized_move_Json_PathArgument_jsoncpp_2 {
// std_Uninitialized_move_Json_PathArgument_jsoncpp_2: passes its four arguments on to std_Uninit_move_PathArgument with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_PathArgument(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_Json_PathArgument_jsoncpp_2(void* _First, void* _Last, void* _Dest, void* _Al)
{
    Tag tag;
    std_Uninit_move_PathArgument(_First, _Last, _Dest, _Al, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_Json_PathArgument_jsoncpp_2

// @f4 0x141485a80  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_Tree_node_pair_Json_jsoncpp {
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

            bool operator<(const CZString& other) const;

            const char* cstr_;
            int index_;
        };

        Value(const Value& other);
        ~Value();

        void* value_;
        int type_;
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> JsonPair;

// src: PC_PDB_2019 0x141485a80 (std::_Wrap_alloc<...>::construct).
// Placement-constructs a JSON map node's key and value from an existing pair.
void std_Wrap_alloc_construct_pair(void* /*this*/, JsonPair* _Ptr, JsonPair& _V0)
{
    ::new (_Ptr) JsonPair(_V0);
}
}   // namespace ns_std_Wrap_alloc_construct_Tree_node_pair_Json_jsoncpp

// @f4 0x141485b20  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_Tree_node_pair_Json_jsoncpp {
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

            bool operator<(const CZString& other) const;

            const char* cstr_;
            int index_;
        };

        Value(const Value& other);
        ~Value();

        void* value_;
        int type_;
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> JsonPair;

// Placement-constructs a JSON map node's key and value from an existing pair.
// src: PC_PDB_2019 0x141485b20
void std_allocator_traits_construct_pair(void* /*allocator*/, JsonPair* _Ptr, JsonPair& _V0)
{
    ::new (_Ptr) JsonPair(_V0);
}
}   // namespace ns_std_allocator_traits_construct_Tree_node_pair_Json_jsoncpp

// @f4 0x141485c10  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_Tree_node_pair_Json_jsoncpp_2 {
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
            const char* cstr_;
            int index_;
        };
        Value(const Value& other);
        char data[0x28];
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> ObjectPair;
typedef std::pair<Json::Value::CZString, Json::Value> ObjectPairMovable;
typedef std::allocator<std::_Tree_node<ObjectPair, void*> > NodeAlloc;

namespace std
{
    template <class Allocator>
    struct allocator_traits;

    template <>
    struct allocator_traits<NodeAlloc>
    {
        template <class U, class V>
        static void construct(NodeAlloc& _Al, ObjectPair* _Ptr, V&& _V0);
    };

    // src: PC_PDB_2019 0x141485c10
    template <>
    void allocator_traits<NodeAlloc>::construct<ObjectPair, ObjectPairMovable>(NodeAlloc& _Al, ObjectPair* _Ptr, ObjectPairMovable&& _V0)
    {
        ::new ((void*)_Ptr) ObjectPair(_V0.first, _V0.second);
    }
}
}   // namespace ns_std_allocator_traits_construct_Tree_node_pair_Json_jsoncpp_2

// @f4 0x141485c60  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_Json_OurReader_StructuredError_jsoncpp {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485c60 (std::_Wrap_alloc<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_Wrap_alloc_construct_Json_OurReader_StructuredError_jsoncpp(void* allocator, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_Wrap_alloc_construct_Json_OurReader_StructuredError_jsoncpp

// @f4 0x141485cc0  VC/xmemory0:617
namespace ns_std_allocator_construct_Json_OurReader_StructuredError_jsoncpp {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485cc0 (allocator<Json::OurReader::StructuredError>::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_allocator_construct_jsoncpp(void* allocator, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_allocator_construct_Json_OurReader_StructuredError_jsoncpp

// @f4 0x141485d20  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_Json_OurReader_StructuredError_jsoncpp {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485d20 (std::allocator_traits<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_allocator_traits_construct_Json_OurReader_StructuredError_jsoncpp(void* _Al, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_allocator_traits_construct_Json_OurReader_StructuredError_jsoncpp

// @f4 0x141485d80  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_Json_OurReader_StructuredError_jsoncpp_2 {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485d80 (std::_Wrap_alloc<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError const & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_Wrap_alloc_construct_Json_OurReader_StructuredError_jsoncpp_2(void* allocator, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_Wrap_alloc_construct_Json_OurReader_StructuredError_jsoncpp_2

// @f4 0x141485de0  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_Json_OurReader_StructuredError_jsoncpp_2 {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485de0 (std::allocator_traits<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError const & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_allocator_traits_construct_Json_OurReader_StructuredError_jsoncpp_2(void* _Al, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_allocator_traits_construct_Json_OurReader_StructuredError_jsoncpp_2

// @f4 0x141485e40  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_Json_OurReader_StructuredError_jsoncpp_3 {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485e40 (std::_Wrap_alloc<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>)
// Copy-constructs the error in place (placement new).
void std_Wrap_alloc_construct_Json_OurReader_StructuredError_jsoncpp_3(void* allocator, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_Wrap_alloc_construct_Json_OurReader_StructuredError_jsoncpp_3

// @f4 0x141485ea0  VC/xmemory0:617
namespace ns_std_allocator_construct_Json_OurReader_StructuredError_jsoncpp_2 {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485ea0 (allocator<Json::OurReader::StructuredError>::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>)
// Copy-constructs the error in place (placement new).
void std_allocator_construct_jsoncpp_2(void* allocator, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_allocator_construct_Json_OurReader_StructuredError_jsoncpp_2

// @f4 0x141485f00  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_Json_OurReader_StructuredError_jsoncpp_3 {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485f00 (std::allocator_traits<allocator<Json::OurReader::StructuredError> >::construct<Json::OurReader::StructuredError,Json::OurReader::StructuredError>)
// Copy-constructs the error in place (placement new).
void std_allocator_traits_construct_Json_OurReader_StructuredError_jsoncpp_3(void* _Al, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_allocator_traits_construct_Json_OurReader_StructuredError_jsoncpp_3

// @f4 0x141485f60  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_Json_Reader_StructuredError_jsoncpp {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141485f60 (std::_Wrap_alloc<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_Wrap_alloc_construct_Json_Reader_StructuredError_jsoncpp(void* allocator, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_Wrap_alloc_construct_Json_Reader_StructuredError_jsoncpp

// @f4 0x141486020  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_Json_Reader_StructuredError_jsoncpp {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141486020 (std::allocator_traits<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_allocator_traits_construct_Json_Reader_StructuredError_jsoncpp(void* _Al, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_allocator_traits_construct_Json_Reader_StructuredError_jsoncpp

// @f4 0x141486080  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_Json_Reader_StructuredError_jsoncpp_2 {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141486080 (std::_Wrap_alloc<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError const & __ptr64>)
// Copy-constructs the error in place (placement new).
void std_Wrap_alloc_construct_Json_Reader_StructuredError_jsoncpp_2(void* allocator, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new (_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_Wrap_alloc_construct_Json_Reader_StructuredError_jsoncpp_2

// @f4 0x141486200  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_Json_Reader_StructuredError_jsoncpp_3 {
struct StructuredError {
    long long offset_start;   // 00
    long long offset_limit;   // 08
    std::string message;      // 10
};

// src: PC_PDB_2019 0x141486200 (std::allocator_traits<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError,Json::Reader::StructuredError>)
// Copy-constructs the error in place (placement new).
void std_allocator_traits_construct_Json_Reader_StructuredError_jsoncpp_2(void* _Al, StructuredError* _Ptr, const StructuredError& _V0)
{
    ::new ((void*)_Ptr) StructuredError(_V0);
}
}   // namespace ns_std_allocator_traits_construct_Json_Reader_StructuredError_jsoncpp_3

// @f4 0x141486360  VC/xmemory0:751
// src: PC_PDB_2019 0x141486360 (std::allocator_traits<std::allocator<std::string> >::construct<std::string, std::string&>)
// Copy-constructs a string in place (placement new).
void std_allocator_traits_construct_basic_string_char_traits(void* _Al, std::string* _Ptr, std::string& _V0)
{
    ::new (_Ptr) std::string(_V0);
}

// @f4 0x1414863b0  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_basic_string_char_char_traits_jsoncpp_2 {
// src: PC_PDB_2019 0x1414863b0 (std::_Wrap_alloc<std::allocator<std::string> >::construct<std::string, std::string const&>)
// Copy-constructs a string in place (placement new).
void std_Wrap_alloc_construct_basic_string_char_traits(void* allocator, std::string* _Ptr, const std::string& _V0)
{
    ::new ((void*)_Ptr) std::string(_V0);
}
}   // namespace ns_std_Wrap_alloc_construct_basic_string_char_char_traits_jsoncpp_2

// @f4 0x141486450  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_Tree_node_basic_string {
struct StringAllocator {
    void Construct(StringBuffer* dst, StringBuffer* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator::Construct(StringBuffer* _Ptr, StringBuffer* _V0)
{
    if (_Ptr) {
        _Ptr->capacity = 15;
        _Ptr->size = 0;
        _Ptr->buf[0] = 0;
        if (_V0->capacity < 16) {
            if (_V0->size + 1)
                memmove(_Ptr->buf, _V0->buf, _V0->size + 1);
        } else {
            _Ptr->ptr = _V0->ptr;
            _V0->ptr = 0;
        }
        _Ptr->size = _V0->size;
        _Ptr->capacity = _V0->capacity;
        _V0->capacity = 15;
        _V0->size = 0;
        _V0->buf[0] = 0;
    }
}
}   // namespace ns_std_Wrap_alloc_construct_Tree_node_basic_string

// @f4 0x1414864e0  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_basic_string_char_char_traits_jsoncpp_3 {
struct StringAllocator {
    void Construct(StringBuffer* dst, StringBuffer* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator::Construct(StringBuffer* _Ptr, StringBuffer* _V0)
{
    if (_Ptr) {
        _Ptr->capacity = 15;
        _Ptr->size = 0;
        _Ptr->buf[0] = 0;
        if (_V0->capacity < 16) {
            if (_V0->size + 1)
                memmove(_Ptr->buf, _V0->buf, _V0->size + 1);
        } else {
            _Ptr->ptr = _V0->ptr;
            _V0->ptr = 0;
        }
        _Ptr->size = _V0->size;
        _Ptr->capacity = _V0->capacity;
        _V0->capacity = 15;
        _V0->size = 0;
        _V0->buf[0] = 0;
    }
}
}   // namespace ns_std_Wrap_alloc_construct_basic_string_char_char_traits_jsoncpp_3

// @f4 0x141486570  VC/xmemory0:617
namespace ns_std_allocator_construct_Tree_node_basic_string {
struct StringAllocator {
    void Construct(StringBuffer* dst, StringBuffer* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator::Construct(StringBuffer* _Ptr, StringBuffer* _V0)
{
    if (_Ptr) {
        _Ptr->capacity = 15;
        _Ptr->size = 0;
        _Ptr->buf[0] = 0;
        if (_V0->capacity < 16) {
            if (_V0->size + 1)
                memmove(_Ptr->buf, _V0->buf, _V0->size + 1);
        } else {
            _Ptr->ptr = _V0->ptr;
            _V0->ptr = 0;
        }
        _Ptr->size = _V0->size;
        _Ptr->capacity = _V0->capacity;
        _V0->capacity = 15;
        _V0->size = 0;
        _V0->buf[0] = 0;
    }
}
}   // namespace ns_std_allocator_construct_Tree_node_basic_string

// @f4 0x141486600  VC/xmemory0:617
namespace ns_std_allocator_construct_basic_string_char_char_traits_jsoncpp_2 {
struct StringAllocator {
    void Construct(StringBuffer* dst, StringBuffer* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator::Construct(StringBuffer* _Ptr, StringBuffer* _V0)
{
    if (_Ptr) {
        _Ptr->capacity = 15;
        _Ptr->size = 0;
        _Ptr->buf[0] = 0;
        if (_V0->capacity < 16) {
            if (_V0->size + 1)
                memmove(_Ptr->buf, _V0->buf, _V0->size + 1);
        } else {
            _Ptr->ptr = _V0->ptr;
            _V0->ptr = 0;
        }
        _Ptr->size = _V0->size;
        _Ptr->capacity = _V0->capacity;
        _V0->capacity = 15;
        _V0->size = 0;
        _V0->buf[0] = 0;
    }
}
}   // namespace ns_std_allocator_construct_basic_string_char_char_traits_jsoncpp_2

// @f4 0x141486690  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_Tree_node_basic_string {
struct StringAllocator {
    void Construct(StringBuffer* dst, StringBuffer* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator::Construct(StringBuffer* _Ptr, StringBuffer* _V0)
{
    if (_Ptr) {
        _Ptr->capacity = 15;
        _Ptr->size = 0;
        _Ptr->buf[0] = 0;
        if (_V0->capacity < 16) {
            if (_V0->size + 1)
                memmove(_Ptr->buf, _V0->buf, _V0->size + 1);
        } else {
            _Ptr->ptr = _V0->ptr;
            _V0->ptr = 0;
        }
        _Ptr->size = _V0->size;
        _Ptr->capacity = _V0->capacity;
        _V0->capacity = 15;
        _V0->size = 0;
        _V0->buf[0] = 0;
    }
}
}   // namespace ns_std_allocator_traits_construct_Tree_node_basic_string

// @f4 0x141486720  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_basic_string_char_char_traits_jsoncpp_3 {
struct StringAllocator {
    void Construct(StringBuffer* dst, StringBuffer* src);
};

// src: reasoned name (allocator construct by move of a short-string-optimized string)
void StringAllocator::Construct(StringBuffer* _Ptr, StringBuffer* _V0)
{
    if (_Ptr) {
        _Ptr->capacity = 15;
        _Ptr->size = 0;
        _Ptr->buf[0] = 0;
        if (_V0->capacity < 16) {
            if (_V0->size + 1)
                memmove(_Ptr->buf, _V0->buf, _V0->size + 1);
        } else {
            _Ptr->ptr = _V0->ptr;
            _V0->ptr = 0;
        }
        _Ptr->size = _V0->size;
        _Ptr->capacity = _V0->capacity;
        _V0->capacity = 15;
        _V0->size = 0;
        _V0->buf[0] = 0;
    }
}
}   // namespace ns_std_allocator_traits_construct_basic_string_char_char_traits_jsoncpp_3

// @f4 0x1414867d0  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_OurReader_ErrorInfo {
// src: PC_PDB_2019 0x1414867d0

namespace Json { namespace OurReader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::OurReader::ErrorInfo ErrorInfo;

void std_Wrap_alloc_construct_OurReader_ErrorInfo(std::allocator<ErrorInfo>& alloc, ErrorInfo* _Ptr, const ErrorInfo& _V0) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(alloc, _Ptr, _V0);
}
}   // namespace ns_std_Wrap_alloc_construct_OurReader_ErrorInfo

// @f4 0x141486800  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_OurReader_ErrorInfo {
// src: PC_PDB_2019 0x141486800

namespace Json { namespace OurReader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::OurReader::ErrorInfo ErrorInfo;

void std_allocator_traits_construct_OurReader_ErrorInfo(std::allocator<ErrorInfo>& _Al, ErrorInfo* _Ptr, const ErrorInfo& _V0) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(_Al, _Ptr, _V0);
}
}   // namespace ns_std_allocator_traits_construct_OurReader_ErrorInfo

// @f4 0x141486850  VC/xmemory0:903
namespace ns_std_Wrap_alloc_construct_Reader_ErrorInfo {
// src: PC_PDB_2019 0x141486850

namespace Json { namespace Reader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::Reader::ErrorInfo ErrorInfo;

void std_Wrap_alloc_construct_Reader_ErrorInfo(std::allocator<ErrorInfo>& alloc, ErrorInfo* _Ptr, const ErrorInfo& _V0) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(alloc, _Ptr, _V0);
}
}   // namespace ns_std_Wrap_alloc_construct_Reader_ErrorInfo

// @f4 0x141486880  VC/xmemory0:751
namespace ns_std_allocator_traits_construct_Reader_ErrorInfo {
// src: PC_PDB_2019 0x141486880

namespace Json { namespace Reader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::Reader::ErrorInfo ErrorInfo;

void std_allocator_traits_construct_Reader_ErrorInfo(std::allocator<ErrorInfo>& _Al, ErrorInfo* _Ptr, const ErrorInfo& _V0) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(_Al, _Ptr, _V0);
}
}   // namespace ns_std_allocator_traits_construct_Reader_ErrorInfo

// @f4 0x141486cc0  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_Value {
namespace Json {
class Value {
public:
    class CZString {
    public:
        const char* ptr;
        unsigned int flags;
        ~CZString() { if (ptr && (flags & 3) == 1) std::free((void*)ptr); }
    };
    ~Value();
};
}
typedef std::pair<const Json::Value::CZString, Json::Value> JP;
// src: PC_PDB_2019 0x141486cc0
void std_Wrap_alloc_destroy_Value(void* al, JP* _Ptr)
{
    (void)al;
    _Ptr->~JP();
}
}   // namespace ns_std_Wrap_alloc_destroy_Value

// @f4 0x141486d10  VC/xmemory0:621
namespace ns_std_allocator_destroy_Value {
namespace Json {
class Value {
public:
    class CZString {
    public:
        const char* ptr;
        unsigned int flags;
        ~CZString() { if (ptr && (flags & 3) == 1) std::free((void*)ptr); }
    };
    ~Value();
};
}
typedef std::pair<const Json::Value::CZString, Json::Value> JP;
// src: PC_PDB_2019 0x141486d10
void std_allocator_destroy_Value(void* al, JP* _Ptr)
{
    (void)al;
    _Ptr->~JP();
}
}   // namespace ns_std_allocator_destroy_Value

// @f4 0x141486d60  VC/xmemory0:755
namespace ns_std_allocator_traits_destroy_Value {
namespace Json {
class Value {
public:
    class CZString {
    public:
        const char* ptr;
        unsigned int flags;
        ~CZString() { if (ptr && (flags & 3) == 1) std::free((void*)ptr); }
    };
    ~Value();
};
}
typedef std::pair<const Json::Value::CZString, Json::Value> JP;
// src: PC_PDB_2019 0x141486d60
void std_allocator_traits_destroy_Value(void* _Al, JP* _Ptr)
{
    (void)_Al;
    _Ptr->~JP();
}
}   // namespace ns_std_allocator_traits_destroy_Value

// @f4 0x141486db0  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_OurReader_StructuredError {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct StructuredError {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void std_Wrap_alloc_destroy_OurReader(void* unused, StructuredError* _Ptr)
{
    if (_Ptr->capacity >= 0x10) {
        operator_delete_BGSAIWorldLocation(_Ptr->data);
    }
    _Ptr->capacity = 0xF;
    _Ptr->size = 0;
    *reinterpret_cast<char*>(&_Ptr->data) = 0;
}
}   // namespace ns_std_Wrap_alloc_destroy_OurReader_StructuredError

// @f4 0x141486df0  VC/xmemory0:621
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt10(void*, uintptr_t* fields) {
    if (fields[5] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(fields[2]));
    }
    fields[5] = 15;
    fields[4] = 0;
    reinterpret_cast<char*>(fields)[0x10] = 0;
}

// @f4 0x141486e30  VC/xmemory0:755
namespace ns_std_allocator_traits_destroy_OurReader_StructuredError {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct StructuredError {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void std_allocator_traits_destroy_OurReader(void* _Al, StructuredError* _Ptr)
{
    if (_Ptr->capacity >= 0x10) {
        operator_delete_BGSAIWorldLocation(_Ptr->data);
    }
    _Ptr->capacity = 0xF;
    _Ptr->size = 0;
    *reinterpret_cast<char*>(&_Ptr->data) = 0;
}
}   // namespace ns_std_allocator_traits_destroy_OurReader_StructuredError

// @f4 0x141486e70  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_Reader_StructuredError {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct StructuredError {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void std_Wrap_alloc_destroy_Reader_StructuredError(void* unused, StructuredError* _Ptr)
{
    if (_Ptr->capacity >= 0x10) {
        operator_delete_BGSAIWorldLocation(_Ptr->data);
    }
    _Ptr->capacity = 0xF;
    _Ptr->size = 0;
    *reinterpret_cast<char*>(&_Ptr->data) = 0;
}
}   // namespace ns_std_Wrap_alloc_destroy_Reader_StructuredError

// @f4 0x141486eb0  VC/xmemory0:621
namespace ns_std_allocator_destroy_Reader {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct StructuredError {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void std_allocator_destroy_Reader(void* unused, StructuredError* _Ptr)
{
    if (_Ptr->capacity >= 0x10) {
        operator_delete_BGSAIWorldLocation(_Ptr->data);
    }
    _Ptr->capacity = 0xF;
    _Ptr->size = 0;
    *reinterpret_cast<char*>(&_Ptr->data) = 0;
}
}   // namespace ns_std_allocator_destroy_Reader

// @f4 0x141486ef0  VC/xmemory0:755
namespace ns_std_allocator_traits_destroy_Reader_StructuredError {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct StructuredError {
    uint64_t unk00;
    uint64_t unk08;
    char* data;
    uint64_t unk18;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void std_allocator_traits_destroy_Reader_StructuredError(void* _Al, StructuredError* _Ptr)
{
    if (_Ptr->capacity >= 0x10) {
        operator_delete_BGSAIWorldLocation(_Ptr->data);
    }
    _Ptr->capacity = 0xF;
    _Ptr->size = 0;
    *reinterpret_cast<char*>(&_Ptr->data) = 0;
}
}   // namespace ns_std_allocator_traits_destroy_Reader_StructuredError

// @f4 0x141486f30  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_Tree_node_basic_string_char_traits {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_Wrap_alloc_destroy_Tree_node_basic_string_char_traits(void* apThis, String* _Ptr)
{
	if (_Ptr->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(_Ptr->pData);
	_Ptr->uiReserved = 0xf;
	_Ptr->uiSize = 0;
	*reinterpret_cast<char*>(_Ptr) = 0;
}
}   // namespace ns_std_Wrap_alloc_destroy_Tree_node_basic_string_char_traits

// @f4 0x141486f70  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_basic_string_char_char_traits {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_Wrap_alloc_destroy_basic_string_char_char_traits(void* apThis, String* _Ptr)
{
	if (_Ptr->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(_Ptr->pData);
	_Ptr->uiReserved = 0xf;
	_Ptr->uiSize = 0;
	*reinterpret_cast<char*>(_Ptr) = 0;
}
}   // namespace ns_std_Wrap_alloc_destroy_basic_string_char_char_traits

// @f4 0x141486fb0  VC/xmemory0:621
namespace ns_std_allocator_destroy_Tree_node_basic_string_char_char_traits {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_destroy_Tree_node_basic_string_char_char_traits(void* apThis, String* _Ptr)
{
	if (_Ptr->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(_Ptr->pData);
	_Ptr->uiReserved = 0xf;
	_Ptr->uiSize = 0;
	*reinterpret_cast<char*>(_Ptr) = 0;
}
}   // namespace ns_std_allocator_destroy_Tree_node_basic_string_char_char_traits

// @f4 0x141486ff0  VC/xmemory0:621
namespace ns_std_allocator_destroy_basic_string {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_destroy_basic_string(void* apThis, String* _Ptr)
{
	if (_Ptr->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(_Ptr->pData);
	_Ptr->uiReserved = 0xf;
	_Ptr->uiSize = 0;
	*reinterpret_cast<char*>(_Ptr) = 0;
}
}   // namespace ns_std_allocator_destroy_basic_string

// @f4 0x141487030  VC/xmemory0:755
namespace ns_std_allocator_traits_destroy_Tree_node_basic_string_char_traits {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_traits_destroy_Tree_node_basic_string_char_traits(void* _Al, String* _Ptr)
{
	if (_Ptr->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(_Ptr->pData);
	_Ptr->uiReserved = 0xf;
	_Ptr->uiSize = 0;
	*reinterpret_cast<char*>(_Ptr) = 0;
}
}   // namespace ns_std_allocator_traits_destroy_Tree_node_basic_string_char_traits

// @f4 0x141487070  VC/xmemory0:755
namespace ns_std_allocator_traits_destroy_basic_string_char_char_traits {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_traits_destroy_basic_string_char_char_traits(void* _Al, String* _Ptr)
{
	if (_Ptr->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(_Ptr->pData);
	_Ptr->uiReserved = 0xf;
	_Ptr->uiSize = 0;
	*reinterpret_cast<char*>(_Ptr) = 0;
}
}   // namespace ns_std_allocator_traits_destroy_basic_string_char_char_traits

// @f4 0x1414870b0  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_OurReader_ErrorInfo {
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt18(void*, uintptr_t* _Ptr) {
    if (_Ptr[6] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(_Ptr[3]));
    }
    _Ptr[6] = 15;
    _Ptr[5] = 0;
    reinterpret_cast<char*>(_Ptr)[0x18] = 0;
}
}   // namespace ns_std_Wrap_alloc_destroy_OurReader_ErrorInfo

// @f4 0x1414870f0  VC/xmemory0:621
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt18(void*, uintptr_t* fields) {
    if (fields[6] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(fields[3]));
    }
    fields[6] = 15;
    fields[5] = 0;
    reinterpret_cast<char*>(fields)[0x18] = 0;
}

// @f4 0x141487130  VC/xmemory0:755
namespace ns_std_allocator_traits_destroy_OurReader_ErrorInfo {
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt18(void*, uintptr_t* _Ptr) {
    if (_Ptr[6] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(_Ptr[3]));
    }
    _Ptr[6] = 15;
    _Ptr[5] = 0;
    reinterpret_cast<char*>(_Ptr)[0x18] = 0;
}
}   // namespace ns_std_allocator_traits_destroy_OurReader_ErrorInfo

// @f4 0x141487170  VC/xmemory0:907
namespace ns_std_Wrap_alloc_std_allocator_Json_PathArgument_destroy_Json_PathArgument {
void FreeDefaultAlignedAllocation(void* apMemory);
struct PathArgument
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_Wrap_alloc_std_allocator_Json_PathArgument_destroy_Json_PathArgument(void* apThis, PathArgument* _Ptr)
{
	if (_Ptr->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(_Ptr->pData);
	_Ptr->uiReserved = 0xf;
	_Ptr->uiSize = 0;
	*reinterpret_cast<char*>(_Ptr) = 0;
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_PathArgument_destroy_Json_PathArgument

// @f4 0x1414871b0  VC/xmemory0:621
namespace ns_std_allocator_Json_PathArgument_destroy_Json_PathArgument {
void FreeDefaultAlignedAllocation(void* apMemory);
struct PathArgument
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_Json_PathArgument_destroy_Json_PathArgument(void* apThis, PathArgument* _Ptr)
{
	if (_Ptr->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(_Ptr->pData);
	_Ptr->uiReserved = 0xf;
	_Ptr->uiSize = 0;
	*reinterpret_cast<char*>(_Ptr) = 0;
}
}   // namespace ns_std_allocator_Json_PathArgument_destroy_Json_PathArgument

// @f4 0x1414871f0  VC/xmemory0:755
namespace ns_std_allocator_traits_destroy_PathArgument {
void FreeDefaultAlignedAllocation(void* apMemory);
struct PathArgument
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_traits_destroy_PathArgument(void* _Al, PathArgument* _Ptr)
{
	if (_Ptr->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(_Ptr->pData);
	_Ptr->uiReserved = 0xf;
	_Ptr->uiSize = 0;
	*reinterpret_cast<char*>(_Ptr) = 0;
}
}   // namespace ns_std_allocator_traits_destroy_PathArgument

// @f4 0x141487230  VC/xutility:2984
// std_equal: a sort entry point: passes the range and the (empty) comparison object on to std_Equal. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void std_Equal(void* a_first, void* a_last, Less a_pred);

void std_equal(void* a_first, void* a_last, Less a_pred)
{
    std_Equal(a_first, a_last, a_pred);
}

// @f4 0x1414875c0  VC/xtree:1157
namespace ns_std_Tree_insert_Tmap_traits_Json_Value_jsoncpp {
// The range constructor.  src: traced callee
extern "C" void* std_Tree_buy_Buynode_pair_Json_Value_jsoncpp(void* self, void* a4);

// The range filler.  src: traced callee
extern "C" void std_Tree_Insert_hint_Json(void* self, void* a2, void* a3, void* a4, void* a5);

// The owner.  src: reasoned name
struct Owner {
    uint8_t m_pad000[4];
};

// Builds the range and returns the first argument.  src: reasoned name
void* std_Tree_insert_Tmap_traits_Json_Value_jsoncpp(Owner* self, void* a2, void* volatile _Where, void* _Val)
{
    void* result = std_Tree_buy_Buynode_pair_Json_Value_jsoncpp(self, _Val);
    std_Tree_Insert_hint_Json(self, a2, _Where, (char*)result + 0x20, result);
    return a2;
}
}   // namespace ns_std_Tree_insert_Tmap_traits_Json_Value_jsoncpp

// @f4 0x141487610  VC/xtree:1157
namespace ns_std_Tree_insert_Tmap_traits_Json_Value_jsoncpp_2 {
// std::map<Json::Value::CZString, Json::Value>::insert with a hint, jsoncpp's
// value map.  src: PDB 1.10.155
//
// The owning container of the ordered tree.
struct JsonMap;

// One stored key/value pair.  src: PDB 1.10.155 (pair<CZString, Value>)
struct JsonMapPair {
    void* key;    // 0x00, Json::Value::CZString
    void* value;  // 0x08, Json::Value
};

// A node of the red-black tree.  src: PDB 1.10.155 (_Tree_node)
struct TreeNode {
    TreeNode* left;      // 0x00
    TreeNode* parent;    // 0x08
    TreeNode* right;     // 0x10
    char color;          // 0x18
    char isNil;          // 0x19
    char pad[6];         // 0x1a
    JsonMapPair pair;    // 0x20
};

// A tree iterator, one node pointer.  src: PDB 1.10.155 (_Tree_iterator)
struct TreeIterator {
    TreeNode* node;
};

// Allocates a node and copies the value into it.  src: PDB 1.10.155 (_Buynode)
TreeNode* std_Tree_buy_Buynode_pair_Json_Value_jsoncpp_2(JsonMap* map, const JsonMapPair* value);

// Links the new node at the hinted position.  src: PDB 1.10.155 (_Insert_hint)
void std_Tree_Insert_hint_Json(JsonMap* map, TreeIterator* result, const TreeNode* where, const JsonMapPair* value, TreeNode* node);

// src: PDB 1.10.155 std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,...>>::insert
TreeIterator* std_Tree_insert_Tmap_traits_Json_Value_jsoncpp_2(JsonMap* map, TreeIterator* result, TreeIterator _Where, const JsonMapPair* _Val)
{
    TreeNode* node = std_Tree_buy_Buynode_pair_Json_Value_jsoncpp_2(map, _Val);
    std_Tree_Insert_hint_Json(map, result, _Where.node, &node->pair, node);
    return result;
}
}   // namespace ns_std_Tree_insert_Tmap_traits_Json_Value_jsoncpp_2

// @f4 0x141487660  VC/xutility:3145
// std_lexicographical_compare: a sort entry point: passes the range and the (empty) comparison object on to std_Lexicographical_compare. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void std_Lexicographical_compare(void* a_first, void* a_last, Less a_pred);

void std_lexicographical_compare(void* a_first, void* a_last, Less a_pred)
{
    std_Lexicographical_compare(a_first, a_last, a_pred);
}

// @f4 0x141487720  VC/deque:877
namespace ns_std_Deque_alloc_ctor_Value {
void* AllocateDefaultAlignedBytes(uint64_t size);

// The runtime's out-of-memory throw helper.
// src: shared symbol map (__imp_? _Xbad_alloc@std@@YAXXZ)
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// One link of the list: two pointers.
// src: reasoned name
class Link {
public:
    void* next;  // +0x00
    void* prev;  // +0x08

    Link() : next(NULL), prev(NULL) {}

    // The engine's aligned default allocator.
    // src: shared symbol map
    static void* operator new(size_t size)
    {
        return AllocateDefaultAlignedBytes(size);
    }
};

// The list object.
// src: reasoned name
struct LinkList {
    Link* head;  // +0x00
    void* first;   // +0x08
    void* second;  // +0x10
    void* third;   // +0x18
    void* fourth;  // +0x20
};

// Creates the sentinel link and points it back at the list.
// src: reasoned name
LinkList* InitLinkList(LinkList* self)
{
    self->head = NULL;
    self->first = NULL;
    self->second = NULL;
    self->third = NULL;
    self->fourth = NULL;
    Link* link = static_cast<Link*>(AllocateDefaultAlignedBytes(sizeof(Link)));
    if (link == NULL)
        std::_Xbad_alloc();
    self->head = link;
    link->next = NULL;
    link->prev = NULL;
    self->head->next = self;
    return self;
}
}   // namespace ns_std_Deque_alloc_ctor_Value

// @f4 0x141487780  VC/deque:877
uint64_t operator_new(uint32_t);

uint64_t std_Deque_alloc_ctor_OurReader(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = operator_new(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(self) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(value10) = self;
    return self;
}

// @f4 0x1414877e0  VC/deque:877
namespace ns_std_Deque_alloc_ctor_Reader {
uint64_t operator_new(uint32_t);

uint64_t std_Deque_alloc_ctor_Reader(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = operator_new(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(self) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(value10) = self;
    return self;
}
}   // namespace ns_std_Deque_alloc_ctor_Reader

// @f4 0x141487840
namespace ns_std_Deque_const_iterator_ctor_Value_Deque_const_iterator {
extern "C" {
    extern void* imp_0_Lockit_std_QEAA_H_Z;
    extern void* imp_1_Lockit_std_QEAA_XZ;
}

struct _Container_proxy {
    _Container_proxy* next;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source {
    _Container_proxy* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result {
    _Container_proxy* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* std_Deque_const_iterator_ctor_Value_Deque_const_iterator(std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* self, std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    _Container_proxy* node = src->head;
    if (node != nullptr) {
        _Container_proxy* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(imp_0_Lockit_std_QEAA_H_Z)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(imp_1_Lockit_std_QEAA_XZ)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_std_Deque_const_iterator_ctor_Value_Deque_const_iterator

// @f4 0x1414878a0  VC/deque:303
namespace ns_std_Deque_const_iterator_ctor_Value_uint64 {
namespace std
{
    class __declspec(dllimport) _Lockit
    {
    public:
        explicit _Lockit(int kind);
        ~_Lockit();
    private:
        int _Locktype;
    };
}

struct _Container_base12
{
    void* proxy;                    // 0x00
};

struct Iterator
{
    void* proxy;                    // 0x00
    void* nextIter;                 // 0x08
    void* ptr;                      // 0x10

    Iterator* std_Deque_const_iterator_ctor_Value_uint64(void* node, const _Container_base12* container);
};

Iterator* Iterator::std_Deque_const_iterator_ctor_Value_uint64(void* _Off, const _Container_base12* _Pdeque)
{
    proxy = 0;
    nextIter = 0;
    if (_Pdeque == 0)
    {
        std::_Lockit lock(3);
    }
    else
    {
        proxy = _Pdeque->proxy;
    }
    ptr = _Off;
    return this;
}
}   // namespace ns_std_Deque_const_iterator_ctor_Value_uint64

// @f4 0x141487910
namespace ns_std_Deque_const_iterator_ctor_OurReader_Deque_const_iterator {
extern "C" {
    extern void* imp_0_Lockit_std_QEAA_H_Z;
    extern void* imp_1_Lockit_std_QEAA_XZ;
}

struct _Container_proxy {
    _Container_proxy* next;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source {
    _Container_proxy* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result {
    _Container_proxy* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* std_Deque_const_iterator_ctor_OurReader_Deque_const_iterator(std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* self, std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    _Container_proxy* node = src->head;
    if (node != nullptr) {
        _Container_proxy* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(imp_0_Lockit_std_QEAA_H_Z)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(imp_1_Lockit_std_QEAA_XZ)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_std_Deque_const_iterator_ctor_OurReader_Deque_const_iterator

// @f4 0x141487970  VC/deque:303
namespace ns_std_Deque_const_iterator_ctor_OurReader_uint64 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct _Container_base12
{
    ContainerProxy* proxy;
};

struct CheckedIterator
{
    ContainerProxy* proxy;
    CheckedIterator* nextIter;
    void* ptr;

    void Adopt(const _Container_base12* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator* std_Deque_const_iterator_ctor_OurReader_uint64(CheckedIterator* self, void* _Off, const _Container_base12* _Pdeque)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(_Pdeque);
    self->ptr = _Off;
    return self;
}
}   // namespace ns_std_Deque_const_iterator_ctor_OurReader_uint64

// @f4 0x1414879e0
namespace ns_std_Deque_const_iterator_ctor_Reader_Deque_const_iterator {
extern "C" {
    extern void* imp_0_Lockit_std_QEAA_H_Z;
    extern void* imp_1_Lockit_std_QEAA_XZ;
}

struct _Container_proxy {
    _Container_proxy* next;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source {
    _Container_proxy* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result {
    _Container_proxy* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* std_Deque_const_iterator_ctor_Reader_Deque_const_iterator(std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* self, std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    _Container_proxy* node = src->head;
    if (node != nullptr) {
        _Container_proxy* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(imp_0_Lockit_std_QEAA_H_Z)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(imp_1_Lockit_std_QEAA_XZ)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_std_Deque_const_iterator_ctor_Reader_Deque_const_iterator

// @f4 0x141487a40  VC/deque:303
namespace ns_std_Deque_const_iterator_ctor_Reader_uint64 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct _Container_base12
{
    ContainerProxy* proxy;
};

struct CheckedIterator
{
    ContainerProxy* proxy;
    CheckedIterator* nextIter;
    void* ptr;

    void Adopt(const _Container_base12* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator* std_Deque_const_iterator_ctor_Reader_uint64(CheckedIterator* self, void* _Off, const _Container_base12* _Pdeque)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(_Pdeque);
    self->ptr = _Off;
    return self;
}
}   // namespace ns_std_Deque_const_iterator_ctor_Reader_uint64

// @f4 0x141487ab0
namespace ns_std_Deque_iterator_std_Deque_val_std_Deque_simple_types_Json_Value_ctor_Deque_iterator {
extern "C" {
    extern void* imp_0_Lockit_std_QEAA_H_Z;
    extern void* imp_1_Lockit_std_QEAA_XZ;
}

struct _Container_proxy {
    _Container_proxy* next;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source {
    _Container_proxy* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result {
    _Container_proxy* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* std_Deque_iterator_std_Deque_val_std_Deque_simple_types_Json_Value_ctor_Deque_iterator(std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* self, std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    _Container_proxy* node = src->head;
    if (node != nullptr) {
        _Container_proxy* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(imp_0_Lockit_std_QEAA_H_Z)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(imp_1_Lockit_std_QEAA_XZ)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_std_Deque_iterator_std_Deque_val_std_Deque_simple_types_Json_Value_ctor_Deque_iterator

// @f4 0x141487b10  VC/deque:586
namespace ns_std_Deque_iterator_std_Deque_val_std_Deque_simple_types_Json_Value_ctor_uint64 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct _Container_base12
{
    ContainerProxy* proxy;
};

struct CheckedIterator
{
    ContainerProxy* proxy;
    CheckedIterator* nextIter;
    void* ptr;

    void Adopt(const _Container_base12* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator* std_Deque_iterator_std_Deque_val_std_Deque_simple_types_Json_Value_ctor_uint64(CheckedIterator* self, void* _Off, const _Container_base12* _Pdeque)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(_Pdeque);
    self->ptr = _Off;
    return self;
}
}   // namespace ns_std_Deque_iterator_std_Deque_val_std_Deque_simple_types_Json_Value_ctor_uint64

// @f4 0x141487b80
struct IteratorNode
{
    IteratorNode *next;
};

struct IteratorState
{
    IteratorNode *node;
    void *owner;
    void *value;
};

IteratorState *std_Deque_iterator_ctor_OurReader_Deque_iterator(IteratorState *result, const IteratorState *source)
{
    result->node = 0;
    result->owner = 0;
    if (source->node) {
        if (!source->node->next) {
            std::_Lockit lock(3);
        } else {
            result->node = source->node->next->next;
        }
    }
    result->value = source->value;
    return result;
}

// @f4 0x141487be0  VC/deque:586
struct StreamRegistration
{
    void* sharedState;
    void* next;
    void* stream;
};

StreamRegistration* std_Deque_iterator_ctor_OurReader_uint64(StreamRegistration* registration, void* stream, const StreamRegistration* source)
{
    registration->sharedState = 0;
    registration->next = 0;
    if (source == 0)
    {
        {
            std::_Lockit lock(_LOCK_DEBUG);
        }
        registration->stream = stream;
    }
    else
    {
        void* sharedState = source->sharedState;
        registration->stream = stream;
        registration->sharedState = sharedState;
    }
    return registration;
}

// @f4 0x141487c50
namespace ns_std_Deque_iterator_ctor_Reader_Deque_iterator {
extern "C" {
    extern void* imp_0_Lockit_std_QEAA_H_Z;
    extern void* imp_1_Lockit_std_QEAA_XZ;
}

struct _Container_proxy {
    _Container_proxy* next;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source {
    _Container_proxy* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result {
    _Container_proxy* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* std_Deque_iterator_ctor_Reader_Deque_iterator(std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Result* self, std_Deque_const_iterator_ctor_Value_Deque_const_iterator_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    _Container_proxy* node = src->head;
    if (node != nullptr) {
        _Container_proxy* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(imp_0_Lockit_std_QEAA_H_Z)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(imp_1_Lockit_std_QEAA_XZ)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_std_Deque_iterator_ctor_Reader_Deque_iterator

// @f4 0x141487cb0  VC/deque:586
namespace ns_std_Deque_iterator_ctor_Reader_uint64 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct _Container_base12
{
    ContainerProxy* proxy;
};

struct CheckedIterator
{
    ContainerProxy* proxy;
    CheckedIterator* nextIter;
    void* ptr;

    void Adopt(const _Container_base12* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator* std_Deque_iterator_ctor_Reader_uint64(CheckedIterator* self, void* _Off, const _Container_base12* _Pdeque)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(_Pdeque);
    self->ptr = _Off;
    return self;
}
}   // namespace ns_std_Deque_iterator_ctor_Reader_uint64

// @f4 0x141487d90  VC/xtree:1071
namespace ns_std_Tree_ctor_Tmap_traits_Json_Value_jsoncpp {
void* std_Tree_alloc_Buyheadnode_Json(void*);

void* std_Tree_ctor_Tmap_traits_Json_Value_jsoncpp(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_Json(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_ctor_Tmap_traits_Json_Value_jsoncpp

// @f4 0x141487e10  VC/xtree:1071
namespace ns_std_Tree_ctor_Tset_traits_basic_string {
void* std_Tree_alloc_Buyheadnode_basic_string_char_traits(void*);

void* std_Tree_ctor_Tset_traits_basic_string(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_basic_string_char_traits(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_ctor_Tset_traits_basic_string

// @f4 0x141487e40  VC/xtree:776
namespace ns_std_Tree_alloc_ctor_Json {
void* std_Tree_alloc_Buyheadnode_Json(void*);

void* std_Tree_alloc_ctor_Json(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_Json(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_alloc_ctor_Json

// @f4 0x141487e70  VC/xtree:776
namespace ns_std_Tree_alloc_ctor_basic_string_char_traits {
void* std_Tree_alloc_Buyheadnode_basic_string_char_traits(void*);

void* std_Tree_alloc_ctor_basic_string_char_traits(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_basic_string_char_traits(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_alloc_ctor_basic_string_char_traits

// @f4 0x141487ea0  VC/xtree:893
namespace ns_std_Tree_buy_ctor_Json {
void* std_Tree_alloc_Buyheadnode_Json(void*);

void* std_Tree_buy_ctor_Json(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_Json(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_buy_ctor_Json

// @f4 0x141487ed0  VC/xtree:893
namespace ns_std_Tree_buy_ctor_basic_string_char_traits {
void* std_Tree_alloc_Buyheadnode_basic_string_char_traits(void*);

void* std_Tree_buy_ctor_basic_string_char_traits(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_basic_string_char_traits(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_buy_ctor_basic_string_char_traits

// @f4 0x141487f00  VC/xtree:1007
namespace ns_std_Tree_comp_ctor_Json {
void* std_Tree_alloc_Buyheadnode_Json(void*);

void* std_Tree_comp_ctor_Json(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_Json(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_comp_ctor_Json

// @f4 0x141487f30  VC/xtree:1007
namespace ns_std_Tree_comp_ctor_Tset_traits_basic_string {
void* std_Tree_alloc_Buyheadnode_basic_string_char_traits(void*);

void* std_Tree_comp_ctor_Tset_traits_basic_string(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_basic_string_char_traits(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_comp_ctor_Tset_traits_basic_string

// @f4 0x141488390  VC/xstring:898
// The string keeps its characters either inline (up to 15) or in a heap buffer.  // src: PDB 1.10.155
struct StringObj {
    union {
        char buffer[16];
        char* pointer;
    } data;
    size_t length;
    size_t capacity;
};

// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string(basic_string&&)  // src: PDB 1.10.155
StringObj* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_basic_string_jsoncpp(StringObj* self, StringObj* other)
{
    self->capacity = 15;
    self->length = 0;
    self->data.buffer[0] = 0;
    if (other->capacity < 16) {
        size_t copyLength = other->length + 1;
        if (copyLength != 0)
            memmove(self, other, copyLength);
    } else {
        self->data.pointer = other->data.pointer;
        other->data.pointer = nullptr;
    }
    self->length = other->length;
    self->capacity = other->capacity;
    other->capacity = 15;
    other->length = 0;
    other->data.buffer[0] = 0;
    return self;
}

// @f4 0x141488410  VC/xstring:870
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_jsoncpp {
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void* text, const char* source, unsigned long long count);

// src: reasoned (std::string layout: 16-byte buffer or pointer, size, reserve)
struct String {
    union {
        char buffer[16];
        char* pointer;
    };
    unsigned long long size;     // 10
    unsigned long long reserve;  // 18
};

// src: reasoned (std::string range constructor); empty string, then assigns [begin, end) when not empty. Name unknown.
String* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_jsoncpp(String* text, const char* _First, const char* _Last)
{
    text->reserve = 15;
    text->size = 0;
    text->buffer[0] = 0;
    if (_First != _Last) {
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(text, _First, _Last - _First);
    }
    return text;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_jsoncpp

// @f4 0x141488450  VC/xstring:777
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_uint64_jsoncpp {
struct StringStorage
{
    union
    {
        char inlineBuffer[16];
        char* heapBuffer;
    };
    size_t length;
    size_t capacity;

    StringStorage* std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_uint64_jsoncpp(const char* text, size_t textLength);
};

StringStorage* std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(StringStorage* string, const char* text, size_t length);

StringStorage* StringStorage::std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_uint64_jsoncpp(const char* _Ptr, size_t _Count)
{
    capacity = sizeof(inlineBuffer) - 1;
    length = 0;
    inlineBuffer[0] = '\0';
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(this, _Ptr, _Count);
    return this;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_ctor_uint64_jsoncpp

// @f4 0x141488480  VC/deque:956
uint64_t operator_new(uint32_t);

uint64_t std_deque_Json_Value_std_allocator_Json_Value_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = operator_new(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(self) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(value10) = self;
    return self;
}

// @f4 0x1414884e0  VC/deque:956
namespace ns_std_deque_ctor {
uint64_t operator_new(uint32_t);

uint64_t std_deque_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = operator_new(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(self) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(value10) = self;
    return self;
}
}   // namespace ns_std_deque_ctor

// @f4 0x141488540  VC/deque:956
uint64_t operator_new(uint32_t);

uint64_t std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = operator_new(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(self) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(value10) = self;
    return self;
}

// @f4 0x1414885a0  VC/map:110
namespace ns_std_map_ctor_Json_Value_CZString_jsoncpp {
// src: reasoned (an empty tag passed by address)
struct Tag
{
};

// src: reasoned
struct Object
{
    Object* std_map_ctor_Json_Value_CZString_jsoncpp(void* source);
};

void std_Tree_ctor_Tmap_traits_Json_Value_jsoncpp_2(Object* object, void* source, Tag* tag);

// Initialises the object from the source and returns it.
Object* Object::std_map_ctor_Json_Value_CZString_jsoncpp(void* _Right)
{
    Tag tag;
    std_Tree_ctor_Tmap_traits_Json_Value_jsoncpp_2(this, _Right, &tag);
    return this;
}
}   // namespace ns_std_map_ctor_Json_Value_CZString_jsoncpp

// @f4 0x1414885c0  VC/map:92
namespace ns_std_map_ctor_Json_Value_CZString_jsoncpp_2 {
void* std_Tree_alloc_Buyheadnode_Json(void*);

void* std_map_ctor_Json_Value_CZString_jsoncpp_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_Json(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_map_ctor_Json_Value_CZString_jsoncpp_2

// @f4 0x1414885f0
namespace ns_std_pair_Json_Value_CZString_Json_Value_ctor_jsoncpp_4 {
namespace Json
{
class Value
{
public:
    class CZString
    {
    public:
        CZString(const CZString& arOther);
        ~CZString();

        unsigned char m_pad_0000[16];       // +0x00
    };

    Value(const Value& arOther);
    ~Value();

    unsigned char m_pad_0000[40];           // +0x00
};
}

namespace std
{
template <class A, class B>
struct pair
{
    A first;                                // +0x00
    B second;                               // +0x10

    pair(const pair& arThat)
        : first(arThat.first), second(arThat.second)
    {
    }
};
}

template struct std::pair<const Json::Value::CZString, Json::Value>;

// src: PC_PDB_2019 0x1414885f0
}   // namespace ns_std_pair_Json_Value_CZString_Json_Value_ctor_jsoncpp_4

// @f4 0x141488630  VC/Set:68
void* std_Tree_alloc_Buyheadnode_basic_string_char_traits(void*);

void* std_set_ctor_char(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_basic_string_char_traits(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}

// @f4 0x141488660  VC/Stack:28
namespace ns_std_stack_Json_Value_std_deque_Json_Value_std_allocator_Json_Value_ctor {
// The 16-byte block the container allocates first.  src: reasoned name
struct Block {
    void* m_owner;   // +0x00
    void* m_field8;  // +0x08
};

// The container initialised by this function.  src: reasoned name
struct Container {
    Block* m_block;  // +0x00
    void* m_f8;      // +0x08
    void* m_f10;     // +0x10
    void* m_f18;     // +0x18
    void* m_f20;     // +0x20
};

// Allocates aligned bytes.  src: reasoned name
void* AllocateDefaultAlignedBytes(size_t size);

// The standard library's out-of-memory reporter.  src: CRT
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// Initialises the container and its first block.  src: reasoned name
Container* InitContainer(Container* self)
{
    self->m_block = NULL;
    self->m_f8 = NULL;
    self->m_f10 = NULL;
    self->m_f18 = NULL;
    self->m_f20 = NULL;

    Block* block = (Block*)AllocateDefaultAlignedBytes(0x10);
    if (block == NULL)
        std::_Xbad_alloc();

    self->m_block = block;
    block->m_owner = NULL;
    block->m_field8 = NULL;

    Block* current = self->m_block;
    current->m_owner = self;

    return self;
}
}   // namespace ns_std_stack_Json_Value_std_deque_Json_Value_std_allocator_Json_Value_ctor

// @f4 0x141488820  jsoncpp/src/lib_json/jsoncpp.cpp:4781
#pragma push_macro("CPPTL_AUTOLINK_DLL")
#pragma push_macro("CPPTL_AUTOLINK_NAME")
#pragma push_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma push_macro("JSONCPP_DEPRECATED")
#pragma push_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma push_macro("JSON_API")
#pragma push_macro("JSON_ASSERT")
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma push_macro("JSON_CONFIG_H_INCLUDED")
#pragma push_macro("JSON_FAIL_MESSAGE")
#pragma push_macro("JSON_FORWARDS_H_INCLUDED")
#pragma push_macro("JSON_HAS_INT64")
#pragma push_macro("JSON_JSON_H_INCLUDED")
#pragma push_macro("JSON_USE_CPPTL")
#pragma push_macro("JSON_USE_EXCEPTION")
#pragma push_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma push_macro("JSON_WRITER_H_INCLUDED")
namespace ns_Json_BuiltStyledStreamWriter_ctor {
#define JSON_USE_EXCEPTION 0
#ifndef JSON_JSON_H_INCLUDED
#define JSON_JSON_H_INCLUDED
#ifndef JSON_AUTOLINK_H_INCLUDED
#define JSON_AUTOLINK_H_INCLUDED
#ifndef JSON_CONFIG_H_INCLUDED
#define JSON_CONFIG_H_INCLUDED
#ifndef JSON_USE_EXCEPTION
#define JSON_USE_EXCEPTION 1
#endif
#ifdef JSON_IN_CPPTL
#ifndef JSON_USE_CPPTL
#define JSON_USE_CPPTL 1
#endif
#endif
#ifdef JSON_IN_CPPTL
#define JSON_API CPPTL_API
#elif defined(JSON_DLL_BUILD)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllexport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#elif defined(JSON_DLL)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllimport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#endif // ifdef JSON_IN_CPPTL
#if !defined(JSON_API)
#define JSON_API
#endif
#if defined(_MSC_VER) && _MSC_VER <= 1200 // MSVC 6
#define JSON_USE_INT64_DOUBLE_CONVERSION 1
#pragma warning(disable : 4786)
#endif // if defined(_MSC_VER)  &&  _MSC_VER < 1200 // MSVC 6
#if defined(_MSC_VER) && _MSC_VER >= 1500 // MSVC 2008
#define JSONCPP_DEPRECATED(message) __declspec(deprecated(message))
#elif defined(__clang__) && defined(__has_feature)
#if __has_feature(attribute_deprecated_with_message)
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#endif
#elif defined(__GNUC__) &&  (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 5))
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#elif defined(__GNUC__) &&  (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 1))
#define JSONCPP_DEPRECATED(message)  __attribute__((__deprecated__))
#endif
#if !defined(JSONCPP_DEPRECATED)
#define JSONCPP_DEPRECATED(message)
#endif // if !defined(JSONCPP_DEPRECATED)
namespace Json {
typedef int Int;
typedef unsigned int UInt;
#if defined(JSON_NO_INT64)
typedef int LargestInt;
typedef unsigned int LargestUInt;
#undef JSON_HAS_INT64
#else                 // if defined(JSON_NO_INT64)
#if defined(_MSC_VER) // Microsoft Visual Studio
typedef __int64 Int64;
typedef unsigned __int64 UInt64;
#else                 // if defined(_MSC_VER) // Other platforms, use long long
typedef long long int Int64;
typedef unsigned long long int UInt64;
#endif // if defined(_MSC_VER)
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;
#define JSON_HAS_INT64
#endif // if defined(JSON_NO_INT64)
} // end namespace Json
#endif // JSON_CONFIG_H_INCLUDED
#ifdef JSON_IN_CPPTL
#endif
#if !defined(JSON_NO_AUTOLINK) && !defined(JSON_DLL_BUILD) &&                   !defined(JSON_IN_CPPTL)
#define CPPTL_AUTOLINK_NAME "json"
#undef CPPTL_AUTOLINK_DLL
#ifdef JSON_DLL
#define CPPTL_AUTOLINK_DLL
#endif
#endif
#endif // JSON_AUTOLINK_H_INCLUDED
#ifndef CPPTL_JSON_H_INCLUDED
#define CPPTL_JSON_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#ifndef JSON_FORWARDS_H_INCLUDED
#define JSON_FORWARDS_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
namespace Json {
class FastWriter;
class StyledWriter;
class Reader;
class Features;
typedef unsigned int ArrayIndex;
class StaticString;
class Path;
class PathArgument;
class Value;
class ValueIteratorBase;
class ValueIterator;
class ValueConstIterator;
} // namespace Json
#endif // JSON_FORWARDS_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)
#ifndef JSON_USE_CPPTL_SMALLMAP
#else
#endif
#ifdef JSON_USE_CPPTL
#endif
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class JSON_API Exception;
class JSON_API RuntimeError;
class JSON_API LogicError;
void throwRuntimeError(std::string const& msg);
void throwLogicError(std::string const& msg);
enum ValueType {
  nullValue = 0, ///< 'null' value
  intValue,      ///< signed integer value
  uintValue,     ///< unsigned integer value
  realValue,     ///< double value
  stringValue,   ///< UTF-8 string value
  booleanValue,  ///< bool value
  arrayValue,    ///< array value (ordered list)
  objectValue    ///< object value (collection of name/value pairs).
};
enum CommentPlacement {
  commentBefore = 0,      ///< a comment placed on the line before a value
  commentAfterOnSameLine, ///< a comment just after a value on the same line
  commentAfter, ///< a comment on the line after a value (only make sense for
  numberOfCommentPlacement
};
class JSON_API StaticString {
public:
  explicit StaticString(const char* czstring) : c_str_(czstring) {}
  operator const char*() const { return c_str_; }
  const char* c_str() const { return c_str_; }
private:
  const char* c_str_;
};
class JSON_API Value {
  friend class ValueIteratorBase;
public:
  typedef std::vector<std::string> Members;
  typedef ValueIterator iterator;
  typedef ValueConstIterator const_iterator;
  typedef Json::UInt UInt;
  typedef Json::Int Int;
#if defined(JSON_HAS_INT64)
  typedef Json::UInt64 UInt64;
  typedef Json::Int64 Int64;
#endif // defined(JSON_HAS_INT64)
  typedef Json::LargestInt LargestInt;
  typedef Json::LargestUInt LargestUInt;
  typedef Json::ArrayIndex ArrayIndex;
  static const Value& null;  ///< We regret this reference to a global instance; prefer the simpler Value().
  static const Value& nullRef;  ///< just a kludge for binary-compatibility; same as null
  static const LargestInt minLargestInt;
  static const LargestInt maxLargestInt;
  static const LargestUInt maxLargestUInt;
  static const Int minInt;
  static const Int maxInt;
  static const UInt maxUInt;
#if defined(JSON_HAS_INT64)
  static const Int64 minInt64;
  static const Int64 maxInt64;
  static const UInt64 maxUInt64;
#endif // defined(JSON_HAS_INT64)
private:
#ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION
  class CZString {
  public:
    enum DuplicationPolicy {
      noDuplication = 0,
      duplicate,
      duplicateOnCopy
    };
    CZString(ArrayIndex index);
    CZString(char const* str, unsigned length, DuplicationPolicy allocate);
    CZString(CZString const& other);
    ~CZString();
    CZString& operator=(CZString other);
    bool operator<(CZString const& other) const;
    bool operator==(CZString const& other) const;
    ArrayIndex index() const;
    char const* data() const;
    unsigned length() const;
    bool isStaticString() const;
  private:
    void swap(CZString& other);
    struct StringStorage {
      DuplicationPolicy policy_: 2;
      unsigned length_: 30; // 1GB max
    };
    char const* cstr_;  // actually, a prefixed string, unless policy is noDup
    union {
      ArrayIndex index_;
      StringStorage storage_;
    };
  };
public:
#ifndef JSON_USE_CPPTL_SMALLMAP
  typedef std::map<CZString, Value> ObjectValues;
#else
  typedef CppTL::SmallMap<CZString, Value> ObjectValues;
#endif // ifndef JSON_USE_CPPTL_SMALLMAP
#endif // ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION
public:
  Value(ValueType type = nullValue);
  Value(Int value);
  Value(UInt value);
#if defined(JSON_HAS_INT64)
  Value(Int64 value);
  Value(UInt64 value);
#endif // if defined(JSON_HAS_INT64)
  Value(double value);
  Value(const char* value); ///< Copy til first 0. (NULL causes to seg-fault.)
  Value(const char* beginValue, const char* endValue); ///< Copy all, incl zeroes.
  Value(const StaticString& value);
  Value(const std::string& value); ///< Copy data() til size(). Embedded zeroes too.
#ifdef JSON_USE_CPPTL
  Value(const CppTL::ConstString& value);
#endif
  Value(bool value);
  Value(const Value& other);
  ~Value();
  Value& operator=(Value other);
  void swap(Value& other);
  void swapPayload(Value& other);
  ValueType type() const;
  bool operator<(const Value& other) const;
  bool operator<=(const Value& other) const;
  bool operator>=(const Value& other) const;
  bool operator>(const Value& other) const;
  bool operator==(const Value& other) const;
  bool operator!=(const Value& other) const;
  int compare(const Value& other) const;
  const char* asCString() const; ///< Embedded zeroes could cause you trouble!
  std::string asString() const; ///< Embedded zeroes are possible.
  bool getString(
      char const** str, char const** end) const;
#ifdef JSON_USE_CPPTL
  CppTL::ConstString asConstString() const;
#endif
  Int asInt() const;
  UInt asUInt() const;
#if defined(JSON_HAS_INT64)
  Int64 asInt64() const;
  UInt64 asUInt64() const;
#endif // if defined(JSON_HAS_INT64)
  LargestInt asLargestInt() const;
  LargestUInt asLargestUInt() const;
  float asFloat() const;
  double asDouble() const;
  bool asBool() const;
  bool isNull() const;
  bool isBool() const;
  bool isInt() const;
  bool isInt64() const;
  bool isUInt() const;
  bool isUInt64() const;
  bool isIntegral() const;
  bool isDouble() const;
  bool isNumeric() const;
  bool isString() const;
  bool isArray() const;
  bool isObject() const;
  bool isConvertibleTo(ValueType other) const;
  ArrayIndex size() const;
  bool empty() const;
  bool operator!() const;
  void clear();
  void resize(ArrayIndex size);
  Value& operator[](ArrayIndex index);
  Value& operator[](int index);
  const Value& operator[](ArrayIndex index) const;
  const Value& operator[](int index) const;
  Value get(ArrayIndex index, const Value& defaultValue) const;
  bool isValidIndex(ArrayIndex index) const;
  Value& append(const Value& value);
  Value& operator[](const char* key);
  const Value& operator[](const char* key) const;
  Value& operator[](const std::string& key);
  const Value& operator[](const std::string& key) const;
  Value& operator[](const StaticString& key);
#ifdef JSON_USE_CPPTL
  Value& operator[](const CppTL::ConstString& key);
  const Value& operator[](const CppTL::ConstString& key) const;
#endif
  Value get(const char* key, const Value& defaultValue) const;
  Value get(const char* key, const char* end, const Value& defaultValue) const;
  Value get(const std::string& key, const Value& defaultValue) const;
#ifdef JSON_USE_CPPTL
  Value get(const CppTL::ConstString& key, const Value& defaultValue) const;
#endif
  Value const* find(char const* key, char const* end) const;
  Value const* demand(char const* key, char const* end);
  Value removeMember(const char* key);
  Value removeMember(const std::string& key);
  bool removeMember(const char* key, Value* removed);
  bool removeMember(std::string const& key, Value* removed);
  bool removeMember(const char* key, const char* end, Value* removed);
  bool removeIndex(ArrayIndex i, Value* removed);
  bool isMember(const char* key) const;
  bool isMember(const std::string& key) const;
  bool isMember(const char* key, const char* end) const;
#ifdef JSON_USE_CPPTL
  bool isMember(const CppTL::ConstString& key) const;
#endif
  Members getMemberNames() const;
  void setComment(const char* comment, CommentPlacement placement);
  void setComment(const char* comment, size_t len, CommentPlacement placement);
  void setComment(const std::string& comment, CommentPlacement placement);
  bool hasComment(CommentPlacement placement) const;
  std::string getComment(CommentPlacement placement) const;
  std::string toStyledString() const;
  const_iterator begin() const;
  const_iterator end() const;
  iterator begin();
  iterator end();
  void setOffsetStart(size_t start);
  void setOffsetLimit(size_t limit);
  size_t getOffsetStart() const;
  size_t getOffsetLimit() const;
private:
  void initBasic(ValueType type, bool allocated = false);
  Value& resolveReference(const char* key);
  Value& resolveReference(const char* key, const char* end);
  struct CommentInfo {
    CommentInfo();
    ~CommentInfo();
    void setComment(const char* text, size_t len);
    char* comment_;
  };
  union ValueHolder {
    LargestInt int_;
    LargestUInt uint_;
    double real_;
    bool bool_;
    char* string_;  // actually ptr to unsigned, followed by str, unless !allocated_
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1; // Notes: if declared as bool, bitfield is useless.
  CommentInfo* comments_;
  size_t start_;
  size_t limit_;
};
class JSON_API PathArgument {
public:
  friend class Path;
  PathArgument();
  PathArgument(ArrayIndex index);
  PathArgument(const char* key);
  PathArgument(const std::string& key);
private:
  enum Kind {
    kindNone = 0,
    kindIndex,
    kindKey
  };
  std::string key_;
  ArrayIndex index_;
  Kind kind_;
};
class JSON_API Path {
public:
  Path(const std::string& path,
       const PathArgument& a1 = PathArgument(),
       const PathArgument& a2 = PathArgument(),
       const PathArgument& a3 = PathArgument(),
       const PathArgument& a4 = PathArgument(),
       const PathArgument& a5 = PathArgument());
  const Value& resolve(const Value& root) const;
  Value resolve(const Value& root, const Value& defaultValue) const;
  Value& make(Value& root) const;
private:
  typedef std::vector<const PathArgument*> InArgs;
  typedef std::vector<PathArgument> Args;
  void makePath(const std::string& path, const InArgs& in);
  void addPathInArg(const std::string& path,
                    const InArgs& in,
                    InArgs::const_iterator& itInArg,
                    PathArgument::Kind kind);
  void invalidPath(const std::string& path, int location);
  Args args_;
};
class JSON_API ValueIteratorBase {
public:
  typedef std::bidirectional_iterator_tag iterator_category;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef ValueIteratorBase SelfType;
  ValueIteratorBase();
  explicit ValueIteratorBase(const Value::ObjectValues::iterator& current);
  bool operator==(const SelfType& other) const { return isEqual(other); }
  bool operator!=(const SelfType& other) const { return !isEqual(other); }
  difference_type operator-(const SelfType& other) const {
    return other.computeDistance(*this);
  }
  Value key() const;
  UInt index() const;
  std::string name() const;
  JSONCPP_DEPRECATED("Use `key = name();` instead.")
  char const* memberName() const;
  char const* memberName(char const** end) const;
protected:
  Value& deref() const;
  void increment();
  void decrement();
  difference_type computeDistance(const SelfType& other) const;
  bool isEqual(const SelfType& other) const;
  void copy(const SelfType& other);
private:
  Value::ObjectValues::iterator current_;
  bool isNull_;
};
class JSON_API ValueConstIterator : public ValueIteratorBase {
  friend class Value;
public:
  typedef const Value value_type;
  typedef const Value& reference;
  typedef const Value* pointer;
  typedef ValueConstIterator SelfType;
  ValueConstIterator();
private:
  explicit ValueConstIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const ValueIteratorBase& other);
  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }
  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }
  SelfType& operator--() {
    decrement();
    return *this;
  }
  SelfType& operator++() {
    increment();
    return *this;
  }
  reference operator*() const { return deref(); }
  pointer operator->() const { return &deref(); }
};
class JSON_API ValueIterator : public ValueIteratorBase {
  friend class Value;
public:
  typedef Value value_type;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef Value& reference;
  typedef Value* pointer;
  typedef ValueIterator SelfType;
  ValueIterator();
  ValueIterator(const ValueConstIterator& other);
  ValueIterator(const ValueIterator& other);
private:
  explicit ValueIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const SelfType& other);
  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }
  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }
  SelfType& operator--() {
    decrement();
    return *this;
  }
  SelfType& operator++() {
    increment();
    return *this;
  }
  reference operator*() const { return deref(); }
  pointer operator->() const { return &deref(); }
};
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // CPPTL_JSON_H_INCLUDED
#ifndef CPPTL_JSON_READER_H_INCLUDED
#define CPPTL_JSON_READER_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#ifndef CPPTL_JSON_FEATURES_H_INCLUDED
#define CPPTL_JSON_FEATURES_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
namespace Json {
class JSON_API Features {
public:
  static Features all();
  static Features strictMode();
  Features();
  bool allowComments_;
  bool strictRoot_;
  bool allowDroppedNullPlaceholders_;
  bool allowNumericKeys_;
};
} // namespace Json
#endif // CPPTL_JSON_FEATURES_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class JSON_API Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  struct StructuredError {
    size_t offset_start;
    size_t offset_limit;
    std::string message;
  };
  Reader();
  Reader(const Features& features);
  bool
  parse(const std::string& document, Value& root, bool collectComments = true);
  bool parse(const char* beginDoc,
             const char* endDoc,
             Value& root,
             bool collectComments = true);
  bool parse(std::istream& is, Value& root, bool collectComments = true);
  JSONCPP_DEPRECATED("Use getFormattedErrorMessages() instead.")
  std::string getFormatedErrorMessages() const;
  std::string getFormattedErrorMessages() const;
  std::vector<StructuredError> getStructuredErrors() const;
  bool pushError(const Value& value, const std::string& message);
  bool pushError(const Value& value, const std::string& message, const Value& extra);
  bool good() const;
private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
  typedef std::deque<ErrorInfo> Errors;
  bool readToken(Token& token);
  void skipSpaces();
  bool match(Location pattern, int patternLength);
  bool readComment();
  bool readCStyleComment();
  bool readCppStyleComment();
  bool readString();
  void readNumber();
  bool readValue();
  bool readObject(Token& token);
  bool readArray(Token& token);
  bool decodeNumber(Token& token);
  bool decodeNumber(Token& token, Value& decoded);
  bool decodeString(Token& token);
  bool decodeString(Token& token, std::string& decoded);
  bool decodeDouble(Token& token);
  bool decodeDouble(Token& token, Value& decoded);
  bool decodeUnicodeCodePoint(Token& token,
                              Location& current,
                              Location end,
                              unsigned int& unicode);
  bool decodeUnicodeEscapeSequence(Token& token,
                                   Location& current,
                                   Location end,
                                   unsigned int& unicode);
  bool addError(const std::string& message, Token& token, Location extra = 0);
  bool recoverFromError(TokenType skipUntilToken);
  bool addErrorAndRecover(const std::string& message,
                          Token& token,
                          TokenType skipUntilToken);
  void skipUntilSpace();
  Value& currentValue();
  Char getNextChar();
  void
  getLocationLineAndColumn(Location location, int& line, int& column) const;
  std::string getLocationLineAndColumn(Location location) const;
  void addComment(Location begin, Location end, CommentPlacement placement);
  void skipCommentTokens(Token& token);
  typedef std::stack<Value*> Nodes;
  Nodes nodes_;
  Errors errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  Features features_;
  bool collectComments_;
};  // Reader
class JSON_API CharReader {
public:
  virtual ~CharReader() {}
  virtual bool parse(
      char const* beginDoc, char const* endDoc,
      Value* root, std::string* errs) = 0;
  class Factory {
  public:
    virtual ~Factory() {}
    virtual CharReader* newCharReader() const = 0;
  };  // Factory
};  // CharReader
class JSON_API CharReaderBuilder : public CharReader::Factory {
public:
  Json::Value settings_;
  CharReaderBuilder();
  virtual ~CharReaderBuilder();
  virtual CharReader* newCharReader() const;
  bool validate(Json::Value* invalid) const;
  Value& operator[](std::string key);
  static void setDefaults(Json::Value* settings);
  static void strictMode(Json::Value* settings);
};
bool JSON_API parseFromStream(
    CharReader::Factory const&,
    std::istream&,
    Value* root, std::string* errs);
JSON_API std::istream& operator>>(std::istream&, Value&);
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // CPPTL_JSON_READER_H_INCLUDED
#ifndef JSON_WRITER_H_INCLUDED
#define JSON_WRITER_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
namespace Json {
class Value;
class JSON_API StreamWriter {
protected:
  std::ostream* sout_;  // not owned; will not delete
public:
  StreamWriter();
  virtual ~StreamWriter();
  virtual int write(Value const& root, std::ostream* sout) = 0;
  class JSON_API Factory {
  public:
    virtual ~Factory();
    virtual StreamWriter* newStreamWriter() const = 0;
  };  // Factory
};  // StreamWriter
std::string JSON_API writeString(StreamWriter::Factory const& factory, Value const& root);
class JSON_API StreamWriterBuilder : public StreamWriter::Factory {
public:
  Json::Value settings_;
  StreamWriterBuilder();
  virtual ~StreamWriterBuilder();
  virtual StreamWriter* newStreamWriter() const;
  bool validate(Json::Value* invalid) const;
  Value& operator[](std::string key);
  static void setDefaults(Json::Value* settings);
};
class JSON_API Writer {
public:
  virtual ~Writer();
  virtual std::string write(const Value& root) = 0;
};
class JSON_API FastWriter : public Writer {
public:
  FastWriter();
  virtual ~FastWriter() {}
  void enableYAMLCompatibility();
  void dropNullPlaceholders();
  void omitEndingLineFeed();
public: // overridden from Writer
  virtual std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  std::string document_;
  bool yamlCompatiblityEnabled_;
  bool dropNullPlaceholders_;
  bool omitEndingLineFeed_;
};
class JSON_API StyledWriter : public Writer {
public:
  StyledWriter();
  virtual ~StyledWriter() {}
public: // overridden from Writer
  virtual std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};
class JSON_API StyledStreamWriter {
public:
  StyledStreamWriter(std::string indentation = "\t");
  ~StyledStreamWriter() {}
public:
  void write(std::ostream& out, const Value& root);
private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};
#if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(Int value);
std::string JSON_API valueToString(UInt value);
#endif // if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(LargestInt value);
std::string JSON_API valueToString(LargestUInt value);
std::string JSON_API valueToString(double value);
std::string JSON_API valueToString(bool value);
std::string JSON_API valueToQuotedString(const char* value);
JSON_API std::ostream& operator<<(std::ostream&, const Value& root);
} // namespace Json
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#endif // JSON_WRITER_H_INCLUDED
#endif // JSON_JSON_H_INCLUDED
#ifndef CPPTL_JSON_ASSERTIONS_H_INCLUDED
#define CPPTL_JSON_ASSERTIONS_H_INCLUDED
#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)
#if JSON_USE_EXCEPTION
# define JSON_ASSERT(condition)                                                 {if (!(condition)) {Json::throwLogicError( "assert json failed" );}}
# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     Json::throwLogicError(oss.str());                                           abort();                                                                    }
#else // JSON_USE_EXCEPTION
# define JSON_ASSERT(condition) assert(condition)
# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     assert(false && oss.str().c_str());                                         abort();                                                                    }
#endif
#define JSON_ASSERT_MESSAGE(condition, message)                                 if (!(condition)) {                                                           JSON_FAIL_MESSAGE(message);                                                 }
#endif // CPPTL_JSON_ASSERTIONS_H_INCLUDED
namespace Json {
struct CommentStyle {
  enum Enum {
    None,  ///< Drop all comments.
    Most,  ///< Recover odd behavior of previous versions (not implemented yet).
    All  ///< Keep all comments.
  };
};
struct BuiltStyledStreamWriter : public StreamWriter
{
  BuiltStyledStreamWriter(
      std::string const& indentation,
      CommentStyle::Enum cs,
      std::string const& colonSymbol,
      std::string const& nullSymbol,
      std::string const& endingLineFeedSymbol);
  virtual int write(Value const& root, std::ostream* sout);
private:
  void writeValue(Value const& value);
  void writeArrayValue(Value const& value);
  bool isMultineArray(Value const& value);
  void pushValue(std::string const& value);
  void writeIndent();
  void writeWithIndent(std::string const& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(Value const& root);
  void writeCommentAfterValueOnSameLine(Value const& root);
  static bool hasCommentForValue(const Value& value);
  typedef std::vector<std::string> ChildValues;
  ChildValues childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  CommentStyle::Enum cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};
} // namespace Json
namespace Json {
inline StreamWriter::StreamWriter()
    : sout_(NULL)
{
}
// src: PC_PDB_2019 0x141488820
BuiltStyledStreamWriter::BuiltStyledStreamWriter(
      std::string const& indentation,
      CommentStyle::Enum cs,
      std::string const& colonSymbol,
      std::string const& nullSymbol,
      std::string const& endingLineFeedSymbol)
  : rightMargin_(74)
  , indentation_(indentation)
  , cs_(cs)
  , colonSymbol_(colonSymbol)
  , nullSymbol_(nullSymbol)
  , endingLineFeedSymbol_(endingLineFeedSymbol)
  , addChildValues_(false)
  , indented_(false)
{
}
} // namespace Json
}   // namespace ns_Json_BuiltStyledStreamWriter_ctor
#pragma pop_macro("CPPTL_AUTOLINK_DLL")
#pragma pop_macro("CPPTL_AUTOLINK_NAME")
#pragma pop_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma pop_macro("JSONCPP_DEPRECATED")
#pragma pop_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma pop_macro("JSON_API")
#pragma pop_macro("JSON_ASSERT")
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma pop_macro("JSON_CONFIG_H_INCLUDED")
#pragma pop_macro("JSON_FAIL_MESSAGE")
#pragma pop_macro("JSON_FORWARDS_H_INCLUDED")
#pragma pop_macro("JSON_HAS_INT64")
#pragma pop_macro("JSON_JSON_H_INCLUDED")
#pragma pop_macro("JSON_USE_CPPTL")
#pragma pop_macro("JSON_USE_EXCEPTION")
#pragma pop_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma pop_macro("JSON_WRITER_H_INCLUDED")

// @f4 0x141488940  jsoncpp/src/lib_json/jsoncpp.cpp:2635
namespace ns_Json_Value_CZString_ctor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Json
{
class Value
{
public:
    class CZString
    {
    public:
        CZString* Json_Value_CZString_ctor(const CZString& other);

    private:
        const char* cstring;
        int policy : 2;
        unsigned int index : 30;
    };
};
}

const char* Json_duplicateStringValue(const char* source, uint64_t index);

Json::Value::CZString* Json::Value::CZString::Json_Value_CZString_ctor(const Json::Value::CZString& other)
{
    cstring = (other.policy != NVAPI_COOLER_POLICY_NONE && other.cstring != NULL)
        ? ns_Json_Value_CZString_ctor::Json_duplicateStringValue(other.cstring, other.index)
        : other.cstring;
    policy = other.cstring != NULL ? (other.policy != NVAPI_COOLER_POLICY_NONE) : other.policy;
    index = other.index;
    return this;
}
}   // namespace ns_Json_Value_CZString_ctor

// @f4 0x141488a50  jsoncpp/src/lib_json/jsoncpp.cpp:2590
// Same code as 0x14007f520 (matched). Original name unknown.

void* Json_Value_CommentInfo_ctor(void** self) { *self = NULL; return self; }

// @f4 0x141488a60
namespace ns_Json_OurReader_ErrorInfo_ctor {
// src: PC_PDB_2019 0x141488a60
// src: jsoncpp 1.6.2 include/json/reader.h (OurReader::ErrorInfo, implicit copy constructor)

namespace Json {
class OurReader {
public:
  enum TokenType { tokenEndOfStream = 0, tokenError = 13 };
  class Token {
  public:
    TokenType type_;
    const char* start_;
    const char* end_;
  };
  class ErrorInfo {
  public:
    ErrorInfo(const ErrorInfo& other);
    Token token_;
    std::string message_;
    const char* extra_;
  };
};

OurReader::ErrorInfo::ErrorInfo(const ErrorInfo& other) : token_(other.token_), message_(other.message_), extra_(other.extra_) {}
}
}   // namespace ns_Json_OurReader_ErrorInfo_ctor

// @f4 0x141488af0
namespace ns_Json_Reader_ErrorInfo_ctor {
struct SmallString;
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(SmallString* target, const SmallString& source, size_t position, size_t count);

// A short-buffer string (16 inline bytes).
struct SmallString {
    void CopyConstruct(const SmallString& other) {
        capacity = 15;
        size = 0;
        buffer[0] = 0;
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(this, other, 0, static_cast<size_t>(-1));
    }

    char buffer[16];
    size_t size;
    size_t capacity;
};

struct ErrorInfo {
    ErrorInfo* Json_Reader_ErrorInfo_ctor(const ErrorInfo& other);

    uint64_t key0;
    uint64_t key1;
    uint64_t key2;
    SmallString name;
    uint64_t value;
};

// Copy-constructs the record in place.
ErrorInfo* ErrorInfo::Json_Reader_ErrorInfo_ctor(const ErrorInfo& other) {
    key0 = other.key0;
    key1 = other.key1;
    key2 = other.key2;
    name.CopyConstruct(other.name);
    value = other.value;
    return this;
}
}   // namespace ns_Json_Reader_ErrorInfo_ctor

// @f4 0x141488c10  jsoncpp/src/lib_json/jsoncpp.cpp:4232
namespace ns_Json_FastWriter_ctor {
namespace Json {
// src: RTTI (jsoncpp)
class Writer { public: virtual ~Writer(); };
// src: RTTI (jsoncpp)
class FastWriter : public Writer {
public:
    FastWriter();
    virtual ~FastWriter();
private:
    std::string document_;
    bool yamlCompatiblityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};
// src: RTTI (jsoncpp)
FastWriter::FastWriter() : yamlCompatiblityEnabled_(false), dropNullPlaceholders_(false), omitEndingLineFeed_(false) {}
}
}   // namespace ns_Json_FastWriter_ctor

// @f4 0x141488c40  jsoncpp/src/lib_json/jsoncpp.cpp:233
namespace ns_Json_Features_ctor {
struct Features
{
    Features* Json_Features_ctor();

    uint32_t value; // 0x00
};

// Constructor: sets the field at 0x0 to 1.
Features* Features::Json_Features_ctor()
{
    value = 1;
    return this;
}
}   // namespace ns_Json_Features_ctor

// @f4 0x141488e30  jsoncpp/src/lib_json/jsoncpp.cpp:3811
namespace ns_Json_Path_ctor {
void FreeDefaultAlignedAllocation(void* memory);
void* AllocateDefaultAlignedBytes(size_t size);

// The engine routes the global new and delete through its own heap.
inline void* __cdecl operator new(size_t size)
{
    return AllocateDefaultAlignedBytes(size);
}

inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the parts this constructor uses.
namespace Json
{
    typedef unsigned int ArrayIndex;

    /** \brief Experimental and untested: represents an element of the "path" to
     * access a node.
     */
    class PathArgument
    {
    public:
        friend class Path;

        PathArgument();
        PathArgument(ArrayIndex index);
        PathArgument(const char* key);
        PathArgument(const std::string& key);

    private:
        enum Kind
        {
            kindNone = 0,
            kindIndex,
            kindKey
        };
        std::string key_;
        ArrayIndex index_;
        Kind kind_;
    };

    /** \brief Experimental and untested: represents a "path" to access a node.
     */
    class Path
    {
    public:
        Path(const std::string& path,
             const PathArgument& a1 = PathArgument(),
             const PathArgument& a2 = PathArgument(),
             const PathArgument& a3 = PathArgument(),
             const PathArgument& a4 = PathArgument(),
             const PathArgument& a5 = PathArgument());

    private:
        typedef std::vector<const PathArgument*> InArgs;
        typedef std::vector<PathArgument> Args;

        void makePath(const std::string& path, const InArgs& in)
        {
            const char* current = path.c_str();
            const char* end = current + path.length();
            InArgs::const_iterator itInArg = in.begin();
            while (current != end)
            {
                if (*current == '[')
                {
                    ++current;
                    if (*current == '%')
                        addPathInArg(path, in, itInArg, PathArgument::kindIndex);
                    else
                    {
                        ArrayIndex index = 0;
                        for (; current != end && *current >= '0' && *current <= '9'; ++current)
                            index = index * 10 + ArrayIndex(*current - '0');
                        args_.push_back(index);
                    }
                    if (current == end || *current++ != ']')
                        invalidPath(path, int(current - path.c_str()));
                }
                else if (*current == '%')
                {
                    addPathInArg(path, in, itInArg, PathArgument::kindKey);
                    ++current;
                }
                else if (*current == '.')
                {
                    ++current;
                }
                else
                {
                    const char* beginName = current;
                    while (current != end && !strchr("[.", *current))
                        ++current;
                    args_.push_back(std::string(beginName, current));
                }
            }
        }

        void addPathInArg(const std::string& /*path*/, const InArgs& in, InArgs::const_iterator& itInArg,
                          PathArgument::Kind kind)
        {
            if (itInArg == in.end())
            {
                // Error: missing argument %d
            }
            else if ((*itInArg)->kind_ != kind)
            {
                // Error: bad argument type
            }
            else
            {
                args_.push_back(**itInArg);
            }
        }

        void invalidPath(const std::string& /*path*/, int /*location*/)
        {
            // Error: invalid path.
        }

        Args args_;
    };

    // src: PC_PDB_2019 0x141488e30
    Path::Path(const std::string& path,
               const PathArgument& a1,
               const PathArgument& a2,
               const PathArgument& a3,
               const PathArgument& a4,
               const PathArgument& a5)
    {
        InArgs in;
        in.push_back(&a1);
        in.push_back(&a2);
        in.push_back(&a3);
        in.push_back(&a4);
        in.push_back(&a5);
        makePath(path, in);
    }
}
}   // namespace ns_Json_Path_ctor

// @f4 0x1414893c0
namespace ns_Json_PathArgument_ctor_jsoncpp {
// src: PC_PDB_2019 0x1414893c0
// src: jsoncpp 1.6.2 include/json/path.h (Json::PathArgument, implicit copy constructor)

namespace Json {
class PathArgument {
public:
  enum Kind { kindNone = 0, kindIndex, kindKey };
  PathArgument(const PathArgument& other);
private:
  std::string key_;
  unsigned int index_;
  Kind kind_;
};

PathArgument::PathArgument(const PathArgument& other) : key_(other.key_), index_(other.index_), kind_(other.kind_) {}
}
}   // namespace ns_Json_PathArgument_ctor_jsoncpp

// @f4 0x141489410  jsoncpp/src/lib_json/jsoncpp.cpp:3801
namespace ns_Json_PathArgument_ctor_basic_string {
struct StrRep {
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
    const char* c_str() const { return cap < 16 ? buf : ptr; }
};

struct PathArgument : StrRep {
    uint32_t a;
    uint32_t b;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void* self, const char* s, uint64_t n);

PathArgument* Json_PathArgument_ctor(PathArgument* self, const StrRep* key)
{
    const char* s = key->c_str();
    self->cap = 15;
    self->size = 0;
    self->buf[0] = 0;
    uint64_t n;
    if (!*s) n = 0; else n = strlen(s);
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(self, s, n);
    self->a = 0;
    self->b = 2;
    return self;
}
}   // namespace ns_Json_PathArgument_ctor_basic_string

// @f4 0x1414894a0  jsoncpp/src/lib_json/jsoncpp.cpp:3798
namespace ns_Json_PathArgument_ctor_char {
// src: PC_PDB_2019 0x1414894a0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (PathArgument::PathArgument(const char*))

namespace Json {
class PathArgument {
public:
  PathArgument(const char* key);
private:
  enum Kind { kindNone = 0, kindIndex, kindKey };
  std::string key_;
  unsigned int index_;
  Kind kind_;
};

PathArgument::PathArgument(const char* key) : key_(key), index_(), kind_(kindKey) {}
}
}   // namespace ns_Json_PathArgument_ctor_char

// @f4 0x141489630  jsoncpp/src/lib_json/jsoncpp.cpp:262
namespace ns_Json_Reader_ctor_jsoncpp {
namespace Json {

class Value;

struct ErrorInfo {
    int code;
    size_t line;
};

struct Features {
    bool strictMode_;
    bool allowComments_;
    bool allowTrailingCommas_;
    bool allowSingleQuotes_;

    Features()
        : strictMode_(true),
          allowComments_(false),
          allowTrailingCommas_(false),
          allowSingleQuotes_(false) {}
};

struct Deque {
    void* m0;
    size_t m1;
    size_t m2;
    size_t m3;
    void* m4;

    Deque() {
        m0 = 0;
        m1 = 0;
        m2 = 0;
        m3 = 0;
        m4 = 0;
        std::allocator<void*> alloc;
        void** p = alloc.allocate(2);
        m0 = p;
        p[0] = 0;
        p[1] = 0;
        ((void**)m0)[0] = this;
    }

    ~Deque() {
        m0 = 0;
    }
};

class Reader {
    Deque nodes_;
    Deque errors_;
    std::string document_;
    const char* begin_;
    const char* end_;
    const char* current_;
    const char* lastValueEnd_;
    Value* lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

public:
    // src: PC_PDB_2019 0x141489630
    Reader();
};

// src: PC_PDB_2019 0x141489630
Reader::Reader()
    : begin_(0),
      end_(0),
      current_(0),
      lastValueEnd_(0),
      lastValue_(0),
      collectComments_(false) {}

} // namespace Json
}   // namespace ns_Json_Reader_ctor_jsoncpp

// @f4 0x141489730  jsoncpp/src/lib_json/jsoncpp.cpp:2561
namespace ns_Json_RuntimeError_ctor {
namespace Json
{
	class Exception : public std::exception
	{
	public:
		Exception(std::string const& msg) : msg_(msg) {}
		virtual ~Exception() throw();
		virtual char const* what() const throw();

	protected:
		std::string msg_;
	};

	class RuntimeError : public Exception
	{
	public:
		RuntimeError(std::string const& msg);
	};

	// src: PC_PDB_2019 0x141489730
	RuntimeError::RuntimeError(std::string const& msg) : Exception(msg)
	{
	}
}
}   // namespace ns_Json_RuntimeError_ctor

// @f4 0x141489810
namespace ns_Json_OurReader_StructuredError_ctor {
struct TextString;
// Replaces the text with count characters of another string starting at offset.
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(TextString* string, const TextString* source, size_t offset, size_t count);

// A string laid out like the standard library's: a 16-byte buffer that holds short text in place, the length
// and the capacity.
struct TextString {
    TextString(const TextString& other)
    {
        capacity = 15;
        size = 0;
        buffer[0] = 0;
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(this, &other, 0, static_cast<size_t>(-1));
    }

    char buffer[16];
    size_t size;
    size_t capacity;
};

// Two values with a name.
struct NamedPair {
    NamedPair(const NamedPair& other);

    uint64_t first;
    uint64_t second;
    TextString name;
};

NamedPair::NamedPair(const NamedPair& other) : first(other.first), second(other.second), name(other.name)
{
}
}   // namespace ns_Json_OurReader_StructuredError_ctor

// @f4 0x141489880
namespace ns_Json_Reader_StructuredError_ctor {
struct StandInString {
    unsigned char data[16];
    size_t length;
    size_t capacity;

    StandInString(const StandInString& from);
};

extern "C" void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(StandInString* self, const StandInString* from, size_t pos, size_t count);

StandInString::StandInString(const StandInString& from)
{
    capacity = 15;
    length = 0;
    data[0] = 0;
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(this, &from, 0, (size_t)-1);
}

namespace Json {
namespace Reader {

struct StructuredError {
    unsigned __int64 offset_start;
    unsigned __int64 offset_limit;
    StandInString message;

    StructuredError(const StructuredError& from);
};

// src: PC_PDB_2019 0x141489880
StructuredError::StructuredError(const StructuredError& from)
    : offset_start(from.offset_start), offset_limit(from.offset_limit), message(from.message)
{
}

} // namespace Reader
} // namespace Json
}   // namespace ns_Json_Reader_StructuredError_ctor

// @f4 0x1414899c0  jsoncpp/src/lib_json/jsoncpp.cpp:4300
namespace ns_Json_StyledWriter_ctor {
struct StyledWriter
{
	void** pVtable;
	volatile unsigned __int64 u8;
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned char u20;
	char pad21[0xf];
	volatile unsigned __int64 u30;
	volatile unsigned __int64 u38;
	volatile unsigned char u40;
	char pad41[0xf];
	volatile unsigned __int64 u50;
	volatile unsigned __int64 u58;
	volatile unsigned int u60;
	volatile unsigned int u64;
	volatile unsigned char u68;
};
extern void* Json_StyledWriter_vftable[];

StyledWriter* Json_StyledWriter_ctor(StyledWriter* apThis)
{
	apThis->pVtable = Json_StyledWriter_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0xf;
	apThis->u20 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0xf;
	apThis->u40 = 0;
	apThis->u68 = 0;
	apThis->u60 = 0x4a;
	apThis->u64 = 3;
	return apThis;
}
}   // namespace ns_Json_StyledWriter_ctor

// @f4 0x141489a10  jsoncpp/src/lib_json/jsoncpp.cpp:2791
namespace ns_Json_Value_ctor_jsoncpp {
extern const wchar_t str_src_lib_json_jsoncpp_cpp[], str_false_2[];
namespace Json {
enum ValueType {nullValue, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue};
class Value {
    class CZString {
        const char* cstr_; unsigned index_;
    public:
        CZString(const CZString&); ~CZString(); bool operator<(const CZString&) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        CommentInfo(); ~CommentInfo(); void setComment(const char*, size_t);
        char* comment_;
    };
    union ValueHolder { int64_t int_; uint64_t uint_; double real_; bool bool_; char* string_; ObjectValues* map_; } value_;
    ValueType type_ : 8;
    unsigned allocated_ : 1;
    CommentInfo* comments_;
    size_t start_, limit_;
public:
    Value(const Value&);
    ~Value();
};
char* Json_duplicateAndPrefixStringValue(const char*, unsigned);
static inline void decodePrefixedString(bool prefixed, const char* input, unsigned& length, const char*& text) {
    if (!prefixed) { length = static_cast<unsigned>(strlen(input)); text = input; }
    else { length = *reinterpret_cast<const unsigned*>(input); text = input + sizeof(unsigned); }
}
// src: PC_PDB_2019 0x141489a10
Value::Value(const Value& other) : type_(other.type_), allocated_(false), comments_(0), start_(other.start_), limit_(other.limit_) {
    switch (type_) {
    case nullValue: case intValue: case uintValue: case realValue: case booleanValue:
        value_ = other.value_; break;
    case stringValue:
        if (other.value_.string_ && other.allocated_) {
            unsigned length; const char* text;
            decodePrefixedString(other.allocated_, other.value_.string_, length, text);
            value_.string_ = Json_duplicateAndPrefixStringValue(text, length); allocated_ = true;
        } else { value_.string_ = other.value_.string_; allocated_ = false; }
        break;
    case arrayValue: case objectValue:
        value_.map_ = new ObjectValues(*other.value_.map_); break;
    default: _wassert(str_false_2, str_src_lib_json_jsoncpp_cpp, 2818);
    }
    if (other.comments_) {
        comments_ = new CommentInfo[3];
        for (int i = 0; i < 3; ++i) {
            const CommentInfo& comment = other.comments_[i];
            if (comment.comment_) comments_[i].setComment(comment.comment_, strlen(comment.comment_));
        }
    }
}
}
}   // namespace ns_Json_Value_ctor_jsoncpp

// @f4 0x141489be0  jsoncpp/src/lib_json/jsoncpp.cpp:2764
namespace ns_Json_Value_ctor_basic_string {
// A small string with an inline buffer.  src: reasoned name
struct Str
{
    union
    {
        char* m_pData;    // 0x00
        char m_buf[0x10]; // 0x00
    };
    unsigned long long m_size;   // 0x10
    unsigned long long m_cap;    // 0x18
};

// The object.  src: reasoned name
struct Value
{
    void* m_p0;          // 0x00
    unsigned int m_kind : 8;   // 0x08
    unsigned int m_flag : 1;   // bit 8
    unsigned int m_pad : 23;
    char pad00c[4];
    void* m_q10;         // 0x10
    void* m_q18;         // 0x18
    void* m_q20;         // 0x20
};

// Builds the value from the string.  src: reasoned name
extern "C" void* Json_duplicateAndPrefixStringValue(const char* a1, int a2);

// Initializes the object from the string.
// src: reasoned name
Value* Json_Value_ctor_basic_string(Value* self, Str* value)
{
    self->m_kind = 4;
    self->m_flag = 1;
    self->m_q10 = NULL;
    self->m_q18 = NULL;
    self->m_q20 = NULL;

    unsigned long long n = value->m_size;
    const char* data = (value->m_cap < 0x10) ? (const char*)value : value->m_pData;
    self->m_p0 = Json_duplicateAndPrefixStringValue(data, (int)n);
    return self;
}
}   // namespace ns_Json_Value_ctor_basic_string

// @f4 0x141489c30  jsoncpp/src/lib_json/jsoncpp.cpp:2770
namespace ns_Json_Value_ctor_StaticString {
// src: modding community (jsoncpp Json::Value: value union, type byte, allocated bit, comments, start, limit)
struct Value {
    void* value;             // 00
    unsigned int type : 8;   // 08
    unsigned int allocated : 1;
    void* comments;          // 10
    void* start;             // 18
    void* limit;             // 20
};

// src: modding community (Json::Value constructor taking a const char* string; type 4); returns the value. Name unknown.
Value* Json_Value_ctor_StaticString(Value* json, void* const* source)
{
    json->type = 4;
    json->allocated = 0;
    json->comments = 0;
    json->start = 0;
    json->limit = 0;
    json->value = *source;
    return json;
}
}   // namespace ns_Json_Value_ctor_StaticString

// @f4 0x141489c60  jsoncpp/src/lib_json/jsoncpp.cpp:2728
namespace ns_Json_Value_ctor_int {
// src: modding community (jsoncpp Json::Value layout)
struct Value {
    long long value;         // 00
    unsigned int type : 8;   // 08
    unsigned int allocated : 1;
    void* comments;          // 10
    void* start;             // 18
    void* limit;             // 20
};

// src: modding community (Json::Value constructor taking an int; type 1, intValue); returns the value. Name unknown.
Value* Json_Value_ctor_int(Value* json, int number)
{
    json->type = 1;
    json->allocated = 0;
    json->comments = 0;
    json->start = 0;
    json->limit = 0;
    json->value = number;
    return json;
}
}   // namespace ns_Json_Value_ctor_int

// @f4 0x141489c90  jsoncpp/src/lib_json/jsoncpp.cpp:2733
namespace ns_Json_Value_ctor_uint {
// src: modding community (jsoncpp Json::Value layout)
struct Value {
    unsigned long long value;  // 00
    unsigned int type : 8;     // 08
    unsigned int allocated : 1;
    void* comments;            // 10
    void* start;               // 18
    void* limit;               // 20
};

// src: modding community (Json::Value constructor taking an unsigned int; type 2, uintValue); returns the value. Name unknown.
Value* Json_Value_ctor_uint(Value* json, unsigned int number)
{
    json->type = 2;
    json->allocated = 0;
    json->comments = 0;
    json->start = 0;
    json->limit = 0;
    json->value = number;
    return json;
}
}   // namespace ns_Json_Value_ctor_uint

// @f4 0x141489cc0  jsoncpp/src/lib_json/jsoncpp.cpp:2748
namespace ns_Json_Value_ctor_double {
// src: modding community (jsoncpp Json::Value layout)
struct Value {
    double value;              // 00
    unsigned int type : 8;     // 08
    unsigned int allocated : 1;
    void* comments;            // 10
    void* start;               // 18
    void* limit;               // 20
};

// src: modding community (Json::Value constructor taking a double; type 3, realValue); returns the value. Name unknown.
Value* Json_Value_ctor_double(Value* json, double number)
{
    json->type = 3;
    json->allocated = 0;
    json->value = number;
    json->comments = 0;
    json->start = 0;
    json->limit = 0;
    return json;
}
}   // namespace ns_Json_Value_ctor_double

// @f4 0x141489cf0  jsoncpp/src/lib_json/jsoncpp.cpp:2758
namespace ns_Json_Value_ctor_char_jsoncpp {
void* Json_duplicateAndPrefixStringValue(const char* text, int length);

struct Value
{
    void* handle;           // 0x00
    union
    {
        uint8_t type;       // 0x08
        uint32_t flags;     // 0x08
    };
    char pad0c[4];
    uint64_t a;             // 0x10
    uint64_t b;             // 0x18
    uint64_t c;             // 0x20
};

Value* Json_Value_ctor_char_jsoncpp(Value* self, const char* beginValue, const char* endValue)
{
    self->type = 4;
    self->flags |= 0x100;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->handle = Json_duplicateAndPrefixStringValue(beginValue, (int)(endValue - beginValue));
    return self;
}
}   // namespace ns_Json_Value_ctor_char_jsoncpp

// @f4 0x141489d30  jsoncpp/src/lib_json/jsoncpp.cpp:2753
namespace ns_Json_Value_ctor_char_jsoncpp_2 {
extern void* Json_duplicateAndPrefixStringValue(const char* text, size_t length);

struct StringToken {
    void* text;
    union {
        unsigned char kind;
        unsigned int flags;
    };
    void* unk10;
    void* unk18;
    void* unk20;

    StringToken* InitFromString(const char* str);
};

// src: reasoned name
StringToken* StringToken::InitFromString(const char* value)
{
    kind = 4;
    flags |= 0x100;
    unk10 = 0;
    unk18 = 0;
    unk20 = 0;
    text = Json_duplicateAndPrefixStringValue(value, strlen(value));
    return this;
}
}   // namespace ns_Json_Value_ctor_char_jsoncpp_2

// @f4 0x141489ea0  jsoncpp/src/lib_json/jsoncpp.cpp:2782
namespace ns_Json_Value_ctor_bool {
// src: reasoned layout from this initializer
struct Value {
    char kind;               // 00
    char pad01[7];
    unsigned int type : 8;   // 08
    unsigned int flag : 1;
    void* unk10;             // 10
    void* unk18;             // 18
    void* unk20;             // 20
};

// src: reasoned; initializes the record (kind, type 5, flag clear, three null pointers) and returns it. Name unknown.
Value* Json_Value_ctor_bool(Value* record, bool value)
{
    record->type = 5;
    record->flag = 0;
    record->unk10 = 0;
    record->unk18 = 0;
    record->unk20 = 0;
    record->kind = value;
    return record;
}
}   // namespace ns_Json_Value_ctor_bool

// @f4 0x141489ec0  jsoncpp/src/lib_json/jsoncpp.cpp:2332
namespace ns_Json_ValueConstIterator_ctor_Tree_iterator {
// Json_ValueConstIterator_ctor_Tree_iterator: copies the eight-byte payload from the source and writes a
// null terminator just past it, returning the destination.  src: unknown (Q9)
struct InlineString {
    uint64_t value;    // 0x00
    char terminator;   // 0x08
};

InlineString* Json_ValueConstIterator_ctor_Tree_iterator(InlineString* dest, const InlineString* current) {
    dest->value = current->value;
    dest->terminator = 0;
    return dest;
}
}   // namespace ns_Json_ValueConstIterator_ctor_Tree_iterator

// @f4 0x141489ed0  jsoncpp/src/lib_json/jsoncpp.cpp:2328
namespace ns_Json_ValueConstIterator_ctor_jsoncpp {
struct ValueConstIterator
{
	volatile unsigned __int64 u0;
	volatile unsigned char u8;
};


ValueConstIterator* Json_ValueConstIterator_ctor_jsoncpp(ValueConstIterator* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace ns_Json_ValueConstIterator_ctor_jsoncpp

// @f4 0x141489ee0  jsoncpp/src/lib_json/jsoncpp.cpp:2351
namespace ns_Json_ValueIterator_ctor_Tree_iterator {
// src: reasoned layout: a pointer and an "empty" flag
struct Slot {
    void* value;  // 00
    bool empty;   // 08
};

// src: reasoned; returns a filled slot by value. Name unknown.
Slot Json_ValueIterator_ctor_Tree_iterator(void* const& current)
{
    Slot slot;
    slot.value = current;
    slot.empty = false;
    return slot;
}
}   // namespace ns_Json_ValueIterator_ctor_Tree_iterator

// @f4 0x141489ef0  jsoncpp/src/lib_json/jsoncpp.cpp:2357

extern "C" TargetStruct* Json_ValueIterator_ctor_jsoncpp(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}

// @f4 0x141489f10  jsoncpp/src/lib_json/jsoncpp.cpp:2354

extern "C" TargetStruct* Json_ValueIterator_ctor_ValueConstIterator(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}

// @f4 0x141489f30  jsoncpp/src/lib_json/jsoncpp.cpp:2348
namespace ns_Json_ValueIterator_ctor_jsoncpp_2 {
struct ValueIterator
{
	volatile unsigned __int64 u0;
	volatile unsigned char u8;
};


ValueIterator* Json_ValueIterator_ctor_jsoncpp_2(ValueIterator* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace ns_Json_ValueIterator_ctor_jsoncpp_2

// @f4 0x141489f40  jsoncpp/src/lib_json/jsoncpp.cpp:2226
namespace ns_Json_ValueIteratorBase_ctor_Tree_iterator {
// src: reasoned layout: a pointer and an "empty" flag
struct Slot {
    void* value;  // 00
    bool empty;   // 08
};

// src: reasoned; returns a filled slot by value (a second instantiation). Name unknown.
Slot Json_ValueIteratorBase_ctor_Tree_iterator(void* const& current)
{
    Slot slot;
    slot.value = current;
    slot.empty = false;
    return slot;
}
}   // namespace ns_Json_ValueIteratorBase_ctor_Tree_iterator

// @f4 0x141489f50  jsoncpp/src/lib_json/jsoncpp.cpp:2221
namespace ns_Json_ValueIteratorBase_ctor_jsoncpp {
struct ValueIteratorBase
{
	volatile unsigned __int64 u0;
	volatile unsigned char u8;
};


ValueIteratorBase* Json_ValueIteratorBase_ctor_jsoncpp(ValueIteratorBase* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	return apThis;
}
}   // namespace ns_Json_ValueIteratorBase_ctor_jsoncpp

// @f4 0x141489f60
extern const char Json_Writer_vftable[];

DispatchObject* Json_Writer_ctor(DispatchObject* self)
{
    self->dispatch = Json_Writer_vftable;
    return self;
}

// @f4 0x141489f70  VC/xutility:67
TwoPointers* std_Container_proxy_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x141489f80  VC/xutility:118
namespace ns_std_Iterator_base12_ctor {
extern "C" void* imp_0_Lockit_std_QEAA_H_Z;
extern "C" void* imp_1_Lockit_std_QEAA_XZ;

struct _Iterator_base12 {
    void* first;
    void* second;
};

extern "C" _Iterator_base12* std_Iterator_base12_ctor(_Iterator_base12* self, void** _Right)
{
    self->first = nullptr;
    self->second = nullptr;
    void* p = *_Right;
    if (p != nullptr) {
        void* q = *static_cast<void**>(p);
        if (q == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(void*, int)>(imp_0_Lockit_std_QEAA_H_Z)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(void*)>(imp_1_Lockit_std_QEAA_XZ)(lockit);
            return self;
        }
        self->first = *static_cast<void**>(q);
    }
    return self;
}
}   // namespace ns_std_Iterator_base12_ctor

// @f4 0x141489ff0  VC/deque:883
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* param);
}

void std_Deque_alloc_dtor_OurReader(void** param) {
    void* ptr = param[0];
    operator_delete_BGSAIWorldLocation(ptr);
    param[0] = nullptr;
}

// @f4 0x14148a020
// Does nothing (an empty override or callback).
void std_Deque_const_iterator_dtor_OurReader()
{
}

// @f4 0x14148a030
// Does nothing (an empty override or callback).
void std_Deque_const_iterator_dtor_Reader()
{
}

// @f4 0x14148a040
// Does nothing (an empty override or callback).
void std_Deque_iterator_std_Deque_val_std_Deque_simple_types_Json_Value_dtor()
{
}

// @f4 0x14148a050
// Does nothing (an empty override or callback).
void std_Deque_iterator_dtor_OurReader()
{
}

// @f4 0x14148a060
// Does nothing (an empty override or callback).
void std_Deque_iterator_dtor_Reader()
{
}

// @f4 0x14148a070
// Does nothing (an empty override or callback).
void std_Deque_val_std_Deque_simple_types_Json_OurReader_ErrorInfo_dtor()
{
}

// @f4 0x14148a080  VC/xtree:1188
namespace ns_std_Tree_dtor_Json {
void FreeDefaultAlignedAllocation(void* block); // the engine's default free

// src: reasoned (a list node: next first)
struct Node
{
    Node* next;
};

// src: reasoned (a list iterator)
struct Iterator
{
    Iterator() {}
    Node* node;
};

// src: reasoned (VS2012 std::list layout on the engine allocator: the head node first)
struct List
{
    void               std_Tree_dtor_Json();
    Iterator std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(Node* first, Node* last); // erase

    Node* head; // 0x00
};

// Destructor: erases every node, then frees the head node.
void List::std_Tree_dtor_Json()
{
    std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(head->next, head);
    FreeDefaultAlignedAllocation(head);
}
}   // namespace ns_std_Tree_dtor_Json

// @f4 0x14148a0b0  VC/xtree:1188
namespace ns_std_Tree_dtor_Tset_traits_basic_string {
void operator_delete_BGSAIWorldLocation(void* memory);  // operator delete

// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node {
    Node* next;  // 00
};

struct List {
    Node* head;  // 00
};

void std_Tree_erase_Tset_traits_basic_string_char_jsoncpp(List* list, void** result, Node* first, Node* last);

// src: reasoned (std::list destructor): erases [head->next, head), then frees the head node. Name unknown.
void std_Tree_dtor_Tset_traits_basic_string(List* list)
{
    {
        void* result;
        std_Tree_erase_Tset_traits_basic_string_char_jsoncpp(list, &result, list->head->next, list->head);
    }
    operator_delete_BGSAIWorldLocation(list->head);
}
}   // namespace ns_std_Tree_dtor_Tset_traits_basic_string

// @f4 0x14148a120
namespace ns_std_Tree_comp_dtor_Json {
void operator_delete_BGSAIWorldLocation(void*);

void std_Tree_comp_dtor_Json(void* apArg1)
{
    operator_delete_BGSAIWorldLocation(*(void**)apArg1);
}
}   // namespace ns_std_Tree_comp_dtor_Json

// @f4 0x14148a130
void operator_delete_BGSAIWorldLocation(void*);

void std_Tree_comp_dtor_Tset_traits(void* apArg1)
{
    operator_delete_BGSAIWorldLocation(*(void**)apArg1);
}

// @f4 0x14148a140  VC/xmemory:928
struct std_auto_ptr_Json_CharReader_dtor_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};


extern "C" void std_auto_ptr_Json_CharReader_dtor(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        std_auto_ptr_Json_CharReader_dtor_VirtualTable* vtable = *(std_auto_ptr_Json_CharReader_dtor_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}

// @f4 0x14148a160  VC/xmemory:928
struct RefCounted {
  virtual ~RefCounted();
};

struct Holder {
  RefCounted *object;
};

void std_auto_ptr_Json_StreamWriter_dtor(Holder *holder) {
  RefCounted *object = holder->object;
  if (object) {
    delete object;
  }
}

// @f4 0x14148a180  VC/sstream:543
extern "C" void* std_basic_ostringstream_vftable;
extern "C" void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_dtor(void* self);
extern "C" void* imp_1_basic_ostream_DU_char_traits_D_std_std_UEAA_XZ;

extern "C" void std_basic_ostringstream_dtor(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    void* vtable = *reinterpret_cast<void**>(p - 0x88);
    int offset = *reinterpret_cast<int*>(static_cast<uint8_t*>(vtable) + 4);
    *reinterpret_cast<void**>(static_cast<uint8_t*>(self) - 0x80 + offset - 8) = &std_basic_ostringstream_vftable;
    void* vtable2 = *reinterpret_cast<void**>(p - 0x88);
    int offset2 = *reinterpret_cast<int*>(static_cast<uint8_t*>(vtable2) + 4);
    *reinterpret_cast<int*>(static_cast<uint8_t*>(self) - 0x80 + offset2 - 0xc) = offset2 - 0x88;
    std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_dtor(static_cast<uint8_t*>(self) - 0x80);
    reinterpret_cast<void(*)(void*)>(imp_1_basic_ostream_DU_char_traits_D_std_std_UEAA_XZ)(static_cast<uint8_t*>(self) - 0x78);
}

// @f4 0x14148a1d0  VC/deque:1221
namespace ns_std_deque_dtor {
void std_deque_Tidy(void* container);
void operator_delete_BGSAIWorldLocation(void* memory);  // operator delete

struct Container {
    void* storage;  // 00
};

// src: reasoned; clears the container (std_deque_Tidy), frees its storage and nulls it. Name unknown.
void std_deque_dtor(Container* container)
{
    std_deque_Tidy(container);
    operator_delete_BGSAIWorldLocation(container->storage);
    container->storage = 0;
}
}   // namespace ns_std_deque_dtor

// @f4 0x14148a200
namespace ns_std_map_dtor_Json {
void operator_delete_BGSAIWorldLocation(void* memory);  // operator delete

// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node {
    Node* next;  // 00
};

struct List {
    Node* head;  // 00
};

void std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(List* list, void** result, Node* first, Node* last);

// src: reasoned (std::list destructor, a second element type): erases [head->next, head), then frees the head. Name unknown.
void std_map_dtor_Json(List* list)
{
    {
        void* result;
        std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(list, &result, list->head->next, list->head);
    }
    operator_delete_BGSAIWorldLocation(list->head);
}
}   // namespace ns_std_map_dtor_Json

// @f4 0x14148a230
namespace ns_std_pair_Json_Value_CZString_Json_Value_dtor_jsoncpp {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


namespace Json
{
    class Value
    {
    public:
        ~Value();
    };

    class CZString
    {
    public:
        ~CZString()
        {
            if (pointer != NULL && index == 1)
                free(pointer);
        }
        void* pointer;
        uint32_t index : 2;
        uint32_t length : 30;
    };
}

struct Pair
{
    const Json::CZString first;
    Json::Value second;
};

void std_pair_Json_Value_CZString_Json_Value_dtor_jsoncpp(Pair* object)
{
    object->~Pair();
}
}   // namespace ns_std_pair_Json_Value_CZString_Json_Value_dtor_jsoncpp

// @f4 0x14148a280
namespace ns_std_pair_Json_Value_CZString_Json_Value_dtor_jsoncpp_2 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


namespace Json
{
    class Value
    {
    public:
        ~Value();
    };

    class CZString
    {
    public:
        ~CZString()
        {
            if (pointer != NULL && index == 1)
                free(pointer);
        }
        void* pointer;
        uint32_t index : 2;
        uint32_t length : 30;
    };
}

struct Pair
{
    const Json::CZString first;
    Json::Value second;
};

void std_pair_Json_Value_CZString_Json_Value_dtor_jsoncpp_2(Pair* object)
{
    object->~Pair();
}
}   // namespace ns_std_pair_Json_Value_CZString_Json_Value_dtor_jsoncpp_2

// @f4 0x14148a2d0
namespace ns_std_set_dtor_char {
// addr: 0x14148a2d0
// src: reasoned name — tears down the held object and frees its storage.

struct HeldObject
{
    void* m_pField00;  // +0x00
};

void std_Tree_erase_Tset_traits_basic_string_char_jsoncpp(void** aHolder, void* aScratch, void* aField00, void* aObject);
void FreeDefaultAlignedAllocation(void* aBlock);

void std_set_dtor_char(HeldObject** aHolder)
{
    {
        HeldObject* object = *aHolder;
        void* scratch;
        std_Tree_erase_Tset_traits_basic_string_char_jsoncpp((void**)aHolder, &scratch, object->m_pField00, object);
    }
    FreeDefaultAlignedAllocation(*aHolder);
}
}   // namespace ns_std_set_dtor_char

// @f4 0x14148a300  VC/vector:899
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_dtor_jsoncpp {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* param);
}

struct TargetStruct {
    void* ptr_0;
    void* ptr_8;
    void* ptr_10;
};

void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_dtor_jsoncpp(TargetStruct* self) {
    void* sub_ptr = self->ptr_0;
    if (sub_ptr != nullptr) {
        operator_delete_BGSAIWorldLocation(sub_ptr);
        self->ptr_0 = nullptr;
        self->ptr_8 = nullptr;
        self->ptr_10 = nullptr;
    }
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_dtor_jsoncpp

// @f4 0x14148a330  VC/vector:899
void std_vector_Tidy_OurReader();

void std_vector_dtor_OurReader(void)
{
    std_vector_Tidy_OurReader();
    return;
}

// @f4 0x14148a340  VC/vector:899
void std_vector_Tidy_Reader();

void std_vector_dtor_Reader(void)
{
    std_vector_Tidy_Reader();
    return;
}

// @f4 0x14148a350  VC/vector:899
void std_vector_Tidy_basic_string();

void std_vector_dtor_basic_string(void)
{
    std_vector_Tidy_basic_string();
    return;
}

// @f4 0x14148a360  VC/vector:899
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_dtor_jsoncpp_2 {
void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Tidy_jsoncpp_2();

void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_dtor_jsoncpp_2(void)
{
    std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Tidy_jsoncpp_2();
    return;
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_dtor_jsoncpp_2

// @f4 0x14148a470  jsoncpp/src/lib_json/jsoncpp.cpp:2643
namespace ns_Json_Value_CZString_dtor {
extern "C" __declspec(dllimport) void free(void* memory);

// src: reasoned layout: an owned buffer and its mode bits
struct CZString {
    void* data;           // 00
    unsigned int mode : 2;  // 08
};

// src: CRT import (free); frees the buffer when it is set and its low two mode bits say 1 (owned). Name unknown.
void Json_Value_CZString_dtor(CZString* buffer)
{
    if (buffer->data && buffer->mode == 1) {
        free(buffer->data);
    }
}
}   // namespace ns_Json_Value_CZString_dtor

// @f4 0x14148a490  jsoncpp/include/json/Json.h:1442
namespace ns_Json_CharReader_dtor {
// The destructor of Json::CharReader: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
// src: RTTI
class CharReader {
public:
    virtual ~CharReader();
};
}

Json::CharReader::~CharReader()
{
}
}   // namespace ns_Json_CharReader_dtor

// @f4 0x14148a4a0  jsoncpp/src/lib_json/jsoncpp.cpp:2079
namespace ns_Json_CharReaderBuilder_dtor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Json {

class Value
{
public:
    ~Value();
};

class CharReader
{
public:
    class Factory
    {
    public:
        virtual ~Factory() {}
    };
};

class CharReaderBuilder : public CharReader::Factory
{
public:
    virtual ~CharReaderBuilder() {}
    Value settings;
};

}

void Json_CharReaderBuilder_dtor(Json::CharReaderBuilder* object)
{
    object->CharReaderBuilder::~CharReaderBuilder();
}
}   // namespace ns_Json_CharReaderBuilder_dtor

// @f4 0x14148a4e0  jsoncpp/src/lib_json/jsoncpp.cpp:2592
namespace ns_Json_Value_CommentInfo_dtor {
namespace Json {

class Value
{
public:
    struct CommentInfo
    {
        ~CommentInfo();
        char* comment_;
    };
};

Value::CommentInfo::~CommentInfo()
{
    if (comment_)
        free(comment_);
}

}
}   // namespace ns_Json_Value_CommentInfo_dtor

// @f4 0x14148a500
namespace ns_Json_OurReader_ErrorInfo_dtor {
void operator_delete_BGSAIWorldLocation(void* memory);  // operator delete

// src: reasoned (std::string at +0x18 of the object)
struct ErrorInfo {
    char unk00[0x18];
    union {
        char buffer[16];
        char* pointer;
    };                           // 18
    unsigned long long size;     // 28
    unsigned long long reserve;  // 30
};

// src: reasoned (std::string _Tidy(true)); frees a heap buffer and leaves the string empty. Name unknown.
void Json_OurReader_ErrorInfo_dtor(ErrorInfo* object)
{
    if (object->reserve >= 16) {
        operator_delete_BGSAIWorldLocation(object->pointer);
    }
    object->reserve = 15;
    object->size = 0;
    object->buffer[0] = 0;
}
}   // namespace ns_Json_OurReader_ErrorInfo_dtor

// @f4 0x14148a540  jsoncpp/src/lib_json/jsoncpp.cpp:2554
namespace ns_Json_Exception_dtor {
void FreeDefaultAlignedAllocation(void* block); // the engine's default free

// src: reasoned (std::string on the engine allocator: inline buffer of 16, size at +0x10, capacity at +0x18)
struct String
{
    ~String()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(buffer.pointer);
        capacity = 15;
        size = 0;
        buffer.local[0] = 0;
    }

    union
    {
        char  local[16];
        char* pointer;
    } buffer;
    size_t size;
    size_t capacity;
};

namespace Json
{
// src: RTTI (jsoncpp)
class Exception : public std::exception
{
public:
    virtual ~Exception() throw();

    String message; // 0x18
};
}

// Destructor: frees the message, then the std::exception part.
Json::Exception::~Exception() throw()
{
}
}   // namespace ns_Json_Exception_dtor

// @f4 0x14148a590  jsoncpp/include/json/Json.h:1466
namespace ns_Json_CharReader_Factory_dtor {
// The destructor of Json::CharReader::Factory: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
namespace CharReader {
// src: RTTI
class Factory {
public:
    virtual ~Factory();
};
}
}

Json::CharReader::Factory::~Factory()
{
}
}   // namespace ns_Json_CharReader_Factory_dtor

// @f4 0x14148a5a0  jsoncpp/src/lib_json/jsoncpp.cpp:5012
namespace ns_Json_StreamWriter_Factory_dtor {
// The destructor of Json::StreamWriter::Factory: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
namespace StreamWriter {
// src: RTTI
class Factory {
public:
    virtual ~Factory();
};
}
}

Json::StreamWriter::Factory::~Factory()
{
}
}   // namespace ns_Json_StreamWriter_Factory_dtor

// @f4 0x14148a5b0
namespace ns_Json_LogicError_dtor {
// src: PC_PDB_2019 0x14148a5b0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (LogicError, implicit destructor)

namespace Json {
class Exception : public std::exception {
public:
  Exception(std::string const& msg) : msg_(msg) {}
  virtual ~Exception() {}
  virtual char const* what() const { return msg_.c_str(); }
protected:
  std::string const msg_;
};
class RuntimeError : public Exception {
public:
  RuntimeError(std::string const& msg);
  virtual ~RuntimeError();
};
class LogicError : public Exception {
public:
  LogicError(std::string const& msg);
  virtual ~LogicError();
};


LogicError::~LogicError() {}
}
}   // namespace ns_Json_LogicError_dtor

// @f4 0x14148a600
extern void* Json_CharReader_vftable[];
void Json_OurReader_dtor(void* apThis);

void Json_OurCharReader_dtor(void** apThis)
{
	Json_OurReader_dtor(apThis + 2);
	*apThis = Json_CharReader_vftable;
}

// @f4 0x14148a630
namespace ns_Json_OurReader_dtor {
// A string with a 16-byte small buffer, a size and a capacity.  src: reasoned name
struct SmallString {
    char buffer[0x10];  // +0x00 (a heap pointer once capacity exceeds 15)
    size_t size;        // +0x10
    size_t capacity;    // +0x18
};

// The object being torn down.  src: reasoned name
struct OurReader {
    void* block00;        // +0x00
    char pad08[0x20];
    void* block28;        // +0x28
    char pad30[0x20];
    SmallString first;    // +0x50
    char pad70[0x28];
    SmallString second;   // +0x98
};

// Releases one default-aligned block.  src: reasoned name
extern "C" void operator_delete_BGSAIWorldLocation(void* block);

// Releases the sub-object at +0x28.  src: reasoned name
extern "C" void std_deque_Tidy(void* member);

// Releases the nested object.  src: reasoned name
extern "C" void std_deque_Json_Value_std_allocator_Json_Value_Tidy(OurReader* self);

// Releases the strings, the +0x28 sub-object and the two blocks.
// src: reasoned name
void Json_OurReader_dtor(OurReader* self)
{
    if (self->second.capacity >= 0x10)
        operator_delete_BGSAIWorldLocation(*reinterpret_cast<void**>(self->second.buffer));
    self->second.capacity = 0xF;
    self->second.size = 0;
    self->second.buffer[0] = 0;

    if (self->first.capacity >= 0x10)
        operator_delete_BGSAIWorldLocation(*reinterpret_cast<void**>(self->first.buffer));
    self->first.capacity = 0xF;
    self->first.size = 0;
    self->first.buffer[0] = 0;

    std_deque_Tidy(&self->block28);
    operator_delete_BGSAIWorldLocation(self->block28);
    self->block28 = NULL;

    std_deque_Json_Value_std_allocator_Json_Value_Tidy(self);

    operator_delete_BGSAIWorldLocation(self->block00);
    self->block00 = NULL;
}
}   // namespace ns_Json_OurReader_dtor

// @f4 0x14148a6d0
namespace ns_Json_PathArgument_dtor {
void operator_delete_BGSAIWorldLocation(void* memory);  // operator delete

// src: reasoned (std::string layout)
struct PathArgument {
    union {
        char buffer[16];
        char* pointer;
    };
    unsigned long long size;     // 10
    unsigned long long reserve;  // 18
};

// src: reasoned (std::string _Tidy(true)); frees a heap buffer and leaves the string empty. Name unknown.
void Json_PathArgument_dtor(PathArgument* text)
{
    if (text->reserve >= 16) {
        operator_delete_BGSAIWorldLocation(text->pointer);
    }
    text->reserve = 15;
    text->size = 0;
    text->buffer[0] = 0;
}
}   // namespace ns_Json_PathArgument_dtor

// @f4 0x14148a710
namespace ns_Json_RuntimeError_dtor {
// src: PC_PDB_2019 0x14148a710
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (RuntimeError, implicit destructor)

namespace Json {
class Exception : public std::exception {
public:
  Exception(std::string const& msg) : msg_(msg) {}
  virtual ~Exception() {}
  virtual char const* what() const { return msg_.c_str(); }
protected:
  std::string const msg_;
};
class RuntimeError : public Exception {
public:
  RuntimeError(std::string const& msg);
  virtual ~RuntimeError();
};
class LogicError : public Exception {
public:
  LogicError(std::string const& msg);
  virtual ~LogicError();
};


RuntimeError::~RuntimeError() {}
}
}   // namespace ns_Json_RuntimeError_dtor

// @f4 0x14148a760  jsoncpp/src/lib_json/jsoncpp.cpp:5009
namespace ns_Json_StreamWriter_dtor {
// The destructor of Json::StreamWriter: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
// src: RTTI
class StreamWriter {
public:
    virtual ~StreamWriter();
};
}

Json::StreamWriter::~StreamWriter()
{
}
}   // namespace ns_Json_StreamWriter_dtor

// @f4 0x14148a7b0
namespace ns_Json_OurReader_StructuredError_dtor {
void operator_delete_BGSAIWorldLocation(void* memory);  // operator delete

// src: reasoned (std::string at +0x10 of the object)
struct StructuredError {
    void* unk00;                 // 00
    void* unk08;                 // 08
    union {
        char buffer[16];
        char* pointer;
    };                           // 10
    unsigned long long size;     // 20
    unsigned long long reserve;  // 28
};

// src: reasoned (std::string _Tidy(true)); frees a heap buffer and leaves the string empty. Name unknown.
void Json_OurReader_StructuredError_dtor(StructuredError* object)
{
    if (object->reserve >= 16) {
        operator_delete_BGSAIWorldLocation(object->pointer);
    }
    object->reserve = 15;
    object->size = 0;
    object->buffer[0] = 0;
}
}   // namespace ns_Json_OurReader_StructuredError_dtor

// @f4 0x14148a7f0
namespace ns_Json_Reader_StructuredError_dtor {
// A 32-byte in-place string: a 16-byte buffer that doubles as the heap pointer,
// the size at 0x20 and the capacity at 0x28.  src: reasoned name
struct StructuredError {
    uint8_t pad000[0x10];
    union {
        char buffer[0x10];  // 0x10
        char* heap;         // 0x10
    };
    size_t size;      // 0x20
    size_t capacity;  // 0x28
};

// Releases the heap buffer, if any, and returns the string to its empty inline form.
extern "C" void operator_delete_BGSAIWorldLocation(void* block);

// src: reasoned name
void Json_Reader_StructuredError_dtor(StructuredError* self)
{
    if (self->capacity >= 0x10)
        operator_delete_BGSAIWorldLocation(self->heap);
    self->capacity = 0xf;
    self->size = 0;
    self->buffer[0] = 0;
}
}   // namespace ns_Json_Reader_StructuredError_dtor

// @f4 0x14148a830  jsoncpp/include/json/Json.h:1817
namespace ns_Json_StyledWriter_dtor {
void FreeDefaultAlignedAllocation(void* p);

struct String
{
    union
    {
        char buf[16];
        char* ptr;
    };
    uint64_t size;          // 0x10
    uint64_t capacity;      // 0x18

    ~String() throw()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(ptr);
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
};

struct ChildValues_std_vector_Tidy_basic_string
{
    ~ChildValues_std_vector_Tidy_basic_string() throw();
    void* first;
    void* last;
    void* end;
};

namespace Json
{
class Writer
{
public:
    virtual ~Writer() throw() {}
    virtual void write() = 0;
};

class StyledWriter : public Writer // src: RTTI Json::StyledWriter : Json::Writer
{
public:
    virtual ~StyledWriter() throw();
    virtual void write();

private:
    ChildValues_std_vector_Tidy_basic_string childValues;  // 0x08
    String document;              // 0x20
    String indentString;          // 0x40
};

StyledWriter::~StyledWriter() throw()
{
}
}
}   // namespace ns_Json_StyledWriter_dtor

// @f4 0x14148a8b0  jsoncpp/src/lib_json/jsoncpp.cpp:2831
namespace ns_Json_Value_dtor {
extern "C" __declspec(dllimport) void free(void*);
extern "C" __declspec(dllimport) void _wassert(const wchar_t* expression, const wchar_t* file, unsigned line);

struct CommentInfo
{
    uint32_t size;
    uint32_t unk04;
};

struct Value
{
    void* data;
    union
    {
        uint32_t kind;
        int8_t type;
    };
    uint32_t unk0c;
    CommentInfo* owned;
};

extern const wchar_t str_false_2[];
extern const wchar_t str_src_lib_json_jsoncpp_cpp[];
extern void Json_Value_CommentInfo_dtor(void*);

extern "C" void std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(void* data, uint32_t* local, void* second, void* first);
extern "C" void operator_delete_BGSAIWorldLocation(void* block);
void eh_vector_destructor_iterator(void* object, uint32_t alignment, uint32_t count, void (*callback)(void*));
void operator_delete_array(void* block);

void Json_Value_dtor(Value* value)
{
    switch (value->type)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        if (value->kind & 0x100)
            free(value->data);
        break;
    case 5:
        break;
    case 6:
    case 7:
    {
        void* ptr = value->data;
        if (ptr)
        {
            void* first = *(void**)ptr;
            // The hidden TreeIterator result contains a full pointer.
            // Preserve the existing declaration while reserving eight bytes.
            uint64_t local;
            std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(ptr, reinterpret_cast<uint32_t*>(&local), *(void**)first, first);
            operator_delete_BGSAIWorldLocation(*(void**)ptr);
            operator_delete_BGSAIWorldLocation(ptr);
        }
        break;
    }
    default:
        _wassert(str_false_2, str_src_lib_json_jsoncpp_cpp, 0xb20);
        break;
    }

    if (value->owned)
    {
        uint32_t count = value->owned[-1].size;
        CommentInfo* block = value->owned - 1;
        eh_vector_destructor_iterator(value->owned, 8, count, Json_Value_CommentInfo_dtor);
        operator_delete_array(block);
    }
}
}   // namespace ns_Json_Value_dtor

// @f4 0x14148a9a0  jsoncpp/src/lib_json/jsoncpp.cpp:4225
namespace ns_Json_Writer_dtor {
// The destructor of Json::Writer: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace Json {
// src: RTTI
class Writer {
public:
    virtual ~Writer();
};
}

Json::Writer::~Writer()
{
}
}   // namespace ns_Json_Writer_dtor

// @f4 0x14148a9b0  VC/xutility:137
// Does nothing (an empty override or callback).
void std_Iterator_base12_dtor()
{
}

// @f4 0x14148a9c0  VC/new:64
// Does nothing (an empty override or callback).
void operator_delete_jsoncpp()
{
}

// @f4 0x14148a9d0  jsoncpp/src/lib_json/jsoncpp.cpp:2653
struct CZStringSwap {
    char* cstr_;
    unsigned int storage_;
};

CZStringSwap* Json_Value_CZString_operator_assign(CZStringSwap* self, CZStringSwap* other)
{
    std::swap(self->cstr_, other->cstr_);
    std::swap(self->storage_, other->storage_);

    if (other->cstr_ && (other->storage_ & 3u) == 1u)
        free(other->cstr_);

    return self;
}

// @f4 0x14148aa20
namespace ns_Json_OurReader_ErrorInfo_operator_assign {
extern "C" void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(void* dst, void* src, uint64_t count, uint64_t index);

struct Data
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x20];
    uint64_t unknown038;
};

Data* Json_OurReader_ErrorInfo_operator_assign(Data* object, Data* source)
{
    object->unknown000 = source->unknown000;
    object->unknown008 = source->unknown008;
    object->unknown010 = source->unknown010;
    if (object->unknown018 != source->unknown018)
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(object->unknown018, source->unknown018, 0, -1);
    object->unknown038 = source->unknown038;
    return object;
}
}   // namespace ns_Json_OurReader_ErrorInfo_operator_assign

// @f4 0x14148aa80
namespace ns_Json_Reader_ErrorInfo_operator_assign {
extern "C" void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(void* dst, void* src, uint64_t count, uint64_t index);

struct Data
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x20];
    uint64_t unknown038;
};

Data* Json_Reader_ErrorInfo_operator_assign(Data* object, Data* source)
{
    object->unknown000 = source->unknown000;
    object->unknown008 = source->unknown008;
    object->unknown010 = source->unknown010;
    if (object->unknown018 != source->unknown018)
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_basic_string(object->unknown018, source->unknown018, 0, -1);
    object->unknown038 = source->unknown038;
    return object;
}
}   // namespace ns_Json_Reader_ErrorInfo_operator_assign

// @f4 0x14148aae0  jsoncpp/src/lib_json/jsoncpp.cpp:2855
namespace ns_Json_Value_operator_assign {
// src: PC_PDB_2019 0x14148aae0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator=)

extern wchar_t str_src_lib_json_jsoncpp_cpp[];
extern wchar_t str_false_2[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  Value& operator=(Value other);
  ~Value();
  void swapPayload(Value& other) {
    ValueType temp = type_;
    type_ = other.type_;
    other.type_ = temp;
    std::swap(value_, other.value_);
    int temp2 = allocated_;
    allocated_ = other.allocated_;
    other.allocated_ = temp2;
  }
  void swap(Value& other) {
    swapPayload(other);
    std::swap(comments_, other.comments_);
    std::swap(start_, other.start_);
    std::swap(limit_, other.limit_);
  }
private:
  class CommentInfo {
  public:
    ~CommentInfo();
    char* comment_;
  };
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  CommentInfo* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
Value& Value::operator=(Value other) {
  swap(other);
  return *this;
}
}
}   // namespace ns_Json_Value_operator_assign

// @f4 0x14148abc0  VC/xutility:123
namespace ns_std_Iterator_base12_operator_assign {
// std::_Iterator_base12::operator= — the debug-iterator assignment, built with
// the level-0 body (the game's build had the proxy fields but no iterator-chain
// update).  src: PC_PDB_2019 0x14148abc0
std::_Iterator_base12& std_Iterator_base12_operator_assign(std::_Iterator_base12& l, const std::_Iterator_base12& _Right)
{
    if (l._Myproxy != _Right._Myproxy)
    {
        if (_Right._Myproxy != 0 && _Right._Myproxy->_Mycont != 0)
            l._Myproxy = _Right._Myproxy->_Mycont->_Myproxy;
        else
        {
            std::_Lockit lock(3);
        }
    }

    return l;
}
}   // namespace ns_std_Iterator_base12_operator_assign

// @f4 0x14148aea0  jsoncpp/src/lib_json/jsoncpp.cpp:2671
// Json_Value_CZString_operator_eq: compares two packed buffers: without data only the packed lengths are
// compared; otherwise the lengths (low 2 bits ignored) must agree and the bytes must match.

struct PackedBuffer
{
    bool Json_Value_CZString_operator_eq(const PackedBuffer& a_other) const;

    const void* data;
    unsigned int packedLength;
};

bool PackedBuffer::Json_Value_CZString_operator_eq(const PackedBuffer& a_other) const
{
    if (!data) {
        return packedLength == a_other.packedLength;
    }
    unsigned int length = packedLength >> 2;
    if (length != a_other.packedLength >> 2) {
        return false;
    }
    return memcmp(data, a_other.data, length) == 0;
}

// @f4 0x14148aef0  jsoncpp/src/lib_json/jsoncpp.cpp:2939
namespace ns_Json_Value_operator_eq {
// src: PC_PDB_2019 0x14148aef0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator==)

extern wchar_t str_src_lib_json_jsoncpp_cpp[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
    bool operator==(const CZString& other) const;
    unsigned int index() const { return index_; }
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  unsigned int size() const;
  bool operator==(const Value& other) const;
  bool operator<(const Value& other) const;
private:
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
extern wchar_t str_false_2[];
inline static void decodePrefixedString(bool isPrefixed, char const* prefixed, unsigned* length, char const** value) {
  if (!isPrefixed) {
    *length = unsigned(strlen(prefixed));
    *value = prefixed;
  } else {
    *length = *reinterpret_cast<unsigned const*>(prefixed);
    *value = prefixed + sizeof(unsigned);
  }
}
bool Value::operator==(const Value& other) const {
  int temp = other.type_;
  if (type_ != temp)
    return false;
  switch (type_) {
  case nullValue:
    return true;
  case intValue:
    return value_.int_ == other.value_.int_;
  case uintValue:
    return value_.uint_ == other.value_.uint_;
  case realValue:
    return value_.real_ == other.value_.real_;
  case booleanValue:
    return value_.bool_ == other.value_.bool_;
  case stringValue:
  {
    if ((value_.string_ == 0) || (other.value_.string_ == 0)) {
      return (value_.string_ == other.value_.string_);
    }
    unsigned this_len;
    unsigned other_len;
    char const* this_str;
    char const* other_str;
    decodePrefixedString(this->allocated_, this->value_.string_, &this_len, &this_str);
    decodePrefixedString(other.allocated_, other.value_.string_, &other_len, &other_str);
    if (this_len != other_len) return false;
    int comp = memcmp(this_str, other_str, this_len);
    return comp == 0;
  }
  case arrayValue:
  case objectValue:
    return value_.map_->size() == other.value_.map_->size() &&
           (*value_.map_) == (*other.value_.map_);
  default:
    if (!(false)) imp_wassert(str_false_2, str_src_lib_json_jsoncpp_cpp, 2978);
  }
  return false;
}
}
}   // namespace ns_Json_Value_operator_eq

// @f4 0x14148b0f0  jsoncpp/src/lib_json/jsoncpp.cpp:2983
unsigned char Json_Value_operator_eq();

bool Json_Value_operator_ne()
{
    unsigned char result = Json_Value_operator_eq();
    return result == 0;
}

// @f4 0x14148b3a0  jsoncpp/src/lib_json/jsoncpp.cpp:3322
namespace ns_Json_Value_operator_index_int_jsoncpp {
// Json::Value::operator[](int index)
// src: PC_PDB_2019 0x14148b3a0 (CRT/lib_json/jsoncpp.cpp); body as in jsoncpp (JSON_ASSERT_MESSAGE).

namespace Json
{
    typedef unsigned int ArrayIndex;

    // src: jsoncpp (Value, reduced)
    class Value
    {
    public:
        Value& operator[](ArrayIndex index);
        Value& operator[](int index);

        union ValueHolder
        {
            int64_t int_;
            double real_;
            char* string_;
        } value_;                      // 00
        uint32_t type_ : 8;            // 08
        uint32_t allocated_ : 1;
        void* comments_;               // 10
        size_t start_;                 // 18
        size_t limit_;                 // 20
    };

    // src: PC_PDB_2019 0x14148b3a0
    Value& Value::operator[](int index)
    {
        if (!(index >= 0))
        {
            std::ostringstream oss;
            oss << "in Json::Value::operator[](int index): index cannot be negative";
#line 3325 "src\\lib_json\\jsoncpp.cpp"
            assert(false && oss.str().c_str());
            abort();
        }
        return (*this)[ArrayIndex(index)];
    }
}
}   // namespace ns_Json_Value_operator_index_int_jsoncpp

// @f4 0x14148b470  jsoncpp/src/lib_json/jsoncpp.cpp:3306
namespace ns_Json_Value_operator_index_uint_jsoncpp {
// src: PC_PDB_2019 0x14148b470
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator[](ArrayIndex))

namespace Json { class Value; }
extern const Json::Value* Json_Value_nullRef;
extern wchar_t str_src_lib_json_jsoncpp_cpp[];
extern wchar_t str_false_oss_str_c_str[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
char* duplicateStringValue(const char* value, size_t length);
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
    CZString(unsigned int index) : cstr_(0), index_(index) {}
    CZString(const CZString& other)
        : cstr_(other.storage_.policy_ != noDuplication && other.cstr_ != 0
                    ? duplicateStringValue(other.cstr_, other.storage_.length_)
                    : other.cstr_) {
      storage_.policy_ = (other.cstr_
                     ? (other.storage_.policy_ == noDuplication
                         ? noDuplication : duplicate)
                     : other.storage_.policy_);
      storage_.length_ = other.storage_.length_;
    }
    ~CZString() {
      if (cstr_ && storage_.policy_ == duplicate)
        free(const_cast<char*>(cstr_));
    }
    bool operator<(const CZString& other) const {
      if (!cstr_) return index_ < other.index_;
      unsigned this_len = this->storage_.length_;
      unsigned other_len = other.storage_.length_;
      unsigned min_len = std::min(this_len, other_len);
      int comp = memcmp(this->cstr_, other.cstr_, min_len);
      if (comp < 0) return true;
      if (comp > 0) return false;
      return (this_len < other_len);
    }
    bool operator==(const CZString& other) const {
      if (!cstr_) return index_ == other.index_;
      unsigned this_len = this->storage_.length_;
      unsigned other_len = other.storage_.length_;
      if (this_len != other_len) return false;
      int comp = memcmp(this->cstr_, other.cstr_, this_len);
      return comp == 0;
    }
  private:
    struct StringStorage {
      DuplicationPolicy policy_ : 2;
      unsigned length_ : 30;
    };
    const char* cstr_;
    union {
      unsigned int index_;
      StringStorage storage_;
    };
  };
  typedef std::map<CZString, Value> ObjectValues;
  Value(ValueType type) {
    initBasic(type);
    switch (type) {
    case nullValue:
      break;
    case intValue:
    case uintValue:
      value_.int_ = 0;
      break;
    case realValue:
      value_.real_ = 0.0;
      break;
    case stringValue:
      value_.string_ = 0;
      break;
    case arrayValue:
    case objectValue:
      value_.map_ = new ObjectValues();
      break;
    case booleanValue:
      value_.bool_ = false;
      break;
    default:
      break;
    }
  }
  Value(const Value& other);
  ~Value();
  Value& operator=(Value other);
  Value& operator[](unsigned int index);
private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

Value& Value::operator[](unsigned int index) {
  if (!(type_ == nullValue || type_ == arrayValue)) {
    std::ostringstream oss;
    oss << "in Json::Value::operator[](ArrayIndex): requires arrayValue";
    imp_wassert(str_false_oss_str_c_str, str_src_lib_json_jsoncpp_cpp, 3309);
    abort();
  }
  if (type_ == nullValue)
    *this = Value(arrayValue);
  CZString key(index);
  ObjectValues::iterator it = value_.map_->lower_bound(key);
  if (it != value_.map_->end() && (*it).first == key)
    return (*it).second;

  ObjectValues::value_type defaultValue(key, *Json_Value_nullRef);
  it = value_.map_->insert(it, defaultValue);
  return (*it).second;
}
}
}   // namespace ns_Json_Value_operator_index_uint_jsoncpp

// @f4 0x14148b6d0  jsoncpp/src/lib_json/jsoncpp.cpp:3429
namespace ns_Json_Value_operator_index_char_jsoncpp {
extern "C" unsigned long long strlen(const char* text);

void* Json_Value_resolveReference(void* object, const char* begin, const char* end);

// src: reasoned; passes a C string to Json_Value_resolveReference as a begin/end range (inlined strlen). Name unknown.
void* Json_Value_operator_index_char_jsoncpp(void* object, const char* key)
{
    return Json_Value_resolveReference(object, key, key + strlen(key));
}
}   // namespace ns_Json_Value_operator_index_char_jsoncpp

// @f4 0x14148b6f0  jsoncpp/src/lib_json/jsoncpp.cpp:3423
namespace ns_Json_Value_operator_index_basic_string {
extern void* Json_Value_nullRef;

void* Json_Value_find(void* object, const char* begin, const char* end);

struct Buffer
{
    const char* data;
    uint8_t unknown008[0x8];
    uint64_t size;
    uint64_t capacity;
};

void* Json_Value_operator_index_basic_string(void* object, const Buffer* key)
{
    uint64_t capacity = key->capacity;
    const char* source;
    if (capacity >= 0x10)
        source = key->data;
    else
        source = (const char*)key;
    uint64_t size = key->size;
    const char* begin;
    if (capacity >= 0x10)
        begin = key->data;
    else
        begin = (const char*)key;
    const char* end = source + size;
    void* result = Json_Value_find(object, begin, end);
    if (result == nullptr)
        result = Json_Value_nullRef;
    return result;
}
}   // namespace ns_Json_Value_operator_index_basic_string

// @f4 0x14148b810  jsoncpp/src/lib_json/jsoncpp.cpp:3329
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_FAIL_MESSAGE")
namespace ns_Json_Value_operator_index_uint_jsoncpp_2 {
void FreeDefaultAlignedAllocation(void* memory);

// The engine routes the global delete through its own heap.
inline void __cdecl operator delete(void* memory)
{
    FreeDefaultAlignedAllocation(memory);
}

// JsonCpp 1.6.2 with exceptions off (JSON_USE_EXCEPTION 0), amalgamated into jsoncpp.cpp.
#define JSON_FAIL_MESSAGE(message) { std::ostringstream oss; oss << message; assert(false && oss.str().c_str()); abort(); }
#define JSON_ASSERT_MESSAGE(condition, message) if (!(condition)) { JSON_FAIL_MESSAGE(message); }

namespace Json
{
    typedef unsigned int ArrayIndex;

    enum ValueType
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    static inline void releaseStringValue(char* value) { free(value); }

    class Value
    {
    public:
        class CZString
        {
        public:
            enum DuplicationPolicy
            {
                noDuplication = 0,
                duplicate,
                duplicateOnCopy
            };

            CZString(ArrayIndex index) : cstr_(0), index_(index) {}
            CZString(const CZString& other);
            ~CZString()
            {
                if (cstr_ && storage_.policy_ == duplicate)
                    releaseStringValue(const_cast<char*>(cstr_));
            }
            CZString& operator=(CZString other);

            bool operator<(const CZString& other) const
            {
                if (!cstr_)
                    return index_ < other.index_;
                unsigned this_len = this->storage_.length_;
                unsigned other_len = other.storage_.length_;
                unsigned min_len = std::min(this_len, other_len);
                int comp = memcmp(this->cstr_, other.cstr_, min_len);
                if (comp < 0)
                    return true;
                if (comp > 0)
                    return false;
                return (this_len < other_len);
            }

        private:
            struct StringStorage
            {
                DuplicationPolicy policy_ : 2;
                unsigned length_ : 30;
            };

            const char* cstr_;
            union
            {
                ArrayIndex index_;
                StringStorage storage_;
            };
        };

        typedef std::map<CZString, Value> ObjectValues;

        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        Value(ValueType type = nullValue);
        Value(const Value& other);
        ~Value()
        {
            switch (type_)
            {
            case nullValue:
            case intValue:
            case uintValue:
            case realValue:
            case booleanValue:
                break;
            case stringValue:
                if (allocated_)
                    releaseStringValue(value_.string_);
                break;
            case arrayValue:
            case objectValue:
                delete value_.map_;
                break;
            default:
                assert(false);
            }

            if (comments_)
                delete[] comments_;
        }

        const Value& operator[](ArrayIndex index) const;

    private:
        union ValueHolder
        {
            __int64 int_;
            unsigned __int64 uint_;
            double real_;
            bool bool_;
            char* string_;
            ObjectValues* map_;
        } value_;
        ValueType type_ : 8;
        unsigned int allocated_ : 1;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };
}

// Value::nullRef
extern const Json::Value& Json_Value_nullRef;

namespace Json
{
    // src: PC_PDB_2019 0x14148b810
    // Line numbering of the amalgamated source, which the assertion records.
#line 3330 "src\\lib_json\\jsoncpp.cpp"
    const Value& Value::operator[](ArrayIndex index) const
    {
        JSON_ASSERT_MESSAGE(type_ == nullValue || type_ == arrayValue, "in Json::Value::operator[](ArrayIndex)const: requires arrayValue");
        if (type_ == nullValue)
            return Json_Value_nullRef;
        CZString key(index);
        ObjectValues::const_iterator it = value_.map_->find(key);
        if (it == value_.map_->end())
            return Json_Value_nullRef;
        return (*it).second;
    }
}
}   // namespace ns_Json_Value_operator_index_uint_jsoncpp_2
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_FAIL_MESSAGE")

// @f4 0x14148b960  jsoncpp/src/lib_json/jsoncpp.cpp:3417
extern "C" unsigned long long strlen(const char* text);

extern void* Json_Value_nullRef;

void* Json_Value_find(void* object, const char* begin, const char* end);

// src: reasoned; looks the C string up (Json_Value_find over its range), falling back to the global default. Name unknown.
void* Json_Value_operator_index_char_jsoncpp_2(void* object, const char* text)
{
    void* found = Json_Value_find(object, text, text + strlen(text));
    if (!found) {
        found = Json_Value_nullRef;
    }
    return found;
}

// @f4 0x14148bad0  VC/deque:603
namespace ns_std_Deque_iterator_operator_mul_OurReader {
// A table of buckets whose count is a power of two.
struct BucketTable {
    uint64_t unk00;
    void** buckets;
    size_t count;
};

// Refers to a table through its owner and carries the hash to look up.
struct BucketCursor {
    void* std_Deque_iterator_operator_mul_OurReader() const throw();

    BucketTable** owner;
    uint64_t unk08;
    size_t hash;
};

// The bucket the hash falls into.
void* BucketCursor::std_Deque_iterator_operator_mul_OurReader() const throw()
{
    BucketTable* table = !owner ? 0 : *owner;
    return table->buckets[(table->count - 1) & hash];
}
}   // namespace ns_std_Deque_iterator_operator_mul_OurReader

// @f4 0x14148bb10  VC/deque:603
namespace ns_std_Deque_iterator_operator_mul_Reader {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// A table of buckets whose count is a power of two.
struct BucketTable {
    uint64_t unk00;
    void** buckets;
    size_t count;
};

// Refers to a table through its owner and carries the hash to look up.
struct BucketCursor {
    void* std_Deque_iterator_operator_mul_Reader() const throw();

    BucketTable** owner;
    uint64_t unk08;
    size_t hash;
};

// The bucket the hash falls into.
void* BucketCursor::std_Deque_iterator_operator_mul_Reader() const throw()
{
    BucketTable* table = !owner ? 0 : *owner;
    return table->buckets[(table->count - 1) & hash];
}
}   // namespace ns_std_Deque_iterator_operator_mul_Reader

// @f4 0x14148bb50  VC/xtree:231
namespace ns_std_Tree_const_iterator_operator_mul {
struct Target
{
    uint8_t unk00[0x20];
    uint8_t member; // 0x20
};

struct Object
{
    uint8_t* std_Tree_const_iterator_operator_mul() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x20.
uint8_t* Object::std_Tree_const_iterator_operator_mul() const
{
    return &target->member;
}
}   // namespace ns_std_Tree_const_iterator_operator_mul

// @f4 0x14148bb60  VC/xtree:401
namespace ns_std_Tree_iterator_operator_mul {
struct Target
{
    uint8_t unk00[0x20];
    uint8_t member; // 0x20
};

struct Object
{
    uint8_t* std_Tree_iterator_operator_mul() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x20.
uint8_t* Object::std_Tree_iterator_operator_mul() const
{
    return &target->member;
}
}   // namespace ns_std_Tree_iterator_operator_mul

// @f4 0x14148bb70  VC/xtree:49
namespace ns_std_Tree_unchecked_const_iterator_operator_mul {
struct Target
{
    uint8_t unk00[0x20];
    uint8_t member; // 0x20
};

struct Object
{
    uint8_t* std_Tree_unchecked_const_iterator_operator_mul() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x20.
uint8_t* Object::std_Tree_unchecked_const_iterator_operator_mul() const
{
    return &target->member;
}
}   // namespace ns_std_Tree_unchecked_const_iterator_operator_mul

// @f4 0x14148bb80  VC/vector:65
__int64 std_Vector_const_iterator_operator_mul_Json_PathArgument_jsoncpp(const __int64* value)
{
    return *value;
}

// @f4 0x14148bb90  VC/vector:65
__int64 std_Vector_const_iterator_operator_mul_basic_string(const __int64* value)
{
    return *value;
}

// @f4 0x14148bba0  VC/vector:65
__int64 std_Vector_const_iterator_operator_mul_Json_PathArgument_jsoncpp_2(const __int64* value)
{
    return *value;
}

// @f4 0x14148bbb0  VC/vector:323
__int64 std_Vector_iterator_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x14148bbc0  VC/deque:354
namespace ns_std_Deque_const_iterator_operator_inc_OurReader {
struct Object
{
    Object& std_Deque_const_iterator_operator_inc_OurReader();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Increments the count and returns the object.
Object& Object::std_Deque_const_iterator_operator_inc_OurReader()
{
    ++count;
    return *this;
}
}   // namespace ns_std_Deque_const_iterator_operator_inc_OurReader

// @f4 0x14148bbd0  VC/deque:354
namespace ns_std_Deque_const_iterator_operator_inc_Reader {
struct Object
{
    Object& std_Deque_const_iterator_operator_inc_Reader();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Increments the count and returns the object.
Object& Object::std_Deque_const_iterator_operator_inc_Reader()
{
    ++count;
    return *this;
}
}   // namespace ns_std_Deque_const_iterator_operator_inc_Reader

// @f4 0x14148bbe0  VC/deque:613
namespace ns_std_Deque_iterator_operator_inc_OurReader {
struct Object
{
    Object& std_Deque_iterator_operator_inc_OurReader();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Increments the count and returns the object.
Object& Object::std_Deque_iterator_operator_inc_OurReader()
{
    ++count;
    return *this;
}
}   // namespace ns_std_Deque_iterator_operator_inc_OurReader

// @f4 0x14148bbf0  VC/deque:613
namespace ns_std_Deque_iterator_operator_inc_Reader {
struct Object
{
    Object& std_Deque_iterator_operator_inc_Reader();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Increments the count and returns the object.
Object& Object::std_Deque_iterator_operator_inc_Reader()
{
    ++count;
    return *this;
}
}   // namespace ns_std_Deque_iterator_operator_inc_Reader

// @f4 0x14148bc00  VC/xstring:102
// src: REASONED increments a 64-bit counter and returns its address.
uint64_t* IncrementAndReturnCounter(uint64_t* counter) {
    ++*counter;
    return counter;
}

// @f4 0x14148bc10  VC/xtree:276
namespace ns_std_Tree_const_iterator_operator_inc_pair_Json_Value_CZString_int {
struct TreeNode
{
    TreeNode* Left;                         // +0x00
    TreeNode* Parent;                       // +0x08
    TreeNode* Right;                        // +0x10
    unsigned char Color;                    // +0x18
    unsigned char Isnil;                    // +0x19
};

class TreeConstIterator
{
public:
    ~TreeConstIterator() {}

    TreeConstIterator operator++(int)
    {
        TreeConstIterator result = *this;

        if (!Ptr->Isnil)
        {
            if (!Ptr->Right->Isnil)
            {
                TreeNode* pNode = Ptr->Right;
                while (!pNode->Left->Isnil)
                    pNode = pNode->Left;
                Ptr = pNode;
            }
            else
            {
                TreeNode* pParent = Ptr->Parent;
                while (!pParent->Isnil && Ptr == pParent->Right)
                {
                    Ptr = pParent;
                    pParent = pParent->Parent;
                }
                Ptr = pParent;
            }
        }

        return result;
    }

    TreeNode* Ptr;                          // +0x00
};

TreeConstIterator (TreeConstIterator::*g_pfnPostIncrement)(int) = &TreeConstIterator::operator++;
}   // namespace ns_std_Tree_const_iterator_operator_inc_pair_Json_Value_CZString_int

// @f4 0x14148bc70  VC/xtree:256
namespace ns_std_Tree_const_iterator_operator_inc_jsoncpp {
// Red-black tree node as laid out by the standard library map/set.
struct TreeNode
{
    TreeNode* left;    // 00
    TreeNode* parent;  // 08
    TreeNode* right;   // 10
    char color;        // 18
    char isNil;        // 19
};

struct TreeIterator
{
    TreeNode* node;  // 00
};

// Advances a map/set iterator to the next node in order (operator++).
TreeIterator* std_Tree_const_iterator_operator_inc_pair(TreeIterator* it)
{
    if (it->node->isNil)
    {
    }
    else if (!it->node->right->isNil)
    {
        TreeNode* n = it->node->right;
        while (!n->left->isNil)
            n = n->left;
        it->node = n;
    }
    else
    {
        TreeNode* p;
        while (!(p = it->node->parent)->isNil && it->node == p->right)
            it->node = p;
        it->node = p;
    }
    return it;
}
}   // namespace ns_std_Tree_const_iterator_operator_inc_jsoncpp

// @f4 0x14148bcd0  VC/xtree:276
namespace ns_std_Tree_const_iterator_operator_inc_basic_string_char_char_traits_int {
typedef std::map<uint32_t, void*> HandleMap;

// Iterator of a std::map<uint32_t, void*>; the member below is its post-increment (VS2012 <xtree>).
struct HandleMapIterator : HandleMap::iterator
{
    HandleMap::iterator std_Tree_const_iterator_operator_inc_int(int);
};

// operator++(int): returns the current position and moves to the in-order successor.
HandleMap::iterator HandleMapIterator::std_Tree_const_iterator_operator_inc_int(int)
{
    HandleMap::iterator previous = *this;
    ++*this;
    return previous;
}
}   // namespace ns_std_Tree_const_iterator_operator_inc_basic_string_char_char_traits_int

// @f4 0x14148bd30  VC/xtree:256
namespace ns_std_Tree_const_iterator_operator_inc_basic_string {
// Red-black tree node as laid out by the standard library map/set.
struct TreeNode
{
    TreeNode* left;    // 00
    TreeNode* parent;  // 08
    TreeNode* right;   // 10
    char color;        // 18
    char isNil;        // 19
};

struct TreeIterator
{
    TreeNode* node;  // 00
};

// Advances a map/set iterator to the next node in order (operator++).
TreeIterator* std_Tree_const_iterator_operator_inc_basic_string_char(TreeIterator* it)
{
    if (it->node->isNil)
    {
    }
    else if (!it->node->right->isNil)
    {
        TreeNode* n = it->node->right;
        while (!n->left->isNil)
            n = n->left;
        it->node = n;
    }
    else
    {
        TreeNode* p;
        while (!(p = it->node->parent)->isNil && it->node == p->right)
            it->node = p;
        it->node = p;
    }
    return it;
}
}   // namespace ns_std_Tree_const_iterator_operator_inc_basic_string

// @f4 0x14148bd90  VC/xtree:411
namespace ns_std_Tree_iterator_operator_inc {
// Red-black tree iterator pre-increment (std::_Tree iterator layout)

struct TreeNode
{
    TreeNode* left;    // 00
    TreeNode* parent;  // 08
    TreeNode* right;   // 10
    uint8_t   color;   // 18
    uint8_t   isNil;   // 19
};

struct TreeIterator
{
    TreeNode* ptr;

    TreeIterator& std_Tree_iterator_operator_inc();
};

TreeIterator& TreeIterator::std_Tree_iterator_operator_inc()
{
    if (ptr->isNil)
    {
    }
    else if (!ptr->right->isNil)
    {
        TreeNode* node = ptr->right;
        while (!node->left->isNil)
            node = node->left;
        ptr = node;
    }
    else
    {
        TreeNode* parentNode;
        while (!(parentNode = ptr->parent)->isNil && ptr == parentNode->right)
            ptr = parentNode;
        ptr = parentNode;
    }
    return *this;
}
}   // namespace ns_std_Tree_iterator_operator_inc

// @f4 0x14148bdf0  VC/xtree:59
namespace ns_std_Tree_unchecked_const_iterator_operator_inc_pair {
struct TreeNode
{
    TreeNode* left;       // 0x00
    TreeNode* parent;     // 0x08
    TreeNode* right;      // 0x10
    char pad18;
    char isnil;                     // 0x19
};

static inline TreeNode* Min(TreeNode* node)
{
    while (!node->left->isnil)
        node = node->left;
    return node;
}

struct TreeIterator
{
    TreeNode* ptr;

    TreeIterator* std_Tree_unchecked_const_iterator_operator_inc_pair();
};

TreeIterator* TreeIterator::std_Tree_unchecked_const_iterator_operator_inc_pair()
{
    if (!ptr->isnil)
    {
        if (!ptr->right->isnil)
        {
            ptr = Min(ptr->right);
        }
        else
        {
            TreeNode* node;
            while (!(node = ptr->parent)->isnil && ptr == node->right)
                ptr = node;
            ptr = node;
        }
    }
    return this;
}
}   // namespace ns_std_Tree_unchecked_const_iterator_operator_inc_pair

// @f4 0x14148be50  VC/xtree:59
// Stand-in tree node: three child links at 0x00/0x08/0x10 and a flag byte at 0x19.
struct RebalanceNode {
    RebalanceNode* child0;
    RebalanceNode* child1;
    RebalanceNode* child2;
    uint8_t unk18;
    uint8_t flag;
    uint8_t unk1A[6];
};

// src: reasoned name — relinks a node's child link after a tree rebalance.
RebalanceNode* std_Tree_unchecked_const_iterator_operator_inc_basic_string(RebalanceNode* self) {
    RebalanceNode* p = self->child0;
    if (p->flag == 0) {
        RebalanceNode* q = p->child2;
        if (q->flag == 0) {
            RebalanceNode* r = q->child0;
            RebalanceNode* prev = q;
            while (r->flag == 0) {
                prev = r;
                r = r->child0;
            }
            self->child0 = prev;
            return self;
        }
        RebalanceNode* n = p->child1;
        if (n->flag == 0) {
            do {
                if (self->child0 != n->child2) break;
                self->child0 = n;
                n = n->child1;
            } while (n->flag == 0);
        }
        self->child0 = n;
    }
    return self;
}

// @f4 0x14148beb0  VC/vector:95
namespace ns_std_Vector_const_iterator_operator_inc_basic_string {
struct Obj {
    unsigned __int64 m_value;
};
Obj* std_Vector_const_iterator_operator_inc_basic_string(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace ns_std_Vector_const_iterator_operator_inc_basic_string

// @f4 0x14148bec0  VC/vector:95
namespace ns_std_Vector_const_iterator_operator_inc_Json {
struct Obj {
    unsigned __int64 m_value;
};
Obj* std_Vector_const_iterator_operator_inc_Json(Obj* self) { self->m_value += 0x28; return self; }
}   // namespace ns_std_Vector_const_iterator_operator_inc_Json

// @f4 0x14148bed0  VC/vector:333
namespace ns_std_Vector_iterator_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* std_Vector_iterator_operator_inc(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace ns_std_Vector_iterator_operator_inc

// @f4 0x14148bee0  VC/deque:383
namespace ns_std_Deque_const_iterator_operator_dec_OurReader {
struct Object
{
    Object& std_Deque_const_iterator_operator_dec_OurReader();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Decrements the count and returns the object.
Object& Object::std_Deque_const_iterator_operator_dec_OurReader()
{
    --count;
    return *this;
}
}   // namespace ns_std_Deque_const_iterator_operator_dec_OurReader

// @f4 0x14148bef0  VC/deque:383
namespace ns_std_Deque_const_iterator_operator_dec_Reader {
struct Object
{
    Object& std_Deque_const_iterator_operator_dec_Reader();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Decrements the count and returns the object.
Object& Object::std_Deque_const_iterator_operator_dec_Reader()
{
    --count;
    return *this;
}
}   // namespace ns_std_Deque_const_iterator_operator_dec_Reader

// @f4 0x14148bf00  VC/deque:626
namespace ns_std_Deque_iterator_operator_dec_OurReader {
struct Object
{
    Object& std_Deque_iterator_operator_dec_OurReader();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Decrements the count and returns the object.
Object& Object::std_Deque_iterator_operator_dec_OurReader()
{
    --count;
    return *this;
}
}   // namespace ns_std_Deque_iterator_operator_dec_OurReader

// @f4 0x14148bf10  VC/deque:626
namespace ns_std_Deque_iterator_operator_dec_Reader {
struct Object
{
    Object& std_Deque_iterator_operator_dec_Reader();

    uint8_t unk00[0x10];
    uint64_t count; // 0x10
};

// Decrements the count and returns the object.
Object& Object::std_Deque_iterator_operator_dec_Reader()
{
    --count;
    return *this;
}
}   // namespace ns_std_Deque_iterator_operator_dec_Reader

// @f4 0x14148bf20  VC/xtree:283
void std_Tree_unchecked_const_iterator_operator_dec_Json(void* apThis);

void* std_Tree_const_iterator_operator_dec_Json(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_Json(apThis);
	return apThis;
}

// @f4 0x14148bf40  VC/xtree:283
void std_Tree_unchecked_const_iterator_operator_dec_basic_string_char_traits(void* apThis);

void* std_Tree_const_iterator_operator_dec_basic_string_char_traits(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_basic_string_char_traits(apThis);
	return apThis;
}

// @f4 0x14148bf60  VC/xtree:424
void std_Tree_unchecked_const_iterator_operator_dec_Json(void* apThis);

void* std_Tree_iterator_operator_dec_Json(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_Json(apThis);
	return apThis;
}

// @f4 0x14148bf80  VC/xtree:84
namespace ns_std_Tree_unchecked_const_iterator_operator_dec_Json {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator {
    TreeNode* ptr;

    TreeIterator& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator& TreeIterator::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace ns_std_Tree_unchecked_const_iterator_operator_dec_Json

// @f4 0x14148c000  VC/xtree:84
namespace ns_std_Tree_unchecked_const_iterator_operator_dec_basic_string_char_traits {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator {
    TreeNode* ptr;

    TreeIterator& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator& TreeIterator::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace ns_std_Tree_unchecked_const_iterator_operator_dec_basic_string_char_traits

// @f4 0x14148c080  VC/deque:451
namespace ns_std_Deque_const_iterator_operator_sub_OurReader {
// std_Deque_const_iterator_operator_sub_OurReader: distance between two records, from the 64-bit value each stores at 0x10.
// src: reasoned - the function reads the second record's value, then the first record's,
// and returns the difference.
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    volatile unsigned __int64 value10;
};

unsigned __int64 std_Deque_const_iterator_operator_sub_OurReader(const Record* left, const Record* _Right)
{
    unsigned __int64 rightValue = _Right->value10;
    unsigned __int64 leftValue = left->value10;
    return leftValue - rightValue;
}
}   // namespace ns_std_Deque_const_iterator_operator_sub_OurReader

// @f4 0x14148c090  VC/deque:451
namespace ns_std_Deque_const_iterator_operator_sub_Reader {
// std_Deque_const_iterator_operator_sub_Reader: distance between two records, from the 64-bit value each stores at 0x10.
// src: reasoned - the function reads the second record's value, then the first record's,
// and returns the difference.
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    volatile unsigned __int64 value10;
};

unsigned __int64 std_Deque_const_iterator_operator_sub_Reader(const Record* left, const Record* _Right)
{
    unsigned __int64 rightValue = _Right->value10;
    unsigned __int64 leftValue = left->value10;
    return leftValue - rightValue;
}
}   // namespace ns_std_Deque_const_iterator_operator_sub_Reader

// @f4 0x14148c170  VC/deque:645
namespace ns_std_Deque_iterator_operator_add_OurReader {
extern "C" void* imp_0_Lockit_std_QEAA_H_Z_address;
extern "C" void* imp_1_Lockit_std_QEAA_XZ_address;

struct Node {
    Node* unk00;
    Node* unk08;
};

struct Cls {
    Node* unk00;
    uint8_t unk08[8];
    uint64_t unk10;
};

struct Out {
    Node* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Out* std_Deque_iterator_operator_add_OurReader(Cls* self, Out* out, uint64_t _Off)
{
    Node* node = self->unk00;
    Node* found = nullptr;
    if (node != nullptr) {
        Node* inner = node->unk00;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(char*, int)>(imp_0_Lockit_std_QEAA_H_Z_address)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(char*)>(imp_1_Lockit_std_QEAA_XZ_address)(lockit);
        } else {
            found = inner->unk00;
        }
    }
    uint64_t base = self->unk10 + _Off;
    out->unk00 = nullptr;
    out->unk08 = 0;
    if (found != nullptr) {
        Node* inner2 = found->unk00;
        if (inner2 == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(char*, int)>(imp_0_Lockit_std_QEAA_H_Z_address)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(char*)>(imp_1_Lockit_std_QEAA_XZ_address)(lockit);
        } else {
            out->unk00 = inner2->unk00;
        }
    }
    out->unk10 = base;
    return out;
}
}   // namespace ns_std_Deque_iterator_operator_add_OurReader

// @f4 0x14148c220  VC/deque:645
namespace ns_std_Deque_iterator_operator_add_Reader {
extern "C" void* imp_0_Lockit_std_QEAA_H_Z_address;
extern "C" void* imp_1_Lockit_std_QEAA_XZ_address;

struct Node {
    Node* unk00;
    Node* unk08;
};

struct Cls {
    Node* unk00;
    uint8_t unk08[8];
    uint64_t unk10;
};

struct Out {
    Node* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Out* std_Deque_iterator_operator_add_Reader(Cls* self, Out* out, uint64_t _Off)
{
    Node* node = self->unk00;
    Node* found = nullptr;
    if (node != nullptr) {
        Node* inner = node->unk00;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(char*, int)>(imp_0_Lockit_std_QEAA_H_Z_address)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(char*)>(imp_1_Lockit_std_QEAA_XZ_address)(lockit);
        } else {
            found = inner->unk00;
        }
    }
    uint64_t base = self->unk10 + _Off;
    out->unk00 = nullptr;
    out->unk08 = 0;
    if (found != nullptr) {
        Node* inner2 = found->unk00;
        if (inner2 == nullptr) {
            char lockit[8];
            reinterpret_cast<void(__fastcall*)(char*, int)>(imp_0_Lockit_std_QEAA_H_Z_address)(lockit, 3);
            reinterpret_cast<void(__fastcall*)(char*)>(imp_1_Lockit_std_QEAA_XZ_address)(lockit);
        } else {
            out->unk00 = inner2->unk00;
        }
    }
    out->unk10 = base;
    return out;
}
}   // namespace ns_std_Deque_iterator_operator_add_Reader

// @f4 0x14148c2e0  jsoncpp/src/lib_json/jsoncpp.cpp:2658
namespace ns_Json_Value_CZString_operator_lt {
struct StringKey
{
    const char* data;       // 0x00
    uint32_t pad08;
    uint32_t lengthAndFlags;
};

struct StringKey2
{
    const char* data;       // 0x00
    uint32_t lengthAndFlags;    // 0x08
};

template <class T>
static const T& Min(const T& a, const T& b)
{
    return b < a ? b : a;
}

bool Json_Value_CZString_operator_lt(const StringKey2* lhs, const StringKey2* other)
{
    if (!lhs->data)
        return lhs->lengthAndFlags < other->lengthAndFlags;
    uint32_t this_len = lhs->lengthAndFlags >> 2;
    uint32_t b = other->lengthAndFlags >> 2;
    int cmp = memcmp(lhs->data, other->data, Min(this_len, b));
    if (cmp < 0)
        return true;
    if (cmp > 0)
        return false;
    return this_len < b;
}
}   // namespace ns_Json_Value_CZString_operator_lt

// @f4 0x14148c380  jsoncpp/src/lib_json/jsoncpp.cpp:2887
namespace ns_Json_Value_operator_lt {
// src: PC_PDB_2019 0x14148c380
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::operator<)

extern wchar_t str_src_lib_json_jsoncpp_cpp[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;
    bool operator==(const CZString& other) const;
    unsigned int index() const { return index_; }
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  unsigned int size() const;
  bool operator==(const Value& other) const;
  bool operator<(const Value& other) const;
private:
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
extern wchar_t str_false_2[];
inline static void decodePrefixedString(bool isPrefixed, char const* prefixed, unsigned* length, char const** value) {
  if (!isPrefixed) {
    *length = unsigned(strlen(prefixed));
    *value = prefixed;
  } else {
    *length = *reinterpret_cast<unsigned const*>(prefixed);
    *value = prefixed + sizeof(unsigned);
  }
}
bool Value::operator<(const Value& other) const {
  int typeDelta = type_ - other.type_;
  if (typeDelta)
    return typeDelta < 0 ? true : false;
  switch (type_) {
  case nullValue:
    return false;
  case intValue:
    return value_.int_ < other.value_.int_;
  case uintValue:
    return value_.uint_ < other.value_.uint_;
  case realValue:
    return value_.real_ < other.value_.real_;
  case booleanValue:
    return value_.bool_ < other.value_.bool_;
  case stringValue:
  {
    if ((value_.string_ == 0) || (other.value_.string_ == 0)) {
      if (other.value_.string_) return true;
      else return false;
    }
    unsigned this_len;
    unsigned other_len;
    char const* this_str;
    char const* other_str;
    decodePrefixedString(this->allocated_, this->value_.string_, &this_len, &this_str);
    decodePrefixedString(other.allocated_, other.value_.string_, &other_len, &other_str);
    unsigned min_len = std::min(this_len, other_len);
    int comp = memcmp(this_str, other_str, min_len);
    if (comp < 0) return true;
    if (comp > 0) return false;
    return (this_len < other_len);
  }
  case arrayValue:
  case objectValue: {
    int delta = int(value_.map_->size() - other.value_.map_->size());
    if (delta)
      return delta < 0;
    return (*value_.map_) < (*other.value_.map_);
  }
  default:
    if (!(false)) imp_wassert(str_false_2, str_src_lib_json_jsoncpp_cpp, 2928);
  }
  return false;
}
}
}   // namespace ns_Json_Value_operator_lt

// @f4 0x14148c550  jsoncpp/src/lib_json/jsoncpp.cpp:2933
namespace ns_Json_Value_operator_le {
uint8_t Json_Value_operator_lt(void*, void*);

bool Json_Value_operator_le(void* object, void* other)
{
    return Json_Value_operator_lt(other, object) == 0;
}
}   // namespace ns_Json_Value_operator_le

// @f4 0x14148c580  jsoncpp/src/lib_json/jsoncpp.cpp:2935
unsigned char Json_Value_operator_lt();

bool Json_Value_operator_ge()
{
    unsigned char result = Json_Value_operator_lt();
    return result == 0;
}

// @f4 0x14148c5a0  VC/xstddef:179
int std_basic_string_char_std_char_traits_char_std_allocator_char_compare_basic_string(void* a, void* b);

// src: reasoned; true when std_basic_string_char_std_char_traits_char_std_allocator_char_compare_basic_string on the last two arguments is negative (a less-than functor). Name unknown.
bool std_less_operator_call_char(void* unused, void* a, void* b)
{
    return std_basic_string_char_std_char_traits_char_std_allocator_char_compare_basic_string(a, b) < 0;
}

// @f4 0x14148c6d4
void std_basic_ostringstream_scalar_deleting_dtor(void* p);

void std_basic_ostringstream_vector_deleting_dtor(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    std_basic_ostringstream_scalar_deleting_dtor((uint8_t*)p - offset);
}

// @f4 0x14148c6e0
namespace ns_Json_Value_CommentInfo_vector_deleting_dtor {
// src: reasoned name from the owned buffer released during destruction
struct AlignedBuffer {
    void* data;
};

// src: reasoned name from the element count before an array allocation
struct ArrayAllocationHeader {
    size_t elementCount;
};

void FreeDefaultAlignedAllocation(void* allocation);
void operator_delete_array(void* allocation);
void Json_Value_CommentInfo_dtor(AlignedBuffer* buffer);
void eh_vector_destructor_iterator(AlignedBuffer* buffers, size_t stride, unsigned int count,
                  void (*destroy)(AlignedBuffer*));

// src: reasoned name from the scalar and array deletion flags
void* DeleteAlignedBuffer(AlignedBuffer* buffer, unsigned int flags)
{
    const unsigned int freeStorage = 1;
    const unsigned int destroyArray = 2;

    if (flags & destroyArray) {
        ArrayAllocationHeader* header = reinterpret_cast<ArrayAllocationHeader*>(buffer) - 1;
        eh_vector_destructor_iterator(buffer, sizeof(*buffer), static_cast<unsigned int>(header->elementCount),
                      Json_Value_CommentInfo_dtor);
        if (flags & freeStorage) {
            operator_delete_array(header);
        }
        return header;
    }

    if (buffer->data) {
        free(buffer->data);
    }
    if (flags & freeStorage) {
        FreeDefaultAlignedAllocation(buffer);
    }
    return buffer;
}
}   // namespace ns_Json_Value_CommentInfo_vector_deleting_dtor

// @f4 0x14148c760
namespace ns_std_basic_ostringstream_scalar_deleting_dtor {
struct OutputStreamState {
    void* dispatch;
};

struct StringOutputStream {
    const int32_t* virtualBaseOffsets;
    std::aligned_storage<0x80, 8>::type streamBuffer;
    OutputStreamState ioState;
};

extern void std_basic_ostringstream_vbase_destructor(StringOutputStream* stream);
extern void operator_delete_BGSAIWorldLocation(void* memory);

StringOutputStream* std_basic_ostringstream_scalar_deleting_dtor(OutputStreamState* state, uint32_t deletionFlags) {
    StringOutputStream* stream = reinterpret_cast<StringOutputStream*>(
        reinterpret_cast<char*>(state) - offsetof(StringOutputStream, ioState));
    std_basic_ostringstream_vbase_destructor(stream);
    if (deletionFlags & 1)
        operator_delete_BGSAIWorldLocation(stream);
    return stream;
}
}   // namespace ns_std_basic_ostringstream_scalar_deleting_dtor

// @f4 0x14148c7a0
namespace ns_std_basic_string_scalar_deleting_dtor_char {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    uint8_t unk00[0x10];
    uint64_t size;
    uint64_t capacity;
};

extern "C" Cls* std_basic_string_scalar_deleting_dtor_char(Cls* self, uint32_t flags)
{
    if (self->capacity >= 0x10) {
        operator_delete_BGSAIWorldLocation(*reinterpret_cast<void**>(self));
    }
    self->capacity = 0xF;
    self->size = 0;
    *reinterpret_cast<uint8_t*>(self) = 0;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_std_basic_string_scalar_deleting_dtor_char

// @f4 0x14148c7f0
namespace ns_std_map_scalar_deleting_dtor {
void std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(uint64_t, uint64_t, uint64_t, uint64_t);
void operator_delete_BGSAIWorldLocation(uint64_t);

uint64_t * std_map_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)

{

  uint8_t auStackX_8 [8];

  std_Tree_erase_Tmap_traits_Json_Value_jsoncpp((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(*(uint64_t *)*argument1),(uint64_t)((uint64_t *)*argument1));

  operator_delete_BGSAIWorldLocation((uint64_t)(*argument1));

  if ((argument2 & 1) != 0) {

    operator_delete_BGSAIWorldLocation((uint64_t)(argument1));

  }

  return argument1;

}
}   // namespace ns_std_map_scalar_deleting_dtor

// @f4 0x14148c840
namespace ns_std_pair_Json_Value_CZString_Json_Value_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void __cdecl free(void*);
void FreeDefaultAlignedAllocation(void*);

namespace Json
{
class Value
{
public:
    ~Value() throw(...);
    class CZString
    {
    public:
        char const* cstr_;
        unsigned int index_;
        ~CZString() throw(...)
        {
            if (cstr_ != 0 && (index_ & 3) == 1)
                free(const_cast<char*>(cstr_));
        }
    };
};
}

struct PairObject
{
    Json::Value::CZString first_;
    Json::Value second_;
};

void* std_pair_Json_Value_CZString_Json_Value_scalar_deleting_dtor(PairObject* self, unsigned int flags)
{
    self->~PairObject();
    if ((flags & 1) != 0)
        FreeDefaultAlignedAllocation(self);
    return self;
}
}   // namespace ns_std_pair_Json_Value_CZString_Json_Value_scalar_deleting_dtor

// @f4 0x14148c8a0
void Json_BuiltStyledStreamWriter_dtor(void* object, uint32_t flags);
void FreeDefaultAlignedAllocation(void* block);

void* Json_BuiltStyledStreamWriter_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Json_BuiltStyledStreamWriter_dtor(object, flags);
    if (flags & 1)
        FreeDefaultAlignedAllocation(object);
    return object;
}

// @f4 0x14148c8d0
namespace ns_Json_CharReader_scalar_deleting_dtor {
// Json::CharReader's scalar deleting destructor re-installs the vftable and,
// when the deleting flag is set, releases the object through the game's
// aligned allocator.
// src: RTTI

void operator_delete_BGSAIWorldLocation(void* p);

namespace Json {

class CharReader {
public:
    virtual ~CharReader() {}

    static void operator delete(void* p) { operator_delete_BGSAIWorldLocation(p); }
};

}  // namespace Json

Json::CharReader g_reader;
}   // namespace ns_Json_CharReader_scalar_deleting_dtor

// @f4 0x14148c960
namespace ns_Json_OurReader_ErrorInfo_scalar_deleting_dtor {
// The allocating counterpart is not used by this function; its name here is a stand-in.
void* AllocateDefaultAligned(size_t size);
// src: shared symbol map
void FreeDefaultAlignedAllocation(void* block);

// Standard-library allocator over the engine's default aligned heap.
template <class Type>
class DefaultAlignedAllocator {
public:
    typedef Type value_type;
    typedef Type* pointer;
    typedef const Type* const_pointer;
    typedef Type& reference;
    typedef const Type& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class Other>
    struct rebind {
        typedef DefaultAlignedAllocator<Other> other;
    };

    DefaultAlignedAllocator() {}
    template <class Other>
    DefaultAlignedAllocator(const DefaultAlignedAllocator<Other>&) {}

    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    pointer allocate(size_type count) { return static_cast<pointer>(AllocateDefaultAligned(count * sizeof(Type))); }
    void deallocate(pointer block, size_type) { FreeDefaultAlignedAllocation(block); }
    void construct(pointer place, const Type& value) { new (place) Type(value); }
    void destroy(pointer place) { place->~Type(); }
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(Type); }
};

typedef std::basic_string<char, std::char_traits<char>, DefaultAlignedAllocator<char> > AlignedString;

// A record holding a string after 0x18 bytes of plain data.
struct ErrorInfo {
    ErrorInfo* Json_OurReader_ErrorInfo_scalar_deleting_dtor(uint32_t flags);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    AlignedString name;
};

// Destroys the record and, when bit 0 of `flags` is set, frees its memory; returns the record's address.
ErrorInfo* ErrorInfo::Json_OurReader_ErrorInfo_scalar_deleting_dtor(uint32_t flags)
{
    this->~ErrorInfo();
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace ns_Json_OurReader_ErrorInfo_scalar_deleting_dtor

// @f4 0x14148c9b0
namespace ns_Json_Exception_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void* allocation) throw();

template <class T>
struct GameAllocator : std::allocator<T>
{
    template <class U>
    struct rebind
    {
        typedef GameAllocator<U> other;
    };

    void deallocate(T* allocation, size_t) throw()
    {
        operator_delete_BGSAIWorldLocation(allocation);
    }
};

namespace Json
{
    class Exception : public std::exception
    {
    public:
        virtual ~Exception() throw() {}
        Exception* Json_Exception_scalar_deleting_dtor(uint32_t flags);

    private:
        std::basic_string<char, std::char_traits<char>, GameAllocator<char> > message;
    };

    Exception* Exception::Json_Exception_scalar_deleting_dtor(uint32_t flags)
    {
        this->Exception::~Exception();
        if ((flags & 1) != 0)
            operator_delete_BGSAIWorldLocation(this);
        return this;
    }
}
}   // namespace ns_Json_Exception_scalar_deleting_dtor

// @f4 0x14148ca20
namespace ns_Json_CharReader_Factory_scalar_deleting_dtor {
extern const void* const Json_CharReader_Factory_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI JsonCharReaderFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonCharReaderFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = Json_CharReader_Factory_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_Json_CharReader_Factory_scalar_deleting_dtor

// @f4 0x14148ca50
extern const void* const Json_StreamWriter_Factory_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI JsonStreamWriterFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonStreamWriterFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = Json_StreamWriter_Factory_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}

// @f4 0x14148caf0
namespace ns_Json_OurCharReader_scalar_deleting_dtor {
extern "C" void Json_OurReader_dtor(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* Json_CharReader_vftable;

struct OurCharReader {
    void* vtable;
    uint64_t unk08;
    uint64_t reader__nodes__c__Myproxy;
};

extern "C" OurCharReader* Json_OurCharReader_scalar_deleting_dtor(OurCharReader* self, uint32_t flags)
{
    Json_OurReader_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    self->vtable = &Json_CharReader_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Json_OurCharReader_scalar_deleting_dtor

// @f4 0x14148cb30
namespace ns_Json_PathArgument_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* memory);

// Narrow string with a 16-byte small buffer (std::string layout).
struct PathArgument
{
    union
    {
        char buffer[16];
        char* pointer;
    };
    size_t size;      // 0x10
    size_t capacity;  // 0x18

    ~PathArgument()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(pointer);
        capacity = 15;
        size = 0;
        buffer[0] = 0;
    }

    PathArgument* Json_PathArgument_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: releases the heap buffer, then frees the string when asked to.
PathArgument* PathArgument::Json_PathArgument_scalar_deleting_dtor(uint32_t flags)
{
    this->~PathArgument();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace ns_Json_PathArgument_scalar_deleting_dtor

// @f4 0x14148cb80
namespace ns_Json_RuntimeError_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void* memory) throw();

template <class Character>
struct MessageAllocator : std::allocator<Character>
{
    template <class Other>
    struct rebind { typedef MessageAllocator<Other> other; };

    void deallocate(Character* memory, size_t) throw()
    {
        operator_delete_BGSAIWorldLocation(memory);
    }
};

namespace Json
{
class Exception : public std::exception
{
public:
    ~Exception() throw();
    Exception* Json_RuntimeError_scalar_deleting_dtor(uint32_t flags);

private:
    std::basic_string<char, std::char_traits<char>, MessageAllocator<char> > message;
};

__forceinline Exception::~Exception() throw()
{

}

Exception* Exception::Json_RuntimeError_scalar_deleting_dtor(uint32_t flags)
{
    this->Exception::~Exception();
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(this);
    return this;
}
}
}   // namespace ns_Json_RuntimeError_scalar_deleting_dtor

// @f4 0x14148cbf0
namespace ns_Json_StreamWriter_scalar_deleting_dtor {
extern const void* const Json_StreamWriter_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI JsonStreamWriter; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonStreamWriter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = Json_StreamWriter_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_Json_StreamWriter_scalar_deleting_dtor

// @f4 0x14148cc80
namespace ns_Json_OurReader_StructuredError_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct StructuredError {
    uint8_t unk00[0x10];
    char buf10;
    uint8_t unk11[0xf];
    uint64_t size20;
    uint64_t cap28;
};

extern "C" StructuredError* Json_OurReader_StructuredError_scalar_deleting_dtor(StructuredError* self, uint32_t flags)
{
    if (self->cap28 >= 0x10) {
        operator_delete_BGSAIWorldLocation(*reinterpret_cast<void**>(&self->buf10));
    }
    self->cap28 = 0xF;
    self->size20 = 0;
    self->buf10 = 0;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Json_OurReader_StructuredError_scalar_deleting_dtor

// @f4 0x14148ccd0
namespace ns_Json_Reader_StructuredError_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct StructuredError {
    uint8_t unk00[0x10];
    char buf10;
    uint8_t unk11[0xf];
    uint64_t size20;
    uint64_t cap28;
};

extern "C" StructuredError* Json_Reader_StructuredError_scalar_deleting_dtor(StructuredError* self, uint32_t flags)
{
    if (self->cap28 >= 0x10) {
        operator_delete_BGSAIWorldLocation(*reinterpret_cast<void**>(&self->buf10));
    }
    self->cap28 = 0xF;
    self->size20 = 0;
    self->buf10 = 0;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Json_Reader_StructuredError_scalar_deleting_dtor

// @f4 0x14148cd20
void Json_StyledWriter_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Json_StyledWriter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Json_StyledWriter_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x14148cd50
namespace ns_Json_Writer_scalar_deleting_dtor {
extern const void* const Json_Writer_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI JsonWriter; REASONED destroys the object and conditionally releases its storage.
void* DeleteJsonWriter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = Json_Writer_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_Json_Writer_scalar_deleting_dtor

// @f4 0x14148cd80  jsoncpp/src/lib_json/jsoncpp.cpp:3599
extern "C" __declspec(dllimport) double __cdecl modf(double value, double* integer);

// src: CRT import (modf); true when the value has no fractional part. Name unknown.
bool Json_IsIntegral(double value)
{
    double integer;
    return modf(value, &integer) == 0.0;
}

// @f4 0x14148cdb0  VC/xutility:145
namespace ns_std_Iterator_base12_Adopt {
extern "C" __declspec(dllimport) void __stdcall imp_0_Lockit_std_QEAA_H_Z(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall imp_1_Lockit_std_QEAA_XZ(void* lock);

extern "C" void std_Iterator_base12_Adopt(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        imp_0_Lockit_std_QEAA_H_Z(lock, 3);
        imp_1_Lockit_std_QEAA_XZ(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace ns_std_Iterator_base12_Adopt

// @f4 0x14148cdf0  VC/deque:897
namespace ns_std_Deque_alloc_Alloc_proxy_Value {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();

    template <class T> class allocator {};
    template <class T, class A> struct _Deque_base_types {};
    template <class T> struct _Deque_simple_types {};

    struct _Container_base12;
    struct _Iterator_base12;

    struct _Container_proxy
    {
        _Container_proxy() : _Mycont(0), _Myfirstiter(0) {}

        const _Container_base12* _Mycont;
        _Iterator_base12* _Myfirstiter;
    };

    struct _Container_base12
    {
        _Container_proxy* _Myproxy;
    };

    template <class _Ty> inline
    _Ty* _Allocate(size_t _Count, _Ty*)
    {
        void* _Ptr = 0;

        if (_Count == 0)
            ;
        else if (((size_t)(-1) / sizeof(_Ty) < _Count)
            || (_Ptr = ::operator new(_Count * sizeof(_Ty))) == 0)
            _Xbad_alloc();

        return ((_Ty*)_Ptr);
    }

    template <class _Ty> inline
    void _Construct(_Ty* _Ptr, _Ty&& _Val)
    {
        ::new ((void*)_Ptr) _Ty(static_cast<_Ty&&>(_Val));
    }

    template <class T>
    class _Deque_val : public _Container_base12
    {
    };

    template <int Cat, class Types>
    class _Deque_alloc;
}

namespace Json { class OurReader { public: class ErrorInfo; }; }

namespace std
{
    template <>
    class _Deque_alloc<0, _Deque_base_types<Json::OurReader::ErrorInfo, allocator<Json::OurReader::ErrorInfo> > >
        : public _Deque_val<_Deque_simple_types<Json::OurReader::ErrorInfo> >
    {
    public:
        void _Alloc_proxy();
    };

    // src: PC_PDB_2019 0x14148cdf0
    void _Deque_alloc<0, _Deque_base_types<Json::OurReader::ErrorInfo, allocator<Json::OurReader::ErrorInfo> > >::_Alloc_proxy()
    {
        this->_Myproxy = _Allocate(1, (_Container_proxy*)0);
        _Construct(this->_Myproxy, _Container_proxy());
        this->_Myproxy->_Mycont = this;
    }
}
}   // namespace ns_std_Deque_alloc_Alloc_proxy_Value

// @f4 0x14148ce30  VC/deque:897
namespace ns_std_Deque_alloc_Alloc_proxy_OurReader {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)


namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();

    template <class T> class allocator {};
    template <class T, class A> struct _Deque_base_types {};
    template <class T> struct _Deque_simple_types {};

    struct _Container_base12;
    struct _Iterator_base12;

    struct _Container_proxy
    {
        _Container_proxy() : _Mycont(0), _Myfirstiter(0) {}

        const _Container_base12* _Mycont;
        _Iterator_base12* _Myfirstiter;
    };

    struct _Container_base12
    {
        _Container_proxy* _Myproxy;
    };

    template <class _Ty> inline
    _Ty* _Allocate(size_t _Count, _Ty*)
    {
        void* _Ptr = 0;

        if (_Count == 0)
            ;
        else if (((size_t)(-1) / sizeof(_Ty) < _Count)
            || (_Ptr = ::operator new(_Count * sizeof(_Ty))) == 0)
            _Xbad_alloc();

        return ((_Ty*)_Ptr);
    }

    template <class _Ty> inline
    void _Construct(_Ty* _Ptr, _Ty&& _Val)
    {
        ::new ((void*)_Ptr) _Ty(static_cast<_Ty&&>(_Val));
    }

    template <class T>
    class _Deque_val : public _Container_base12
    {
    };

    template <int Cat, class Types>
    class _Deque_alloc;
}

namespace Json { class OurReader { public: class ErrorInfo; }; }

namespace std
{
    template <>
    class _Deque_alloc<0, _Deque_base_types<Json::OurReader::ErrorInfo, allocator<Json::OurReader::ErrorInfo> > >
        : public _Deque_val<_Deque_simple_types<Json::OurReader::ErrorInfo> >
    {
    public:
        void Alloc_proxy();
    };

    // src: PC_PDB_2019 0x14148ce30
    void _Deque_alloc<0, _Deque_base_types<Json::OurReader::ErrorInfo, allocator<Json::OurReader::ErrorInfo> > >::Alloc_proxy()
    {
        this->_Myproxy = _Allocate(1, (_Container_proxy*)0);
        _Construct(this->_Myproxy, _Container_proxy());
        this->_Myproxy->_Mycont = this;
    }
}
}   // namespace ns_std_Deque_alloc_Alloc_proxy_OurReader

// @f4 0x14148d120  VC/vector:1478
namespace ns_std_vector_Destroy_OurReader {
void FreeDefaultAlignedAllocation(void* memory);

// The game's std::string layout (VS2012): small buffer or heap pointer, size, reserved.
struct GameString {
    ~GameString() {
        if (reserved >= 16) {
            FreeDefaultAlignedAllocation(pointer);
        }
        reserved = 15;
        size = 0;
        buffer[0] = 0;
    }

    union {
        char buffer[16];
        char* pointer;
    };
    size_t size;
    size_t reserved;
};

struct StructuredError {
    uint64_t unk00;
    uint64_t unk08;
    GameString name;
};

struct SettingAllocator {
};

// Destroys the settings in [first, last).
void std_vector_Destroy_OurReader(SettingAllocator* allocator, StructuredError* _First, StructuredError* _Last) {
    for (; _First != _Last; ++_First) {
        _First->~StructuredError();
    }
}
}   // namespace ns_std_vector_Destroy_OurReader

// @f4 0x14148d180  VC/vector:1478
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);

void std_vector_Destroy_Reader(uint64_t self, uint64_t _First, uint64_t _Last)
{
    if (_First == _Last) {
        return;
    } else {
        uint64_t loopValue1 = _First + 0x28;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1);
            if (!(value321 < 16)) {
                const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1 - 0x18);
                operator_delete_BGSAIWorldLocation(value381);
            }
            *reinterpret_cast<uint64_t*>(loopValue1) = 15;
            *reinterpret_cast<uint64_t*>(loopValue1 - 0x8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint8_t*>(loopValue1 - 0x18) = static_cast<uint8_t>(0);
            loopValue1 = (loopValue1 + 0x30);
            if (loopValue1 - 0x28 != _Last) {
                continue;
            } else {
                return;
            }
        }
    }
}

// @f4 0x14148d1e0  VC/vector:1478
namespace ns_std_vector_Destroy_basic_string {
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);

void std_vector_Destroy_basic_string(uint64_t self, uint64_t _First, uint64_t _Last)
{
    if (_First == _Last) {
        return;
    } else {
        uint64_t loopValue1 = _First;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x18);
            if (!(value321 < 16)) {
                const uint64_t value391 = *reinterpret_cast<const uint64_t*>(loopValue1);
                operator_delete_BGSAIWorldLocation(value391);
            }
            *reinterpret_cast<uint64_t*>(loopValue1 + 0x18) = 15;
            *reinterpret_cast<uint64_t*>(loopValue1 + 0x10) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint8_t*>(loopValue1) = static_cast<uint8_t>(0);
            loopValue1 = (loopValue1 + 0x20);
            if (loopValue1 != _Last) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace ns_std_vector_Destroy_basic_string

// @f4 0x14148d240  VC/vector:1478
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Destroy {
void FreeDefaultAlignedAllocation(void* p);

struct PathArgument
{
    union { char buf[16]; char* ptr; };
    uint64_t size;      // 0x10
    uint64_t capacity;  // 0x18
    uint64_t extra;     // 0x20
};

void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Destroy(void* self, PathArgument* _First, PathArgument* _Last)
{
    for (; _First != _Last; ++_First)
    {
        if (_First->capacity >= 0x10)
            FreeDefaultAlignedAllocation(_First->ptr);
        _First->capacity = 0xf;
        _First->size = 0;
        _First->buf[0] = 0;
    }
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Destroy

// @f4 0x14148d510  VC/xtree:2060
namespace ns_std_Tree_Erase_Tset_traits_basic_string {
// Frees a block through the default aligned allocator.  src: traced callee
extern "C" void operator_delete_BGSAIWorldLocation(void* block);

// One node of the recursively linked string list.  src: reasoned name
struct Node {
    Node* next;            // 0x00
    uint8_t pad08[0x08];   // 0x08
    Node* child;           // 0x10
    uint8_t pad18;         // 0x18
    uint8_t stop;          // 0x19
    uint8_t pad1a[0x06];   // 0x1a
    union {
        char buffer[0x10];  // 0x20
        char* heap;         // 0x20
    };
    uint64_t size;          // 0x30
    uint64_t capacity;      // 0x38
};

// Frees the child list, then the node and its string buffer, walking the
// sibling chain until the stop marker.  src: reasoned name
extern "C" void std_Tree_Erase_Tset_traits_basic_string(void* context, Node* _Rootnode)
{
    Node* victim = _Rootnode;
    Node* current = victim;
    while (victim->stop == 0) {
        std_Tree_Erase_Tset_traits_basic_string(context, current->child);
        current = current->next;

        if (victim->capacity >= 0x10)
            operator_delete_BGSAIWorldLocation(victim->heap);

        victim->capacity = 0xf;
        victim->size = 0;
        victim->buffer[0] = 0;
        operator_delete_BGSAIWorldLocation(victim);

        victim = current;
    }
}
}   // namespace ns_std_Tree_Erase_Tset_traits_basic_string

// @f4 0x14148d5a0  VC/deque:906
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* param);
}

void std_Deque_alloc_Free_proxy(void** param) {
    void* ptr = param[0];
    operator_delete_BGSAIWorldLocation(ptr);
    param[0] = nullptr;
}

// @f4 0x14148d710  VC/vector:1484
namespace ns_std_vector_Grow_to_OurReader {
// src: reasoned name — growth helper with an overflow guard.
struct GrowthArray
{
    int64_t beginOffset;
    int64_t pad;
    int64_t endOffset;
};

uint64_t std_vector_Grow_to_OurReader(const GrowthArray* a, uint64_t _Count)
{
    uint64_t count = (uint64_t)((a->endOffset - a->beginOffset) / 48);
    uint64_t half = count / 2;
    if (((uint64_t)1 << 60) / 3 - half < count)
        count = 0;
    else
        count += half;
    if (count < _Count) count = _Count;
    return count;
}
}   // namespace ns_std_vector_Grow_to_OurReader

// @f4 0x14148d770  VC/vector:1484
namespace ns_std_vector_Grow_to_Reader {
struct Elem { uint64_t a, b, c, d, e, f; };
struct Vec {
    Elem* first;
    Elem* last;
    Elem* endCap;
    size_t GrowTo(size_t count) const;
};
size_t Vec::GrowTo(size_t _Count) const {
    size_t cap = (size_t)(endCap - first);
    size_t maxSz = 0x555555555555555ULL;
    cap = (maxSz - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
    if (cap < _Count) {
        cap = _Count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_Reader

// @f4 0x14148d7d0  VC/vector:1484
namespace ns_std_vector_Grow_to_basic_string {
struct Elem { char m_a[0x20]; };
struct Self { Elem* m_p0; char pad008[0x08]; Elem* m_p10; };

size_t std_vector_Grow_to_basic_string(Self* self, size_t _Count)
{
    size_t size = self->m_p10 - self->m_p0;
    size_t half = size / 2;
    if (0x7ffffffffffffff - half < size)
        size = 0;
    else
        size += half;
    return size < _Count ? _Count : size;
}
}   // namespace ns_std_vector_Grow_to_basic_string

// @f4 0x14148d810  VC/vector:1484
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Grow_to {
size_t std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Grow_to(const uint8_t* const* vec, size_t _Count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 40);
    const size_t maxSize = 0x666666666666666ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < _Count) {
        cap = _Count;
    }
    return cap;
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Grow_to

// @f4 0x14148de90  VC/xtree:2091
namespace ns_std_Tree_Lbound_Tmap_traits {
struct CZString
{
    const char* data;       // 0x00
    uint32_t lengthAndFlags;    // 0x08
};

struct TreeNode
{
    TreeNode* left;       // 0x00
    TreeNode* parent;     // 0x08
    TreeNode* right;      // 0x10
    char color;                     // 0x18
    char isNil;                     // 0x19
    char pad1a[6];
    CZString key;        // 0x20
};

struct Tree
{
    TreeNode* head;
};

template <class T>
static const T& Min(const T& a, const T& b)
{
    return b < a ? b : a;
}

static bool Less(const CZString* lhs, const CZString* rhs)
{
    if (!lhs->data)
        return lhs->lengthAndFlags < rhs->lengthAndFlags;
    uint32_t a = lhs->lengthAndFlags >> 2;
    uint32_t b = rhs->lengthAndFlags >> 2;
    int cmp = memcmp(lhs->data, rhs->data, Min(a, b));
    if (cmp < 0)
        return true;
    if (cmp > 0)
        return false;
    return a < b;
}

TreeNode* std_Tree_Lbound_Tmap_traits(Tree* tree, const CZString* _Keyval)
{
    TreeNode* result = tree->head;
    TreeNode* node = result->parent;
    while (!node->isNil)
    {
        if (Less(&node->key, _Keyval))
            node = node->right;
        else
        {
            result = node;
            node = node->left;
        }
    }
    return result;
}
}   // namespace ns_std_Tree_Lbound_Tmap_traits

// @f4 0x14148df40  VC/xtree:2091
namespace ns_std_Tree_Lbound_char {
// A short string holds its characters inline; a long one points to them.
struct StringKey {
    union {
        const char* data;
        char inlineData[16];
    };
    size_t length;
    size_t capacity;
};

struct KeyNode {
    KeyNode* branch0;
    KeyNode* initialChild;
    KeyNode* branch1;
    uint8_t color;
    uint8_t sentinel;
    uint8_t reserved[6];
    StringKey key;
};

struct KeyTreeHeader {
    KeyNode* endNode;
};

// BSTStringMapFindPredecessor: walk a string-keyed tree to the last node whose key does not exceed the search key.
// src: reasoned from the disassembly
KeyNode* BSTStringMapFindPredecessor(KeyTreeHeader* header, const StringKey* _Keyval) {
    KeyNode* found = header->endNode;
    KeyNode* node = found->initialChild;
    if (node->sentinel)
        return found;

    const size_t keyLength = _Keyval->length;
    const size_t keyCapacity = _Keyval->capacity;

    for (;;) {
        StringKey* nodeKey = &node->key;
        const char* keyText = keyCapacity >= 16 ? _Keyval->data : _Keyval->inlineData;
        const size_t nodeLength = nodeKey->length;
        const char* nodeText = nodeKey->capacity >= 16 ? nodeKey->data : nodeKey->inlineData;

        size_t common = nodeLength < keyLength ? nodeLength : keyLength;
        int cmp = (common == 0) ? 0 : memcmp(nodeText, keyText, common);
        int64_t order = cmp;
        if (order == 0) {
            if (nodeLength < keyLength)
                order = -1;
            else {
                int different = (nodeLength != keyLength);
                order = different;
            }
        }

        if ((int)order >= 0) {
            found = node;
            node = node->branch0;
        } else {
            node = node->branch1;
        }
        if (!node->sentinel)
            continue;
        break;
    }
    return found;
}
}   // namespace ns_std_Tree_Lbound_char

// @f4 0x14148e030  VC/xtree:2113
namespace ns_std_Tree_Lrotate_Json {
struct Node {
    Node* left;
    Node* parent;
    Node* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree {
    Node* root;
};

extern "C" void std_Tree_Lrotate_Json(Tree* self, Node* _Wherenode)
{
    Node* successor = _Wherenode->right;
    _Wherenode->right = successor->left;
    Node* child = successor->left;
    if (child->color == 0) {
        child->parent = _Wherenode;
    }
    successor->parent = _Wherenode->parent;
    Node* root = self->root;
    if (_Wherenode == root->parent) {
        root->parent = successor;
        successor->left = _Wherenode;
        _Wherenode->parent = successor;
        return;
    }
    Node* parent = _Wherenode->parent;
    if (_Wherenode == parent->left) {
        parent->left = successor;
        successor->left = _Wherenode;
        _Wherenode->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = _Wherenode;
    _Wherenode->parent = successor;
}
}   // namespace ns_std_Tree_Lrotate_Json

// @f4 0x14148e090  VC/xtree:2113
struct MapTreeNode {
    MapTreeNode* left;
    MapTreeNode* parent;
    MapTreeNode* right;
    char color;
    char isNil;
};

struct MapTree {
    MapTreeNode* head;
};

// Red-black tree left rotation about the given node (std::_Tree::_Lrotate shape).
void std_Tree_Lrotate_Tset_traits_basic_string(MapTree* tree, MapTreeNode* where)
{
    MapTreeNode* pivot = where->right;
    where->right = pivot->left;
    if (!pivot->left->isNil)
        pivot->left->parent = where;
    pivot->parent = where->parent;
    if (where == tree->head->parent)
        tree->head->parent = pivot;
    else if (where == where->parent->left)
        where->parent->left = pivot;
    else
        where->parent->right = pivot;
    pivot->left = where;
    where->parent = pivot;
}

// @f4 0x14148e8f0  VC/vector:1525
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Reallocate_jsoncpp(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Reserve(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Reallocate_jsoncpp(vec, cap);
    }
}

// @f4 0x14148e980  VC/vector:1525
namespace ns_std_vector_Reserve_OurReader {
// std::vector<Json::OurReader::StructuredError>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct Json_OurReader_StructuredError_Vector {
    // Json::OurReader::StructuredError: 48 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[48];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_OurReader(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_OurReader(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void Json_OurReader_StructuredError_Vector::_Reserve(size_t _Count)
{
    if (_Unused_capacity() < _Count) {
        if (max_size() - size() < _Count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_OurReader(std_vector_Grow_to_OurReader(size() + _Count));
    }
}
}   // namespace ns_std_vector_Reserve_OurReader

// @f4 0x14148ea20  VC/vector:1525
namespace ns_std_vector_Reserve_Reader {
// std::vector<Json::Reader::StructuredError>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct Json_Reader_StructuredError_Vector {
    // Json::Reader::StructuredError: 48 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[48];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_Reader(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_Reader(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void Json_Reader_StructuredError_Vector::_Reserve(size_t _Count)
{
    if (_Unused_capacity() < _Count) {
        if (max_size() - size() < _Count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_Reader(std_vector_Grow_to_Reader(size() + _Count));
    }
}
}   // namespace ns_std_vector_Reserve_Reader

// @f4 0x14148eac0  VC/vector:1525
namespace ns_std_vector_Reserve_basic_string {
extern "C" void std_vector_Reallocate_basic_string(void* vec, uint64_t newCap);

struct Elem { uint8_t bytes[32]; };

struct VectorBuffer {
    Elem* first;
    Elem* last;
    Elem* end;

    void ReserveCapacity(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void VectorBuffer::ReserveCapacity(uint64_t _Count) {
    if ((uint64_t)(end - last) < _Count) {
        if (0x7ffffffffffffffULL - (uint64_t)(last - first) < _Count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + _Count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x7ffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        std_vector_Reallocate_basic_string(this, cap);
    }
}
}   // namespace ns_std_vector_Reserve_basic_string

// @f4 0x14148eb50  VC/vector:1525
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Reserve_jsoncpp_2 {
// std::vector<Json::PathArgument>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct Json_PathArgument_Vector {
    // Json::PathArgument: 40 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[40];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Grow_to(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Reallocate_jsoncpp_2(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void Json_PathArgument_Vector::_Reserve(size_t _Count)
{
    if (_Unused_capacity() < _Count) {
        if (max_size() - size() < _Count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Reallocate_jsoncpp_2(std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Grow_to(size() + _Count));
    }
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Reserve_jsoncpp_2

// @f4 0x14148ec50  VC/xtree:2143
namespace ns_std_Tree_Rrotate_Json {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void std_Tree_Rrotate_Json(List* list, Node* _Wherenode)
{
    Node* node = _Wherenode->unknown000;
    _Wherenode->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = _Wherenode;
    node->unknown008 = _Wherenode->unknown008;
    Node* head = list->unknown000;
    if (_Wherenode == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = _Wherenode;
        _Wherenode->unknown008 = node;
        return;
    }
    if (_Wherenode == _Wherenode->unknown008->unknown010)
    {
        _Wherenode->unknown008->unknown010 = node;
        node->unknown010 = _Wherenode;
        _Wherenode->unknown008 = node;
        return;
    }
    _Wherenode->unknown008->unknown000 = node;
    node->unknown010 = _Wherenode;
    _Wherenode->unknown008 = node;
}
}   // namespace ns_std_Tree_Rrotate_Json

// @f4 0x14148ecb0  VC/xtree:2143
namespace ns_std_Tree_Rrotate_Tset_traits_basic_string {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void std_Tree_Rrotate_Tset_traits_basic_string(List* list, Node* _Wherenode)
{
    Node* node = _Wherenode->unknown000;
    _Wherenode->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = _Wherenode;
    node->unknown008 = _Wherenode->unknown008;
    Node* head = list->unknown000;
    if (_Wherenode == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = _Wherenode;
        _Wherenode->unknown008 = node;
        return;
    }
    if (_Wherenode == _Wherenode->unknown008->unknown010)
    {
        _Wherenode->unknown008->unknown010 = node;
        node->unknown010 = _Wherenode;
        _Wherenode->unknown008 = node;
        return;
    }
    _Wherenode->unknown008->unknown000 = node;
    node->unknown010 = _Wherenode;
    _Wherenode->unknown008 = node;
}
}   // namespace ns_std_Tree_Rrotate_Tset_traits_basic_string

// @f4 0x14148ed10  VC/deque:531
namespace ns_std_Deque_const_iterator_Setcont_Value {
extern "C" __declspec(dllimport) void __stdcall imp_0_Lockit_std_QEAA_H_Z(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall imp_1_Lockit_std_QEAA_XZ(void* lock);

extern "C" void std_Deque_const_iterator_Setcont_Value(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        imp_0_Lockit_std_QEAA_H_Z(lock, 3);
        imp_1_Lockit_std_QEAA_XZ(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace ns_std_Deque_const_iterator_Setcont_Value

// @f4 0x14148ed50  VC/deque:531
extern "C" __declspec(dllimport) void __stdcall imp_0_Lockit_std_QEAA_H_Z(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall imp_1_Lockit_std_QEAA_XZ(void* lock);

extern "C" void std_Deque_const_iterator_Setcont_OurReader(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        imp_0_Lockit_std_QEAA_H_Z(lock, 3);
        imp_1_Lockit_std_QEAA_XZ(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}

// @f4 0x14148ed90  VC/deque:531
namespace ns_std_Deque_const_iterator_Setcont_Reader {
extern "C" __declspec(dllimport) void __stdcall imp_0_Lockit_std_QEAA_H_Z(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall imp_1_Lockit_std_QEAA_XZ(void* lock);

extern "C" void std_Deque_const_iterator_Setcont_Reader(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        imp_0_Lockit_std_QEAA_H_Z(lock, 3);
        imp_1_Lockit_std_QEAA_XZ(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace ns_std_Deque_const_iterator_Setcont_Reader

// @f4 0x14148edd0  VC/xtree:2215
namespace ns_std_Tree_Tidy_Json {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node {
    Node* next;  // 00
};

struct List {
    Node* head;  // 00
};

void std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(List* list, void** result, Node* first, Node* last);

// src: reasoned; std_Tree_erase_Tmap_traits_Json_Value_jsoncpp over [head->next, head) into a discarded result (like clear() via erase(begin, end)). Name unknown.
void std_Tree_Tidy_Json(List* list)
{
    void* result;
    std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(list, &result, list->head->next, list->head);
}
}   // namespace ns_std_Tree_Tidy_Json

// @f4 0x14148edf0  VC/xtree:2215
namespace ns_std_Tree_Tidy_Tset_traits_basic_string {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node {
    Node* next;  // 00
};

struct List {
    Node* head;  // 00
};

void std_Tree_erase_Tset_traits_basic_string_char_jsoncpp(List* list, void** result, Node* first, Node* last);

// src: reasoned; std_Tree_erase_Tset_traits_basic_string_char_jsoncpp over [head->next, head) into a discarded result (a second list type). Name unknown.
void std_Tree_Tidy_Tset_traits_basic_string(List* list)
{
    void* result;
    std_Tree_erase_Tset_traits_basic_string_char_jsoncpp(list, &result, list->head->next, list->head);
}
}   // namespace ns_std_Tree_Tidy_Tset_traits_basic_string

// @f4 0x14148eed0  VC/vector:1535
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Tidy_jsoncpp {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* param);
}

struct TargetStruct {
    void* ptr_0;
    void* ptr_8;
    void* ptr_10;
};

void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Tidy_jsoncpp(TargetStruct* self) {
    void* sub_ptr = self->ptr_0;
    if (sub_ptr != nullptr) {
        operator_delete_BGSAIWorldLocation(sub_ptr);
        self->ptr_0 = nullptr;
        self->ptr_8 = nullptr;
        self->ptr_10 = nullptr;
    }
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Tidy_jsoncpp

// @f4 0x14148f020  VC/vector:1535
namespace ns_std_vector_Tidy_basic_string {
void FreeDefaultAlignedAllocation(void* memory);

// The allocator of the engine's standard containers.  src: reasoned name
template <class T>
class GameAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind {
        typedef GameAllocator<U> other;
    };

    GameAllocator() {}
    GameAllocator(const GameAllocator&) {}
    template <class U>
    GameAllocator(const GameAllocator<U>&) {}

    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    pointer allocate(size_type count);
    pointer allocate(size_type count, const void*) { return allocate(count); }
    void deallocate(pointer memory, size_type) { FreeDefaultAlignedAllocation(memory); }
    void construct(pointer where, const T& value) { new (static_cast<void*>(where)) T(value); }
    template <class U>
    void destroy(U* where) { where->~U(); }
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }
};

template <class T, class U>
inline bool operator==(const GameAllocator<T>&, const GameAllocator<U>&) { return true; }
template <class T, class U>
inline bool operator!=(const GameAllocator<T>&, const GameAllocator<U>&) { return false; }

typedef std::basic_string<char, std::char_traits<char>, GameAllocator<char> > GameString;
// A vector of strings (begin, end, capacity end).
struct GameStringList {
    GameString* first;
    GameString* last;
    GameString* end;
};

// Destroys every string and frees the block.
void std_vector_Tidy_basic_string(GameStringList* list) {
    if (list->first) {
        GameString* last = list->last;
        for (GameString* string = list->first; string != last; ++string) {
            string->~GameString();
        }
        FreeDefaultAlignedAllocation(list->first);
        list->first = 0;
        list->last = 0;
        list->end = 0;
    }
}
}   // namespace ns_std_vector_Tidy_basic_string

// @f4 0x14148f0a0  VC/vector:1535
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Tidy_jsoncpp_2 {
// src: RTTI / modding community -- an array of short-string elements with
// a heap fallback for long strings; this is its destructor.

void FreeDefaultAlignedAllocation(void* ptr);

struct PathArgument {
    union {
        void* data;
        char inlineBuffer[8];
    };
    uint64_t unk08;
    uint64_t length;
    uint64_t capacity;
    uint64_t unk20;
};

struct StringArray {
    PathArgument* first;
    PathArgument* last;
    void* unk10;
};

void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Tidy_jsoncpp_2(StringArray* array)
{
    PathArgument* item = array->first;
    if (!item)
        return;

    PathArgument* const end = array->last;
    for (; item != end; ++item) {
        if (item->capacity >= 0x10)
            FreeDefaultAlignedAllocation(item->data);
        item->capacity = 0xf;
        item->length = 0;
        item->inlineBuffer[0] = 0;
    }

    FreeDefaultAlignedAllocation(array->first);
    array->first = nullptr;
    array->last = nullptr;
    array->unk10 = nullptr;
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Tidy_jsoncpp_2

// @f4 0x14148f1e0  VC/deque:1792
namespace ns_std_deque_Json_Value_std_allocator_Json_Value_Xlen {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("deque<T> too long"): std::deque's length error (_Xlen), first instantiation.
void std_deque_Json_Value_std_allocator_Json_Value_Xlen()
{
    std::_Xlength_error("deque<T> too long");
}
}   // namespace ns_std_deque_Json_Value_std_allocator_Json_Value_Xlen

// @f4 0x14148f200  VC/deque:1792
namespace ns_std_deque_Xlen {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("deque<T> too long"): std::deque's length error (_Xlen), second instantiation.
void std_deque_Xlen()
{
    std::_Xlength_error("deque<T> too long");
}
}   // namespace ns_std_deque_Xlen

// @f4 0x14148f220  VC/deque:1792
namespace ns_std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_Xlen {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("deque<T> too long"): std::deque's length error (_Xlen), third instantiation.
void std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_Xlen()
{
    std::_Xlength_error("deque<T> too long");
}
}   // namespace ns_std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_Xlen

// @f4 0x14148f240  VC/vector:1666
// std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Xlen_jsoncpp: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Xlen_jsoncpp()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14148f260  VC/vector:1666
// std_vector_Xlen_OurReader: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_OurReader()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14148f280  VC/vector:1666
// std_vector_Xlen_Reader: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_Reader()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14148f2a0  VC/vector:1666
// std_vector_Xlen_basic_string: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_basic_string()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14148f2c0  VC/vector:1666
// std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Xlen_jsoncpp_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Json_PathArgument_std_allocator_Json_PathArgument_Xlen_jsoncpp_2()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14148f6b0  jsoncpp/src/lib_json/jsoncpp.cpp:967
namespace ns_Json_Reader_addErrorAndRecover {
struct Token {
    uint32_t id;
    uint8_t rest[0x1c];
};

struct Reader {
    uint8_t pad0[0x28];
    uint8_t list[0x20];     // 0x28
    int32_t cursor;         // 0x48

    bool Json_Reader_addErrorAndRecover(void* a, void* b, uint32_t target);
};

void Json_Reader_addError(Reader* q, void* a, void* b, int zero);
bool Json_Reader_readToken(Reader* q, Token* out);
void std_deque_resize_Reader(void* list, int64_t index);

bool Reader::Json_Reader_addErrorAndRecover(void* message, void* token, uint32_t skipUntilToken)
{
    Json_Reader_addError(this, message, token, 0);
    int64_t index = cursor;
    Token value;
    do {
        if (!Json_Reader_readToken(this, &value))
            std_deque_resize_Reader(list, index);
    } while (value.id != skipUntilToken && value.id != 0);
    std_deque_resize_Reader(list, index);
    return false;
}
}   // namespace ns_Json_Reader_addErrorAndRecover

// @f4 0x14148f760  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_Value_allocate_jsoncpp {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_std_allocator_Json_Value_allocate_jsoncpp(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_Value_allocate_jsoncpp

// @f4 0x14148f7a0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp

// @f4 0x14148f7e0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp

// @f4 0x14148f820  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_Value_allocate_jsoncpp_2 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_std_allocator_Json_Value_allocate_jsoncpp_2(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_Value_allocate_jsoncpp_2

// @f4 0x14148f860  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_PathArgument_allocate_jsoncpp {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_Wrap_alloc_std_allocator_Json_PathArgument_allocate_jsoncpp(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_PathArgument_allocate_jsoncpp

// @f4 0x14148f8a0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_allocate_Json {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 88-byte element
struct Element {
    char data[88];
};

// src: reasoned (std::_Allocate<T> for a 88-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Wrap_alloc_allocate_Json(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Wrap_alloc_allocate_Json

// @f4 0x14148f8e0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_allocate_Tree_node_basic_string_char_char_traits {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Wrap_alloc_allocate_Tree_node_basic_string_char_char_traits(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Wrap_alloc_allocate_Tree_node_basic_string_char_char_traits

// @f4 0x14148f920  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_OurReader_StructuredError_allocate {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct StructuredError {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
StructuredError* std_Wrap_alloc_std_allocator_Json_OurReader_StructuredError_allocate(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(StructuredError) < _Count || (p = operator_new(_Count * sizeof(StructuredError))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<StructuredError*>(p);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_OurReader_StructuredError_allocate

// @f4 0x14148f960  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_StructuredError_allocate {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct StructuredError {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
StructuredError* std_Wrap_alloc_std_allocator_Json_Reader_StructuredError_allocate(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(StructuredError) < _Count || (p = operator_new(_Count * sizeof(StructuredError))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<StructuredError*>(p);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_StructuredError_allocate

// @f4 0x14148f9a0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_std_Container_proxy_allocate {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct _Container_proxy {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
_Container_proxy* std_Wrap_alloc_std_allocator_std_Container_proxy_allocate(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(_Container_proxy) < _Count || (p = operator_new(_Count * sizeof(_Container_proxy))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<_Container_proxy*>(p);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_std_Container_proxy_allocate

// @f4 0x14148f9e0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_allocate_basic_string {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_Wrap_alloc_allocate_basic_string(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_Wrap_alloc_allocate_basic_string

// @f4 0x14148fa20  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct ErrorInfo {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
ErrorInfo* std_Wrap_alloc_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp_2(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(ErrorInfo) < _Count || (p = operator_new(_Count * sizeof(ErrorInfo))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<ErrorInfo*>(p);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp_2

// @f4 0x14148fa60  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct ErrorInfo {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
ErrorInfo* std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp_2(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(ErrorInfo) < _Count || (p = operator_new(_Count * sizeof(ErrorInfo))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<ErrorInfo*>(p);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp_2

// @f4 0x14148faa0  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_Json_PathArgument_allocate_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct PathArgument {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
PathArgument* std_Wrap_alloc_std_allocator_Json_PathArgument_allocate_jsoncpp_2(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(PathArgument) < _Count || (p = operator_new(_Count * sizeof(PathArgument))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<PathArgument*>(p);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_PathArgument_allocate_jsoncpp_2

// @f4 0x14148fae0  VC/xmemory0:590
namespace ns_std_allocator_Json_Value_allocate_jsoncpp {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_Json_Value_allocate_jsoncpp(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_allocator_Json_Value_allocate_jsoncpp

// @f4 0x14148fb20  VC/xmemory0:590
namespace ns_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp

// @f4 0x14148fb60  VC/xmemory0:590
namespace ns_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp

// @f4 0x14148fba0  VC/xmemory0:590
namespace ns_std_allocator_Json_Value_allocate_jsoncpp_2 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_Json_Value_allocate_jsoncpp_2(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_allocator_Json_Value_allocate_jsoncpp_2

// @f4 0x14148fbe0  VC/xmemory0:590
namespace ns_std_allocator_Json_PathArgument_allocate_jsoncpp {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

void* std_allocator_Json_PathArgument_allocate_jsoncpp(void* apThis, unsigned __int64 _Count)
{
	void* pMemory = 0;
	if (_Count == 0)
		;
	else if (0x1fffffffffffffff < _Count || (pMemory = AllocateDefaultAlignedBytes(_Count * 8)) == 0)
		std::_Xbad_alloc();
	return pMemory;
}
}   // namespace ns_std_allocator_Json_PathArgument_allocate_jsoncpp

// @f4 0x14148fc20  VC/xmemory0:590
namespace ns_std_allocator_allocate_Json {
void* AllocateDefaultAlignedBytes(size_t size); // the engine's default allocator

// src: reasoned (an 88-byte element)
struct Element
{
    uint8_t data[0x58];
};

// src: reasoned (an STL allocator on the engine heap)
struct Allocator
{
    Element* std_allocator_allocate_Json(size_t count);
};

// allocate(count): room for count elements; throws bad_alloc on overflow or failure.
Element* Allocator::std_allocator_allocate_Json(size_t _Count)
{
    void* memory = NULL;
    if (_Count != 0)
    {
        if ((size_t)-1 / sizeof(Element) < _Count ||
            (memory = AllocateDefaultAlignedBytes(_Count * sizeof(Element))) == NULL)
        {
            std::_Xbad_alloc();
        }
    }
    return static_cast<Element*>(memory);
}
}   // namespace ns_std_allocator_allocate_Json

// @f4 0x14148fc60  VC/xmemory0:590
namespace ns_std_allocator_allocate_Tree_node_basic_string_char_traits {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct Element {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_allocator_allocate_Tree_node_basic_string_char_traits(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_allocator_allocate_Tree_node_basic_string_char_traits

// @f4 0x14148fca0  VC/xmemory0:590
namespace ns_std_allocator_Json_OurReader_StructuredError_allocate {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct StructuredError {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
StructuredError* std_allocator_Json_OurReader_StructuredError_allocate(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(StructuredError) < _Count || (p = operator_new(_Count * sizeof(StructuredError))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<StructuredError*>(p);
}
}   // namespace ns_std_allocator_Json_OurReader_StructuredError_allocate

// @f4 0x14148fce0  VC/xmemory0:590
namespace ns_std_allocator_Json_Reader_StructuredError_allocate {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 48-byte element
struct StructuredError {
    char data[48];
};

// src: reasoned (std::_Allocate<T> for a 48-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
StructuredError* std_allocator_Json_Reader_StructuredError_allocate(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(StructuredError) < _Count || (p = operator_new(_Count * sizeof(StructuredError))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<StructuredError*>(p);
}
}   // namespace ns_std_allocator_Json_Reader_StructuredError_allocate

// @f4 0x14148fd20  VC/xmemory0:590
namespace ns_std_allocator_std_Container_proxy_allocate {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 16-byte element
struct _Container_proxy {
    char data[16];
};

// src: reasoned (std::_Allocate<T> for a 16-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
_Container_proxy* std_allocator_std_Container_proxy_allocate(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(_Container_proxy) < _Count || (p = operator_new(_Count * sizeof(_Container_proxy))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<_Container_proxy*>(p);
}
}   // namespace ns_std_allocator_std_Container_proxy_allocate

// @f4 0x14148fd60  VC/xmemory0:590
namespace ns_std_allocator_allocate_basic_string_char_char_traits {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 32-byte element
struct Element {
    char data[32];
};

// src: reasoned (std::_Allocate<T> for a 32-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
Element* std_allocator_allocate_basic_string_char_char_traits(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(Element) < _Count || (p = operator_new(_Count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(p);
}
}   // namespace ns_std_allocator_allocate_basic_string_char_char_traits

// @f4 0x14148fda0  VC/xmemory0:590
namespace ns_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct ErrorInfo {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
ErrorInfo* std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp_2(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(ErrorInfo) < _Count || (p = operator_new(_Count * sizeof(ErrorInfo))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<ErrorInfo*>(p);
}
}   // namespace ns_std_allocator_Json_OurReader_ErrorInfo_allocate_jsoncpp_2

// @f4 0x14148fde0  VC/xmemory0:590
namespace ns_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 64-byte element
struct ErrorInfo {
    char data[64];
};

// src: reasoned (std::_Allocate<T> for a 64-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
ErrorInfo* std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp_2(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(ErrorInfo) < _Count || (p = operator_new(_Count * sizeof(ErrorInfo))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<ErrorInfo*>(p);
}
}   // namespace ns_std_allocator_Json_Reader_ErrorInfo_allocate_jsoncpp_2

// @f4 0x14148fe20  VC/xmemory0:590
namespace ns_std_allocator_Json_PathArgument_allocate_jsoncpp_2 {
void* operator_new(unsigned long long size);  // operator new

namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// src: reasoned; a 40-byte element
struct PathArgument {
    char data[40];
};

// src: reasoned (std::_Allocate<T> for a 40-byte element: null for zero, bad_alloc on overflow or failure). Name unknown.
PathArgument* std_allocator_Json_PathArgument_allocate_jsoncpp_2(void* allocator, unsigned long long _Count)
{
    void* p = 0;
    if (_Count == 0) {
    } else if (((unsigned long long)-1) / sizeof(PathArgument) < _Count || (p = operator_new(_Count * sizeof(PathArgument))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<PathArgument*>(p);
}
}   // namespace ns_std_allocator_Json_PathArgument_allocate_jsoncpp_2

// @f4 0x141490160  jsoncpp/src/lib_json/jsoncpp.cpp:3188
namespace ns_Json_Value_asBool {
// src: PC_PDB_2019 0x141490160

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		bool asBool() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	bool Value::asBool() const
	{
		switch (type_) {
		case booleanValue:
			return value_.bool_;
		case nullValue:
			return false;
		case intValue:
			return value_.int_ ? true : false;
		case uintValue:
			return value_.uint_ ? true : false;
		case realValue:
			return value_.real_ ? true : false;
		default:
			break;
		}
		std::ostringstream oss;
		oss << "Value is not convertible to bool.";
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3203);
		abort();
	}
}
}   // namespace ns_Json_Value_asBool

// @f4 0x141490280  jsoncpp/src/lib_json/jsoncpp.cpp:2985
namespace ns_Json_Value_asCString {
// src: PC_PDB_2019 0x141490280

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		const char* asCString() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	static inline void decodePrefixedString(bool abIsPrefixed, const char* apPrefixed, unsigned int* apLength, const char** apValue)
	{
		if (!abIsPrefixed) {
			*apLength = static_cast<unsigned int>(strlen(apPrefixed));
			*apValue = apPrefixed;
		} else {
			*apLength = *reinterpret_cast<const unsigned int*>(apPrefixed);
			*apValue = apPrefixed + sizeof(unsigned int);
		}
	}

	const char* Value::asCString() const
	{
		if (!(type_ == stringValue)) {
			std::ostringstream oss;
			oss << "in Json::Value::asCString(): requires stringValue";
			_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 2987);
			abort();
		}
		if (value_.string_ == 0) {
			return 0;
		}
		unsigned int uiLength;
		const char* pValue;
		decodePrefixedString(allocated_ != 0, value_.string_, &uiLength, &pValue);
		return pValue;
	}
}
}   // namespace ns_Json_Value_asCString

// @f4 0x141490370  jsoncpp/src/lib_json/jsoncpp.cpp:3144
namespace ns_Json_Value_asDouble {
// src: PC_PDB_2019 0x141490370

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		double asDouble() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	double Value::asDouble() const
	{
		switch (type_) {
		case nullValue:
			return 0.0;
		case intValue:
			return static_cast<double>(value_.int_);
		case uintValue:
			return static_cast<double>(value_.uint_);
		case realValue:
			return value_.real_;
		case booleanValue:
			return value_.bool_ ? 1.0 : 0.0;
		default:
			break;
		}
		std::ostringstream oss;
		oss << "Value is not convertible to double.";
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3163);
		abort();
	}
}
}   // namespace ns_Json_Value_asDouble

// @f4 0x1414904a0  jsoncpp/src/lib_json/jsoncpp.cpp:3166
namespace ns_Json_Value_asFloat {
// src: PC_PDB_2019 0x1414904a0

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		float asFloat() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	float Value::asFloat() const
	{
		switch (type_) {
		case nullValue:
			return 0.0f;
		case intValue:
			return static_cast<float>(value_.int_);
		case uintValue:
			return static_cast<float>(value_.uint_);
		case realValue:
			return static_cast<float>(value_.real_);
		case booleanValue:
			return value_.bool_ ? 1.0f : 0.0f;
		default:
			break;
		}
		std::ostringstream oss;
		oss << "Value is not convertible to float.";
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3185);
		abort();
	}
}
}   // namespace ns_Json_Value_asFloat

// @f4 0x1414905d0  jsoncpp/src/lib_json/jsoncpp.cpp:3085
namespace ns_Json_Value_asInt64 {
// src: PC_PDB_2019 0x1414905d0

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		__int64 asInt64() const;
		bool isInt64() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	static inline bool InRange(double adValue, __int64 aiMin, __int64 aiMax)
	{
		return adValue >= aiMin && adValue <= aiMax;
	}

	__int64 Value::asInt64() const
	{
		switch (type_) {
		case nullValue:
			return 0;
		case intValue:
			return value_.int_;
		case uintValue:
			if (!isInt64()) {
				std::ostringstream oss;
				oss << "LargestUInt out of Int64 range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3090);
				abort();
			}
			return static_cast<__int64>(value_.uint_);
		case realValue:
			if (!InRange(value_.real_, -9223372036854775807i64 - 1, 9223372036854775807i64)) {
				std::ostringstream oss;
				oss << "double out of Int64 range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3094);
				abort();
			}
			return static_cast<__int64>(value_.real_);
		case booleanValue:
			return value_.bool_ ? 1 : 0;
		default: {
			std::ostringstream oss;
			oss << "Value is not convertible to Int64.";
			_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3103);
			abort();
		}
		}
	}
}
}   // namespace ns_Json_Value_asInt64

// @f4 0x141490880  jsoncpp/src/lib_json/jsoncpp.cpp:3039
namespace ns_Json_Value_asInt {
// src: PC_PDB_2019 0x141490880

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		int asInt() const;
		bool isInt() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	static inline bool InRange(double adValue, int aiMin, int aiMax)
	{
		return adValue >= aiMin && adValue <= aiMax;
	}

	int Value::asInt() const
	{
		switch (type_) {
		case nullValue:
			return 0;
		case intValue:
			if (!isInt()) {
				std::ostringstream oss;
				oss << "LargestInt out of Int range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3042);
				abort();
			}
			return static_cast<int>(value_.int_);
		case uintValue:
			if (!isInt()) {
				std::ostringstream oss;
				oss << "LargestUInt out of Int range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3045);
				abort();
			}
			return static_cast<int>(value_.uint_);
		case realValue:
			if (!InRange(value_.real_, -2147483647 - 1, 2147483647)) {
				std::ostringstream oss;
				oss << "double out of Int range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3049);
				abort();
			}
			return static_cast<int>(value_.real_);
		case booleanValue:
			return value_.bool_ ? 1 : 0;
		default: {
			std::ostringstream oss;
			oss << "Value is not convertible to Int.";
			_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3058);
			abort();
		}
		}
	}
}
}   // namespace ns_Json_Value_asInt

// @f4 0x141490be0  jsoncpp/src/lib_json/jsoncpp.cpp:3004
namespace ns_Json_Value_asString {
// src: PC_PDB_2019 0x141490be0

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	std::string valueToString(__int64 aValue);
	std::string valueToString(unsigned __int64 aValue);
	std::string valueToString(double aValue);

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		std::string asString() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	static inline void decodePrefixedString(bool abIsPrefixed, const char* apPrefixed, unsigned int* apLength, const char** apValue)
	{
		if (!abIsPrefixed) {
			*apLength = static_cast<unsigned int>(strlen(apPrefixed));
			*apValue = apPrefixed;
		} else {
			*apLength = *reinterpret_cast<const unsigned int*>(apPrefixed);
			*apValue = apPrefixed + sizeof(unsigned int);
		}
	}

	std::string Value::asString() const
	{
		switch (type_) {
		case nullValue:
			return "";
		case stringValue: {
			if (value_.string_ == 0) {
				return "";
			}
			unsigned int uiLength;
			const char* pValue;
			decodePrefixedString(allocated_ != 0, value_.string_, &uiLength, &pValue);
			return std::string(pValue, uiLength);
		}
		case booleanValue:
			return value_.bool_ ? "true" : "false";
		case intValue:
			return valueToString(value_.int_);
		case uintValue:
			return valueToString(value_.uint_);
		case realValue:
			return valueToString(value_.real_);
		default: {
			std::ostringstream oss;
			oss << "Type is not convertible to string";
			_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3025);
			abort();
		}
		}
	}
}
}   // namespace ns_Json_Value_asString

// @f4 0x141490db0  jsoncpp/src/lib_json/jsoncpp.cpp:3106
namespace ns_Json_Value_asUInt64 {
// src: PC_PDB_2019 0x141490db0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::asUInt64)

extern wchar_t str_src_lib_json_jsoncpp_cpp[];
extern wchar_t str_false_oss_str_c_str[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };

class Value {
public:
  typedef long long Int64;
  typedef unsigned long long UInt64;
  class CZString {
  public:
    bool operator<(const CZString& other) const;
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  UInt64 asUInt64() const;
  bool isUInt64() const;
private:
  class CommentInfo {
  public:
    ~CommentInfo();
    char* comment_;
  };
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  CommentInfo* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

static const Value::UInt64 maxUInt64 = Value::UInt64(-1);

template <typename T, typename U>
static inline bool InRange(double d, T min, U max) {
  return d >= min && d <= max;
}

Value::UInt64 Value::asUInt64() const {
  switch (type_) {
  case intValue:
    if (!(isUInt64())) {
      std::ostringstream oss;
      oss << "LargestInt out of UInt64 range";
      imp_wassert(str_false_oss_str_c_str, str_src_lib_json_jsoncpp_cpp, 3109);
      abort();
    }
    return UInt64(value_.int_);
  case uintValue:
    return UInt64(value_.uint_);
  case realValue:
    if (!(InRange(value_.real_, 0, maxUInt64))) {
      std::ostringstream oss;
      oss << "double out of UInt64 range";
      imp_wassert(str_false_oss_str_c_str, str_src_lib_json_jsoncpp_cpp, 3115);
      abort();
    }
    return UInt64(value_.real_);
  case nullValue:
    return 0;
  case booleanValue:
    return value_.bool_ ? 1 : 0;
  default:
    break;
  }
  {
    std::ostringstream oss;
    oss << "Value is not convertible to UInt64.";
    imp_wassert(str_false_oss_str_c_str, str_src_lib_json_jsoncpp_cpp, 3124);
    abort();
  }
}
}
}   // namespace ns_Json_Value_asUInt64

// @f4 0x141491070  jsoncpp/src/lib_json/jsoncpp.cpp:3061
namespace ns_Json_Value_asUInt {
// src: PC_PDB_2019 0x141491070

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		unsigned int asUInt() const;
		bool isUInt() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	static inline bool InRange(double adValue, unsigned int aiMin, unsigned int aiMax)
	{
		return adValue >= aiMin && adValue <= aiMax;
	}

	unsigned int Value::asUInt() const
	{
		switch (type_) {
		case nullValue:
			return 0;
		case intValue:
			if (!(isUInt())) {
				std::ostringstream oss;
				oss << "LargestInt out of UInt range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3064);
				abort();
			}
			return static_cast<unsigned int>(value_.int_);
		case uintValue:
			if (!(isUInt())) {
				std::ostringstream oss;
				oss << "LargestUInt out of UInt range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3067);
				abort();
			}
			return static_cast<unsigned int>(value_.uint_);
		case realValue:
			if (!(InRange(value_.real_, 0, 4294967295u))) {
				std::ostringstream oss;
				oss << "double out of UInt range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3071);
				abort();
			}
			return static_cast<unsigned int>(value_.real_);
		case booleanValue:
			return value_.bool_ ? 1 : 0;
		default: {
			std::ostringstream oss;
			oss << "Value is not convertible to UInt.";
			_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3080);
			abort();
		}
		}
	}
}
}   // namespace ns_Json_Value_asUInt

// @f4 0x1414913b0  VC/deque:1435
namespace ns_std_deque_Json_Value_std_allocator_Json_Value_back {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: PC_PDB_2019 0x1414a0e60
// std::stack<Json::Value *, std::deque<Json::Value *, std::allocator<Json::Value *> > >::top

namespace {
struct Deque;
struct Iterator {
    uint64_t map;
    uint64_t reserved;
    uint64_t index;
};
struct Block {
    uint64_t reserved;
    uint64_t blocks;
    uint64_t count;
};
}

extern "C" {
Iterator* std_deque_Json_Value_std_allocator_Json_Value_end(Deque* self, Iterator* result);
Iterator* std_Deque_iterator_operator_sub(Iterator* self, Iterator* result, long long offset);
}

// std::deque<Json::Value * __ptr64,std::allocator<Json::Value * __ptr64> >::back in the 2019 PC symbols; placeholder name kept (template: std::deque<Json::Value * __ptr64,std::allocator<Json::Value * __ptr64> >::back)
uint64_t* std_deque_Json_Value_std_allocator_Json_Value_back(Deque* self)
{
    Iterator after;
    Iterator end;
    Iterator* const last = std_deque_Json_Value_std_allocator_Json_Value_end(self, &end);
    Iterator* const position = std_Deque_iterator_operator_sub(last, &after, 1);

    uint64_t* block = reinterpret_cast<uint64_t*>(position->map);
    if (block != nullptr) {
        block = reinterpret_cast<uint64_t*>(*block);
    }
    Block* const control = reinterpret_cast<Block*>(block);
    const uint64_t countValue = control->count;
    const uint64_t index = position->index;
    const uint64_t slotIndex = (index >> 1) & (countValue - 1);
    uint64_t** const slots = reinterpret_cast<uint64_t**>(control->blocks);
    uint64_t* const slot = slots[slotIndex];
    return slot + (index & 1);
}
}   // namespace ns_std_deque_Json_Value_std_allocator_Json_Value_back

// @f4 0x141491460  VC/deque:1259
namespace ns_std_deque_begin_OurReader_jsoncpp {
struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct DestStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" DestStruct* std_deque_begin_OurReader_jsoncpp(SourceStruct* src, DestStruct* dest)
{
    uint64_t val0 = src->unk00;
    uint64_t val18 = src->unk18;

    dest->unk08 = 0;
    dest->unk00 = val0;
    dest->unk10 = val18;

    return dest;
}
}   // namespace ns_std_deque_begin_OurReader_jsoncpp

// @f4 0x141491480  VC/deque:1264
namespace ns_std_deque_begin_OurReader_jsoncpp_2 {
struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct DestStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" DestStruct* std_deque_begin_OurReader_jsoncpp_2(SourceStruct* src, DestStruct* dest)
{
    uint64_t val0 = src->unk00;
    uint64_t val18 = src->unk18;

    dest->unk08 = 0;
    dest->unk00 = val0;
    dest->unk10 = val18;

    return dest;
}
}   // namespace ns_std_deque_begin_OurReader_jsoncpp_2

// @f4 0x1414914a0  VC/deque:1259
namespace ns_std_deque_begin_Reader_jsoncpp {
struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct DestStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" DestStruct* std_deque_begin_Reader_jsoncpp(SourceStruct* src, DestStruct* dest)
{
    uint64_t val0 = src->unk00;
    uint64_t val18 = src->unk18;

    dest->unk08 = 0;
    dest->unk00 = val0;
    dest->unk10 = val18;

    return dest;
}
}   // namespace ns_std_deque_begin_Reader_jsoncpp

// @f4 0x1414914c0  VC/deque:1264
namespace ns_std_deque_begin_Reader_jsoncpp_2 {
struct SourceStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct DestStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" DestStruct* std_deque_begin_Reader_jsoncpp_2(SourceStruct* src, DestStruct* dest)
{
    uint64_t val0 = src->unk00;
    uint64_t val18 = src->unk18;

    dest->unk08 = 0;
    dest->unk00 = val0;
    dest->unk10 = val18;

    return dest;
}
}   // namespace ns_std_deque_begin_Reader_jsoncpp_2

// @f4 0x1414914e0  VC/vector:986
void* std_vector_Json_PathArgument_std_allocator_Json_PathArgument_begin_jsoncpp(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}

// @f4 0x1414914f0  VC/vector:981
void* std_vector_begin_basic_string(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}

// @f4 0x141491500  VC/vector:986
void* std_vector_Json_PathArgument_std_allocator_Json_PathArgument_begin_jsoncpp_2(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}

// @f4 0x141491510  jsoncpp/src/lib_json/jsoncpp.cpp:3763
// The optional-like result: value at 0, flag byte at 8.
struct Result
{
    void* value;
    uint8_t flag;
};

// The object this is called on: a pointer chain at 0, a kind byte at 8.
struct Something
{
    void*** field00;
    int8_t field08;

    Result Json_Value_begin_jsoncpp();
};

// src: reasoned name; true-value result for kinds 6 and 7 with a non-null
// chain, otherwise an empty result.
Result Something::Json_Value_begin_jsoncpp()
{
    Result result;
    int kind = field08;
    switch (kind)
    {
    case 6:
    case 7:
        if (field00)
        {
            result.value = **field00;
            result.flag = 0;
            return result;
        }
        break;
    }

    uint8_t& flag = result.flag;
    result.value = 0;
    flag = 1;
    return result;
}

// @f4 0x141491550  jsoncpp/src/lib_json/jsoncpp.cpp:3737
namespace ns_Json_Value_begin_jsoncpp_2 {
// Reads an optional value through a two-level pointer chain; the kind field
// must be 6 or 7 and the pointer chain non-null, otherwise the result is empty.
// src: reasoned name (optional-like accessor)

struct Self
{
    void** p0;        // +0x00
    signed char kind; // +0x08
};

struct Out
{
    void* value;        // +0x00
    unsigned char flag; // +0x08
};

Out* Json_Value_begin_jsoncpp_2(Self* self, Out* out)
{
    int kind = self->kind;

    switch (kind)
    {
    case 6:
    case 7:
        if (self->p0)
        {
            out->value = *(void**)*self->p0;
            out->flag = 0;
            return out;
        }
        break;
    }

    unsigned char& flag = out->flag;
    out->value = 0;
    flag = 1;
    return out;
}
}   // namespace ns_Json_Value_begin_jsoncpp_2

// @f4 0x141491590  jsoncpp/include/json/Json.h:464
__int64 Json_StaticString_c_str(const __int64* value)
{
    return *value;
}

// @f4 0x1414915a0  VC/vector:966
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_capacity_jsoncpp {
// src: reasoned layout (std::vector-like: first, last, end of storage) of 8-byte elements
struct Vector {
    void** first;  // 00
    void** last;   // 08
    void** end;    // 10
};

// src: reasoned; the capacity in elements (end of storage minus first). Name unknown.
long long std_vector_Json_PathArgument_std_allocator_Json_PathArgument_capacity_jsoncpp(const Vector* v)
{
    return v->end - v->first;
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_capacity_jsoncpp

// @f4 0x1414915b0  VC/vector:966
namespace ns_std_vector_capacity_OurReader {
struct StructuredError {
    void* unk[6];
};

// src: reasoned (std::vector layout: first, last, end of storage) of 48-byte elements
struct Vector {
    StructuredError* first;  // 00
    StructuredError* last;   // 08
    StructuredError* end;    // 10
};

// src: reasoned; the capacity in elements (end of storage minus first). Name unknown.
long long std_vector_capacity_OurReader(const Vector* v)
{
    return v->end - v->first;
}
}   // namespace ns_std_vector_capacity_OurReader

// @f4 0x1414915e0  VC/vector:966
namespace ns_std_vector_capacity_Reader {
struct StructuredError {
    void* unk[6];
};

// src: reasoned (std::vector layout: first, last, end of storage) of 48-byte elements
struct Vector {
    StructuredError* first;  // 00
    StructuredError* last;   // 08
    StructuredError* end;    // 10
};

// src: reasoned; the capacity in elements (end of storage minus first), a second instantiation. Name unknown.
long long std_vector_capacity_Reader(const Vector* v)
{
    return v->end - v->first;
}
}   // namespace ns_std_vector_capacity_Reader

// @f4 0x141491610  VC/vector:966
namespace ns_std_vector_capacity_basic_string {
// src: reasoned; a 32-byte element
struct Element {
    void* unk[4];
};

// src: reasoned layout (std::vector-like: first, last, end of storage) of 32-byte elements
struct Vector {
    Element* first;  // 00
    Element* last;   // 08
    Element* end;    // 10
};

// src: reasoned; the capacity in elements (end of storage minus first). Name unknown.
long long std_vector_capacity_basic_string(const Vector* v)
{
    return v->end - v->first;
}
}   // namespace ns_std_vector_capacity_basic_string

// @f4 0x141491620  VC/vector:966
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_capacity_jsoncpp_2 {
struct PathArgument {
    void* unk[5];
};

// src: reasoned (std::vector layout: first, last, end of storage) of 40-byte elements
struct Vector {
    PathArgument* first;  // 00
    PathArgument* last;   // 08
    PathArgument* end;    // 10
};

// src: reasoned; the capacity in elements (end of storage minus first). Name unknown.
long long std_vector_Json_PathArgument_std_allocator_Json_PathArgument_capacity_jsoncpp_2(const Vector* v)
{
    return v->end - v->first;
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_capacity_jsoncpp_2

// @f4 0x141491650  VC/xtree:1532
namespace ns_std_Tree_clear_Json {
extern "C" void std_Tree_Erase_Json(void* self, void* node);

struct List {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear_Json(List* self)
{
    void* node = self->head;
    std_Tree_Erase_Json(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace ns_std_Tree_clear_Json

// @f4 0x141491690  VC/xtree:1532
namespace ns_std_Tree_clear_Tset_traits_basic_string {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct OrderedTree
{
    TreeNode* head;
    size_t count;
};

void std_Tree_Erase_Tset_traits_basic_string(OrderedTree* tree, TreeNode* subtree);

void std_Tree_clear_Tset_traits_basic_string(OrderedTree* tree)
{
    std_Tree_Erase_Tset_traits_basic_string(tree, tree->head->parent);
    tree->head->parent = tree->head;
    tree->head->left = tree->head;
    tree->head->right = tree->head;
    tree->count = 0;
}
}   // namespace ns_std_Tree_clear_Tset_traits_basic_string

// @f4 0x141491770  jsoncpp/src/lib_json/jsoncpp.cpp:3272
#pragma push_macro("_ITERATOR_DEBUG_LEVEL")
namespace ns_Json_Value_clear {
#define _ITERATOR_DEBUG_LEVEL 0

extern "C" void std_Tree_Erase_Json(void* tree, void* root);

namespace Json {

enum ValueType {
  nullValue = 0,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};

class Value {
public:
  class CZString {
  public:
    bool operator<(const CZString& other) const;

  private:
    const char* cstr_;
    union {
      unsigned int index_;
      struct {
        unsigned int policy_ : 2;
        unsigned int length_ : 30;
      } storage_;
    } data_;
  };

  typedef std::map<CZString, Value> ObjectValues;

  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;

  char type_;
  char allocated_;
  char reserved_[6];
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;

  void clear();

  ValueType type() const { return (ValueType)type_; }
};

// src: PC_PDB_2019 0x141491770
void Value::clear() {
  char t = (char)type_;
  if (!(t == nullValue || t == arrayValue || t == objectValue)) {
    std::ostringstream oss;
    oss << "in Json::Value::clear(): requires complex value";
#line 3275 "src\\lib_json\\jsoncpp.cpp"
    assert(false && oss.str().c_str());
#line 3276 "candidate.cpp"
    abort();
  }
  start_ = 0;
  limit_ = 0;
  switch (type()) {
  case arrayValue:
  case objectValue: {
    void** tree = (void**)value_.map_;
    std_Tree_Erase_Json(tree, ((void**)*tree)[1]);
    ((void**)*tree)[1] = *tree;
    ((void**)*tree)[0] = *tree;
    ((void**)*tree)[2] = *tree;
    tree[1] = 0;
    break;
  }
  default:
    break;
  }
}

} // namespace Json
}   // namespace ns_Json_Value_clear
#pragma pop_macro("_ITERATOR_DEBUG_LEVEL")

// @f4 0x1414918a0  jsoncpp/src/lib_json/jsoncpp.cpp:104
#pragma push_macro("CPPTL_AUTOLINK_DLL")
#pragma push_macro("CPPTL_AUTOLINK_NAME")
#pragma push_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_H_INCLUDED")
#pragma push_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma push_macro("JSONCPP_DEPRECATED")
#pragma push_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma push_macro("JSON_API")
#pragma push_macro("JSON_ASSERT")
#pragma push_macro("JSON_ASSERT_MESSAGE")
#pragma push_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma push_macro("JSON_CONFIG_H_INCLUDED")
#pragma push_macro("JSON_FAIL_MESSAGE")
#pragma push_macro("JSON_FORWARDS_H_INCLUDED")
#pragma push_macro("JSON_HAS_INT64")
#pragma push_macro("JSON_JSON_H_INCLUDED")
#pragma push_macro("JSON_USE_CPPTL")
#pragma push_macro("JSON_USE_EXCEPTION")
#pragma push_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma push_macro("JSON_WRITER_H_INCLUDED")
namespace ns_Json_codePointToUTF8 {
#define JSON_USE_EXCEPTION 0
// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef JSON_JSON_H_INCLUDED
#define JSON_JSON_H_INCLUDED

// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef JSON_AUTOLINK_H_INCLUDED
#define JSON_AUTOLINK_H_INCLUDED

// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef JSON_CONFIG_H_INCLUDED
#define JSON_CONFIG_H_INCLUDED

/// If defined, indicates that json library is embedded in CppTL library.
//# define JSON_IN_CPPTL 1

/// If defined, indicates that json may leverage CppTL library
//#  define JSON_USE_CPPTL 1
/// If defined, indicates that cpptl vector based map should be used instead of
/// std::map
/// as Value container.
//#  define JSON_USE_CPPTL_SMALLMAP 1

// If non-zero, the library uses exceptions to report bad input instead of C
// assertion macros. The default is to use exceptions.
#ifndef JSON_USE_EXCEPTION
#define JSON_USE_EXCEPTION 1
#endif

/// If defined, indicates that the source file is amalgated
/// to prevent private header inclusion.
/// Remarks: it is automatically defined in the generated amalgated header.
// #define JSON_IS_AMALGAMATION

#ifdef JSON_IN_CPPTL
#ifndef JSON_USE_CPPTL
#define JSON_USE_CPPTL 1
#endif
#endif

#ifdef JSON_IN_CPPTL
#define JSON_API CPPTL_API
#elif defined(JSON_DLL_BUILD)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllexport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#elif defined(JSON_DLL)
#if defined(_MSC_VER)
#define JSON_API __declspec(dllimport)
#define JSONCPP_DISABLE_DLL_INTERFACE_WARNING
#endif // if defined(_MSC_VER)
#endif // ifdef JSON_IN_CPPTL
#if !defined(JSON_API)
#define JSON_API
#endif

// If JSON_NO_INT64 is defined, then Json only support C++ "int" type for
// integer
// Storages, and 64 bits integer support is disabled.
// #define JSON_NO_INT64 1

#if defined(_MSC_VER) && _MSC_VER <= 1200 // MSVC 6
// Microsoft Visual Studio 6 only support conversion from __int64 to double
// (no conversion from unsigned __int64).
#define JSON_USE_INT64_DOUBLE_CONVERSION 1
// Disable warning 4786 for VS6 caused by STL (identifier was truncated to '255'
// characters in the debug information)
// All projects I've ever seen with VS6 were using this globally (not bothering
// with pragma push/pop).
#pragma warning(disable : 4786)
#endif // if defined(_MSC_VER)  &&  _MSC_VER < 1200 // MSVC 6

#if defined(_MSC_VER) && _MSC_VER >= 1500 // MSVC 2008
/// Indicates that the following function is deprecated.
#define JSONCPP_DEPRECATED(message) __declspec(deprecated(message))
#elif defined(__clang__) && defined(__has_feature)
#if __has_feature(attribute_deprecated_with_message)
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#endif
#elif defined(__GNUC__) &&  (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 5))
#define JSONCPP_DEPRECATED(message)  __attribute__ ((deprecated(message)))
#elif defined(__GNUC__) &&  (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 1))
#define JSONCPP_DEPRECATED(message)  __attribute__((__deprecated__))
#endif

#if !defined(JSONCPP_DEPRECATED)
#define JSONCPP_DEPRECATED(message)
#endif // if !defined(JSONCPP_DEPRECATED)

namespace Json {
typedef int Int;
typedef unsigned int UInt;
#if defined(JSON_NO_INT64)
typedef int LargestInt;
typedef unsigned int LargestUInt;
#undef JSON_HAS_INT64
#else                 // if defined(JSON_NO_INT64)
// For Microsoft Visual use specific types as long long is not supported
#if defined(_MSC_VER) // Microsoft Visual Studio
typedef __int64 Int64;
typedef unsigned __int64 UInt64;
#else                 // if defined(_MSC_VER) // Other platforms, use long long
typedef long long int Int64;
typedef unsigned long long int UInt64;
#endif // if defined(_MSC_VER)
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;
#define JSON_HAS_INT64
#endif // if defined(JSON_NO_INT64)
} // end namespace Json

#endif // JSON_CONFIG_H_INCLUDED

#ifdef JSON_IN_CPPTL
#endif

#if !defined(JSON_NO_AUTOLINK) && !defined(JSON_DLL_BUILD) &&                   !defined(JSON_IN_CPPTL)
#define CPPTL_AUTOLINK_NAME "json"
#undef CPPTL_AUTOLINK_DLL
#ifdef JSON_DLL
#define CPPTL_AUTOLINK_DLL
#endif
#endif

#endif // JSON_AUTOLINK_H_INCLUDED
// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef CPPTL_JSON_H_INCLUDED
#define CPPTL_JSON_H_INCLUDED

#if !defined(JSON_IS_AMALGAMATION)
// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef JSON_FORWARDS_H_INCLUDED
#define JSON_FORWARDS_H_INCLUDED

#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)

namespace Json {

// writer.h
class FastWriter;
class StyledWriter;

// reader.h
class Reader;

// features.h
class Features;

// value.h
typedef unsigned int ArrayIndex;
class StaticString;
class Path;
class PathArgument;
class Value;
class ValueIteratorBase;
class ValueIterator;
class ValueConstIterator;

} // namespace Json

#endif // JSON_FORWARDS_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)

#ifndef JSON_USE_CPPTL_SMALLMAP
#else
#endif
#ifdef JSON_USE_CPPTL
#endif

// Disable warning C4251: <data member>: <type> needs to have dll-interface to
// be used by...
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)

/** \brief JSON (JavaScript Object Notation).
 */
namespace Json {

/** Base class for all exceptions we throw.
 *
 * We use nothing but these internally. Of course, STL can throw others.
 */
class JSON_API Exception;
/** Exceptions which the user cannot easily avoid.
 *
 * E.g. out-of-memory (when we use malloc), stack-overflow, malicious input
 *
 * \remark derived from Json::Exception
 */
class JSON_API RuntimeError;
/** Exceptions thrown by JSON_ASSERT/JSON_FAIL macros.
 *
 * These are precondition-violations (user bugs) and internal errors (our bugs).
 *
 * \remark derived from Json::Exception
 */
class JSON_API LogicError;

/// used internally
void throwRuntimeError(std::string const& msg);
/// used internally
void throwLogicError(std::string const& msg);

/** \brief Type of the value held by a Value object.
 */
enum ValueType {
  nullValue = 0, ///< 'null' value
  intValue,      ///< signed integer value
  uintValue,     ///< unsigned integer value
  realValue,     ///< double value
  stringValue,   ///< UTF-8 string value
  booleanValue,  ///< bool value
  arrayValue,    ///< array value (ordered list)
  objectValue    ///< object value (collection of name/value pairs).
};

enum CommentPlacement {
  commentBefore = 0,      ///< a comment placed on the line before a value
  commentAfterOnSameLine, ///< a comment just after a value on the same line
  commentAfter, ///< a comment on the line after a value (only make sense for
  /// root value)
  numberOfCommentPlacement
};

//# ifdef JSON_USE_CPPTL
//   typedef CppTL::AnyEnumerator<const char *> EnumMemberNames;
//   typedef CppTL::AnyEnumerator<const Value &> EnumValues;
//# endif

/** \brief Lightweight wrapper to tag static string.
 *
 * Value constructor and objectValue member assignement takes advantage of the
 * StaticString and avoid the cost of string duplication when storing the
 * string or the member name.
 *
 * Example of usage:
 * \code
 * Json::Value aValue( StaticString("some text") );
 * Json::Value object;
 * static const StaticString code("code");
 * object[code] = 1234;
 * \endcode
 */
class JSON_API StaticString {
public:
  explicit StaticString(const char* czstring) : c_str_(czstring) {}

  operator const char*() const { return c_str_; }

  const char* c_str() const { return c_str_; }

private:
  const char* c_str_;
};

/** \brief Represents a <a HREF="http://www.json.org">JSON</a> value.
 *
 * This class is a discriminated union wrapper that can represents a:
 * - signed integer [range: Value::minInt - Value::maxInt]
 * - unsigned integer (range: 0 - Value::maxUInt)
 * - double
 * - UTF-8 string
 * - boolean
 * - 'null'
 * - an ordered list of Value
 * - collection of name/value pairs (javascript object)
 *
 * The type of the held value is represented by a #ValueType and
 * can be obtained using type().
 *
 * Values of an #objectValue or #arrayValue can be accessed using operator[]()
 * methods.
 * Non-const methods will automatically create the a #nullValue element
 * if it does not exist.
 * The sequence of an #arrayValue will be automatically resized and initialized
 * with #nullValue. resize() can be used to enlarge or truncate an #arrayValue.
 *
 * The get() methods can be used to obtain default value in the case the
 * required element does not exist.
 *
 * It is possible to iterate over the list of a #objectValue values using
 * the getMemberNames() method.
 *
 * \note #Value string-length fit in size_t, but keys must be < 2^30.
 * (The reason is an implementation detail.) A #CharReader will raise an
 * exception if a bound is exceeded to avoid security holes in your app,
 * but the Value API does *not* check bounds. That is the responsibility
 * of the caller.
 */
class JSON_API Value {
  friend class ValueIteratorBase;
public:
  typedef std::vector<std::string> Members;
  typedef ValueIterator iterator;
  typedef ValueConstIterator const_iterator;
  typedef Json::UInt UInt;
  typedef Json::Int Int;
#if defined(JSON_HAS_INT64)
  typedef Json::UInt64 UInt64;
  typedef Json::Int64 Int64;
#endif // defined(JSON_HAS_INT64)
  typedef Json::LargestInt LargestInt;
  typedef Json::LargestUInt LargestUInt;
  typedef Json::ArrayIndex ArrayIndex;

  static const Value& null;  ///< We regret this reference to a global instance; prefer the simpler Value().
  static const Value& nullRef;  ///< just a kludge for binary-compatibility; same as null
  /// Minimum signed integer value that can be stored in a Json::Value.
  static const LargestInt minLargestInt;
  /// Maximum signed integer value that can be stored in a Json::Value.
  static const LargestInt maxLargestInt;
  /// Maximum unsigned integer value that can be stored in a Json::Value.
  static const LargestUInt maxLargestUInt;

  /// Minimum signed int value that can be stored in a Json::Value.
  static const Int minInt;
  /// Maximum signed int value that can be stored in a Json::Value.
  static const Int maxInt;
  /// Maximum unsigned int value that can be stored in a Json::Value.
  static const UInt maxUInt;

#if defined(JSON_HAS_INT64)
  /// Minimum signed 64 bits int value that can be stored in a Json::Value.
  static const Int64 minInt64;
  /// Maximum signed 64 bits int value that can be stored in a Json::Value.
  static const Int64 maxInt64;
  /// Maximum unsigned 64 bits int value that can be stored in a Json::Value.
  static const UInt64 maxUInt64;
#endif // defined(JSON_HAS_INT64)

private:
#ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION
  class CZString {
  public:
    enum DuplicationPolicy {
      noDuplication = 0,
      duplicate,
      duplicateOnCopy
    };
    CZString(ArrayIndex index);
    CZString(char const* str, unsigned length, DuplicationPolicy allocate);
    CZString(CZString const& other);
    ~CZString();
    CZString& operator=(CZString other);
    bool operator<(CZString const& other) const;
    bool operator==(CZString const& other) const;
    ArrayIndex index() const;
    //const char* c_str() const; ///< \deprecated
    char const* data() const;
    unsigned length() const;
    bool isStaticString() const;

  private:
    void swap(CZString& other);

    struct StringStorage {
      DuplicationPolicy policy_: 2;
      unsigned length_: 30; // 1GB max
    };

    char const* cstr_;  // actually, a prefixed string, unless policy is noDup
    union {
      ArrayIndex index_;
      StringStorage storage_;
    };
  };

public:
#ifndef JSON_USE_CPPTL_SMALLMAP
  typedef std::map<CZString, Value> ObjectValues;
#else
  typedef CppTL::SmallMap<CZString, Value> ObjectValues;
#endif // ifndef JSON_USE_CPPTL_SMALLMAP
#endif // ifndef JSONCPP_DOC_EXCLUDE_IMPLEMENTATION

public:
  /** \brief Create a default Value of the given type.

    This is a very useful constructor.
    To create an empty array, pass arrayValue.
    To create an empty object, pass objectValue.
    Another Value can then be set to this one by assignment.
This is useful since clear() and resize() will not alter types.

    Examples:
\code
Json::Value null_value; // null
Json::Value arr_value(Json::arrayValue); // []
Json::Value obj_value(Json::objectValue); // {}
\endcode
  */
  Value(ValueType type = nullValue);
  Value(Int value);
  Value(UInt value);
#if defined(JSON_HAS_INT64)
  Value(Int64 value);
  Value(UInt64 value);
#endif // if defined(JSON_HAS_INT64)
  Value(double value);
  Value(const char* value); ///< Copy til first 0. (NULL causes to seg-fault.)
  Value(const char* beginValue, const char* endValue); ///< Copy all, incl zeroes.
  /** \brief Constructs a value from a static string.

   * Like other value string constructor but do not duplicate the string for
   * internal storage. The given string must remain alive after the call to this
   * constructor.
   * \note This works only for null-terminated strings. (We cannot change the
   *   size of this class, so we have nowhere to store the length,
   *   which might be computed later for various operations.)
   *
   * Example of usage:
   * \code
   * static StaticString foo("some text");
   * Json::Value aValue(foo);
   * \endcode
   */
  Value(const StaticString& value);
  Value(const std::string& value); ///< Copy data() til size(). Embedded zeroes too.
#ifdef JSON_USE_CPPTL
  Value(const CppTL::ConstString& value);
#endif
  Value(bool value);
  /// Deep copy.
  Value(const Value& other);
  ~Value();

  /// Deep copy, then swap(other).
  /// \note Over-write existing comments. To preserve comments, use #swapPayload().
  Value& operator=(Value other);
  /// Swap everything.
  void swap(Value& other);
  /// Swap values but leave comments and source offsets in place.
  void swapPayload(Value& other);

  ValueType type() const;

  /// Compare payload only, not comments etc.
  bool operator<(const Value& other) const;
  bool operator<=(const Value& other) const;
  bool operator>=(const Value& other) const;
  bool operator>(const Value& other) const;
  bool operator==(const Value& other) const;
  bool operator!=(const Value& other) const;
  int compare(const Value& other) const;

  const char* asCString() const; ///< Embedded zeroes could cause you trouble!
  std::string asString() const; ///< Embedded zeroes are possible.
  /** Get raw char* of string-value.
   *  \return false if !string. (Seg-fault if str or end are NULL.)
   */
  bool getString(
      char const** str, char const** end) const;
#ifdef JSON_USE_CPPTL
  CppTL::ConstString asConstString() const;
#endif
  Int asInt() const;
  UInt asUInt() const;
#if defined(JSON_HAS_INT64)
  Int64 asInt64() const;
  UInt64 asUInt64() const;
#endif // if defined(JSON_HAS_INT64)
  LargestInt asLargestInt() const;
  LargestUInt asLargestUInt() const;
  float asFloat() const;
  double asDouble() const;
  bool asBool() const;

  bool isNull() const;
  bool isBool() const;
  bool isInt() const;
  bool isInt64() const;
  bool isUInt() const;
  bool isUInt64() const;
  bool isIntegral() const;
  bool isDouble() const;
  bool isNumeric() const;
  bool isString() const;
  bool isArray() const;
  bool isObject() const;

  bool isConvertibleTo(ValueType other) const;

  /// Number of values in array or object
  ArrayIndex size() const;

  /// \brief Return true if empty array, empty object, or null;
  /// otherwise, false.
  bool empty() const;

  /// Return isNull()
  bool operator!() const;

  /// Remove all object members and array elements.
  /// \pre type() is arrayValue, objectValue, or nullValue
  /// \post type() is unchanged
  void clear();

  /// Resize the array to size elements.
  /// New elements are initialized to null.
  /// May only be called on nullValue or arrayValue.
  /// \pre type() is arrayValue or nullValue
  /// \post type() is arrayValue
  void resize(ArrayIndex size);

  /// Access an array element (zero based index ).
  /// If the array contains less than index element, then null value are
  /// inserted
  /// in the array so that its size is index+1.
  /// (You may need to say 'value[0u]' to get your compiler to distinguish
  ///  this from the operator[] which takes a string.)
  Value& operator[](ArrayIndex index);

  /// Access an array element (zero based index ).
  /// If the array contains less than index element, then null value are
  /// inserted
  /// in the array so that its size is index+1.
  /// (You may need to say 'value[0u]' to get your compiler to distinguish
  ///  this from the operator[] which takes a string.)
  Value& operator[](int index);

  /// Access an array element (zero based index )
  /// (You may need to say 'value[0u]' to get your compiler to distinguish
  ///  this from the operator[] which takes a string.)
  const Value& operator[](ArrayIndex index) const;

  /// Access an array element (zero based index )
  /// (You may need to say 'value[0u]' to get your compiler to distinguish
  ///  this from the operator[] which takes a string.)
  const Value& operator[](int index) const;

  /// If the array contains at least index+1 elements, returns the element
  /// value,
  /// otherwise returns defaultValue.
  Value get(ArrayIndex index, const Value& defaultValue) const;
  /// Return true if index < size().
  bool isValidIndex(ArrayIndex index) const;
  /// \brief Append value to array at the end.
  ///
  /// Equivalent to jsonvalue[jsonvalue.size()] = value;
  Value& append(const Value& value);

  /// Access an object value by name, create a null member if it does not exist.
  /// \note Because of our implementation, keys are limited to 2^30 -1 chars.
  ///  Exceeding that will cause an exception.
  Value& operator[](const char* key);
  /// Access an object value by name, returns null if there is no member with
  /// that name.
  const Value& operator[](const char* key) const;
  /// Access an object value by name, create a null member if it does not exist.
  /// \param key may contain embedded nulls.
  Value& operator[](const std::string& key);
  /// Access an object value by name, returns null if there is no member with
  /// that name.
  /// \param key may contain embedded nulls.
  const Value& operator[](const std::string& key) const;
  /** \brief Access an object value by name, create a null member if it does not
   exist.

   * If the object has no entry for that name, then the member name used to store
   * the new entry is not duplicated.
   * Example of use:
   * \code
   * Json::Value object;
   * static const StaticString code("code");
   * object[code] = 1234;
   * \endcode
   */
  Value& operator[](const StaticString& key);
#ifdef JSON_USE_CPPTL
  /// Access an object value by name, create a null member if it does not exist.
  Value& operator[](const CppTL::ConstString& key);
  /// Access an object value by name, returns null if there is no member with
  /// that name.
  const Value& operator[](const CppTL::ConstString& key) const;
#endif
  /// Return the member named key if it exist, defaultValue otherwise.
  /// \note deep copy
  Value get(const char* key, const Value& defaultValue) const;
  /// Return the member named key if it exist, defaultValue otherwise.
  /// \note deep copy
  /// \param key may contain embedded nulls.
  Value get(const char* key, const char* end, const Value& defaultValue) const;
  /// Return the member named key if it exist, defaultValue otherwise.
  /// \note deep copy
  /// \param key may contain embedded nulls.
  Value get(const std::string& key, const Value& defaultValue) const;
#ifdef JSON_USE_CPPTL
  /// Return the member named key if it exist, defaultValue otherwise.
  /// \note deep copy
  Value get(const CppTL::ConstString& key, const Value& defaultValue) const;
#endif
  /// Most general and efficient version of isMember()const, get()const,
  /// and operator[]const
  /// \note As stated elsewhere, behavior is undefined if (end-key) >= 2^30
  Value const* find(char const* key, char const* end) const;
  /// Most general and efficient version of object-mutators.
  /// \note As stated elsewhere, behavior is undefined if (end-key) >= 2^30
  /// \return non-zero, but JSON_ASSERT if this is neither object nor nullValue.
  Value const* demand(char const* key, char const* end);
  /// \brief Remove and return the named member.
  ///
  /// Do nothing if it did not exist.
  /// \return the removed Value, or null.
  /// \pre type() is objectValue or nullValue
  /// \post type() is unchanged
  /// \deprecated
  Value removeMember(const char* key);
  /// Same as removeMember(const char*)
  /// \param key may contain embedded nulls.
  /// \deprecated
  Value removeMember(const std::string& key);
  /// Same as removeMember(const char* key, const char* end, Value* removed),
  /// but 'key' is null-terminated.
  bool removeMember(const char* key, Value* removed);
  /** \brief Remove the named map member.

      Update 'removed' iff removed.
      \param key may contain embedded nulls.
      \return true iff removed (no exceptions)
  */
  bool removeMember(std::string const& key, Value* removed);
  /// Same as removeMember(std::string const& key, Value* removed)
  bool removeMember(const char* key, const char* end, Value* removed);
  /** \brief Remove the indexed array element.

      O(n) expensive operations.
      Update 'removed' iff removed.
      \return true iff removed (no exceptions)
  */
  bool removeIndex(ArrayIndex i, Value* removed);

  /// Return true if the object has a member named key.
  /// \note 'key' must be null-terminated.
  bool isMember(const char* key) const;
  /// Return true if the object has a member named key.
  /// \param key may contain embedded nulls.
  bool isMember(const std::string& key) const;
  /// Same as isMember(std::string const& key)const
  bool isMember(const char* key, const char* end) const;
#ifdef JSON_USE_CPPTL
  /// Return true if the object has a member named key.
  bool isMember(const CppTL::ConstString& key) const;
#endif

  /// \brief Return a list of the member names.
  ///
  /// If null, return an empty list.
  /// \pre type() is objectValue or nullValue
  /// \post if type() was nullValue, it remains nullValue
  Members getMemberNames() const;

  //# ifdef JSON_USE_CPPTL
  //      EnumMemberNames enumMemberNames() const;
  //      EnumValues enumValues() const;
  //# endif

  /// \deprecated Always pass len.
  void setComment(const char* comment, CommentPlacement placement);
  /// Comments must be //... or /* ... */
  void setComment(const char* comment, size_t len, CommentPlacement placement);
  /// Comments must be //... or /* ... */
  void setComment(const std::string& comment, CommentPlacement placement);
  bool hasComment(CommentPlacement placement) const;
  /// Include delimiters and embedded newlines.
  std::string getComment(CommentPlacement placement) const;

  std::string toStyledString() const;

  const_iterator begin() const;
  const_iterator end() const;

  iterator begin();
  iterator end();

  // Accessors for the [start, limit) range of bytes within the JSON text from
  // which this value was parsed, if any.
  void setOffsetStart(size_t start);
  void setOffsetLimit(size_t limit);
  size_t getOffsetStart() const;
  size_t getOffsetLimit() const;

private:
  void initBasic(ValueType type, bool allocated = false);

  Value& resolveReference(const char* key);
  Value& resolveReference(const char* key, const char* end);

  struct CommentInfo {
    CommentInfo();
    ~CommentInfo();

    void setComment(const char* text, size_t len);

    char* comment_;
  };

  // struct MemberNamesTransform
  //{
  //   typedef const char *result_type;
  //   const char *operator()( const CZString &name ) const
  //   {
  //      return name.c_str();
  //   }
  //};

  union ValueHolder {
    LargestInt int_;
    LargestUInt uint_;
    double real_;
    bool bool_;
    char* string_;  // actually ptr to unsigned, followed by str, unless !allocated_
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1; // Notes: if declared as bool, bitfield is useless.
                               // If not allocated_, string_ must be null-terminated.
  CommentInfo* comments_;

  // [start, limit) byte offsets in the source JSON text from which this Value
  // was extracted.
  size_t start_;
  size_t limit_;
};

/** \brief Experimental and untested: represents an element of the "path" to
 * access a node.
 */
class JSON_API PathArgument {
public:
  friend class Path;

  PathArgument();
  PathArgument(ArrayIndex index);
  PathArgument(const char* key);
  PathArgument(const std::string& key);

private:
  enum Kind {
    kindNone = 0,
    kindIndex,
    kindKey
  };
  std::string key_;
  ArrayIndex index_;
  Kind kind_;
};

/** \brief Experimental and untested: represents a "path" to access a node.
 *
 * Syntax:
 * - "." => root node
 * - ".[n]" => elements at index 'n' of root node (an array value)
 * - ".name" => member named 'name' of root node (an object value)
 * - ".name1.name2.name3"
 * - ".[0][1][2].name1[3]"
 * - ".%" => member name is provided as parameter
 * - ".[%]" => index is provied as parameter
 */
class JSON_API Path {
public:
  Path(const std::string& path,
       const PathArgument& a1 = PathArgument(),
       const PathArgument& a2 = PathArgument(),
       const PathArgument& a3 = PathArgument(),
       const PathArgument& a4 = PathArgument(),
       const PathArgument& a5 = PathArgument());

  const Value& resolve(const Value& root) const;
  Value resolve(const Value& root, const Value& defaultValue) const;
  /// Creates the "path" to access the specified node and returns a reference on
  /// the node.
  Value& make(Value& root) const;

private:
  typedef std::vector<const PathArgument*> InArgs;
  typedef std::vector<PathArgument> Args;

  void makePath(const std::string& path, const InArgs& in);
  void addPathInArg(const std::string& path,
                    const InArgs& in,
                    InArgs::const_iterator& itInArg,
                    PathArgument::Kind kind);
  void invalidPath(const std::string& path, int location);

  Args args_;
};

/** \brief base class for Value iterators.
 *
 */
class JSON_API ValueIteratorBase {
public:
  typedef std::bidirectional_iterator_tag iterator_category;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef ValueIteratorBase SelfType;

  ValueIteratorBase();
  explicit ValueIteratorBase(const Value::ObjectValues::iterator& current);

  bool operator==(const SelfType& other) const { return isEqual(other); }

  bool operator!=(const SelfType& other) const { return !isEqual(other); }

  difference_type operator-(const SelfType& other) const {
    return other.computeDistance(*this);
  }

  /// Return either the index or the member name of the referenced value as a
  /// Value.
  Value key() const;

  /// Return the index of the referenced Value, or -1 if it is not an arrayValue.
  UInt index() const;

  /// Return the member name of the referenced Value, or "" if it is not an
  /// objectValue.
  /// \note Avoid `c_str()` on result, as embedded zeroes are possible.
  std::string name() const;

  /// Return the member name of the referenced Value. "" if it is not an
  /// objectValue.
  /// \deprecated This cannot be used for UTF-8 strings, since there can be embedded nulls.
  JSONCPP_DEPRECATED("Use `key = name();` instead.")
  char const* memberName() const;
  /// Return the member name of the referenced Value, or NULL if it is not an
  /// objectValue.
  /// \note Better version than memberName(). Allows embedded nulls.
  char const* memberName(char const** end) const;

protected:
  Value& deref() const;

  void increment();

  void decrement();

  difference_type computeDistance(const SelfType& other) const;

  bool isEqual(const SelfType& other) const;

  void copy(const SelfType& other);

private:
  Value::ObjectValues::iterator current_;
  // Indicates that iterator is for a null value.
  bool isNull_;
};

/** \brief const iterator for object and array value.
 *
 */
class JSON_API ValueConstIterator : public ValueIteratorBase {
  friend class Value;

public:
  typedef const Value value_type;
  //typedef unsigned int size_t;
  //typedef int difference_type;
  typedef const Value& reference;
  typedef const Value* pointer;
  typedef ValueConstIterator SelfType;

  ValueConstIterator();

private:
/*! \internal Use by Value to create an iterator.
 */
  explicit ValueConstIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const ValueIteratorBase& other);

  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }

  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }

  SelfType& operator--() {
    decrement();
    return *this;
  }

  SelfType& operator++() {
    increment();
    return *this;
  }

  reference operator*() const { return deref(); }

  pointer operator->() const { return &deref(); }
};

/** \brief Iterator for object and array value.
 */
class JSON_API ValueIterator : public ValueIteratorBase {
  friend class Value;

public:
  typedef Value value_type;
  typedef unsigned int size_t;
  typedef int difference_type;
  typedef Value& reference;
  typedef Value* pointer;
  typedef ValueIterator SelfType;

  ValueIterator();
  ValueIterator(const ValueConstIterator& other);
  ValueIterator(const ValueIterator& other);

private:
/*! \internal Use by Value to create an iterator.
 */
  explicit ValueIterator(const Value::ObjectValues::iterator& current);
public:
  SelfType& operator=(const SelfType& other);

  SelfType operator++(int) {
    SelfType temp(*this);
    ++*this;
    return temp;
  }

  SelfType operator--(int) {
    SelfType temp(*this);
    --*this;
    return temp;
  }

  SelfType& operator--() {
    decrement();
    return *this;
  }

  SelfType& operator++() {
    increment();
    return *this;
  }

  reference operator*() const { return deref(); }

  pointer operator->() const { return &deref(); }
};

} // namespace Json

#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)

#endif // CPPTL_JSON_H_INCLUDED
// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef CPPTL_JSON_READER_H_INCLUDED
#define CPPTL_JSON_READER_H_INCLUDED

#if !defined(JSON_IS_AMALGAMATION)
// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef CPPTL_JSON_FEATURES_H_INCLUDED
#define CPPTL_JSON_FEATURES_H_INCLUDED

#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)

namespace Json {

/** \brief Configuration passed to reader and writer.
 * This configuration object can be used to force the Reader or Writer
 * to behave in a standard conforming way.
 */
class JSON_API Features {
public:
  /** \brief A configuration that allows all features and assumes all strings
   * are UTF-8.
   * - C & C++ comments are allowed
   * - Root object can be any JSON value
   * - Assumes Value strings are encoded in UTF-8
   */
  static Features all();

  /** \brief A configuration that is strictly compatible with the JSON
   * specification.
   * - Comments are forbidden.
   * - Root object must be either an array or an object value.
   * - Assumes Value strings are encoded in UTF-8
   */
  static Features strictMode();

  /** \brief Initialize the configuration like JsonConfig::allFeatures;
   */
  Features();

  /// \c true if comments are allowed. Default: \c true.
  bool allowComments_;

  /// \c true if root must be either an array or an object value. Default: \c
  /// false.
  bool strictRoot_;

  /// \c true if dropped null placeholders are allowed. Default: \c false.
  bool allowDroppedNullPlaceholders_;

  /// \c true if numeric object key are allowed. Default: \c false.
  bool allowNumericKeys_;
};

} // namespace Json

#endif // CPPTL_JSON_FEATURES_H_INCLUDED
#endif // if !defined(JSON_IS_AMALGAMATION)

// Disable warning C4251: <data member>: <type> needs to have dll-interface to
// be used by...
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)

namespace Json {

/** \brief Unserialize a <a HREF="http://www.json.org">JSON</a> document into a
 *Value.
 *
 * \deprecated Use CharReader and CharReaderBuilder.
 */
class JSON_API Reader {
public:
  typedef char Char;
  typedef const Char* Location;

  /** \brief An error tagged with where in the JSON text it was encountered.
   *
   * The offsets give the [start, limit) range of bytes within the text. Note
   * that this is bytes, not codepoints.
   *
   */
  struct StructuredError {
    size_t offset_start;
    size_t offset_limit;
    std::string message;
  };

  /** \brief Constructs a Reader allowing all features
   * for parsing.
   */
  Reader();

  /** \brief Constructs a Reader allowing the specified feature set
   * for parsing.
   */
  Reader(const Features& features);

  /** \brief Read a Value from a <a HREF="http://www.json.org">JSON</a>
   * document.
   * \param document UTF-8 encoded string containing the document to read.
   * \param root [out] Contains the root value of the document if it was
   *             successfully parsed.
   * \param collectComments \c true to collect comment and allow writing them
   * back during
   *                        serialization, \c false to discard comments.
   *                        This parameter is ignored if
   * Features::allowComments_
   *                        is \c false.
   * \return \c true if the document was successfully parsed, \c false if an
   * error occurred.
   */
  bool
  parse(const std::string& document, Value& root, bool collectComments = true);

  /** \brief Read a Value from a <a HREF="http://www.json.org">JSON</a>
   document.
   * \param beginDoc Pointer on the beginning of the UTF-8 encoded string of the
   document to read.
   * \param endDoc Pointer on the end of the UTF-8 encoded string of the
   document to read.
   *               Must be >= beginDoc.
   * \param root [out] Contains the root value of the document if it was
   *             successfully parsed.
   * \param collectComments \c true to collect comment and allow writing them
   back during
   *                        serialization, \c false to discard comments.
   *                        This parameter is ignored if
   Features::allowComments_
   *                        is \c false.
   * \return \c true if the document was successfully parsed, \c false if an
   error occurred.
   */
  bool parse(const char* beginDoc,
             const char* endDoc,
             Value& root,
             bool collectComments = true);

  /// \brief Parse from input stream.
  /// \see Json::operator>>(std::istream&, Json::Value&).
  bool parse(std::istream& is, Value& root, bool collectComments = true);

  /** \brief Returns a user friendly string that list errors in the parsed
   * document.
   * \return Formatted error message with the list of errors with their location
   * in
   *         the parsed document. An empty string is returned if no error
   * occurred
   *         during parsing.
   * \deprecated Use getFormattedErrorMessages() instead (typo fix).
   */
  JSONCPP_DEPRECATED("Use getFormattedErrorMessages() instead.")
  std::string getFormatedErrorMessages() const;

  /** \brief Returns a user friendly string that list errors in the parsed
   * document.
   * \return Formatted error message with the list of errors with their location
   * in
   *         the parsed document. An empty string is returned if no error
   * occurred
   *         during parsing.
   */
  std::string getFormattedErrorMessages() const;

  /** \brief Returns a vector of structured erros encounted while parsing.
   * \return A (possibly empty) vector of StructuredError objects. Currently
   *         only one error can be returned, but the caller should tolerate
   * multiple
   *         errors.  This can occur if the parser recovers from a non-fatal
   *         parse error and then encounters additional errors.
   */
  std::vector<StructuredError> getStructuredErrors() const;

  /** \brief Add a semantic error message.
   * \param value JSON Value location associated with the error
   * \param message The error message.
   * \return \c true if the error was successfully added, \c false if the
   * Value offset exceeds the document size.
   */
  bool pushError(const Value& value, const std::string& message);

  /** \brief Add a semantic error message with extra context.
   * \param value JSON Value location associated with the error
   * \param message The error message.
   * \param extra Additional JSON Value location to contextualize the error
   * \return \c true if the error was successfully added, \c false if either
   * Value offset exceeds the document size.
   */
  bool pushError(const Value& value, const std::string& message, const Value& extra);

  /** \brief Return whether there are any errors.
   * \return \c true if there are no errors to report \c false if
   * errors have occurred.
   */
  bool good() const;

private:
  enum TokenType {
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
  };

  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };

  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };

  typedef std::deque<ErrorInfo> Errors;

  bool readToken(Token& token);
  void skipSpaces();
  bool match(Location pattern, int patternLength);
  bool readComment();
  bool readCStyleComment();
  bool readCppStyleComment();
  bool readString();
  void readNumber();
  bool readValue();
  bool readObject(Token& token);
  bool readArray(Token& token);
  bool decodeNumber(Token& token);
  bool decodeNumber(Token& token, Value& decoded);
  bool decodeString(Token& token);
  bool decodeString(Token& token, std::string& decoded);
  bool decodeDouble(Token& token);
  bool decodeDouble(Token& token, Value& decoded);
  bool decodeUnicodeCodePoint(Token& token,
                              Location& current,
                              Location end,
                              unsigned int& unicode);
  bool decodeUnicodeEscapeSequence(Token& token,
                                   Location& current,
                                   Location end,
                                   unsigned int& unicode);
  bool addError(const std::string& message, Token& token, Location extra = 0);
  bool recoverFromError(TokenType skipUntilToken);
  bool addErrorAndRecover(const std::string& message,
                          Token& token,
                          TokenType skipUntilToken);
  void skipUntilSpace();
  Value& currentValue();
  Char getNextChar();
  void
  getLocationLineAndColumn(Location location, int& line, int& column) const;
  std::string getLocationLineAndColumn(Location location) const;
  void addComment(Location begin, Location end, CommentPlacement placement);
  void skipCommentTokens(Token& token);

  typedef std::stack<Value*> Nodes;
  Nodes nodes_;
  Errors errors_;
  std::string document_;
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  Value* lastValue_;
  std::string commentsBefore_;
  Features features_;
  bool collectComments_;
};  // Reader

/** Interface for reading JSON from a char array.
 */
class JSON_API CharReader {
public:
  virtual ~CharReader() {}
  /** \brief Read a Value from a <a HREF="http://www.json.org">JSON</a>
   document.
   * The document must be a UTF-8 encoded string containing the document to read.
   *
   * \param beginDoc Pointer on the beginning of the UTF-8 encoded string of the
   document to read.
   * \param endDoc Pointer on the end of the UTF-8 encoded string of the
   document to read.
   *        Must be >= beginDoc.
   * \param root [out] Contains the root value of the document if it was
   *             successfully parsed.
   * \param errs [out] Formatted error messages (if not NULL)
   *        a user friendly string that lists errors in the parsed
   * document.
   * \return \c true if the document was successfully parsed, \c false if an
   error occurred.
   */
  virtual bool parse(
      char const* beginDoc, char const* endDoc,
      Value* root, std::string* errs) = 0;

  class Factory {
  public:
    virtual ~Factory() {}
    /** \brief Allocate a CharReader via operator new().
     * \throw std::exception if something goes wrong (e.g. invalid settings)
     */
    virtual CharReader* newCharReader() const = 0;
  };  // Factory
};  // CharReader

/** \brief Build a CharReader implementation.

Usage:
\code
  using namespace Json;
  CharReaderBuilder builder;
  builder["collectComments"] = false;
  Value value;
  std::string errs;
  bool ok = parseFromStream(builder, std::cin, &value, &errs);
\endcode
*/
class JSON_API CharReaderBuilder : public CharReader::Factory {
public:
  // Note: We use a Json::Value so that we can add data-members to this class
  // without a major version bump.
  /** Configuration of this builder.
    These are case-sensitive.
    Available settings (case-sensitive):
    - `"collectComments": false or true`
      - true to collect comment and allow writing them
        back during serialization, false to discard comments.
        This parameter is ignored if allowComments is false.
    - `"allowComments": false or true`
      - true if comments are allowed.
    - `"strictRoot": false or true`
      - true if root must be either an array or an object value
    - `"allowDroppedNullPlaceholders": false or true`
      - true if dropped null placeholders are allowed. (See StreamWriterBuilder.)
    - `"allowNumericKeys": false or true`
      - true if numeric object keys are allowed.
    - `"allowSingleQuotes": false or true`
      - true if '' are allowed for strings (both keys and values)
    - `"stackLimit": integer`
      - Exceeding stackLimit (recursive depth of `readValue()`) will
        cause an exception.
      - This is a security issue (seg-faults caused by deeply nested JSON),
        so the default is low.
    - `"failIfExtra": false or true`
      - If true, `parse()` returns false when extra non-whitespace trails
        the JSON value in the input string.
    - `"rejectDupKeys": false or true`
      - If true, `parse()` returns false when a key is duplicated within an object.

    You can examine 'settings_` yourself
    to see the defaults. You can also write and read them just like any
    JSON Value.
    \sa setDefaults()
    */
  Json::Value settings_;

  CharReaderBuilder();
  virtual ~CharReaderBuilder();

  virtual CharReader* newCharReader() const;

  /** \return true if 'settings' are legal and consistent;
   *   otherwise, indicate bad settings via 'invalid'.
   */
  bool validate(Json::Value* invalid) const;

  /** A simple way to update a specific setting.
   */
  Value& operator[](std::string key);

  /** Called by ctor, but you can use this to reset settings_.
   * \pre 'settings' != NULL (but Json::null is fine)
   * \remark Defaults:
   * \snippet src/lib_json/json_reader.cpp CharReaderBuilderStrictMode
   */
  static void setDefaults(Json::Value* settings);
  /** Same as old Features::strictMode().
   * \pre 'settings' != NULL (but Json::null is fine)
   * \remark Defaults:
   * \snippet src/lib_json/json_reader.cpp CharReaderBuilderDefaults
   */
  static void strictMode(Json::Value* settings);
};

/** Consume entire stream and use its begin/end.
  * Someday we might have a real StreamReader, but for now this
  * is convenient.
  */
bool JSON_API parseFromStream(
    CharReader::Factory const&,
    std::istream&,
    Value* root, std::string* errs);

/** \brief Read from 'sin' into 'root'.

 Always keep comments from the input JSON.

 This can be used to read a file into a particular sub-object.
 For example:
 \code
 Json::Value root;
 cin >> root["dir"]["file"];
 cout << root;
 \endcode
 Result:
 \verbatim
 {
 "dir": {
     "file": {
     // The input stream JSON would be nested here.
     }
 }
 }
 \endverbatim
 \throw std::exception on parse error.
 \see Json::operator<<()
*/
JSON_API std::istream& operator>>(std::istream&, Value&);

} // namespace Json

#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)

#endif // CPPTL_JSON_READER_H_INCLUDED
// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef JSON_WRITER_H_INCLUDED
#define JSON_WRITER_H_INCLUDED

#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)

// Disable warning C4251: <data member>: <type> needs to have dll-interface to
// be used by...
#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)

namespace Json {

class Value;

/**

Usage:
\code
  using namespace Json;
  void writeToStdout(StreamWriter::Factory const& factory, Value const& value) {
    std::unique_ptr<StreamWriter> const writer(
      factory.newStreamWriter());
    writer->write(value, &std::cout);
    std::cout << std::endl;  // add lf and flush
  }
\endcode
*/
class JSON_API StreamWriter {
protected:
  std::ostream* sout_;  // not owned; will not delete
public:
  StreamWriter();
  virtual ~StreamWriter();
  /** Write Value into document as configured in sub-class.
      Do not take ownership of sout, but maintain a reference during function.
      \pre sout != NULL
      \return zero on success (For now, we always return zero, so check the stream instead.)
      \throw std::exception possibly, depending on configuration
   */
  virtual int write(Value const& root, std::ostream* sout) = 0;

  /** \brief A simple abstract factory.
   */
  class JSON_API Factory {
  public:
    virtual ~Factory();
    /** \brief Allocate a CharReader via operator new().
     * \throw std::exception if something goes wrong (e.g. invalid settings)
     */
    virtual StreamWriter* newStreamWriter() const = 0;
  };  // Factory
};  // StreamWriter

/** \brief Write into stringstream, then return string, for convenience.
 * A StreamWriter will be created from the factory, used, and then deleted.
 */
std::string JSON_API writeString(StreamWriter::Factory const& factory, Value const& root);


/** \brief Build a StreamWriter implementation.

Usage:
\code
  using namespace Json;
  Value value = ...;
  StreamWriterBuilder builder;
  builder["commentStyle"] = "None";
  builder["indentation"] = "   ";  // or whatever you like
  std::unique_ptr<Json::StreamWriter> writer(
      builder.newStreamWriter());
  writer->write(value, &std::cout);
  std::cout << std::endl;  // add lf and flush
\endcode
*/
class JSON_API StreamWriterBuilder : public StreamWriter::Factory {
public:
  // Note: We use a Json::Value so that we can add data-members to this class
  // without a major version bump.
  /** Configuration of this builder.
    Available settings (case-sensitive):
    - "commentStyle": "None" or "All"
    - "indentation":  "<anything>"
    - "enableYAMLCompatibility": false or true
      - slightly change the whitespace around colons
    - "dropNullPlaceholders": false or true
      - Drop the "null" string from the writer's output for nullValues.
        Strictly speaking, this is not valid JSON. But when the output is being
        fed to a browser's Javascript, it makes for smaller output and the
        browser can handle the output just fine.

    You can examine 'settings_` yourself
    to see the defaults. You can also write and read them just like any
    JSON Value.
    \sa setDefaults()
    */
  Json::Value settings_;

  StreamWriterBuilder();
  virtual ~StreamWriterBuilder();

  /**
   * \throw std::exception if something goes wrong (e.g. invalid settings)
   */
  virtual StreamWriter* newStreamWriter() const;

  /** \return true if 'settings' are legal and consistent;
   *   otherwise, indicate bad settings via 'invalid'.
   */
  bool validate(Json::Value* invalid) const;
  /** A simple way to update a specific setting.
   */
  Value& operator[](std::string key);

  /** Called by ctor, but you can use this to reset settings_.
   * \pre 'settings' != NULL (but Json::null is fine)
   * \remark Defaults:
   * \snippet src/lib_json/json_writer.cpp StreamWriterBuilderDefaults
   */
  static void setDefaults(Json::Value* settings);
};

/** \brief Abstract class for writers.
 * \deprecated Use StreamWriter. (And really, this is an implementation detail.)
 */
class JSON_API Writer {
public:
  virtual ~Writer();

  virtual std::string write(const Value& root) = 0;
};

/** \brief Outputs a Value in <a HREF="http://www.json.org">JSON</a> format
 *without formatting (not human friendly).
 *
 * The JSON document is written in a single line. It is not intended for 'human'
 *consumption,
 * but may be usefull to support feature such as RPC where bandwith is limited.
 * \sa Reader, Value
 * \deprecated Use StreamWriterBuilder.
 */
class JSON_API FastWriter : public Writer {

public:
  FastWriter();
  virtual ~FastWriter() {}

  void enableYAMLCompatibility();

  /** \brief Drop the "null" string from the writer's output for nullValues.
   * Strictly speaking, this is not valid JSON. But when the output is being
   * fed to a browser's Javascript, it makes for smaller output and the
   * browser can handle the output just fine.
   */
  void dropNullPlaceholders();

  void omitEndingLineFeed();

public: // overridden from Writer
  virtual std::string write(const Value& root);

private:
  void writeValue(const Value& value);

  std::string document_;
  bool yamlCompatiblityEnabled_;
  bool dropNullPlaceholders_;
  bool omitEndingLineFeed_;
};

/** \brief Writes a Value in <a HREF="http://www.json.org">JSON</a> format in a
 *human friendly way.
 *
 * The rules for line break and indent are as follow:
 * - Object value:
 *     - if empty then print {} without indent and line break
 *     - if not empty the print '{', line break & indent, print one value per
 *line
 *       and then unindent and line break and print '}'.
 * - Array value:
 *     - if empty then print [] without indent and line break
 *     - if the array contains no object value, empty array or some other value
 *types,
 *       and all the values fit on one lines, then print the array on a single
 *line.
 *     - otherwise, it the values do not fit on one line, or the array contains
 *       object or non empty array, then print one value per line.
 *
 * If the Value have comments then they are outputed according to their
 *#CommentPlacement.
 *
 * \sa Reader, Value, Value::setComment()
 * \deprecated Use StreamWriterBuilder.
 */
class JSON_API StyledWriter : public Writer {
public:
  StyledWriter();
  virtual ~StyledWriter() {}

public: // overridden from Writer
  /** \brief Serialize a Value in <a HREF="http://www.json.org">JSON</a> format.
   * \param root Value to serialize.
   * \return String containing the JSON document that represents the root value.
   */
  virtual std::string write(const Value& root);

private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);

  typedef std::vector<std::string> ChildValues;

  ChildValues childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

/** \brief Writes a Value in <a HREF="http://www.json.org">JSON</a> format in a
 human friendly way,
     to a stream rather than to a string.
 *
 * The rules for line break and indent are as follow:
 * - Object value:
 *     - if empty then print {} without indent and line break
 *     - if not empty the print '{', line break & indent, print one value per
 line
 *       and then unindent and line break and print '}'.
 * - Array value:
 *     - if empty then print [] without indent and line break
 *     - if the array contains no object value, empty array or some other value
 types,
 *       and all the values fit on one lines, then print the array on a single
 line.
 *     - otherwise, it the values do not fit on one line, or the array contains
 *       object or non empty array, then print one value per line.
 *
 * If the Value have comments then they are outputed according to their
 #CommentPlacement.
 *
 * \param indentation Each level will be indented by this amount extra.
 * \sa Reader, Value, Value::setComment()
 * \deprecated Use StreamWriterBuilder.
 */
class JSON_API StyledStreamWriter {
public:
  StyledStreamWriter(std::string indentation = "\t");
  ~StyledStreamWriter() {}

public:
  /** \brief Serialize a Value in <a HREF="http://www.json.org">JSON</a> format.
   * \param out Stream to write to. (Can be ostringstream, e.g.)
   * \param root Value to serialize.
   * \note There is no point in deriving from Writer, since write() should not
   * return a value.
   */
  void write(std::ostream& out, const Value& root);

private:
  void writeValue(const Value& value);
  void writeArrayValue(const Value& value);
  bool isMultineArray(const Value& value);
  void pushValue(const std::string& value);
  void writeIndent();
  void writeWithIndent(const std::string& value);
  void indent();
  void unindent();
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  bool hasCommentForValue(const Value& value);
  static std::string normalizeEOL(const std::string& text);

  typedef std::vector<std::string> ChildValues;

  ChildValues childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

#if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(Int value);
std::string JSON_API valueToString(UInt value);
#endif // if defined(JSON_HAS_INT64)
std::string JSON_API valueToString(LargestInt value);
std::string JSON_API valueToString(LargestUInt value);
std::string JSON_API valueToString(double value);
std::string JSON_API valueToString(bool value);
std::string JSON_API valueToQuotedString(const char* value);

/// \brief Output using the StyledStreamWriter.
/// \see Json::operator>>()
JSON_API std::ostream& operator<<(std::ostream&, const Value& root);

} // namespace Json

#if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)
#pragma warning(pop)
#endif // if defined(JSONCPP_DISABLE_DLL_INTERFACE_WARNING)

#endif // JSON_WRITER_H_INCLUDED

#endif // JSON_JSON_H_INCLUDED
// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef CPPTL_JSON_ASSERTIONS_H_INCLUDED
#define CPPTL_JSON_ASSERTIONS_H_INCLUDED


#if !defined(JSON_IS_AMALGAMATION)
#endif // if !defined(JSON_IS_AMALGAMATION)

/** It should not be possible for a maliciously designed file to
 *  cause an abort() or seg-fault, so these macros are used only
 *  for pre-condition violations and internal logic errors.
 */
#if JSON_USE_EXCEPTION

// @todo <= add detail about condition in exception
# define JSON_ASSERT(condition)                                                 {if (!(condition)) {Json::throwLogicError( "assert json failed" );}}

# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     Json::throwLogicError(oss.str());                                           abort();                                                                    }

#else // JSON_USE_EXCEPTION

# define JSON_ASSERT(condition) assert(condition)

// The call to assert() will show the failure message in debug builds. In
// release builds we abort, for a core-dump or debugger.
# define JSON_FAIL_MESSAGE(message)                                             {                                                                             std::ostringstream oss; oss << message;                                     assert(false && oss.str().c_str());                                         abort();                                                                    }


#endif

#define JSON_ASSERT_MESSAGE(condition, message)                                 if (!(condition)) {                                                           JSON_FAIL_MESSAGE(message);                                                 }

#endif // CPPTL_JSON_ASSERTIONS_H_INCLUDED

namespace Json {

// src: PC_PDB_2019 0x1414918a0
std::string codePointToUTF8(unsigned int cp) {
  std::string result;

  // based on description from http://en.wikipedia.org/wiki/UTF-8

  if (cp <= 0x7f) {
    result.resize(1);
    result[0] = static_cast<char>(cp);
  } else if (cp <= 0x7FF) {
    result.resize(2);
    result[1] = static_cast<char>(0x80 | (0x3f & cp));
    result[0] = static_cast<char>(0xC0 | (0x1f & (cp >> 6)));
  } else if (cp <= 0xFFFF) {
    result.resize(3);
    result[2] = static_cast<char>(0x80 | (0x3f & cp));
    result[1] = 0x80 | static_cast<char>((0x3f & (cp >> 6)));
    result[0] = 0xE0 | static_cast<char>((0xf & (cp >> 12)));
  } else if (cp <= 0x10FFFF) {
    result.resize(4);
    result[3] = static_cast<char>(0x80 | (0x3f & cp));
    result[2] = static_cast<char>(0x80 | (0x3f & (cp >> 6)));
    result[1] = static_cast<char>(0x80 | (0x3f & (cp >> 12)));
    result[0] = static_cast<char>(0xF0 | (0x7 & (cp >> 18)));
  }

  return result;
}

} // namespace Json
}   // namespace ns_Json_codePointToUTF8
#pragma pop_macro("CPPTL_AUTOLINK_DLL")
#pragma pop_macro("CPPTL_AUTOLINK_NAME")
#pragma pop_macro("CPPTL_JSON_ASSERTIONS_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_FEATURES_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_H_INCLUDED")
#pragma pop_macro("CPPTL_JSON_READER_H_INCLUDED")
#pragma pop_macro("JSONCPP_DEPRECATED")
#pragma pop_macro("JSONCPP_DISABLE_DLL_INTERFACE_WARNING")
#pragma pop_macro("JSON_API")
#pragma pop_macro("JSON_ASSERT")
#pragma pop_macro("JSON_ASSERT_MESSAGE")
#pragma pop_macro("JSON_AUTOLINK_H_INCLUDED")
#pragma pop_macro("JSON_CONFIG_H_INCLUDED")
#pragma pop_macro("JSON_FAIL_MESSAGE")
#pragma pop_macro("JSON_FORWARDS_H_INCLUDED")
#pragma pop_macro("JSON_HAS_INT64")
#pragma pop_macro("JSON_JSON_H_INCLUDED")
#pragma pop_macro("JSON_USE_CPPTL")
#pragma pop_macro("JSON_USE_EXCEPTION")
#pragma pop_macro("JSON_USE_INT64_DOUBLE_CONVERSION")
#pragma pop_macro("JSON_WRITER_H_INCLUDED")

// @f4 0x141491b60  jsoncpp/src/lib_json/jsoncpp.cpp:2879
namespace ns_Json_Value_compare {
extern "C" bool Json_Value_operator_lt(void* a, void* b);

extern "C" int Json_Value_compare(void* self, void* other)
{
    if (Json_Value_operator_lt(self, other)) {
        return -1;
    }
    return Json_Value_operator_lt(other, self) ? 1 : 0;
}
}   // namespace ns_Json_Value_compare

// @f4 0x141491da0  VC/xmemory0:605
namespace ns_std_allocator_Json_OurReader_ErrorInfo_construct {
// src: PC_PDB_2019 0x141491da0

namespace Json { namespace OurReader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::OurReader::ErrorInfo ErrorInfo;

void std_allocator_Json_OurReader_ErrorInfo_construct(std::allocator<ErrorInfo>& alloc, ErrorInfo* _Ptr, const ErrorInfo& _Val) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(alloc, _Ptr, _Val);
}
}   // namespace ns_std_allocator_Json_OurReader_ErrorInfo_construct

// @f4 0x141491df0  VC/xmemory0:605
namespace ns_std_allocator_Json_Reader_ErrorInfo_construct {
// src: PC_PDB_2019 0x141491df0

namespace Json { namespace Reader {
class ErrorInfo { public: ErrorInfo(const ErrorInfo& other); };
} }

typedef Json::Reader::ErrorInfo ErrorInfo;

void std_allocator_Json_Reader_ErrorInfo_construct(std::allocator<ErrorInfo>& alloc, ErrorInfo* _Ptr, const ErrorInfo& _Val) {
    std::allocator_traits<std::allocator<ErrorInfo> >::construct<ErrorInfo, const ErrorInfo&>(alloc, _Ptr, _Val);
}
}   // namespace ns_std_allocator_Json_Reader_ErrorInfo_construct

// @f4 0x141491f20  jsoncpp/src/lib_json/jsoncpp.cpp:1935
namespace ns_Json_OurReader_currentValue {
struct StackOutput
{
    uint8_t storage[0x18];
};

struct Node
{
    uint8_t unknown000[0x8];
    void*** table;
    uint64_t count;
};

struct Container
{
    Node** unknown000;
    uint8_t unknown008[0x8];
    uint64_t hash;
};

void* std_deque_Json_Value_std_allocator_Json_Value_end(void* object, StackOutput* output);
Container* std_Deque_iterator_operator_sub(void* intermediate, StackOutput* output, int flags);

void* Json_OurReader_currentValue(void* object)
{
    StackOutput firstOutput;
    StackOutput secondOutput;
    void* intermediate = std_deque_Json_Value_std_allocator_Json_Value_end(object, &firstOutput);
    Container* container = std_Deque_iterator_operator_sub(intermediate, &secondOutput, 1);
    Node** handle = container->unknown000;
    Node* node = handle ? *handle : nullptr;
    uint64_t count = node->count;
    uint64_t hash = container->hash;
    void*** table = node->table;
    uint64_t bucket = (hash >> 1) & (count - 1);
    uint64_t slot = hash & 1;
    return table[bucket][slot];
}
}   // namespace ns_Json_OurReader_currentValue

// @f4 0x141491f80  jsoncpp/src/lib_json/jsoncpp.cpp:972
namespace ns_Json_Reader_currentValue {
struct StackOutput
{
    uint8_t storage[0x18];
};

struct Node
{
    uint8_t unknown000[0x8];
    void*** table;
    uint64_t count;
};

struct Container
{
    Node** unknown000;
    uint8_t unknown008[0x8];
    uint64_t hash;
};

void* std_deque_Json_Value_std_allocator_Json_Value_end(void* object, StackOutput* output);
Container* std_Deque_iterator_operator_sub(void* intermediate, StackOutput* output, int flags);

void* Json_Reader_currentValue(void* object)
{
    StackOutput firstOutput;
    StackOutput secondOutput;
    void* intermediate = std_deque_Json_Value_std_allocator_Json_Value_end(object, &firstOutput);
    Container* container = std_Deque_iterator_operator_sub(intermediate, &secondOutput, 1);
    Node** handle = container->unknown000;
    Node* node = handle ? *handle : nullptr;
    uint64_t count = node->count;
    uint64_t hash = container->hash;
    void*** table = node->table;
    uint64_t bucket = (hash >> 1) & (count - 1);
    uint64_t slot = hash & 1;
    return table[bucket][slot];
}
}   // namespace ns_Json_Reader_currentValue

// @f4 0x141492c00  jsoncpp/src/lib_json/jsoncpp.cpp:1698
namespace ns_Json_OurReader_decodeNumber_Value {
// src: PC_PDB_2019 0x141492c00
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::decodeNumber)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  Value(long long value) { initBasic(intValue); value_.int_ = value; }
  Value(unsigned long long value) { initBasic(uintValue); value_.uint_ = value; }
  Value(const Value& other);
  Value& operator=(Value other);
  ~Value();
private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  class Token {
  public:
    int type_;
    Location start_;
    Location end_;
  };
  bool decodeNumber(Token& token, Value& decoded);
private:
  bool decodeDouble(Token& token, Value& decoded);
};

bool OurReader::decodeNumber(Token& token, Value& decoded) {
  Location current = token.start_;
  bool isNegative = *current == '-';
  unsigned long long maxIntegerValue;
  if (isNegative) {
    ++current;
    maxIntegerValue = 0x8000000000000000ULL;
  } else
    maxIntegerValue = 0xffffffffffffffffULL;
  unsigned long long threshold = maxIntegerValue / 10;
  unsigned long long value = 0;
  while (current < token.end_) {
    Char c = *current++;
    if (c < '0' || c > '9')
      return decodeDouble(token, decoded);
    unsigned int digit(c - '0');
    if (value >= threshold) {
      if (value > threshold || current != token.end_ || digit > maxIntegerValue % 10) {
        return decodeDouble(token, decoded);
      }
    }
    value = value * 10 + digit;
  }
  if (isNegative)
    decoded = -(long long)(value);
  else if (value <= (unsigned long long)(0x7fffffff))
    decoded = (long long)(value);
  else
    decoded = value;
  return true;
}
}
}   // namespace ns_Json_OurReader_decodeNumber_Value

// @f4 0x141492f10  jsoncpp/src/lib_json/jsoncpp.cpp:735
namespace ns_Json_Reader_decodeNumber_Value {
// src: PC_PDB_2019 0x141492f10
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::decodeNumber)

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };
class Value {
public:
  Value(long long value) { initBasic(intValue); value_.int_ = value; }
  Value(unsigned long long value) { initBasic(uintValue); value_.uint_ = value; }
  Value(const Value& other);
  Value& operator=(Value other);
  ~Value();
private:
  void initBasic(ValueType type, bool allocated = false) {
    type_ = type;
    allocated_ = allocated;
    comments_ = 0;
    start_ = 0;
    limit_ = 0;
  }
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  void* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  class Token {
  public:
    int type_;
    Location start_;
    Location end_;
  };
  bool decodeNumber(Token& token, Value& decoded);
private:
  bool decodeDouble(Token& token, Value& decoded);
};

bool Reader::decodeNumber(Token& token, Value& decoded) {
  Location current = token.start_;
  bool isNegative = *current == '-';
  unsigned long long maxIntegerValue;
  if (isNegative) {
    ++current;
    maxIntegerValue = 0x8000000000000000ULL;
  } else
    maxIntegerValue = 0xffffffffffffffffULL;
  unsigned long long threshold = maxIntegerValue / 10;
  unsigned long long value = 0;
  while (current < token.end_) {
    Char c = *current++;
    if (c < '0' || c > '9')
      return decodeDouble(token, decoded);
    unsigned int digit(c - '0');
    if (value >= threshold) {
      if (value > threshold || current != token.end_ || digit > maxIntegerValue % 10) {
        return decodeDouble(token, decoded);
      }
    }
    value = value * 10 + digit;
  }
  if (isNegative)
    decoded = -(long long)(value);
  else if (value <= (unsigned long long)(0x7fffffff))
    decoded = (long long)(value);
  else
    decoded = value;
  return true;
}
}
}   // namespace ns_Json_Reader_decodeNumber_Value

// @f4 0x141494d70  jsoncpp/src/lib_json/jsoncpp.cpp:3263
unsigned int Json_Value_size(void* object);

// src: modding community (jsoncpp Json::Value layout: the type byte at +8)
struct Value_141494d70 {
    void* value;         // 00
    unsigned char type;  // 08
};

// src: modding community (Json::Value::empty shape): null, arrays and objects are empty when they have no members. Name unknown.
bool Json_Value_empty(Value_141494d70* value)
{
    unsigned char type = value->type;
    if (type == 0 || (unsigned char)(type - 6) <= 1) {
        return Json_Value_size(value) == 0;
    }
    return false;
}

// @f4 0x141494eb0  VC/vector:996
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_end_jsoncpp {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_Json_PathArgument_std_allocator_Json_PathArgument_end_jsoncpp(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_end_jsoncpp

// @f4 0x141494ec0  VC/vector:991
namespace ns_std_vector_end_basic_string {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end_basic_string(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_end_basic_string

// @f4 0x141494ed0  VC/vector:996
namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_end_jsoncpp_2 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_Json_PathArgument_std_allocator_Json_PathArgument_end_jsoncpp_2(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_Json_PathArgument_std_allocator_Json_PathArgument_end_jsoncpp_2
