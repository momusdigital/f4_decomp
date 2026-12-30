// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <float.h>
#include <stdarg.h>
#include <new>
#include <stddef.h>
#include "shared/MovieDefRootNode.h"
#include "enums/Scaleform_GFx.h"
#include "enums/Scaleform_GFx_AS3_Abc.h"
#include "enums/Scaleform_GFx_AS3_TR.h"

// @f4 0x1420b3590  Scaleform/kernel/sf_array.h:452
namespace ns_Scaleform_ArrayBase_IsEmpty_ArrayDataDH {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_ArrayBase_IsEmpty_ArrayDataDH(Object* apArg1)
{
    return (apArg1->m8 == 0);
}
}   // namespace ns_Scaleform_ArrayBase_IsEmpty_ArrayDataDH

// @f4 0x1420b35a0  Scaleform/kernel/sf_hash.h:1291
namespace ns_Scaleform_Hash_IsEmpty {
struct UnknownData
{
    uint64_t unknown000;
};

struct Container
{
    UnknownData* data;
};

bool Scaleform_Hash_IsEmpty(const Container* object)
{
    UnknownData* data = object->data;
    if (data != nullptr && data->unknown000 != 0)
        return false;
    return true;
}
}   // namespace ns_Scaleform_Hash_IsEmpty

// @f4 0x1420b35c0  Scaleform/kernel/sf_hash.h:254
namespace ns_Scaleform_HashSetBase_IsEmpty_MultinameHash {
namespace Scaleform {
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };
    bool IsEmpty() const;
    TableType* pTable;
};
}

struct Key;
struct HashF;
struct AltHashF;
struct Alloc;
struct EntryT;

// Scaleform::HashSetBase<...>::IsEmpty (MultinameHash<ClassTraits::Traits*> instantiation)
template <>
bool Scaleform::HashSetBase<Key, HashF, AltHashF, Alloc, EntryT>::IsEmpty() const {
    return pTable == 0 || pTable->EntryCount == 0;
}
}   // namespace ns_Scaleform_HashSetBase_IsEmpty_MultinameHash

// @f4 0x1420b35e0  Scaleform/kernel/sf_hash.h:254
bool Scaleform_HashSetBase_IsEmpty(int64_t *self)
{

  self = (int64_t *)*self;
  if ((self == (int64_t *)0x0) || (*self == 0)) {
    return (1);
  }
  return 0;
}

// @f4 0x1420b3600  Scaleform/kernel/sf_hash.h:157
namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_ParagraphFormat {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedEntry_IsEmpty_ParagraphFormat(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_ParagraphFormat

// @f4 0x1420b3610  Scaleform/kernel/sf_hash.h:157
namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_TextFormat {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedEntry_IsEmpty_TextFormat(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_TextFormat

// @f4 0x1420b3620  Scaleform/kernel/sf_hash.h:157
namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_GASRefCountBase {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedEntry_IsEmpty_GASRefCountBase(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_GASRefCountBase

// @f4 0x1420b3630  Scaleform/kernel/sf_hash.h:157
namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_Instances {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedEntry_IsEmpty_Instances(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_Instances

// @f4 0x1420b3640  Scaleform/kernel/sf_hash.h:157
namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_ASString {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedEntry_IsEmpty_ASString(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedEntry_IsEmpty_ASString

// @f4 0x1420b3650  Scaleform/kernel/sf_hash.h:1238
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_ulong {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_ulong(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_ulong

// @f4 0x1420b3660  Scaleform/kernel/sf_hash.h:1238
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_GASRefCountBase {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_GASRefCountBase(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_GASRefCountBase

// @f4 0x1420b3670  Scaleform/kernel/sf_hash.h:1238
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_Object {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_Object(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_Object

// @f4 0x1420b3680  Scaleform/kernel/sf_hash.h:1238
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_AbcMultinameHash {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_AbcMultinameHash(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_AbcMultinameHash

// @f4 0x1420b3690  Scaleform/kernel/sf_hash.h:1238
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_ClassTraits {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_ClassTraits(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_ClassTraits

// @f4 0x1420b36a0  Scaleform/kernel/sf_hash.h:1238
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_bool {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_bool(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_bool

// @f4 0x1420b36b0  Scaleform/kernel/sf_hash.h:1238
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_Abc {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_Abc(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_Abc

// @f4 0x1420b36c0  Scaleform/kernel/sf_hash.h:121
namespace ns_Scaleform_HashsetEntry_IsEmpty {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetEntry_IsEmpty(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetEntry_IsEmpty

// @f4 0x1420b36d0  Scaleform/kernel/sf_hash.h:1203
namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_int {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_int(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_int

// @f4 0x1420b36e0  Scaleform/kernel/sf_hash.h:1203
namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_int64 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_int64(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_int64

// @f4 0x1420b36f0  Scaleform/kernel/sf_hash.h:1203
namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_MovieDefImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_MovieDefImpl(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_MovieDefImpl

// @f4 0x1420b3700  Scaleform/kernel/sf_hash.h:1203
namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_ulong {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_ulong(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_ulong

// @f4 0x1420b3710  Scaleform/kernel/sf_hash.h:1203
namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_MovieImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_MovieImpl(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_MovieImpl

// @f4 0x1420b3720  Scaleform/kernel/sf_hash.h:1203
namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEmpty_Value(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEmpty_Value

// @f4 0x1420b3730  Scaleform/gfx/as3/as3_vm.h:273
bool Scaleform_GFx_AS3_MultinameHash_IsEmpty(int64_t *self)
{

  self = (int64_t *)*self;
  if ((self == (int64_t *)0x0) || (*self == 0)) {
    return (1);
  }
  return 0;
}

// @f4 0x1420b3750  Scaleform/render/render_types2d.h:407
namespace ns_Scaleform_Render_Rect_float_IsEmpty {
struct Object
{
    float left;
    float top;
    float right;
    float bottom;
};

bool Scaleform_Render_Rect_float_IsEmpty(const Object* rect)
{
    if (rect->left >= rect->right || rect->top >= rect->bottom)
        return true;
    return false;
}
}   // namespace ns_Scaleform_Render_Rect_float_IsEmpty

// @f4 0x1420b3770  Scaleform/gfx/GFx_ASString.h:191
namespace ns_Scaleform_GFx_ASConstString_IsEmpty {
struct ASConstString;
struct ASStringNode;

struct ASConstString
{
    ASStringNode* m0; // +0x0
    bool IsEmpty();
};

struct ASStringNode
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


bool ASConstString::IsEmpty()
{
    return (m0->m20 == 0);
}
}   // namespace ns_Scaleform_GFx_ASConstString_IsEmpty

// @f4 0x1420b3780  Scaleform/render/render_shapedatadefs.h:224
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ShapeDataInterface_IsEmpty()
{
    return false;
}

// @f4 0x1420b3790  Scaleform/kernel/SF_String.h:216
bool Scaleform_String_IsEmpty(uint64_t *self)
{
  return (*(uint64_t *)(*self & 0xfffffffffffffffc) & 0x7fffffffffffffff) == 0;
}

// @f4 0x1420b37b0  Scaleform/kernel/SF_String.h:655
namespace ns_Scaleform_StringDataPtr_IsEmpty {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_StringDataPtr_IsEmpty(Object* apArg1)
{
    return (apArg1->m8 == 0);
}
}   // namespace ns_Scaleform_StringDataPtr_IsEmpty

// @f4 0x1420b37c0  Scaleform/gfx/as3/as3_vm.cpp:1872
namespace ns_Scaleform_GFx_AS3_VMAppDomain_IsEmpty {
struct VMAppDomain;
struct Object2;

struct VMAppDomain
{
    uint8_t pad0[0x30];
    Object2* ClassTraitsSet_Entries_mHash_pTable; // +0x30
    uint8_t pad38[0x10];
    void* ChildDomains_Data_Size; // +0x48
    uint8_t IsEmpty();
};

struct Object2
{
    void* m0; // +0x0
};


uint8_t VMAppDomain::IsEmpty()
{
    if (ClassTraitsSet_Entries_mHash_pTable != 0)
    {
        if (ClassTraitsSet_Entries_mHash_pTable->m0 != 0)
        {
            return 0;
        }
    }
    return (ChildDomains_Data_Size == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_IsEmpty

// @f4 0x1420b37e0  Scaleform/gfx/as3/as3_vm.h:979
extern unsigned char Scaleform_GFx_AS3_VMAppDomain_Enabled;

int Scaleform_GFx_AS3_VMAppDomain_IsEnabled()
{
    return Scaleform_GFx_AS3_VMAppDomain_Enabled;
}

// @f4 0x1420b37f0  Scaleform/gfx/as3/as3_vm.h:879
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned char value;
};
unsigned char Scaleform_GFx_AS3_XMLSupport_IsEnabled(const Record* record)
{
    return record->value;
}

// @f4 0x1420b3800  Scaleform/gfx/GFx_InteractiveObject.h:134
namespace ns_Scaleform_GFx_InteractiveObject_IsEnabledFlagSet {
struct InteractiveObject {
    uint8_t unk00[0xb8];
    uint32_t flags;
    bool IsEnabledFlagSet();
};

bool InteractiveObject::IsEnabledFlagSet()
{
    return (flags >> 4) & 1;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsEnabledFlagSet

// @f4 0x1420b3810  Scaleform/gfx/as3/as3_traits.h:100
namespace ns_Scaleform_GFx_AS3_Slots_CIterator_IsEnd {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Slots
{
public:
    uint64_t unknown000;
    uint8_t unknown008[0x10];
    uint64_t unknown018;

    struct CIterator
    {
        uint32_t Ind;
        uint8_t unknown004[4];
        const Slots* Parent;
    };
};

}
}
}

bool Scaleform_GFx_AS3_Slots_CIterator_IsEnd(const Scaleform::GFx::AS3::Slots::CIterator* object)
{
    const Scaleform::GFx::AS3::Slots* parent = object->Parent;
    uint32_t index = object->Ind;
    uint64_t end = parent->unknown018 + parent->unknown000;
    return (uint64_t)index >= end;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_CIterator_IsEnd

// @f4 0x1420b3830  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_int {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_int(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_int

// @f4 0x1420b3850  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_Function {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_Function(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_Function

// @f4 0x1420b3870  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_int64 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_int64(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_int64

// @f4 0x1420b3890  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_Object {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_Object(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_Object

// @f4 0x1420b38b0  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_AbcMultinameHash {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_AbcMultinameHash(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_AbcMultinameHash

// @f4 0x1420b38d0  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_MultinameHash {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_MultinameHash(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_MultinameHash

// @f4 0x1420b38f0  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_ASStringNodePtrHashFunc {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_ASStringNodePtrHashFunc(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_ASStringNodePtrHashFunc

// @f4 0x1420b3910  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_Abc {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_Abc(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_Abc

// @f4 0x1420b3930  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_GASRefCountBase {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_GASRefCountBase(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_GASRefCountBase

// @f4 0x1420b3950  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_GlobalObjectScript {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_GlobalObjectScript(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_GlobalObjectScript

// @f4 0x1420b3970  Scaleform/kernel/sf_hash.h:1239
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEndOfChain_GASRefCountBase {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEndOfChain_GASRefCountBase(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEndOfChain_GASRefCountBase

// @f4 0x1420b3980  Scaleform/kernel/sf_hash.h:1239
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEndOfChain_Object {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEndOfChain_Object(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEndOfChain_Object

// @f4 0x1420b3990  Scaleform/kernel/sf_hash.h:1239
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEndOfChain_MultinameHash {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEndOfChain_MultinameHash(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEndOfChain_MultinameHash

// @f4 0x1420b39a0  Scaleform/kernel/sf_hash.h:1204
namespace ns_Scaleform_HashsetNodeEntry_IsEndOfChain_MovieDefImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEndOfChain_MovieDefImpl(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEndOfChain_MovieDefImpl

// @f4 0x1420b39b0  Scaleform/kernel/sf_hash.h:1204
namespace ns_Scaleform_HashsetNodeEntry_IsEndOfChain_ASString {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetNodeEntry_IsEndOfChain_ASString(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_IsEndOfChain_ASString

// @f4 0x1420b39c0  Scaleform/gfx/as3/as3_codeexecute.h:426
namespace ns_Scaleform_GFx_AS3_SH2_1_Scaleform_GFx_AS3_Value_long_IsException {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};


bool Scaleform_GFx_AS3_SH2_1_Scaleform_GFx_AS3_Value_long_IsException(Object* apArg1)
{
    return (apArg1->m0 == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_1_Scaleform_GFx_AS3_Value_long_IsException

// @f4 0x1420b39d0  Scaleform/gfx/as3/as3_vm.h:2264
namespace ns_Scaleform_GFx_AS3_VM_IsException {
struct VM;

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    int IsException();
};


int VM::IsException()
{
    return ma8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsException

// @f4 0x1420b39e0  Scaleform/gfx/as3/as3_gc.h:485
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_IsExcluded {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x90];
    unsigned int m90; // +0x90
};


bool Scaleform_GFx_AS3_RefCountCollector_328_IsExcluded(Object2* apArg1, Object* ch)
{
    return (((unsigned int)(ch->m8 & 3)) > apArg1->m90);
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_IsExcluded

// @f4 0x1420b3a00  Scaleform/gfx/as3/as3_traits.h:418
namespace ns_Scaleform_GFx_AS3_Traits_IsFinal {
// src: PC_PDB_2019 0x1420b3a00
//
// Reports whether the class traits are marked final.

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class Traits {
            public:
                unsigned char pad_0000[0x70];
                unsigned __int64 Flags;   // +0x70

                bool IsFinal() const;
            };
        }
    }
}

bool Scaleform::GFx::AS3::Traits::IsFinal() const
{
    return ((Flags >> 6) & 1) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_IsFinal

// @f4 0x1420b3a10  Scaleform/gfx/as3/abc/as3_abc_type.h:412
namespace ns_Scaleform_GFx_AS3_ClassInfo_IsFinalType {
struct TypeInfo {
    uint32_t flags;
};

struct ClassInfo {
    TypeInfo* Type;
    uint32_t IsFinalType();
};

uint32_t ClassInfo::IsFinalType()
{
    return (Type->flags >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassInfo_IsFinalType

// @f4 0x1420b3a20  Scaleform/gfx/as3/abc/as3_abc_type.h:367
namespace ns_Scaleform_GFx_AS3_TypeInfo_IsFinalType {
struct TypeInfo {
    uint32_t flags;
    bool IsFinalType();
};

bool TypeInfo::IsFinalType()
{
    return (flags >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_TypeInfo_IsFinalType

// @f4 0x1420b3a30  Scaleform/gfx/as3/as3_avmdisplayobj.h:211
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_IsFirstFrameCalledFlagSet {
struct AvmDisplayObj {
    uint8_t unk00[0x30];
    uint8_t flags;
    uint32_t IsFirstFrameCalledFlagSet() const;
};

uint32_t AvmDisplayObj::IsFirstFrameCalledFlagSet() const
{
    return (flags >> 1) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_IsFirstFrameCalledFlagSet

// @f4 0x1420b3a40  Scaleform/gfx/as3/as3_vm.cpp:5056
namespace ns_Scaleform_GFx_AS3_VM_IsFixedNumType_AS3_All {
struct Traits;

struct Inner
{
    char pad[0xc8];
    Traits* pTarget;      // 0xc8
};

struct Traits
{
    char pad[0x70];
    uint8_t flags;      // 0x70
};

struct VM
{
    char pad[0x200];
    Inner* pFirst;      // 0x200
    Inner* pSecond;     // 0x208

    bool Scaleform_GFx_AS3_VM_IsFixedNumType_AS3_All(Traits* p);
};

bool VM::Scaleform_GFx_AS3_VM_IsFixedNumType_AS3_All(Traits* tr)
{
    if ((uint8_t)(~(tr->flags >> 5)) & 1)
    {
        bool found = false;
        if (tr == pFirst->pTarget)
            found = true;
        else if (tr == pSecond->pTarget)
            found = true;
        return found;
    }
    bool match = false;
    if (tr == (Traits*)pFirst)
        match = true;
    else if (tr == (Traits*)pSecond)
        match = true;
    return match;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsFixedNumType_AS3_All

// @f4 0x1420b3aa0  Scaleform/gfx/as3/as3_vm.cpp:5043
namespace ns_Scaleform_GFx_AS3_VM_IsFixedNumType_ClassTraits {
struct VM
{
    uint8_t unk000[0x200];
    void* first;
    void* second;
    bool IsFixedNumType(void* value);
};

bool VM::IsFixedNumType(void* tr)
{
    bool result = false;
    if (tr == first)
        return true;
    if (tr == second)
        result = true;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsFixedNumType_ClassTraits

// @f4 0x1420b3ad0  Scaleform/gfx/as3/as3_vm.cpp:5030
namespace ns_Scaleform_GFx_AS3_VM_IsFixedNumType_InstanceTraits {
struct Object {
    uint64_t unk00[0x19];
    void* key;
};

struct VM {
    uint64_t unk00[0x40];
    Object* first;
    Object* second;
    bool IsFixedNumType(void* key);
};

bool VM::IsFixedNumType(void* tr)
{
    bool result = false;
    if (tr == first->key)
        return true;
    if (tr == second->key)
        result = true;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsFixedNumType_InstanceTraits

// @f4 0x1420b3b10  Scaleform/gfx/gfx_player.h:617
struct DisplayInfo;

struct DisplayInfo
{
    uint8_t pad0[0xd4];
    unsigned short VarsSet; // +0xd4
    bool IsFlagSet(unsigned int apArg2);
};


bool DisplayInfo::IsFlagSet(unsigned int apArg2)
{
    return ((apArg2 & VarsSet) != 0);
}

// @f4 0x1420b3b20  Scaleform/gfx/as3/as3_avmbutton.h:112
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmButton_IsFocusEnabled()
{
    return true;
}

// @f4 0x1420b3b24
namespace ns_Scaleform_GFx_AS3_AvmButton_IsFocusEnabled_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmButton_IsFocusEnabled();
    char pad[0x8];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmButton_IsFocusEnabled();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420b3b24
    virtual void Scaleform_GFx_AS3_AvmButton_IsFocusEnabled();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_IsFocusEnabled_AS3_All_2

// @f4 0x1420b3b30  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:102
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmDisplayObjContainer_IsFocusEnabled()
{
    return false;
}

// @f4 0x1420b3b34
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_IsFocusEnabled_AS3_All_2 {
// src: reasoned from the secondary interface adjustment at 0x1420b3b34
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct PrimaryInterface
{
    virtual void Scaleform_GFx_AS3_AvmDisplayObjContainer_IsFocusEnabled() = 0;
    unsigned long RefCount;
};

struct SecondaryInterface
{
    virtual void Scaleform_GFx_AS3_AvmDisplayObjContainer_IsFocusEnabled() = 0;
};

// Both interfaces dispatch to the same override.
template <class Interface>
struct InterfaceOwner : PrimaryInterface, Interface
{
    InterfaceOwner() {}
    virtual void Scaleform_GFx_AS3_AvmDisplayObjContainer_IsFocusEnabled();
};

template InterfaceOwner<SecondaryInterface>::InterfaceOwner();

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_IsFocusEnabled_AS3_All_2

// @f4 0x1420b3b40  Scaleform/gfx/as3/as3_avmsprite.cpp:597
namespace ns_Scaleform_GFx_AS3_AvmSprite_IsFocusEnabled_AS3_All {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_AvmSprite.cpp (IsFocusEnabled).
// Vtable slots from the game's own calls: ActsAsButton is slot 12 ([vptr+0x60]), IsTabable slot 21 ([vptr+0xa8]).

struct AvmSprite {
    char pad_0x28[0x28];            // vptr sits at +0x0, so 0x28 more puts the flags at +0x30
    unsigned char Flags30;          // +0x30, bit 0 = button mode (the game's `test byte [rcx+0x30], 1`)

    virtual bool v00();
    virtual bool v01();
    virtual bool v02();
    virtual bool v03();
    virtual bool v04();
    virtual bool v05();
    virtual bool v06();
    virtual bool v07();
    virtual bool v08();
    virtual bool v09();
    virtual bool v10();
    virtual bool v11();
    virtual bool ActsAsButton() const;      // slot 12
    virtual bool v13();
    virtual bool v14();
    virtual bool v15();
    virtual bool v16();
    virtual bool v17();
    virtual bool v18();
    virtual bool v19();
    virtual bool v20();
    virtual bool IsTabable() const;         // slot 21

    bool IsButtonMode() const { return (Flags30 & 1) != 0; }

    bool IsFocusEnabled(int fmt) const;
};

bool AvmSprite::IsFocusEnabled(int fmt) const
{
    switch (fmt)
    {
    case Scaleform::GFx::GFx_FocusMovedByAS:  return true;                       // GFx_FocusMovedByAS
    case Scaleform::GFx::GFx_FocusMovedByMouse:  return IsButtonMode() || IsTabable();   // GFx_FocusMovedByMouse
    default: ;
    }
    return ActsAsButton();
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_IsFocusEnabled_AS3_All

// @f4 0x1420b3b84
namespace ns_Scaleform_GFx_AS3_AvmSprite_IsFocusEnabled_AS3_All_2 {
namespace Scaleform {
namespace GFx {
enum FocusMovedType { FMT_None = 0 };
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
    char pad[0x8];
};

struct AvmSpriteSecondaryBase {
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x1420b3b84
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_IsFocusEnabled_AS3_All_2

// @f4 0x1420b3b90
namespace ns_Scaleform_GFx_AS3_AvmSprite_IsFocusEnabled_AS3_All_3 {
// src: PC_PDB_2019 0x1420b3b90
// The focus query forwards to AvmSprite through a secondary base.
namespace Scaleform {
namespace GFx {
enum FocusMovedType : int;

namespace AS3 {
// src: reasoned from the base adjustment and the focus query
struct SpriteBinding
{
    virtual bool IsFocusEnabled(FocusMovedType movedType) const = 0;
    void* displayObject;
    void* scriptObject;
};

struct FocusInterface
{
    virtual bool IsFocusEnabled(FocusMovedType movedType) const = 0;
};

class AvmSprite : public SpriteBinding, public FocusInterface
{
public:
    template <class T>
    AvmSprite(T* display, void* script)
    {
        displayObject = display;
        scriptObject = script;
    }
    virtual bool IsFocusEnabled(FocusMovedType movedType) const;
};

// Instantiate the binding constructor to emit the secondary focus override.
template AvmSprite::AvmSprite(void*, void*);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_IsFocusEnabled_AS3_All_3

// @f4 0x1420b3ba0  Scaleform/gfx/as3/as3_avmtextfield.h:149
extern uint64_t Scaleform_GFx_TextField_IsReadOnly(uint64_t);

bool Scaleform_GFx_AS3_AvmTextField_IsFocusEnabled(int64_t self,int fmt)
{
  char readOnly;

  if (fmt == 2) {
    readOnly = (char)Scaleform_GFx_TextField_IsReadOnly((uint64_t)(*(uint64_t *)(self + -0x20)));
    return readOnly == '\0';
  }
  return true;
}

// @f4 0x1420b3bc4
namespace ns_Scaleform_GFx_AS3_AvmTextField_IsFocusEnabled_AS3_All_2 {
namespace Scaleform {
namespace GFx {
enum FocusMovedType { FMT_None = 0 };
namespace AS3 {

struct AvmTextFieldPrimaryBase {
    virtual ~AvmTextFieldPrimaryBase();
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
    char pad[0x8];
};

struct AvmTextFieldSecondaryBase {
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
};

class AvmTextField : public AvmTextFieldPrimaryBase, public AvmTextFieldSecondaryBase {
public:
    // src: RTTI 0x1420b3bc4
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmTextField>();
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_IsFocusEnabled_AS3_All_2

// @f4 0x1420b3bd0  Scaleform/gfx/as3/as3_avmstage.h:70
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Stage_IsFocusEnabled()
{
    return false;
}

// @f4 0x1420b3be0  Scaleform/render/text/Text_Core.h:321
namespace ns_Scaleform_Render_Text_TextFormat_IsFontHandleSet {
namespace Scaleform
{
namespace Render
{
namespace Text
{

class TextFormat
{
public:
    bool IsFontHandleSet() const;
};

enum
{
    PresentFontHandle = 0x0800
};

// src: PC_PDB_2019 0x1420b3be0
bool TextFormat::IsFontHandleSet() const
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x4a) & PresentFontHandle) != 0;
}

}
}
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_IsFontHandleSet

// @f4 0x1420b3bf0  Scaleform/gfx/as3/as3_object.h:323
namespace ns_Scaleform_GFx_AS3_PropRef_IsFound {
// A property reference resolves when its value carries a type tag and the
// tagged pointer in the reference is neither a null nor a sentinel value.
// src: PC_PDB_2019 0x1420b3bf0
namespace Scaleform { namespace GFx { namespace AS3 {

class SlotInfo;
class Object;

class Value
{
public:
	uint32_t Type;      // 0x00
	uint32_t Pad04;     // 0x04
	uint64_t Data08;    // 0x08
	uint64_t Data10;    // 0x10
	uint64_t Data18;    // 0x18
};

class PropRef
{
public:
	union
	{
		const SlotInfo* pSI;      // 0x00
		Value*          pValue;   // 0x00
		Object*         pObject;  // 0x00
	};
	uint64_t SlotIndex;           // 0x08
	Value    This;                // 0x10

	bool IsFound() const;
};

bool PropRef::IsFound() const
{
	return (This.Type & 0x1f) != 0
		&& (!((uint8_t)(uintptr_t)pSI & 1) || ((uintptr_t)pSI & ~(uintptr_t)1) != 0)
		&& (!((uint8_t)((uintptr_t)pSI >> 1) & 1) || ((uintptr_t)pSI & ~(uintptr_t)2) != 0);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_IsFound

// @f4 0x1420b3c20  Scaleform/gfx/as3/as3_value.h:1367
namespace ns_Scaleform_GFx_AS3_Value_IsFunction_AS3_All {
struct Value;

struct Value
{
    int m0; // +0x0
    bool IsFunction();
};


bool Value::IsFunction()
{
    return ((m0 & 0x1f) == 0xe);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsFunction_AS3_All

// @f4 0x1420b3c30  Scaleform/gfx/as3/as3_value.h:1366
namespace ns_Scaleform_GFx_AS3_Value_IsFunction_KindType {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        K_Undefined = 0,
        K_Null,
        K_Boolean,
        K_Integer,
        K_Number,
        K_String,
        K_Object,
        K_MovieClip,
        K_Function = 14
    };

    static bool IsFunction(KindType k);
};

// src: PC_PDB_2019 0x1420b3c30
bool Value::IsFunction(KindType k)
{
    return k == K_Function;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_IsFunction_KindType

// @f4 0x1420b3c40  Scaleform/gfx/as3/as3_value.h:1428
// src: PC_PDB_2019 0x1420b3c40
// The helper has no name in the development build's symbols; it tests the
// five-bit kind stored in the first word of the argument.

extern "C" bool Scaleform_GFx_AS3_Value_IsGarbageCollectable(const int* value)
{
    return (*value & 0x1F) > 0x0A;
}

// @f4 0x1420b3c50  Scaleform/gfx/as3/as3_slot.h:192
bool Scaleform_GFx_AS3_SlotInfo_IsGetter(const uint32_t* value)
{
    int field = (int)(*value << 17) >> 27;
    return field == 12 || field == 14;
}

// @f4 0x1420b3c70  Scaleform/gfx/as3/as3_traits.cpp:232
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Traits_IsGlobal()
{
    return false;
}

// @f4 0x1420b3c80  Scaleform/gfx/GFx_TextField.h:200
namespace ns_Scaleform_GFx_TextField_IsHtml {
struct TextField {
    uint8_t unk00[0xfc];
    uint32_t flags;
    uint32_t IsHtml();
};

uint32_t TextField::IsHtml()
{
    return (flags >> 1) & 1;
}
}   // namespace ns_Scaleform_GFx_TextField_IsHtml

// @f4 0x1420b3c90  Scaleform/gfx/as3/as3_gc.h:547
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_IsInCollect {
struct UnkObject {
    uint8_t unk00[0x94];
    uint8_t flags;
};

uint32_t Scaleform_GFx_AS3_RefCountCollector_328_IsInCollect(const UnkObject* obj)
{
    return (obj->flags >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_IsInCollect

// @f4 0x1420b3ca0  Scaleform/gfx/as3/as3_vm.h:2453
namespace ns_Scaleform_GFx_AS3_VM_IsInInitializer {
struct VM;

struct VM
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    bool IsInInitializer();
};


bool VM::IsInInitializer()
{
    return (m28 > 0);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsInInitializer

// @f4 0x1420b3cb0  Scaleform/gfx/as3/as3_gc.h:284
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_IsInList {
struct Object;

struct Object
{
    uint8_t pad0[0x23];
    unsigned char m23; // +0x23
};


int Scaleform_GFx_AS3_RefCountBaseGC_328_IsInList(Object* apArg1)
{
    return apArg1->m23 & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_IsInList

// @f4 0x1420b3cc0  Scaleform/gfx/as3/as3_gc.h:294
struct Holder {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
};

unsigned int Scaleform_GFx_AS3_RefCountBaseGC_328_IsInRootList(Holder* p) { return (unsigned int)p->unk20 >> 31; }

// @f4 0x1420b3cd0  Scaleform/gfx/as3/as3_gc.h:319
bool Scaleform_GFx_AS3_RefCountBaseGC_328_IsInState(int64_t self,uint32_t c)
{
  return ((*(uint32_t *)(self + 0x20) >> 0x1c) & 7) == c;
}

// @f4 0x1420b3cf0  Scaleform/gfx/as3/as3_tracer.h:108
namespace ns_Scaleform_GFx_AS3_TR_Block_IsInitializedBlock {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace TR {

class State;

// Stand-in for the TR::Block class (size 48). The two leading pointers are
// the embedded ListNode<Block> links at offset 0; the 1-bit IsInitialized
// flag lives in the dword at offset 16.
class Block {
public:
    Block* pPrev;                            // +0x00
    Block* pNext;                            // +0x08
    unsigned long IsInitialized : 1;         // +0x10
    unsigned long : 31;
    unsigned long Type;                      // +0x14
    State* pState;                           // +0x18
    unsigned __int64 From;                   // +0x20
    unsigned __int64 CurOpStackSize;         // +0x28

    bool IsInitializedBlock() const;
};

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b3cf0
bool Scaleform::GFx::AS3::TR::Block::IsInitializedBlock() const
{
    return IsInitialized != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_Block_IsInitializedBlock

// @f4 0x1420b3d00  Scaleform/kernel/SF_MemoryHeap.h:280
namespace ns_Scaleform_MemoryHeap_LimitHandler_IsInsideAlloc {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


bool Scaleform_MemoryHeap_LimitHandler_IsInsideAlloc(Object* apArg1)
{
    return (apArg1->m8 != 0);
}
}   // namespace ns_Scaleform_MemoryHeap_LimitHandler_IsInsideAlloc

// @f4 0x1420b3d10  Scaleform/gfx/GFx_DisplayObject.h:868
namespace ns_Scaleform_GFx_DisplayObject_IsInstanceBasedNameFlagSet {
// src: PC_PDB_2019 0x1420b3d10
//
// Reports whether the instance-based-name flag is set on this display object.

namespace Scaleform {
    namespace GFx {
        class DisplayObject {
        public:
            unsigned char pad_0000[0x88];
            unsigned short Flags;   // +0x88

            bool IsInstanceBasedNameFlagSet() const;
        };
    }
}

bool Scaleform::GFx::DisplayObject::IsInstanceBasedNameFlagSet() const
{
    return (Flags >> 1) & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_IsInstanceBasedNameFlagSet

// @f4 0x1420b3d20  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:653
namespace ns_Scaleform_GFx_Value_ObjectInterface_IsInstanceOf {
namespace Scaleform {

class StringDataPtr {
public:
    const char* pString;
    unsigned __int64 Length;
};

namespace GFx { namespace AS3 {

class VMAppDomain;

class RefCount {
public:
    int count;
};

class IRelease {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void Release(RefCount*);
};
extern "C" {
    extern void* Scaleform_Memory_pGlobalHeap;
    void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
}

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    unsigned __int64 Bonus;
    union VU {
        int SInt;
        unsigned int UInt;
        void* Ptr;
        unsigned __int64 q[2];
    } value;

    __forceinline void AddRef() {}
    __forceinline void Release()
    {
        unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9) {
            unsigned int shifted = flags >> 9;
            bool isRef = (shifted & 1) != 0;
            if (isRef) {
                RefCount* ref = reinterpret_cast<RefCount*>(Bonus);
                if (--ref->count == 0)
                    reinterpret_cast<IRelease*>(Scaleform_Memory_pGlobalHeap)->Release(ref);
                unsigned __int64 z = 0;
                unsigned int oldFlags = Flags;
                unsigned int newFlags = oldFlags & 0xfffffde0;
                Bonus = z;
                value.Ptr = reinterpret_cast<void*>(z);
                Flags = newFlags;
                value.q[1] = z;
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

template <class T> class SPtr;

template <unsigned int N> class RefCountBaseGC {
public:
    void* vtbl_;
    char pad_[0x20 - 8];
    unsigned int refCount_;
private:
    friend class SPtr<RefCountBaseGC<N> >;
    void ReleaseInternal() const throw();
};

class VM;

template <class T> class SPtr {
public:
    T* pObject;
    ~SPtr() throw() {
        T* p = pObject;
        if (!p) return;
        if ((size_t)p & 1) return;
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }
};

class Multiname {
public:
    unsigned int Kind;
    unsigned int pad04;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;
    Multiname(const VM&, const StringDataPtr&) throw();
    ~Multiname() throw() {}
};

namespace ClassTraits {
class Traits {
public:
    bool IsOfType(const Traits&) const;
};
}

class VM {
public:
    char pad0[0x1a0];
    VMAppDomain* pAppDomain;
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname&, VMAppDomain&);
};

class TraitsHolder {
public:
    char pad0[0x28];
    ClassTraits::Traits* pTraits;
};

class Object {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void EnsureTraits();
    char pad0[0x80];
    TraitsHolder* pTraits;
};
struct VMContainer {
    char pad0[0x48];
    VM* pVM;
};

struct MovieRoot {
    char pad0[0x18];
    VMContainer* pVMContainer;
};

struct ObjectData {
    char pad0[0x28];
    Object* pObject;
};

} } }

namespace Scaleform { namespace GFx { namespace Value {

class ObjectInterface {
public:
    void* pBase;
    Scaleform::GFx::AS3::MovieRoot* pMovieRoot;
    bool IsInstanceOf(void* pdata, char const* className) const throw();
};

// src: PC_PDB_2019 0x1420b3d20
bool ObjectInterface::IsInstanceOf(void* pdata, char const* className) const throw()
{
    Scaleform::GFx::AS3::MovieRoot* root = pMovieRoot;
    Scaleform::GFx::AS3::VMContainer* container = root->pVMContainer;
    Scaleform::StringDataPtr name;
    name.pString = className;
    Scaleform::GFx::AS3::VM* vm = container->pVM;
    name.Length = className ? strlen(className) : 0;
    Scaleform::GFx::AS3::Multiname mn(*vm, name);
    const Scaleform::GFx::AS3::ClassTraits::Traits* found =
        vm->Resolve2ClassTraits(mn, *vm->pAppDomain);
    bool result;
    if (!found) goto zero_result;
    {
        Scaleform::GFx::AS3::ObjectData* data =
            reinterpret_cast<Scaleform::GFx::AS3::ObjectData*>(pdata);
        Scaleform::GFx::AS3::Object* object = data->pObject;
        if (!object->pTraits) object->EnsureTraits();
        if (!object->pTraits->pTraits->IsOfType(*found)) goto zero_result;
        result = true;
        goto result_done;
    }
zero_result:
    result = false;
result_done:
    mn.Name.Release();
    return result;
}

} } }
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_IsInstanceOf

// @f4 0x1420b3e70  Scaleform/gfx/as3/abc/as3_abc_type.h:379
namespace ns_Scaleform_GFx_AS3_TypeInfo_IsInt {
// src: PC_PDB_2019 0x1420b3e70
// An AS3 type is an int when it lives in the default package and its name is "int".

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

extern const char str_int[];

struct TypeInfo
{
	unsigned long Flags;                // 0x00
	unsigned short InstanceSize;        // 0x04
	unsigned short ClassMethodNum;      // 0x06
	unsigned short ClassMemberNum;      // 0x08
	unsigned short InstanceMethodNum;   // 0x0a
	unsigned short InstanceMemberNum;   // 0x0c
	const char* Name;                   // 0x10
	const char* PkgName;                // 0x18
	const TypeInfo* Parent;             // 0x20
	const TypeInfo** Implements;        // 0x28

	bool IsInt() const;
};

bool TypeInfo::IsInt() const
{
	if (PkgName != 0 && PkgName[0] != 0)
		return false;

	unsigned __int64 index = 0;
	do
	{
		char c = Name[index];
		index++;
		if (c != str_int[index - 1])
			return false;
	} while (index != 4);

	return true;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_TypeInfo_IsInt

// @f4 0x1420b3eb0  Scaleform/gfx/as3/as3_value.h:1341
namespace ns_Scaleform_GFx_AS3_Value_IsInt_AS3_All {
// Scaleform::GFx::AS3::Value: a 32-byte tagged value. The low five bits of Flags hold its kind.
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    enum Type
    {
        VT_Undefined = 0,
        VT_Null      = 1,
        VT_Int       = 2,
        VT_UInt      = 3
    };

    static const unsigned TypeMask = 0x1F;

    unsigned long   Flags;
    unsigned long   Unused;
    unsigned __int64 Bonus;
    unsigned __int64 ValueLo;
    unsigned __int64 ValueHi;

    Type GetType() const { return (Type)(Flags & TypeMask); }

    bool IsInt() const;
};

// src: PC_PDB_2019 0x1420b3eb0
bool Value::IsInt() const
{
    Type kind = GetType();
    return kind >= VT_Int && kind <= VT_UInt;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsInt_AS3_All

// @f4 0x1420b3ec0  Scaleform/gfx/as3/as3_value.h:1340
bool Scaleform_GFx_AS3_Value_IsInt(uint32_t value)
{
    return value - 2 <= 1;
}

// @f4 0x1420b3ed0  Scaleform/gfx/GFx_DisplayObject.h:600
namespace ns_Scaleform_GFx_DisplayObjectBase_IsInteractiveObject {
struct DisplayObjectBase {
    uint8_t unk00[0x6a];
    uint16_t flags;
    uint32_t IsInteractiveObject() const;
};

uint32_t DisplayObjectBase::IsInteractiveObject() const
{
    return (flags >> 7) & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsInteractiveObject

// @f4 0x1420b3ee0  Scaleform/gfx/as3/as3_traits.h:413
namespace ns_Scaleform_GFx_AS3_Traits_IsInterface {
namespace Scaleform { namespace GFx { namespace AS3 {

class Traits {
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 unk30;
    __int64 unk38;
    __int64 unk40;
    __int64 unk48;
    __int64 unk50;
    __int64 unk58;
    __int64 unk60;
    __int64 unk68;
    unsigned __int64 Flags;
public:
    bool IsInterface() const;
};

// src: PC_PDB_2019 0x1420b3ee0
bool Traits::IsInterface() const {
    return ((Flags >> 2) & 1) != 0;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Traits_IsInterface

// @f4 0x1420b3ef0  Scaleform/gfx/as3/abc/as3_abc_type.h:368
namespace ns_Scaleform_GFx_AS3_TypeInfo_IsInterface {
// src: PC_PDB_2019 0x1420b3ef0
// Scaleform::GFx::AS3::TypeInfo::IsInterface
// Reports whether the interface flag is set in the type's flags.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    struct TypeInfo
    {
        unsigned long Flags;               // 0x00
        unsigned short InstanceSize;       // 0x04
        unsigned short ClassMethodNum;     // 0x06
        unsigned short ClassMemberNum;     // 0x08
        unsigned short InstanceMethodNum;  // 0x0a
        unsigned short InstanceMemberNum;  // 0x0c
        const char* Name;                  // 0x10
        const char* PkgName;               // 0x18
        const TypeInfo* Parent;            // 0x20
        const TypeInfo** Implements;       // 0x28

        bool IsInterface() const;
    };
}
}
}

bool Scaleform::GFx::AS3::TypeInfo::IsInterface() const
{
    return (Flags >> 4) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_TypeInfo_IsInterface

// @f4 0x1420b3f00  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:77
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmDisplayObjContainer_IsLevelMovie()
{
    return false;
}

// @f4 0x1420b3f10  Scaleform/gfx/as3/as3_avmsprite.cpp:49
namespace ns_Scaleform_GFx_AS3_AvmSprite_IsLevelMovie_AS3_All {
struct AvmSprite;
struct Object2;

struct AvmSprite
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


bool Scaleform_GFx_AS3_AvmSprite_IsLevelMovie(AvmSprite* apArg1)
{
    return (apArg1->m18->m38 == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_IsLevelMovie_AS3_All

// @f4 0x1420b3f20
namespace ns_Scaleform_GFx_AS3_AvmSprite_IsLevelMovie_AS3_All_2 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    virtual bool IsLevelMovie() const;
    char pad[0x48];
};

struct AvmSpriteSecondaryBase {
    virtual bool IsLevelMovie() const;
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x1420b3f20
    virtual bool IsLevelMovie() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_IsLevelMovie_AS3_All_2

// @f4 0x1420b3f30  Scaleform/gfx/GFx_Log.h:190
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_IsLogNotNull()
{
    return false;
}

// @f4 0x1420b3f40  Scaleform/gfx/GFx_Log.h:241
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_LogState_IsLogNotNull()
{
    return true;
}

// @f4 0x1420b3f50  Scaleform/gfx/as3/as3_gc.h:545
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_IsMarkInCycle {
struct UnkObject {
    uint8_t unk00[0x94];
    uint8_t flags;
};

uint32_t Scaleform_GFx_AS3_RefCountCollector_328_IsMarkInCycle(const UnkObject* obj)
{
    return (obj->flags >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_IsMarkInCycle

// @f4 0x1420b3f60  Scaleform/gfx/GFx_InteractiveObject.h:184
namespace ns_Scaleform_GFx_InteractiveObject_IsMarkedToRemoveFromOptimizedPlayList {
struct InteractiveObject {
    uint8_t unk00[0xb8];
    uint32_t flags;
    uint32_t IsMarkedToRemoveFromOptimizedPlayList();
};

uint32_t InteractiveObject::IsMarkedToRemoveFromOptimizedPlayList()
{
    return (flags >> 22) & 1;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsMarkedToRemoveFromOptimizedPlayList

// @f4 0x1420b3f70  Scaleform/render/Render_TreeNode.h:112
namespace ns_Scaleform_Render_TreeNode_NodeData_IsMaskNode {
// src: PC_PDB_2019 0x1420b3f70

namespace Scaleform
{
    namespace Render
    {
        class TreeNode
        {
        public:
            // The render-tree node data; its flag word sits at 0xa.
            class NodeData
            {
            public:
                bool IsMaskNode() const;

            private:
                uint8_t m_reserved[0xa];
                unsigned short Flags;
            };
        };

        // src: PC_PDB_2019 0x1420b3f70
        bool TreeNode::NodeData::IsMaskNode() const
        {
            return ((Flags >> 5) & 1) != 0;
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeNode_NodeData_IsMaskNode

// @f4 0x1420b3f80  Scaleform/render/Render_TreeNode.h:287
namespace ns_Scaleform_Render_TreeNode_IsMaskNode {
struct TreeNode;

struct ChunkHeader
{
    uint64_t m_flags;
    uint64_t m_next;
    uint64_t unk10;
    uint64_t unk18;
    struct ChunkTable* table;
};

struct ChunkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    TreeNode* slots[1];
};

struct TreeNode
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint16_t unk08;
    uint16_t flags0a;
    bool IsMaskNode();
};

bool TreeNode::IsMaskNode()
{
    uintptr_t address = (uintptr_t)this;
    ChunkHeader* chunk = (ChunkHeader*)(address & 0xfffffffffffff000);
    int64_t offset = (int64_t)(address - (uintptr_t)chunk - 0x38);
    int64_t index = offset / 56;
    TreeNode* entry = chunk->table->slots[(uint32_t)index];
    return ((entry->flags0a >> 5) & 1) != 0;
}
}   // namespace ns_Scaleform_Render_TreeNode_IsMaskNode

// @f4 0x1420b3fd0  Scaleform/kernel/sf_alg.h:86
bool Scaleform_Alg_IsMax(void* apArg1)
{
    return ((unsigned __int64)apArg1 == -1);
}

// @f4 0x1420b3fe0  Scaleform/gfx/as3/as3_slot.h:187
namespace ns_Scaleform_GFx_AS3_SlotInfo_IsMethod {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class SlotInfo
{
public:
    uint32_t flags;
    bool IsMethod() const;
};

bool Scaleform_GFx_AS3_SlotInfo_IsMethod(const SlotInfo* object)
{
    return (object->flags & 0x7c00) == 0x2c00;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_IsMethod

// @f4 0x1420b4000  Scaleform/gfx/as3/as3_value.h:1394
namespace ns_Scaleform_GFx_AS3_Value_IsMethodInd_KindType {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kNull,
        kBoolean,
        kNumber,
        kString,
        kObject,
        kMethodInd
    };

    static bool IsMethodInd(KindType k);
};

// src: PC_PDB_2019 0x1420b4000
bool Value::IsMethodInd(KindType k)
{
    return k == kMethodInd;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_IsMethodInd_KindType

// @f4 0x1420b4010  Scaleform/gfx/GFx_InteractiveObject.h:138
namespace ns_Scaleform_GFx_InteractiveObject_IsMouseDisabledFlagSet {
struct InteractiveObject {
    uint8_t unk00[0xb8];
    uint32_t flags;
    uint32_t IsMouseDisabledFlagSet();
};

uint32_t InteractiveObject::IsMouseDisabledFlagSet()
{
    return (flags >> 12) & 1;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsMouseDisabledFlagSet

// @f4 0x1420b4020  Scaleform/gfx/GFx_Input.h:444
namespace ns_Scaleform_GFx_MouseState_IsMouseInsideEntityLast {
// src: PC_PDB_2019 0x1420b4020

// The mouse state is not part of the shared headers, so only what this accessor touches is
// declared here.

class MouseState
{
public:
    bool IsMouseMoved() const;

    unsigned char m_unk000[0x4c];  // 0x00

    unsigned char m_buttonState : 2;  // 0x4c: buttons held in this frame
    unsigned char m_mouseMoved : 1;   // 0x4c: pointer moved in this frame
    unsigned char m_rest : 5;         // 0x4c
};

bool MouseState::IsMouseMoved() const
{
    return m_mouseMoved;
}
}   // namespace ns_Scaleform_GFx_MouseState_IsMouseInsideEntityLast

// @f4 0x1420b4030  Scaleform/gfx/GFx_Input.h:393
namespace ns_Scaleform_GFx_MouseState_IsMouseMoved {
// src: PC_PDB_2019 0x1420b4030

namespace Scaleform
{
template <typename T>
class WeakPtr
{
private:
    T* pObject;
};

template <typename T, int N, typename P>
class ArrayLH
{
private:
    T* m_data;
    int m_size;
    int m_capacity;
    void* m_allocator;
};

namespace Render
{
template <typename T>
class Point
{
private:
    T x;
    T y;
};
}

namespace GFx
{
class InteractiveObject;

class MouseState
{
public:
    bool IsMouseMoved() const;

private:
    WeakPtr<InteractiveObject> TopmostEntity;
    WeakPtr<InteractiveObject> PrevTopmostEntity;
    WeakPtr<InteractiveObject> ActiveEntity;
    ArrayLH<WeakPtr<InteractiveObject>, 2, int> MouseButtonDownEntities;
    unsigned int CurButtonsState;
    unsigned int PrevButtonsState;
    Render::Point<float> LastPosition;
    unsigned int mPresetCursorType;
    unsigned int CursorType;
    int WheelDelta;
    bool TopmostEntityIsNull : 1;
    bool PrevTopmostEntityWasNull : 1;
    bool MouseInsideEntityLast : 1;
    bool MouseMoved : 1;
    bool Activated : 1;
};

bool MouseState::IsMouseMoved() const
{
    return MouseMoved;
}
}
}
}   // namespace ns_Scaleform_GFx_MouseState_IsMouseMoved

// @f4 0x1420b4040  Scaleform/gfx/GFx_PlayerImpl.h:689
namespace ns_Scaleform_GFx_MovieImpl_IsMouseSupportEnabled {
struct MovieImpl;

struct MovieImpl
{
    uint8_t pad0[0x2220];
    unsigned int m2220; // +0x2220
    bool IsMouseSupportEnabled();
};


bool MovieImpl::IsMouseSupportEnabled()
{
    return (m2220 > 0);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsMouseSupportEnabled

// @f4 0x1420b4050  Scaleform/kernel/sf_allocator.h:456
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_ConstructorCPP_Scaleform_GFx_Value_IsMovable()
{
    return false;
}

// @f4 0x1420b4060  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_unsigned_char_IsMovable()
{
    return true;
}

// @f4 0x1420b4070  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_Accelerometer()
{
    return true;
}

// @f4 0x1420b4080  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_fl_external()
{
    return true;
}

// @f4 0x1420b4090  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_Geolocation()
{
    return true;
}

// @f4 0x1420b40a0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_GlobalObject()
{
    return true;
}

// @f4 0x1420b40b0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_GFx_AS3_TR_State_IsMovable()
{
    return true;
}

// @f4 0x1420b40c0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_GFx_Button_CharToRec_IsMovable()
{
    return true;
}

// @f4 0x1420b40d0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_Render_FillStyleType_IsMovable()
{
    return true;
}

// @f4 0x1420b40e0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_GFx_MovieImpl_LevelInfo_IsMovable()
{
    return true;
}

// @f4 0x1420b40f0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_GFx_AS3_MethodInfo_IsMovable()
{
    return true;
}

// @f4 0x1420b4100  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_SlotContainerType()
{
    return true;
}

// @f4 0x1420b4110  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_GFx_AS3_Slots_Pair_IsMovable()
{
    return true;
}

// @f4 0x1420b4120  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_DisplayObjectBase()
{
    return true;
}

// @f4 0x1420b4130  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_InteractiveObject()
{
    return true;
}

// @f4 0x1420b4140  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_GFx_AS3_SPtr_AS3_All()
{
    return true;
}

// @f4 0x1420b4150  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_ASStringNode()
{
    return true;
}

// @f4 0x1420b4160  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_GFx_AS3_SPtr_AS3_All_2()
{
    return true;
}

// @f4 0x1420b4170  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_NamespaceSet()
{
    return true;
}

// @f4 0x1420b4180  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_ClassTraits()
{
    return true;
}

// @f4 0x1420b4190  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_VMAbcFile()
{
    return true;
}

// @f4 0x1420b41a0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_VMAppDomain()
{
    return true;
}

// @f4 0x1420b41b0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_XML()
{
    return true;
}

// @f4 0x1420b41c0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_WeakPtr()
{
    return true;
}

// @f4 0x1420b41d0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_GFx_ASString_IsMovable()
{
    return true;
}

// @f4 0x1420b41e0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_GFx_AS3_Multiname_IsMovable()
{
    return true;
}

// @f4 0x1420b41f0  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_IsMovable()
{
    return true;
}

// @f4 0x1420b4200  Scaleform/kernel/sf_allocator.h:308
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_unsigned_char_IsMovable()
{
    return true;
}

// @f4 0x1420b4210  Scaleform/kernel/sf_allocator.h:308
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_Scaleform_GFx_AS3_VMAbcFile_IsMovable()
{
    return true;
}

// @f4 0x1420b4220  Scaleform/kernel/sf_allocator.h:308
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_Scaleform_GFx_AS3_Tracer_Recalculate_IsMovable()
{
    return true;
}

// @f4 0x1420b4230  Scaleform/kernel/sf_allocator.h:308
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_IsMovable_GFx()
{
    return true;
}

// @f4 0x1420b4240  Scaleform/kernel/sf_allocator.h:308
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorPOD_unsigned_int64_IsMovable()
{
    return true;
}

// @f4 0x1420b4250  Scaleform/gfx/as3/as3_object.h:170
namespace ns_Scaleform_GFx_AS3_Multiname_IsMultiname {
struct Multiname;

struct Multiname
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_Multiname_IsMultiname(Multiname* apArg1)
{
    return ((apArg1->m0 & 3) == 2);
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_IsMultiname

// @f4 0x1420b4260  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:255
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsMultiname {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


bool Scaleform_GFx_AS3_Abc_Multiname_IsMultiname(Object* apArg1)
{
    return ((apArg1->mc & 3) == 2);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsMultiname

// @f4 0x1420b4270  Scaleform/gfx/GFx_ASUtils.h:102
namespace ns_Scaleform_GFx_NumberUtil_IsNEGATIVE_INFINITY {
namespace Scaleform { namespace GFx { namespace NumberUtil {
bool IsNEGATIVE_INFINITY(double value);
} } }

bool Scaleform::GFx::NumberUtil::IsNEGATIVE_INFINITY(double value) {
    return *(const unsigned long long*)&value == 0xfff0000000000000ULL;
}
}   // namespace ns_Scaleform_GFx_NumberUtil_IsNEGATIVE_INFINITY

// @f4 0x1420b4290  Scaleform/gfx/as3/as3_value.h:1972
namespace ns_Scaleform_GFx_AS3_Value_IsNEGATIVE_ZERO {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    double m10; // +0x10
};

void Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO(double);

void Scaleform_GFx_AS3_Value_IsNEGATIVE_ZERO(Object* apArg1)
{
    Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO(apArg1->m10);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsNEGATIVE_ZERO

// @f4 0x1420b42a0  Scaleform/gfx/GFx_ASUtils.h:80
bool Scaleform_GFx_NumberUtil_IsNaN(double value)
{
    uint64_t bits;
    memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (bits & 0x000fffffffffffffULL) != 0)
        return true;
    return false;
}

// @f4 0x1420b42e0  Scaleform/gfx/as3/as3_value.h:1932
namespace ns_Scaleform_GFx_AS3_Value_IsNaN {
namespace Scaleform { namespace GFx { namespace AS3 {

union DoubleBits { double d; unsigned long long i; };

static inline bool NumberIsNaN(double v)
{
    DoubleBits u; u.d = v;
    return (u.i & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.i & 0xfffffffffffffULL) != 0;
}

class Value
{
public:
    bool IsNaN() const;

    unsigned long Flags;        // 0x00
    char pad04[0x0c];
    double NNumber;             // 0x10
};

// src: PC_PDB_2019 0x1420b42e0
bool Value::IsNaN() const
{
    return NumberIsNaN(NNumber);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsNaN

// @f4 0x1420b4320  Scaleform/gfx/GFx_ASUtils.h:113
namespace ns_Scaleform_GFx_NumberUtil_IsNaNOrInfinity {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {

// src: PC_PDB_2019 0x1420b4320
bool IsNaNOrInfinity(double v)
{
    union {
        uint64_t i;
        double d;
    } u;
    u.d = v;
    return (u.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL;
}

}   // namespace NumberUtil
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_NumberUtil_IsNaNOrInfinity

// @f4 0x1420b4340  Scaleform/gfx/as3/as3_object.h:148
namespace ns_Scaleform_GFx_AS3_Multiname_IsNameLate {
// src: PC_PDB_2019 0x1420b4340

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Multiname
{
public:
    bool IsNameLate() const;

private:
    unsigned int m_flags;   // 0x00
};

bool Multiname::IsNameLate() const
{
    return (m_flags >> 2) & 1;
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Multiname_IsNameLate

// @f4 0x1420b4350  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:226
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsNameLate {
struct Multiname {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t IsNameLate();
};

uint32_t Multiname::IsNameLate()
{
    return (unk0c >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsNameLate

// @f4 0x1420b4360  Scaleform/gfx/as3/as3_value.h:1389
namespace ns_Scaleform_GFx_AS3_Value_IsNamespace_AS3_All {
struct Value;

struct Value
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_Value_IsNamespace_AS3_All(Value* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 0xb);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsNamespace_AS3_All

// @f4 0x1420b4370  Scaleform/gfx/as3/as3_value.h:1388
// src: PC_PDB_2019 0x1420b4370
bool Scaleform_GFx_AS3_Value_IsNamespace_KindType(int k)
{
    return k == 11;
}

// @f4 0x1420b4380  Scaleform/gfx/as3/as3_tracer.h:1415
namespace ns_Scaleform_GFx_AS3_Tracer_IsNamespaceType {
struct Tracer;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Tracer
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x1e0];
    Object5* m1e0; // +0x1e0
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


bool Scaleform_GFx_AS3_Tracer_IsNamespaceType(Tracer* apArg1, void* tr)
{
    return (tr == apArg1->m20->m28->m28->m1e0->mc8);
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_IsNamespaceType

// @f4 0x1420b43a0  Scaleform/gfx/as3/as3_avmsprite.h:237
namespace ns_Scaleform_GFx_AS3_AvmSprite_IsNeedExecuteFrameFlagSet {
// src: PC_PDB_2019 0x1420b43a0
// Scaleform::GFx::AS3::AvmSprite::IsNeedExecuteFrameFlagSet
// Reports whether bit 1 of the sprite's flag byte is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class AvmSprite
    {
    public:
        bool IsNeedExecuteFrameFlagSet() const;

    private:
        // The AvmDisplayObjContainer and AvmSpriteBase parts of the object, and the
        // executed-init-actions bit set, precede the flag byte; this accessor reads
        // only the flag byte.
        unsigned char m_inheritedState[0x68];
        unsigned char Flags;   // 0x68
    };
}
}
}

bool Scaleform::GFx::AS3::AvmSprite::IsNeedExecuteFrameFlagSet() const
{
    return (Flags >> 1) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_IsNeedExecuteFrameFlagSet

// @f4 0x1420b43b0  Scaleform/gfx/GFx_InteractiveObject.h:124
namespace ns_Scaleform_GFx_InteractiveObject_IsNoAdvanceGlobalFlagSet {
namespace Scaleform {
namespace GFx {

// A movie's runtime implementation. Its state runs up to the flag word; only that word is read here.
class MovieImpl {
public:
    bool IsNoInvisibleAdvanceFlagSet() const;

private:
    unsigned char m_movieState[0xB8];
    unsigned int m_flags;   // +0xB8
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b43b0
bool Scaleform::GFx::MovieImpl::IsNoInvisibleAdvanceFlagSet() const
{
    return (m_flags >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsNoAdvanceGlobalFlagSet

// @f4 0x1420b43c0  Scaleform/gfx/GFx_PlayerImpl.h:962
namespace ns_Scaleform_GFx_MovieImpl_IsNoInvisibleAdvanceFlagSet {
struct MovieImpl {
    uint8_t unk0000[0x2f80];
    uint32_t unk2f80;
    uint32_t IsNoInvisibleAdvanceFlagSet();
};

uint32_t MovieImpl::IsNoInvisibleAdvanceFlagSet()
{
    return (unk2f80 >> 0xb) & 1;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsNoInvisibleAdvanceFlagSet

// @f4 0x1420b43d0  Scaleform/gfx/as3/as3_tracer.cpp:9136
uint8_t Scaleform_GFx_AS3_Tracer_IsNotNullableType(int64_t self,int64_t tr)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x20) + 0x28) + 0x28);
  value2 = *(uint64_t *)(value1 + 0x200);
  if ((((tr == *(int64_t *)(value2 + 200)) ||
       (value2 = *(uint64_t *)(value1 + 0x208), tr == *(int64_t *)(value2 + 200))) ||
      (value2 = *(uint64_t *)(value1 + 0x1f8), tr == *(int64_t *)(value2 + 200))) ||
     (value2 = *(uint64_t *)(value1 + 0x1f0), tr == *(int64_t *)(value2 + 200))) {
    return (1);
  }
  return (uint8_t)(value2 & 0xffffffffffffff00);
}

// @f4 0x1420b4430  Scaleform/gfx/as3/as3_tracer.cpp:9128
uint8_t Scaleform_GFx_AS3_Tracer_IsNotObjectType(int64_t self,int64_t tr)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x20) + 0x28) + 0x28);
  value2 = *(uint64_t *)(value1 + 0x200);
  if ((((tr == *(int64_t *)(value2 + 200)) ||
       (value2 = *(uint64_t *)(value1 + 0x208), tr == *(int64_t *)(value2 + 200))) ||
      (value2 = *(uint64_t *)(value1 + 0x1f8), tr == *(int64_t *)(value2 + 200))) ||
     (((value2 = *(uint64_t *)(value1 + 0x1f0), tr == *(int64_t *)(value2 + 200) ||
       (tr == *(int64_t *)(value1 + 0x270))) ||
      (value2 = *(uint64_t *)(value1 + 0x210), tr == *(int64_t *)(value2 + 200))))) {
    return (1);
  }
  return (uint8_t)(value2 & 0xffffffffffffff00);
}

// @f4 0x1420b44a0  Scaleform/gfx/as3/as3_tracer.cpp:9112
uint8_t Scaleform_GFx_AS3_Tracer_IsNotRefCountedType(int64_t self,int64_t tr)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x20) + 0x28) + 0x28);
  value2 = *(uint64_t *)(value1 + 0x1f0);
  if ((((tr == *(int64_t *)(value2 + 200)) || (tr == *(int64_t *)(value1 + 0x270))) ||
      (tr == *(int64_t *)(value1 + 0x268))) ||
     (((value2 = *(uint64_t *)(value1 + 0x200), tr == *(int64_t *)(value2 + 200) ||
       (value2 = *(uint64_t *)(value1 + 0x208), tr == *(int64_t *)(value2 + 200))) ||
      (value2 = *(uint64_t *)(value1 + 0x1f8), tr == *(int64_t *)(value2 + 200))))) {
    return (1);
  }
  return (uint8_t)(value2 & 0xffffffffffffff00);
}

// @f4 0x1420b4510  Scaleform/gfx/as3/as3_object.h:469
namespace ns_Scaleform_GFx_AS3_IsNulableType {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// The built-in trait kinds an AS3 object instance can have.
enum BuiltinTraitsType
{
    // VM types.
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    // Display object types.
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_SimpleButton,
    Traits_DisplayObject_End
};

// src: PC_PDB_2019 0x1420b4510
bool IsNulableType(BuiltinTraitsType tt)
{
    return tt >= Traits_Boolean && tt <= Traits_Number;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_IsNulableType

// @f4 0x1420b4520  Scaleform/kernel/sf_list.h:154
// src: PC_PDB_2019 0x1420b4520
bool Scaleform_List_IsNull_AS3(void* self, const void* p) {
    return p == self;
}

// @f4 0x1420b4530  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_MovieDefRootNode {
// src: PC_PDB_2019 0x1420b4530

// A list node wrapper: the node it wraps sits just before the list object.
class List
{
public:
    bool IsNull(MovieDefRootNode const* pNode) const;
};

// Whether the given node is the one this list object carries.
bool List::IsNull(MovieDefRootNode const* p) const
{
    return p == (this ? reinterpret_cast<MovieDefRootNode const*>(this) - 1 : 0);
}
}   // namespace ns_Scaleform_List_IsNull_MovieDefRootNode

// @f4 0x1420b4550  Scaleform/gfx/GFx_ASString.h:856
namespace ns_Scaleform_GFx_ASConstString_IsNull {
struct ASConstString;
struct Object2;
struct Object3;

struct ASConstString
{
    Object2* m0; // +0x0
    bool IsNull();
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};


bool ASConstString::IsNull()
{
    return (m0 == (void*)&m0->m8->m68);
}
}   // namespace ns_Scaleform_GFx_ASConstString_IsNull

// @f4 0x1420b4570  Scaleform/gfx/GFx_ASString.h:850
namespace ns_Scaleform_GFx_ASStringNode_IsNull {
// src: PC_PDB_2019 0x1420b4570

namespace Scaleform { namespace GFx {

class ASStringNode;
class ASStringManager;

// A node in the AS3 string table. The manager owns one shared node that stands
// for the empty/null string; a node is null when it is that shared node.
class ASStringNode
{
public:
    const char* pData;              // 0x00
    ASStringManager* pManager;      // 0x08
    union
    {
        ASStringNode* pLower;       // 0x10
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;         // 0x18
    unsigned long HashFlags;        // 0x1C
    unsigned int Size;              // 0x20

    bool IsNull() const;
};

class ASStringManager
{
public:
    unsigned char Reserved[0x68];   // 0x00
    ASStringNode NullString;        // 0x68
};

bool ASStringNode::IsNull() const
{
    return this == &pManager->NullString;
}

}} // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_ASStringNode_IsNull

// @f4 0x1420b4580  Scaleform/gfx/as3/as3_value.h:1335
namespace ns_Scaleform_GFx_AS3_Value_IsNull {
struct Value {
    uint32_t Flags;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    bool IsNull();
};

bool Value::IsNull()
{
    uint32_t kind = Flags & 0x1f;
    if ((kind - 0xc <= 3 || kind == 0xa) && unk10 == 0)
        return true;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsNull

// @f4 0x1420b45a0  Scaleform/gfx/as3/as3_value.h:1364
namespace ns_Scaleform_GFx_AS3_Value_IsNullOrUndefined {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
	enum KindType
	{
		kUndefined = 0,
		kBoolean = 1,
		kInt = 2,
		kUInt = 3,
		kNumber = 4,
		kThunk = 5,
		kMethodInd = 6,
		kVTableInd = 7,
		kInstanceTraits = 8,
		kClassTraits = 9,
		kString = 0xa,
		kNamespace = 0xb,
		kObject = 0xc,
		kClass = 0xd,
		kFunction = 0xe,
		kThunkFunction = 0xf
	};

	bool IsNullOrUndefined() const;

private:
	enum
	{
		kindMask = 0x1f
	};

	unsigned int Flags;
	unsigned int m_padding;
	void* Bonus;
	union
	{
		void* VObj;
	} value;
};

// src: PC_PDB_2019 0x1420b45a0
bool Value::IsNullOrUndefined() const
{
	const int kind = Flags & kindMask;
	return kind == kUndefined ||
		((kind == kObject || kind == kClass || kind == kFunction || kind == kThunkFunction || kind == kString) && value.VObj == 0);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsNullOrUndefined

// @f4 0x1420b45d0  Scaleform/gfx/as3/as3_tracer.h:1424
namespace ns_Scaleform_GFx_AS3_Tracer_IsNullType {
struct Tracer;
struct Object2;
struct Object3;
struct Object4;

struct Tracer
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
    bool IsNullType(void* apArg2);
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x268];
    void* m268; // +0x268
};


bool Tracer::IsNullType(void* tr)
{
    return (tr == m20->m28->m28->m268);
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_IsNullType

// @f4 0x1420b45f0  Scaleform/gfx/as3/abc/as3_abc_type.h:381
namespace ns_Scaleform_GFx_AS3_TypeInfo_IsNumber {
namespace Scaleform { namespace GFx { namespace AS3 {
struct TypeInfo {
    bool IsNumber() const;
    const char* Name() const { return *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(this) + 0x10); }
    const char* PackageName() const { return *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(this) + 0x18); }
};

// src: PC_PDB_2019 0x1420b45f0
bool TypeInfo::IsNumber() const
{
    return (!PackageName() || !*PackageName()) && strcmp(Name(), "Number") == 0;
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_TypeInfo_IsNumber

// @f4 0x1420b4630  Scaleform/gfx/as3/as3_value.h:1356
namespace ns_Scaleform_GFx_AS3_Value_IsNumber_AS3_All {
// src: PC_PDB_2019 0x1420b4630

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // An AS3 value; the low bits of its flags word hold the kind.
            class Value
            {
            public:
                bool IsNumber() const;

                unsigned long Flags;
            };

            // src: PC_PDB_2019 0x1420b4630
            bool Value::IsNumber() const
            {
                return (Flags & 0x1f) == 4;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsNumber_AS3_All

// @f4 0x1420b4640  Scaleform/gfx/as3/as3_value.h:1355
namespace ns_Scaleform_GFx_AS3_Value_IsNumber_KindType {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    enum KindType
    {
        kInvalid,
        kUndefined,
        kNull,
        kBoolean,
        kNumber,
        kString,
        kObject
    };

    static bool IsNumber(KindType k);
};

// src: PC_PDB_2019 0x1420b4640
bool Value::IsNumber(KindType k)
{
    return k == kNumber;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_IsNumber_KindType

// @f4 0x1420b4650  Scaleform/gfx/as3/as3_tracer.h:1409
namespace ns_Scaleform_GFx_AS3_Tracer_IsNumberType {
namespace Scaleform { namespace GFx { namespace AS3
{
    class Traits
    {
    public:
        virtual ~Traits();
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            AS3::Traits* GetInstanceTraits() const { return ITraits; }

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
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            AS3::Traits* ITraits;
        };
    }

    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kInstanceTraits = 8,
            kClassTraits = 9
        };

        KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
        Traits* GetTraits() const { return value.VTraits; }

        unsigned long Flags;
        void*         Bonus;
        struct VU
        {
            Traits* VTraits;
            void*   VS2;
        } value;
    };

    class VM
    {
    public:
        virtual ~VM();

        Traits& GetValueTraits(const Value& v) const;

            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            ClassTraits::Traits* TraitsClassClass;
            ClassTraits::Traits* TraitsObject;
            uint64_t unk1E0;
            uint64_t unk1E8;
            ClassTraits::Traits* TraitsBoolean;
            ClassTraits::Traits* TraitsNumber;
            uint64_t unk200;
            uint64_t unk208;
            uint64_t unk210;
            uint64_t unk218;
            uint64_t unk220;
            uint64_t unk228;
            uint64_t unk230;
            uint64_t unk238;
            uint64_t unk240;
            uint64_t unk248;
            uint64_t unk250;
            uint64_t unk258;
            uint64_t unk260;
            uint64_t unk268;
            Traits* TraitsVoid;
    };

    class VMAbcFile
    {
    public:
        virtual ~VMAbcFile();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        VM&      VMRef;
    };

    class CallFrame
    {
    public:
        VM& GetVM() const { return pFile->VMRef; }

        uint64_t   unk00;
        uint64_t   unk08;
        uint64_t   unk10;
        uint64_t   unk18;
        uint64_t   unk20;
        VMAbcFile* pFile;
    };

    class Tracer
    {
    public:
        VM& GetVM() const { return CF.GetVM(); }

        const Traits* GetValueTraits(const Value& v) const
        {
            switch (v.GetKind())
            {
            case Value::kUndefined:
                return GetVM().TraitsVoid;
            case Value::kInstanceTraits:
                return v.GetTraits();
            case Value::kClassTraits:
                return v.GetTraits();
            default:
                break;
            }
            return &GetVM().GetValueTraits(v);
        }

        bool IsNumberType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b4650
    bool Tracer::IsNumberType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsNumber->GetInstanceTraits();
    }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Tracer_IsNumberType

// @f4 0x1420b4720  Scaleform/gfx/as3/as3_tracer.cpp:9121
struct NodeA
{
    uint8_t unk00[0x20];
    void* unk20;
};

struct NodeB
{
    uint8_t unk00[0x28];
    void* unk28;
};

struct NodeC
{
    uint8_t unk00[0x28];
    void* unk28;
};

struct NodeD
{
    uint8_t unk00[0xc8];
    void* unkC8;
};

struct NodeE
{
    uint8_t unk00[0x1f8];
    NodeD* unk1f8;
    NodeD* unk200;
    NodeD* unk208;
};

bool Scaleform_GFx_AS3_Tracer_IsNumericType(NodeA* root, void* value)
{
    NodeB* b = static_cast<NodeB*>(root->unk20);
    NodeC* c = static_cast<NodeC*>(b->unk28);
    NodeE* e = static_cast<NodeE*>(c->unk28);

    if (value == e->unk200->unkC8)
        goto found;
    if (value == e->unk208->unkC8)
        goto found;
    if (value == e->unk1f8->unkC8)
        goto found;
    return false;
found:
    return true;
}

// @f4 0x1420b4770  Scaleform/gfx/as3/as3_vm.cpp:5078
namespace ns_Scaleform_GFx_AS3_VM_IsNumericType_AS3_All {
// src: reasoned name
struct Traits {
    char unknown000[0x70];
    uint8_t flags;
};

// src: reasoned name
struct Slot {
    char unknown000[0xc8];
    Traits* ref;
};

// src: reasoned name
struct VM {
    char unknown000[0x1f8];
    Slot* slot1f8;
    Slot* slot200;
    Slot* slot208;
    bool IsNumericType(Traits* ref);
};

// Whether the ref is one of the holder's three slots (or their refs).  src: reasoned name
bool VM::IsNumericType(Traits* tr)
{
    bool indirect = !((tr->flags >> 5) & 1);
    bool result;
    if (indirect)
        result = tr == slot200->ref || tr == slot208->ref || tr == slot1f8->ref;
    else
        result = (void*)tr == slot200 || (void*)tr == slot208 || (void*)tr == slot1f8;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsNumericType_AS3_All

// @f4 0x1420b47d0  Scaleform/gfx/as3/as3_vm.cpp:5073
uint8_t Scaleform_GFx_AS3_VM_IsNumericType_ClassTraits(int64_t self,int64_t tr)
{
  if (((tr == *(int64_t *)(self + 0x200)) || (tr == *(int64_t *)(self + 0x208)))
     || (tr == *(int64_t *)(self + 0x1f8))) {
    return 1;
  }
  return 0;
}

// @f4 0x1420b4800  Scaleform/gfx/as3/as3_vm.cpp:5068
namespace ns_Scaleform_GFx_AS3_VM_IsNumericType_InstanceTraits {
struct Object
{
    uint8_t unk000[0xc8];
    uint64_t value;
};

struct VM
{
    uint8_t unk000[0x1f8];
    Object* entry1f8;
    Object* entry200;
    Object* entry208;
    bool IsNumericType(uint64_t value) const;
};

bool VM::IsNumericType(uint64_t tr) const
{
    if (tr == entry200->value)
        goto found;
    if (tr == entry208->value)
        goto found;
    if (tr == entry1f8->value)
        goto found;
    return false;
found:
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsNumericType_InstanceTraits

// @f4 0x1420b4840  Scaleform/gfx/as3/as3_codeexecute.h:190
namespace ns_Scaleform_GFx_AS3_SH1_1_bool_IsOK {
struct Obj
{
    unsigned char f;
    unsigned char Scaleform_GFx_AS3_SH1_1_bool_IsOK();
};

unsigned char Obj::Scaleform_GFx_AS3_SH1_1_bool_IsOK()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_AS3_SH1_1_bool_IsOK

// @f4 0x1420b4850  Scaleform/gfx/as3/as3_codeexecute.h:425
namespace ns_Scaleform_GFx_AS3_SH2_1_long_long_IsOK {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N, typename T1, typename T2>
struct SH2
{
    bool Success;   // 0x00
    T1   _2;        // 0x04
    T2&  _1;        // 0x08
    bool IsOK() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b4850
bool Scaleform::GFx::AS3::SH2<1, long, long>::IsOK() const
{
    return Success;
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_1_long_long_IsOK

// @f4 0x1420b4860  Scaleform/gfx/as3/as3_codeexecute.h:425
namespace ns_Scaleform_GFx_AS3_SH2_1_long_unsigned_long_IsOK {
struct Obj
{
    unsigned char f;
    unsigned char Scaleform_GFx_AS3_SH2_1_long_unsigned_long_IsOK();
};

unsigned char Obj::Scaleform_GFx_AS3_SH2_1_long_unsigned_long_IsOK()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_1_long_unsigned_long_IsOK

// @f4 0x1420b4870  Scaleform/gfx/as3/as3_codeexecute.h:425
namespace ns_Scaleform_GFx_AS3_SH2_1_unsigned_long_unsigned_long_IsOK {
struct Obj
{
    unsigned char f;
    unsigned char Scaleform_GFx_AS3_SH2_1_unsigned_long_unsigned_long_IsOK();
};

unsigned char Obj::Scaleform_GFx_AS3_SH2_1_unsigned_long_unsigned_long_IsOK()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_1_unsigned_long_unsigned_long_IsOK

// @f4 0x1420b4880  Scaleform/gfx/as3/as3_codeexecute.h:425
namespace ns_Scaleform_GFx_AS3_SH2_1_double_double_IsOK {
struct Obj
{
    unsigned char f;
    unsigned char Scaleform_GFx_AS3_SH2_1_double_double_IsOK();
};

unsigned char Obj::Scaleform_GFx_AS3_SH2_1_double_double_IsOK()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_1_double_double_IsOK

// @f4 0x1420b4890  Scaleform/gfx/as3/as3_codeexecute.h:425
namespace ns_Scaleform_GFx_AS3_SH2_1_Scaleform_GFx_AS3_Value_long_IsOK {
struct Obj
{
    unsigned char f;
    unsigned char Scaleform_GFx_AS3_SH2_1_Scaleform_GFx_AS3_Value_long_IsOK();
};

unsigned char Obj::Scaleform_GFx_AS3_SH2_1_Scaleform_GFx_AS3_Value_long_IsOK()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_AS3_SH2_1_Scaleform_GFx_AS3_Value_long_IsOK

// @f4 0x1420b48a0  Scaleform/gfx/as3/as3_vm.h:1998
namespace ns_Scaleform_GFx_AS3_VM_IsObject {
struct VM;

struct VM
{
    uint8_t pad0[0x1d8];
    void* m1d8; // +0x1d8
    bool IsObject(void* apArg2);
};


bool VM::IsObject(void* c)
{
    return (c == m1d8);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsObject

// @f4 0x1420b48b0  Scaleform/gfx/as3/as3_value.h:1377
namespace ns_Scaleform_GFx_AS3_Value_IsObject_AS3_All {
// src: PC_PDB_2019 0x1420b48b0
namespace Scaleform { namespace GFx { namespace AS3 {

// Tagged AS3 value; the low bits of Flags hold the value's type tag.
class Value
{
public:
    enum Type
    {
        Value_Object         = 12,
        Value_LastObjectType = 15,
        Value_TypeMask       = 0x1F
    };

    struct Extra
    {
        unsigned __int64 Data;
    };

    union VU
    {
        unsigned __int64 Quad[2];
        double           Number;
        void *           Ptr;
    };

    bool IsObject() const;

private:
    unsigned long Flags;
    Extra         Bonus;
    VU            value;
};

bool Value::IsObject() const
{
    unsigned long Type = Flags & Value_TypeMask;
    return Type >= Value_Object && Type <= Value_LastObjectType;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsObject_AS3_All

// @f4 0x1420b48c0  Scaleform/gfx/as3/as3_value.h:1376
namespace ns_Scaleform_GFx_AS3_Value_IsObject_KindType {
// src: PC_PDB_2019 0x1420b48c0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // An AS3 value. Only the static kind classification is used here; the object-like kinds
            // are the four entries of one contiguous range.
            class Value
            {
            public:
                enum KindType
                {
                    kKindFirst = 0,
                    kObjectFirst = 12,
                    kObjectLast = 15
                };

                static bool IsObject(KindType k);
            };

            // src: PC_PDB_2019 0x1420b48c0
            bool Value::IsObject(Value::KindType k)
            {
                return static_cast<unsigned int>(k - Value::kObjectFirst)
                       <= Value::kObjectLast - Value::kObjectFirst;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsObject_KindType

// @f4 0x1420b48d0  Scaleform/gfx/as3/as3_traits.h:822
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_IsOfType {
namespace Scaleform {
class MemoryHeap;
class ArrayDefaultPolicy { size_t capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* data;
    size_t size;
    Policy policy;
};
template<class T, int Stat, class Policy> class ArrayDH {
    T* data;
    size_t size;
    Policy policy;
    MemoryHeap* heap;
};
template<class T> class AutoPtr { T* pointer; bool owner; };
namespace GFx {
class ASString;
namespace AS3 {
class Value;
class VM;
class VMAbcFile;
class CheckResult;
class Class;
class Object;
class VTable;
namespace Instances { namespace fl { class GlobalObjectScript; } }

template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
template<class T> class SPtr {
    T* pointer;
public:
    T* GetPtr() const { return pointer; }
};

class AbsoluteIndex { intptr_t index; };
class Slots {
    struct Pair;
    struct NameIndexTable;
    size_t inheritedSlotCount;
    const Slots* parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> entries;
    NameIndexTable* nameIndex;
};
enum BuiltinTraitsType { traitsFunction = 9 };
class Traits : public GASRefCountBase, public Slots {
    AbsoluteIndex firstOwnSlot;
    AbsoluteIndex nextValueSlot;
    unsigned memSize;
    uintptr_t flags;
    BuiltinTraitsType builtinType;
    VM& vm;
    SPtr<Class> constructor;
protected:
    SPtr<const Traits> parent;
private:
    AutoPtr<VTable> vtable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> storedScope;
public:
    enum QNameFormat : int;
    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat) const = 0;
    virtual unsigned GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object&) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;
};
namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    virtual void MakeObject(Value&, Traits&);
    virtual void AS3Constructor(const AS3::Traits&, const Value&, unsigned, const Value*) const;
    virtual bool SupportsInterface(const Traits&) const;
};
}
namespace ClassTraits {
class Traits : public AS3::Traits {
    SPtr<InstanceTraits::Traits> instanceTraits;
public:
    bool IsOfType(const Traits&) const;
};

// src: PC_PDB_2019 0x1420b48d0
bool Traits::IsOfType(const Traits& other) const
{
    const Traits* current = this;
    if (&other == current)
        return true;
    while (current) {
        if (current->instanceTraits.GetPtr()->SupportsInterface(*other.instanceTraits.GetPtr()))
            return true;
        current = static_cast<const Traits*>(current->parent.GetPtr());
        if (current == &other)
            return true;
    }
    return false;
}
}}}}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_IsOfType

// @f4 0x1420b4940  Scaleform/gfx/as3/as3_instance.h:102
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_IsOfType {
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
class Traits {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool SupportsInterface(const Traits& other) const;   // 68
    bool IsOfType(const Traits& other) const;
    const Traits* GetParent() const { return pParent; }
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    const Traits* pParent;   // 90
};
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420b4940
bool InstanceTraits::Traits::IsOfType(const Traits& other) const {
    const Traits* cur = this;
    if (&other == cur)
        return true;
    while (cur) {
        if (cur->SupportsInterface(other))
            return true;
        cur = cur->GetParent();
        if (cur == &other)
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_IsOfType

// @f4 0x1420b49a0  Scaleform/gfx/as3/as3_vm.cpp:2329
namespace ns_Scaleform_GFx_AS3_VM_IsOfType_char {
namespace Scaleform {

class StringDataPtr {
public:
    const char* pString;
    unsigned __int64 Length;
    StringDataPtr(const char* p) throw() { pString = p; Length = p ? strlen(p) : 0; }
};

namespace GFx { namespace AS3 {

class RefCount {
public:
    int count;
};

class IRelease {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void Release(RefCount*);
};
extern "C" {
    extern void* Scaleform_Memory_pGlobalHeap;
    void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
}

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    unsigned __int64 Bonus;
    union VU {
        int SInt;
        unsigned int UInt;
        void* Ptr;
        unsigned __int64 q[2];
    } value;

    __forceinline void Release()
    {
        unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9) {
            unsigned int shifted = flags >> 9;
            bool isRef = (shifted & 1) != 0;
            if (isRef) {
                RefCount* ref = reinterpret_cast<RefCount*>(Bonus);
                if (--ref->count == 0)
                    reinterpret_cast<IRelease*>(Scaleform_Memory_pGlobalHeap)->Release(ref);
                unsigned int f = Flags & 0xfffffde0;
                Bonus = 0;
                value.q[0] = 0;
                value.q[1] = 0;
                Flags = f;
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

template <class T> class SPtr;

template <unsigned int N> class RefCountBaseGC {
public:
    void* vtbl_;
    char pad_[0x20 - 8];
    unsigned int refCount_;
private:
    friend class SPtr<RefCountBaseGC<N> >;
    void ReleaseInternal() const throw();
};

class VM;

template <class T> class SPtr {
public:
    T* pObject;
    ~SPtr() throw() {
        T* p = pObject;
        if (!p) return;
        if ((size_t)p & 1) return;
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }
};

class Multiname {
public:
    unsigned int Kind;
    unsigned int pad04;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;
    Multiname(const VM&, const StringDataPtr&) throw();
    ~Multiname() throw() {}
};

namespace ClassTraits {
class Traits {
public:
    bool IsOfType(const Traits&) const;
};
}

class VMAppDomain;

class VM {
public:
    char pad0[0x1a0];
    VMAppDomain* pAppDomain;
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname&, VMAppDomain&);
    bool IsOfType(const Value&, const ClassTraits::Traits&) const;
    bool IsOfType(const Value&, const char*, VMAppDomain&);
};

} } }

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 0x1420b49a0
bool VM::IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain) throw()
{
    Multiname mn(*this, StringDataPtr(type_name));
    const ClassTraits::Traits* ct = Resolve2ClassTraits(mn, appDomain);
    bool result;
    if (ct && IsOfType(v, *ct))
        result = true;
    else
        result = false;
    mn.Name.Release();
    return result;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_IsOfType_char

// @f4 0x1420b4ac0  Scaleform/gfx/as3/as3_vm.cpp:2345
namespace ns_Scaleform_GFx_AS3_VM_IsOfType_ClassTraits {
namespace Scaleform {
namespace GFx {
namespace AS3 {

enum BuiltinTraitsType { // src: PDB 1.10.155
    Traits_Unknown = 0,
    Traits_Boolean = 1,
    Traits_SInt = 2,
    Traits_UInt = 3,
    Traits_Number = 4,
    Traits_String = 5
};

class Traits;
class Class;

namespace ClassTraits {
class Traits {
public:
    char pad_00[0x78];
    BuiltinTraitsType TraitsType; // src: PDB 1.10.155

    bool IsOfType(const Traits& other) const;
};
} // namespace ClassTraits

class Object {
public:
    char pad_00[0x28];
    AS3::Traits* pTraits; // src: PDB 1.10.155
};

class Class {
public:
    char pad_00[0x28];
    ClassTraits::Traits* pTraits; // src: PDB 1.10.155
};

class Traits {
public:
    Class& GetClass();
};

class Value {
public:
    unsigned long Flags; // src: PDB 1.10.155
    unsigned long pad_04;
    void* Bonus; // src: PDB 1.10.155
    union {
        int VInt; // src: PDB 1.10.155
        unsigned int VUInt;
        double VNumber; // src: PDB 1.10.155
        const char* VStr; // src: PDB 1.10.155
        Object* VObj;
    } value; // src: PDB 1.10.155
};

class VM {
public:
    char pad_00[0x1d8];
    const ClassTraits::Traits* TraitsObject; // src: PDB 1.10.155

    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    bool IsOfType(const Value& v, const ClassTraits::Traits& ctr) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
Scaleform::GFx::AS3::Class* Scaleform_GFx_AS3_Traits_GetClass_AS3_All(Scaleform::GFx::AS3::Traits* traits);
const Scaleform::GFx::AS3::ClassTraits::Traits* Scaleform_GFx_AS3_VM_GetClassTraits(const Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::Value* v);
bool Scaleform_GFx_AS3_ClassTraits_Traits_IsOfType(const Scaleform::GFx::AS3::ClassTraits::Traits* self, const Scaleform::GFx::AS3::ClassTraits::Traits* ctr);
double modf_2(double, double*);
}

// src: PC_PDB_2019 0x1420b4ac0
bool Scaleform::GFx::AS3::VM::IsOfType(const Value& v, const ClassTraits::Traits& ctr) const
{
    BuiltinTraitsType traitsType = ctr.TraitsType;

    switch (static_cast<int>(v.Flags & 0x1F)) {
    case 0:
        return false;
    case 1:
        return traitsType == Traits_Boolean || &ctr == TraitsObject;
    case 2:
        if (traitsType == Traits_UInt) {
            return v.value.VInt >= 0;
        }
        if (traitsType == Traits_Number) {
            return true;
        }
        return traitsType == Traits_SInt || &ctr == TraitsObject;
    case 3:
        if (traitsType == Traits_SInt) {
            return v.value.VUInt <= 0x7FFFFFFFu;
        }
        if (traitsType == Traits_Number) {
            return true;
        }
        return traitsType == Traits_UInt || &ctr == TraitsObject;
    case 4: {
        double r;
        if (modf_2(v.value.VNumber, &r) == 0.0) {
            if (traitsType == Traits_UInt) {
                return r >= 0.0 && r <= 4294967295.0;
            }
            if (traitsType == Traits_SInt) {
                return r >= -2147483648.0 && r <= 2147483647.0;
            }
        }
        return traitsType == Traits_Number || &ctr == TraitsObject;
    }
    case 10:
        if (v.value.VStr == NULL) {
            return traitsType >= Traits_Boolean && traitsType <= Traits_Number;
        }
        return traitsType == Traits_String || &ctr == TraitsObject;
    case 12:
        if (v.value.VObj == NULL) {
            return traitsType >= Traits_Boolean && traitsType <= Traits_Number;
        }
        // fall through
    case 11:
    case 14:
    case 15:
    case 16:
    case 17:
        return Scaleform_GFx_AS3_ClassTraits_Traits_IsOfType(Scaleform_GFx_AS3_VM_GetClassTraits(this, &v), &ctr);
    case 13:
        if (v.value.VObj == NULL) {
            return traitsType >= Traits_Boolean && traitsType <= Traits_Number;
        }
        return Scaleform_GFx_AS3_ClassTraits_Traits_IsOfType(Scaleform_GFx_AS3_Traits_GetClass_AS3_All(v.value.VObj->pTraits)->pTraits, &ctr);
    default:
        return false;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsOfType_ClassTraits

// @f4 0x1420b4e80  Scaleform/gfx/as3/as3_traits.cpp:1478
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {

class TypeInterface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual bool unknown068(TypeInterface* other);
};

class Traits
{
public:
    bool IsParentTypeOf(const Traits& object) const;

    uint8_t unknown000[0x90];
    Traits* unknown090;
    uint8_t unknown098[0x30];
    TypeInterface* unknown0c8;
};

}
}
}
}

using namespace Scaleform::GFx::AS3::ClassTraits;

bool Traits::IsParentTypeOf(const Traits& other) const
{
    if (this == &other)
        return true;
    if (&other != nullptr)
    {
        const Traits* current = &other;
        do
        {
            TypeInterface* sourceType = current->unknown0c8;
            TypeInterface* targetType = this->unknown0c8;
            if (sourceType->unknown068(targetType))
                return true;
            current = current->unknown090;
            if (current == this)
                return true;
        } while (current != nullptr);
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf

// @f4 0x1420b4ef0  Scaleform/gfx/as3/as3_instance.cpp:95
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_IsParentTypeOf {
struct Traits {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual bool unk68(Traits* other);

    uint8_t unk08_data[0x90 - 8];
    Traits* next;
    bool IsParentTypeOf(Traits* node);
};

bool Traits::IsParentTypeOf(Traits* other)
{
    if (this == other)
        return true;

    if (other != 0)
    {
        do
        {
            if (other->unk68(this))
                return true;
            other = other->next;
            if (other == this)
                return true;
        } while (other != 0);
    }

    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_IsParentTypeOf

// @f4 0x1420b4f50  Scaleform/gfx/as3/as3_movieroot.cpp:3386
struct LoadQueueEntryMT_LoadMovie;

struct LoadQueueEntryMT_LoadMovie
{
    uint8_t pad0[0x28];
    void* pPreloadTask; // +0x28
};

void Scaleform_GFx_MoviePreloadTask_IsDone(void*);

void Scaleform_GFx_AS3_LoadQueueEntryMT_LoadMovie_IsPreloadingFinished(LoadQueueEntryMT_LoadMovie* apArg1)
{
    Scaleform_GFx_MoviePreloadTask_IsDone(apArg1->pPreloadTask);
}

// @f4 0x1420b4f60  Scaleform/gfx/as3/as3_value.h:1414
namespace ns_Scaleform_GFx_AS3_Value_IsPrimitive_AS3_All {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Value
{
public:
    bool IsPrimitive() const;

    int32_t type;
};

bool Value::IsPrimitive() const
{
    int32_t valueType = type & 0x1f;
    if (valueType < 5 || valueType == 10)
        return true;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsPrimitive_AS3_All

// @f4 0x1420b4f80  Scaleform/gfx/as3/as3_value.h:1413
namespace ns_Scaleform_GFx_AS3_Value_IsPrimitive_KindType {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    enum KindType
    {
        Undefined = 0
    };
};

}
}
}

bool Scaleform_GFx_AS3_Value_IsPrimitive_KindType(Scaleform::GFx::AS3::Value::KindType k)
{
    return k < 5 || k == 10;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsPrimitive_KindType

// @f4 0x1420b4f90  Scaleform/gfx/as3/as3_tracer.cpp:9106
uint8_t Scaleform_GFx_AS3_Tracer_IsPrimitiveType(int64_t self,int64_t tr)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x20) + 0x28) + 0x28);
  value2 = *(uint64_t *)(value1 + 0x1f0);
  if ((((tr == *(int64_t *)(value2 + 200)) || (tr == *(int64_t *)(value1 + 0x270))) ||
      (tr == *(int64_t *)(value1 + 0x268))) ||
     (((value2 = *(uint64_t *)(value1 + 0x200), tr == *(int64_t *)(value2 + 200) ||
       (value2 = *(uint64_t *)(value1 + 0x208), tr == *(int64_t *)(value2 + 200))) ||
      ((value2 = *(uint64_t *)(value1 + 0x1f8), tr == *(int64_t *)(value2 + 200) ||
       (value2 = *(uint64_t *)(value1 + 0x210), tr == *(int64_t *)(value2 + 200))))))) {
    return (1);
  }
  return (uint8_t)(value2 & 0xffffffffffffff00);
}

// @f4 0x1420b5010  Scaleform/gfx/as3/as3_vm.cpp:5120
namespace ns_Scaleform_GFx_AS3_VM_IsPrimitiveType_AS3_All {
typedef uint64_t code_t(...);

uint8_t Scaleform_GFx_AS3_VM_IsPrimitiveType_AS3_All(int64_t self,int64_t tr)
{
  uint8_t u1;
  uint8_t field = *(uint8_t *)(tr + 0x70);
  uint8_t shifted = (uint8_t)(field >> 5);
  uint8_t inverted = (uint8_t)~shifted;

  if ((inverted & 1) != 0) {
    u1 = 0;
    if (((tr == *(int64_t *)(*(int64_t *)(self + 0x1f0) + 200)) || (tr == *(int64_t *)(*(int64_t *)(self + 0x210) + 200))) || ((tr == *(int64_t *)(*(int64_t *)(self + 0x200) + 200) || ((tr == *(int64_t *)(*(int64_t *)(self + 0x208) + 200) || (tr == *(int64_t *)(*(int64_t *)(self + 0x1f8) + 200))))))) {
      u1 = 1;
    }
    return u1;
  }
  u1 = 0;
  if ((((tr == *(int64_t *)(self + 0x1f0)) || (tr == *(int64_t *)(self + 0x210))) || (tr == *(int64_t *)(self + 0x200))) || ((tr == *(int64_t *)(self + 0x208) || (tr == *(int64_t *)(self + 0x1f8))))) {
    u1 = 1;
  }
  return u1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsPrimitiveType_AS3_All

// @f4 0x1420b50b0  Scaleform/gfx/as3/as3_vm.cpp:5105
namespace ns_Scaleform_GFx_AS3_VM_IsPrimitiveType_ClassTraits {
struct VM
{
    uint8_t unk000[0x1f0];
    void* field1f0;
    void* field1f8;
    void* field200;
    void* field208;
    void* field210;
    bool IsPrimitiveType(void* value);
};

bool VM::IsPrimitiveType(void* tr)
{
    return tr == field1f0
        || tr == field210
        || tr == field200
        || tr == field208
        || tr == field1f8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsPrimitiveType_ClassTraits

// @f4 0x1420b50f0  Scaleform/gfx/as3/as3_vm.cpp:5090
uint8_t Scaleform_GFx_AS3_VM_IsPrimitiveType_InstanceTraits(int64_t self, uint64_t tr)
{
  bool result = false;

  if (tr == *(uint64_t *)(*(int64_t *)(self + 0x1f0) + 0xc8)) {
    result = true;
  } else if (tr == *(uint64_t *)(*(int64_t *)(self + 0x210) + 0xc8)) {
    result = true;
  } else if (tr == *(uint64_t *)(*(int64_t *)(self + 0x200) + 0xc8) ||
             tr == *(uint64_t *)(*(int64_t *)(self + 0x208) + 0xc8) ||
             tr == *(uint64_t *)(*(int64_t *)(self + 0x1f8) + 0xc8)) {
    result = true;
  }

  return result;
}

// @f4 0x1420b5150  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:114
struct NamespaceInfo;

struct NamespaceInfo
{
    int Kind; // +0x0
    bool IsPublic();
};


bool NamespaceInfo::IsPublic()
{
    return ((Kind & 0xfffffffb) == 0);
}

// @f4 0x1420b5160  Scaleform/gfx/as3/as3_object.h:159
namespace ns_Scaleform_GFx_AS3_Multiname_IsQName {
// src: PC_PDB_2019 0x1420b5160

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Multiname
{
public:
    bool IsQName() const;

private:
    unsigned int Kind;          // +0x00
    char m_kUnused04[0x2C];     // +0x04
};

bool Multiname::IsQName() const
{
    const int iKind = (int)(Kind & 3);

    return iKind == 0 || iKind == 1;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Multiname_IsQName

// @f4 0x1420b5170  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:237
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsQName {
// src: PC_PDB_2019 0x1420b5170
// Scaleform::GFx::AS3::Abc::Multiname::IsQName

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

enum MultinameKind
{
    MN_Invalid = 0
};

class Multiname
{
public:
    bool IsQName() const;

private:
    long Ind;                   // 0x00
    long NextIndex;             // 0x04
    long NameIndex;             // 0x08
    MultinameKind Kind;         // 0x0C
};

} } } } // namespace Scaleform::GFx::AS3::Abc

bool Scaleform::GFx::AS3::Abc::Multiname::IsQName() const
{
    const int bits = static_cast<int>(Kind) & 0x3;
    return bits == 0 || bits == 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsQName

// @f4 0x1420b5180  Scaleform/gfx/as3/as3_value.cpp:1573
namespace ns_Scaleform_GFx_AS3_IsQNameObject {
// bool Scaleform::GFx::AS3::IsQNameObject(Scaleform::GFx::AS3::Value const& v)
// src: PC_PDB_2019 0x1420b5180
namespace Scaleform { namespace GFx { namespace AS3 {

enum BuiltinTraitsType { Traits_QName = 12 };

class Traits
{
public:
    char pad[0x70];
    unsigned char Flags;
    char pad2[0x78 - 0x71];
    BuiltinTraitsType TraitsType;

    bool IsClassTraits() const { return (Flags >> 5) & 1; }
    bool IsInstanceTraits() const { return (unsigned char)~(Flags >> 5) & 1; }
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
};

class Object
{
public:
    char pad[0x28];
    Traits* pTraits;
    const Traits& GetTraits() const { return *pTraits; }
};

class Value
{
public:
    unsigned int Flags;
    void* Bonus;
    Object* VObj;
    void* pad;

    unsigned int GetKind() const { return Flags & 0x1F; }
    bool IsObjectKind() const { int k = (int)GetKind(); return k >= 12 && k <= 15; }
    Object* GetObject() const { return VObj; }
};

// src: PC_PDB_2019 0x1420b5180
bool IsQNameObject(const Value& v)
{
    bool result = false;
    if (v.IsObjectKind() && v.GetObject())
    {
        const Traits& tr = v.GetObject()->GetTraits();
        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            result = true;
    }
    return result;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_IsQNameObject

// @f4 0x1420b51c0  Scaleform/gfx/as3/as3_slot.h:151
bool Scaleform_GFx_AS3_SlotInfo_IsReadonly(const void *self)
{
    return (*(const unsigned char *)self & 3) != 0;
}

// @f4 0x1420b51d0  Scaleform/gfx/as3/as3_gc.h:274
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_IsRefCntZero {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


bool Scaleform_GFx_AS3_RefCountBaseGC_328_IsRefCntZero(Object* apArg1)
{
    return ((apArg1->m20 & 0x3fffff) == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_IsRefCntZero

// @f4 0x1420b51e0  Scaleform/gfx/as3/as3_value.h:1421
namespace ns_Scaleform_GFx_AS3_Value_IsRefCounted_AS3_All {
// src: PC_PDB_2019 0x1420b51e0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // An AS3 value; the low bits of its flags word hold the kind.
            class Value
            {
            public:
                bool IsRefCounted() const;

                unsigned long Flags;
            };

            // src: PC_PDB_2019 0x1420b51e0
            bool Value::IsRefCounted() const
            {
                return static_cast<int>(Flags & 0x1f) > 9;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsRefCounted_AS3_All

// @f4 0x1420b51f0  Scaleform/gfx/as3/as3_value.h:1419
// src: PC_PDB_2019 0x1420b51f0
bool Scaleform_GFx_AS3_Value_IsRefCounted(int k)
{
    return k > 9;
}

// @f4 0x1420b5200  Scaleform/gfx/as3/as3_object.h:166
namespace ns_Scaleform_GFx_AS3_Multiname_IsRunTime {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Abc
{
enum MultinameKind
{
    MN_NS_Qualified = 0,
    MN_NS_Runtime = 1,
    MN_NS_Mask = 0x03,
    MN_NameLate = 0x04
};
}

class Multiname
{
public:
    bool IsRunTime() const;

private:
    bool IsNameLate() const;

    Abc::MultinameKind Kind;
    void* Obj;
};

bool Multiname::IsNameLate() const
{
    return (Kind & Abc::MN_NameLate) != 0;
}

// src: PC_PDB_2019 0x1420b5200
bool Multiname::IsRunTime() const
{
    return (Kind & Abc::MN_NS_Mask) == Abc::MN_NS_Runtime || IsNameLate();
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_IsRunTime

// @f4 0x1420b5220  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:245
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsRunTime {
struct Multiname;

struct Multiname
{
    uint8_t pad0[0xc];
    int mc; // +0xc
    bool IsRunTime();
};


bool Multiname::IsRunTime()
{
    return ((mc & 3) == 1);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsRunTime

// @f4 0x1420b5230  Scaleform/gfx/as3/as3_tracer.h:1382
namespace ns_Scaleform_GFx_AS3_Tracer_IsSIntType {
namespace Scaleform { namespace GFx { namespace AS3
{
    class Traits
    {
    public:
        virtual ~Traits();
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            AS3::Traits* GetInstanceTraits() const { return ITraits; }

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
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            AS3::Traits* ITraits;
        };
    }

    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kInstanceTraits = 8,
            kClassTraits = 9
        };

        KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
        Traits* GetTraits() const { return value.VTraits; }

        unsigned long Flags;
        void*         Bonus;
        struct VU
        {
            Traits* VTraits;
            void*   VS2;
        } value;
    };

    class VM
    {
    public:
        virtual ~VM();

        Traits& GetValueTraits(const Value& v) const;

            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            ClassTraits::Traits* TraitsClassClass;
            ClassTraits::Traits* TraitsObject;
            uint64_t unk1E0;
            uint64_t unk1E8;
            ClassTraits::Traits* TraitsBoolean;
            uint64_t unk1F8;
            ClassTraits::Traits* TraitsInt;
            uint64_t unk208;
            uint64_t unk210;
            uint64_t unk218;
            uint64_t unk220;
            uint64_t unk228;
            uint64_t unk230;
            uint64_t unk238;
            uint64_t unk240;
            uint64_t unk248;
            uint64_t unk250;
            uint64_t unk258;
            uint64_t unk260;
            uint64_t unk268;
            Traits* TraitsVoid;
    };

    class VMAbcFile
    {
    public:
        virtual ~VMAbcFile();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        VM&      VMRef;
    };

    class CallFrame
    {
    public:
        VM& GetVM() const { return pFile->VMRef; }

        uint64_t   unk00;
        uint64_t   unk08;
        uint64_t   unk10;
        uint64_t   unk18;
        uint64_t   unk20;
        VMAbcFile* pFile;
    };

    class Tracer
    {
    public:
        VM& GetVM() const { return CF.GetVM(); }

        const Traits* GetValueTraits(const Value& v) const
        {
            switch (v.GetKind())
            {
            case Value::kUndefined:
                return GetVM().TraitsVoid;
            case Value::kInstanceTraits:
                return v.GetTraits();
            case Value::kClassTraits:
                return v.GetTraits();
            default:
                break;
            }
            return &GetVM().GetValueTraits(v);
        }

        bool IsSIntType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b5230
    bool Tracer::IsSIntType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsInt->GetInstanceTraits();
    }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Tracer_IsSIntType

// @f4 0x1420b52e0  Scaleform/gfx/as3/as3_vm.cpp:2127
namespace ns_Scaleform_GFx_AS3_IsScaleformGFx {
extern int S11_AS3_All;
extern uint64_t scaleform_gfx;
extern uint64_t scaleform_gfx_Size;
int strncmp_2(const char*, const char*, uint64_t);

struct Namespace
{
    char* name;
    uint8_t pad8[0x18];
    uint32_t length;
};

struct Object
{
    uint8_t pad0[0x38];
    Namespace* ns;
};

bool Scaleform_GFx_AS3_IsScaleformGFx(const Object* ns)
{
    int flags = S11_AS3_All;
    uint64_t scaleformGfxLength;
    const char* scaleformGfxName;

    if ((flags & 1) == 0)
    {
        scaleformGfxName = "scaleform.gfx";
        flags |= 1;
        scaleform_gfx = (uint64_t)scaleformGfxName;
        S11_AS3_All = flags;
        scaleformGfxLength = 13;
        scaleform_gfx_Size = scaleformGfxLength;
    }
    else
    {
        scaleformGfxLength = scaleform_gfx_Size;
        scaleformGfxName = (const char*)scaleform_gfx;
    }

    const Namespace* value = ns->ns;
    uint64_t nameLength = (uint64_t)value->length;
    if (nameLength >= scaleformGfxLength && strncmp_2(value->name, scaleformGfxName, scaleformGfxLength) == 0)
        return true;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_IsScaleformGFx

// @f4 0x1420b53d0  Scaleform/gfx/GFx_PlayerImpl.h:857
namespace ns_Scaleform_GFx_MovieImpl_IsShutdowning {
namespace Scaleform
{
namespace GFx
{
class MovieImpl
{
public:
    bool IsShutdowning() const;

    unsigned char m_pad_0000[0x88];            // +0x0000
    void* pRenderRoot;                         // +0x0088
    unsigned char m_pad_0090[0x2F84 - 0x90];   // +0x0090
    unsigned int Flags2;                       // +0x2F84
};

// src: PC_PDB_2019 0x1420b53d0
bool MovieImpl::IsShutdowning() const
{
    const bool bFlagged = ((Flags2 >> 2) & 1) != 0;
    return !pRenderRoot || bFlagged;
}
}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsShutdowning

// @f4 0x1420b53f0  Scaleform/gfx/as3/abc/AS3_Abc.h:705
namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_IsSlotOrConst {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitInfo
                {
                public:
                    enum Type
                    {
                        tSlot = 0,
                        tMethod = 1,
                        tGetter = 2,
                        tSetter = 3,
                        tClass = 4,
                        tFunction = 5,
                        tConst = 6
                    };

                    Type GetType() const { return static_cast<Type>(kind & 0x0F); }
                    bool IsSlotOrConst() const;

                    unsigned char kind;
                    long name_ind;
                    long SlotId;
                    long Ind;
                };

                // src: PC_PDB_2019 0x1420b53f0
                bool TraitInfo::IsSlotOrConst() const
                {
                    switch (GetType())
                    {
                    case tSlot:
                    case tConst:
                        return true;
                    default:
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_IsSlotOrConst

// @f4 0x1420b5410  Scaleform/gfx/GFx_DisplayObject.h:627
namespace ns_Scaleform_GFx_DisplayObjectBase_IsSprite {
// src: PC_PDB_2019 0x1420b5410

namespace Scaleform
{
    namespace GFx
    {
        // A display object; its flag word sits at 0x6a.
        class DisplayObjectBase
        {
        public:
            bool IsSprite() const;

        private:
            uint8_t m_reserved[0x6a];
            unsigned short Flags;
        };

        // src: PC_PDB_2019 0x1420b5410
        bool DisplayObjectBase::IsSprite() const
        {
            return ((Flags >> 10) & 1) != 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsSprite

// @f4 0x1420b5420  Scaleform/gfx/as3/as3_avminteractiveobj.h:122
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmInteractiveObj_IsStage()
{
    return false;
}

// @f4 0x1420b5430  Scaleform/gfx/as3/as3_avmstage.h:138
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmStage_IsStage()
{
    return true;
}

// @f4 0x1420b5440  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:703
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_IsStageAccessible {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct DisplayObject
{
    unsigned char beforeParent[0x38];
    DisplayObject* pParent;                 // 0x38
    unsigned char beforeFlags[0x2a];
    unsigned short flags;                   // 0x6a
    unsigned char blendMode;                // 0x6c
    unsigned char avmObjOffset;             // 0x6d

    bool IsInteractiveObject() const
    {
        return (unsigned char)(flags >> 7) & 1;
    }
};

struct AvmObjBase
{
    virtual void unk00();
    virtual void* getAS3Obj();              // slot 1
};

struct AvmInteractiveObj
{
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0a(); virtual void vf0b();
    virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual bool IsStage();

    unsigned char pad00[0x10];
    DisplayObject* pDispObj;                // 0x18
    unsigned char pad18[0x18];

    AvmInteractiveObj* GetAvmParent() const;
};

static inline AvmInteractiveObj* ToAvmInteractiveObj(DisplayObject* obj)
{
    if (!obj)
        return nullptr;
    AvmObjBase* base = (AvmObjBase*)((unsigned char*)obj + (uintptr_t)obj->avmObjOffset * 4);
    void* as3 = base->getAS3Obj();
    return as3 ? (AvmInteractiveObj*)((unsigned char*)as3 - sizeof(AvmInteractiveObj)) : nullptr;
}

inline AvmInteractiveObj* AvmInteractiveObj::GetAvmParent() const
{
    return ToAvmInteractiveObj(pDispObj->pParent);
}

struct AvmDisplayObj
{
    unsigned char pad00[0x18];
    DisplayObject* pDispObj;                // 0x18
    unsigned char pad18[0x20];

    AvmInteractiveObj* GetAvmParent() const;
    bool IsStageAccessible() const;
};

inline AvmInteractiveObj* AvmDisplayObj::GetAvmParent() const
{
    return ToAvmInteractiveObj(pDispObj->pParent);
}

// src: PC_PDB_2019 0x1420b5440
bool AvmDisplayObj::IsStageAccessible() const
{
    if (pDispObj->IsInteractiveObject() && ToAvmInteractiveObj(pDispObj)->IsStage())
        return true;

    AvmInteractiveObj* p = GetAvmParent();
    for (; p && p->GetAvmParent(); p = p->GetAvmParent())
        ;
    if (p)
        return p->IsStage();
    return false;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_IsStageAccessible

// @f4 0x1420b5540  Scaleform/gfx/as3/abc/as3_abc_type.h:382
namespace ns_Scaleform_GFx_AS3_TypeInfo_IsString {
// bool Scaleform::GFx::AS3::TypeInfo::IsString() const
// src: PC_PDB_2019 0x1420b5540
namespace Scaleform { namespace GFx { namespace AS3 {

struct TypeInfo
{
    void* pad[2];
    const char* Name;
    const char* PkgName;
    void* pad2[2];
    bool IsString() const;
};

// src: PC_PDB_2019 0x1420b5540
bool TypeInfo::IsString() const
{
    if (PkgName && *PkgName)
        return false;
    const char* s = "String";
    unsigned __int64 i = 0;
    do
    {
        char c = Name[i++];
        if (c != s[i - 1])
            return false;
    } while (i != 7);
    return true;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_TypeInfo_IsString

// @f4 0x1420b5580  Scaleform/gfx/as3/as3_value.h:1359
namespace ns_Scaleform_GFx_AS3_Value_IsString_AS3_All {
struct Value;

struct Value
{
    int m0; // +0x0
    bool IsString();
};


bool Value::IsString()
{
    return ((m0 & 0x1f) == 0xa);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsString_AS3_All

// @f4 0x1420b5590  Scaleform/gfx/as3/as3_value.h:1358
namespace ns_Scaleform_GFx_AS3_Value_IsString_KindType {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Value {
    enum KindType {
        KindType_String = 10
    };

    static bool IsString(KindType k);
};

// src: PC_PDB_2019 0x1420b5590
bool Value::IsString(KindType k) {
    return k == KindType_String;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_IsString_KindType

// @f4 0x1420b55a0  Scaleform/gfx/as3/as3_tracer.h:1355
namespace ns_Scaleform_GFx_AS3_Tracer_IsStringType {
namespace Scaleform { namespace GFx { namespace AS3
{
    class Traits
    {
    public:
        virtual ~Traits();
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            AS3::Traits* GetInstanceTraits() const { return ITraits; }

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
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            AS3::Traits* ITraits;
        };
    }

    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kInstanceTraits = 8,
            kClassTraits = 9
        };

        KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
        Traits* GetTraits() const { return value.VTraits; }

        unsigned long Flags;
        void*         Bonus;
        struct VU
        {
            Traits* VTraits;
            void*   VS2;
        } value;
    };

    class VM
    {
    public:
        virtual ~VM();

        Traits& GetValueTraits(const Value& v) const;

            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            ClassTraits::Traits* TraitsClassClass;
            ClassTraits::Traits* TraitsObject;
            uint64_t unk1E0;
            uint64_t unk1E8;
            ClassTraits::Traits* TraitsBoolean;
            uint64_t unk1F8;
            uint64_t unk200;
            uint64_t unk208;
            ClassTraits::Traits* TraitsString;
            uint64_t unk218;
            uint64_t unk220;
            uint64_t unk228;
            uint64_t unk230;
            uint64_t unk238;
            uint64_t unk240;
            uint64_t unk248;
            uint64_t unk250;
            uint64_t unk258;
            uint64_t unk260;
            uint64_t unk268;
            Traits* TraitsVoid;
    };

    class VMAbcFile
    {
    public:
        virtual ~VMAbcFile();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        VM&      VMRef;
    };

    class CallFrame
    {
    public:
        VM& GetVM() const { return pFile->VMRef; }

        uint64_t   unk00;
        uint64_t   unk08;
        uint64_t   unk10;
        uint64_t   unk18;
        uint64_t   unk20;
        VMAbcFile* pFile;
    };

    class Tracer
    {
    public:
        VM& GetVM() const { return CF.GetVM(); }

        const Traits* GetValueTraits(const Value& v) const
        {
            switch (v.GetKind())
            {
            case Value::kUndefined:
                return GetVM().TraitsVoid;
            case Value::kInstanceTraits:
                return v.GetTraits();
            case Value::kClassTraits:
                return v.GetTraits();
            default:
                break;
            }
            return &GetVM().GetValueTraits(v);
        }

        bool IsStringType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b55a0
    bool Tracer::IsStringType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsString->GetInstanceTraits();
    }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Tracer_IsStringType

// @f4 0x1420b56b0  Scaleform/gfx/as3/as3_avmbutton.h:113
namespace ns_Scaleform_GFx_AS3_AvmButton_IsTabable_AS3_All {
struct Obj {
    virtual bool v0(); virtual bool CreateRenderNode(); virtual bool GetMatrix(); virtual bool SetMatrix(); virtual bool GetMatrix3D();
    virtual bool SetMatrix3D(); virtual bool GetProjectionMatrix3D(); virtual bool SetProjectionMatrix3D(); virtual bool ClearProjectionMatrix3D(); virtual bool GetViewMatrix3D();
    virtual bool SetViewMatrix3D(); virtual bool ClearViewMatrix3D(); virtual bool UpdateViewAndPerspective(); virtual bool UpdateTransform3D(); virtual bool Has3D();
    virtual bool GetBlendMode(); virtual bool SetBlendMode(); virtual bool GetRatio(); virtual bool SetRatio(); virtual bool SetScale9Grid();
    virtual bool PropagateScale9GridExists(); virtual bool SetX(); virtual bool GetX(); virtual bool SetY(); virtual bool GetY();
    virtual bool SetZ(); virtual bool GetZ(); virtual bool SetXScale(); virtual bool GetXScale(); virtual bool SetYScale();
    virtual bool GetYScale(); virtual bool SetZScale(); virtual bool GetZScale(); virtual bool SetRotation(); virtual bool GetRotation();
    virtual bool SetXRotation(); virtual bool GetXRotation(); virtual bool SetYRotation(); virtual bool GetYRotation(); virtual bool SetFOV();
    virtual bool GetFOV(); virtual bool SetFocalLength(); virtual bool GetFocalLength(); virtual bool SetProjectionCenter(); virtual bool GetProjectionCenter();
    virtual bool SetWidth(); virtual bool GetWidth(); virtual bool SetHeight(); virtual bool GetHeight(); virtual bool GetMouseX();
    virtual bool GetMouseY(); virtual bool GetAcceptAnimMoves(); virtual bool GetContinueAnimationFlag(); virtual bool SetAcceptAnimMoves(); virtual bool GetCacheAsBitmap();
    virtual bool SetCacheAsBitmap(); virtual bool SetFilters(); virtual bool GetFilters(); virtual bool SetVisible();
    virtual bool IsTabable();   // slot 59 (+0x1d8)  src: reasoned
    char pad[0xb8 - 8];
    uint32_t flags;
    int16_t tabIndex;
};

struct AvmBase { char pad[0x20]; };

// src: PC_PDB_2019 0x1420b56b0
bool Scaleform_GFx_AS3_AvmButton_IsTabable(char* self) {
    Obj* o = *(Obj**)(self - 0x20);
    bool tabable = o->IsTabable();
    if (!tabable) {
        return tabable;
    }
    o = *(Obj**)(self - 0x20);
    uint32_t f = o->flags & 0x60;
    bool r;
    if (f) {
        r = (f == 0x60);
    } else {
        r = o->tabIndex > 0;
    }
    return r;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_IsTabable_AS3_All

// @f4 0x1420b56fc
namespace ns_Scaleform_GFx_AS3_AvmButton_IsTabable_AS3_All_2 {
// src: Reasoned from the secondary base adjustment for AvmButton::IsTabable.
namespace Scaleform {
namespace GFx {
namespace AS3 {
class ButtonBase
{
public:
    virtual bool IsTabable() const;
    class Button* pButton;
};

class TabTarget
{
public:
    virtual bool IsTabable() const;
};

class AvmButton : public ButtonBase, public TabTarget
{
public:
    virtual bool IsTabable() const;
};
}
}
}

// src: PC_PDB_2019 0x1420b56fc
// The secondary TabTarget interface forwards to AvmButton::IsTabable.
Scaleform::GFx::AS3::AvmButton button;
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_IsTabable_AS3_All_2

// @f4 0x1420b5710  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:114
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_IsTabable_AS3_All {
struct Obj {
    virtual bool v0(); virtual bool CreateRenderNode(); virtual bool GetMatrix(); virtual bool SetMatrix(); virtual bool GetMatrix3D();
    virtual bool SetMatrix3D(); virtual bool GetProjectionMatrix3D(); virtual bool SetProjectionMatrix3D(); virtual bool ClearProjectionMatrix3D(); virtual bool GetViewMatrix3D();
    virtual bool SetViewMatrix3D(); virtual bool ClearViewMatrix3D(); virtual bool UpdateViewAndPerspective(); virtual bool UpdateTransform3D(); virtual bool Has3D();
    virtual bool GetBlendMode(); virtual bool SetBlendMode(); virtual bool GetRatio(); virtual bool SetRatio(); virtual bool SetScale9Grid();
    virtual bool PropagateScale9GridExists(); virtual bool SetX(); virtual bool GetX(); virtual bool SetY(); virtual bool GetY();
    virtual bool SetZ(); virtual bool GetZ(); virtual bool SetXScale(); virtual bool GetXScale(); virtual bool SetYScale();
    virtual bool GetYScale(); virtual bool SetZScale(); virtual bool GetZScale(); virtual bool SetRotation(); virtual bool GetRotation();
    virtual bool SetXRotation(); virtual bool GetXRotation(); virtual bool SetYRotation(); virtual bool GetYRotation(); virtual bool SetFOV();
    virtual bool GetFOV(); virtual bool SetFocalLength(); virtual bool GetFocalLength(); virtual bool SetProjectionCenter(); virtual bool GetProjectionCenter();
    virtual bool SetWidth(); virtual bool GetWidth(); virtual bool SetHeight(); virtual bool GetHeight(); virtual bool GetMouseX();
    virtual bool GetMouseY(); virtual bool GetAcceptAnimMoves(); virtual bool GetContinueAnimationFlag(); virtual bool SetAcceptAnimMoves(); virtual bool GetCacheAsBitmap();
    virtual bool SetCacheAsBitmap(); virtual bool SetFilters(); virtual bool GetFilters(); virtual bool SetVisible();
    virtual bool IsTabable();   // slot 59 (+0x1d8)  src: reasoned
    char pad[0xb8 - 8];
    uint32_t flags;
    int16_t tabIndex;
};

struct AvmBase { char pad[0x20]; };

// src: PC_PDB_2019 0x1420b5710
bool Scaleform_GFx_AS3_AvmDisplayObjContainer_IsTabable(char* self) {
    Obj* o = *(Obj**)(self - 0x20);
    bool tabable = o->IsTabable();
    if (!tabable) {
        return tabable;
    }
    o = *(Obj**)(self - 0x20);
    uint32_t f = o->flags & 0x60;
    bool r;
    if (f) {
        r = (f == 0x60);
    } else {
        r = o->tabIndex > 0;
    }
    return r;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_IsTabable_AS3_All

// @f4 0x1420b575c
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_IsTabable_AS3_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the two IsTabable interfaces and the display object back pointer
class DisplayObject;
class AvmDisplayObjBase
{
public:
    virtual bool IsTabable() const;
    DisplayObject* pDispObj;
};

class AvmInteractiveObjBase
{
public:
    virtual bool IsTabable() const;
};

// src: PC_PDB_2019 0x1420b575c (IsTabable adjustment thunk)
class AvmDisplayObjContainer : public AvmDisplayObjBase, public AvmInteractiveObjBase
{
public:
    template <class T> explicit AvmDisplayObjContainer(T* displayObject)
    {
        pDispObj = displayObject;
    }

    virtual bool IsTabable() const;
};

template AvmDisplayObjContainer::AvmDisplayObjContainer(DisplayObject*);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_IsTabable_AS3_All_2

// @f4 0x1420b5770  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:161
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_IsTabable {
struct AvmInteractiveObj;
struct DisplayObjectBase;

struct AvmInteractiveObj
{
    DisplayObjectBase* __restrict m0;
    bool Scaleform_GFx_AS3_AvmInteractiveObj_IsTabable();
};

struct DisplayObjectBase
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf20();
    virtual void vf19();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual uint8_t vf59();
    char pad8[176];
    int mb8;
    int16_t mbc; // +0xbc
};

bool AvmInteractiveObj::Scaleform_GFx_AS3_AvmInteractiveObj_IsTabable()
{
    if (0 == ((((AvmInteractiveObj*)((bool*)this - 0x20))->m0)->vf59()))
    {
        return false;
    }
    if ((0x60 & ((((AvmInteractiveObj*)((uint8_t*)this - 0x20))->m0)->mb8)) != 0)
    {
        auto t1 = (uint8_t*)this;
        return 0x60 == (((((AvmInteractiveObj*)(((t1)) - 0x20))->m0)->mb8) & 0x60);
    }
    auto t2 = (char*)this;
    if (((AvmInteractiveObj*)(t2 - 0x20))->m0->mbc <= 0)
    {
        return false;
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_IsTabable

// @f4 0x1420b57c0  Scaleform/gfx/as3/as3_avmsprite.cpp:658
namespace ns_Scaleform_GFx_AS3_AvmSprite_IsTabable_AS3_All {
namespace Scaleform {
template<class T> class Ptr;
namespace Render {
class TreeNode;
namespace ContextImpl { class Context; }
template<class T> class Matrix2x4;
template<class T> class Matrix3x4;
template<class T> class Matrix4x4;
template<class T> class Rect;
template<class T> class Point;
enum BlendMode : int;
class FilterSet;
}
namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const;
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const Render::Rect<float>&);
    virtual void PropagateScale9GridExists();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(Render::Point<float>);
    virtual Render::Point<float> GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Render::FilterSet*);
    virtual const Render::FilterSet* GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
};
class InteractiveObject;
class DisplayObject : public DisplayObjectBase {
public:
    const InteractiveObject* GetParent() const {
        return *reinterpret_cast<InteractiveObject* const*>(reinterpret_cast<const char*>(this) + 0x38);
    }
};
class InteractiveObject : public DisplayObject {
public:
    unsigned TabEnabledBits() const {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0xb8) & 0x60;
    }
    bool IsTabEnabledFlagTrue() const { return TabEnabledBits() == 0x60; }
    bool HasTabDisabledChildren() const {
        return (*reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0xb8) >> 15) & 1;
    }
    short TabIndex() const {
        return *reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 0xbc);
    }
};
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
    virtual bool IsTabable() const;
};
namespace AS3 {
class VMAppDomain;
namespace Instances { namespace fl_display { class DisplayObject; }}
template<class T> class SPtr {
public:
    T* pointer;
};
class AvmDisplayObj : public AvmDisplayObjBase {
protected:
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
public:
    virtual bool IsTabable() const;
};

class AvmSprite : public AvmInteractiveObj {
    bool ButtonMode() const { return (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x68) & 1) != 0; }
public:
    virtual bool IsTabable() const;
};

// src: PC_PDB_2019 0x1420b57c0
bool AvmSprite::IsTabable() const
{
    if (!displayObject->GetVisible())
        return false;
    const GFx::InteractiveObject* object = static_cast<const GFx::InteractiveObject*>(displayObject);
    if (object->TabEnabledBits()) {
        if (!object->IsTabEnabledFlagTrue())
            return false;
        for (const GFx::InteractiveObject* parent = object->GetParent(); parent; parent = parent->GetParent()) {
            if (parent->HasTabDisabledChildren())
                return false;
        }
        return true;
    }
    if (object->TabIndex() > 0)
        return true;
    return ButtonMode();
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_IsTabable_AS3_All

// @f4 0x1420b5838
namespace ns_Scaleform_GFx_AS3_AvmSprite_IsTabable_AS3_All_2 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    virtual bool IsTabable() const;
    char pad[0x8];
};

struct AvmSpriteSecondaryBase {
    virtual bool IsTabable() const;
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x1420b5838
    virtual bool IsTabable() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_IsTabable_AS3_All_2

// @f4 0x1420b5850  Scaleform/gfx/as3/as3_avmtextfield.cpp:228
namespace ns_Scaleform_GFx_AS3_AvmTextField_IsTabable {
struct Parent;

struct AvmTextField {
    Parent* parent;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Parent {
    virtual void unk00();
    virtual void CreateRenderNode();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual void GetMouseX();
    virtual void GetMouseY();
    virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag();
    virtual void SetAcceptAnimMoves();
    virtual void GetCacheAsBitmap();
    virtual void SetCacheAsBitmap();
    virtual void SetFilters();
    virtual void GetFilters();
    virtual void SetVisible();
    virtual bool GetVisible();

    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    uint64_t pad48;
    uint64_t pad50;
    uint64_t pad58;
    uint64_t pad60;
    uint64_t pad68;
    uint64_t pad70;
    uint64_t pad78;
    uint64_t pad80;
    uint64_t pad88;
    uint64_t pad90;
    uint64_t pad98;
    uint64_t pada0;
    uint64_t pada8;
    uint64_t padb0;
    uint32_t flags;
    int16_t count;
};

bool Scaleform_GFx_TextField_IsReadOnly(Parent* owner);

static inline Parent* getOwner(AvmTextField* arg)
{
    return arg[-1].parent;
}

bool Scaleform_GFx_AS3_AvmTextField_IsTabable(AvmTextField* arg)
{
    if (!getOwner(arg)->GetVisible())
        return false;

    Parent* owner = getOwner(arg);
    uint32_t masked = owner->flags & 0x60;
    if (masked != 0)
        return masked == 0x60;
    if (owner->count > 0)
        return true;
    return !Scaleform_GFx_TextField_IsReadOnly(owner);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_IsTabable

// @f4 0x1420b58c0  Scaleform/gfx/as3/as3_value.h:1379
// src: PC_PDB_2019 0x1420b58c0
bool Scaleform_GFx_AS3_Value_IsThunk_KindType(int k)
{
    return k == 5;
}

// @f4 0x1420b58d0  Scaleform/gfx/as3/as3_value.h:1385
namespace ns_Scaleform_GFx_AS3_Value_IsThunkFunction {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kThunk = 15
    };

    static bool IsThunkFunction(KindType k);
};

// src: PC_PDB_2019 0x1420b58d0
bool Value::IsThunkFunction(KindType k)
{
    return k == kThunk;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_IsThunkFunction

// @f4 0x1420b58e0  Scaleform/gfx/GFx_DisplayObject.h:930
namespace ns_Scaleform_GFx_DisplayObject_IsTimelineObjectFlagSet {
struct DisplayObject;

struct DisplayObject
{
    uint8_t pad0[0x88];
    unsigned short m88; // +0x88
    int IsTimelineObjectFlagSet();
};


int DisplayObject::IsTimelineObjectFlagSet()
{
    return m88 & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_IsTimelineObjectFlagSet

// @f4 0x1420b58f0  Scaleform/gfx/as3/as3_traits.h:421
// src: PC_PDB_2019 0x1420b58f0
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The object whose flag word this getter reads.
class FlagHolder
{
private:
    unsigned char unknown_00[0x70]; // 0x00: object state

public:
    unsigned int m_flags; // 0x70
};

// Bit 7 of the object's flag word.
int Scaleform_GFx_AS3_Traits_IsTmpBit(const FlagHolder* pHolder)
{
    return static_cast<int>((static_cast<unsigned __int64>(pHolder->m_flags) >> 7) & 1);
}

// @f4 0x1420b5900  Scaleform/gfx/GFx_InteractiveObject.h:130
namespace ns_Scaleform_GFx_InteractiveObject_IsTrackAsMenuFlagSet {
// src: PC_PDB_2019 0x1420b5900
//
// Reports whether the track-as-menu flag is set on this interactive object.

namespace Scaleform {
    namespace GFx {
        class InteractiveObject {
        public:
            unsigned char pad_0000[0xB8];
            unsigned long Flags;   // +0xB8

            bool IsTrackAsMenuFlagSet() const;
        };
    }
}

bool Scaleform::GFx::InteractiveObject::IsTrackAsMenuFlagSet() const
{
    return (Flags >> 14) & 1;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsTrackAsMenuFlagSet

// @f4 0x1420b5910  Scaleform/gfx/as3/as3_value.h:1448
namespace ns_Scaleform_GFx_AS3_Value_IsTraits_AS3_All {
namespace Scaleform { namespace GFx { namespace AS3 {

// AS3 value container: a thirty-two byte tagged union. The tag lives in the low
// five bits of Flags; Bonus carries the auxiliary word (string length, traits
// pointer) and value holds the payload.
class Value
{
public:
    struct Extra
    {
        unsigned long long Aux;
    };

    union VU
    {
        long long  Int64;
        double     Number;
        void*      pObject;
    };

    enum T_Type
    {
        T_Undefined = 0,
        T_Null      = 1,
        T_Int       = 2,
        T_UInt      = 3,
        T_Number    = 4,
        T_String    = 5,
        T_Namespace = 6,
        T_Boolean   = 7,
        T_Object    = 8,
        T_Class     = 9,
        T_FirstObject = 12,
        T_LastObject  = 15
    };

    static const unsigned long TypeMask = 0x1f;

    bool IsTraits() const;

private:
    unsigned long Flags;
    Extra         Bonus;
    VU            value;
};

// src: PC_PDB_2019 0x1420b5910
bool Value::IsTraits() const
{
    unsigned long type = Flags & TypeMask;
    return type >= T_Object && type <= T_Class;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Value_IsTraits_AS3_All

// @f4 0x1420b5920  Scaleform/gfx/as3/as3_value.h:1447
bool Scaleform_GFx_AS3_Value_IsTraits(uint32_t value)
{
    return value - 8 <= 1;
}

// @f4 0x1420b5930  Scaleform/gfx/as3/abc/as3_abc_type.h:380
namespace ns_Scaleform_GFx_AS3_TypeInfo_IsUInt {
namespace Scaleform { namespace GFx { namespace AS3 {
struct TypeInfo
{
    unsigned long Flags;
    unsigned short InstanceSize, ClassMethodNum, ClassMemberNum, InstanceMethodNum, InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
    bool IsUInt() const;
};
// src: PC_PDB_2019 0x1420b5930
bool TypeInfo::IsUInt() const
{
    return (!PkgName || *PkgName == 0) && strcmp(Name, "uint") == 0;
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_TypeInfo_IsUInt

// @f4 0x1420b5970  Scaleform/gfx/as3/as3_value.h:1350
namespace ns_Scaleform_GFx_AS3_Value_IsUInt_AS3_All {
// src: PC_PDB_2019 0x1420b5970
//
// Scaleform::GFx::AS3::Value::IsUInt
// Value packs its type tag in the low five bits of Flags (offset 0x00).

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
    unsigned long   Flags;   // 0x00  value type tag in the low 5 bits
public:
    bool IsUInt() const;
};

bool Value::IsUInt() const
{
    unsigned long type = Flags & 0x1F;
    return type == 2 || type == 3;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsUInt_AS3_All

// @f4 0x1420b5980  Scaleform/gfx/as3/as3_value.h:1349
bool Scaleform_GFx_AS3_Value_IsUInt(uint32_t value)
{
    return value - 2 <= 1;
}

// @f4 0x1420b5990  Scaleform/gfx/as3/as3_tracer.h:1399
namespace ns_Scaleform_GFx_AS3_Tracer_IsUIntType {
namespace Scaleform { namespace GFx { namespace AS3
{
    class Traits
    {
    public:
        virtual ~Traits();
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            AS3::Traits* GetInstanceTraits() const { return ITraits; }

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
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            AS3::Traits* ITraits;
        };
    }

    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kInstanceTraits = 8,
            kClassTraits = 9
        };

        KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
        Traits* GetTraits() const { return value.VTraits; }

        unsigned long Flags;
        void*         Bonus;
        struct VU
        {
            Traits* VTraits;
            void*   VS2;
        } value;
    };

    class VM
    {
    public:
        virtual ~VM();

        Traits& GetValueTraits(const Value& v) const;

            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            ClassTraits::Traits* TraitsClassClass;
            ClassTraits::Traits* TraitsObject;
            uint64_t unk1E0;
            uint64_t unk1E8;
            ClassTraits::Traits* TraitsBoolean;
            uint64_t unk1F8;
            uint64_t unk200;
            ClassTraits::Traits* TraitsUint;
            uint64_t unk210;
            uint64_t unk218;
            uint64_t unk220;
            uint64_t unk228;
            uint64_t unk230;
            uint64_t unk238;
            uint64_t unk240;
            uint64_t unk248;
            uint64_t unk250;
            uint64_t unk258;
            uint64_t unk260;
            uint64_t unk268;
            Traits* TraitsVoid;
    };

    class VMAbcFile
    {
    public:
        virtual ~VMAbcFile();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        VM&      VMRef;
    };

    class CallFrame
    {
    public:
        VM& GetVM() const { return pFile->VMRef; }

        uint64_t   unk00;
        uint64_t   unk08;
        uint64_t   unk10;
        uint64_t   unk18;
        uint64_t   unk20;
        VMAbcFile* pFile;
    };

    class Tracer
    {
    public:
        VM& GetVM() const { return CF.GetVM(); }

        const Traits* GetValueTraits(const Value& v) const
        {
            switch (v.GetKind())
            {
            case Value::kUndefined:
                return GetVM().TraitsVoid;
            case Value::kInstanceTraits:
                return v.GetTraits();
            case Value::kClassTraits:
                return v.GetTraits();
            default:
                break;
            }
            return &GetVM().GetValueTraits(v);
        }

        bool IsUIntType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b5990
    bool Tracer::IsUIntType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsUint->GetInstanceTraits();
    }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Tracer_IsUIntType

// @f4 0x1420b5aa0  Scaleform/render/text/Text_Core.h:326
namespace ns_Scaleform_Render_Text_TextFormat_IsUrlSet {
struct TextFormat
{
    uint64_t pAllocator;
    uint64_t unk08;
    uint64_t FontList_pData;
    uint64_t FontList_pHeap;
    uint64_t Url_pData;
    uint64_t Url_pHeap;
    uint64_t pImageDesc;
    uint64_t pFontHandle;
    uint64_t unk40;
    uint16_t unk48;
    uint16_t PresentMask;
    bool IsUrlSet();
};

void* Scaleform_String_GetLength(void* object);

bool TextFormat::IsUrlSet()
{
    if ((PresentMask & 0x100) != 0)
    {
        if (Scaleform_String_GetLength((char*)this + 0x20) != 0)
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_IsUrlSet

// @f4 0x1420b5ad0  Scaleform/gfx/GFx_DisplayObject.h:872
namespace ns_Scaleform_GFx_DisplayObject_IsUsedAsMask {
struct DisplayObject {
    uint8_t unk00[0x88];
    uint16_t flags;
};

uint32_t Scaleform_GFx_DisplayObject_IsUsedAsMask(const DisplayObject* obj)
{
    return (obj->flags >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_IsUsedAsMask

// @f4 0x1420b5ae0  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:109
namespace ns_Scaleform_GFx_AS3_Abc_NamespaceInfo_IsUserDefined {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_Abc_NamespaceInfo_IsUserDefined(Object* apArg1)
{
    return ((apArg1->m0 & 0xfffffffb) == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_NamespaceInfo_IsUserDefined

// @f4 0x1420b5af0  Scaleform/gfx/as3/as3_vm.cpp:5214
namespace ns_Scaleform_GFx_AS3_VM_IsVMCachedType_AS3_All {
struct Object {
    char pad00[0x70];
    uint8_t flags;
};

extern "C" void Scaleform_GFx_AS3_VM_IsVMCachedType_InstanceTraits(Object* self, void* arg);
extern "C" void Scaleform_GFx_AS3_VM_IsVMCachedType_ClassTraits(Object* self, void* arg);

void Scaleform_GFx_AS3_VM_IsVMCachedType_AS3_All(Object* self, Object* tr)
{
    uint8_t flags = tr->flags;
    uint8_t shifted = (uint8_t)(flags >> 5);
    if (((uint8_t)~shifted & 1) != 0)
        Scaleform_GFx_AS3_VM_IsVMCachedType_InstanceTraits(self, tr);
    else
        Scaleform_GFx_AS3_VM_IsVMCachedType_ClassTraits(self, tr);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsVMCachedType_AS3_All

// @f4 0x1420b5b10  Scaleform/gfx/as3/as3_vm.cpp:5173
namespace ns_Scaleform_GFx_AS3_VM_IsVMCachedType_ClassTraits {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}

// VM layout restricted to the cached-type traits pointers the test reads.
// src: PDB 1.10.155
class VM {
public:
    char pad_000[0x1d0];
    ClassTraits::Traits* TraitsClassClass;    // 0x1d0
    ClassTraits::Traits* TraitsObject;        // 0x1d8
    ClassTraits::Traits* TraitsNamespace;     // 0x1e0
    ClassTraits::Traits* TraitsFunction;      // 0x1e8
    ClassTraits::Traits* TraitsBoolean;       // 0x1f0
    ClassTraits::Traits* TraitsNumber;        // 0x1f8
    ClassTraits::Traits* TraitsInt;           // 0x200
    ClassTraits::Traits* TraitsUint;          // 0x208
    ClassTraits::Traits* TraitsString;        // 0x210
    ClassTraits::Traits* TraitsArray;         // 0x218
    ClassTraits::Traits* TraitsQName;         // 0x220
    char pad_228[0x10];
    ClassTraits::Traits* TraitsVector_int;    // 0x238
    ClassTraits::Traits* TraitsVector_uint;   // 0x240
    ClassTraits::Traits* TraitsVector_Number; // 0x248
    ClassTraits::Traits* TraitsVector_String; // 0x250

    char IsVMCachedType(const ClassTraits::Traits* tr) const;
};

char VM::IsVMCachedType(const ClassTraits::Traits* tr) const
{
    char isCached = 0;
    if (tr == TraitsBoolean
        || tr == TraitsString
        || tr == TraitsInt
        || tr == TraitsUint
        || tr == TraitsNumber
        || tr == TraitsClassClass
        || tr == TraitsObject
        || tr == TraitsNamespace
        || tr == TraitsFunction
        || tr == TraitsArray
        || tr == TraitsVector_int
        || tr == TraitsVector_uint
        || tr == TraitsVector_Number
        || tr == TraitsVector_String)
        return 1;
    isCached = (tr == TraitsQName) ? 1 : isCached;
    return isCached;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsVMCachedType_ClassTraits

// @f4 0x1420b5bb0  Scaleform/gfx/as3/as3_vm.cpp:5132
namespace ns_Scaleform_GFx_AS3_VM_IsVMCachedType_InstanceTraits {
// stand-in for the object the fifteen member pointers point to
class Node
{
public:
    unsigned __int64 unk000;             // 0x000
    unsigned __int64 unk008;             // 0x008
    unsigned __int64 unk010;             // 0x010
    unsigned __int64 unk018;             // 0x018
    unsigned __int64 unk020;             // 0x020
    unsigned __int64 unk028;             // 0x028
    unsigned __int64 unk030;             // 0x030
    unsigned __int64 unk038;             // 0x038
    unsigned __int64 unk040;             // 0x040
    unsigned __int64 unk048;             // 0x048
    unsigned __int64 unk050;             // 0x050
    unsigned __int64 unk058;             // 0x058
    unsigned __int64 unk060;             // 0x060
    unsigned __int64 unk068;             // 0x068
    unsigned __int64 unk070;             // 0x070
    unsigned __int64 unk078;             // 0x078
    unsigned __int64 unk080;             // 0x080
    unsigned __int64 unk088;             // 0x088
    unsigned __int64 unk090;             // 0x090
    unsigned __int64 unk098;             // 0x098
    unsigned __int64 unk0a0;             // 0x0A0
    unsigned __int64 unk0a8;             // 0x0A8
    unsigned __int64 unk0b0;             // 0x0B0
    unsigned __int64 unk0b8;             // 0x0B8
    unsigned __int64 unk0c0;             // 0x0C0
    void* m_fieldC8;                    // 0x0C8
};

// stand-in for the owner of the fifteen member pointers
class VM
{
public:
    unsigned __int64 unk000;             // 0x000
    unsigned __int64 unk008;             // 0x008
    unsigned __int64 unk010;             // 0x010
    unsigned __int64 unk018;             // 0x018
    unsigned __int64 unk020;             // 0x020
    unsigned __int64 unk028;             // 0x028
    unsigned __int64 unk030;             // 0x030
    unsigned __int64 unk038;             // 0x038
    unsigned __int64 unk040;             // 0x040
    unsigned __int64 unk048;             // 0x048
    unsigned __int64 unk050;             // 0x050
    unsigned __int64 unk058;             // 0x058
    unsigned __int64 unk060;             // 0x060
    unsigned __int64 unk068;             // 0x068
    unsigned __int64 unk070;             // 0x070
    unsigned __int64 unk078;             // 0x078
    unsigned __int64 unk080;             // 0x080
    unsigned __int64 unk088;             // 0x088
    unsigned __int64 unk090;             // 0x090
    unsigned __int64 unk098;             // 0x098
    unsigned __int64 unk0a0;             // 0x0A0
    unsigned __int64 unk0a8;             // 0x0A8
    unsigned __int64 unk0b0;             // 0x0B0
    unsigned __int64 unk0b8;             // 0x0B8
    unsigned __int64 unk0c0;             // 0x0C0
    unsigned __int64 unk0c8;             // 0x0C8
    unsigned __int64 unk0d0;             // 0x0D0
    unsigned __int64 unk0d8;             // 0x0D8
    unsigned __int64 unk0e0;             // 0x0E0
    unsigned __int64 unk0e8;             // 0x0E8
    unsigned __int64 unk0f0;             // 0x0F0
    unsigned __int64 unk0f8;             // 0x0F8
    unsigned __int64 unk100;             // 0x100
    unsigned __int64 unk108;             // 0x108
    unsigned __int64 unk110;             // 0x110
    unsigned __int64 unk118;             // 0x118
    unsigned __int64 unk120;             // 0x120
    unsigned __int64 unk128;             // 0x128
    unsigned __int64 unk130;             // 0x130
    unsigned __int64 unk138;             // 0x138
    unsigned __int64 unk140;             // 0x140
    unsigned __int64 unk148;             // 0x148
    unsigned __int64 unk150;             // 0x150
    unsigned __int64 unk158;             // 0x158
    unsigned __int64 unk160;             // 0x160
    unsigned __int64 unk168;             // 0x168
    unsigned __int64 unk170;             // 0x170
    unsigned __int64 unk178;             // 0x178
    unsigned __int64 unk180;             // 0x180
    unsigned __int64 unk188;             // 0x188
    unsigned __int64 unk190;             // 0x190
    unsigned __int64 unk198;             // 0x198
    unsigned __int64 unk1a0;             // 0x1A0
    unsigned __int64 unk1a8;             // 0x1A8
    unsigned __int64 unk1b0;             // 0x1B0
    unsigned __int64 unk1b8;             // 0x1B8
    unsigned __int64 unk1c0;             // 0x1C0
    unsigned __int64 unk1c8;             // 0x1C8
    Node* m1d0;                // 0x1D0
    Node* m1d8;                // 0x1D8
    Node* m1e0;                // 0x1E0
    Node* m1e8;                // 0x1E8
    Node* m1f0;                // 0x1F0
    Node* m1f8;                // 0x1F8
    Node* m200;                // 0x200
    Node* m208;                // 0x208
    Node* m210;                // 0x210
    Node* m218;                // 0x218
    Node* m220;                // 0x220
    unsigned __int64 unk228;             // 0x228
    unsigned __int64 unk230;             // 0x230
    Node* m238;                // 0x238
    Node* m240;                // 0x240
    Node* m248;                // 0x248
    Node* m250;                // 0x250
public:
    int IsVMCachedType(const void* a_node) const;
};

// 0x1420b5bb0: true when the node is the C8 field of any of the fifteen member objects
int VM::IsVMCachedType(const void* tr) const
{
    bool r = false;
    if (tr == m1f0->m_fieldC8
        || tr == m210->m_fieldC8
        || tr == m200->m_fieldC8
        || tr == m208->m_fieldC8
        || tr == m1f8->m_fieldC8
        || tr == m1d0->m_fieldC8
        || tr == m1d8->m_fieldC8
        || tr == m1e0->m_fieldC8
        || tr == m1e8->m_fieldC8
        || tr == m218->m_fieldC8
        || tr == m238->m_fieldC8
        || tr == m240->m_fieldC8
        || tr == m248->m_fieldC8
        || tr == m250->m_fieldC8)
    {
        r = true;
    }
    if (!r)
    {
        if (tr == m220->m_fieldC8)
        {
            r = true;
        }
    }
    int result = r;
    return result & 0xffff;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_IsVMCachedType_InstanceTraits

// @f4 0x1420b5ce0  Scaleform/gfx/as3/as3_value.h:1397
// The AS3 Value kind discriminates the payload stored in a Value. Value 7 is the
// vtable-indicator kind (a Value that encodes a VTable pointer rather than a
// normal primitive/object).
// src: PC_PDB_2019 0x1420b5ce0
enum ValueKindType
{
    VKT_Undefined = 0,
    VKT_Null,
    VKT_Boolean,
    VKT_Integer,
    VKT_Number,
    VKT_String,
    VKT_Object,
    VKT_VTableInd
};

bool Scaleform_GFx_AS3_Value_IsVTableInd_KindType(ValueKindType k)
{
    return k == VKT_VTableInd;
}

// @f4 0x1420b5cf0  Scaleform/render/Render_Matrix2x4.h:721
namespace ns_Scaleform_Render_Matrix2x4_float_IsValid {
namespace Scaleform
{
namespace Render
{

// A value is valid when it is a finite float (NaNs fail both comparisons).
inline bool IsValidMatrixValue(float v)
{
    return v >= -FLT_MAX && v <= FLT_MAX;
}

template<typename T>
class Matrix2x4
{
public:
    // True when every element is finite.
    // src: PC_PDB_2019 0x1420b5cf0
    bool IsValid() const
    {
        return IsValidMatrixValue(M[0][0]) && IsValidMatrixValue(M[0][1]) && IsValidMatrixValue(M[0][2]) && IsValidMatrixValue(M[0][3]) &&
               IsValidMatrixValue(M[1][0]) && IsValidMatrixValue(M[1][1]) && IsValidMatrixValue(M[1][2]) && IsValidMatrixValue(M[1][3]);
    }

    T M[2][4];
};

template bool Matrix2x4<float>::IsValid() const;

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_IsValid

// @f4 0x1420b5d80  Scaleform/render/Render_Matrix3x4.h:437
namespace ns_Scaleform_Render_Matrix3x4_float_IsValid {
namespace Scaleform
{
namespace Render
{

// A value is valid when it is a finite float (NaNs fail both comparisons).
inline bool IsValidMatrixValue(float v)
{
    return v >= -FLT_MAX && v <= FLT_MAX;
}

template<typename T>
class Matrix3x4
{
public:
    // True when every element is finite.
    // src: PC_PDB_2019 0x1420b5d80
    bool IsValid() const
    {
        return IsValidMatrixValue(M[0][0]) && IsValidMatrixValue(M[0][1]) && IsValidMatrixValue(M[0][2]) && IsValidMatrixValue(M[0][3]) &&
               IsValidMatrixValue(M[1][0]) && IsValidMatrixValue(M[1][1]) && IsValidMatrixValue(M[1][2]) && IsValidMatrixValue(M[1][3]) &&
               IsValidMatrixValue(M[2][0]) && IsValidMatrixValue(M[2][1]) && IsValidMatrixValue(M[2][2]) && IsValidMatrixValue(M[2][3]);
    }

    T M[3][4];
};

template bool Matrix3x4<float>::IsValid() const;

}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_IsValid

// @f4 0x1420b5e70  Scaleform/gfx/as3/as3_index.h:148
namespace ns_Scaleform_GFx_AS3_AbsoluteIndex_IsValid {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_GFx_AS3_AbsoluteIndex_IsValid(Object* apArg1)
{
    return ((__int64)apArg1->m0 >= 0);
}
}   // namespace ns_Scaleform_GFx_AS3_AbsoluteIndex_IsValid

// @f4 0x1420b5e80  Scaleform/gfx/as3/as3_index.h:430
namespace ns_Scaleform_GFx_AS3_GlobalSlotIndex_IsValid {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
};


bool Scaleform_GFx_AS3_GlobalSlotIndex_IsValid(Object* apArg1)
{
    return (apArg1->m0 > 0);
}
}   // namespace ns_Scaleform_GFx_AS3_GlobalSlotIndex_IsValid

// @f4 0x1420b5e90  Scaleform/gfx/as3/as3_index.h:311
namespace ns_Scaleform_GFx_AS3_SlotIndex_IsValid {
struct SlotIndex;

struct SlotIndex
{
    unsigned int Index; // +0x0
    bool IsValid();
};


bool SlotIndex::IsValid()
{
    return (Index > 0);
}
}   // namespace ns_Scaleform_GFx_AS3_SlotIndex_IsValid

// @f4 0x1420b5ea0  Scaleform/gfx/as3/as3_traits.h:811
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_IsValid {
struct Traits;

struct Traits
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    bool IsValid();
};


bool Traits::IsValid()
{
    return (mc8 != 0);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_IsValid

// @f4 0x1420b5eb0  Scaleform/gfx/as3/as3_slot.h:211
namespace ns_Scaleform_GFx_AS3_SlotInfo_IsValidCodeBT {
namespace Scaleform { namespace GFx { namespace AS3 {

class SlotInfo
{
public:
    enum BindingType
    {
        BT_None      = 0,
        BT_FirstData = 1,
        BT_LastData  = 10,
        BT_FirstCode = 11
    };

    // src: PC_PDB_2019 0x1420b5eb0
    static bool IsValidCodeBT(BindingType bt);
};

bool SlotInfo::IsValidCodeBT(BindingType bt)
{
    return bt == BT_None || bt >= BT_FirstCode;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_IsValidCodeBT

// @f4 0x1420b5ec0  Scaleform/gfx/as3/as3_value.cpp:1289
namespace ns_Scaleform_GFx_AS3_Value_IsValidWeakRef {
namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy
{
    char pad00[8];
    void* pObject;          // 0x08
};

class Value
{
public:
    enum { kWeakBit = 0x200 };
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsValidWeakRef() const;

    unsigned long Flags;
    WeakProxy* pWeak;       // 0x08
    void* VObj;
    void* pad;
};

// src: PC_PDB_2019 0x1420b5ec0
bool Value::IsValidWeakRef() const
{
    bool result = true;
    if (IsWeakRef())
        result = pWeak->pObject != 0;
    return result;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsValidWeakRef

// @f4 0x1420b5ee0  Scaleform/gfx/GFx_DisplayObject.h:233
namespace ns_Scaleform_GFx_DisplayObjectBase_IsVisibleFlagSet {
struct DisplayObjectBase {
    uint8_t unk00[0x6a];
    uint16_t flags;
    uint32_t IsVisibleFlagSet() const;
};

uint32_t DisplayObjectBase::IsVisibleFlagSet() const
{
    return (flags >> 14) & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsVisibleFlagSet

// @f4 0x1420b5ef0  Scaleform/gfx/as3/as3_value.h:1144
namespace ns_Scaleform_GFx_AS3_Value_IsWeakRef {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                bool IsWeakRef() const;

                unsigned long m_flags;  // 0x00
            };

            bool Value::IsWeakRef() const
            {
                return (m_flags >> 9) & 1;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsWeakRef

// @f4 0x1420b5f00  Scaleform/render/text/Text_DocView.h:523
struct DocView {
    uint8_t unk00[0x148];
    uint8_t Flags;
    uint32_t IsWordWrap() const;
};

uint32_t DocView::IsWordWrap() const
{
    return (Flags >> 3) & 1;
}

// @f4 0x1420b5f10  Scaleform/gfx/GFx_TextField.h:529
uint8_t Scaleform_GFx_TextField_IsWordWrap(int64_t self)
{
  return (*(uint8_t *)(*(int64_t *)(self + 0xe0) + 0x148) >> 3) & 1;
}

// @f4 0x1420b5f30  Scaleform/gfx/as3/as3_value.h:2002
namespace ns_Scaleform_GFx_AS3_IsXMLListObject_Value {
struct Detail
{
    uint8_t unk00[0x70];
    uint8_t flags70;
    uint8_t unk71[0x07];
    uint32_t kind;
};

struct Middle
{
    uint8_t unk00[0x28];
    Detail* detail;
};

struct Value
{
    uint32_t flags;
    uint8_t unk04[0x0c];
    Middle* middle;
};

bool Scaleform_GFx_AS3_IsXMLListObject_Value(Value* v)
{
    uint32_t type = v->flags & 0x1f;
    if (type < 12 || type > 15)
        goto fail;

    Middle* middle = v->middle;
    if (middle == 0)
        goto fail;

    Detail* detail = middle->detail;
    if (detail->kind != 14)
        goto fail;

    uint8_t inverted = (uint8_t)~(detail->flags70 >> 5);
    if (!(inverted & 1))
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_IsXMLListObject_Value

// @f4 0x1420b5f70  Scaleform/gfx/as3/as3_value.cpp:1603
namespace ns_Scaleform_GFx_AS3_IsXMLListObject_Object {
struct Traits {
    uint8_t unk00[0x70];
    uint8_t flags;
    uint8_t unk71[0x07];
    int32_t type;
};

struct Object {
    uint8_t unk00[0x28];
    Traits* inner;
};

bool Scaleform_GFx_AS3_IsXMLListObject_Object(Object* obj)
{
    bool result = false;
    if (obj != 0)
    {
        Traits* inner = obj->inner;
        if (inner->type == 0xe)
        {
            uint8_t shifted = inner->flags >> 5;
            uint8_t inverted = ~shifted;
            if ((inverted & 1) != 0)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_IsXMLListObject_Object

// @f4 0x1420b5fa0  Scaleform/gfx/as3/as3_value.h:1998
namespace ns_Scaleform_GFx_AS3_IsXMLObject_Value {
struct Value
{
    uint32_t flags;
    uint8_t unk04[0x0c];
    void* unk10;
};

struct Inner
{
    uint8_t unk00[0x28];
    void* unk28;
};

struct Target
{
    uint8_t unk00[0x70];
    uint8_t bitFlags;
    uint8_t unk71[0x07];
    uint32_t kind;
};

bool Scaleform_GFx_AS3_IsXMLObject_Value(Value* v)
{
    uint32_t code = v->flags & 0x1f;
    if (code < 12 || code > 15)
        goto fail;

    Inner* inner = (Inner*)v->unk10;
    if (inner == 0)
        goto fail;

    Target* target = (Target*)inner->unk28;

    if (target->kind != 0xd)
        goto fail;

    uint8_t bits = target->bitFlags;
    bits >>= 5;
    bits = (uint8_t)~bits;
    if ((bits & 1) == 0)
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_IsXMLObject_Value

// @f4 0x1420b5fe0  Scaleform/gfx/as3/as3_value.cpp:1588
namespace ns_Scaleform_GFx_AS3_IsXMLObject_Object {
struct Traits {
    uint8_t unk00[0x70];
    uint8_t flags;
    uint8_t unk71[0x07];
    int32_t type;
};

struct Object {
    uint8_t unk00[0x28];
    Traits* inner;
};

bool Scaleform_GFx_AS3_IsXMLObject_Object(Object* obj)
{
    bool result = false;
    if (obj != 0)
    {
        Traits* inner = obj->inner;
        if (inner->type == 0xd)
        {
            uint8_t flags = inner->flags;
            uint8_t shifted = flags >> 5;
            uint8_t inverted = ~shifted;
            if (inverted & 1)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_IsXMLObject_Object

// @f4 0x1420b6010  Scaleform/gfx/as3/as3_tracer.cpp:5588
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*, void*);

void Scaleform_GFx_AS3_Tracer_JoinSNodesAssign(void* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_AS3_Value_Assign_AS3_All(apArg2, apArg3, apArg3);
}

// @f4 0x1420b6020  Scaleform/gfx/as3/as3_tracer.cpp:5489
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Tracer_JoinSNodesNoAssignment() {
}

// @f4 0x1420b6250  Scaleform/gfx/as3/as3_socketbuffer.cpp:50
namespace ns_Scaleform_GFx_AS3_SocketBuffer_LSeek {
typedef uint64_t (*Callback0R)(void);

int64_t Scaleform_GFx_AS3_SocketBuffer_LSeek(int64_t *self)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*self + 0x70)))());
  return (int64_t)value1;
}
}   // namespace ns_Scaleform_GFx_AS3_SocketBuffer_LSeek

// @f4 0x1420b6280  Scaleform/gfx/as3/as3_value.h:2192
namespace ns_Scaleform_GFx_AS3_LessThan {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    char unk04[4];
    void* Bonus;
    void* value;
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& o) : Result(o.Result) {}
    bool Result;
};

enum Boolean3 { Boolean3_False = 0, Boolean3_True = 1, Boolean3_Undefined = 2 };

CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);

// src: PC_PDB_2019 0x1420b6280
CheckResult LessThan(bool& result, const Value& l, const Value& r)
{
    Boolean3 val_res = Boolean3_False;
    bool ok = AbstractLessThan(val_res, l, r).Result;
    result = (val_res == Boolean3_True);
    return CheckResult(ok);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_LessThan

// @f4 0x1420b62d0  Scaleform/gfx/as3/as3_value.h:2219
namespace ns_Scaleform_GFx_AS3_LessThanOrEqual {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    char unk04[4];
    void* Bonus;
    void* value;
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& o) : Result(o.Result) {}
    bool Result;
};

enum Boolean3 { Boolean3_False = 0, Boolean3_True = 1, Boolean3_Undefined = 2 };

CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);

// src: PC_PDB_2019 0x1420b62d0
CheckResult LessThanOrEqual(bool& result, const Value& l, const Value& r)
{
    Boolean3 val_res = Boolean3_False;
    bool ok = AbstractLessThan(val_res, r, l).Result;
    result = (val_res == Boolean3_Undefined);
    return CheckResult(ok);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_LessThanOrEqual

// @f4 0x1420b6320  Scaleform/render/render_shapedatafloat.h:132
namespace ns_Scaleform_Render_ShapeDataFloatTempl_LineTo_Array {
// src: PC_PDB_2019 0x1420b6320
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char,2,Scaleform::ArrayDefaultPolicy> >::LineTo

extern "C" {
void Scaleform_ArrayData_PushBack_uchar(void* array, const unsigned char& value);
void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(void* array, const void* oldData, uint64_t newCapacity);
}

struct ShapeByteArray {
    unsigned char* Data;      // +0x00
    uint64_t Size;            // +0x08
    uint64_t Capacity;        // +0x10
};

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int N>
struct AllocatorGH {};
template <class T, int N, class P>
class Array;
} // namespace Scaleform

namespace Scaleform {
namespace Render {

template <class D>
class ShapeDataFloatTempl;

template <>
class ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > {
public:
    uint64_t Unused00;        // +0x00
    uint64_t Unused08;        // +0x08
    uint32_t Status;          // +0x10
    uint32_t Unused14;        // +0x14
    uint64_t FillsData;       // +0x18
    uint64_t FillsSize;       // +0x20
    uint64_t FillsCapacity;   // +0x28
    uint64_t StrokesData;     // +0x30
    uint64_t StrokesSize;     // +0x38
    uint64_t StrokesCapacity; // +0x40
    Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* Data; // +0x48
    uint32_t StartingPos;     // +0x50
    float StartX;             // +0x54
    float StartY;             // +0x58
    float LastX;              // +0x5c
    float LastY;              // +0x60

    void LineTo(float x, float y);
};

} // namespace Render
} // namespace Scaleform

static inline void WriteFloat(ShapeByteArray* data, float value)
{
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&value);
    Scaleform_ArrayData_PushBack_uchar(data, bytes[0]);
    Scaleform_ArrayData_PushBack_uchar(data, bytes[1]);
    Scaleform_ArrayData_PushBack_uchar(data, bytes[2]);
    Scaleform_ArrayData_PushBack_uchar(data, bytes[3]);
}

void Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::LineTo(float x, float y)
{
    ShapeByteArray* data = reinterpret_cast<ShapeByteArray*>(this->Data);
    const uint64_t newSize = data->Size + 1;
    if (newSize < data->Size) {
        if (newSize < (data->Capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(data, data, newSize);
    } else if (newSize > data->Capacity) {
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(data, data, newSize + (newSize >> 2));
    }

    unsigned char* slot = data->Data + (newSize - 1);
    data->Size = newSize;
    if (slot)
        *slot = 3;

    WriteFloat(data, x);
    WriteFloat(data, y);

    this->Status = 4;
    this->LastX = x;
    this->LastY = y;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_LineTo_Array

// @f4 0x1420b6430  Scaleform/gfx/as3/as3_vm.cpp:944
bool Scaleform_GFx_AS3_VMAbcFile_RegisterUserDefinedClassTraits(void *object);
bool Scaleform_GFx_AS3_VMAbcFile_RegisterScrips(void *object, uint8_t flag);

bool *Scaleform_GFx_AS3_VMAbcFile_Load(void *object, bool *result, uint8_t flag)
{
    if (Scaleform_GFx_AS3_VMAbcFile_RegisterUserDefinedClassTraits(object) && Scaleform_GFx_AS3_VMAbcFile_RegisterScrips(object, flag))
        *result = true;
    else
        *result = false;
    return result;
}

// @f4 0x1420b6490  Scaleform/gfx/as3/as3_vm.cpp:4665
namespace ns_Scaleform_GFx_AS3_VM_LoadFile {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xa];
    unsigned char ma;
    uint8_t padb[0x25];
    Object2* m30;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_GFx_AS3_VMAbcFile_ctor(void*, Object*, void*, void*);
unsigned char Scaleform_GFx_AS3_VMAbcFile_RegisterUserDefinedClassTraits(Object3*);
unsigned char Scaleform_GFx_AS3_VMAbcFile_RegisterScrips(Object3*, unsigned char);

void* Scaleform_GFx_AS3_VM_LoadFile(Object* apThis, void* apResult, void* file, void* appDomain, unsigned char to_execute)
{
    apThis->ma = 1;
    void* result = apThis->m30->vf10(0xe8, 0);
    Object3* value;
    if (result != 0)
    {
        value = (Object3*)(Scaleform_GFx_AS3_VMAbcFile_ctor(result, apThis, file, appDomain));
    }
    else
    {
        value = 0;
    }
    unsigned char result2 = Scaleform_GFx_AS3_VMAbcFile_RegisterUserDefinedClassTraits(value);
    if (result2 != 0)
    {
        unsigned char result3 = Scaleform_GFx_AS3_VMAbcFile_RegisterScrips(value, to_execute);
        if (result3 != 0)
        {
            apThis->ma = 0;
            *(void**)apResult = value;
            if (value != 0)
            {
                int value4 = value->m20;
                value4 = value4 + 1;
                value4 = value4 & (int)0x8fbfffff;
                value->m20 = value4;
                if ((((uint8_t)(uintptr_t)value) & 1) == 0)
                {
                    if ((value4 & 0x3fffff) != 0)
                    {
                        value4 = value4 - 1;
                        value->m20 = value4;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value);
                    }
                }
            }
            return apResult;
        }
    }
    if (value != 0)
    {
        if ((((uint8_t)(uintptr_t)value) & 1) == 0)
        {
            int value5 = value->m20;
            if ((value5 & 0x3fffff) != 0)
            {
                value5 = value5 - 1;
                value->m20 = value5;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value);
            }
        }
    }
    apThis->ma = 0;
    *(void**)apResult = 0;
    return apResult;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_LoadFile

// @f4 0x1420b6bf0  Scaleform/gfx/GFx_Log.h:244
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_LogError {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Log
{
    virtual void unknown000();
    virtual void unknown008(const uint32_t& level, const char* format, va_list args);
};

struct LogContextBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
};

struct LogContext : LogContextBase
{
    virtual Log* GetLog();
    uint8_t unknown008[0x10];
};

struct LogBase
{
    uint8_t unknown000[8];
};

struct DisplayObjectBase : LogContext, LogBase
{
};

void Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_LogError(LogBase* object, const char* pfmt, ...)
{
    va_list args;
    va_start(args, pfmt);
    DisplayObjectBase* owner = static_cast<DisplayObjectBase*>(object);
    Log* sink = owner->GetLog();
    if (sink)
    {
        sink->unknown008(0x31000, pfmt, args);
    }
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_LogError

// @f4 0x1420b6c50  Scaleform/gfx/GFx_Log.h:248
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptError {
namespace Scaleform {
class LogMessageId {
    unsigned int value;
public:
    LogMessageId(unsigned int id) : value(id) {}
    LogMessageId(const LogMessageId& other) : value(other.value) {}
};
class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, const char* format, va_list args);
};
namespace GFx {
class State {
    uintptr_t stateData[2];
public:
    virtual ~State();
};
template<class T> class LogBase {
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    bool VerboseErrors() const { return static_cast<const T*>(this)->IsVerboseActionErrors(); }
    void LogScriptError(const char* format, ...) const;
};
class LogState : public State, public LogBase<LogState> {
    Log* log;
public:
    Log* GetLog() const { return log; }
};
}}

Scaleform::Log* Scaleform_Log_GetGlobalLog();

// src: PC_PDB_2019 0x1420b6c50
template<> void Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogScriptError(const char* pfmt, ...) const
{
    va_list args;
    va_start(args, pfmt);
    const LogState* state = static_cast<const LogState*>(this);
    if (state->VerboseErrors()) {
    Log* log = state->GetLog() ? state->GetLog() : Scaleform_Log_GetGlobalLog();
    log->LogMessageVarg(LogMessageId(0x34000), pfmt, args);
    }
    va_end(args);
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptError

// @f4 0x1420b6cd0  Scaleform/gfx/GFx_Log.h:249
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_LogScriptWarning {
namespace Scaleform {
namespace GFx {

class LogMessageId
{
public:
    LogMessageId(int id) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

    int Id;
};

class Log
{
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, va_list argList);
};

enum
{
    Log_ScriptWarning = 0x24000
};

template <class Derived>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;

    bool CheckVerboseActionErrors() const { return static_cast<const Derived*>(this)->IsVerboseActionErrors(); }

    void LogScriptWarning(const char* pfmt, ...) const;
};

class RefCountedDisplayObject
{
public:
    virtual ~RefCountedDisplayObject();
    virtual void UnusedSlot01();
    virtual void UnusedSlot02();
    virtual void UnusedSlot03();
    virtual void UnusedSlot04();
    virtual void UnusedSlot05();
    virtual void UnusedSlot06();
    virtual void UnusedSlot07();
    virtual void UnusedSlot08();
    virtual void UnusedSlot09();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void UnusedSlot32();
    virtual void UnusedSlot33();
    virtual void UnusedSlot34();
    virtual void UnusedSlot35();
    virtual void UnusedSlot36();
    virtual void UnusedSlot37();
    virtual void UnusedSlot38();
    virtual void UnusedSlot39();
    virtual void UnusedSlot40();
    virtual void UnusedSlot41();
    virtual void UnusedSlot42();
    virtual void UnusedSlot43();
    virtual void UnusedSlot44();
    virtual void UnusedSlot45();
    virtual void UnusedSlot46();
    virtual void UnusedSlot47();
    virtual void UnusedSlot48();
    virtual void UnusedSlot49();
    virtual void UnusedSlot50();
    virtual void UnusedSlot51();
    virtual void UnusedSlot52();
    virtual void UnusedSlot53();
    virtual void UnusedSlot54();
    virtual void UnusedSlot55();
    virtual void UnusedSlot56();
    virtual void UnusedSlot57();
    virtual void UnusedSlot58();
    virtual void UnusedSlot59();
    virtual void UnusedSlot60();
    virtual void UnusedSlot61();
    virtual void UnusedSlot62();
    virtual void UnusedSlot63();
    virtual void UnusedSlot64();
    virtual void UnusedSlot65();
    virtual void UnusedSlot66();
    virtual void UnusedSlot67();
    virtual void UnusedSlot68();
    virtual void UnusedSlot69();
    virtual void UnusedSlot70();
    virtual void UnusedSlot71();
    virtual void UnusedSlot72();
    virtual void UnusedSlot73();
    virtual void UnusedSlot74();
    virtual void UnusedSlot75();
    virtual Log* GetLog() const;

    void* fields[2];
};

class DisplayObjectBase : public RefCountedDisplayObject, public LogBase<DisplayObjectBase>
{
};

// src: PC_PDB_2019 0x1420b6cd0
template <class Derived>
void LogBase<Derived>::LogScriptWarning(const char* pfmt, ...) const
{
    va_list argList;
    va_start(argList, pfmt);
    const Derived* self = static_cast<const Derived*>(this);
    if (self->CheckVerboseActionErrors())
    {
        Log* plog = self->GetLog();
        if (plog)
        {
            plog->LogMessageVarg(Log_ScriptWarning, pfmt, argList);
        }
    }
    va_end(argList);
}

template void LogBase<DisplayObjectBase>::LogScriptWarning(const char* pfmt, ...) const;

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_DisplayObjectBase_LogScriptWarning

// @f4 0x1420b6d50  Scaleform/gfx/GFx_Log.h:249
namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptWarning {
namespace Scaleform {
class LogMessageId {
    unsigned int value;
public:
    LogMessageId(unsigned int id) : value(id) {}
    LogMessageId(const LogMessageId& other) : value(other.value) {}
};
class Log {
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, const char* format, va_list args);
};
namespace GFx {
class State {
    uintptr_t stateData[2];
public:
    virtual ~State();
};
template<class T> class LogBase {
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    bool VerboseErrors() const { return static_cast<const T*>(this)->IsVerboseActionErrors(); }
    void LogScriptWarning(const char* format, ...) const;
};
class LogState : public State, public LogBase<LogState> {
    Log* log;
public:
    Log* GetLog() const { return log; }
};
}}

Scaleform::Log* Scaleform_Log_GetGlobalLog();

// src: PC_PDB_2019 0x1420b6d50
template<> void Scaleform::GFx::LogBase<Scaleform::GFx::LogState>::LogScriptWarning(const char* pfmt, ...) const
{
    va_list args;
    va_start(args, pfmt);
    const LogState* state = static_cast<const LogState*>(this);
    if (state->VerboseErrors()) {
        Log* log = state->GetLog() ? state->GetLog() : Scaleform_Log_GetGlobalLog();
        log->LogMessageVarg(LogMessageId(0x24000), pfmt, args);
    }
    va_end(args);
}
}   // namespace ns_Scaleform_GFx_LogBase_Scaleform_GFx_LogState_LogScriptWarning

// @f4 0x1420b6dd0  Scaleform/gfx/as3/as3_vm.cpp:683
namespace ns_Scaleform_GFx_AS3_VMAbcFile_MakeActivationInstanceTraits {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* allocate(uint32_t size, uint32_t flags);
};

struct VM {
    uint8_t unk00[0x30];
    MemoryHeap* allocator;
};

struct Table {
    uint8_t unk00[0x158];
    void** entries;
};

struct Object {
    uint8_t unk00[0x28];
    VM* context;
    uint8_t unk30[0x68];
    Table* table;
};

extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Activation_ctor(void* object, Object* self, VM* context, void* source);

void* Scaleform_GFx_AS3_VMAbcFile_MakeActivationInstanceTraits(Object* self, void** result, int mbi_ind)
{
    Table* table = self->table;
    VM* context = self->context;
    void** entries = table->entries;
    void* source = entries[(uint64_t)mbi_ind];
    MemoryHeap* allocator = context->allocator;
    void* object = allocator->allocate(0xd8, 0);
    *result = object ? Scaleform_GFx_AS3_InstanceTraits_Activation_ctor(object, self, context, source) : 0;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_MakeActivationInstanceTraits

// @f4 0x1420b6e50  Scaleform/gfx/as3/as3_value.cpp:2031
namespace ns_Scaleform_GFx_AS3_STPtr_MakeAddr {
namespace Scaleform { namespace GFx { namespace AS3
{
    typedef size_t UPInt;
    typedef intptr_t SPInt;

    class GASRefCountBase;

    class Value
    {
    public:
        enum KindType
        {
            kString = 11,
            kObject = 12,
            kClass = 13,
            kFunction = 14,
            kNamespace = 15
        };

        enum { kKindMask = 0x1F };

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsObjectStrict() const { return GetKind() >= kObject && GetKind() <= kNamespace; }

        GASRefCountBase* GetGASRefCountBase() const { return value.VObj; }

        unsigned long Flags;
        void*         Bonus;
        struct VU
        {
            GASRefCountBase* VObj;
            void*            VS2;
        } value;
    };

    class STPtr
    {
    private:
        static GASRefCountBase* MakeAddr(const Value& v);

        GASRefCountBase* pObject;
    };

    // The pointer's low bits tag the kind of reference it is.
    // src: PC_PDB_2019 0x1420b6e50
    GASRefCountBase* STPtr::MakeAddr(const Value& v)
    {
        GASRefCountBase* result = 0;
        const Value::KindType kind = v.GetKind();
        if (v.IsObjectStrict() || kind == Value::kString)
        {
            GASRefCountBase* p = v.GetGASRefCountBase();
            if (p)
            {
                int tag;
                switch (kind)
                {
                case Value::kString:
                    tag = 6;
                    break;
                case Value::kObject:
                    tag = 0;
                    break;
                case Value::kClass:
                    tag = 2;
                    break;
                case Value::kFunction:
                    tag = 4;
                    break;
                default:
                    tag = -1;
                    break;
                }
                result = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<UPInt>(p) | static_cast<SPInt>(tag));
            }
        }
        return result;
    }
} } }
}   // namespace ns_Scaleform_GFx_AS3_STPtr_MakeAddr

// @f4 0x1420b6ec0  Scaleform/gfx/as3/as3_vm.cpp:2149
namespace ns_Scaleform_GFx_AS3_VM_MakeArray {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct MemoryHeap;
struct Object6;

struct Object
{
    uint8_t pad0[0x218];
    Object2* m218; // +0x218
};

struct Object2
{
    uint8_t pad0[0xc8];
    Object3* mc8; // +0xc8
};

struct Object3
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x14];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0x30];
    MemoryHeap* m30; // +0x30
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void* vf10(int, void*);
};

struct Object6
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_Array_ctor(void*, void*);

void* Scaleform_GFx_AS3_VM_MakeArray(Object* apArg1, Object6* apArg2)
{
    int tmp;
    Object2* value = apArg1->m218;
    tmp = 0x151;
    void* value2 = value->mc8;
    void* result = value->mc8->m80->m30->vf10(value->mc8->m68, &tmp);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_Array_ctor(result, value2);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_MakeArray

// @f4 0x1420b6f40  Scaleform/gfx/as3/obj/as3_obj_array.h:691
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_MakeInstance {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner {
    uint8_t unk00[0x30];
    MemoryHeap* manager;
};

struct Context {
    uint8_t unk00[0x68];
    uint32_t id;
    uint8_t unk6c[0x14];
    Owner* owner;
};

void* Scaleform_GFx_AS3_Instances_fl_Array_ctor(void* object, Context* context);

void** Scaleform_GFx_AS3_InstanceTraits_fl_Array_MakeInstance(void** slot, Context* t)
{
    uint32_t type = 0x151;
    void* found = t->owner->manager->unk50(t->id, &type);
    if (found)
        *slot = Scaleform_GFx_AS3_Instances_fl_Array_ctor(found, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_MakeInstance

// @f4 0x1420b7040  Scaleform/gfx/as3/obj/as3_obj_catch.h:106
struct Manager_1420b7040 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner_1420b7040 {
    uint8_t unk00[0x30];
    Manager_1420b7040* manager;
};

struct Context_1420b7040 {
    uint8_t unk00[0x68];
    uint32_t id;
    uint8_t unk6c[0x14];
    Owner_1420b7040* owner;
};

void* Scaleform_GFx_AS3_Instances_fl_Catch_ctor(void* object, Context_1420b7040* context);

void** Scaleform_GFx_AS3_InstanceTraits_fl_Catch_MakeInstance(void** slot, Context_1420b7040* context)
{
    uint32_t type = 0x151;
    void* found = context->owner->manager->unk50(context->id, &type);
    if (found)
        *slot = Scaleform_GFx_AS3_Instances_fl_Catch_ctor(found, context);
    else
        *slot = 0;
    return slot;
}

// @f4 0x1420b70b0  Scaleform/gfx/as3/obj/as3_obj_namespace.h:230
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeInstance {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
class ASString {};

namespace AS3
{
class VM {};
class NamespaceInstanceFactory {};
class Value {};

namespace Abc
{
enum NamespaceKind : int
{
    NamespaceKind_Package = 8,
    NamespaceKind_PackageInternal = 24
};
}

struct AllocInfo
{
    unsigned int StatId;
};

class Heap
{
public:
    virtual void* Slot00();
    virtual void* Slot08();
    virtual void* Slot10();
    virtual void* Slot18();
    virtual void* Slot20();
    virtual void* Slot28();
    virtual void* Slot30();
    virtual void* Slot38();
    virtual void* Slot40();
    virtual void* Slot48();
    virtual void* Slot50();
    virtual void* Slot58();
    virtual void* Slot60();
    virtual void* Slot68();
    __declspec(nothrow) virtual void* Alloc(void* owner, unsigned int statId, const AllocInfo* info);
};

extern "C" Heap* Scaleform_Memory_pGlobalHeap;

namespace Instances
{
namespace fl
{
class Namespace;
}
}

class Traits
{
public:
    void* Alloc() const;
    VM* GetVM() const { return pVM; }
    NamespaceInstanceFactory* GetFactory() const { return pFactory; }

protected:
    char traitsState[0x80];
    VM* pVM;
    char moreState[0x68];
    NamespaceInstanceFactory* pFactory;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Namespace : public Traits
{
public:
    Pickable<Instances::fl::Namespace> MakeInstance(
        Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
};
}
}

namespace InstanceTraits
{
namespace fl
{
class Namespace;
}
}

namespace Instances
{
namespace fl
{
class Namespace
{
    friend class InstanceTraits::fl::Namespace;

protected:
    __declspec(nothrow) Namespace(VM& vm, NamespaceInstanceFactory* factory, Abc::NamespaceKind kind,
              const ASString& uri, const Value& prefix);
};
}
}

namespace InstanceTraits
{
namespace fl
{
// src: PC_PDB_2019 0x1420b70b0
Pickable<Instances::fl::Namespace> Namespace::MakeInstance(
    Abc::NamespaceKind kind, const ASString& uri, const Value& prefix)
{
    AllocInfo info = { 0x148 };
    void* storage = Scaleform_Memory_pGlobalHeap->Alloc(this, 0x68, &info);
    return Pickable<Instances::fl::Namespace>(
        storage ? new (storage) Instances::fl::Namespace(*GetVM(), GetFactory(), kind, uri, prefix) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeInstance

// @f4 0x1420b7150  Scaleform/gfx/as3/obj/as3_obj_object.h:150
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_MakeInstance {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner_1420b7150 {
    uint8_t unk00[0x30];
    MemoryHeap* manager;
};

struct Context_1420b7150 {
    uint8_t unk00[0x68];
    uint32_t id;
    uint8_t unk6c[0x14];
    Owner_1420b7150* owner;
};

void* Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void* object, Context_1420b7150* context);

void** Scaleform_GFx_AS3_InstanceTraits_fl_Object_MakeInstance(void** slot, Context_1420b7150* t)
{
    uint32_t type = 0x151;
    void* found = t->owner->manager->unk50(t->id, &type);
    if (found)
        *slot = Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(found, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_MakeInstance

// @f4 0x1420b71c0  Scaleform/gfx/as3/obj/as3_obj_xml.h:545
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_AS3_All {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner_1420b71c0 {
    uint8_t unk00[0x30];
    MemoryHeap* manager;
};

struct Context_1420b71c0 {
    uint8_t unk00[0x68];
    uint32_t id;
    uint8_t unk6c[0x14];
    Owner_1420b71c0* owner;
};

void* Scaleform_GFx_AS3_Instances_fl_XML_ctor_AS3_Obj_All(void* object, Context_1420b71c0* context);

void** Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_AS3_All(void** slot, Context_1420b71c0* t)
{
    uint32_t type = 0x151;
    void* found = t->owner->manager->unk50(t->id, &type);
    if (found)
        *slot = Scaleform_GFx_AS3_Instances_fl_XML_ctor_AS3_Obj_All(found, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_MakeInstance_AS3_All

// @f4 0x1420b7230  Scaleform/gfx/as3/obj/as3_obj_xmllist.h:475
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_All {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t id, uint32_t* type);
};

struct Owner_1420b7230 {
    uint8_t unk00[0x30];
    MemoryHeap* manager;
};

struct Context_1420b7230 {
    uint8_t unk00[0x68];
    uint32_t id;
    uint8_t unk6c[0x14];
    Owner_1420b7230* owner;
};

void* Scaleform_GFx_AS3_Instances_fl_XMLList_ctor(void* object, Context_1420b7230* context);

void** Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_All(void** slot, Context_1420b7230* t)
{
    uint32_t type = 0x151;
    void* found = t->owner->manager->unk50(t->id, &type);
    if (found)
        *slot = Scaleform_GFx_AS3_Instances_fl_XMLList_ctor(found, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_MakeInstance_AS3_All

// @f4 0x1420b72a0  Scaleform/gfx/as3/as3_vm.cpp:4622
namespace ns_Scaleform_GFx_AS3_VM_MakeInternedNamespace_ASString {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x1a8];
    Object5* m1a8; // +0x1a8
    uint8_t pad1b0[0x30];
    Object6* m1e0; // +0x1e0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

extern int v_AS3_All;
extern int S9_AS3_All;
extern void* v_Bonus_pWeakProxy_AS3_All;
void* Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeInternedInstance(void*, void*, int, Object*, void*);
void* atexit_atonexit(void (*)(), Object4*, int, Object*);
void atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

void* Scaleform_GFx_AS3_VM_MakeInternedNamespace_ASString(Object3* apArg1, Object4* apArg2, int kind, Object* uri)
{
    if (uri->m0->m20 == 0 && kind == Scaleform::GFx::AS3::Abc::NS_Public)
    {
        Object5* hoist0 = apArg1->m1a8;
        apArg2->m0 = hoist0;
        if (hoist0 != 0)
        {
            hoist0->m20 = (hoist0->m20 + 1) & 0x8fbfffff;
        }
        return apArg2;
    }
    void* value5 = apArg1->m1e0->mc8;
    if ((S9_AS3_All & 1) == 0)
    {
        void* value3 = apArg1->m1e0->mc8;
        S9_AS3_All = S9_AS3_All | 1;
        v_AS3_All = 0;
        v_Bonus_pWeakProxy_AS3_All = 0;
        atexit_atonexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v, apArg2, kind, uri);
        value5 = value3;
    }
    Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_MakeInternedInstance(value5, apArg2, kind, uri, &v_AS3_All);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_MakeInternedNamespace_ASString

// @f4 0x1420b7370  Scaleform/gfx/as3/as3_vm.cpp:4638
namespace ns_Scaleform_GFx_AS3_VM_MakeInternedNamespace_StringDataPtr {
struct RefCounted_1420b7370
{
    uint8_t unk00[0x18];
    long refCount;
};

struct Holder_1420b7370
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Object_1420b7370
{
    void* first;
    void* second;
};

RefCounted_1420b7370* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* manager, void* first, void* second);
void Scaleform_GFx_AS3_VM_MakeInternedNamespace_ASString(void* self, void* arg, uint32_t flags, RefCounted_1420b7370** ref);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1420b7370* object);

void* Scaleform_GFx_AS3_VM_MakeInternedNamespace_StringDataPtr(Holder_1420b7370* self, void* arg, uint32_t kind, Object_1420b7370* uri)
{
    void* manager = *(void**)((uint8_t*)self->unk10 + 0x208);
    RefCounted_1420b7370* ref = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(manager, uri->first, uri->second);
    ++ref->refCount;
    Scaleform_GFx_AS3_VM_MakeInternedNamespace_ASString(self, arg, kind, &ref);
    RefCounted_1420b7370* local = ref;
    if (--local->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(local);
    return arg;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_MakeInternedNamespace_StringDataPtr

// @f4 0x1420b73e0  Scaleform/gfx/as3/as3_vm.cpp:4632
namespace ns_Scaleform_GFx_AS3_VM_MakeInternedNamespace_char {
struct RefCounted_1420b7370;

struct ASStringNode
{
    uint8_t unk00[0x18];
    int refCount;
};

struct Owner_1420b73e0
{
    uint8_t unk00[0x10];
    void* unk10;
};

extern char str_empty;

ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char(void* manager, const char* name);
void Scaleform_GFx_AS3_VM_MakeInternedNamespace_ASString(void*,void*,uint32_t,RefCounted_1420b7370**);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_1420b7370*);

void* Scaleform_GFx_AS3_VM_MakeInternedNamespace_char(Owner_1420b73e0* owner, void* arg, uint32_t kind, const char* name)
{
    void* manager = *(void**)((uint8_t*)owner->unk10 + 0x208);
    const char* resolvedName = name != 0 ? name : &str_empty;

    ASStringNode* object = Scaleform_GFx_ASStringManager_CreateStringNode_char(manager, resolvedName);
    ASStringNode* handle = object;
    ++object->refCount;

    Scaleform_GFx_AS3_VM_MakeInternedNamespace_ASString(owner, arg, kind, (RefCounted_1420b7370**)&handle);

    ASStringNode* current = handle;
    if (--current->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted_1420b7370*)current);

    return arg;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_MakeInternedNamespace_char

// @f4 0x1420b7770  Scaleform/gfx/as3/as3_vm.cpp:691
// src: PC_PDB_2019 0x1420b7770 (declaration types; members are read and written at byte offsets)

uint8_t* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(uint8_t*, uint8_t*, uint64_t);
void Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(uint64_t, uint8_t*, uint64_t, uint32_t);

uint8_t* Scaleform_GFx_AS3_VMAbcFile_MakeInternedString(uint8_t* self, uint8_t* a1, uint32_t a2)
{
    uint64_t l18[2];
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* uint;
    Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x98) + 0x68) + ((uint64_t)a2 * (uint64_t)8)), ((uint8_t*)l18), *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x98) + 0x68), (uint32_t)a2);
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)l18 + 0x8);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t3 = *(uint64_t*)(l18);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x208);
    uint = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2((uint8_t*)t4, (uint8_t*)t3, t1);
    *(uint32_t*)(uint + 0x18) = (*(uint32_t*)(uint + 0x18) + 1);
    *(uint64_t*)(a1) = (uint64_t)uint;
    return a1;
}

// @f4 0x1420b77d0  Scaleform/gfx/as3/as3_vm.cpp:4615
namespace ns_Scaleform_GFx_AS3_VM_MakeNamespace_ASString {
// src: PC_PDB_2019 0x1420b77d0
namespace Scaleform {

template<class T>
class Pickable
{
public:
    T* pV;

    Pickable(T* p = 0) : pV(p) {}
    ~Pickable() {}
};

namespace GFx {

class ASString;

namespace AS3 {

class Value;

namespace Abc { enum NamespaceKind { Kind_Public = 0 }; }

namespace Instances { namespace fl { class Namespace; } }

namespace InstanceTraits { namespace fl
{
class Namespace
{
public:
    Pickable<Instances::fl::Namespace> MakeInstance(Abc::NamespaceKind kind,
                                                    const ASString& uri,
                                                    const Value& prefix);
};
}}

namespace ClassTraits { namespace fl
{
// Stand-in for the class traits of Namespace: only the instance traits
// pointer this function reads is needed.
class Namespace
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    InstanceTraits::fl::Namespace* pInstanceTraits;     // 0xC8
};
}}

class VM
{
public:
    void* unk000;               // 0x000
    bool  unk008;               // 0x008
    bool  unk009;
    bool  unk00A;
    void* unk010;               // 0x010
    void* unk018;               // 0x018
    void* unk020;               // 0x020
    int   unk028;               // 0x028
    void* unk030;               // 0x030
    void* unk038;               // 0x038
    void* unk040;               // 0x040
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;               // 0x060
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;               // 0x088
    void* unk090;
    void* unk098;
    void* unk0A0;
    bool  unk0A8;               // 0x0A8
    void* unk0B0;               // 0x0B0
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;               // 0x0D0
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;               // 0x0E8
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;               // 0x198
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    ClassTraits::fl::Namespace* TraitsNamespace;        // 0x1E0

    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind,
                                                     const ASString& uri,
                                                     const Value& prefix) const;
};

Pickable<Instances::fl::Namespace> VM::MakeNamespace(Abc::NamespaceKind kind,
                                                     const ASString& uri,
                                                     const Value& prefix) const
{
    return TraitsNamespace->pInstanceTraits->MakeInstance(kind, uri, prefix);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VM_MakeNamespace_ASString

// @f4 0x1420b7800  Scaleform/gfx/as3/as3_instance.cpp:143
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_InstanceTraits_Prototype_MakeObject() {
}

// @f4 0x1420b7810  Scaleform/gfx/as3/as3_instance.cpp:293
namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_MakeObject {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Value;

namespace InstanceTraits {

struct Traits;
struct RTraits;

struct Intermediate1
{
    uint8_t unknown000[0xc8];
    RTraits* unknown0c8;
};

struct Intermediate2
{
    uint8_t unknown000[0x1d8];
    Intermediate1* unknown1d8;
};

struct VirtualBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
};

struct RTraits : VirtualBase
{
    virtual void MakeObject(Value& result, Traits& t);

    uint8_t unknown008[0x78];
    Intermediate2* unknown080;
    uint8_t unknown088[0x8];
    RTraits* unknown090;

    void Scaleform_GFx_AS3_InstanceTraits_RTraits_MakeObject(Value& result, Traits& t);
};

}
}
}
}

void Scaleform::GFx::AS3::InstanceTraits::RTraits::Scaleform_GFx_AS3_InstanceTraits_RTraits_MakeObject(
    Scaleform::GFx::AS3::Value& result,
    Scaleform::GFx::AS3::InstanceTraits::Traits& t)
{
    RTraits* object = unknown090;
    if (object == 0)
    {
        object = unknown080->unknown1d8->unknown0c8;
    }
    object->MakeObject(result, t);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_MakeObject

// @f4 0x1420b7840  Scaleform/gfx/as3/as3_instance.cpp:46
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_MakeObject {
namespace Scaleform
{
struct AllocInfo
{
    unsigned int statId;
};

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
class VM
{
public:
    MemoryHeap* GetHeap() const { return pHeap; }

private:
    char vmState[0x30];
    MemoryHeap* pHeap;
};

class Object
{
public:
    virtual ~Object();
};

class Value
{
public:
    void Pick(Object* object);
};

class Traits
{
public:
    virtual ~Traits();

protected:
    void* AllocObjectStorage()
    {
        const AllocInfo info = { 0x151 };
        return pVM->GetHeap()->Alloc(MemSize, &info);
    }

    char traitsState[0x60];
    unsigned int MemSize;
    char objectState[0x14];
    VM* pVM;
    char vmTraitsState[0x40];
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
public:
    virtual void MakeObject(Value& result, Traits& t);

private:
    void* Ns;
};
}

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
    friend class InstanceTraits::Traits;

protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);
};
}
}

// src: PC_PDB_2019 0x1420b7840
void InstanceTraits::Traits::MakeObject(Value& result, Traits& t)
{
    void* storage = t.AllocObjectStorage();
    return result.Pick(storage ? new (storage) Instances::fl::Object(t) : 0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_MakeObject

// @f4 0x1420b78a0  Scaleform/gfx/as3/as3_vm.cpp:2143
namespace ns_Scaleform_GFx_AS3_VM_MakeObject {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct MemoryHeap;
struct Object6;

struct Object
{
    uint8_t pad0[0x1d8];
    Object2* m1d8; // +0x1d8
};

struct Object2
{
    uint8_t pad0[0xc8];
    Object3* mc8; // +0xc8
};

struct Object3
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x14];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0x30];
    MemoryHeap* m30; // +0x30
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, void*);
};

struct Object6
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*, void*);

void* Scaleform_GFx_AS3_VM_MakeObject(Object* apArg1, Object6* apArg2)
{
    int tmp;
    Object2* value = apArg1->m1d8;
    tmp = 0x151;
    void* value2 = value->mc8;
    void* result = value->mc8->m80->m30->vf10(value->mc8->m68, &tmp);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, value2);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_MakeObject

// @f4 0x1420b7920  Scaleform/gfx/as3/as3_object.cpp:2062
namespace ns_Scaleform_GFx_AS3_Class_MakePrototype {
struct Context_1420b7150;

struct Object_1420b7920;
struct Object2_1420b7920;
struct Object3_1420b7920;
struct Object4_1420b7920;
struct Object5_1420b7920;
struct Object6_1420b7920;
struct MemoryHeap;
struct Object8_1420b7920;

struct Object_1420b7920
{
    uint8_t pad0[0x28];
    Object2_1420b7920* m28;
};

struct Object2_1420b7920
{
    uint8_t pad0[0x80];
    Object3_1420b7920* m80;
};

struct Object3_1420b7920
{
    uint8_t pad0[0x1d8];
    Object4_1420b7920* m1d8;
};

struct Object4_1420b7920
{
    uint8_t pad0[0xc8];
    Object5_1420b7920* mc8;
};

struct Object5_1420b7920
{
    uint8_t pad0[0x68];
    int m68;
    uint8_t pad6c[0x14];
    Object6_1420b7920* m80;
};

struct Object6_1420b7920
{
    uint8_t pad0[0x30];
    MemoryHeap* m30;
};

struct MemoryHeap
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(int, void*);
};

struct Object8_1420b7920
{
    void* m0;
};
void* Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*,Context_1420b7150*);

void* Scaleform_GFx_AS3_Class_MakePrototype(Object_1420b7920* apArg1, Object8_1420b7920* apArg2)
{
    int tmp;
    Object2_1420b7920* value = apArg1->m28;
    tmp = 0x151;
    Object3_1420b7920* step1 = value->m80;
    Object4_1420b7920* step2 = step1->m1d8;
    Object5_1420b7920* value2 = step2->mc8;
    void* result = value2->m80->m30->unk50(value2->m68, &tmp);
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, (Context_1420b7150*)value2);
        apArg2->m0 = result2;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Class_MakePrototype

// @f4 0x1420b79d0  Scaleform/gfx/as3/as3_value.cpp:1259
namespace ns_Scaleform_GFx_AS3_Value_MakeStrongRef {
// src: PC_PDB_2019 0x1420b79d0 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::AS3::Value::MakeStrongRef (symbols file)

// Scaleform::MemoryHeap; slot 12 is Free(void*).
struct MemoryHeap
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* p);
};

// Scaleform::Memory::pGlobalHeap
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct WeakProxy
{
    int32_t RefCount;
    void* pObject;

    bool IsAlive() const { return pObject != 0; }
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
};

struct ASStringNode1420b79d0
{
    uint8_t pad00[0x18];
    uint32_t RefCount;
    void AddRef() { ++RefCount; }
};

struct GASRefCountBase1420b79d0
{
    uint8_t pad00[0x20];
    uint32_t RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; }
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    uint32_t Flags;
    WeakProxy* pWeakProxy;
    void* VS1;
    void* VS2;

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void ClearWeakRef() { Flags &= ~kWeakRef; }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            ((ASStringNode1420b79d0*)VS1)->AddRef();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            if (VS1)
                ((GASRefCountBase1420b79d0*)VS1)->AddRef();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            if (VS2)
                ((GASRefCountBase1420b79d0*)VS2)->AddRef();
            break;
        default:
            break;
        }
    }

    bool Scaleform_GFx_AS3_Value_MakeStrongRef();
};

// MakeStrongRef: turn a weak reference back into a strong one. If the
// referenced object is still alive it gets a strong reference and the weak
// proxy is released; otherwise the value becomes undefined.
bool Value::Scaleform_GFx_AS3_Value_MakeStrongRef()
{
    if (IsWeakRef())
    {
        if (pWeakProxy->IsAlive())
        {
            AddRefInternal();
            pWeakProxy->Release();
            pWeakProxy = 0;
        }
        else
        {
            VS1 = 0;
            VS2 = 0;
            SetKind(kUndefined);
            pWeakProxy = 0;
        }

        ClearWeakRef();
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_MakeStrongRef

// @f4 0x1420b7aa0  Scaleform/gfx/as3/as3_value.cpp:1239
namespace ns_Scaleform_GFx_AS3_Value_MakeWeakRef {
namespace Scaleform {
template<class T> class Pickable {
    T* pointer;
public:
    T* GetPtr() const { return pointer; }
};
namespace GFx { namespace AS3 {
class WeakProxy;
class GASRefCountBase {
public:
    Pickable<WeakProxy> CreateWeakProxy();
};
class Object : public GASRefCountBase {};
namespace Instances { namespace fl { class Namespace : public GASRefCountBase {}; } }
class Traits;
struct ThunkInfo;

class Value {
    enum KindType {
        kString = 10, kNamespace, kObject, kClass, kFunction, kThunkFunction,
        kThunkClosure, kVTableClosure
    };
    enum { KindMask = 31, WeakRef = 1 << 9 };
    unsigned flags;
    WeakProxy* weakProxy;
    struct VU {
        union { Object* object; Instances::fl::Namespace* ns; const ThunkInfo* thunk; unsigned index; } first;
        union { Object* receiver; const Traits* traits; } second;
    } value;

    KindType GetKind() const { return static_cast<KindType>(flags & KindMask); }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    GASRefCountBase* GetWeakBase() const {
        switch (GetKind()) {
        case kNamespace:
            return value.first.ns;
        case kObject: case kClass: case kFunction: case kThunkFunction:
            return value.first.object;
        case kThunkClosure: case kVTableClosure:
            return value.second.receiver;
        default:
            return 0;
        }
    }
public:
    bool MakeWeakRef();
};

// Drops the payload's strong reference according to its kind, without releasing the proxy.
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*);

// src: PC_PDB_2019 0x1420b7aa0
bool Value::MakeWeakRef()
{
    if (IsWeakRef() || GetKind() <= kString)
        return false;
    GASRefCountBase* base = GetWeakBase();
    if (!base)
        return false;
    weakProxy = base->CreateWeakProxy().GetPtr();
    flags |= WeakRef;
    Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    return true;
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_MakeWeakRef

// @f4 0x1420b7b10  Scaleform/gfx/as3/as3_xmlsupport.cpp:838
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_MakeXML {
struct XMLSupportImpl;
struct Object2;
struct Object3;
struct MemoryHeap;
struct Object5;

struct XMLSupportImpl
{
    virtual void ForEachChild_GC();
    virtual void vf1();
    virtual void Finalize_GC();
    virtual void vf3();
    virtual void vf4();
    virtual void EqualsXMLList();
    virtual void EqualsQName();
    virtual void Add();
    virtual void ToXMLString();
    virtual void DescribeType();
    virtual void GetClassTraitsXML();
    virtual Object2* GetITraitsXML(void*);
};

struct Object2
{
    uint8_t pad0[0x68];
    int m68; // +0x68
    uint8_t pad6c[0x14];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    MemoryHeap* m30; // +0x30
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, void*);
};

struct Object5
{
    void* m0; // +0x0
};

void* Scaleform_GFx_AS3_Instances_fl_XML_ctor_AS3_Obj_All(void*, Object2*);

void* Scaleform_GFx_AS3_XMLSupportImpl_MakeXML(XMLSupportImpl* apArg1, Object5* apArg2)
{
    int tmp;
    Object2* result = apArg1->GetITraitsXML(apArg2);
    tmp = 0x151;
    void* result2 = result->m80->m30->vf10(result->m68, &tmp);
    if (result2 != 0)
    {
        void* result3 = Scaleform_GFx_AS3_Instances_fl_XML_ctor_AS3_Obj_All(result2, result);
        apArg2->m0 = result3;
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_MakeXML

// @f4 0x1420b7b80  Scaleform/gfx/as3/as3_xmlsupport.cpp:844
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_MakeXMLList {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
template <class T>
class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

struct AllocInfo
{
    AllocInfo(unsigned int statId) : StatId(statId) {}
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int size, const AllocInfo* info);
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XMLList;
}
}

struct Object3
{
    uint8_t pad0[0x30];
    MemoryHeap* m30;
};

struct Object2
{
    uint8_t pad0[0x68];
    int m68;
    uint8_t pad6c[0x14];
    Object3* m80;
};

class XMLSupportImpl
{
public:
    virtual void vf0() const;
    virtual void vf1() const;
    virtual void vf2() const;
    virtual void vf3() const;
    virtual void vf4() const;
    virtual void vf5() const;
    virtual void vf6() const;
    virtual void vf7() const;
    virtual void vf8() const;
    virtual void vf9() const;
    virtual void vf10() const;
    virtual void vf11() const;
    virtual void vf12() const;
    virtual Object2* vf13() const;
    Pickable<Instances::fl::XMLList> MakeXMLList() const;
};
}
}
}

Scaleform::GFx::AS3::Instances::fl::XMLList* Scaleform_GFx_AS3_Instances_fl_XMLList_ctor(void*, Scaleform::GFx::AS3::Object2*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
// src: PC_PDB_2019 0x1420b7b80
Pickable<Instances::fl::XMLList> XMLSupportImpl::MakeXMLList() const
{
    Object2* traits = vf13();
    AllocInfo info(0x151);
    void* mem = traits->m80->m30->vf10(traits->m68, &info);
    if (mem != 0)
    {
        return Pickable<Instances::fl::XMLList>(Scaleform_GFx_AS3_Instances_fl_XMLList_ctor(mem, traits));
    }
    return Pickable<Instances::fl::XMLList>(0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_MakeXMLList

// @f4 0x1420b7bf0  Scaleform/render/Render_Image.h:1360
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_Image_Map()
{
    return false;
}

// @f4 0x1420b7c00  Scaleform/render/Render_Image.h:1504
namespace ns_Scaleform_Render_ImageDelegate_Map {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual void GetRect();
    virtual void GetMipmapCount();
    virtual void Decode();
    virtual void GetAsImage();
    virtual void IsDelegate();
    virtual void CreateSubImage();
    virtual void GetUse();
    virtual void SetMatrix();
    virtual void GetMatrix();
    virtual void SetMatrixInverse();
    virtual void GetMatrixInverse();
    virtual void Map();
};


void Scaleform_Render_ImageDelegate_Map(ImageDelegate* apArg1)
{
    apArg1->pImage->Map();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_Map

// @f4 0x1420b7c10  Scaleform/gfx/as3/as3_tracer.cpp:4739
namespace ns_Scaleform_GFx_AS3_Tracer_MarkAllBlocks {
extern int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(const unsigned char *, unsigned __int64 &);
extern int Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(const unsigned char *, unsigned __int64 &);
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct OpcodeInfo {
  signed char operandCount : 4;
  unsigned char stackFlags : 4;
  unsigned char otherFlags : 2;
  unsigned char readsSecond : 1;
  unsigned char readsFirst : 1;
  unsigned char remainingFlags : 4;
};
extern const OpcodeInfo Scaleform_GFx_AS3_Abc_Code_opcode_info[256];
class Tracer {
  char traceState[72];
  const unsigned char *pCode;
  unsigned __int64 CodeEnd;
  void AddBlock(unsigned __int64);
  void MarkAllBlocks();
};
// src: PC_PDB_2019 0x1420b7c10
void Tracer::MarkAllBlocks() {
  unsigned __int64 bcp = 0;
  while (bcp < CodeEnd) {
    int opcode = pCode[bcp++];
    const OpcodeInfo &info = Scaleform_GFx_AS3_Abc_Code_opcode_info[opcode];
    if (info.readsFirst)
      Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
    if (info.readsSecond)
      Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
    if ((info.readsFirst | info.readsSecond))
      continue;
    switch (opcode) {
    case 9:
      AddBlock(bcp - 1);
      break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26: {
      int delta = Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(pCode, bcp);
      AddBlock(bcp);
      AddBlock(bcp + delta);
      break;
    }
    case 27: {
      unsigned __int64 start = bcp - 1;
      AddBlock(start + Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(pCode, bcp));
      int last = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      for (int i = 0; i <= last; ++i)
        AddBlock(start + Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(pCode, bcp));
      break;
    }
    case 36:
      ++bcp;
      break;
    case 239:
      ++bcp;
      Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      ++bcp;
      Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      break;
    default:
      switch (info.operandCount) {
      case 2:
        Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      case 1:
        Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      }
    }
  }
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Tracer_MarkAllBlocks

// @f4 0x1420b7f20  Scaleform/gfx/as3/as3_gc.h:207
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_MarkInCycleCall {
namespace Scaleform { namespace GFx { namespace AS3 {
template<int N> class RefCountBaseGC { public: unsigned char unknown[0x20]; unsigned refs; };
template<int N> class RefCountCollector { public: void AddToList(const RefCountBaseGC<N>*); };
}}}

void Scaleform_GFx_AS3_RefCountBaseGC_328_MarkInCycleCall(Scaleform::GFx::AS3::RefCountCollector<328>* prcc, Scaleform::GFx::AS3::RefCountBaseGC<328>** pchild)
{
    --(*pchild)->refs;
    prcc->AddToList(*pchild);
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_MarkInCycleCall

// @f4 0x1420b89e0  Scaleform/gfx/as3/as3_tracer.cpp:5942
namespace ns_Scaleform_GFx_AS3_Tracer_MergeLists {
struct Value
{
    uint32_t kind;
    uint32_t* counter;
    void* unk10;
    void* unk18;
};

struct Array
{
    Value* data;
    uint64_t size;
    void* unk10;
    void* unk18;
};

struct State
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Array array18;
    Array array38;
    Array array58;
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t counter18;
    uint32_t unk1c;
    uint32_t refCount20;
};

struct CheckResult
{
    uint8_t status;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* array, uint64_t source, uint64_t count);

CheckResult* Scaleform_GFx_AS3_Tracer_MergeValues(void* context, bool* checkSize, uint64_t index,
                                    State* stateA, State* stateB, int mergeSet);

// src: PC_PDB_2019 0x1420b89e0
bool* Scaleform_GFx_AS3_Tracer_MergeLists(void* context, bool* result, State* to,
                    State* from, bool check_size, int ms)
{
    uint64_t index = 0;

    Array* first = 0;
    switch (ms)
    {
    case Scaleform::GFx::AS3::TR::msOpStack: first = &to->array38; break;
    case Scaleform::GFx::AS3::TR::msScopeStack: first = &to->array58; break;
    case Scaleform::GFx::AS3::TR::msRegisterFile: first = &to->array18; break;
    }

    Array* second = 0;
    switch (ms)
    {
    case Scaleform::GFx::AS3::TR::msOpStack: second = &from->array38; break;
    case Scaleform::GFx::AS3::TR::msScopeStack: second = &from->array58; break;
    case Scaleform::GFx::AS3::TR::msRegisterFile: second = &from->array18; break;
    }

    if (check_size && first->size != second->size)
    {
        *result = false;
        return result;
    }

    while (index < second->size)
    {
        if (index >= first->size)
        {
            Value& value = second->data[index];
            Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(first, reinterpret_cast<uint64_t>(first->unk18), first->size + 1);
            Value* slot = &first->data[first->size - 1];
            if (slot)
            {
                slot->kind = value.kind;
                slot->counter = value.counter;
                slot->unk10 = value.unk10;
                slot->unk18 = value.unk18;
                int32_t type = (int32_t)(value.kind & 0x1f);
                if (type > 9)
                {
                    if (((uint8_t)(value.kind >> 9) & 1) != 0)
                    {
                        ++*value.counter;
                    }
                    else
                    {
                        if (type != 10)
                        {
                            if (type > 10)
                            {
                                if (type > 15)
                                {
                                    if (type <= 17)
                                    {
                                        Target* target = (Target*)value.unk18;
                                        if (target)
                                        {
                                            uint32_t updatedCount = (target->refCount20 + 1) & 0x8fbfffff;
                                            target->refCount20 = updatedCount;
                                        }
                                    }
                                }
                                else
                                {
                                    Target* target = (Target*)value.unk10;
                                    if (target)
                                    {
                                        uint32_t updatedCount = (target->refCount20 + 1) & 0x8fbfffff;
                                        target->refCount20 = updatedCount;
                                    }
                                }
                            }
                        }
                        else
                        {
                            ++((Target*)value.unk10)->counter18;
                        }
                    }
                }
            }
        }
        else
        {
            CheckResult* check = Scaleform_GFx_AS3_Tracer_MergeValues(context, &check_size, index, to, from, ms);
            if (check->status == 0)
            {
                *result = false;
                return result;
            }
        }
        ++index;
    }

    *result = true;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_MergeLists

// @f4 0x1420b9090  Scaleform/gfx/GFx_InteractiveObject.h:327
namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayList {
struct InteractiveObject
{
    virtual void GetYScale();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void SetZScale();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual int vf103(unsigned char);
    uint8_t pad8[0xb0];
    unsigned int mb8; // +0xb8
};

int Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(void*);

void Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayList(InteractiveObject* apArg1)
{
    int result;
    unsigned int value;
    if ((((uint8_t)(apArg1->mb8 >> 21) & 1)) != 0)
    {
        if ((((uint8_t)(apArg1->mb8 >> 22) & 1)) != 0)
        {
            value = (unsigned int)apArg1->mb8 >> 0x16;
            goto L_24;
        }
        result = apArg1->vf103((unsigned char)1);
        goto L_50;
    }
    else
    {
        L_24: ;
        value = apArg1->mb8;
    }
    result = apArg1->vf103(0);
    L_50: ;
    if (result != -1)
    {
        if (result != 1)
        {
            return;
        }
        Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(apArg1); return;
    }
    apArg1->mb8 |= 0x400000;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayList

// @f4 0x1420b90f0  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:202
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_MoveBranchInPlayList {
// src: PC_PDB_2019 0x1420b90f0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (members, FlagsType value, InvalidateOptAdvanceList)
        class MovieImpl
        {
        public:
            enum FlagsType
            {
                Flag_OptimizedAdvanceListInvalid = 0x80000
            };

            void InvalidateOptAdvanceList() { Flags |= Flag_OptimizedAdvanceListInvalid; }

            uint8_t unknown000[0x2f68];
            InteractiveObject* pPlayListHead;
            uint8_t unknown2f70[0x10];
            unsigned long Flags;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknownVirtual020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknownVirtual040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
        };

        // src: PDB 1.10.155 (members, GetParent, GetMovieImpl, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            InteractiveObject* GetParent() const { return pParent; }
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x10];
            InteractiveObject* pParent;
            uint8_t unknown040[0x2d];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, members)
        class InteractiveObject : public DisplayObject
        {
        public:
            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, members, GetDispObj, GetParent, GetMovieImpl)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                DisplayObject* GetDispObj() const { return pDispObj; }
                InteractiveObject* GetParent() const { return GetDispObj()->GetParent(); }
                MovieImpl* GetMovieImpl() const { return GetDispObj()->GetMovieImpl(); }

                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
                uint8_t unknown020[0x18];
            };

            // src: PDB 1.10.155 (bases, slots, layout, GetIntObj, FindInsertToPlayList, MoveBranchInPlayList)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                virtual void unknown0b0();
                virtual void unknown0b8();
                virtual void unknown0c0();
                virtual InteractiveObject* FindInsertToPlayList(InteractiveObject* ch);

                InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(GetDispObj()); }

                void MoveBranchInPlayList();

                uint8_t unknown040[0x8];
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj); forced inline, as the library declares it
            __forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* object)
            {
                if (!object)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(object->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            void AvmInteractiveObj::MoveBranchInPlayList()
            {
                // the branch runs from this object back through every object whose parent chain reaches it
                InteractiveObject* object = GetIntObj();
                InteractiveObject* last = object;
                InteractiveObject* before = object->pPlayNext;
                InteractiveObject* after = 0;

                for (InteractiveObject* current = object->pPlayPrev; current; current = current->pPlayPrev)
                {
                    InteractiveObject* ancestor = current;
                    for (; ancestor; ancestor = ancestor->GetParent())
                    {
                        if (ancestor == object)
                        {
                            break;
                        }
                    }
                    if (!ancestor)
                    {
                        // the first object outside the branch
                        after = current;
                        break;
                    }
                }

                // take the branch out of the play list
                if (after)
                {
                    last = after->pPlayNext;
                    after->pPlayNext = before;
                }
                else
                {
                    if (before)
                    {
                        last = GetMovieImpl()->pPlayListHead;
                        GetMovieImpl()->pPlayListHead = before;
                    }
                    else
                    {
                        last = object;
                    }
                }
                if (before)
                {
                    before->pPlayPrev = after;
                }

                object->pPlayNext = 0;
                last->pPlayPrev = 0;

                // and put it back where its parent wants it, or at the head
                InteractiveObject* owner = GetParent();
                if (owner)
                {
                    InteractiveObject* insertAfter = ToAvmInteractiveObj(owner)->FindInsertToPlayList(object);
                    if (insertAfter)
                    {
                        object->pPlayNext = insertAfter->pPlayNext;
                        if (object->pPlayNext)
                        {
                            object->pPlayNext->pPlayPrev = object;
                        }

                        insertAfter->pPlayNext = last;
                        last->pPlayPrev = insertAfter;
                    }
                    else
                    {
                        owner = 0;
                    }
                }
                if (!owner)
                {
                    InteractiveObject* head = GetMovieImpl()->pPlayListHead;
                    if (head)
                    {
                        object->pPlayNext = head;
                        head->pPlayPrev = object;
                    }
                    GetMovieImpl()->pPlayListHead = last;
                }
                GetMovieImpl()->InvalidateOptAdvanceList();
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_MoveBranchInPlayList

// @f4 0x1420b9260  Scaleform/render/render_shapedatafloat.h:120
namespace ns_Scaleform_Render_ShapeDataFloatTempl_MoveTo_Array {
namespace Scaleform {

typedef unsigned char UByte;
typedef size_t UPInt;

template <class T, int SID>
struct AllocatorGH {};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val);

    // Appends without the out-of-line call.
    void Append(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};

template <class T, int SID, class SizePolicy>
class Array {
public:
    ArrayData<T, AllocatorGH<T, SID>, SizePolicy> Data;
};

// The reference-counted base of render objects.
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

namespace Render {

template <class Container>
class ShapeDataFloatTempl : public RefCountImplCore {
public:
    enum { Shape_NewPath = 2 };
    enum StatusType { Status_Path = 3 };

    void MoveTo(float x, float y);

    static void writeFloat(Container& data, float v)
    {
        const UByte* bytes = reinterpret_cast<const UByte*>(&v);
        data.Data.PushBack(bytes[0]);
        data.Data.PushBack(bytes[1]);
        data.Data.PushBack(bytes[2]);
        data.Data.PushBack(bytes[3]);
    }

    StatusType Status;
    uint8_t fillsAndStrokes[0x30];
    Container* Data;
    unsigned int StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;
};

// Starts a new path at (x, y): the path tag, then both coordinates as raw bytes.  src: PC_PDB_2019 0x1420b9260
template <>
void ShapeDataFloatTempl<Array<UByte, 2, ArrayDefaultPolicy> >::MoveTo(float x, float y)
{
    Array<UByte, 2, ArrayDefaultPolicy>& data = *Data;
    data.Data.Append(UByte(Shape_NewPath));
    writeFloat(data, x);
    writeFloat(data, y);
    Status = Status_Path;
    StartX = x;
    StartY = y;
    LastX = x;
    LastY = y;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_MoveTo_Array

// @f4 0x1420b9380  Scaleform/gfx/as3/as3_avmsprite.cpp:68
namespace ns_Scaleform_GFx_AS3_AvmSprite_MustBeInPlaylist {
struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38(void* param);
};

struct AvmSprite
{
    uint8_t pad00[0x18];
    uint8_t flags;
};

struct QueryParams
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t pad0d[3];
    uint32_t unk10;
};

bool Scaleform_GFx_AS3_AvmSprite_MustBeInPlaylist(AvmSprite* sub)
{
    if ((sub->flags & 2) == 0)
    {
        Object* obj = (Object*)((uint8_t*)sub - 0x50);

        QueryParams params;
        params.unk00 = 2;
        params.unk08 = 0;
        params.unk0c = 0;
        params.unk10 = 0xff00;

        if (!obj->unk38(&params))
            return false;
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_MustBeInPlaylist

// @f4 0x1420b93d0  Scaleform/gfx/GFx_Sprite.h:62
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AvmSpriteBase_MustBeInPlaylist()
{
    return false;
}

// @f4 0x1420b93e0  Scaleform/gfx/as3/abc/AS3_Abc.h:413
// Scaleform_GFx_AS3_Abc_MethodInfo_NeedArguments_AS3_All: 7 bytes.
// Reads the Flags byte through the pointer and returns whether bit 0 (the
// NEED_ARGUMENTS flag) is set.
bool Scaleform_GFx_AS3_Abc_MethodInfo_NeedArguments_AS3_All(const unsigned char* flags)
{
    return (*flags & 1) != 0;
}

// @f4 0x1420b93f0  Scaleform/gfx/as3/abc/AS3_Abc.h:375
// src: PC_PDB_2019 0x1420b93f0
bool Scaleform_GFx_AS3_Abc_MethodInfo_NeedArguments_uchar(unsigned char flags)
{
    return (flags & 1) != 0;
}

// @f4 0x1420b9400  Scaleform/gfx/as3/abc/AS3_Abc.h:421
namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_NeedRest_AS3_All {
struct MethodInfo
{
    uint8_t flags;
    uint32_t NeedRest() const;
};

uint32_t MethodInfo::NeedRest() const
{
    return (flags >> 2) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_NeedRest_AS3_All

// @f4 0x1420b9410  Scaleform/gfx/as3/abc/AS3_Abc.h:385
uint32_t Scaleform_GFx_AS3_Abc_MethodInfo_NeedRest_uchar(uint8_t value)
{
    return (value >> 2) & 1;
}

// @f4 0x1420b9420  Scaleform/gfx/as3/as3_flashui.h:80
namespace ns_Scaleform_GFx_AS3_FlashUI_NeedToCheckOpCode {
struct FlashUI
{
    char pad[12];
    unsigned char f;
    unsigned char Scaleform_GFx_AS3_FlashUI_NeedToCheckOpCode();
};

unsigned char FlashUI::Scaleform_GFx_AS3_FlashUI_NeedToCheckOpCode()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_AS3_FlashUI_NeedToCheckOpCode

// @f4 0x1420b9430  Scaleform/gfx/as3/as3_vm.h:683
namespace ns_Scaleform_GFx_AS3_CallFrame_NeedToDiscardResult {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1420b9430
class CallFrame
{
public:
    bool DiscardResult; // offset 0, // src: PC_PDB_2019 0x1420b9430
    bool NeedToDiscardResult() const;
};

bool CallFrame::NeedToDiscardResult() const // src: PC_PDB_2019 0x1420b9430
{
    return DiscardResult;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_NeedToDiscardResult

// @f4 0x1420b9440  Scaleform/gfx/as3/abc/AS3_Abc.h:429
namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_NeedToSetDXNS_AS3_All {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
class MethodInfo
{
public:
    bool NeedToSetDXNS() const;

    unsigned char Flags;   // 0x00
};
}
}
}
}

// src: REASONED (the pack's static entry takes the flags by value, but the bytes
// read the flags byte at 0x00 and extract bit 6)
bool Scaleform::GFx::AS3::Abc::MethodInfo::NeedToSetDXNS() const
{
    return (Flags >> 6) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_NeedToSetDXNS_AS3_All

// @f4 0x1420b9450  Scaleform/gfx/as3/abc/AS3_Abc.h:395
namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_NeedToSetDXNS_uchar {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class MethodInfo {
public:
    enum { SET_DXNS = 0x40 };
    static bool NeedToSetDXNS(uint8_t flags);
};
}}}}

// src: PC_PDB_2019 0x1420b9450
bool Scaleform::GFx::AS3::Abc::MethodInfo::NeedToSetDXNS(uint8_t flags) {
    return ((flags >> 6) & 1) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_NeedToSetDXNS_uchar

// @f4 0x1420b9460  Scaleform/gfx/as3/as3_codeexecute.cpp:2171
namespace ns_Scaleform_GFx_AS3_VM_NeedToStepInto {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace VM {

enum State
{
    StateStepInto = 1
};

}}}}

struct VM
{
    uint8_t unknown000[0xf0];
    uint64_t unknown0f0;
    bool NeedToStepInto(unsigned __int64 value, Scaleform::GFx::AS3::VM::State& state);
};

bool VM::NeedToStepInto(unsigned __int64 call_stack_size, Scaleform::GFx::AS3::VM::State& state)
{
    if (call_stack_size != unknown0f0)
    {
        state = Scaleform::GFx::AS3::VM::StateStepInto;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_NeedToStepInto

// @f4 0x1420b9480  Scaleform/kernel/sf_array.h:66
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ArrayConstPolicy_0_4_1_NeverShrinking()
{
    return true;
}

// @f4 0x1420b9490  Scaleform/kernel/sf_array.h:42
namespace ns_Scaleform_ArrayDefaultPolicy_NeverShrinking {
namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;

    bool NeverShrinking() const;
};

// src: PC_PDB_2019 0x1420b9490
bool ArrayDefaultPolicy::NeverShrinking() const {
    return false;
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_ArrayDefaultPolicy_NeverShrinking

// @f4 0x1420b94a0  Scaleform/gfx/as3/as3_valuestack.cpp:367
namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_NewPage {
// src: PC_PDB_2019 0x1420b94a0
namespace Scaleform { namespace GFx { namespace AS3 {

class ValueRegisterFile
{
public:
    struct Page
    {
        unsigned short Size;
        unsigned short Reserved; // 0x02
        char pad[0xc];
        Page* pNext;             // 0x10
        Page* pPrev;             // 0x18
    };
private:
    Page* NewPage(unsigned short pageSize);
    Page* AllocPage(unsigned short pageSize);
public:
    char pad[0x10];
    unsigned short MaxReservedPageSize; // 0x10
    char pad12[0xe];
    Page* pReserved;                    // 0x20
};

ValueRegisterFile::Page* ValueRegisterFile::NewPage(unsigned short pageSize)
{
    if (pageSize <= MaxReservedPageSize)
    {
        for (Page* p = pReserved; p; p = p->pNext)
        {
            if (p->Reserved >= pageSize)
            {
                if (p == pReserved)
                {
                    pReserved = p->pNext;
                    if (pReserved)
                        pReserved->pPrev = 0;
                    p->pNext = 0;
                    return p;
                }
                else
                {
                    p->pPrev->pNext = p->pNext;
                    if (p->pNext)
                        p->pNext->pPrev = p->pPrev;
                    p->pNext = 0;
                    p->pPrev = 0;
                }
                return p;
            }
        }
    }
    return AllocPage(pageSize);
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_NewPage

// @f4 0x1420b9510  Scaleform/gfx/as3/as3_valuestack.cpp:190
namespace ns_Scaleform_GFx_AS3_ValueStack_NewPage {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const void* info); // +0x70
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct StackPage {
    unsigned short Count;       // +0x00
    unsigned short Size;        // +0x02
    char pad04[0x14];
    StackPage* pNext; // +0x18
    StackPage* pPrev; // +0x20
    char Values[0x20];          // +0x28..+0x48
}; // size 0x48

struct ValueStack {
    char pad00[0x18];
    StackPage* pFreePages; // +0x18

    StackPage* AllocPage(unsigned short reqSize);
};

StackPage* ValueStack::AllocPage(unsigned short pageSize) {
    StackPage* p = pFreePages;
    while (p) {
        if (p->Size >= pageSize) {
            if (p == pFreePages) {
                pFreePages = p->pNext;
                if (pFreePages) {
                    pFreePages->pPrev = 0;
                }
                p->pNext = 0;
                return p;
            } else {
                p->pPrev->pNext = p->pNext;
                if (p->pNext) {
                    p->pNext->pPrev = p->pPrev;
                }
                p->pNext = 0;
                p->pPrev = 0;
                return p;
            }
        }
        p = p->pNext;
    }
    unsigned short cap = 64;
    if (cap < pageSize) {
        cap = pageSize;
    }
    unsigned __int64 bytes = sizeof(StackPage) + static_cast<__int64>(static_cast<int>(cap) - 1) * 0x20;
    StackPage* page = static_cast<StackPage*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, bytes, 0));
    page->Size = cap;
    page->Count = 0;
    return page;
}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_NewPage

// @f4 0x1420b95d0  Scaleform/gfx/as3/as3_movieroot.cpp:1682
namespace ns_Scaleform_GFx_AS3_PathTokenizer_NextToken {
namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;

    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* p, unsigned __int64 sz) : pStr(p), Size(sz) {}

    StringDataPtr GetNextToken(char separator) const;

    void TrimLeft(unsigned __int64 size) {
        unsigned __int64 n = (Size < size) ? Size : size;
        pStr += n;
        Size -= n;
    }
};

class Tokenizer {
public:
    StringDataPtr Remaining;
    StringDataPtr Current;

    StringDataPtr* NextToken();
};

StringDataPtr* Tokenizer::NextToken() {
    Current = Remaining.GetNextToken('.');
    Remaining.TrimLeft(Current.Size);
    if (*Remaining.pStr == '.') {
        Remaining.TrimLeft(1);
    }
    return &Current;
}

}
}   // namespace ns_Scaleform_GFx_AS3_PathTokenizer_NextToken

// @f4 0x1420b9640  Scaleform/gfx/gfx_asmovierootbase.h:131
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_NotifyAccelerometerEvent() {
}

// @f4 0x1420b9650  Scaleform/gfx/as3/as3_movieroot.cpp:2829
namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyAccelerometerEvent {
#pragma warning(suppress: 4273)
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

// src: PC_PDB_2019 0x1420b9650
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void Free(void* ptr); // slot 12
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

template <class T> class ArrayLH
{
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return Data[i]; }
    void RemoveAt(UPInt index)
    {
        if (Size == 1)
        {
            if ((Capacity & ~(UPInt)1) > 0)
            {
                if (Data)
                {
                    Scaleform_Memory_pGlobalHeap->Free(Data);
                    Data = 0;
                }
                Capacity = 0;
            }
            Size = 0;
        }
        else
        {
            memmove(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(T));
            --Size;
        }
    }
    T* Data;          // +0x00
    UPInt Size;       // +0x08
    UPInt Capacity;   // +0x10
};

namespace GFx {
class EventId;
class DisplayObject;
namespace AS3 {
namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    bool Dispatch(const EventId& evtId, DisplayObject* pdispObj);
};
} namespace fl_sensors {
class Accelerometer : public fl_events::EventDispatcher
{
public:
    char pad00[0x58];
    int accelerometerId; // +0x58
};
} }

class MovieRoot
{
public:
    virtual void NotifyAccelerometerEvent(const EventId* id, int evtIdAcc);
    char pad008[0x478 - 0x8];
    ArrayLH<Instances::fl_sensors::Accelerometer*>* pAccelerometers; // +0x478
};

void MovieRoot::NotifyAccelerometerEvent(const EventId* id, int evtIdAcc)
{
    if (pAccelerometers)
    {
        for (SPInt i = (SPInt)pAccelerometers->GetSize() - 1; i >= 0; --i)
        {
            Instances::fl_sensors::Accelerometer* acc = (*pAccelerometers)[i];
            if (!acc)
            {
                pAccelerometers->RemoveAt(i);
            }
            else if (acc->accelerometerId == evtIdAcc)
            {
                acc->Dispatch(*id, 0);
                break;
            }
        }
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyAccelerometerEvent

// @f4 0x1420b9730  Scaleform/gfx/as3/as3_avmtextfield.cpp:241
namespace ns_Scaleform_GFx_AS3_AvmTextField_NotifyChanged {
typedef uint64_t code_t(...);


void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
uint64_t Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(uint64_t, uint64_t);
uint64_t
Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(int64_t a1,uint64_t a2,uint64_t a3,uint8_t a4,
             uint8_t a5);
uint8_t Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events(uint64_t a1,int64_t a2,uint64_t a3);
uint64_t Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_WillTrigger(int64_t a1,int64_t *a2,char a3);

void Scaleform_GFx_AS3_AvmTextField_NotifyChanged(int64_t self)
{
  char c1;
  uint64_t u2;
  int64_t l3;
  uint64_t h8;

  u2 = *(uint64_t *)(self + -0x38);
  l3 = *(int64_t *)(*(int64_t *)(self + -0x30) + 0x20) + 0x358;
  if (u2 == 0) {
    u2 = *(uint64_t *)(self + -0x40);
  }
  if ((u2 & 1) != 0) {
    u2 = u2 - 1;
  }
  if (u2 != 0) {
    c1 = (char)(Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_WillTrigger(u2,(int64_t *)(l3),0));
    if ((c1 == '\0') && (c1 = (char)(Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_WillTrigger(u2,(int64_t *)(l3),1)), c1 == '\0')) {
      return;
    }
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(u2,(uint64_t)(&h8),l3,1,0);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(h8 + 0x50,u2);
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events(u2,h8,*(uint64_t *)(self + -0x30));
    uint64_t last = h8;
    if (((last != 0) && ((last & 1) == 0)) && ((*(uint32_t *)(last + 0x20) & 0x3fffff) != 0)) {
      *(uint32_t *)(last + 0x20) = *(uint32_t *)(last + 0x20) - 1;
      Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)last);
    }
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_NotifyChanged

// @f4 0x1420b9800  Scaleform/gfx/as3/as3_object.cpp:1737
struct UserDataHolder;
struct ASUserData;

struct UserDataHolder
{
    void* pMovieView; // +0x0
    ASUserData* pUserData; // +0x8
    void NotifyDestroy(void* apArg2);
};

struct ASUserData
{
    virtual void vf0();
    virtual void vf1(void*, void*);
};

void Scaleform_GFx_ASUserData_SetLastObjectValue(void*, int, int, int);

void UserDataHolder::NotifyDestroy(void* apArg2)
{
    if (pUserData != 0)
    {
        Scaleform_GFx_ASUserData_SetLastObjectValue(pUserData, 0, 0, 0);
        pUserData->vf1(pMovieView, apArg2);
        pUserData = 0;
    }
}

// @f4 0x1420b9850  Scaleform/gfx/gfx_asmovierootbase.h:127
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_NotifyGamePadAnalogEvent() {
}

// @f4 0x1420b9860  Scaleform/gfx/as3/as3_movieroot.cpp:1294
namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyGamePadAnalogEvent {
struct MovieRoot;
struct DisplayObject;

struct MovieRoot
{
    uint8_t pad0[0x158];
    DisplayObject* m158; // +0x158
};

struct DisplayObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
};


void Scaleform_GFx_AS3_MovieRoot_NotifyGamePadAnalogEvent(MovieRoot* apArg1)
{
    apArg1->m158->vf72();
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyGamePadAnalogEvent

// @f4 0x1420b9880  Scaleform/gfx/gfx_asmovierootbase.h:132
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_NotifyGeolocationEvent() {
}

// @f4 0x1420b9890  Scaleform/gfx/as3/as3_movieroot.cpp:2887
namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyGeolocationEvent {
#pragma warning(suppress: 4273)
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

// src: PC_PDB_2019 0x1420b9890
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void Free(void* ptr); // slot 12
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

template <class T> class ArrayLH
{
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return Data[i]; }
    void RemoveAt(UPInt index)
    {
        if (Size == 1)
        {
            if ((Capacity & ~(UPInt)1) > 0)
            {
                if (Data)
                {
                    Scaleform_Memory_pGlobalHeap->Free(Data);
                    Data = 0;
                }
                Capacity = 0;
            }
            Size = 0;
        }
        else
        {
            memmove(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(T));
            --Size;
        }
    }
    T* Data;          // +0x00
    UPInt Size;       // +0x08
    UPInt Capacity;   // +0x10
};

namespace GFx {
class EventId;
class DisplayObject;
namespace AS3 {
namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    bool Dispatch(const EventId& evtId, DisplayObject* pdispObj);
};
} namespace fl_sensors {
class Geolocation : public fl_events::EventDispatcher
{
public:
    char pad00[0x58];
    int geolocationId; // +0x58
};
} }

class MovieRoot
{
public:
    virtual void NotifyGeolocationEvent(const EventId* id, int evtIdGeo);
    char pad008[0x488 - 0x8];
    ArrayLH<Instances::fl_sensors::Geolocation*>* pGeolocations; // +0x488
};

void MovieRoot::NotifyGeolocationEvent(const EventId* id, int evtIdGeo)
{
    if (pGeolocations)
    {
        for (SPInt i = (SPInt)pGeolocations->GetSize() - 1; i >= 0; --i)
        {
            Instances::fl_sensors::Geolocation* geo = (*pGeolocations)[i];
            if (!geo)
            {
                pGeolocations->RemoveAt(i);
            }
            else if (geo->geolocationId == evtIdGeo)
            {
                geo->Dispatch(*id, 0);
                break;
            }
        }
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyGeolocationEvent

// @f4 0x1420b9970  Scaleform/gfx/as3/as3_movieroot.h:817
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_MovieRoot_NotifyMouseEvent() {
}

// @f4 0x1420b9980  Scaleform/gfx/as3/as3_gc.h:1390
namespace ns_Scaleform_GFx_AS3_WeakProxy_NotifyObjectDied {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void Scaleform_GFx_AS3_WeakProxy_NotifyObjectDied(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_WeakProxy_NotifyObjectDied

// @f4 0x1420b9990  Scaleform/gfx/as3/as3_movieroot.cpp:1286
namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyOnFocusChange {
namespace Scaleform {
class MemoryHeap;
class WeakPtrProxy;
class RefCountImplCore {
    int RefCount;
public:
    virtual ~RefCountImplCore();
};
class RefCountWeakSupportImpl : public RefCountImplCore {
    WeakPtrProxy* pWeakProxy;
};
template<class T, int Stat> class RefCountBaseWeakSupport : public RefCountWeakSupportImpl {};
template<class T> class Ptr {
    T* pObject;
public:
    T* GetPtr() const { return pObject; }
};
template<class T> class AutoPtr { T* pObject; bool Owner; };
template<class T> class WeakPtr;
template<class T, int Stat, class Policy> class ArrayLH;
struct ArrayDefaultPolicy;
template<class T> class IdentityHash;
template<class T, int Stat> struct AllocatorLH;
template<class K, class V, class H> struct HashNode {
    struct NodeHashF;
    struct NodeAltHashF;
    K First;
    V Second;
};
template<class N, class H> class HashsetNodeEntry;
template<class T, class H, class Alt, class Alloc, class Entry> class HashSetBase {
    struct TableType;
    TableType* pTable;
};
template<class T, class H, class Alt, class Alloc, class Entry>
class HashSet : public HashSetBase<T, H, Alt, Alloc, Entry> {};
template<class K, class V, class H, class Alloc, class Node = HashNode<K, V, H>,
    class Entry = HashsetNodeEntry<Node, typename Node::NodeHashF>,
    class Set = HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, Alloc, Entry> >
class Hash { Set Nodes; };
namespace Render { class TreeNode; }
namespace GFx {
class MovieImpl;
class ASSupport;
struct ASStringNode;
class ASConstString { ASStringNode* pNode; };
class ASString : public ASConstString {};
struct ASStringHashFunctor;
class InteractiveObject;
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
};
class ASMovieRootBase : public RefCountImplCore {
    MovieImpl* pMovieImpl;
    Ptr<ASSupport> pASSupport;
    unsigned char AVMVersion;
};
template<class T> class LogBase {
public:
    virtual ~LogBase();
};
class ResourceId { unsigned Id; };
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase> {
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned CreateFrame;
    union { InteractiveObject* pParent; DisplayObjectBase* pParentChar; };
    float LastHitTestX, LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
    GeomDataType* pGeomData;
    PerspectiveDataType* pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth, Flags;
    unsigned char BlendMode, AvmObjOffset;
protected:
    AvmDisplayObjBase* GetAvmObj() {
        // BindAvmObj stores the distance to the embedded AVM object in four-byte units.
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + sizeof(uint32_t) * AvmObjOffset);
    }
};
class DisplayObject : public DisplayObjectBase {};
class InteractiveObject : public DisplayObject {
public:
    AvmInteractiveObjBase* GetAvmIntObj() { return GetAvmObj()->ToAvmInteractiveObjBase(); }
};
class DisplayObjContainer : public InteractiveObject {};
class KeyboardState {
public:
    class IListener {
    public:
        virtual ~IListener();
    };
};
enum FocusMovedType : int;
struct ProcessFocusKeyInfo;
namespace AS3 {
class ASVM;
class MemoryContextImpl;
class VMAppDomain;
class Object;
class Traits;
class WeakProxy;
struct ThunkInfo;
class Value {
    unsigned flags;
    WeakProxy* weakProxy;
    struct VU {
        union { Object* object; const ThunkInfo* thunk; unsigned index; } first;
        union { Object* receiver; const Traits* traits; } second;
    } value;
};
class FlashUI {
    unsigned state;
    bool needToCheckOpCode;
public:
    virtual ~FlashUI();
};
class EventChains {
    typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> Chain;
    Hash<int, AutoPtr<Chain>, IdentityHash<int>, AllocatorLH<int, 2> > chains;
};
class Stage : public DisplayObjContainer {};
namespace Instances { namespace fl_display { class DisplayObject; }}
template<class T> class SPtr { T* pointer; };
class AvmDisplayObj : public AvmDisplayObjBase {
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {};
inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* object)
{
    return object ? static_cast<AvmInteractiveObj*>(object->GetAvmIntObj()) : 0;
}

class MovieRoot : public ASMovieRootBase, public FlashUI, public KeyboardState::IListener {
    struct ActionEntry;
    class ActionQueueType {
        struct Level { ActionEntry* first; ActionEntry* insertAfter; ActionEntry* last; };
        Level levels[7];
        unsigned modificationCount;
        ActionEntry* freeList;
        unsigned freeEntries;
        MemoryHeap* pHeap;
    };
    Ptr<MemoryContextImpl> pMemContext;
    AutoPtr<ASVM> pAVM;
    Value externalInterfaceRetVal;
    unsigned lastCollectionFrame, collectionCount;
    Hash<ASString, Value, ASStringHashFunctor, AllocatorLH<ASString, 324> >* invokeAliases;
    ActionQueueType actionQueue;
    EventChains eventChains;
    Ptr<Stage> pStage;
public:
    virtual bool NotifyOnFocusChange(InteractiveObject* from, InteractiveObject* to,
        unsigned controller, FocusMovedType moved, ProcessFocusKeyInfo* keyInfo);
};

// Dispatches the cancellable keyFocusChange or mouseFocusChange event on the old target.
extern "C" bool Scaleform_GFx_AS3_AvmInteractiveObj_OnFocusChange(AvmInteractiveObj*, InteractiveObject*, unsigned, FocusMovedType, ProcessFocusKeyInfo*);

// src: PC_PDB_2019 0x1420b9990
bool MovieRoot::NotifyOnFocusChange(InteractiveObject* curFocused, InteractiveObject* toBeFocused,
    unsigned controllerIdx, FocusMovedType fmt, ProcessFocusKeyInfo* pfocusKeyInfo)
{
    AvmInteractiveObj* target = curFocused ? ToAvmInteractiveObj(curFocused) : ToAvmInteractiveObj(pStage.GetPtr());
    return Scaleform_GFx_AS3_AvmInteractiveObj_OnFocusChange(target, toBeFocused, controllerIdx, fmt, pfocusKeyInfo);
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyOnFocusChange

// @f4 0x1420b9a00  Scaleform/gfx/as3/as3_movieroot.cpp:462
namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyOnResize {
struct MovieRoot;

struct MovieRoot
{
    uint8_t pad0[0x150];
    unsigned char m150; // +0x150
};

void Scaleform_GFx_AS3_EventChains_QueueEvents(void*, int);

void Scaleform_GFx_AS3_MovieRoot_NotifyOnResize(MovieRoot* apArg1)
{
    Scaleform_GFx_AS3_EventChains_QueueEvents(&apArg1->m150, 0x1000014);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyOnResize

// @f4 0x1420b9a20  Scaleform/gfx/as3/as3_movieroot.cpp:1300
namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyQueueSetFocus {
struct MovieRoot;

struct MovieRoot
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_GFx_MovieImpl_TransferFocus(void*);

void Scaleform_GFx_AS3_MovieRoot_NotifyQueueSetFocus(MovieRoot* apArg1)
{
    Scaleform_GFx_MovieImpl_TransferFocus(apArg1->m10);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_NotifyQueueSetFocus

// @f4 0x1420b9a30  Scaleform/gfx/gfx_asmovierootbase.h:129
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_NotifyStatusEvent() {
}

// @f4 0x1420b9c20  Scaleform/gfx/as3/as3_movieroot.cpp:1306
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_MovieRoot_NotifyTransferFocus() {
}

// @f4 0x1420b9c30  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:226
namespace ns_Scaleform_GFx_Value_ObjectInterface_ObjectAddRef {
struct Value
{
    uint64_t unk00;
    uint32_t type;
    uint32_t unk0c;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t counter18;
    uint32_t unk1c;
    uint32_t flags20;
    uint32_t unk24;
};

void Scaleform_RefCountImpl_AddRef(Object* parent, Value* source, Object* object);

void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* unused, Value* val, Object* pobj)
{
    int type = val->type & 0x8f;

    switch (type)
    {
    case 6:
        ++pobj->counter18;
        break;
    case 7:
        return Scaleform_RefCountImpl_AddRef((Object*)((char*)pobj - 0x18), val, pobj);
    case 8:
    case 9:
    case 10:
        pobj->flags20 = (pobj->flags20 + 1) & 0x8fbfffffu;
        break;
    case 11:
        pobj = (Object*)((uintptr_t)pobj & ~(uintptr_t)2);
        pobj->flags20 = (pobj->flags20 + 1) & 0x8fbfffffu;
        break;
    default:
        break;
    }
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_ObjectAddRef

// @f4 0x1420b9c80  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:267
namespace ns_Scaleform_GFx_Value_ObjectInterface_ObjectRelease {
// void Scaleform::GFx::Value::ObjectInterface::ObjectRelease(Scaleform::GFx::Value* val, void* pobj)
// src: PC_PDB_2019 0x1420b9c80
namespace Scaleform {

class RefCountVImpl
{
public:
    void Scaleform_RefCountImpl_Release(); // RefCountVImpl::Release
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

namespace AS3 {
template <int Stat> class RefCountBaseGC
{
private:
    void ReleaseInternal() const;
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    char pad[0x20];
    mutable unsigned int RefCount;
};
}

class Value
{
public:
    enum ValueType
    {
        VT_String = 6, VT_StringW = 7, VT_Object = 8, VT_Array = 9, VT_DisplayObject = 10, VT_Closure = 11,
        VT_TypeMask = 0x8F
    };
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* val, void* pobj);
    };
    void* pObjectInterface;
    unsigned int Type;
    ValueType GetType() const { return ValueType(Type & VT_TypeMask); }
};

// src: PC_PDB_2019 0x1420b9c80
void Value::ObjectInterface::ObjectRelease(Value* val, void* pobj)
{
    switch (val->GetType())
    {
    case VT_String:
        ((ASStringNode*)pobj)->Release();
        break;
    case VT_StringW:
        ((RefCountVImpl*)((char*)pobj - 0x18))->Scaleform_RefCountImpl_Release();
        break;
    case VT_Closure:
        pobj = (void*)((unsigned __int64)pobj & ~(unsigned __int64)2);
        // fall through
    case VT_Object:
    case VT_Array:
    case VT_DisplayObject:
        ((AS3::RefCountBaseGC<328>*)pobj)->Release();
        break;
    default:
        break;
    }
}

}}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_ObjectRelease

// @f4 0x1420b9ce0  Scaleform/gfx/gfx_asmovierootbase.h:142
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_OnAccelerometerEvent() {
}

// @f4 0x1420b9fd0  Scaleform/gfx/gfx_asmovierootbase.h:140
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_OnAppLifecycleEvent() {
}

// @f4 0x1420b9fe0  Scaleform/gfx/as3/as3_avmbutton.cpp:145
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmButton_OnButtonKeyEvent()
{
    return true;
}

// @f4 0x1420b9ff0  Scaleform/gfx/as3/as3_avmtextfield.cpp:197
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnCharEvent {
namespace Scaleform { namespace GFx {
class TextField {
public:
    intptr_t GetCaretIndex() const;
};
class AvmTextFieldBase {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual bool OnCharEvent(wchar_t wcharCode, unsigned controllerIdx);
    virtual bool InsertChars(uintptr_t pos, uintptr_t len, const wchar_t* pstr, unsigned controllerIdx);
};
namespace AS3 {
class AvmInteractiveObj {
public:
    virtual ~AvmInteractiveObj();
    uint64_t unk08;
    uint64_t unk10;
    TextField* pDispObj;   // 18
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};
class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase {
public:
    TextField* GetTextField() const { return pDispObj; }
    virtual bool OnCharEvent(wchar_t wcharCode, unsigned controllerIdx);
};
}
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1420b9ff0
bool AS3::AvmTextField::OnCharEvent(wchar_t wcharCode, unsigned controllerIdx) {
    return InsertChars(GetTextField()->GetCaretIndex(), 1, &wcharCode, controllerIdx);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnCharEvent

// @f4 0x1420ba050  Scaleform/gfx/GFx_InteractiveObject.h:281
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_InteractiveObject_OnCharEvent()
{
    return false;
}

// @f4 0x1420ba060  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:493
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_OnDetachFromTimeline {
struct DisplayObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
    uint32_t unk24;
};

struct AvmDisplayObj
{
    uint64_t unk00;
    DisplayObject* ptr;
    DisplayObject* cached;
    void OnDetachFromTimeline();
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(DisplayObject* object);

void AvmDisplayObj::OnDetachFromTimeline()
{
    uintptr_t cached = (uintptr_t)this->cached;
    if (cached == 0)
        cached = (uintptr_t)this->ptr;

    if (cached & 1)
        --cached;
    this->cached = (DisplayObject*)cached;

    DisplayObject* ptr = this->ptr;
    if (ptr == 0)
        return;

    uintptr_t raw = (uintptr_t)ptr;
    if (raw & 1)
    {
        this->ptr = (DisplayObject*)(raw - 1);
    }
    else
    {
        uint32_t flags = ptr->flags;
        if ((flags & 0x3fffff) != 0)
        {
            ptr->flags = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ptr);
        }
    }
    this->ptr = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_OnDetachFromTimeline

// @f4 0x1420ba0d0  Scaleform/gfx/gfx_asmovierootbase.h:139
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_OnDeviceOrientationChanged() {
}

// @f4 0x1420ba330  Scaleform/gfx/as3/as3_avmtextfield.cpp:300
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmTextField_OnEditorRemovingText()
{
    return true;
}

// @f4 0x1420ba340  Scaleform/gfx/as3/as3_avmbutton.h:58
void Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent();

void Scaleform_GFx_AS3_AvmButton_OnEvent(void)
{
    Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent();
    return;
}

// @f4 0x1420ba360  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:449
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_OnEvent {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct WeakProxy {
  unsigned count;
  void release();
};
struct ASStringNode {
  char links[24];
  unsigned count;
};
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *);
struct GCObject {
  void release() {
    if (count & 0x3fffff) {
      --count;
      Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
  }
  char state[32];
  unsigned count;
};
struct Value;
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value *);
struct MemoryHeap;
struct HeapOps {
  void *operations[12];
  void (*Free)(MemoryHeap *, void *);
};
struct MemoryHeap {
  HeapOps *ops;
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
inline void WeakProxy::release() {
  if (!--count)
    Scaleform_Memory_pGlobalHeap->ops->Free(Scaleform_Memory_pGlobalHeap, this);
}
struct Value {
  unsigned flags;
  WeakProxy *weak;
  union {
    GCObject *object;
    ASStringNode *text;
  };
  GCObject *closure;
  void resetWeakFields() {
    weak = 0;
    object = 0;
    closure = 0;
    flags &= ~0x21fu;
  }
  enum Kind {
    Undefined,
    LastPrimitive = 9,
    String = 10,
    LastObject = 15,
    LastClosure = 17
  };
};
struct MovieRoot;
struct DisplayObject {
  void addRef() { ++refCount; }
  void *vtable;
  int refCount;
  char displayState[0x14];
  MovieRoot *root;
};
struct EventId {
  unsigned id, keyCode, asciiCode;
  unsigned char wcharCode;
  unsigned char keyStorage[3];
  unsigned char keyboardIndex, mouseIndex, button, rollover;
  EventId &operator=(const EventId &s) {
    id = s.id;
    keyCode = s.keyCode;
    asciiCode = s.asciiCode;
    wcharCode = s.wcharCode;
    keyboardIndex = s.keyboardIndex;
    mouseIndex = s.mouseIndex;
    button = s.button;
    rollover = s.rollover;
    return *this;
  }
};
extern void Scaleform_RefCountNTSImpl_Release(void *);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *);
extern void Scaleform_RefCountImpl_Release(void *);
struct ActionEntry {
  ActionEntry *next;
  int type;
  DisplayObject *target;
  GCObject *action;
  EventId event;
  Value function;
  void *callback, *notification;
  void setEvent(const EventId &id) {
    event = id;
    void *&function = callback;
    function = 0;
  }
};
extern ActionEntry *Scaleform_GFx_AS3_MovieRoot_InsertEmptyAction(MovieRoot *, int);
struct EventHandler {
  void *vtable, *listener, *eventTarget;
  DisplayObject *display;
  char handlerState[0x10];
  unsigned char flags;
  bool hasHandlers() const { return eventTarget || listener; }

  bool Scaleform_GFx_AS3_AvmDisplayObj_OnEvent(const EventId &);
};
bool EventHandler::Scaleform_GFx_AS3_AvmDisplayObj_OnEvent(const EventId &id) {

  switch (id.id) {
  case 0x1000015:
  case 0x1000016:
    if (hasHandlers()) {
      DisplayObject *object = display;
      ActionEntry *entry = Scaleform_GFx_AS3_MovieRoot_InsertEmptyAction(display->root, 3);

      entry->type = 1;
      if (object)
        object->addRef();
      if (entry->target)
        Scaleform_RefCountNTSImpl_Release(entry->target);
      entry->target = object;
      entry->setEvent(id);
      if (entry->action) {
        if (size_t(entry->action) & 1)
          entry->action =
              reinterpret_cast<GCObject *>(size_t(entry->action) - 1);
        else
          entry->action->release();
        entry->action = 0;
      }
      {
        Value &value = entry->function;
        unsigned flags = value.flags;
        if (static_cast<Value::Kind>(flags & 31) > Value::LastPrimitive) {
          if (static_cast<unsigned char>(flags >> 9) & 1) {
            value.weak->release();
            value.resetWeakFields();
          } else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
        value.flags &= ~31u;
      }
      if (entry->notification)
        Scaleform_RefCountImpl_Release(entry->notification);
      entry->notification = 0;
    }
    break;
  case 0x1000013:
    if (hasHandlers()) {
      DisplayObject *object = display;
      ActionEntry *entry = Scaleform_GFx_AS3_MovieRoot_InsertEmptyAction(display->root, 5);

      entry->type = 1;
      if (object)
        object->addRef();
      if (entry->target)
        Scaleform_RefCountNTSImpl_Release(entry->target);
      entry->target = object;
      entry->setEvent(id);
      if (entry->action) {
        if (size_t(entry->action) & 1)
          entry->action =
              reinterpret_cast<GCObject *>(size_t(entry->action) - 1);
        else
          entry->action->release();
        entry->action = 0;
      }
      {
        Value &value = entry->function;
        unsigned flags = value.flags;
        if (static_cast<Value::Kind>(flags & 31) > Value::LastPrimitive) {
          if (static_cast<unsigned char>(flags >> 9) & 1) {
            value.weak->release();
            value.resetWeakFields();
          } else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
        value.flags &= ~31u;
      }
      if (entry->notification)
        Scaleform_RefCountImpl_Release(entry->notification);
      entry->notification = 0;
    }
    break;
  case 2:
    if (hasHandlers() && (flags & 2)) {
      DisplayObject *object = display;
      ActionEntry *entry = Scaleform_GFx_AS3_MovieRoot_InsertEmptyAction(display->root, 2);

      entry->type = 1;
      if (object)
        object->addRef();
      if (entry->target)
        Scaleform_RefCountNTSImpl_Release(entry->target);
      entry->target = object;
      entry->setEvent(id);
      if (entry->action) {
        if (size_t(entry->action) & 1)
          entry->action =
              reinterpret_cast<GCObject *>(size_t(entry->action) - 1);
        else
          entry->action->release();
        entry->action = 0;
      }
      {
        Value &value = entry->function;
        unsigned flags = value.flags;
        if (static_cast<Value::Kind>(flags & 31) > Value::LastPrimitive) {
          if (static_cast<unsigned char>(flags >> 9) & 1) {
            value.weak->release();
            value.resetWeakFields();
          } else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
        value.flags &= ~31u;
      }
      if (entry->notification)
        Scaleform_RefCountImpl_Release(entry->notification);
      entry->notification = 0;
    }
    flags |= 2;
    break;
  default:
    return false;
  }
  return true;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_OnEvent

// @f4 0x1420ba630  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:93
void Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent();

void Scaleform_GFx_AS3_AvmDisplayObjContainer_OnEvent(void)
{
    Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent();
    return;
}

// @f4 0x1420ba650  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:51
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;
typedef unsigned char UByte;

class MemoryHeap
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    volatile int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    C* pObject;
};

namespace GFx {

class KeyModifiers
{
public:
    UByte States;
};

class EventId
{
public:
    enum IdCode
    {
        Event_MouseMove = 0x8,
        Event_MouseDown = 0x10,
        Event_MouseUp = 0x20,
        Event_KeyDown = 0x2000,
        Event_KeyUp = 0x4000,
        Event_Rollover = 0x100000a,
        Event_Rollout = 0x100000e,
        Event_TextInput = 0x1000014
    };

    EventId& operator=(const EventId& other)
    {
        Id = other.Id;
        WcharCode = other.WcharCode;
        KeyCode = other.KeyCode;
        AsciiCode = other.AsciiCode;
        RollOverCnt = other.RollOverCnt;
        ControllerIndex = other.ControllerIndex;
        KeysState = other.KeysState;
        MouseWheelDelta = other.MouseWheelDelta;
        return *this;
    }

    UInt32 Id;
    UInt32 WcharCode;
    UInt32 KeyCode;
    union
    {
        UByte AsciiCode;
        UByte ButtonId;
        unsigned int TouchID;
    };
    UByte RollOverCnt;
    union
    {
        char ControllerIndex;
        char MouseIndex;
        char KeyboardIndex;
    };
    KeyModifiers KeysState;
    char MouseWheelDelta;
};

class ASMovieRootBase
{
};

class DisplayObject : public RefCountNTSImpl
{
public:
    void* pRenderNode;
    void* pDisplayCallback;
    ASMovieRootBase* pASRoot;
};

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual bool OnEvent(const EventId& id) = 0;
};

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

namespace AS3 {

class NotifyLoadInitC : public RefCountVImpl
{
};

template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    void* pRCCNext;
    void* pRCCPrev;
    void* pTraits;
    void* pVM;

protected:
    mutable UInt32 RefCount;
};

template <class T>
class SPtr
{
public:
    T* GetPtr() const
    {
        if ((UPInt)pObject & 1)
            return (T*)((UPInt)pObject - 1);
        return pObject;
    }

    SPtr& operator=(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            if (pObject)
            {
                if ((UPInt)pObject & 1)
                    pObject = (T*)((UPInt)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = p;
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }

    T* pObject;
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kThunkFunction = 9,
        kKindMask = 0x1f
    };

    struct WeakProxy
    {
        void Release()
        {
            if (--RefCount == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }

        int RefCount;
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((UByte)(Flags >> 9) & 1) != 0; }

    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
            {
                Bonus.pWeakProxy->Release();
                Flags &= ~(0x200 | kKindMask);
                Bonus.pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
            {
                ReleaseInternal();
            }
        }
    }

    __forceinline void SetUndefined()
    {
        Release();
        Flags &= ~kKindMask;
    }

private:
    void ReleaseInternal();

    UInt32 Flags;
    union
    {
        WeakProxy* pWeakProxy;
    } Bonus;
    union
    {
        struct
        {
            void* _1;
            void* _2;
        } VS;
    } value;
};

namespace Instances {
namespace fl_events {
class EventDispatcher : public RefCountBaseGC<328>
{
public:
    bool Dispatch(const EventId& evtId, GFx::DisplayObject* target);
};
}
namespace fl_display {
class DisplayObject : public fl_events::EventDispatcher
{
};
}
}

typedef void (*CFunctionType)();

class MovieRoot : public ASMovieRootBase
{
public:
    enum ActionLevel
    {
        AL_Highest,
        AL_High,
        AL_Frame,
        AL_EnterFrame,
        AL_Manual
    };

    struct ActionEntry
    {
        enum EntryType
        {
            Entry_None,
            Entry_Event
        };

        __forceinline void SetAction(DisplayObject* pchar, const EventId& id)
        {
            Type = Entry_Event;
            pCharacter = pchar;
            mEventId = id;
            CFunction = 0;
            pAS3Obj = 0;
            Function.SetUndefined();
            pNLoadInitCL = 0;
        }

        ActionEntry* pNextEntry;
        EntryType Type;
        Ptr<DisplayObject> pCharacter;
        SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
        EventId mEventId;
        Value Function;
        CFunctionType CFunction;
        Ptr<NotifyLoadInitC> pNLoadInitCL;
    };

    ActionEntry* InsertEmptyAction(ActionLevel lvl);
};

class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    virtual bool OnEvent(const EventId& id);
    bool Scaleform_GFx_AS3_AvmDisplayObj_OnEvent(const EventId& id);

    MovieRoot* GetAS3Root() const { return static_cast<MovieRoot*>(pDispObj->pASRoot); }
    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr; }
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        UPInt obj = (UPInt)(pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject);
        if (obj & 1)
            --obj;
        return (Instances::fl_display::DisplayObject*)obj;
    }

protected:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    DisplayObject* pDispObj;
    const char* pClassName;
    void* AppDomain;
    UByte Flags;
};

class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    virtual bool OnEvent(const EventId& id);

    UByte MouseOverCnt;
    UByte Flags;
};

// src: PC_PDB_2019 0x1420ba650
bool AvmInteractiveObj::OnEvent(const EventId& id)
{
    switch (id.Id)
    {
    case EventId::Event_TextInput:
    {
        DisplayObject* pdispObj = pDispObj;
        MovieRoot::ActionEntry* pe = GetAS3Root()->InsertEmptyAction(MovieRoot::AL_Manual);
        pe->SetAction(pdispObj, id);
        return true;
    }

    case EventId::Event_MouseMove:
    case EventId::Event_MouseDown:
    case EventId::Event_MouseUp:
    case EventId::Event_KeyDown:
    case EventId::Event_KeyUp:
    case 0x100000b:
    case 0x100000c:
    case 0x100000d:
    case EventId::Event_Rollover:
    case EventId::Event_Rollout:
        if (HasAS3Obj())
        {
            DisplayObject* pdispObj = pDispObj;
            GetAS3Obj()->Dispatch(id, pdispObj);
        }
        return true;

    default:
        return Scaleform_GFx_AS3_AvmDisplayObj_OnEvent(id);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent

// @f4 0x1420ba810  Scaleform/gfx/as3/as3_avmsprite.cpp:515
namespace ns_Scaleform_GFx_AS3_AvmSprite_OnEvent {
// src: PDB 1.10.155 (function name, parameter name and the local e)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct)
struct AllocInfo;

// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo*) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Alloc, AllocInHeap, Free)
class Memory
{
public:
    static void* Alloc(size_t size, size_t alignment) { return Scaleform_Memory_pGlobalHeap->Alloc(size, alignment, 0); }
    static void* AllocInHeap(MemoryHeap* heap, size_t size, size_t alignment) { return heap->Alloc(size, alignment, 0); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
template <class Owned>
class AutoPtr
{
public:
    Owned* GetPtr() const { return pObject; }

private:
    Owned* pObject;
    bool Owner;
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments,
// operator->, the conversion to a pointer, GetPtr)
template <class Held>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(Held* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    const Ptr& operator=(Held* psrc)
    {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }

    Held* operator->() const { return pObject; }
    operator Held*() const { return pObject; }
    Held* GetPtr() const { return pObject; }

protected:
    Held* pObject;
};

class String;

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class, member States, the constructor from a byte, IsShiftPressed); the shift bit is
// 1 (a literal, the PDB lacks the enumerator)
class KeyModifiers
{
public:
    KeyModifiers() : States(0) {}
    // the initialized bit is 0x80 (a literal, the PDB lacks the enumerator)
    KeyModifiers(unsigned char st) : States(static_cast<unsigned char>(st | 0x80)) {}

    bool IsShiftPressed() const { return (States & 1) != 0; }

    unsigned char States;
};

// src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const;
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;

public:
    virtual ~RefCountWeakSupportImpl();
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

namespace GFx
{
class ASStringManager;
class ASString;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);
    ASStringNode* CreateStringNode(const char* pstr, size_t length);
    inline ASString CreateConstString(const char* pstr);
    inline ASString CreateString(const char* pstr, size_t length);

    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};

class ASString;

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
    unsigned int GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return GetSize() == 0; }
    char operator[](unsigned int index) const { return pNode->pData[index]; }
    bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }

    ASStringNode* SubstringNode(int start, int end) const;
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};

// the manager's creators, once the string class is complete
// src: PC_PDB_2019 0x14208a080 (function name)
inline ASString ASStringManager::CreateConstString(const char* pstr)
{
    return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
}

// src: PDB 1.10.155 (CreateString and its parameters)
inline ASString ASStringManager::CreateString(const char* pstr, size_t length)
{
    return ASString(CreateStringNode(pstr, length));
}

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
// GetBuiltin)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

    // a built-in node holder read as the string it holds
    const ASString& GetBuiltin(Builtin type) const
    {
        return (const ASString&)GetBuiltinNodeHolder(type);
    }

    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

class MovieImpl;

// src: PDB 1.10.155 (class, base, member pMovieImpl, the first five slots, slot 60 GetStringManager, CheckAvm,
// GetMovieImpl); the members after pMovieImpl are one gap; the library forces GetMovieImpl inline; the slots
// this function does not call are named by their vtable offsets
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl*);
    virtual void AdvanceFrame(bool) = 0;
    virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
    virtual bool CheckAvm() = 0;
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual ASStringManager* GetStringManager() const = 0;

    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

protected:
    MovieImpl* pMovieImpl;
    unsigned char unknown018[0x10];
};

class TimelineDef;

// src: PDB 1.10.155 (class, members CurButtonsState and PrevButtonsState, GetButtonsState,
// GetPrevButtonsState); the members before them are one gap
class MouseState
{
public:
    unsigned int GetButtonsState() const { return CurButtonsState; }
    unsigned int GetPrevButtonsState() const { return PrevButtonsState; }

    unsigned char unknown000[0x30];
    unsigned int CurButtonsState;
    unsigned int PrevButtonsState;
    unsigned char unknown038[0x18];
};

// src: PDB 1.10.155 (class, member pASMovieRoot, GetStringManager, member mMouseState, GetMouseState);
// the members before pASMovieRoot and between it and the mouse states are gaps; with more mice than the
// one supported (a literal, the PDB lacks the enumerator) there is no state
class MovieImpl
{
public:
    ASStringManager* GetStringManager() { return pASMovieRoot->GetStringManager(); }

    MouseState* GetMouseState(unsigned int mouseIndex)
    {
        if (mouseIndex >= 1)
            return 0;
        return &mMouseState[mouseIndex];
    }

private:
    unsigned char unknown000[0x18];
    ASMovieRootBase* pASMovieRoot;
    unsigned char unknown020[0x21b0];
    MouseState mMouseState[1];
};

class InteractiveObject;
class AvmDisplayObjBase;
class EventId;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;

// src: PDB 1.10.155 (class template, slot 0)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (enumeration and its enumerators)
enum FocusMovedType
{
    GFx_FocusMovedByKeyboard = 2
};

// src: PDB 1.10.155 (struct, members PrevKeyCode, KeyCode, KeyboardIndex, KeysState, ManualFocus,
// InclFocusEnabled and Initialized); the members before them are one gap
struct ProcessFocusKeyInfo
{
    unsigned char unknown000[0x30];
    unsigned long PrevKeyCode;
    unsigned long KeyCode;
    unsigned char KeyboardIndex;
    unsigned char KeysState;
    bool ManualFocus;
    bool InclFocusEnabled;
    bool Initialized;
    unsigned char unknown03d[3];
};

// src: PDB 1.10.155 (class, enumerators IdCode, members Id, WcharCode, KeyCode, TouchID, RollOverCnt,
// ControllerIndex, KeysState and MouseWheelDelta, the constructors and the assignment)
class EventId
{
public:
    enum IdCode
    {
        Event_MouseDown = 0x10,
        Event_MouseUp = 0x20,
        Event_Press = 0x400,
        Event_Release = 0x800,
        Event_ReleaseOutside = 0x1000,
        Event_RollOver = 0x2000,
        Event_RollOut = 0x4000,
        Event_DragOver = 0x8000,
        Event_DragOut = 0x10000,
        Event_Click = 0x100000c,
        Event_Removed = 0x1000010
    };

    EventId() : Id(0), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0) { ControllerIndex = -1; }
    EventId(unsigned long id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }

    EventId& operator=(const EventId& o)
    {
        Id = o.Id;
        WcharCode = o.WcharCode;
        KeyCode = o.KeyCode;
        AsciiCode = o.AsciiCode;
        RollOverCnt = o.RollOverCnt;
        ControllerIndex = o.ControllerIndex;
        KeysState = o.KeysState;
        MouseWheelDelta = o.MouseWheelDelta;
        return *this;
    }

    unsigned long Id;
    unsigned long WcharCode;
    unsigned long KeyCode;
    union
    {
        unsigned char AsciiCode;
        unsigned int TouchID;
    };
    unsigned char RollOverCnt;
    union
    {
        char ControllerIndex;
        char MouseIndex;
    };
    KeyModifiers KeysState;
    char MouseWheelDelta;
};

// src: PDB 1.10.155 (class, bases, members pASRoot, pParent and Flags, the interactive-object flag mask, the slot
// GetVisible, GetParent, GetASMovieRoot, IsInteractiveObject); the other members are gaps
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
protected:
    enum FlagMasks
    {
        Mask_InteractiveObject = 0x80
    };

public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknownVirtual040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual bool GetVisible() const;
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();

    InteractiveObject* GetParent() const { return pParent; }

    bool IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }

    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
    void SetDepth(int d) { Depth = d; }

    // the Avm object sits AvmObjOffset 32-bit words into the display object
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
    }

protected:
    ASMovieRootBase* pASRoot;
    unsigned char unknown028[4];
    int Depth;
    unsigned char unknown030[8];
    InteractiveObject* pParent;
    unsigned char unknown040[0x2a];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
};

// src: PDB 1.10.155 (class, base, its slots, GetMovieImpl); the members are one gap
class DisplayObject : public DisplayObjectBase
{
public:
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();

    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    unsigned char unknown070[0x20];
};

// src: PDB 1.10.155 (class, member Flags, HasSpecialFrames, HasFrame_up, HasFrame_down and HasFrame_over);
// the members before Flags and after it are gaps; the frame bits are the literals 1, 2 and 4, the PDB lacks
// the enumerators
class SpriteDef
{
public:
    bool HasSpecialFrames() const { return (Flags & 7) != 0; }
    bool HasFrame_up() const { return (Flags & 1) != 0; }
    bool HasFrame_down() const { return (Flags & 2) != 0; }
    bool HasFrame_over() const { return (Flags & 4) != 0; }

    unsigned char unknown000[0x58];
    unsigned char Flags;
    unsigned char unknown059[7];
};

// src: PDB 1.10.155 (class, base, members pDef and Flags, GotoLabeledFrame, GetDef); the members between
// are gaps; the sprite flag is the literal 0x40, the PDB lacks the enumerator
class Sprite : public DisplayObject
{
public:
    bool GotoLabeledFrame(const char* label, int offset);

    TimelineDef* GetDef() const { return pDef.GetPtr(); }
    // the sprite-def flag is the literal 0x40, the PDB lacks the enumerator
    SpriteDef* GetSpriteDef() { return (Flags & 0x40) != 0 ? reinterpret_cast<SpriteDef*>(pDef.GetPtr()) : 0; }

    unsigned char unknown090[0x80];
    Ptr<TimelineDef> pDef;
    unsigned char unknown118[0x20];
    unsigned char Flags;
    unsigned char unknown139[7];
};

// src: PDB 1.10.155 (class, base, member Flags, slots, CheckAdvanceStatus, PropagateNoAdvanceGlobalFlag, the
// enumerators of the advance and play-list flags, their accessors, AddToOptimizedPlayList, ModifyOptimizedPlayList);
// the other members are gaps
class InteractiveObject : public DisplayObject
{
public:
    // src: PDB 1.10.155 (enumeration FocusEventType and its enumerators)
    enum FocusEventType
    {
        KillFocus = 0,
        SetFocus = 1
    };

    enum FlagMasks
    {
        Mask_NoAdvanceGlobal = 8,
        Mask_OptAdvList = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList = 0x400000,
        Mask_TrackAsMenu = 0x4000
    };

    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual int CheckAdvanceStatus(bool);
    virtual void PropagateNoAdvanceGlobalFlag();

    void SetNoAdvanceGlobalFlag(bool v = true) { (v) ? Flags |= Mask_NoAdvanceGlobal : Flags &= (~Mask_NoAdvanceGlobal); }
    bool IsNoAdvanceGlobalFlagSet() const { return (Flags & Mask_NoAdvanceGlobal) != 0; }
    bool IsTrackAsMenuFlagSet() const { return ((Flags >> 14) & 1) != 0; }

    bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
    void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
    bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }

    // the object enters or leaves the optimized play list as its advance status says
    void ModifyOptimizedPlayList()
    {
        switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
        {
        case 1:
            AddToOptimizedPlayList();
            break;
        case -1:
            MarkToRemoveFromOptimizedPlayList();
            break;
        }
    }

    void AddToOptimizedPlayList();

protected:
    unsigned char unknown090[0x28];
    unsigned long Flags;
    unsigned char unknown0bc[0x1c];
};

// src: PDB 1.10.155 (class, the first twelve slots)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
    virtual AvmButtonBase* ToAvmButttonBase() = 0;
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
    virtual const char* GetAbsolutePath(String*) const = 0;
    virtual bool HasEventHandler(const EventId&) const = 0;
    virtual bool OnEvent(const EventId&) = 0;
    virtual void OnEventLoad() = 0;
    virtual void OnEventUnload() = 0;
    virtual bool OnUnloading(bool) = 0;
};

// src: PDB 1.10.155 (class, base, virtual slots ActsAsButton to IsTabable); the slots this function does not
// call are named by their vtable offsets
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmDisplayObjContainerBase : public AvmDisplayObjBase
{
};

// src: PDB 1.10.155 (class, base)
class AvmSpriteBase : public AvmDisplayObjContainerBase
{
};

namespace AS3
{
class VMAppDomain;

template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;
class Value;

template <class Pointee>
class SPtr;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
// the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap; the access and friend lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a pointer,
// operator*, operator->, GetPtr, SetPtr, the destructor); a pointer with its low bit set holds no reference
template <class Pointee>
class SPtr
{
public:
    ~SPtr() { Release(); }

    SPtr& operator=(Pointee* newObject)
    {
        return SetPtr(newObject);
    }

    Pointee& operator*() const { return *pObject; }
    Pointee* operator->() const { return pObject; }
    operator Pointee*() const { return pObject; }
    Pointee* GetPtr() const { return pObject; }

    SPtr& SetPtr(Pointee* newPtr)
    {
        if (newPtr != pObject)
        {
            if (newPtr)
                newPtr->AddRef();
            Release();
            pObject = newPtr;
        }
        return *this;
    }

private:
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    mutable Pointee* pObject;
};

class Traits;

class Object;

namespace Instances
{
namespace fl
{
class Namespace;
}
}

// src: PDB 1.10.155 (class, base); the members are one gap
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x18];
};

// src: PDB 1.10.155 (enumeration and the enumerators of the event names this text uses)
enum BuiltinType
{
    AS3Builtin_added = 29,
    AS3Builtin_addedToStage = 30,
    AS3Builtin_removed = 0x1f,
    AS3Builtin_removedFromStage = 0x20
};

// src: PDB 1.10.155 (class, base)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

// src: PDB 1.10.155 (class, member HandleException, IsException); the members around it are gaps
class VM
{
public:
    bool IsException() const { return HandleException; }

    unsigned char unknown000[0xa8];
    bool HandleException;
    unsigned char unknown0a9[0x227];
};

// src: PDB 1.10.155 (class, base)
class Class : public Object
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public AS3::Object
{
};

// src: PDB 1.10.155 (class, base); the members are one gap
class Namespace : public AS3::GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}

namespace fl_display
{
class DisplayObject;
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
class Event : public fl::Object
{
public:
    ASString Type;
    SPtr<fl::Object> CurrentTarget;
    SPtr<fl::Object> Target;
    unsigned int Phase;
    bool Bubbles : 1;
    bool Cancelable : 1;
    bool DefaultPrevented : 1;
    bool PropagationStopped : 1;
    bool ImmPropagationStopped : 1;
    bool WasDispatched : 1;
    unsigned char unknown05d[3];

    bool IsDefaultPrevented() const { return DefaultPrevented; }
};

class FocusEvent;

// src: PDB 1.10.155 (class, base, CreateEventObject, Dispatch); the members are one gap
class EventDispatcher : public fl::Object
{
public:
    SPtr<Event> CreateEventObject(const ASString&, bool, bool);
    SPtr<FocusEvent> CreateFocusEventObject(const ASString& type, fl_display::DisplayObject* relatedObj,
                                            unsigned int controllerIdx, bool shiftKey = false,
                                            unsigned int keyCode = 0);

    bool Dispatch(Event*, GFx::DisplayObject*);
    bool HasEventHandler(const ASString& type, bool useCapture) const;
    bool Dispatch(const GFx::EventId& evtId, GFx::DisplayObject* dispObject);

    unsigned char unknown040[0x18];
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base); the members are one gap
class DisplayObject : public fl_events::EventDispatcher
{
public:
    unsigned char unknown058[0x18];
};

// src: PDB 1.10.155 (class, base)
class InteractiveObject : public DisplayObject
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, members ShiftKey, KeyCode and RelatedObj)
class FocusEvent : public Event
{
public:
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;
};
}
}

namespace Classes
{
namespace fl_events
{
// src: PDB 1.10.155 (class, base, CreateEventObject)
class EventDispatcher : public Class
{
public:
    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString&, bool, bool);
};
}
}

// src: PDB 1.10.155 (class, base, member EventDispatcherClass); the members around it are gaps
class ASVM : public VM
{
public:
    unsigned char unknown2d0[0xd8];
    SPtr<Class> EventDispatcherClass;
    unsigned char unknown3b0[0x18];
};

// src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr, GetAVM, CreateEventObject); the
// members between are gaps
class MovieRoot : public ASMovieRootBase
{
public:
    const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }

    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);

private:
    unsigned char unknown028[0x20];
    AutoPtr<ASVM> pAVM;
    unsigned char unknown058[0x108];
    StringManager BuiltinsMgr;
};

// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, the slots PropagateEvent and OnAdded, GetDispObj, GetAS3Root, GetAS3Obj, GetAVM, IsStageAccessible,
// SetAS3ObjCollectible); the slots before PropagateEvent are unnamed
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void PropagateEvent(const Instances::fl_events::Event&, bool = true);
    virtual void OnAdded(bool byTimeline);
    virtual bool OnUnloading(bool m);

    GFx::DisplayObject* GetDispObj() const { return pDispObj; }
    MovieRoot* GetAS3Root() const;

    // the script object of the display object; a pointer with its low bit set is read without it
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
    Instances::fl_display::DisplayObject* GetAS3ObjSafe() const { return GetAS3Obj(); }

    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr.GetPtr(); }

    ASVM* GetAVM();
    bool IsStageAccessible() const;

private:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;

private:
    // the script object is held strongly from now on
    void SetAS3ObjCollectible(Instances::fl_display::DisplayObject* p)
    {
        pAS3CollectiblePtr = p;
        pAS3RawPtr = 0;
    }
};

// src: PC_PDB_2019 0x1420a0940 (function name)
// @f4-second-body 0x1420a0940
MovieRoot* AvmDisplayObj::GetAS3Root() const
{
    return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
}

// src: PDB 1.10.155 (GetAS3Obj); the library defines it force-inlined after the class
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 bits;
        Instances::fl_display::DisplayObject* ptr;
    } holder;

    holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();

    if (holder.bits & 1)
        holder.bits -= 1;

    return holder.ptr;
}

// src: PDB 1.10.155 (class, bases, members MouseOverCnt and Flags, GetIntObj, GetMovieImpl, OnEvent)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }
    MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }

    virtual bool OnEvent(const EventId& id);

    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
};

// src: PDB 1.10.155 (class, bases, members InitActionsExecuted and Flags, GetSprite, GetSpriteDef,
// IsButtonMode, OnEvent)
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
{
public:
    Sprite* GetSprite() const { return static_cast<Sprite*>(pDispObj); }
    SpriteDef* GetSpriteDef() const { return GetSprite()->GetSpriteDef(); }
    bool IsButtonMode() const { return (Flags & 1) != 0; }

    virtual bool OnEvent(const EventId& id);

    unsigned char unknown058[0x10];
    unsigned char Flags;
};

// src: PDB 1.10.155 (function name, parameter name and the local e)
// written after the Scaleform GFx 4.3 source
// In button mode a sprite with special frames goes to its up, down or over frame for the button events
// (a roll-over follows the menu tracking and the previous button state), a press also simulates a click
// on the script object, and every other event goes to the interactive object's handler
bool AvmSprite::OnEvent(const EventId& id)
{
    if (IsButtonMode())
    {
        SpriteDef* sp = GetSpriteDef();

        if (sp && sp->HasSpecialFrames())
        {
            switch (id.Id)
            {
            case EventId::Event_MouseUp:
            case EventId::Event_Release:
                if (sp->HasFrame_over())
                    GetSprite()->GotoLabeledFrame("_over", 0);
                break;

            case EventId::Event_RollOver:
                if (sp->HasFrame_over())
                {
                    MouseState& ms = *GetMovieImpl()->GetMouseState(id.MouseIndex);

                    if (GetIntObj()->IsTrackAsMenuFlagSet() && (ms.GetPrevButtonsState() & 1) != 0)
                        GetSprite()->GotoLabeledFrame("_down", 0);
                    else if ((ms.GetButtonsState() & 1) == 0)
                        GetSprite()->GotoLabeledFrame("_over", 0);
                }
                break;

            case EventId::Event_DragOut:
                if (GetIntObj()->IsTrackAsMenuFlagSet())
                {
                    if (sp->HasFrame_up())
                        GetSprite()->GotoLabeledFrame("_up", 0);
                }
                else if (sp->HasFrame_over())
                    GetSprite()->GotoLabeledFrame("_over", 0);
                break;

            case EventId::Event_MouseDown:
            case EventId::Event_DragOver:
                if (sp->HasFrame_down())
                    GetSprite()->GotoLabeledFrame("_down", 0);
                break;

            case EventId::Event_RollOut:
            case EventId::Event_ReleaseOutside:
                if (sp->HasFrame_up())
                    GetSprite()->GotoLabeledFrame("_up", 0);
                break;

            default:
                break;
            }
        }

        if (id.Id == EventId::Event_Press)
        {
            if (HasAS3Obj())
            {
                EventId e(id);
                e.Id = EventId::Event_Click;
                GetAS3Obj()->Dispatch(e, pDispObj);
            }

            return true;
        }
    }

    return AvmInteractiveObj::OnEvent(id);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_OnEvent

// @f4 0x1420baa10  Scaleform/gfx/as3/as3_avmstage.cpp:455
namespace ns_Scaleform_GFx_AS3_AvmStage_OnEvent {
namespace Scaleform { namespace GFx {
class EventId { public: unsigned long Id; };
class DisplayObject;
namespace AS3 { namespace Instances { namespace fl_events {
class EventDispatcher { public: bool Dispatch(const EventId& id, DisplayObject* target); };
}}}
namespace AS3 {
class AvmStage
{
public:
    virtual void v0();
    unsigned long long unk08;
    unsigned long long pObj;
    DisplayObject* pTarget;
    bool OnEvent(const EventId& id);
};
bool Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent(AvmStage*, const EventId&);
// src: PC_PDB_2019 0x1420baa10
bool AvmStage::OnEvent(const EventId& id)
{
    if (id.Id != 0x1000023)
        return Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent(this, id);
    unsigned long long p = pObj;
    if (p || unk08)
    {
        DisplayObject* t = pTarget;
        unsigned long long q = p ? p : unk08;
        if (q & 1) --q;
        ((Instances::fl_events::EventDispatcher*)q)->Dispatch(id, t);
    }
    return true;
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_AvmStage_OnEvent

// @f4 0x1420baa70  Scaleform/gfx/as3/as3_avmtextfield.h:87
void Scaleform_GFx_AS3_AvmDisplayObj_OnEvent();

void Scaleform_GFx_AS3_AvmTextField_OnEvent(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_OnEvent();
    return;
}

// @f4 0x1420baa90  Scaleform/gfx/as3/as3_avmbutton.h:62
namespace ns_Scaleform_GFx_AS3_AvmButton_OnEventLoad {
void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(void* data, uint64_t size);

struct AvmButton
{
    uint64_t unk00;
    uint64_t data;
    uint64_t size;
};

void Scaleform_GFx_AS3_AvmButton_OnEventLoad(AvmButton* buffer)
{
    uint64_t size = buffer->size;
    if (size == 0)
        size = buffer->data;
    if (size & 1)
        --size;
    Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(&buffer->data, size);
    buffer->size = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_OnEventLoad

// @f4 0x1420baae0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:72
extern void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(uint64_t, uint64_t);

void Scaleform_GFx_AS3_AvmDisplayObj_OnEventLoad(int64_t self)
{
  uint64_t value1;

  value1 = *(uint64_t *)(self + 0x10);
  if (value1 == 0) {
    value1 = *(uint64_t *)(self + 8);
  }
  if ((value1 & 1) != 0) {
    value1 = value1 - 1;
  }
  Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject((uint64_t)(self + 8), (uint64_t)(value1));
  *(uint64_t *)(self + 0x10) = 0;
  return;
}

// @f4 0x1420bab20  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:60
extern void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(uint64_t, uint64_t);

void Scaleform_GFx_AS3_AvmDisplayObjContainer_OnEventLoad(int64_t self)
{
  uint64_t value1;

  value1 = *(uint64_t *)(self + 0x10);
  if (value1 == 0) {
    value1 = *(uint64_t *)(self + 8);
  }
  if ((value1 & 1) != 0) {
    value1 = value1 - 1;
  }
  Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject((uint64_t)(self + 8), (uint64_t)(value1));
  *(uint64_t *)(self + 0x10) = 0;
  return;
}

// @f4 0x1420bab70  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:41
extern void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(uint64_t, uint64_t);

void Scaleform_GFx_AS3_AvmInteractiveObj_OnEventLoad(int64_t self)
{
  uint64_t value1;

  value1 = *(uint64_t *)(self + 0x10);
  if (value1 == 0) {
    value1 = *(uint64_t *)(self + 8);
  }
  if ((value1 & 1) != 0) {
    value1 = value1 - 1;
  }
  Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject((uint64_t)(self + 8), (uint64_t)(value1));
  *(uint64_t *)(self + 0x10) = 0;
  return;
}

// @f4 0x1420babc0  Scaleform/gfx/as3/as3_avmsprite.cpp:98
extern void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(uint64_t, uint64_t);

void Scaleform_GFx_AS3_AvmSprite_OnEventLoad(int64_t self)
{
  uint64_t value1;

  value1 = *(uint64_t *)(self + 0x10);
  if (value1 == 0) {
    value1 = *(uint64_t *)(self + 8);
  }
  if ((value1 & 1) != 0) {
    value1 = value1 - 1;
  }
  Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject((uint64_t)(self + 8), (uint64_t)(value1));
  *(uint64_t *)(self + 0x10) = 0;
  return;
}

// @f4 0x1420bac20  Scaleform/gfx/as3/as3_avmstage.cpp:442
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmStage_OnEventLoad() {
}

// @f4 0x1420bac40  Scaleform/gfx/as3/as3_avmtextfield.cpp:203
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnEventLoad {
namespace Scaleform { namespace GFx {

struct AvmDisplayObjBase
{
    virtual void v00();
    virtual uint8_t* GetAvmObjImpl();
};

struct DisplayObjContainer
{
    uint32_t unkSlots[0x1a];
    uint8_t unk68;
    uint8_t unk69;
    uint8_t unk6a;
    uint8_t unk6b;
    uint8_t unk6c;
    uint8_t avmOffset;
};

struct InteractiveObject
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual InteractiveObject* FindInsertToPlayList(InteractiveObject* obj);
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual void vf8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void v2e0();
    virtual void v2e8();
    virtual void v2f0();
    virtual void v2f8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual int CheckAdvanceStatus(bool playingNow);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    DisplayObjContainer* pParent;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    union
    {
        uint32_t uiFlags;
        struct
        {
            uint32_t uiFlagsLow : 21;
            uint32_t bBit21 : 1;
            uint32_t bBit22 : 1;
        };
    };
};

struct AvmTextFieldBase
{
    uint64_t unk00;
};

namespace AS3 {

struct AvmInteractiveObj
{
    virtual ~AvmInteractiveObj();
    uint64_t pAS3Obj;
    uint64_t pAS3RawPtr;
    InteractiveObject* pDispObj;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct AvmTextField : AvmInteractiveObj, AvmTextFieldBase
{
    virtual void OnEventLoad();
};

}
}}

extern void Scaleform_GFx_InteractiveObject_InsertToPlayListAfter(Scaleform::GFx::InteractiveObject* obj, Scaleform::GFx::InteractiveObject* after);
extern void Scaleform_GFx_InteractiveObject_AddToPlayList(Scaleform::GFx::InteractiveObject* obj);
extern void Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(Scaleform::GFx::InteractiveObject* obj);
extern void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(uint64_t* slot, uint64_t ptr);

static inline Scaleform::GFx::InteractiveObject* GetParentObj(Scaleform::GFx::DisplayObjContainer* parent)
{
    if (parent != 0)
    {
        Scaleform::GFx::AvmDisplayObjBase* avmBase = (Scaleform::GFx::AvmDisplayObjBase*)&parent->unkSlots[parent->avmOffset];
        uint8_t* impl = avmBase->GetAvmObjImpl();
        if (impl != 0)
            return (Scaleform::GFx::InteractiveObject*)(impl - 0x38);
    }
    return 0;
}

// src: PC_PDB_2019 0x1420bac40
void Scaleform::GFx::AS3::AvmTextField::OnEventLoad()
{
    Scaleform::GFx::InteractiveObject* dispObj = pDispObj;
    Scaleform::GFx::InteractiveObject* after = GetParentObj(dispObj->pParent)->FindInsertToPlayList(dispObj);
    if (after != 0)
        Scaleform_GFx_InteractiveObject_InsertToPlayListAfter(dispObj, after);
    else
        Scaleform_GFx_InteractiveObject_AddToPlayList(dispObj);

    dispObj = pDispObj;
    uint32_t flags = dispObj->uiFlags;
    switch (dispObj->CheckAdvanceStatus(((uint8_t)(flags >> 21) & 1) != 0 && ((uint8_t)(flags >> 22) & 1) == 0))
    {
    case 1:
        Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(dispObj);
        break;
    case -1:
        dispObj->uiFlags |= 0x400000;
        break;
    }

    uint64_t ptr = pAS3RawPtr;
    if (ptr == 0)
        ptr = pAS3Obj;
    if ((ptr & 1) != 0)
        --ptr;
    Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(&pAS3Obj, ptr);
    pAS3RawPtr = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnEventLoad

// @f4 0x1420bad30  Scaleform/gfx/as3/as3_avmbutton.h:66
void Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();

void Scaleform_GFx_AS3_AvmButton_OnEventUnload(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();
    return;
}

// @f4 0x1420bb310  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:64
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_OnEventUnload {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1420bb310
class AvmDisplayObj
{
public:
    virtual void OnEventUnload();
};

class AvmInteractiveObj : public AvmDisplayObj
{
public:
    virtual void OnEventUnload() override;
};

// src: PC_PDB_2019 0x1420bb310
void AvmInteractiveObj::OnEventUnload()
{
    AvmDisplayObj::OnEventUnload();
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_OnEventUnload

// @f4 0x1420bb330  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:46
void Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();

void Scaleform_GFx_AS3_AvmInteractiveObj_OnEventUnload(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();
    return;
}

// @f4 0x1420bb350  Scaleform/gfx/as3/as3_avmsprite.cpp:103
void Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();

void Scaleform_GFx_AS3_AvmSprite_OnEventUnload(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();
    return;
}

// @f4 0x1420bb380  Scaleform/gfx/as3/as3_avmstage.cpp:449
void Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();

void Scaleform_GFx_AS3_AvmStage_OnEventUnload(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();
    return;
}

// @f4 0x1420bb3a0  Scaleform/gfx/as3/as3_avmtextfield.h:92
void Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();

void Scaleform_GFx_AS3_AvmTextField_OnEventUnload(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_OnEventUnload();
    return;
}

// @f4 0x1420bb3c0  Scaleform/gfx/as3/as3_movieroot.cpp:4428
namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_OnExceedLimit {
// src: PDB 1.10.155 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and method names, layouts, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, the nested HeapDesc, HeapInfo and LimitHandler, virtual slots 0, 6 and 20,
    // GetLimit); the slots this function does not call are named by their vtable offsets, the ranges it does not
    // touch are gaps
    class MemoryHeap
    {
    public:
        struct HeapDesc
        {
            uint8_t unknown000[0x28];
            unsigned __int64 Limit;
            uint8_t unknown030[0x10];
        };

        struct HeapInfo
        {
            HeapDesc Desc;
            uint8_t unknown040[0x10];
        };

        struct LimitHandler
        {
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit) = 0;
            virtual void OnFreeSegment(MemoryHeap* heap, unsigned __int64 freedSize) = 0;

            bool IsInsideAlloc() const { return AllocCount != 0; }

            int AllocCount;
        };

        virtual ~MemoryHeap();
        virtual void unknownVirtual008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void SetLimit(unsigned __int64 limit) = 0;
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void unknown068();
        virtual void unknown070();
        virtual void unknown078();
        virtual void unknown080();
        virtual void unknown088();
        virtual void unknown090();
        virtual void unknown098();
        virtual unsigned __int64 GetFootprint() const = 0;

        unsigned __int64 GetLimit() const { return Info.Desc.Limit; }

    private:
        uint8_t unknown008[0x30];
        HeapInfo Info;
    };

    // src: PDB 1.10.155 (member, operator->)
    template <class Pointee>
    class Ptr
    {
    public:
        Pointee* operator->() const { return pObject; }

    private:
        Pointee* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (member, ScheduleCollect and its parameter): a scheduled collection is always a quick
            // one and upgrades no generations (bits 3 and 2; the PDB names no flags); the range this function does
            // not touch is a gap
            class ASRefCountCollector
            {
            public:
                void ScheduleCollect(unsigned flags)
                {
                    CollectionScheduledFlags = (flags | 0x8);
                    CollectionScheduledFlags &= ~0x4u;
                }

            private:
                uint8_t unknown000[0xe0];
                unsigned CollectionScheduledFlags;
            };

            // src: PDB 1.10.155 (member, the nested HeapLimit with its members, Collect, OnExceedLimit and
            // OnFreeSegment and their parameters); the base class's range is a gap here
            class MemoryContextImpl
            {
            public:
                struct HeapLimit : MemoryHeap::LimitHandler
                {
                    MemoryContextImpl* MemContext;
                    unsigned __int64 UserLevelLimit;
                    unsigned __int64 LastCollectionFootprint;
                    unsigned __int64 CurrentLimit;
                    float HeapLimitMultiplier;

                    void Collect(MemoryHeap* heap);

                    virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit);
                    virtual void OnFreeSegment(MemoryHeap* heap, unsigned __int64 freedSize);
                };

                uint8_t unknown000[0x20];
                Ptr<ASRefCountCollector> ASGC;
            };

            // The movie's heap went over its limit by overLimit. When it has grown by a share of its footprint since
            // the last collection, or the raised limit would pass the user's, the garbage is collected (only
            // scheduled, emergency, while inside an allocation) and the limit is raised just enough for the user's;
            // otherwise the limit is raised.
            bool MemoryContextImpl::HeapLimit::OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit)
            {
                unsigned __int64 used = heap->GetFootprint();
                unsigned __int64 limit = heap->GetLimit();

                __int64 growth = (__int64)used - LastCollectionFootprint;
                unsigned __int64 raisedLimit =
                    (limit + overLimit) + (unsigned __int64)(used * HeapLimitMultiplier);

                if (growth >= (__int64)(used * HeapLimitMultiplier) ||
                    (UserLevelLimit != 0 && raisedLimit > UserLevelLimit))
                {
                    if (IsInsideAlloc())
                    {
                        // not now: the collection could move the block being reallocated
                        MemContext->ASGC->ScheduleCollect(0x2);

                        LastCollectionFootprint = used;
                    }
                    else
                    {
                        Collect(heap);

                        if (UserLevelLimit != 0 && raisedLimit > UserLevelLimit)
                        {
                            if (overLimit > (used - LastCollectionFootprint))
                            {
                                CurrentLimit = limit + (overLimit - (used - LastCollectionFootprint));
                                heap->SetLimit(CurrentLimit);
                                CurrentLimit = heap->GetLimit();
                            }
                            else
                            {
                                heap->SetLimit(CurrentLimit);
                                CurrentLimit = heap->GetLimit();
                            }
                        }
                    }
                }
                else
                {
                    heap->SetLimit(raisedLimit);
                    CurrentLimit = heap->GetLimit();
                }

                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_OnExceedLimit

// @f4 0x1420bb4f0  Scaleform/gfx/as3/as3_vm.cpp:2416
namespace ns_Scaleform_GFx_AS3_VM_OnException {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct WeakProxy {
  unsigned count;
};
struct ASStringNode {
  char links[24];
  unsigned count;
};
struct GCObject {
  char state[32];
  unsigned count;
};
struct Value;
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value *);
struct MemoryHeap;
struct HeapOps {
  void *operations[12];
  void (*Free)(MemoryHeap *, void *);
};
struct MemoryHeap {
  HeapOps *ops;
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
struct Value {
  unsigned flags;
  WeakProxy *weak;
  union {
    GCObject *object;
    ASStringNode *text;
  };
  GCObject *closure;
  enum Kind {
    Undefined,
    LastPrimitive = 9,
    String = 10,
    LastObject = 15,
    LastClosure = 17
  };
  Kind kind() const { return static_cast<Kind>(flags & 31); }
  void clear() {
    Value &exception = *this;
    if (exception.kind() > Value::LastPrimitive) {
      if (exception.isWeak()) {
        WeakProxy *proxy = exception.weak;
        if (!--proxy->count)
          Scaleform_Memory_pGlobalHeap->ops->Free(Scaleform_Memory_pGlobalHeap, proxy);
        exception.weak = 0;
        exception.object = 0;
        exception.closure = 0;
        exception.flags &= ~0x21fu;
      } else
        Scaleform_GFx_AS3_Value_ReleaseInternal(&exception);
    }
    exception.flags = 0;
  }
  bool isWeak() const { return static_cast<unsigned char>(flags >> 9) & 1; }
};
struct InstanceTraits;
struct TraitOps {
  void *operations[13];
  bool (*supports)(InstanceTraits *, InstanceTraits *);
};
struct InstanceTraits {
  TraitOps *ops;
};
struct ClassTraits {
  char base[144];
  ClassTraits *parent;
  char state[48];
  InstanceTraits *instance;
};
struct Handler {
  int from, to, target, type, name;
};
struct HandlerTable {
  Handler *data;
  size_t size, capacity;
};
struct MethodBody {
  char body[32];
  HandlerTable handlers;
};
struct Multiname {
  int fields[4];
};
struct ConstantPool {
  char tables[176];
  Multiname *names;
};
class VM;
class CallFrame;
struct VMFile {
  char object[40];
  VM *vm;
  char state[104];
  ConstantPool *pool;
  char pools[48];
  MethodBody *methods;
};
struct ValueStack {
  Value *top;
};
class VM {
  int OnException(size_t offset, CallFrame &cf);

public:
  char state[64];
  ValueStack OpStack;
  char registers[96];
  bool HandleException;
  Value ExceptionObj;
};
class CallFrame {
public:
  bool discard;
  char state[39];
  VMFile *file;
  int method;
  char scope[28];
  Value *saved;
};
extern bool Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_FindExceptionInfo(HandlerTable *, size_t, size_t &);
extern ClassTraits *Scaleform_GFx_AS3_VM_GetClassTraits(VM *, Value *);
extern ClassTraits *Scaleform_GFx_AS3_VM_Resolve2ClassTraits_VMFile(VM *, VMFile *, Multiname *);
extern void Scaleform_GFx_AS3_ValueStack_PopReserved(ValueStack *, Value *, bool);
extern void Scaleform_GFx_AS3_CallFrame_ClearScopeStack(CallFrame *);
inline bool handles(ClassTraits *wanted, ClassTraits *t) {
  if (wanted == t)
    return true;
  while (t) {
    if (t->instance->ops->supports(t->instance, wanted->instance))
      return true;
    t = t->parent;
    if (t == wanted)
      return true;
  }
  return false;
}
// src: PC_PDB_2019 0x1420bb4f0
int VM::OnException(size_t offset, CallFrame &cf) {
  MethodBody &method = cf.file->methods[cf.method];
  int target = -1;
  size_t handler_num = 0;
  while (Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_FindExceptionInfo(&method.handlers, offset, handler_num)) {
    const Handler &h = method.handlers.data[handler_num];
    const int type = h.type;
    if (!type) {
      VM *owner = cf.file->vm;
      Scaleform_GFx_AS3_ValueStack_PopReserved(&owner->OpStack, cf.saved, !cf.discard && !owner->HandleException);
      Value *dest = ++this->OpStack.top;
      const Value &other = this->ExceptionObj;
      if (dest) {
        dest->flags = other.flags;
        dest->weak = other.weak;
        dest->object = other.object;
        dest->closure = other.closure;
        Value::Kind k = other.kind();
        if (k > Value::LastPrimitive) {
          if (other.isWeak())
            ++other.weak->count;
          else {
            GCObject *p;
            switch (k) {
            case Value::String:
              ++other.text->count;
              break;
            case 11:
            case 12:
            case 13:
            case 14:
            case Value::LastObject:
              p = other.object;
              if (p)
                p->count = (p->count + 1) & 0x8fbfffff;
              break;
            case 16:
            case Value::LastClosure:
              p = other.closure;
              if (p)
                p->count = (p->count + 1) & 0x8fbfffff;
              break;
            }
          }
        }
      }
      this->ExceptionObj.clear();
      Scaleform_GFx_AS3_CallFrame_ClearScopeStack(&cf);
      target = h.target;
      break;
    }
    if (this->ExceptionObj.kind() != Value::Undefined) {
      ClassTraits *t = Scaleform_GFx_AS3_VM_GetClassTraits(this, &this->ExceptionObj);
      this->HandleException = false;
      ClassTraits *wanted =
          Scaleform_GFx_AS3_VM_Resolve2ClassTraits_VMFile(this, cf.file, &cf.file->pool->names[type]);
      this->HandleException = true;
      if (wanted) {
        if (handles(wanted, t)) {
          VM *owner = cf.file->vm;
          Scaleform_GFx_AS3_ValueStack_PopReserved(&owner->OpStack, cf.saved,
                        !cf.discard && !owner->HandleException);
          Value *dest = ++this->OpStack.top;
          const Value &other = this->ExceptionObj;
          if (dest) {
            dest->flags = other.flags;
            dest->weak = other.weak;
            dest->object = other.object;
            dest->closure = other.closure;
            Value::Kind k = other.kind();
            if (k > Value::LastPrimitive) {
              if (other.isWeak())
                ++other.weak->count;
              else {
                GCObject *p;
                switch (k) {
                case Value::String:
                  ++other.text->count;
                  break;
                case 11:
                case 12:
                case 13:
                case 14:
                case Value::LastObject:
                  p = other.object;
                  if (p)
                    p->count = (p->count + 1) & 0x8fbfffff;
                  break;
                case 16:
                case Value::LastClosure:
                  p = other.closure;
                  if (p)
                    p->count = (p->count + 1) & 0x8fbfffff;
                  break;
                }
              }
            }
          }
          this->ExceptionObj.clear();
          Scaleform_GFx_AS3_CallFrame_ClearScopeStack(&cf);
          target = h.target;
          break;
        }
      }
    }
    ++handler_num;
  }
  this->HandleException = target < 0;
  return target;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_OnException

// @f4 0x1420bb820  Scaleform/gfx/as3/as3_avmbutton.h:96
void Scaleform_GFx_AS3_AvmInteractiveObj_OnFocus();

void Scaleform_GFx_AS3_AvmButton_OnFocus(void)
{
    Scaleform_GFx_AS3_AvmInteractiveObj_OnFocus();
    return;
}

// @f4 0x1420bb840  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:120
void Scaleform_GFx_AS3_AvmInteractiveObj_OnFocus();

void Scaleform_GFx_AS3_AvmDisplayObjContainer_OnFocus(void)
{
    Scaleform_GFx_AS3_AvmInteractiveObj_OnFocus();
    return;
}

// @f4 0x1420bb9c0  Scaleform/gfx/as3/as3_avmsprite.h:129
void Scaleform_GFx_AS3_AvmInteractiveObj_OnFocus();

void Scaleform_GFx_AS3_AvmSprite_OnFocus(void)
{
    Scaleform_GFx_AS3_AvmInteractiveObj_OnFocus();
    return;
}

// @f4 0x1420bb9e0  Scaleform/gfx/as3/as3_avmtextfield.h:127
void Scaleform_GFx_AS3_AvmInteractiveObj_OnFocus();

void Scaleform_GFx_AS3_AvmTextField_OnFocus(void)
{
    Scaleform_GFx_AS3_AvmInteractiveObj_OnFocus();
    return;
}

// @f4 0x1420bbbb0  Scaleform/gfx/as3/as3_movieroot.cpp:4503
namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_OnFreeSegment {
// src: PC_PDB_2019 0x1420bbbb0

struct MemoryHeap {
    virtual void vf00() {}
    virtual void Size() {}
    virtual void GetMemoryStats() {}
    virtual void ContainsBlockImpl() {}
    virtual void AllocateAlignImpl() {}
    virtual void DeallocateAlignImpl() {}
    virtual void OnFreeSegmentNotify(unsigned __int64 newLimit) {}
};

struct HeapLimit {
    void* vptr;                                  // 0
    int AllocCount;                                   // 8
    void* MemContext;                            // 16
    unsigned __int64 UserLevelLimit;             // 24 (0x18)
    unsigned __int64 LastCollectionFootprint;    // 32
    unsigned __int64 CurrentLimit;               // 40 (0x28)
    float HeapLimitMultiplier;                   // 48
    int unk52;                                   // 52
};

void Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_OnFreeSegment(HeapLimit* self, MemoryHeap* heap, unsigned __int64 freeingSize)
{
    unsigned __int64 cur = self->CurrentLimit;
    if (cur > self->UserLevelLimit && cur > freeingSize)
    {
        unsigned __int64 newLimit = cur - freeingSize;
        self->CurrentLimit = newLimit;
        heap->OnFreeSegmentNotify(newLimit);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_OnFreeSegment

// @f4 0x1420bbbe0  Scaleform/gfx/gfx_asmovierootbase.h:143
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_OnGeolocationEvent() {
}

// @f4 0x1420bbbf0  Scaleform/gfx/as3/as3_avmbutton.h:101
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmButton_OnGettingKeyboardFocus() {
}

// @f4 0x1420bbc00  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:124
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmDisplayObjContainer_OnGettingKeyboardFocus() {
}

// @f4 0x1420bbc10  Scaleform/gfx/as3/as3_avminteractiveobj.h:106
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmInteractiveObj_OnGettingKeyboardFocus() {
}

// @f4 0x1420bbc20  Scaleform/gfx/as3/as3_avmsprite.h:133
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmSprite_OnGettingKeyboardFocus() {
}

// @f4 0x1420bbc40  Scaleform/gfx/as3/as3_avmtextfield.h:132
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_AvmTextField_OnGettingKeyboardFocus() {
}

// @f4 0x1420bbc50  Scaleform/gfx/GFx_InteractiveObject.h:256
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_InteractiveObject_OnGettingKeyboardFocus() {
}

// @f4 0x1420bbc60  Scaleform/gfx/as3/as3_avmstage.cpp:164
namespace ns_Scaleform_GFx_AS3_Stage_OnInsertionAsLevel {
struct MemoryHeap;
struct Stage;
struct Object3;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free();
    virtual void vf13();
    virtual Object3* vf14(void*, int, void*);
};

struct Stage
{
    uint8_t pad0[0x20];
    void* pASRoot;
    uint8_t pad28[0x88];
    void* pDefImpl;
    uint8_t padb8[0x60];
    void* FrameCounterObj;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    uint8_t pad20[0xb8];
    void* md8;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_FrameCounter_vftable_RefCountBaseWeakSupport[];
extern unsigned char Scaleform_GFx_AS3_FrameCounter_vftable_LogBase[];
void* Scaleform_RefCountNTSImpl_Release(void*);
void* Scaleform_GFx_InteractiveObject_ctor(Object3*, void*, void*, int, void*);
void* Scaleform_GFx_InteractiveObject_AddToPlayList(Object3*);
void Scaleform_GFx_DisplayObjContainer_OnInsertionAsLevel(void*, int);

void Scaleform_GFx_AS3_Stage_OnInsertionAsLevel(Stage* apArg1, int level)
{
    Object3* value6;
    {
        int tmp;
        int tmp2;
        tmp = 0x142;
        Object3* result = (Object3*)(Scaleform_Memory_pGlobalHeap->vf14(apArg1, 0xe0, &tmp));
        if (result != 0)
        {
            void* value2 = apArg1->pASRoot;
            void* value3 = apArg1->pDefImpl;
            tmp2 = 0;
            Scaleform_GFx_InteractiveObject_ctor(result, value3, value2, 0, &tmp2);
            result->m0 = Scaleform_GFx_AS3_FrameCounter_vftable_RefCountBaseWeakSupport;
            result->m18 = Scaleform_GFx_AS3_FrameCounter_vftable_LogBase;
            (&result->md8)[0] = 0;
            value6 = result;
        }
        else
        {
            value6 = 0;
        }
    }
    if (apArg1->FrameCounterObj != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->FrameCounterObj);
    }
    apArg1->FrameCounterObj = value6;
    Scaleform_GFx_InteractiveObject_AddToPlayList(value6);
    Scaleform_GFx_DisplayObjContainer_OnInsertionAsLevel(apArg1, level);
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_OnInsertionAsLevel

// @f4 0x1420bbd30  Scaleform/gfx/as3/as3_movieroot.cpp:1487
namespace ns_Scaleform_GFx_AS3_MovieRoot_OnKeyDown {
extern "C" void Scaleform_RefCountNTSImpl_Release(void*);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_EventId(void*, const void*, void*);
extern "C" unsigned __int64 Scaleform_Memory_pGlobalHeap;

struct WeakPtrProxy {
    int refCount;
    int pad;
    void* pObject;
};

struct FocusGroupDescr {
    char pad[0x28];
    WeakPtrProxy* pLastFocusedProxy;
    char pad2[0x30];
};

struct MovieImpl {
    char pad_0000[0x2950];
    FocusGroupDescr FocusGroups[16];
    unsigned int FocusGroupsCnt;
    uint8_t FocusGroupIndexes[16];
};

struct DisplayObject {
    char pad_00[0x8];
    volatile int refCount;
    char pad_0c[0x61];
    uint8_t avmObjOffset;
};

struct AvmInteractiveObjBase;
struct AvmDisplayObjContainerBase;

struct AvmDisplayObj {
    void* (__fastcall *dtr)(AvmDisplayObj*);
    AvmInteractiveObjBase* (__fastcall *ToAvmInteractiveObjBase)(AvmDisplayObj*);
    void* pad_10;
    void* pad_18;
    void* pad_20;
    AvmDisplayObjContainerBase* (__fastcall *ToAvmDispContainerBase)(AvmDisplayObj*);
};

struct AvmInteractiveObj {
    AvmDisplayObj* vtbl;
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
};

struct MemoryHeap {
    struct Vtbl {
        char pad[0x60];
        void (__fastcall *Free)(MemoryHeap* heap, void* ptr);
    };
    Vtbl* vtbl;
};

namespace Scaleform {
    namespace GFx {
        struct InteractiveObject;

        struct EventId {
            char pad[0x11];
            char controllerIndex;
        };

        namespace AS3 {
            class MovieRoot {
            public:
                char pad_00[0x118];
                DisplayObject* pStage;

                // src: PC_PDB_2019 0x1420bbd30
                virtual void OnKeyDown(InteractiveObject* pmovie, const EventId& evt, int keyMask);
            };
        }
    }
}

// src: PC_PDB_2019 0x1420bbd30
void Scaleform::GFx::AS3::MovieRoot::OnKeyDown(Scaleform::GFx::InteractiveObject* pmovie, const Scaleform::GFx::EventId& evt, int keyMask)
{
    (void)pmovie;
    void* target = nullptr;
    DisplayObject* focused = nullptr;

    MovieImpl* movieImpl = *(MovieImpl**)((char*)this - 0x28);
    unsigned int controllerIndex = (unsigned int)(signed char)evt.controllerIndex;
    uint8_t focusGroupIndex = movieImpl->FocusGroupIndexes[controllerIndex];
    FocusGroupDescr* focusGroup = &movieImpl->FocusGroups[focusGroupIndex];

    WeakPtrProxy* proxy = focusGroup->pLastFocusedProxy;
    if (proxy != nullptr)
    {
        if (proxy->pObject != nullptr)
        {
            focused = (DisplayObject*)proxy->pObject;
            int count = focused->refCount;
            if (count == 0)
            {
                focused = nullptr;
            }
            else
            {
                focused->refCount = count + 1;
                ++focused->refCount;
                Scaleform_RefCountNTSImpl_Release(focused);
            }
        }
        else
        {
            if (--proxy->refCount == 0)
            {
                MemoryHeap* heap = *(MemoryHeap**)&Scaleform_Memory_pGlobalHeap;
                heap->vtbl->Free(heap, proxy);
            }
            focusGroup->pLastFocusedProxy = nullptr;
        }
    }

    MovieImpl* reloadedImpl = *(MovieImpl**)((char*)this - 0x28);
    unsigned int reloadedControllerIndex = (unsigned int)(signed char)evt.controllerIndex;
    uint8_t reloadedIndex = reloadedImpl->FocusGroupIndexes[reloadedControllerIndex];
    if ((keyMask & (1 << reloadedIndex)) == 0)
    {
        if (focused != nullptr)
        {
            AvmDisplayObj** avmObj = (AvmDisplayObj**)((char*)focused + (size_t)focused->avmObjOffset * 4);
            AvmInteractiveObjBase* baseObj = (*avmObj)->ToAvmInteractiveObjBase((AvmDisplayObj*)avmObj);
            if (baseObj != nullptr)
            {
                target = (char*)baseObj - 0x38;
            }
        }
        else
        {
            DisplayObject* stage = this->pStage;
            if (stage != nullptr)
            {
                AvmDisplayObj** avmObj = (AvmDisplayObj**)((char*)stage + (size_t)stage->avmObjOffset * 4);
                AvmDisplayObjContainerBase* baseObj = (*avmObj)->ToAvmDispContainerBase((AvmDisplayObj*)avmObj);
                if (baseObj != nullptr)
                {
                    target = (char*)baseObj - 0x48;
                }
            }
        }

        AvmInteractiveObj* avmDisplay = (AvmInteractiveObj*)target;
        void* dispatcher = avmDisplay->pAS3RawPtr;
        if (dispatcher == nullptr)
        {
            dispatcher = avmDisplay->pAS3CollectiblePtr;
        }
        if (((uintptr_t)dispatcher & 1) != 0)
        {
            dispatcher = (char*)dispatcher - 1;
        }
        if (dispatcher != nullptr)
        {
            Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_EventId(dispatcher, &evt, focused);
        }
    }

    if (focused != nullptr)
    {
        Scaleform_RefCountNTSImpl_Release(focused);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_OnKeyDown

// @f4 0x1420bbe70  Scaleform/gfx/as3/as3_avmbutton.h:104
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmButton_OnKeyEvent()
{
    return false;
}

// @f4 0x1420bbe80  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:128
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmDisplayObjContainer_OnKeyEvent()
{
    return false;
}

// @f4 0x1420bbe90  Scaleform/gfx/as3/as3_avminteractiveobj.h:107
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmInteractiveObj_OnKeyEvent()
{
    return false;
}

// @f4 0x1420bbea0  Scaleform/gfx/as3/as3_avmsprite.h:137
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmSprite_OnKeyEvent()
{
    return false;
}

// @f4 0x1420bbec0  Scaleform/gfx/as3/as3_avmtextfield.h:136
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnKeyEvent {
namespace Scaleform {
namespace GFx {

class EventId;
class DisplayObject;

namespace AS3 {
namespace Instances {
namespace fl_events {

class EventDispatcher
{
public:
    bool Dispatch(const EventId& e, DisplayObject* target);
};

}
}

struct AvmDisplayObj
{
    uintptr_t pAS3RawPtr;
    uintptr_t pAS3CollectiblePtr;
    DisplayObject* pDispObj;

    bool HasAS3Obj() const
    {
        return (pAS3CollectiblePtr != 0) || (pAS3RawPtr != 0);
    }

    Instances::fl_events::EventDispatcher* GetAS3Obj() const
    {
        uintptr_t p = pAS3CollectiblePtr ? pAS3CollectiblePtr : pAS3RawPtr;
        if (p & 1)
        {
            --p;
        }
        return reinterpret_cast<Instances::fl_events::EventDispatcher*>(p);
    }
};

class AvmTextField
{
public:
    virtual bool OnKeyEvent(const EventId& e, int* keyState);
};

}
}
}

// src: PC_PDB_2019 0x1420bbec0
bool Scaleform::GFx::AS3::AvmTextField::OnKeyEvent(const Scaleform::GFx::EventId& e, int*)
{
    const AvmDisplayObj* obj = reinterpret_cast<const AvmDisplayObj*>(reinterpret_cast<const uint8_t*>(this) - 0x30);
    if (obj->HasAS3Obj())
    {
        DisplayObject* dispObj = obj->pDispObj;
        obj->GetAS3Obj()->Dispatch(e, dispObj);
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnKeyEvent

// @f4 0x1420bbf10  Scaleform/gfx/GFx_InteractiveObject.h:278
namespace ns_Scaleform_GFx_InteractiveObject_OnKeyEvent {
struct InteractiveObject;

struct InteractiveObject
{
    virtual void vf0();
    virtual void CreateRenderNode();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual void GetMouseX();
    virtual void GetMouseY();
    virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag();
    virtual void SetAcceptAnimMoves();
    virtual void GetCacheAsBitmap();
    virtual void SetCacheAsBitmap();
    virtual void SetFilters();
    virtual void GetFilters();
    virtual void SetVisible();
    virtual void GetVisible();
    virtual void ForceShutdown();
    virtual void GetBounds();
    virtual void GetRectBounds();
    virtual void PointTestLocal();
    virtual void GetTopMostMouseEntity();
    virtual void GetCharacterDef();
    virtual void GetResourceMovieDef();
    virtual void GetFontManager();
    virtual void GetTopParent();
    virtual void GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame();
    virtual void OnEvent();
};


void Scaleform_GFx_InteractiveObject_OnKeyEvent(InteractiveObject* apArg1)
{
    apArg1->OnEvent();
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_OnKeyEvent

// @f4 0x1420bbf20  Scaleform/gfx/as3/as3_movieroot.cpp:1505
namespace ns_Scaleform_GFx_AS3_MovieRoot_OnKeyUp {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void Scaleform_RefCountNTSImpl_Release(void*);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_EventId(void*, const void*, void*);
extern "C" unsigned __int64 Scaleform_Memory_pGlobalHeap;

struct WeakPtrProxy {
    int refCount;
    int pad;
    void* pObject;
};

struct FocusGroupDescr {
    char pad[0x28];
    WeakPtrProxy* pLastFocusedProxy;
    char pad2[0x30];
};

struct MovieImpl {
    char pad_0000[0x2950];
    FocusGroupDescr FocusGroups[16];
    unsigned int FocusGroupsCnt;
    uint8_t FocusGroupIndexes[16];
};

struct DisplayObject {
    char pad_00[0x8];
    volatile int refCount;
    char pad_0c[0x61];
    uint8_t avmObjOffset;
};

struct AvmInteractiveObjBase;
struct AvmDisplayObjContainerBase;

struct AvmDisplayObj {
    void* (__fastcall *dtr)(AvmDisplayObj*);
    AvmInteractiveObjBase* (__fastcall *ToAvmInteractiveObjBase)(AvmDisplayObj*);
    void* pad_10;
    void* pad_18;
    void* pad_20;
    AvmDisplayObjContainerBase* (__fastcall *ToAvmDispContainerBase)(AvmDisplayObj*);
};

struct AvmInteractiveObj {
    AvmDisplayObj* vtbl;
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
};

struct MemoryHeap {
    struct Vtbl {
        char pad[0x60];
        void (__fastcall *Free)(MemoryHeap* heap, void* ptr);
    };
    Vtbl* vtbl;
};

namespace Scaleform {
    namespace GFx {
        struct InteractiveObject;

        struct EventId {
            char pad[0x11];
            char controllerIndex;
        };

        namespace AS3 {
            class MovieRoot {
            public:
                char pad_00[0x118];
                DisplayObject* pStage;

                // src: PC_PDB_2019 0x1420bbf20
                virtual void OnKeyUp(InteractiveObject* pmovie, const EventId& evt, int keyMask);
            };
        }
    }
}

// src: PC_PDB_2019 0x1420bbf20
void Scaleform::GFx::AS3::MovieRoot::OnKeyUp(Scaleform::GFx::InteractiveObject* pmovie, const Scaleform::GFx::EventId& evt, int keyMask)
{
    (void)pmovie;
    void* target = nullptr;
    DisplayObject* focused = nullptr;

    MovieImpl* movieImpl = *(MovieImpl**)((char*)this - 0x28);
    unsigned int controllerIndex = (unsigned int)(signed char)evt.controllerIndex;
    uint8_t focusGroupIndex = movieImpl->FocusGroupIndexes[controllerIndex];
    FocusGroupDescr* focusGroup = &movieImpl->FocusGroups[focusGroupIndex];

    WeakPtrProxy* proxy = focusGroup->pLastFocusedProxy;
    if (proxy != nullptr)
    {
        if (proxy->pObject != nullptr)
        {
            focused = (DisplayObject*)proxy->pObject;
            int count = focused->refCount;
            if (count == 0)
            {
                focused = nullptr;
            }
            else
            {
                focused->refCount = count + 1;
                ++focused->refCount;
                Scaleform_RefCountNTSImpl_Release(focused);
            }
        }
        else
        {
            if (--proxy->refCount == 0)
            {
                MemoryHeap* heap = *(MemoryHeap**)&Scaleform_Memory_pGlobalHeap;
                heap->vtbl->Free(heap, proxy);
            }
            focusGroup->pLastFocusedProxy = nullptr;
        }
    }

    MovieImpl* reloadedImpl = *(MovieImpl**)((char*)this - 0x28);
    unsigned int reloadedControllerIndex = (unsigned int)(signed char)evt.controllerIndex;
    uint8_t reloadedIndex = reloadedImpl->FocusGroupIndexes[reloadedControllerIndex];
    if ((keyMask & (1 << reloadedIndex)) == 0)
    {
        if (focused != nullptr)
        {
            AvmDisplayObj** avmObj = (AvmDisplayObj**)((char*)focused + (size_t)focused->avmObjOffset * 4);
            AvmInteractiveObjBase* baseObj = (*avmObj)->ToAvmInteractiveObjBase((AvmDisplayObj*)avmObj);
            if (baseObj != nullptr)
            {
                target = (char*)baseObj - 0x38;
            }
        }
        else
        {
            DisplayObject* stage = this->pStage;
            if (stage != nullptr)
            {
                AvmDisplayObj** avmObj = (AvmDisplayObj**)((char*)stage + (size_t)stage->avmObjOffset * 4);
                AvmDisplayObjContainerBase* baseObj = (*avmObj)->ToAvmDispContainerBase((AvmDisplayObj*)avmObj);
                if (baseObj != nullptr)
                {
                    target = (char*)baseObj - 0x48;
                }
            }
        }

        AvmInteractiveObj* avmDisplay = (AvmInteractiveObj*)target;
        void* dispatcher = avmDisplay->pAS3RawPtr;
        if (dispatcher == nullptr)
        {
            dispatcher = avmDisplay->pAS3CollectiblePtr;
        }
        if (((uintptr_t)dispatcher & 1) != 0)
        {
            dispatcher = (char*)dispatcher - 1;
        }
        if (dispatcher != nullptr)
        {
            Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_EventId(dispatcher, &evt, focused);
        }
    }

    if (focused != nullptr)
    {
        Scaleform_RefCountNTSImpl_Release(focused);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_OnKeyUp

// @f4 0x1420bc340  Scaleform/gfx/GFx_TextField.h:667
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AvmTextFieldBase_OnLinkEventEx() {
}

// @f4 0x1420bc350  Scaleform/gfx/as3/as3_avmbutton.h:108
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmButton_OnLosingKeyboardFocus()
{
    return true;
}

// @f4 0x1420bc360  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:133
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmDisplayObjContainer_OnLosingKeyboardFocus()
{
    return true;
}

// @f4 0x1420bc370  Scaleform/gfx/as3/as3_avminteractiveobj.h:111
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmInteractiveObj_OnLosingKeyboardFocus()
{
    return true;
}

// @f4 0x1420bc380  Scaleform/gfx/as3/as3_avmsprite.h:142
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmSprite_OnLosingKeyboardFocus()
{
    return true;
}

// @f4 0x1420bc3a0  Scaleform/gfx/as3/as3_avmtextfield.h:144
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmTextField_OnLosingKeyboardFocus()
{
    return true;
}

// @f4 0x1420bc3b0  Scaleform/gfx/GFx_InteractiveObject.h:261
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_InteractiveObject_OnLosingKeyboardFocus()
{
    return true;
}

// @f4 0x1420bc3c0  Scaleform/gfx/as3/as3_avmbutton.cpp:129
namespace ns_Scaleform_GFx_AS3_AvmButton_OnMouseEvent {
struct EventId {
    uint32_t id, key, character, mouseIndex, modifiers;
};
struct DisplayObject;
struct Dispatcher {
    void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_EventId(const EventId&, DisplayObject*);
};
struct AvmBase {
    virtual void slot0();
    virtual void ToAvmInteractiveObjBase();
    virtual void ToAvmSpriteBase();
    virtual void ToAvmButttonBase();
    virtual void ToAvmTextFieldBase();
    virtual void ToAvmDispContainerBase();
    virtual void GetAbsolutePath();
    virtual void HasEventHandler();
    virtual bool OnEvent(const EventId&);
    Dispatcher* fallback;
    Dispatcher* object;
    DisplayObject* display;
    char state[0x28];
};
struct ButtonInterface {
    virtual void update();
    virtual bool OnMouseEvent(const EventId&) = 0;
};
namespace Scaleform { namespace GFx { namespace AS3 {
struct AvmButton : AvmBase, ButtonInterface { virtual bool OnMouseEvent(const EventId&); };
}}}

// src: PC_PDB_2019 0x1420bc3c0
bool Scaleform::GFx::AS3::AvmButton::OnMouseEvent(const EventId& evt) {
    if (evt.id == 0x400) {
        if (object || fallback) {
            EventId e = evt;
            e.id = 0x100000c;
            Dispatcher* target = object ? object : fallback;
            if (reinterpret_cast<uintptr_t>(target) & 1)
                target = reinterpret_cast<Dispatcher*>(reinterpret_cast<uintptr_t>(target) - 1);
            target->Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_EventId(e, display);
        }
        return true;
    }
    return OnEvent(evt);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_OnMouseEvent

// @f4 0x1420bc820  Scaleform/gfx/GFx_InteractiveObject.h:290
namespace ns_Scaleform_GFx_InteractiveObject_OnMouseEvent {
struct InteractiveObject;

struct InteractiveObject
{
    virtual void vf0();
    virtual void CreateRenderNode();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual void GetMouseX();
    virtual void GetMouseY();
    virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag();
    virtual void SetAcceptAnimMoves();
    virtual void GetCacheAsBitmap();
    virtual void SetCacheAsBitmap();
    virtual void SetFilters();
    virtual void GetFilters();
    virtual void SetVisible();
    virtual void GetVisible();
    virtual void ForceShutdown();
    virtual void GetBounds();
    virtual void GetRectBounds();
    virtual void PointTestLocal();
    virtual void GetTopMostMouseEntity();
    virtual void GetCharacterDef();
    virtual void GetResourceMovieDef();
    virtual void GetFontManager();
    virtual void GetTopParent();
    virtual void GetRenderContainer();
    virtual void Restart();
    virtual void AdvanceFrame();
    virtual void OnEvent();
};


void Scaleform_GFx_InteractiveObject_OnMouseEvent(InteractiveObject* apArg1)
{
    apArg1->OnEvent();
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_OnMouseEvent

// @f4 0x1420bc830  Scaleform/gfx/GFx_InteractiveObject.h:284
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_InteractiveObject_OnMouseWheelEvent()
{
    return false;
}

// @f4 0x1420bc840  Scaleform/gfx/as3/as3_movieroot.cpp:1546
namespace ns_Scaleform_GFx_AS3_MovieRoot_OnMovieFocus {
// src: PC_PDB_2019 0x1420bc840
// Scaleform::GFx::AS3::MovieRoot::OnMovieFocus

extern "C" void Scaleform_GFx_AS3_EventChains_Dispatch(void* chains, int code);

namespace Scaleform { namespace GFx { namespace AS3 {

class EventChains
{
public:
    unsigned char m_state[1];
};

class MovieRoot
{
public:
    virtual void reservedSlot();
    virtual void OnMovieFocus(bool set);

private:
    unsigned char m_state[0x148];
    EventChains mEventChains;       // 0x150
};

void MovieRoot::OnMovieFocus(bool set)
{
    if (set)
        Scaleform_GFx_AS3_EventChains_Dispatch(&mEventChains, 0x1000011);
    else
        Scaleform_GFx_AS3_EventChains_Dispatch(&mEventChains, 0x1000012);
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_OnMovieFocus

// @f4 0x1420bc860  Scaleform/gfx/as3/as3_movieroot.cpp:1556
namespace ns_Scaleform_GFx_AS3_MovieRoot_OnNextFrame {
struct MovieRoot;

struct MovieRoot
{
    uint8_t pad0[0x150];
    unsigned char m150; // +0x150
};

void Scaleform_GFx_AS3_EventChains_QueueEvents(void*, int);

void Scaleform_GFx_AS3_MovieRoot_OnNextFrame(MovieRoot* apArg1)
{
    Scaleform_GFx_AS3_EventChains_QueueEvents(&apArg1->m150, 2);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_OnNextFrame
