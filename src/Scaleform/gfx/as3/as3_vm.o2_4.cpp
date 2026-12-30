// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <stdlib.h>
#include <type_traits>
#include <stdarg.h>
#include "shared/AbsoluteIndex.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/SlotInfo.h"
#include "shared/ASStringNode.h"
#include "enums/Scaleform_GFx_AS3.h"
#include "enums/Scaleform_GFx_AS3_Abc.h"

// @f4 0x1420a6ed0  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_Object {
struct Object;
struct DynAttrsKey;
struct ASStringNode;

struct Object
{
    DynAttrsKey* m0; // +0x0
};

struct DynAttrsKey
{
    uint8_t pad0[0x8];
    ASStringNode* m8; // +0x8
};

struct ASStringNode
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int Scaleform_HashNode_NodeRef_GetHash_Object(Object* apArg1)
{
    return apArg1->m0->m8->m1c & 0xffffff;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_Object

// @f4 0x1420a6ee0  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_AbcMultinameHash {
struct NodeRef
{
    const uint8_t* pKey;

    uint64_t GetHash() const;
};

uint64_t NodeRef::GetHash() const
{
    uint64_t i = 0x10;
    uint64_t hash = 0x1505;

    while (i != 0)
    {
        hash = hash * 0x1003f + pKey[--i];
    }

    return hash;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_AbcMultinameHash

// @f4 0x1420a6f10  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_ClassTraits {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct RefNode
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c : 24;
};

struct Traits
{
    uint8_t unknown000[0x28];
    int64_t unknown028 : 4;
    uint8_t unknown030[0x8];
    RefNode* unknown038;
};

struct Key
{
    RefNode* unknown000;
    Traits* unknown008;
};

struct NodeRef
{
    const Key* pFirst;
    Traits* const* pSecond;
    uint64_t GetHash() const;
};

uint64_t NodeRef::GetHash() const
{
    const Key* key = pFirst;
    Traits* traits = key->unknown008;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(traits->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((traits->unknown038->unknown01c & 0xffffffu) << 2);
    const RefNode* firstNode = key->unknown000;
    hash ^= (uint64_t)(firstNode->unknown01c & 0xffffffu);
    return hash;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_ClassTraits

// @f4 0x1420a6f50  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_MultinameHash_bool {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct RefNode
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c : 24;
};

struct Traits
{
    uint8_t unknown000[0x28];
    int64_t unknown028 : 4;
    uint8_t unknown030[0x8];
    RefNode* unknown038;
};

struct Key
{
    RefNode* unknown000;
    Traits* unknown008;
};

struct NodeRef
{
    const Key* pFirst;
    Traits* const* pSecond;
    uint64_t GetHash() const;
};

uint64_t NodeRef::GetHash() const
{
    const Key* key = pFirst;
    Traits* traits = key->unknown008;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(traits->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((traits->unknown038->unknown01c & 0xffffffu) << 2);
    const RefNode* firstNode = key->unknown000;
    hash ^= (uint64_t)(firstNode->unknown01c & 0xffffffu);
    return hash;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_MultinameHash_bool

// @f4 0x1420a6f90  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_ASStringNodePtrHashFunc {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int Scaleform_HashNode_NodeRef_GetHash_Ptr(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_ASStringNodePtrHashFunc

// @f4 0x1420a6fa0  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_MovieImpl {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int Scaleform_HashNode_NodeRef_GetHash_MovieImpl(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_MovieImpl

// @f4 0x1420a6fb0  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_ASString_Value {
struct Object;
struct ASString;
struct ASStringNode;

struct Object
{
    ASString* m0; // +0x0
};

struct ASString
{
    ASStringNode* m0; // +0x0
};

struct ASStringNode
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int Scaleform_HashNode_NodeRef_GetHash_ASString_Value(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_ASString_Value

// @f4 0x1420a6fc0  Scaleform/kernel/sf_hash.h:1141
struct StringStub
{
    const char* m_data;
};

// src: reasoned name — djb2-style hash over the four bytes of a string field.
unsigned __int64 Scaleform_HashNode_NodeRef_GetHash_Abc(const StringStub& str)
{
    unsigned __int64 length = 4;
    unsigned __int64 hash = 0x1505;
    const char* data = str.m_data;
    do
    {
        --length;
        unsigned char ch = data[length];
        hash = hash * 0x1003f + ch;
    } while (length);
    return hash;
}

// @f4 0x1420a6ff0  Scaleform/gfx/GFx_ASString.h:86
namespace ns_Scaleform_GFx_ASStringNode_GetHashCode {
struct ASStringNode;

struct ASStringNode
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int Scaleform_GFx_ASStringNode_GetHashCode(ASStringNode* apArg1)
{
    return apArg1->m1c & 0xffffff;
}
}   // namespace ns_Scaleform_GFx_ASStringNode_GetHashCode

// @f4 0x1420a7000  Scaleform/gfx/GFx_ASString.h:195
namespace ns_Scaleform_GFx_ASConstString_GetHashFlags {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    unsigned int HashFlags;
};

class ASStringNodeHolder {
public:
    ASStringNode* pNode;
};

class ASConstString : public ASStringNodeHolder {
public:
    unsigned int GetHashFlags() const;
};

// src: PC_PDB_2019 0x1420a7000
unsigned int ASConstString::GetHashFlags() const {
    return pNode->HashFlags;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ASConstString_GetHashFlags

// @f4 0x1420a7010  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:676
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetHeap {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* Scaleform_GFx_AS3_AvmDisplayObj_GetHeap(Object* apArg1)
{
    return apArg1->m18->m20->m10->m40;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetHeap

// @f4 0x1420a7030  Scaleform/gfx/as3/as3_tracer.h:1065
namespace ns_Scaleform_GFx_AS3_Tracer_GetHeap {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Tracer {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* Scaleform_GFx_AS3_Tracer_GetHeap();
};

void* Tracer::Scaleform_GFx_AS3_Tracer_GetHeap() {
    return unk18;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetHeap

// @f4 0x1420a7040  Scaleform/kernel/sf_memory.h:163
namespace ns_Scaleform_Memory_GetHeapByAddress {
struct MemoryHeap;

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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Memory_GetHeapByAddress(void* p)
{
    Scaleform_Memory_pGlobalHeap->vf15(p);
}
}   // namespace ns_Scaleform_Memory_GetHeapByAddress

// @f4 0x1420a7060  Scaleform/gfx/GFx_DisplayObjContainer.h:101
namespace ns_Scaleform_GFx_DisplayObjContainer_GetHitArea {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_DisplayObjContainer_GetHitArea();
};

int BGSActionData::Scaleform_GFx_DisplayObjContainer_GetHitArea() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetHitArea

// @f4 0x1420a7070  Scaleform/gfx/GFx_DisplayObjContainer.h:102
namespace ns_Scaleform_GFx_DisplayObjContainer_GetHitAreaHolder {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_DisplayObjContainer_GetHitAreaHolder();
};

int BGSActionData::Scaleform_GFx_DisplayObjContainer_GetHitAreaHolder() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetHitAreaHolder

// @f4 0x1420a7080  Scaleform/gfx/as3/as3_avmbutton.cpp:516
namespace ns_Scaleform_GFx_AS3_AvmButton_GetHitStateObject {
struct AvmButton;
struct Object2;
struct Object3;

struct AvmButton
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
    void* m150; // +0x150
};

struct Object3
{
    void* m0; // +0x0
};


void* Scaleform_GFx_AS3_AvmButton_GetHitStateObject(AvmButton* apArg1)
{
    if (apArg1->m18->m150 > 0)
    {
        return apArg1->m18->m148->m0;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_GetHitStateObject

// @f4 0x1420a70a0  Scaleform/gfx/as3/as3_vm.cpp:5777
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsApplicationDomain {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

namespace InstanceTraits { class Traits; }

namespace VM {

struct TraitsHolder {
    uint8_t unknown000[0xc8];
    InstanceTraits::Traits* traits;
};

class Object {
public:
    uint8_t unknown000[0x258];
    TraitsHolder* traitsHolder;
};

} } } }

Scaleform::GFx::AS3::InstanceTraits::Traits& Scaleform_GFx_AS3_VM_GetITraitsApplicationDomain(const Scaleform::GFx::AS3::VM::Object* object)
{
    return *object->traitsHolder->traits;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsApplicationDomain

// @f4 0x1420a70b0  Scaleform/gfx/as3/as3_vm.cpp:5721
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsArray {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x218];
    Object2* m218; // +0x218
    void* GetITraitsArray();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsArray()
{
    return m218->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsArray

// @f4 0x1420a70c0  Scaleform/gfx/as3/as3_vm.cpp:5670
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsBoolean {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
class VM
{
public:
    InstanceTraits::Traits* GetITraitsDomain() const;
};
}
}
}

struct TraitsHolder
{
    uint8_t unknown000[0xc8];
    Scaleform::GFx::AS3::InstanceTraits::Traits* traits;
};

struct VmHolder
{
    uint8_t unknown000[0x1f0];
    TraitsHolder* holder;
};

Scaleform::GFx::AS3::InstanceTraits::Traits& Scaleform_GFx_AS3_VM_GetITraitsBoolean(const Scaleform::GFx::AS3::VM* object)
{
    VmHolder* holder = (VmHolder*)object;
    return *holder->holder->traits;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsBoolean

// @f4 0x1420a70d0  Scaleform/gfx/as3/as3_vm.h:2017
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsClass {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x1d0];
    Object2* m1d0; // +0x1d0
    void* GetITraitsClass();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsClass()
{
    return m1d0->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsClass

// @f4 0x1420a70e0  Scaleform/gfx/as3/as3_vm.cpp:5782
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsDomain {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x260];
    Object2* m260; // +0x260
    void* GetITraitsDomain();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsDomain()
{
    return m260->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsDomain

// @f4 0x1420a70f0  Scaleform/gfx/as3/as3_vm.h:2065
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsFunction {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x1e8];
    Object2* m1e8; // +0x1e8
    void* GetITraitsFunction();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsFunction()
{
    return m1e8->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsFunction

// @f4 0x1420a7100  Scaleform/gfx/as3/as3_vm.h:2049
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsNamespace {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x1e0];
    Object2* m1e0; // +0x1e0
    void* GetITraitsNamespace();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsNamespace()
{
    return m1e0->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsNamespace

// @f4 0x1420a7110  Scaleform/gfx/as3/as3_vm.h:2202
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsNull {
struct VM;

struct VM
{
    uint8_t pad0[0x268];
    void* m268; // +0x268
    void* GetITraitsNull();
};


void* VM::GetITraitsNull()
{
    return m268;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsNull

// @f4 0x1420a7120  Scaleform/gfx/as3/as3_vm.cpp:5681
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsNumber {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x1f8];
    Object2* m1f8; // +0x1f8
    void* GetITraitsNumber();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsNumber()
{
    return m1f8->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsNumber

// @f4 0x1420a7130  Scaleform/gfx/as3/as3_vm.h:2033
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsObject {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x1d8];
    Object2* m1d8; // +0x1d8
    void* GetITraitsObject();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsObject()
{
    return m1d8->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsObject

// @f4 0x1420a7140  Scaleform/gfx/as3/as3_vm.cpp:5691
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsSInt {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x200];
    Object2* m200; // +0x200
    void* GetITraitsSInt();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsSInt()
{
    return m200->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsSInt

// @f4 0x1420a7150  Scaleform/gfx/as3/as3_vm.cpp:5711
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsString {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x210];
    Object2* m210; // +0x210
    void* GetITraitsString();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsString()
{
    return m210->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsString

// @f4 0x1420a7160  Scaleform/gfx/as3/as3_vm.cpp:5701
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsUInt {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x208];
    Object2* m208; // +0x208
    void* GetITraitsUInt();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsUInt()
{
    return m208->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsUInt

// @f4 0x1420a7170  Scaleform/gfx/as3/as3_vm.cpp:5762
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVectorNumber {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x248];
    Object2* m248; // +0x248
    void* GetITraitsVectorNumber();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsVectorNumber()
{
    return m248->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVectorNumber

// @f4 0x1420a7180  Scaleform/gfx/as3/as3_vm.cpp:5742
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVectorSInt {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x238];
    Object2* m238; // +0x238
    void* GetITraitsVectorSInt();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsVectorSInt()
{
    return m238->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVectorSInt

// @f4 0x1420a7190  Scaleform/gfx/as3/as3_vm.cpp:5772
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVectorString {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x250];
    Object2* m250; // +0x250
    void* GetITraitsVectorString();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsVectorString()
{
    return m250->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVectorString

// @f4 0x1420a71a0  Scaleform/gfx/as3/as3_vm.cpp:5752
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVectorUInt {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x240];
    Object2* m240; // +0x240
    void* GetITraitsVectorUInt();
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* VM::GetITraitsVectorUInt()
{
    return m240->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVectorUInt

// @f4 0x1420a71b0  Scaleform/gfx/as3/as3_vm.h:2208
namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVoid {
struct VM;

struct VM
{
    uint8_t pad0[0x270];
    void* m270; // +0x270
    void* GetITraitsVoid();
};


void* VM::GetITraitsVoid()
{
    return m270;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetITraitsVoid

// @f4 0x1420a71c0  Scaleform/gfx/as3/as3_vm.cpp:1195
namespace ns_Scaleform_GFx_AS3_XMLSupport_GetITraitsXML {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_XMLSupport_GetITraitsXML();
};

int BGSActionData::Scaleform_GFx_AS3_XMLSupport_GetITraitsXML() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_GetITraitsXML

// @f4 0x1420a71d0  Scaleform/gfx/as3/as3_xmlsupport.cpp:823
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetITraitsXML {
struct XMLSupportImpl;
struct XML;

struct XMLSupportImpl
{
    uint8_t pad0[0x38];
    XML* TraitsXML; // +0x38
};

struct XML
{
    uint8_t pad0[0xc8];
    void* ITraits; // +0xc8
};


void* Scaleform_GFx_AS3_XMLSupportImpl_GetITraitsXML(XMLSupportImpl* apArg1)
{
    return apArg1->TraitsXML->ITraits;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetITraitsXML

// @f4 0x1420a71e0  Scaleform/gfx/as3/as3_vm.cpp:1205
namespace ns_Scaleform_GFx_AS3_XMLSupport_GetITraitsXMLList {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_XMLSupport_GetITraitsXMLList();
};

int BGSActionData::Scaleform_GFx_AS3_XMLSupport_GetITraitsXMLList() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_GetITraitsXMLList

// @f4 0x1420a71f0  Scaleform/gfx/as3/as3_xmlsupport.cpp:833
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetITraitsXMLList {
struct XMLSupportImpl;
struct Object2;

struct XMLSupportImpl
{
    uint8_t pad0[0x40];
    Object2* TraitsXMLList; // +0x40
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* Scaleform_GFx_AS3_XMLSupportImpl_GetITraitsXMLList(XMLSupportImpl* apArg1)
{
    return apArg1->TraitsXMLList->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetITraitsXMLList

// @f4 0x1420a7200  Scaleform/gfx/GFx_DisplayObject.h:268
namespace ns_Scaleform_GFx_DisplayObjectBase_GetId {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object2
{
    int m0; // +0x0
};


Object2* Scaleform_GFx_DisplayObjectBase_GetId(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m28;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetId

// @f4 0x1420a7210  Scaleform/gfx/as3/as3_intervaltimer.h:68
namespace ns_Scaleform_GFx_AS3_IntervalTimer_GetId {
struct IntervalTimer
{
    char pad[104];
    int f;
};

int Scaleform_GFx_AS3_IntervalTimer_GetId(IntervalTimer* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_GetId

// @f4 0x1420a7220  Scaleform/gfx/GFx_Resource.h:133
namespace ns_Scaleform_GFx_ResourceId_GetIdIndex {
// src: PC_PDB_2019 0x1420a7220
namespace Scaleform {
namespace GFx {
class ResourceId {
public:
    unsigned int GetIdIndex() const;
};
}
}

unsigned int Scaleform::GFx::ResourceId::GetIdIndex() const
{
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this));
}
}   // namespace ns_Scaleform_GFx_ResourceId_GetIdIndex

// @f4 0x1420a7230  Scaleform/gfx/GFx_ImageResource.h:140
namespace ns_Scaleform_GFx_ImageResource_GetImage {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class ImageResource {
public:
    void* unk00;
    void* unk08;
    void* pLib;
    void* pImage;
    void* Scaleform_GFx_ImageResource_GetImage();
};

void* ImageResource::Scaleform_GFx_ImageResource_GetImage() {
    return pImage;
}
}   // namespace ns_Scaleform_GFx_ImageResource_GetImage

// @f4 0x1420a7240  Scaleform/gfx/GFx_ImageCreator.h:196
namespace ns_Scaleform_GFx_StateBag_GetImageCreator {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetImageCreator(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0xe);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetImageCreator

// @f4 0x1420a7280  Scaleform/render/Render_Image.h:1330
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_Image_GetImageType()
{
    return 1;
}

// @f4 0x1420a7290  Scaleform/render/Render_Image.h:1240
namespace ns_Scaleform_Render_ImageBase_GetImageType {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_ImageBase_GetImageType();
};

int BGSActionData::Scaleform_Render_ImageBase_GetImageType() {
    return 0;
}
}   // namespace ns_Scaleform_Render_ImageBase_GetImageType

// @f4 0x1420a72a0  Scaleform/render/Render_Image.h:1471
namespace ns_Scaleform_Render_ImageDelegate_GetImageType {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* m28; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void Scaleform_Render_ImageDelegate_GetImageType(ImageDelegate* apArg1)
{
    apArg1->m28->vf3();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetImageType

// @f4 0x1420a72b0  Scaleform/gfx/GFx_ImageResource.h:193
namespace ns_Scaleform_GFx_ImageResource_GetImageUse {
struct ImageResource
{
    char pad[96];
    int UseType;
};

int Scaleform_GFx_ImageResource_GetImageUse(ImageResource* p)
{
    return p->UseType;
}
}   // namespace ns_Scaleform_GFx_ImageResource_GetImageUse

// @f4 0x1420a72c0  Scaleform/gfx/as3/as3_instance.h:140
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_GetImplementedInterfaces {
struct CTraits;

struct CTraits
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
    void* GetImplementedInterfaces();
};


void* CTraits::GetImplementedInterfaces()
{
    return &md8;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_GetImplementedInterfaces

// @f4 0x1420a72d0  Scaleform/kernel/sf_hash.h:527
namespace ns_Scaleform_HashSetBase_ConstIterator_GetIndex {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashSetBase_ConstIterator_GetIndex();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashSetBase_ConstIterator_GetIndex()
{
    return form;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_GetIndex

// @f4 0x1420a72e0  Scaleform/gfx/as3/abc/AS3_Abc.h:326
struct Record
{
    unsigned short unk00;
    unsigned short value;
};
unsigned short Scaleform_GFx_AS3_Abc_ConstValue_GetIndex(const Record* record)
{
    return record->value;
}

// @f4 0x1420a72f0  Scaleform/gfx/as3/abc/AS3_Abc.h:307
namespace ns_Scaleform_GFx_AS3_Abc_ValueDetail_GetIndex {
struct ValueDetail
{
    char pad[4];
    int f;
    int GetIndex();
};

int ValueDetail::GetIndex()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ValueDetail_GetIndex

// @f4 0x1420a7300  Scaleform/gfx/as3/abc/AS3_Abc.h:1043
namespace ns_Scaleform_GFx_AS3_Abc_ClassInfo_GetInstanceInfo {
struct ClassInfo
{
    void* Scaleform_GFx_AS3_Abc_ClassInfo_GetInstanceInfo();
};

void* ClassInfo::Scaleform_GFx_AS3_Abc_ClassInfo_GetInstanceInfo()
{
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ClassInfo_GetInstanceInfo

// @f4 0x1420a7310  Scaleform/gfx/as3/abc/as3_abc_type.h:425
namespace ns_Scaleform_GFx_AS3_ClassInfo_GetInstanceMemberNum {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0xc];
    unsigned short mc; // +0xc
};


int Scaleform_GFx_AS3_ClassInfo_GetInstanceMemberNum(Object* apArg1)
{
    return apArg1->m0->mc;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassInfo_GetInstanceMemberNum

// @f4 0x1420a7320  Scaleform/gfx/as3/abc/as3_abc_type.h:424
namespace ns_Scaleform_GFx_AS3_ClassInfo_GetInstanceMethodNum {
struct ClassInfo;
struct Object2;

struct ClassInfo
{
    Object2* m0; // +0x0
    int GetInstanceMethodNum();
};

struct Object2
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
};


int ClassInfo::GetInstanceMethodNum()
{
    return m0->ma;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassInfo_GetInstanceMethodNum

// @f4 0x1420a7330  Scaleform/gfx/as3/abc/as3_abc_type.h:421
namespace ns_Scaleform_GFx_AS3_ClassInfo_GetInstanceSize {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x4];
    unsigned short m4; // +0x4
};


int Scaleform_GFx_AS3_ClassInfo_GetInstanceSize(Object* apArg1)
{
    return apArg1->m0->m4;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassInfo_GetInstanceSize

// @f4 0x1420a7340  Scaleform/gfx/as3/as3_traits.h:886
namespace ns_Scaleform_GFx_AS3_Class_GetInstanceTraits {
struct Class;
struct Object2;

struct Class
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* Scaleform_GFx_AS3_Class_GetInstanceTraits(Class* apArg1)
{
    return apArg1->m28->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_Class_GetInstanceTraits

// @f4 0x1420a7350  Scaleform/gfx/as3/as3_instance.h:327
namespace ns_Scaleform_GFx_AS3_Instance_GetInstanceTraits_AS3_All {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Instance
{
    uint64_t unk00; // 000
    uint64_t _pRCC; // 008
    uint64_t pNext; // 010
    uint64_t pPrev; // 018
    uint64_t unk20; // 020
    uint64_t pTraits; // 028
    uint64_t GetInstanceTraits();
};

uint64_t Instance::GetInstanceTraits()
{
    return pTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_Instance_GetInstanceTraits_AS3_All

// @f4 0x1420a7360  Scaleform/gfx/as3/as3_instance.h:331
namespace ns_Scaleform_GFx_AS3_Instance_GetInstanceTraits_AS3_All_2 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Instance
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t GetInstanceTraits();
};

uint64_t Instance::GetInstanceTraits()
{
    return unk28;
}
}   // namespace ns_Scaleform_GFx_AS3_Instance_GetInstanceTraits_AS3_All_2

// @f4 0x1420a7370  Scaleform/gfx/as3/as3_tracer.cpp:9013
namespace ns_Scaleform_GFx_AS3_Tracer_GetInstanceTraits {
// src: PC_PDB_2019 0x1420a7370 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, operator*)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class)
                class Traits
                {
                public:
                    unsigned char unknown000[0xc8];
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, member ITraits, GetInstanceTraits)
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    unsigned char unknown000[0xc8];
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                // src: PDB 1.10.155 (class, base)
                class ClassClass : public Traits
                {
                };
            }

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, GetKind, IsNull, GetInstanceTraits,
            // GetClassTraits); the members between are gaps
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
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                static bool IsString(const KindType k) { return k == kString; }

                bool IsNull() const
                {
                    const KindType k = GetKind();

                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }

                InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.pITraits; }
                ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.pCTraits; }

                unsigned long Flags;
                void* Bonus;

            private:
                union V1U
                {
                    void* VObj;
                    InstanceTraits::Traits* pITraits;
                    ClassTraits::Traits* pCTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    void* _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                VU value;
            };

            // src: PDB 1.10.155 (class, members TraitsClassClass and TraitsNull, GetClassTraitsClassClass, GetITraitsNull,
            // GetInstanceTraits); the members between are gaps
            class VM
            {
            public:
                ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass; }
                InstanceTraits::Traits& GetITraitsNull() const { return *TraitsNull; }

                InstanceTraits::Traits& GetInstanceTraits(const Value& v) const;

                unsigned char unknown000[0x1d0];
                SPtr<ClassTraits::ClassClass> TraitsClassClass;
                unsigned char unknown1d8[0x90];
                SPtr<InstanceTraits::Traits> TraitsNull;
                unsigned char unknown270[0x80];
            };

            // src: PDB 1.10.155 (class, the member VM reference; VMFile's reference to its VM is at +0x28)
            class VMAbcFile
            {
            public:
                VM& GetVM() const { return VMRef; }

                unsigned char unknown000[0x28];
                VM& VMRef;
                unsigned char unknown030[0xb8];
            };

            // src: PDB 1.10.155 (class, member pFile, GetFile); the members between are gaps
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                unsigned char unknown030[0x58];
            };

            // src: PC_PDB_2019 Scaleform_GFx_AS3_VM_GetInstanceTraits (no map name; PDB 1.10.155: VM::GetInstanceTraits(const Value&) const)
            InstanceTraits::Traits& Scaleform_GFx_AS3_VM_GetInstanceTraits(const VM& vm, const Value& v);

            // src: PDB 1.10.155 (class, base FlashUI and the members before CF as gaps, member CF, GetFile, GetVM,
            // GetClassType, GetNullType, GetInstanceTraits); the members after CF are one gap
            class Tracer
            {
            public:
                VMAbcFile& GetFile() const { return CF.GetFile(); }
                VM& GetVM() const { return GetFile().GetVM(); }
                InstanceTraits::Traits& GetClassType() const { return GetVM().GetClassTraitsClassClass().GetInstanceTraits(); }
                InstanceTraits::Traits& GetNullType() const { return GetVM().GetITraitsNull(); }

                const InstanceTraits::Traits& GetInstanceTraits(const Value& v) const;

                unsigned char unknown000[0x20];
                const CallFrame& CF;
                unsigned char unknown028[0x110];
            };

            // src: PC_PDB_2019 0x1420a7370 (function name, parameter name)
            // written after the Scaleform GFx 4.3 source
            const InstanceTraits::Traits& Tracer::GetInstanceTraits(const Value& v) const
            {
                const InstanceTraits::Traits* found = 0;

                if (v.IsNull())
                {
                    found = &GetNullType();
                }
                else
                {
                    switch (v.GetKind())
                    {
                    case Value::kUndefined:
                        found = &GetClassType();
                        break;
                    case Value::kInstanceTraits:
                        found = &v.GetInstanceTraits();
                        break;
                    case Value::kClassTraits:
                        found = &v.GetClassTraits().GetInstanceTraits();
                        break;
                    default:
                        found = &Scaleform_GFx_AS3_VM_GetInstanceTraits(GetVM(), v);
                    }
                }

                return *found;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetInstanceTraits

// @f4 0x1420a73f0  Scaleform/gfx/as3/as3_traits.h:806
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_GetInstanceTraits {
struct Traits;

struct Traits
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    void* GetInstanceTraits();
};


void* Traits::GetInstanceTraits()
{
    return mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_GetInstanceTraits

// @f4 0x1420a7400  Scaleform/gfx/as3/as3_vm.cpp:4955
namespace ns_Scaleform_GFx_AS3_VM_GetInstanceTraits {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
class MemoryHeap;

template<class T, int Stat, class Policy>
class ArrayLH_POD
{
public:
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayLH : public ArrayLH_POD<T, Stat, Policy> {};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayLH_POD<T, Stat, Policy>
{
    MemoryHeap* pHeap;
};

template<class T, int Stat> struct AllocatorPagedCC {};
template<class T, int Shift, int Increment, int Stat>
class ArrayPagedCC
{
    AllocatorPagedCC<T, Stat> Allocator;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
    T DefaultValue;
};

namespace GFx { namespace AS3 {

class VM;
class Class;
namespace InstanceTraits { class Traits; class Thunk; }

template<class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class GASRefCountBase
{
public:
    void* pVtbl;                     // virtual table, slots not used here
    unsigned __int64 uiUnknown08;    // meaning unknown (ref-count base data)
    unsigned __int64 uiUnknown10;    // meaning unknown
    unsigned __int64 uiUnknown18;    // meaning unknown
    unsigned __int64 uiUnknown20;    // meaning unknown
};

class Slots
{
public:
    unsigned __int64 uiUnknown00;    // meaning unknown
    unsigned __int64 uiUnknown08;    // meaning unknown
    unsigned __int64 uiUnknown10;    // meaning unknown
    unsigned __int64 uiUnknown18;    // meaning unknown
    unsigned __int64 uiUnknown20;    // meaning unknown
    unsigned __int64 uiUnknown28;    // meaning unknown
};

class Traits : public GASRefCountBase, public Slots
{
public:
    unsigned __int64 FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    int TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    void* pVTable;                   // AutoPtr<VTable>: pointer
    bool bOwnsVTable;                // AutoPtr<VTable>: owner flag (reasoned name)
    void* InitScopeData;             // ArrayDH<Value>: data (reasoned name)
    unsigned __int64 InitScopeSize;  // ArrayDH<Value>: size (reasoned name)
    unsigned __int64 InitScopeCapacity;  // ArrayDH<Value>: capacity (reasoned name)
    void* InitScopeHeap;             // ArrayDH<Value>: heap (reasoned name)
};

class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const { return *pTraits; }

    SPtr<Traits> pTraits;
};

namespace ClassTraits {

class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

    SPtr<InstanceTraits::Traits> ITraits;
};

class Function : public Traits
{
public:
    SPtr<InstanceTraits::Thunk> ThunkTraits;                // read by GetThunkTraits
    SPtr<InstanceTraits::Traits> uiUnknownD8;               // meaning unknown
    SPtr<InstanceTraits::Traits> uiUnknownE0;               // meaning unknown
    SPtr<InstanceTraits::Traits> VTableIndTraits;           // guess: traits of method-slot values
};

} // namespace ClassTraits

namespace InstanceTraits { class Traits : public AS3::Traits {}; class Thunk : public Traits {}; }

class Value
{
public:
    // Reasoned kind names, from the traits each kind maps to.
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kVoid = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsObjectKind() const
    {
        KindType kind = GetKind();
        return (kind >= kObject && kind <= kThunkFunction) || kind == kString;
    }
    bool IsNull() const { return IsObjectKind() && value.pObject == 0; }

    unsigned long Flags;
    union Extra { void* uiUnknown00; /* meaning unknown */ } Bonus;
    union VU
    {
        void* pString;
        Object* pObject;
        Class* pClass;
        InstanceTraits::Traits* pInstanceTraits;
        ClassTraits::Traits* pClassTraits;
        struct { void* First; void* Second; } ObjectPair;    // two-word payload (sets the union size)
    } value;
};

class Class : public Object
{
public:
    ClassTraits::Traits& GetClassTraits() const { return static_cast<ClassTraits::Traits&>(GetTraits()); }
};

class ValueStack
{
    struct Page;
    Value* Top;
    Value* Base;
    Page* CurrentPage;
    Page* uiUnknown18; // meaning unknown
};

class ValueRegisterFile
{
    struct Page;
    unsigned short Size;
    Value* Registers;
    unsigned uiUnknown10; // meaning unknown
    Page* CurrentPage;
    Page* uiUnknown20; // meaning unknown
};

class VMAbcFile;
class CallFrame
{
    bool uiUnknown00; // meaning unknown
    bool uiUnknown01; // meaning unknown
    UPInt SavedScopeSize;
    UPInt uiUnknown10; // meaning unknown
    ValueRegisterFile* Registers;
    MemoryHeap* Heap;
    VMAbcFile* File;
    int MethodBodyIndex;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* SavedScope;
    uintptr_t uiUnknown40; // meaning unknown
    ArrayDH<Value, 2, ArrayDefaultPolicy>* ScopeStack;
    Value* SavedTop;
    void* uiUnknown58; // meaning unknown
    Value* SavedBase;
    Value Invoker;
};

class StringManager;
class FlashUI;
class ASRefCountCollector;
class XMLSupport;
class VMAppDomain;
namespace Instances { namespace fl { class Namespace; class GlobalObject; } }

class VM
{
public:
    virtual ~VM();
    InstanceTraits::Traits& GetInstanceTraits(const Value& v) const;

private:
    struct GCGuard { ASRefCountCollector* Collector; };
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    // Class traits members are declared with their common base type; only the ones read here matter.
    SPtr<ClassTraits::Traits> TraitsClassClass;
    SPtr<ClassTraits::Traits> TraitsObject;
    SPtr<ClassTraits::Traits> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::Traits> TraitsBoolean;
    SPtr<ClassTraits::Traits> TraitsNumber;
    SPtr<ClassTraits::Traits> TraitsInt;
    SPtr<ClassTraits::Traits> TraitsUint;
    SPtr<ClassTraits::Traits> TraitsString;
    SPtr<ClassTraits::Traits> TraitsArray;
    SPtr<ClassTraits::Traits> TraitsQName;
    SPtr<ClassTraits::Traits> TraitsCatch;
    SPtr<ClassTraits::Traits> TraitsVector;
    SPtr<ClassTraits::Traits> TraitsVector_int;
    SPtr<ClassTraits::Traits> TraitsVector_uint;
    SPtr<ClassTraits::Traits> TraitsVector_Number;
    SPtr<ClassTraits::Traits> TraitsVector_String;
    SPtr<ClassTraits::Traits> TraitsApplicationDomain;
    SPtr<ClassTraits::Traits> TraitsDomain;
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
};

// src: reasoned name: Tracer::GetInstanceTraits(const Value&) tail-calls it with the VM; it sits
// between ClassTraits::Traits::GetInstanceTraits and ConstPool::GetInt in the name-sorted code.
InstanceTraits::Traits& VM::GetInstanceTraits(const Value& v) const
{
    switch (v.GetKind())
    {
    case Value::kBoolean:
        return TraitsBoolean->GetInstanceTraits();
    case Value::kInt:
        return TraitsInt->GetInstanceTraits();
    case Value::kUInt:
        return TraitsUint->GetInstanceTraits();
    case Value::kNumber:
        return TraitsNumber->GetInstanceTraits();
    case Value::kString:
        if (v.value.pString)
            return TraitsString->GetInstanceTraits();
        return TraitsObject->GetInstanceTraits();
    case Value::kNamespace:
        return TraitsNamespace->GetInstanceTraits();
    case Value::kObject:
    case Value::kFunction:
    case Value::kThunkFunction:
        if (v.IsNull())
            return TraitsObject->GetInstanceTraits();
        return static_cast<InstanceTraits::Traits&>(v.value.pObject->GetTraits());
    case Value::kClass:
        if (v.IsNull())
            return TraitsObject->GetInstanceTraits();
        return v.value.pClass->GetClassTraits().GetInstanceTraits();
    case Value::kThunk:
    case Value::kThunkClosure:
        return *TraitsFunction->ThunkTraits;
    case Value::kVTableInd:
    case Value::kVTableIndClosure:
        return *TraitsFunction->VTableIndTraits;
    case Value::kInstanceTraits:
        return *v.value.pInstanceTraits;
    case Value::kClassTraits:
        if (v.value.pClassTraits->ITraits.GetPtr())
            return v.value.pClassTraits->GetInstanceTraits();
        break;
    default:
        break;
    }
    return *TraitsVoid;
}

}} // namespace GFx::AS3
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_GetInstanceTraits

// @f4 0x1420a7560  Scaleform/gfx/as3/as3_value.h:1191
// Returns the pointer field at offset 0x10. Name unknown.
struct Scaleform_GFx_AS3_Value_GetInstanceTraits_Object
{
    void* pField00;  // 00
    void* pField08;  // 08
    void* pField10;  // 10
};

void* Scaleform_GFx_AS3_Value_GetInstanceTraits(const Scaleform_GFx_AS3_Value_GetInstanceTraits_Object* apObject)
{
    return apObject->pField10;
}

// @f4 0x1420a7570  Scaleform/gfx/as3/obj/as3_obj_function.h:579
namespace ns_Scaleform_GFx_AS3_Instances_Function_GetInstanceTraitsFunction {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Function
{
    uint64_t unk00; // 000
    uint64_t _pRCC; // 008
    uint64_t pNext; // 010
    uint64_t pPrev; // 018
    uint64_t unk20; // 020
    uint64_t pTraits; // 028
    uint64_t GetInstanceTraitsFunction();
};

uint64_t Function::GetInstanceTraitsFunction()
{
    return pTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_GetInstanceTraitsFunction

// @f4 0x1420a7580  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:408
namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_GetInt {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {

// Integer constants of an ABC constant pool, stored as a plain array.
struct ConstIntArray
{
    long*         Data;
    unsigned long Size;
    unsigned long Policy;
};

class ConstPool
{
public:
    long GetInt(unsigned __int64 ind) const;

    unsigned long        DoubleCount;
    const unsigned char* Doubles;
    ConstIntArray        ConstInt;
};

// src: PC_PDB_2019 0x1420a7580
// Returns integer constant number ind of the pool.
long ConstPool::GetInt(unsigned __int64 ind) const
{
    return ConstInt.Data[ind];
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_GetInt

// @f4 0x1420a7590  Scaleform/gfx/as3/as3_avminteractiveobj.h:70
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetIntObj {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class AvmInteractiveObj {
public:
    void* unk00;
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
    void* pDispObj;
    void* Scaleform_GFx_AS3_AvmInteractiveObj_GetIntObj();
};

void* AvmInteractiveObj::Scaleform_GFx_AS3_AvmInteractiveObj_GetIntObj() {
    return pDispObj;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetIntObj

// @f4 0x1420a75a0  Scaleform/gfx/as3/abc/AS3_Abc.h:974
namespace ns_Scaleform_GFx_AS3_Abc_Instance_GetInterfaces {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class Instance { public:
 class Interfaces { public: unsigned __int64 info[3]; };
 unsigned __int64 baseCode[4]; unsigned char flags; long name_ind, super_name_ind, protected_namespace_ind;
 Interfaces implemented_interfaces;
 const Interfaces& GetInterfaces() const;
};
// src: PC_PDB_2019 0x1420a75a0
const Instance::Interfaces& Instance::GetInterfaces() const { return implemented_interfaces; }
} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_Instance_GetInterfaces

// @f4 0x1420a75b0  Scaleform/gfx/as3/as3_vm.h:2308
namespace ns_Scaleform_GFx_AS3_VM_GetInternedNamespace_NamespaceInfo {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void Scaleform_GFx_AS3_VM_GetInternedNamespace_StringDataPtr(void*, int, void*);

void Scaleform_GFx_AS3_VM_GetInternedNamespace_NamespaceInfo(void* apArg1, Object* ni)
{
    Scaleform_GFx_AS3_VM_GetInternedNamespace_StringDataPtr(apArg1, ni->m0, &ni->m8);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetInternedNamespace_NamespaceInfo

// @f4 0x1420a75c0  Scaleform/gfx/as3/as3_vm.cpp:4644
namespace ns_Scaleform_GFx_AS3_VM_GetInternedNamespace_ASString {
struct ASString;
struct Object2;
struct VM;
struct Namespace;

struct ASString
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct VM
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
    uint8_t pad1b0[0x30];
    Namespace* m1e0; // +0x1e0
    void* GetInternedNamespace(int apArg2, ASString* apArg3);
};

struct Namespace
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

extern int v_AS3_All;
extern int S9_AS3_All;
extern void* v_Bonus_pWeakProxy_AS3_All;
void* Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance(void*, int, ASString*, void*);
void atexit_atonexit(void (*)(), int, ASString*);
void atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

void* VM::GetInternedNamespace(int kind, ASString* uri)
{
    if (uri->m0->m20 == 0 && kind == Scaleform::GFx::AS3::Abc::NS_Public)
    {
        return m1a8;
    }
    void* value3 = m1e0->mc8;
    if ((S9_AS3_All & 1) == 0)
    {
        void* value = m1e0->mc8;
        S9_AS3_All = S9_AS3_All | 1;
        v_AS3_All = 0;
        v_Bonus_pWeakProxy_AS3_All = 0;
        atexit_atonexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v, kind, uri);
        value3 = value;
    }
    return Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance(value3, kind, uri, &v_AS3_All);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetInternedNamespace_ASString

// @f4 0x1420a7660  Scaleform/gfx/as3/as3_vm.cpp:4660
namespace ns_Scaleform_GFx_AS3_VM_GetInternedNamespace_StringDataPtr {
struct ASStringNode
{
    char m_padding[0x18];
    int m_refCount;
    char m_padding2[4];
    int m_flags;
};

struct StringDataPtr
{
    const char* m_data;
    unsigned __int64 m_length;
};

struct Namespace
{
    char m_padding[0x10];
};

struct TraitsManager
{
    char m_padding[0x10];
};

struct VM
{
    char m_padding[0x10];
    void* m_stringManagerHolder;
    char m_padding2[0x1a8 - 0x18];
    Namespace* m_defaultNamespace;
    char m_padding3[0x1e0 - 0x1b0];
    TraitsManager* m_traitsHolder;
    Namespace& GetInternedNamespace(int kind, const StringDataPtr& text);
};

extern "C" ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* manager, const char* text, unsigned __int64 length);
extern "C" Namespace& Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance(TraitsManager* traits, int kind, ASStringNode** node, void* fallback);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern "C" void atexit_atonexit(const void* fn);
extern "C" char atexit_Scaleform_GFx_AS3_Value_GetUndefined_v_address;

extern "C" unsigned int S9_AS3_All;
extern "C" unsigned int v_AS3_All;
extern "C" unsigned __int64 v_Bonus_pWeakProxy_AS3_All;

static inline void retainNode(ASStringNode* node)
{
    ++node->m_refCount;
}

static inline bool nodeHasFlags(ASStringNode* node)
{
    return node->m_flags != 0;
}

static inline void releaseNode(ASStringNode* node)
{
    if (--node->m_refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
}

// src: PC_PDB_2019 0x1420a7660
Namespace&VM::GetInternedNamespace(int kind, const StringDataPtr& uri)
{
    void* manager = *(void**)((char*)m_stringManagerHolder + 0x208);
    ASStringNode* node = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(manager, uri.m_data, uri.m_length);
    ASStringNode** slot = &node;
    retainNode(*slot);
    Namespace* result;
    if (nodeHasFlags(node) || kind != Scaleform::GFx::AS3::Abc::NS_Public)
    {
        TraitsManager* traits = *(TraitsManager**)((char*)m_traitsHolder + 0xc8);
        if (!(S9_AS3_All & 1))
        {
            S9_AS3_All |= 1;
            v_AS3_All = 0;
            v_Bonus_pWeakProxy_AS3_All = 0;
            atexit_atonexit(&atexit_Scaleform_GFx_AS3_Value_GetUndefined_v_address);
        }
        result = &Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance(traits, kind, slot, &v_AS3_All);
    }
    else
    {
        result = m_defaultNamespace;
    }
    releaseNode(node);
    return *result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetInternedNamespace_StringDataPtr

// @f4 0x1420a7720  Scaleform/gfx/as3/as3_vm.cpp:4654
namespace ns_Scaleform_GFx_AS3_VM_GetInternedNamespace_char {
extern "C" int atexit(void (*func)());

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    char pad00[0x18];
    int RefCount;
    char pad1c[4];
    int Flags;
};

struct ASStringManager
{
    char pad00[0x208];
    ASStringManager* StringManager;
};

namespace AS3
{
namespace Abc
{
enum class NamespaceKind : int
{
    Namespace = 8,
    PackageNamespace = 16,
    PackageInternalNs = 24,
    ProtectedNamespace = 32,
    ExplicitNamespace = 40,
    StaticProtectedNs = 48,
    PrivateNs = 56
};
}

namespace Instances
{
namespace fl
{
class Namespace
{
};
}
}

namespace InstanceTraits
{
namespace fl
{
class Namespace
{
};
}
}

class VMAppDomain
{
 public:
    char pad00[0xc8];
    InstanceTraits::fl::Namespace* TraitsNamespace;
};

class VM
{
 public:
    char pad00[0x10];
    ASStringManager* StringManagerRef;
    char pad18[0x190];
    Instances::fl::Namespace* PublicNamespace;
    char pad1b0[0x30];
    VMAppDomain* CurrentDomain;

    Instances::fl::Namespace& GetInternedNamespace(Abc::NamespaceKind kind, const char* name) const;
};
}
}
}

extern const char str_empty[];
extern int S9_AS3_All;
extern int v_AS3_All;
extern uint64_t v_Bonus_pWeakProxy_AS3_All;
extern "C" void atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();
extern "C" Scaleform::GFx::ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char(Scaleform::GFx::ASStringManager* manager, const char* text);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);
extern "C" Scaleform::GFx::AS3::Instances::fl::Namespace& Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance(Scaleform::GFx::AS3::InstanceTraits::fl::Namespace* traits, Scaleform::GFx::AS3::Abc::NamespaceKind kind, Scaleform::GFx::ASStringNode** node, int* value);

// src: PC_PDB_2019 0x1420a7720
Scaleform::GFx::AS3::Instances::fl::Namespace& Scaleform::GFx::AS3::VM::GetInternedNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind kind, const char* name) const
{
    ASStringManager* stringManager = StringManagerRef->StringManager;
    int kindValue = static_cast<int>(kind);
    VM* self = const_cast<VM*>(this);
    ASStringNode* node = Scaleform_GFx_ASStringManager_CreateStringNode_char(stringManager, name ? name : str_empty);
    ASStringNode** nodeSlot = &node;
    ++node->RefCount;

    Instances::fl::Namespace* result;
    if (node->Flags != 0 || kindValue != 0)
    {
        VMAppDomain* domain = self->CurrentDomain;
        InstanceTraits::fl::Namespace* traits = domain->TraitsNamespace;
        int flags = S9_AS3_All;
        if (!(flags & 1))
        {
            S9_AS3_All = flags | 1;
            v_AS3_All = 0;
            v_Bonus_pWeakProxy_AS3_All = 0;
            atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
        }
        result = &Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_GetInternedInstance(traits, kind, nodeSlot, &v_AS3_All);
        self = const_cast<VM*>(this);
    }
    else
    {
        result = self->PublicNamespace;
    }

    ASStringNode* cleanupNode = *nodeSlot;
    if (--cleanupNode->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(cleanupNode);
    return *result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetInternedNamespace_char

// @f4 0x1420a77e0  Scaleform/gfx/as3/as3_vm.cpp:477
namespace ns_Scaleform_GFx_AS3_VMFile_GetInternedNamespace_Abc {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Abc {
struct Multiname
{
    int Ind;
    int NextIndex;
    int NameIndex;
    unsigned int Kind;
};
}

namespace Instances {
namespace fl {
class Namespace
{
public:
    char pad0[0x20];
    unsigned int refCount;
    char pad1[0x48];

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();  // src: PC_PDB_2019 0x1420c6790
};
}
}

struct SPtrNamespace
{
    Instances::fl::Namespace* ptr;
};

struct NodeRef
{
    const void* key;
    SPtrNamespace* value;
};

struct HashNamespaceSet
{
    SPtrNamespace* Scaleform_GFx_AS3_AbcMultinameHash_Get_uint64(unsigned __int64 ind, int idx);  // src: PC_PDB_2019 0x14209fe30
    void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_7(void* p, const NodeRef& ref, unsigned __int64 hash);  // src: PC_PDB_2019 0x142056c30
};

struct VMFile
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual SPtrNamespace* createNamespace(void* out, const Abc::Multiname& mn) = 0;

    char pad[0x30];
    HashNamespaceSet IntNamespaces;

    Instances::fl::Namespace& GetInternedNamespace(const Abc::Multiname& mn);
};

// src: PC_PDB_2019 0x1420a77e0
Instances::fl::Namespace& VMFile::GetInternedNamespace(const Abc::Multiname& mn)
{
    SPtrNamespace* found = 0;
    switch (mn.Kind & 3)
    {
    case 0:
    case 1:
        found = IntNamespaces.Scaleform_GFx_AS3_AbcMultinameHash_Get_uint64(mn.Ind, mn.NextIndex);
        break;
    default:
        break;
    }
    if (!found)
    {
        void* out;
        SPtrNamespace ns = *createNamespace(&out, mn);
        HashNamespaceSet* ints = &IntNamespaces;

        struct Key
        {
            __int64 ind;
            __int64 idx;
        } key = { (__int64)mn.Ind, (__int64)mn.NextIndex };

        NodeRef ref = { &key, &ns };

        unsigned __int64 hash = 0x1505;
        int i = 16;
        while (i)
        {
            --i;
            hash = hash * 0x1003f + ((const unsigned char*)&key)[i];
        }

        ints->Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_7(ints, ref, hash);

        Instances::fl::Namespace* p = ns.ptr;
        if (p)
        {
            if ((((unsigned __int64)p) & 1) == 0)
            {
                unsigned int count = p->refCount;
                if ((count & 0x3fffff) != 0)
                {
                    p->refCount = count - 1;
                    p->Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
                }
            }
        }

        switch (mn.Kind & 3)
        {
        case 0:
        case 1:
            found = IntNamespaces.Scaleform_GFx_AS3_AbcMultinameHash_Get_uint64(mn.Ind, mn.NextIndex);
            break;
        default:
            found = 0;
            break;
        }
    }
    return *found->ptr;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VMFile_GetInternedNamespace_Abc

// @f4 0x1420a7be0  Scaleform/gfx/GFx_ImageResource.h:192
namespace ns_Scaleform_GFx_ImageResource_GetKey {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void Scaleform_GFx_ResourceKey_ctor(void*, void*);

void* Scaleform_GFx_ImageResource_GetKey(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_ResourceKey_ctor(apArg2, &apArg1->m50);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_ImageResource_GetKey

// @f4 0x1420a7c00  Scaleform/gfx/GFx_Resource.h:456
void Scaleform_GFx_ResourceKey_ctor_2(void*, void*);

void* Scaleform_GFx_Resource_GetKey(void* apArg1, void* apArg2)
{
    Scaleform_GFx_ResourceKey_ctor_2(apArg2, apArg2);
    return apArg2;
}

// @f4 0x1420a7cd0  Scaleform/gfx/GFx_InteractiveObject.h:388
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_InteractiveObject_GetLabeledFrame()
{
    return false;
}

// @f4 0x1420a7ce0  Scaleform/gfx/as3/as3_avmstage.cpp:416
namespace ns_Scaleform_GFx_AS3_Stage_GetLabeledFrame {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct InteractiveObject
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
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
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
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual bool unknown360(char const*, unsigned int*, bool);
};

struct Stage
{
    uint8_t unknown000[0x110];
    InteractiveObject* object;
};

bool Scaleform_GFx_AS3_Stage_GetLabeledFrame(Stage* stage, char const* plabel, unsigned int* frameNumber, bool translateNumbers)
{
    InteractiveObject* object = stage->object;
    if (object != nullptr)
        return object->unknown360(plabel, frameNumber, translateNumbers);
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_GetLabeledFrame

// @f4 0x1420a7d00  Scaleform/kernel/sf_list.h:146
namespace ns_Scaleform_List_GetLast_GFx {
struct Obj
{
    __int64 f;
};

__int64 Scaleform_List_GetLast_GFx(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_List_GetLast_GFx

// @f4 0x1420a7d10  Scaleform/gfx/GFx_Input.h:407
namespace ns_Scaleform_GFx_MouseState_GetLastPosition {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* Scaleform_GFx_MouseState_GetLastPosition(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m38;
    apArg2->m4 = apArg1->m3c;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MouseState_GetLastPosition

// @f4 0x1420a7d20  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h:195
struct ByteArray
{
    char pad[72];
    int Length;
    int GetLength();
};

int ByteArray::GetLength()
{
    return Length;
}

// @f4 0x1420a7d30  Scaleform/gfx/GFx_Sprite.h:60
namespace ns_Scaleform_GFx_AvmSpriteBase_GetLevel {
// src: PC_PDB_2019 0x1420a7d30
namespace Scaleform {
namespace GFx {
class AvmSpriteBase {
public:
    virtual int GetLevel() const;
};
}
}

int Scaleform::GFx::AvmSpriteBase::GetLevel() const
{
    return -1;
}
}   // namespace ns_Scaleform_GFx_AvmSpriteBase_GetLevel

// @f4 0x1420a7d40  Scaleform/kernel/SF_MemoryHeap.h:387
namespace ns_Scaleform_MemoryHeap_GetLimit {
namespace Scaleform {
class MemoryHeap {
public:
    unsigned __int64 GetLimit() const;
};
}

unsigned __int64 Scaleform::MemoryHeap::GetLimit() const
{
    return *reinterpret_cast<const unsigned __int64*>(reinterpret_cast<const char*>(this) + 0x60);
}
}   // namespace ns_Scaleform_MemoryHeap_GetLimit

// @f4 0x1420a7d50  Scaleform/gfx/GFx_MovieDef.h:1465
namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadFlags {
struct MovieDefImpl;
struct Object2;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
    int GetLoadFlags();
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int MovieDefImpl::GetLoadFlags()
{
    return m38->m28;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadFlags

// @f4 0x1420a7d60  Scaleform/gfx/GFx_PlayerImpl.h:871
namespace ns_Scaleform_GFx_MovieImpl_GetLoaderImpl {
struct MovieImpl;
struct Object2;

struct MovieImpl
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    void* GetLoaderImpl();
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};


void* MovieImpl::GetLoaderImpl()
{
    return m48->m28;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetLoaderImpl

// @f4 0x1420a7d70  Scaleform/gfx/as3/as3_avmstage.cpp:47
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_GFx_AS3_FrameCounter_GetLoadingFrame()
{
    return 1;
}

// @f4 0x1420a7d80  Scaleform/gfx/GFx_InteractiveObject.h:394
namespace ns_Scaleform_GFx_InteractiveObject_GetLoadingFrame {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_InteractiveObject_GetLoadingFrame();
};

int BGSActionData::Scaleform_GFx_InteractiveObject_GetLoadingFrame() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetLoadingFrame

// @f4 0x1420a7d90  Scaleform/gfx/as3/as3_avmstage.h:69
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_GFx_AS3_Stage_GetLoadingFrame()
{
    return 1;
}

// @f4 0x1420a7da0  Scaleform/gfx/as3/obj/as3_obj_qname.h:118
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetLocalName {
namespace Scaleform { namespace GFx { class ASString; } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class QName {
public:
    class Scaleform::GFx::ASString const & GetLocalName() const;
};
}
}
}
}
}

class Scaleform::GFx::ASString const & Scaleform::GFx::AS3::Instances::fl::QName::GetLocalName() const
{
    return *reinterpret_cast<class Scaleform::GFx::ASString const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetLocalName

// @f4 0x1420a7db0  Scaleform/gfx/GFx_MovieDef.h:1115
namespace ns_Scaleform_GFx_LoadStates_GetLog {
struct Log;

struct LogState
{
    uint8_t pad0[0x20];
    Log* pLog;
};

struct LoadStates
{
    uint8_t pad0[0x18];
    LogState* pLog;

    Log* GetLog() const;
};

Log* Scaleform_Log_GetGlobalLog();

Log* LoadStates::GetLog() const
{
    if (pLog != 0)
    {
        if (pLog->pLog != 0)
        {
            return pLog->pLog;
        }
        return Scaleform_Log_GetGlobalLog();
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_LoadStates_GetLog

// @f4 0x1420a7dd0  Scaleform/gfx/GFx_Log.h:240
namespace ns_Scaleform_GFx_LogState_GetLog {
// src: PC_PDB_2019 0x1420a7dd0
//
// Scaleform::GFx::LogState::GetLog: the log the state holds, or what the log
// base hands back when nothing has been cached yet.

namespace Scaleform
{
	class Log;

	namespace GFx
	{
		class LogState;

		// The log a state falls back to while it has none of its own.
		Log* Scaleform_Log_GetGlobalLog(const LogState* a_pState);

		// A reference-counted pointer to an engine object.
		template <class T>
		class Ptr
		{
		public:
			operator T*() const
			{
				return m_pObject;
			}

			T* m_pObject;
		};

		class LogState
		{
		public:
			Log* GetLog() const;

			char     m_pad[0x20];   // the state header and the log base
			Ptr<Log> pLog;          // +0x20
		};
	}
}

Scaleform::Log* Scaleform::GFx::LogState::GetLog() const
{
	if (pLog)
		return pLog;
	return Scaleform_Log_GetGlobalLog(this);
}
}   // namespace ns_Scaleform_GFx_LogState_GetLog

// @f4 0x1420a7de0  Scaleform/gfx/as3/as3_movieroot.h:700
namespace ns_Scaleform_GFx_AS3_MovieRoot_GetLog {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct MovieRoot;
struct Object2;
struct Object3;

struct MovieRoot
{
    void* GetLog() const;
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

void* Scaleform_RefCountImpl_Release(void*);
Object3* Scaleform_GFx_StateBag_GetLog(void*, void*);

// src: PC_PDB_2019 0x1420a7de0
void* MovieRoot::GetLog() const
{
    void* tmp;
    Object3* result = (Object3*)(Scaleform_GFx_StateBag_GetLog(&this->m10->m10, &tmp));
    void* value4 = result->m0;
    if (tmp != 0)
    {
        void* value2 = result->m0;
        Scaleform_RefCountImpl_Release(tmp);
        value4 = value2;
    }
    return value4;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GetLog

// @f4 0x1420a7e30  Scaleform/gfx/as3/as3_movieroot.h:701
namespace ns_Scaleform_GFx_AS3_MovieRoot_GetLogState {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void* Scaleform_GFx_StateBag_GetLogState(void* bag, void** out);

struct RefCountVImpl { void Release() { Scaleform_RefCountImpl_Release(this); } };
struct LogState { void* data; };

struct StateBag {
    void* GetLogState(RefCountVImpl** out) { return Scaleform_GFx_StateBag_GetLogState(this, (void**)out); }
};

// The context at MovieRoot+0x10 contains the state bag at +0x10.
struct RootContext {
    void* unk00;
    void* unk08;
    StateBag bag;
};

struct MovieRoot {
    void* unk00;
    void* unk08;
    RootContext* ctx;
    LogState* GetLogState();
};

// Returns the log state held by the movie root's state bag.
LogState* MovieRoot::GetLogState()
{
    RefCountVImpl* holder;
    StateBag* bag = &ctx->bag;
    LogState** result = (LogState**)bag->GetLogState(&holder);
    LogState* state = *result;
    if (holder) holder->Release();
    return state;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GetLogState

// @f4 0x1420a7eb0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:964
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetMatrix3D {
// The scale applied to the translation column of a 3D matrix value.
extern const float real_3d4ccccd;

namespace Scaleform
{
namespace Render
{
template <class T> struct Matrix3x4Data
{
    T M[3][4];
};

template <class T> struct Matrix3x4 : Matrix3x4Data<T>
{
};
} // namespace Render

namespace GFx
{
class Value
{
public:
    class ObjectInterface;
};

// src: reasoned - the matrix source behind a value, called through its vtable
struct MatrixProvider;
struct MatrixProviderVtbl
{
    void* unknown00[4];
    const Render::Matrix3x4<float>* (*GetMatrix)(const MatrixProvider* pthis);
};

struct MatrixProvider
{
    const MatrixProviderVtbl* pVtbl;
};

// src: reasoned - the AS3 object a value refers to, as far as this query reads it
struct AS3ValueObject
{
    unsigned char unknown00[0x70];
    unsigned char Flags;          // +0x70
    unsigned char unknown71[7];
    int Type;                     // +0x78
};

// src: reasoned - the object pointers carried by a value's payload
struct ValueData
{
    unsigned char unknown00[0x28];
    AS3ValueObject* pObject;      // +0x28
    unsigned char unknown30[0x30];
    MatrixProvider* pSource;      // +0x60
};

class Value::ObjectInterface
{
public:
    // src: PC_PDB_2019 0x1420a7eb0
    bool GetMatrix3D(void* pdata, Render::Matrix3x4<float>* pmat) const;
};

bool Value::ObjectInterface::GetMatrix3D(void* pdata, Render::Matrix3x4<float>* pmat) const
{
    const ValueData* pvalue = static_cast<const ValueData*>(pdata);
    const AS3ValueObject* pobject = pvalue->pObject;

    bool is3D = (pobject->Flags & 0x20) == 0;
    if ((unsigned int)(pobject->Type - 17) >= 0xC || !is3D)
        return false;

    const MatrixProvider* psource = pvalue->pSource;
    const Render::Matrix3x4<float>* psrc = psource->pVtbl->GetMatrix(psource);

    const float scale = real_3d4ccccd;
    Render::Matrix3x4<float> result = *psrc;
    result.M[0][3] = result.M[0][3] * scale;
    result.M[1][3] = result.M[1][3] * scale;
    result.M[2][3] = result.M[2][3] * scale;
    *pmat = result;
    return true;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetMatrix3D

// @f4 0x1420a7ff0  Scaleform/render/Render_Image.h:1479
namespace ns_Scaleform_Render_ImageDelegate_GetMatrix {
struct Object;
struct Image;

struct Object
{
    uint8_t pad0[0x28];
    Image* m28; // +0x28
};

struct Image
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
};


void Scaleform_Render_ImageDelegate_GetMatrix(Object* apArg1)
{
    apArg1->m28->vf14();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetMatrix

// @f4 0x1420a8000  Scaleform/render/Render_Image.h:1482
namespace ns_Scaleform_Render_ImageDelegate_GetMatrixInverse {
struct Image
{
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
};

struct ImageDelegate
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Image* inner;
};

void Scaleform_Render_ImageDelegate_GetMatrixInverse(ImageDelegate* obj)
{
    obj->inner->unk80();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetMatrixInverse

// @f4 0x1420a8010  Scaleform/gfx/as3/as3_value.h:226
namespace ns_Scaleform_GFx_AS3_ThunkInfo_GetMaxArgNum {
// src: PC_PDB_2019 0x1420a8010
//
// Returns the number of arguments this thunk accepts.

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            struct ThunkInfo {
                void* Method;                // +0x00
                const void** ArgType;        // +0x08
                const char* Name;            // +0x10
                const char* NamespaceName;   // +0x18
                unsigned __int64 NsKind : 4;      // +0x20
                unsigned __int64 CodeType_ : 2;
                unsigned __int64 MinArgNum_ : 3;
                unsigned __int64 MaxArgNum_ : 12;
                unsigned __int64 Ellipsis_ : 1;
                unsigned __int64 DefArgNum_ : 10;
                const void* DefArgValue;     // +0x28

                unsigned __int64 GetMaxArgNum() const;
            };
        }
    }
}

unsigned __int64 Scaleform::GFx::AS3::ThunkInfo::GetMaxArgNum() const
{
    return MaxArgNum_;
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkInfo_GetMaxArgNum

// @f4 0x1420a8020  Scaleform/gfx/as3/abc/AS3_Abc.h:1560
namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_GetMaxLocalRegisterIndex {
struct MethodBodyInfo
{
    char pad[32];
    int local_reg_count;
    int GetMaxLocalRegisterIndex();
};

int MethodBodyInfo::GetMaxLocalRegisterIndex()
{
    return local_reg_count;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_GetMaxLocalRegisterIndex

// @f4 0x1420a8030  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:79
namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_GetMaxParamNum {
namespace Scaleform { namespace GFx { namespace AS3 {
class UserDefinedFunction { public: virtual unsigned long GetMaxParamNum() const; };
// src: PC_PDB_2019 0x1420a8030
unsigned long UserDefinedFunction::GetMaxParamNum() const { return 4095; }
} } }
}   // namespace ns_Scaleform_GFx_AS3_UserDefinedFunction_GetMaxParamNum

// @f4 0x1420a8040  Scaleform/gfx/as3/abc/AS3_Abc.h:1556
namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_GetMaxStackSize {
struct MethodBodyInfo
{
    char pad[28];
    int max_stack;
    int GetMaxStackSize();
};

int MethodBodyInfo::GetMaxStackSize()
{
    return max_stack;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_GetMaxStackSize

// @f4 0x1420a8050  Scaleform/gfx/as3/as3_traits.h:402
namespace ns_Scaleform_GFx_AS3_Traits_GetMemSize {
// src: PC_PDB_2019 0x1420a8050
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
public:
    unsigned int GetMemSize() const;
};
}
}
}

unsigned int Scaleform::GFx::AS3::Traits::GetMemSize() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x68);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetMemSize

// @f4 0x1420a8560  Scaleform/gfx/as3/as3_movieroot.h:847
// Stand-in for the object whose word at offset 0x40 this accessor reads.
struct AccessorTarget {
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
    uint64_t unk20; // +0x20
    uint64_t unk28; // +0x28
    uint64_t unk30; // +0x30
    uint64_t unk38; // +0x38
    uint64_t unk40; // +0x40
};

uint64_t Scaleform_GFx_AS3_MovieRoot_GetMemoryContext(AccessorTarget* self) {
    return self->unk40;
}

// @f4 0x1420a8570  Scaleform/gfx/as3/as3_vm.h:1980
// Getter returning the qword field at offset 0x30 of the object.
struct TargetObj {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint64_t unk30;
};

uint64_t Scaleform_GFx_AS3_VM_GetMemoryHeap(TargetObj* p) { return p->unk30; }

// @f4 0x1420a8580  Scaleform/kernel/SF_MsgFormat.h:1013
struct MsgFormat;

struct MsgFormat
{
    uint8_t pad0[0x1e0];
    unsigned char m1e0; // +0x1e0
    void* GetMemoryPool();
};


void* MsgFormat::GetMemoryPool()
{
    return &m1e0;
}

// @f4 0x1420a8590  Scaleform/gfx/as3/as3_vm.h:1690
namespace ns_Scaleform_GFx_AS3_VM_Error_GetMessageA {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* Scaleform_GFx_AS3_VM_Error_GetMessageA(Object* object)
{
    return &object->unk08;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_Error_GetMessageA

// @f4 0x1420a85a0  Scaleform/gfx/as3/abc/AS3_Abc.h:756
namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_GetMetaInfo {
// src: PC_PDB_2019 0x1420a85a0

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {

class TraitInfo {
public:
    class MetaInfo { public:
        long info;
    };

    unsigned char kind;      // 0
    long name_ind;           // 4
    long SlotId;             // 8
    long Ind;                // 12
    long default_value_lo;   // 16
    long default_value_hi;   // 20
    MetaInfo meta_info;      // 24

    MetaInfo const& GetMetaInfo() const;
};

TraitInfo::MetaInfo const& TraitInfo::GetMetaInfo() const
{
    return meta_info;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_GetMetaInfo

// @f4 0x1420a85b0  Scaleform/gfx/as3/abc/AS3_Abc.h:1691
namespace ns_Scaleform_GFx_AS3_Abc_File_GetMetadata {
struct File;

struct File
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
    void* GetMetadata();
};


void* File::GetMetadata()
{
    return &mf8;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_File_GetMetadata

// @f4 0x1420a85c0  Scaleform/gfx/as3/as3_vm.h:498
namespace ns_Scaleform_GFx_AS3_VMAbcFile_GetMetadata {
struct VMAbcFile;
struct Object2;

struct VMAbcFile
{
    uint8_t pad0[0x98];
    Object2* m98; // +0x98
    void* GetMetadata();
};

struct Object2
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
};


void* VMAbcFile::GetMetadata()
{
    return &m98->mf8;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_GetMetadata

// @f4 0x1420a8820  Scaleform/render/Render_Image.h:1475
namespace ns_Scaleform_Render_ImageDelegate_GetMipmapCount {
struct ImageDelegate;
struct ImageBase;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    ImageBase* pImage; // +0x28
};

struct ImageBase
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};


void Scaleform_Render_ImageDelegate_GetMipmapCount(ImageDelegate* apArg1)
{
    apArg1->pImage->vf7();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetMipmapCount

// @f4 0x1420a8830  Scaleform/render/Render_TreeShape.h:81
namespace ns_Scaleform_Render_TreeShape_GetMorphRatio {
struct HeapPageLookup;

struct HeapRegion {
    uint8_t unk00[0x20];
    HeapPageLookup* lookup;
};

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapSlotOwner {
    uint8_t unk00[0x98];
    float value;
};

float Scaleform_Render_TreeShape_GetMorphRatio(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner* owner = (HeapSlotOwner*)region->lookup->slots[(uint32_t)index];
    return owner->value;
}
}   // namespace ns_Scaleform_Render_TreeShape_GetMorphRatio

// @f4 0x1420a8870  Scaleform/gfx/as3/as3_movieroot.cpp:4374
namespace ns_Scaleform_GFx_AS3_MovieRoot_GetMouseCursorType {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    void* pNode;
};

class MouseState {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    unsigned int CursorType;
    unsigned int uiUnknown44;
    void* pUnknown48;

    unsigned int GetCursorType() const { return CursorType; }
};

class MovieImpl {
public:
    enum {
        GFX_MAX_MICE_SUPPORTED = 1,
        MouseStateOffset = 0x21D0
    };

    // The mouse states sit at +0x21D0, past members not modelled here.
    MouseState* GetMouseState(unsigned int mouseIndex) {
        if (mouseIndex >= GFX_MAX_MICE_SUPPORTED) {
            return 0;
        }
        return reinterpret_cast<MouseState*>(reinterpret_cast<char*>(this) + MouseStateOffset) + mouseIndex;
    }
};

class ASMovieRootBase {
public:
    virtual ~ASMovieRootBase();

    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    int RefCount;
    MovieImpl* pMovieImpl;
};

namespace AS3 {

class MovieRoot : public ASMovieRootBase {
public:
    void GetMouseCursorType(ASString& result, unsigned long mouseIndex);

protected:
    void GetMouseCursorTypeString(ASString& result, unsigned int cursorType) const;
};

// src: PC_PDB_2019 0x1420a8870
void MovieRoot::GetMouseCursorType(ASString& result, unsigned long mouseIndex) {
    GetMouseCursorTypeString(result, GetMovieImpl()->GetMouseState(mouseIndex)->GetCursorType());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GetMouseCursorType

// @f4 0x1420a8a70  Scaleform/gfx/as3/as3_vm.cpp:1131
namespace ns_Scaleform_GFx_AS3_VMAbcFile_GetMultiname {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {

struct Multiname
{
    uint8_t unknown000[0x10];
};

struct File
{
    uint8_t unknown000[0xb0];
    Multiname* multinames;
};

}

struct VMAbcFile
{
    uint8_t unknown000[0x98];
    Abc::File* file;
};

Abc::Multiname const& Scaleform_GFx_AS3_VMAbcFile_GetMultiname(const VMAbcFile* object, uint64_t ind)
{
    return object->file->multinames[ind];
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_GetMultiname

// @f4 0x1420a8a90  Scaleform/gfx/as3/as3_vm.h:266
namespace ns_Scaleform_GFx_AS3_MultinameHash_GetMultinames {
// src: PC_PDB_2019 0x1420a8a90

typedef unsigned long long UPInt;
typedef long long SPInt;

namespace Scaleform {

template<class T, int SID> struct AllocatorGH {};
struct ArrayDefaultPolicy { UPInt Capacity; };

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void ResizeNoConstruct(const void* pheap, UPInt newSize);
    void PushBack(const T& val) {
        ResizeNoConstruct(this, Size + 1);
        T* p = Data + Size - 1;
        if (p)
            *p = val;
    }
};

namespace GFx { namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }

template<class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    SPtr(const SPtr& o) : pObject(o.pObject) {
        if (pObject) {
            unsigned int* r = (unsigned int*)(pObject + 0x20);
            *r = (*r + 1) & 0x8fbfffff;
        }
    }
    SPtr& operator=(const SPtr& o) {
        pObject = o.pObject;
        if (pObject) {
            unsigned int* r = (unsigned int*)((char*)pObject + 0x20);
            *r = (*r + 1) & 0x8fbfffff;
        }
        return *this;
    }
};

struct TableType { UPInt EntryCount; UPInt SizeMask; };
struct Key {
    void* Name;
    SPtr<const Instances::fl::Namespace> pNs;
};
struct HashNode { Key First; void* Second; };
struct Entry {
    SPInt NextInChain;
    UPInt HashValue;
    HashNode Val;
    bool IsEmpty() const { return NextInChain == (SPInt)-2; }
};

struct MultinameHashBase {
    TableType* pTable;
    const Entry& E(SPInt idx) const { return ((const Entry*)(pTable + 1))[idx]; }

    struct ConstIterator {
        const MultinameHashBase* pHash;
        SPInt Index;
        const Key* operator->() const { return &pHash->E(Index).Val.First; }
        bool IsEnd() const {
            return (pHash == 0) || (pHash->pTable == 0) ||
                   (Index > (SPInt)pHash->pTable->SizeMask);
        }
        void operator++() {
            if (Index <= (SPInt)pHash->pTable->SizeMask) {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const MultinameHashBase* h, SPInt i) : pHash(h), Index(i) {}
    };
    struct Iterator : ConstIterator {
        Iterator(const MultinameHashBase* h, SPInt i) : ConstIterator(h, i) {}
    };
    Iterator Begin() {
        if (!pTable) return Iterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty()) i0++;
        return Iterator(this, i0);
    }
    ConstIterator Begin() const { return const_cast<MultinameHashBase*>(this)->Begin(); }
};

typedef SPtr<const Instances::fl::Namespace> NsPtr;
typedef ArrayDataBase<NsPtr, AllocatorGH<NsPtr, 2>, ArrayDefaultPolicy> NsArrayData;

void Scaleform_GFx_AS3_MultinameHash_GetMultinames(const MultinameHashBase* self, NsArrayData* multinames)
{
    MultinameHashBase::ConstIterator it = self->Begin();
    while (!it.IsEnd())
    {
        const NsPtr& ns = it->pNs;
        multinames->PushBack(ns);
        ++it;
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_GetMultinames

// @f4 0x1420a8bc0  Scaleform/gfx/as3/as3_vm.cpp:1865
namespace ns_Scaleform_GFx_AS3_VMAppDomain_GetMultinames {
struct VMAppDomain {
    void* unk00;
    void* _pRCC;
    void* pNext;
    void* pPrev;
    void* unk20;
    void* ParentDomain;
    void* unk30;
    void* unk38;
    VMAppDomain** children;
    uint64_t count;
};

void Scaleform_GFx_AS3_MultinameHash_GetMultinames(void* state);

void Scaleform_GFx_AS3_VMAppDomain_GetMultinames(VMAppDomain* holder, void* multinames)
{
    Scaleform_GFx_AS3_MultinameHash_GetMultinames(&holder->unk30);

    for (uint64_t i = 0; i < holder->count; ++i)
    {
        Scaleform_GFx_AS3_VMAppDomain_GetMultinames(holder->children[i], multinames);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_GetMultinames

// @f4 0x1420a8c20  Scaleform/gfx/as3/as3_avmdisplayobj.h:150
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetName {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_GFx_DisplayObject_GetName(void*, void*);

void* Scaleform_GFx_AS3_AvmDisplayObj_GetName(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_DisplayObject_GetName(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetName

// @f4 0x1420a8c40  Scaleform/gfx/as3/as3_instance.cpp:212
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_GetName {
// virtual Scaleform::GFx::ASString Scaleform::GFx::AS3::InstanceTraits::CTraits::GetName() const
// src: PC_PDB_2019 0x1420a8c40
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
    void AddRef() { ++RefCount; }
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
    ASString CreateConstString(const char* pstr) { return ASString(CreateConstStringNode(pstr, strlen(pstr), 0)); }
};

namespace AS3 {

struct TypeInfo
{
    void* pad[2];
    const char* Name;
};

struct ClassInfo
{
    const TypeInfo* Type;
    const char* GetName() const { return Type->Name; }
};

class StringManagerRef
{
public:
    char pad[0x208];
    ASStringManager* pManager;
};

class VM
{
public:
    char pad[0x10];
    StringManagerRef* StringManager;
    ASStringManager& GetStringManager() const { return *StringManager->pManager; }
};

namespace InstanceTraits {

class CTraits
{
public:
    virtual ASString GetName() const;
    char pad[0x78];
    VM* pVM;
    char pad2[0xd0 - 0x88];
    const ClassInfo* CI;
};

// src: PC_PDB_2019 0x1420a8c40
ASString CTraits::GetName() const
{
    return pVM->GetStringManager().CreateConstString(CI->GetName());
}

}}}}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_GetName

// @f4 0x1420a8d30  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:538
extern void Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(uint64_t, uint64_t);

uint64_t * Scaleform_GFx_AS3_Abc_Multiname_GetName(int64_t argument1,uint64_t *argument2,int64_t argument3)
{
  uint8_t buffer18 [16];

  Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr((uint64_t)(*(int64_t *)(argument3 + 0x40) + (uint64_t)*(uint32_t *)(argument1 + 8) * 8), (uint64_t)(buffer18));
  *argument2 = (*(uint64_t *)&buffer18[0]);
  argument2[1] = *(uint64_t *)&buffer18[8];
  return argument2;
}

// @f4 0x1420a8d70  Scaleform/gfx/as3/as3_traits.h:941
namespace ns_Scaleform_GFx_AS3_Object_GetName {
struct Object;
struct Traits;

struct Object
{
    uint8_t pad0[0x28];
    Traits* m28; // +0x28
    void* GetName(void* apArg2);
};

struct Traits
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* Object::GetName(void* apArg2)
{
    m28->vf4(apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_GetName

// @f4 0x1420a8d90  Scaleform/gfx/as3/as3_instance.cpp:326
int64_t * Scaleform_GFx_AS3_InstanceTraits_RTraits_GetName(int64_t argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1 + 0xd0);
  *argument2 = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  return argument2;
}

// @f4 0x1420a8db0  Scaleform/gfx/as3/abc/AS3_Abc.h:1972
namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_GetName {
struct TraitInfo {
    int32_t unk00;
    int32_t Ind;
};

struct ConstPool {
    uint64_t unk00;
    uint64_t Doubles;
    uint64_t ConstInt_Data_Data;
    uint64_t ConstInt_Data_Size;
    uint64_t ConstInt_Data_Policy;
    uint64_t ConstUInt_Data_Data;
    uint64_t ConstUInt_Data_Size;
    uint64_t ConstUInt_Data_Policy;
    uint64_t ConstStr_Data_Data;
    uint64_t ConstStr_Data_Size;
    uint64_t ConstStr_Data_Policy;
    uint64_t ConstNamespace_Data_Data;
    uint64_t ConstNamespace_Data_Size;
    uint64_t ConstNamespace_Data_Policy;
    uint64_t const_ns_set_Data_Data;
    uint64_t const_ns_set_Data_Size;
    uint64_t const_ns_set_Data_Policy;
    uint64_t const_multiname_Data_Data;
};

uint64_t Scaleform_GFx_AS3_Abc_TraitInfo_GetName(TraitInfo* source, ConstPool* cp)
{
    return (uint64_t)source->Ind * 16 + cp->const_multiname_Data_Data;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_GetName

// @f4 0x1420a8dc0  Scaleform/gfx/as3/as3_traits.cpp:1613
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_GetName {
struct Object;
struct Traits;

struct Object
{
    uint8_t pad0[0xc8];
    Traits* mc8; // +0xc8
};

struct Traits
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* Scaleform_GFx_AS3_ClassTraits_Traits_GetName(Object* apArg1, void* apArg2)
{
    apArg1->mc8->vf4(apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_GetName

// @f4 0x1420a8e60  Scaleform/gfx/as3/as3_object.cpp:647
namespace ns_Scaleform_GFx_AS3_Multiname_GetNamespace {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_GFx_AS3_Multiname_GetNamespace();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_GFx_AS3_Multiname_GetNamespace()
{
    return form;
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_GetNamespace

// @f4 0x1420a8e70  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:544
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_GetNamespace {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

class NamespaceInfo
{
public:
    uint64_t unknown000;
};

class ConstPool
{
public:
    uint8_t unknown000[0x58];
    NamespaceInfo* namespaces;
    uint8_t unknown060[0x40];
    NamespaceInfo unknown0a0;
};

class Multiname
{
public:
    int32_t Ind;
    int32_t NextIndex;
    int32_t NameIndex;
    uint32_t Kind;

    NamespaceInfo const& GetNamespace(ConstPool const& cp) const;
};

} } } }

using namespace Scaleform::GFx::AS3::Abc;

NamespaceInfo const& Multiname::GetNamespace(ConstPool const& cp) const
{
    int64_t index = Ind;
    if (index == 0)
    {
        return cp.unknown0a0;
    }
    int64_t offset = index + index * 2;
    return cp.namespaces[offset];
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_GetNamespace

// @f4 0x1420a8e90  Scaleform/gfx/as3/obj/as3_obj_qname.h:101
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNamespace {
// Object read by the getter below; only the accessed field is known.
// Fields are named placeholders at their offsets.
class QName {
public:
    void* Scaleform_GFx_AS3_Instances_fl_QName_GetNamespace();

    void* unk00;
    void* _pRCC;
    void* pNext;
    void* pPrev;
    void* unk20;
    void* pTraits;
    void* DynAttrs;
    void* pUserDataHolder;
    void* LocalName;
    void* Ns;
};

static_assert(offsetof(QName, Ns) == 0x48, "field offset");

// Returns the pointer stored at offset 0x48.
void* QName::Scaleform_GFx_AS3_Instances_fl_QName_GetNamespace()
{
    return Ns;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_GetNamespace

// @f4 0x1420a8ea0  Scaleform/gfx/as3/as3_slot.h:264
namespace ns_Scaleform_GFx_AS3_SlotInfo_GetNamespace {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_GFx_AS3_SlotInfo_GetNamespace();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_GFx_AS3_SlotInfo_GetNamespace()
{
    return form;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_GetNamespace

// @f4 0x1420a8eb0  Scaleform/gfx/as3/as3_instance.h:82
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_GetNamespace {
struct Traits;

struct Traits
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    void* GetNamespace();
};


void* Traits::GetNamespace()
{
    return mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Traits_GetNamespace

// @f4 0x1420a8ec0  Scaleform/gfx/as3/as3_value.h:1058
uint64_t Scaleform_GFx_AS3_Value_GetNamespace(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1420a8ed0  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:276
// Scaleform_GFx_AS3_Abc_Multiname_GetNamespaceInd: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_GFx_AS3_Abc_Multiname_GetNamespaceInd(int* self)
{
    return *self;
}

// @f4 0x1420a8ee0  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:478
namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_GetNamespaceSet {
// src: PC_PDB_2019 0x1420a8ee0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // One namespace set of the constants pool.
                class NamespaceSetInfo
                {
                public:
                    const unsigned char* Data;
                };

                // The constants pool of one ABC block: the namespace set block starts at 0x70.
                class ConstPool
                {
                public:
                    const NamespaceSetInfo& GetNamespaceSet(unsigned __int64 ind) const;

                private:
                    uint8_t m_reserved[0x70];
                    const NamespaceSetInfo* const_ns_set;
                };

                // src: PC_PDB_2019 0x1420a8ee0
                const NamespaceSetInfo& ConstPool::GetNamespaceSet(unsigned __int64 ind) const
                {
                    return const_ns_set[ind];
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_GetNamespaceSet

// @f4 0x1420a8ef0  Scaleform/gfx/as3/as3_object.h:209
namespace ns_Scaleform_GFx_AS3_Multiname_GetNamespaceSet {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_GFx_AS3_Multiname_GetNamespaceSet();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_GFx_AS3_Multiname_GetNamespaceSet()
{
    return form;
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_GetNamespaceSet

// @f4 0x1420a8f00  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:283
// Scaleform_GFx_AS3_Abc_Multiname_GetNamespaceSetInd: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_GFx_AS3_Abc_Multiname_GetNamespaceSetInd(int* self)
{
    return *self;
}

// @f4 0x1420a8f10  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:555
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_GetNamespaceSetInfo {
struct Multiname {
    int32_t index;
};

struct ConstPool {
    uint8_t unk00[0x70];
    void** items;
};

void** Scaleform_GFx_AS3_Abc_Multiname_GetNamespaceSetInfo(Multiname* holder, ConstPool* cp)
{
    return cp->items + holder->index;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_GetNamespaceSetInfo

// @f4 0x1420a8f20  Scaleform/gfx/as3/as3_tracer.h:1301
uint64_t Scaleform_GFx_AS3_Tracer_GetNamespaceType(int64_t self)
{
  return *(uint64_t *)
          (*(int64_t *)
            (*(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x20) + 0x28) + 0x28) + 0x1e0) +
          200);
}

// @f4 0x1420a8f40  Scaleform/gfx/as3/as3_object.h:81
struct NamespaceSet
{
    char pad[40];
    char f;
    void* Scaleform_GFx_AS3_NamespaceSet_GetNamespaces();
};

void* NamespaceSet::Scaleform_GFx_AS3_NamespaceSet_GetNamespaces()
{
    return &f;
}

// @f4 0x1420a8f50  Scaleform/gfx/as3/as3_traits.cpp:678
namespace ns_Scaleform_GFx_AS3_Traits_GetNewBT {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Data = 0x0,
        BT_Method = 0xC,
        BT_Getter = 0xD,
        BT_MethodAndGetter = 0xE
    };
};

class Traits
{
public:
    static SlotInfo::BindingType GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt);
};

// src: PC_PDB_2019 0x1420a8f50
SlotInfo::BindingType Traits::GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt)
{
    if ((bt == SlotInfo::BT_Method && new_bt == SlotInfo::BT_Getter) ||
        (bt == SlotInfo::BT_Getter && new_bt == SlotInfo::BT_Method))
        return SlotInfo::BT_MethodAndGetter;
    return bt;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetNewBT

// @f4 0x1420a9140  Scaleform/gfx/as3/as3_object.cpp:1656
#pragma push_macro("AT_END")
namespace ns_Scaleform_GFx_AS3_Object_GetNextDynPropIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

struct GlobalSlotIndex {
    unsigned long Index;
    GlobalSlotIndex(unsigned long i) : Index(i) {}
};

struct DynNode {
    intptr_t NextInChain;
    void* KeyName;
    unsigned long long ValueKind;
    unsigned long long ValueData;
    unsigned long long ValueExtra;
    unsigned long long Spare1;
    unsigned long long Spare2;
    unsigned long long Spare3;
};

struct DynTable {
    unsigned long long EntryCount;
    unsigned long long SizeMask;
    DynNode Entries[1];
};

struct DynAttrsHash {
    DynTable* pTable;
};

struct RefCountBase {
    virtual void Destroy();
    unsigned long RefCount;
    unsigned long Flags;
    void* Owner;
    void* Spare;
    void* Spare2;
    void* pTraits;
};

struct Object : RefCountBase {
    DynAttrsHash DynAttrs;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1420a9140
GlobalSlotIndex Object::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    const DynAttrsHash* hash = &DynAttrs;
    if (!hash->pTable)
        hash = 0;
    else {
        unsigned long long first = 0;
        while (first <= hash->pTable->SizeMask && hash->pTable->Entries[first].NextInChain == -2)
            ++first;
    }
    long long i = ind.Index ? (long long)(unsigned long)(ind.Index - 1) : -1;
#define AT_END (!hash || !hash->pTable || i > (long long)hash->pTable->SizeMask)
    if (!AT_END) {
        ++i;
        while ((unsigned long long)i <= hash->pTable->SizeMask && hash->pTable->Entries[i].NextInChain == -2)
            ++i;
        while (!AT_END && (hash->pTable->Entries[i].ValueKind & 1)) {
            ++i;
            while ((unsigned long long)i <= hash->pTable->SizeMask && hash->pTable->Entries[i].NextInChain == -2)
                ++i;
        }
        if (!AT_END)
            return GlobalSlotIndex((unsigned long)(i + 1));
    }
    return GlobalSlotIndex(0);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Object_GetNextDynPropIndex
#pragma pop_macro("AT_END")

// @f4 0x1420a9220  Scaleform/gfx/as3/as3_intervaltimer.cpp:104
namespace ns_Scaleform_GFx_AS3_IntervalTimer_GetNextInterval {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class IntervalTimer
{
public:
    unsigned long GetNextInterval(uint64_t elapsed, uint64_t limit) const;

    uint8_t unknown000[0x50];
    uint32_t unknown050;
    uint32_t unknown054;
    uint32_t unknown058;
    uint8_t unknown05c[0x4];
    uint32_t unknown060;
};

}
}

}

unsigned long Scaleform::GFx::AS3::IntervalTimer::GetNextInterval(uint64_t currentTime, uint64_t frameTime) const
{
    uint32_t active = unknown054;
    if (active != 0 && unknown050 >= active)
        return 0;

    uint32_t count = unknown058;
    uint32_t scaled = 10 * count;
    if ((uint64_t)scaled < frameTime)
        count = (uint32_t)frameTime / 10;

    if (count == 0)
        return 0;

    uint32_t offset = (uint32_t)currentTime - unknown060;
    return (count + offset) / count * count;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_GetNextInterval

// @f4 0x1420a9270  Scaleform/gfx/as3/as3_intervaltimer.h:66
namespace ns_Scaleform_GFx_AS3_IntervalTimer_GetNextInvokeTime {
struct IntervalTimer
{
    char pad[96];
    __int64 InvokeTime;
    __int64 Scaleform_GFx_AS3_IntervalTimer_GetNextInvokeTime();
};

__int64 IntervalTimer::Scaleform_GFx_AS3_IntervalTimer_GetNextInvokeTime()
{
    return InvokeTime;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_GetNextInvokeTime

// @f4 0x1420a9280  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:563
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_GetNextMultiname {
struct Multiname {
    int32_t unk00;
    int32_t index;
};

struct ConstPool {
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t base;
};

uint64_t Scaleform_GFx_AS3_Abc_Multiname_GetNextMultiname(Multiname* source, ConstPool* cp)
{
    return (uint64_t)source->index * 16 + cp->base;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_GetNextMultiname

// @f4 0x1420a9290  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:290
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_GetNextMultinameIndex {
struct Multiname
{
    char pad[4];
    int f;
    int GetNextMultinameIndex();
};

int Multiname::GetNextMultinameIndex()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_GetNextMultinameIndex

// @f4 0x1420a92a0  Scaleform/gfx/as3/as3_tracer.h:1187
namespace ns_Scaleform_GFx_AS3_Tracer_GetNextOrigOpCode {
// src: PC_PDB_2019 0x1420a92a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Abc
{
namespace Code
{

enum OpCode
{
    OpCode_First
};

}  // namespace Code
}  // namespace Abc

// The tracer is not part of the shared headers, so only what this accessor touches is declared.
class Tracer
{
private:
    Abc::Code::OpCode GetNextOrigOpCode(unsigned __int64 bcp) const;

    unsigned char m_unk000[0x48];      // 0x00
    const unsigned char* m_pOrigCode;  // 0x48: one opcode byte per bytecode position
};

Abc::Code::OpCode Tracer::GetNextOrigOpCode(unsigned __int64 bcp) const
{
    return (Abc::Code::OpCode)m_pOrigCode[bcp];
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetNextOrigOpCode

// @f4 0x1420a92b0  Scaleform/gfx/as3/as3_traits.cpp:1328
namespace ns_Scaleform_GFx_AS3_Traits_GetNextPropertyIndex {
// src: PC_PDB_2019 0x1420a92b0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASString;
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetSlotInfoNum, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                    return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
                }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
                }


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    return Slots::FindSlotInfo(name, ns);
                }


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value)
                {
                    return GetTraits().GetSlotValueUnsafe(value, AbsoluteIndex(ind, GetTraits()), this);
                }


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x1420a92b0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            GlobalSlotIndex Traits::GetNextPropertyIndex(GlobalSlotIndex ind)
            {
                while (ind.Get() < GetSlotInfoNum())
                {
                    ++ind;

                    if (GetSlotInfo(AbsoluteIndex(ind)).IsDontEnum())
                        continue;

                    return ind;
                }

                return GlobalSlotIndex(0);
            }

        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetNextPropertyIndex

// @f4 0x1420a9350  Scaleform/gfx/as3/as3_object.cpp:1675
namespace ns_Scaleform_GFx_AS3_Object_GetNextPropertyName {
namespace Scaleform { namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    unsigned long Pad04;
    union BonusU
                {
                    struct WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
    uint64_t ValueLo;
    uint64_t ValueHi;

    void Assign(const ASString& s);
};

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

struct DynAttrsEntry
{
    int64_t NextInChain;
    uint64_t HashValue;
    uint64_t KeyFlags;
    ASString Name;
    Value Val;
};

struct DynAttrsTable
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct DynAttrsHash
{
    struct ConstIterator
    {
        ConstIterator(const DynAttrsHash* h, int64_t i) : pHash(h), Index(i) {}

        const DynAttrsHash* pHash;
        int64_t Index;
    };

    const DynAttrsEntry& E(uint64_t i) const { return *(((const DynAttrsEntry*)(pTable + 1)) + i); }
    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);
        uint64_t i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).NextInChain == -2)
            i0++;
        return ConstIterator(this, i0);
    }

    DynAttrsTable* pTable;
};

class Object
{
public:
    virtual ~Object();
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

    uint64_t RefCount;
    uint64_t Field10;
    uint64_t Field18;
    uint64_t Field20;
    void* pTraits;
    DynAttrsHash DynAttrs;
    void* pUserDataHolder;
};

// src: PC_PDB_2019 0x1420a9350
void Object::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
{
    DynAttrsHash::ConstIterator it = DynAttrs.Begin();
    it.Index = ind.Index - 1;
    name.Assign(it.pHash->E(it.Index).Name);
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Object_GetNextPropertyName

// @f4 0x1420a93b0  Scaleform/gfx/as3/as3_object.cpp:1685
namespace ns_Scaleform_GFx_AS3_Object_GetNextPropertyValue {
struct Tag {};

struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(unsigned __int64, void*);
};


void Scaleform_GFx_AS3_Object_GetNextPropertyValue(Object* apArg1, void* value, int ind, Tag)
{
    if (ind != 0)
    {
        apArg1->vf5(((unsigned __int64)(unsigned int)ind) - 1, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Object_GetNextPropertyValue

// @f4 0x1420a93d0  Scaleform/gfx/as3/as3_tracer.cpp:5388
namespace ns_Scaleform_GFx_AS3_Tracer_GetNextSwitchStmt {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
template<class T> int ReadU30(const T* code, unsigned __int64& pos);
template<class T> int ReadS24(const T* code, unsigned __int64& pos);
}
}
}
}

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Tracer
{
    unsigned char pad[0x48];
    const unsigned char* pCode;
    unsigned __int64 CodeEnd;

    unsigned __int64 GetNextSwitchStmt(unsigned __int64& bcp) const;
};

}
}
}

extern "C" {
struct SwitchOpInfo
{
    unsigned char argCount;
    unsigned char flags;
};
extern SwitchOpInfo Scaleform_GFx_AS3_Abc_Code_opcode_info[];
}

// src: PC_PDB_2019 0x1420a93d0
unsigned __int64 Scaleform::GFx::AS3::Tracer::GetNextSwitchStmt(unsigned __int64& bcp) const
{
    using Scaleform::GFx::AS3::Abc::ReadU30;
    using Scaleform::GFx::AS3::Abc::ReadS24;

    if (bcp < CodeEnd)
    {
        const SwitchOpInfo* table = Scaleform_GFx_AS3_Abc_Code_opcode_info;
        while (bcp < CodeEnd)
        {
            unsigned __int64 start = bcp;
            int opcode = (unsigned char)pCode[start];
            bcp = start + 1;
            const SwitchOpInfo& info = table[opcode];

            if (info.flags & 8)
                ReadU30(pCode, bcp);
            if (info.flags & 4)
                ReadU30(pCode, bcp);

            int combined = (int)(unsigned char)((info.flags >> 1) | info.flags);
            if ((combined & 4) == 0)
            {
                switch (opcode)
                {
                case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
                case 20: case 21: case 22: case 23: case 24: case 25: case 26:
                    ReadS24(pCode, bcp);
                    break;

                case 27:
                {
                    ReadS24(pCode, bcp);
                    int caseCount = ReadU30(pCode, bcp);
                    if (caseCount >= 0)
                    {
                        unsigned __int64 cases = (unsigned int)(caseCount + 1);
                        do
                        {
                            ReadS24(pCode, bcp);
                        } while (--cases);
                    }
                    return start;
                }

                case 36:
                    ++bcp;
                    break;

                case 239:
                    ++bcp;
                    ReadU30(pCode, bcp);
                    ++bcp;
                    ReadU30(pCode, bcp);
                    break;

                default:
                {
                    int n = (signed char)(info.argCount << 4) >> 4;
                    switch (n)
                    {
                    case 1: ReadU30(pCode, bcp); break;
                    case 2: ReadU30(pCode, bcp); ReadU30(pCode, bcp); break;
                    }
                    break;
                }
                }
            }
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetNextSwitchStmt

// @f4 0x1420a9540  Scaleform/gfx/as3/as3_tracer.cpp:6026
namespace ns_Scaleform_GFx_AS3_Tracer_GetNextU30 {
// addr: 0x1420a9540
// src: reasoned from disassembly and shared symbol map

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
template <class T>
int ReadU30(const T* data, unsigned __int64& value);
}}}}

struct Tracer {
    unsigned __int64 pad00;
    unsigned __int64 pad08;
    unsigned __int64 pad10;
    unsigned __int64 pad18;
    unsigned __int64 pad20;
    unsigned __int64 pad28;
    unsigned __int64 pad30;
    unsigned __int64 pad38;
    unsigned __int64 pad40;
    const unsigned char* bytes;
    unsigned __int64 pad50;
    unsigned __int64 pad58;
    unsigned __int64 pad60;
    const unsigned __int64* counts;
    unsigned __int64 count;
    void GetNextU30(unsigned __int64 index);
};

void Tracer::GetNextU30(unsigned __int64 opcode_offset)
{
    unsigned __int64 ccp = counts[count - opcode_offset - 1] + 1;
    Scaleform::GFx::AS3::Abc::ReadU30<unsigned char>(bytes, ccp);
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetNextU30

// @f4 0x1420a95a0  Scaleform/gfx/as3/as3_value.cpp:371
extern int v_AS3_All_2;
extern int S10_AS3_All;
extern void* v_Bonus_pWeakProxy_AS3_All_2;
extern void* v_value_VNumber_AS3_All_2;
void atexit_atonexit(void (*)());
void atexit_Scaleform_GFx_AS3_Value_GetNull_v();

void* Scaleform_GFx_AS3_Value_GetNull()
{
    if ((S10_AS3_All & 1) == 0)
    {
        v_AS3_All_2 = 0xc;
        S10_AS3_All = S10_AS3_All | 1;
        v_Bonus_pWeakProxy_AS3_All_2 = 0;
        v_value_VNumber_AS3_All_2 = 0;
        atexit_atonexit(atexit_Scaleform_GFx_AS3_Value_GetNull_v);
    }
    return &v_AS3_All_2;
}

// @f4 0x1420a96e0  Scaleform/kernel/SF_RefCount.h:721
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_GetObjectThroughProxy {
// src: reasoned
struct MemoryHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
struct DisplayObject { char pad[8]; int32_t RefCount; };
struct WeakPtrProxy { int32_t RefCount; int32_t pad; DisplayObject* pObject; };
struct WeakPtr { WeakPtrProxy* pProxy; };
DisplayObject* Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_GetObjectThroughProxy(WeakPtr* self)
{
    WeakPtrProxy* proxy = self->pProxy;
    if (proxy) {
        DisplayObject* obj = proxy->pObject;
        if (obj) {
            if (obj->RefCount != 0)
                return obj;
        } else {
            if (--proxy->RefCount == 0)
                Scaleform_Memory_pGlobalHeap->Free(proxy);
            self->pProxy = 0;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_GetObjectThroughProxy

// @f4 0x1420a9730  Scaleform/kernel/SF_RefCount.h:721
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_GetObjectThroughProxy {
// src: reasoned
struct MemoryHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
struct InteractiveObject { char pad[8]; int32_t RefCount; };
struct WeakPtrProxy { int32_t RefCount; int32_t pad; InteractiveObject* pObject; };
struct WeakPtr { WeakPtrProxy* pProxy; };
InteractiveObject* Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_GetObjectThroughProxy(WeakPtr* self)
{
    WeakPtrProxy* proxy = self->pProxy;
    if (proxy) {
        InteractiveObject* obj = proxy->pObject;
        if (obj) {
            if (obj->RefCount != 0)
                return obj;
        } else {
            if (--proxy->RefCount == 0)
                Scaleform_Memory_pGlobalHeap->Free(proxy);
            self->pProxy = 0;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_InteractiveObject_GetObjectThroughProxy

// @f4 0x1420a97c0  Scaleform/gfx/gfx_asmovierootbase.h:148
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_GetObjectsTree() {
}

// @f4 0x1420a97d0  Scaleform/gfx/as3/as3_objcollector.cpp:1368
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_MovieRoot_GetObjectsTree() {
}

// @f4 0x1420a97e0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:750
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetObjectsUnderPoint {
struct AvmDisplayObj;
struct DisplayObjectBase;

struct AvmDisplayObj
{
    uint8_t pad0[0x18];
    DisplayObjectBase* m18; // +0x18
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
    virtual unsigned char vf63(void*, unsigned char);
    int m8; // +0x8
};

void Scaleform_ArrayBase_InsertAt_DisplayObjectBase(void*, int, void*);
void Scaleform_RefCountNTSImpl_Release(void*);

bool Scaleform_GFx_AS3_AvmDisplayObj_GetObjectsUnderPoint(AvmDisplayObj* apArg1, void* destArray, void* pt)
{
    void* tmp;
    unsigned char result = apArg1->m18->vf63(pt, 1);
    if (result != 0)
    {
        void* value3 = apArg1->m18;
        if (apArg1->m18 != 0)
        {
            void* value2 = apArg1->m18;
            ++apArg1->m18->m8;
            value3 = value2;
        }
        tmp = value3;
        Scaleform_ArrayBase_InsertAt_DisplayObjectBase(destArray, 0, &tmp);
        if (value3 != 0)
        {
            Scaleform_RefCountNTSImpl_Release(value3);
        }
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetObjectsUnderPoint

// @f4 0x1420a9d40  Scaleform/gfx/as3/as3_vm.cpp:999
extern void Scaleform_GFx_AS3_Tracer_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Tracer_dtor(uint64_t);
extern void Scaleform_GFx_AS3_Tracer_EmitCode(uint64_t);

int64_t Scaleform_GFx_AS3_VMAbcFile_GetOpCode(int64_t self,int64_t cf)
{
  int64_t value1;
  int64_t value2;
  uint8_t buffer148 [320];

  value1 = *(int64_t *)(self + 0x28);
  value2 = (int64_t)*(int *)(cf + 0x30) * 0x38 + *(int64_t *)(self + 0xd0);
  if (*(int64_t *)(value2 + 0x10) == 0) {
    Scaleform_GFx_AS3_Tracer_ctor((uint64_t)(buffer148), (uint64_t)(*(uint64_t *)(value1 + 0x30)), (uint64_t)(cf), (uint64_t)(value2));
    if (*(char *)(value1 + 0xa8) == '\0') {
      Scaleform_GFx_AS3_Tracer_EmitCode((uint64_t)(buffer148));
    }
    Scaleform_GFx_AS3_Tracer_dtor((uint64_t)(buffer148));
  }
  return value2 + 8;
}

// @f4 0x1420a9eb0  Scaleform/gfx/as3/as3_tracer.cpp:5247
namespace ns_Scaleform_GFx_AS3_Tracer_GetOrigValueConsumer {
extern int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(const unsigned char *, unsigned __int64 &);
extern int Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(const unsigned char *, unsigned __int64 &);
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
struct Multiname {
  int Ind, NextIndex, NameIndex, Kind;
};
struct File {
  char headerAndConstantPool[176];
  const Multiname* const_multiname;
};
namespace Code {
enum OpCode { op_nop = 2 };
}
}
struct VMAbcFile {
  char state[152];
  const Abc::File* File;
};
struct CallFrame {
  char stackState[40];
  VMAbcFile* pFile;
};
struct OpcodeInfo {
  signed char operandCount : 4;
  unsigned char canThrow : 1;
  unsigned char pop : 2;
  unsigned char : 1;
  unsigned char push : 2;
  unsigned char pop_args : 1;
  unsigned char pop_mn : 1;
};
extern const OpcodeInfo Scaleform_GFx_AS3_Abc_Code_opcode_info[256];
class Tracer {
  char state[32];
  CallFrame* CF;
  char methodState[32];
  const unsigned char* pCode;
  unsigned __int64 CodeEnd;
  Abc::Code::OpCode GetOrigValueConsumer(unsigned __int64) const;
};
// src: PC_PDB_2019 0x1420a9eb0
Abc::Code::OpCode Tracer::GetOrigValueConsumer(unsigned __int64 bcp) const {
  Abc::Code::OpCode opcode = Abc::Code::op_nop;
  int depth = 1;
  while (bcp < CodeEnd) {
    opcode = static_cast<Abc::Code::OpCode>(pCode[bcp++]);
    if (opcode == 16) {
      int jump = Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(pCode, bcp);
      bcp += jump;
      continue;
    }
    const OpcodeInfo& info = Scaleform_GFx_AS3_Abc_Code_opcode_info[opcode];
    depth -= info.pop;
    if (info.pop_mn) {
      int index = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      switch (CF->pFile->File->const_multiname[index].Kind) {
      case 5: case 13: depth -= 2; break;
      case 1: case 6: case 9: case 14: --depth; break;
      }
    }
    if (info.pop_args) {
      int count = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      if (opcode == 0x55) depth -= 2 * count;
      else depth -= count;
    }
    if (depth <= 0) break;
    depth += Scaleform_GFx_AS3_Abc_Code_opcode_info[opcode].push;
    if (info.pop_mn | info.pop_args) continue;
    switch (opcode) {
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
      Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(pCode, bcp);
      break;
    }
    case 27: {
      Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(pCode, bcp);
      int last = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      for (int i = 0; i <= last; ++i)
        Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(pCode, bcp);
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
      switch (Scaleform_GFx_AS3_Abc_Code_opcode_info[opcode].operandCount) {
      case 2:
        Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      case 1:
        Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(pCode, bcp);
      }
    }
  }
  return opcode;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetOrigValueConsumer

// @f4 0x1420aa200  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1026
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetParent {
// src: PC_PDB_2019 0x1420aa200
namespace Scaleform { namespace GFx {

namespace AS3 { class MovieRoot; }

class Value
{
public:
    class ObjectInterface
    {
    public:
        virtual ~ObjectInterface();
        void* pMovieRoot; // +0x08
        bool GetParent(void* pdata, Value* pparent) const;
    };
    void* pObjectInterface;
    unsigned int Type;   // +0x08
    void* mValue;
    void* DataAux;
    bool IsManagedValue() const { return (Type >> 6) & 1; }
    __forceinline void SetNull()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 1;
    }
protected:
    void ReleaseManagedValue();
};

namespace AS3 {

class MovieRoot
{
public:
    bool CreateObjectValue(Value* pval, Value::ObjectInterface* pobjifc, void* pdata, bool isdobj);
    char pad[0x10];
    struct MovieImplHolder { char pad[0x38]; Value::ObjectInterface* pObjectInterface; }* pMovieImpl; // +0x10
};

struct Traits
{
    char pad[0x70];
    unsigned char Flags;   // +0x70
    char pad71[7];
    int TraitsType;        // +0x78
    bool IsNotInterface() const { unsigned char f = Flags >> 5; return (unsigned char)~f & 1; }
};

struct DisplayObject
{
    char pad[0x8];
    void* AvmObj[4];          // +0x08
    char pad28[0x10];
    DisplayObject* pParent; // +0x38
    char pad40[0x2d];
    unsigned char AvmObjOffset;  // +0x6d
    void* GetAvmObjImpl() const
    {
        void* p = *(void**)((char*)this + AvmObjOffset * 4 + 0x10);
        if (!p)
            p = *(void**)((char*)this + AvmObjOffset * 4 + 0x8);
        return p;
    }
};

struct Object
{
    char pad[0x28];
    Traits* pTraits;            // +0x28
    char pad30[0x30];
    DisplayObject* pDispObj;    // +0x60
};

}

struct MovieImpl
{
    char pad[0x18];
    AS3::MovieRoot* pASMovieRoot; // +0x18
};

bool Value::ObjectInterface::GetParent(void* pdata, Value* pparent) const
{
    AS3::Object* pobj = (AS3::Object*)pdata;
    AS3::Traits* ptraits = pobj->pTraits;
    if ((unsigned)(ptraits->TraitsType - 0x11) < 0xc && ptraits->IsNotInterface())
    {
        AS3::DisplayObject* pdobj = pobj->pDispObj;
        if (pdobj)
        {
            AS3::DisplayObject* pparentObj = pdobj->pParent;
            if (pparentObj)
            {
            AS3::MovieRoot* proot = ((MovieImpl*)pMovieRoot)->pASMovieRoot;
            unsigned __int64 avm = (unsigned __int64)pparentObj->GetAvmObjImpl();
            if (avm & 1)
                avm--;
            return proot->CreateObjectValue(pparent, proot->pMovieImpl->pObjectInterface, (void*)avm, true);
            }
            pparent->SetNull();
            return true;
        }
    }
    return false;
}

}}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetParent

// @f4 0x1420aa300  Scaleform/gfx/as3/as3_vm.cpp:1790
namespace ns_Scaleform_GFx_AS3_VMAppDomain_GetParent {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct VMAppDomain
{
    uint64_t unk00; // 000
    uint64_t _pRCC; // 008
    uint64_t pNext; // 010
    uint64_t pPrev; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t GetParent();
};

uint64_t VMAppDomain::GetParent()
{
    return unk28;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_GetParent

// @f4 0x1420aa310  Scaleform/gfx/as3/as3_object.h:1186
namespace ns_Scaleform_GFx_AS3_Class_GetParentClass {
struct Class
{
    char pad[64];
    void* f;
    void* Scaleform_GFx_AS3_Class_GetParentClass();
};

void* Class::Scaleform_GFx_AS3_Class_GetParentClass()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_AS3_Class_GetParentClass

// @f4 0x1420aa320  Scaleform/gfx/as3/as3_instance.cpp:201
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_GetParentInstanceTraits {
struct Object
{
    uint8_t unk00[0xc8];
    void* unkC8;
};

Object* Scaleform_GFx_AS3_Traits_RetrieveParentClassTraits(void* arg);

void* Scaleform_GFx_AS3_InstanceTraits_CTraits_GetParentInstanceTraits(void* vm)
{
    Object* obj = Scaleform_GFx_AS3_Traits_RetrieveParentClassTraits(vm);
    if (obj != 0)
        return obj->unkC8;
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_GetParentInstanceTraits

// @f4 0x1420aa360  Scaleform/gfx/GFx_InteractiveObject.h:398
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_GFx_InteractiveObject_GetPlayState()
{
    return 1;
}

// @f4 0x1420aa370  Scaleform/gfx/GFx_Input.h:404
namespace ns_Scaleform_GFx_MouseState_GetPresetCursorType {
struct MouseState
{
    char pad[64];
    int f;
    int GetPresetCursorType();
};

int MouseState::GetPresetCursorType()
{
    return f;
}
}   // namespace ns_Scaleform_GFx_MouseState_GetPresetCursorType

// @f4 0x1420aa380  Scaleform/kernel/sf_list.h:158
namespace ns_Scaleform_List_GetPrev {
struct Block
{
    void* f;
};

void* Scaleform_List_GetPrev(Block* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_List_GetPrev

// @f4 0x1420aa390  Scaleform/gfx/GFx_Input.h:411
namespace ns_Scaleform_GFx_MouseState_GetPrevButtonsState {
// src: PC_PDB_2019 0x1420aa390
namespace Scaleform {
namespace GFx {
class MouseState {
public:
    unsigned int GetPrevButtonsState() const;
};
}
}

unsigned int Scaleform::GFx::MouseState::GetPrevButtonsState() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x34);
}
}   // namespace ns_Scaleform_GFx_MouseState_GetPrevButtonsState

// @f4 0x1420aa3a0  Scaleform/gfx/as3/as3_slot.h:382
namespace ns_Scaleform_GFx_AS3_SlotContainerType_GetPrevInd {
struct Pair
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct SlotContainerType
{
    uint64_t Size;
    Pair* VArray_Data_Data;
    uint64_t GetPrevInd(__int64 index);
};

uint64_t SlotContainerType::GetPrevInd(__int64 ind)
{
    return VArray_Data_Data[ind].unk08;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_GetPrevInd

// @f4 0x1420aa3b0  Scaleform/gfx/as3/as3_traits.h:201
uint64_t Scaleform_GFx_AS3_Slots_GetPrevSlotIndex(uint64_t *self,uint64_t ind)
{
  uint64_t value1;

  value1 = *self;
  while (ind < value1) {
    self = (uint64_t *)self[1];
    value1 = *self;
  }
  return *(uint64_t *)((ind - *self) * 0x38 + 8 + self[2]);
}

// @f4 0x1420aa3d0  Scaleform/gfx/gfx_player.h:613
namespace ns_Scaleform_GFx_Value_DisplayInfo_GetProjectionMatrix3D {
// src: PC_PDB_2019 0x1420aa3d0
namespace Scaleform { namespace Render {

template <class T> class Matrix4x4
{
public:
    T M[4][4];
};

template <class T> class Matrix3x4
{
public:
    T M[3][4];
};

}}

namespace Scaleform { namespace GFx { namespace Value {

class DisplayInfo
{
public:
    double X, Y, Rotation, XScale, YScale, Alpha, Z, XRotation, YRotation, ZScale, FOV;
    __int64 unk58;
    Scaleform::Render::Matrix3x4<float> ViewMatrix3D;
    Scaleform::Render::Matrix4x4<float> ProjectionMatrix3D;
    int EdgeAAMode;
    unsigned short VarsSet;
    bool Visible;

    const Scaleform::Render::Matrix4x4<float>* GetProjectionMatrix3D() const;
};

}}}

const Scaleform::Render::Matrix4x4<float>* Scaleform::GFx::Value::DisplayInfo::GetProjectionMatrix3D() const
{
    const bool isSet = (VarsSet >> 12) & 1;
    if (isSet)
        return &ProjectionMatrix3D;
    return 0;
}
}   // namespace ns_Scaleform_GFx_Value_DisplayInfo_GetProjectionMatrix3D

// @f4 0x1420aa3f0  Scaleform/gfx/as3/as3_vm.cpp:6208
namespace ns_Scaleform_GFx_AS3_Object_GetProperty {
namespace Scaleform
{
// src: reasoned from the heap interface and its virtual Free call.
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct AllocInfo;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(size_t limit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Realloc(void* address, size_t size) = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t align, const AllocInfo* info) = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info) = 0;
    virtual void* AllocSysDirect(size_t size) = 0;
    virtual __declspec(nothrow) void Free(void* address) = 0; // Q14: The heap release is nonthrowing.
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{
// src: reasoned from the string payload and its reference count.
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
};

namespace AS3
{
class Multiname;
class Object;
class VM;
class VTable;

// Q14: The inline value operations use nonthrowing declarations.
// src: PC_PDB_2019 0x1420aa3f0
class CheckResult
{
public:
    __declspec(nothrow) CheckResult(bool result) : Result(result) {}
    __declspec(nothrow) operator bool() const { return Result; }

private:
    bool Result;
};

// src: reasoned from the collector's object links and reference count.
class GASRefCountBase
{
public:
    virtual ~GASRefCountBase();

    __declspec(nothrow) void AddRef() const
    {
        ++RefCount;
        RefCount &= 0x8fbfffffUL;
    }

private:
    void* pCollector;
    GASRefCountBase* pNext;
    GASRefCountBase* pPrev;
    mutable unsigned long RefCount;
};

// src: reasoned from the shared weak reference counter in Value.
struct WeakRefProxy
{
    unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420aa3f0
class Value
{
public:
    __declspec(nothrow) Value() : Flags(kUndefined) { Bonus.Proxy = NULL; }
    __declspec(nothrow) explicit Value(Object* object);
    __declspec(nothrow) ~Value() { Release(); }

    __declspec(nothrow) bool IsUndefined() const { return GetKind() == kUndefined; }

    __forceinline __declspec(nothrow) void Assign(const Value& source)
    {
        if (&source != this)
        {
            _mm_prefetch(reinterpret_cast<const char*>(&source), _MM_HINT_T1);
            Release();
            memcpy(this, &source, sizeof(Value));
            AddRef();
        }
    }

    __declspec(nothrow) void Assign(GASRefCountBase* object)
    {
        Release();
        Flags = kObject;
        VU payload;
        payload.Object = object;
        value = payload;
        if (object)
            object->AddRef();
    }

    // Q14: The receiver is a strong reference for the duration of lookup.
    __declspec(nothrow) void ReleaseStrong()
    {
        ReleaseInternal();
        Flags = kUndefined;
    }

private:
    enum Kind
    {
        kUndefined = 0,
        kLastPrimitive = 9,
        kString = 10,
        kObject = 12,
        kLastObject = 15,
        kLastClosure = 17
    };

    enum
    {
        KindMask = 0x1f,
        WeakRefFlag = 1 << 9
    };

    union Extra
    {
        WeakRefProxy* Proxy;
        uintptr_t Bits;
    };

    struct VU
    {
        union
        {
            GASRefCountBase* Object;
            ASStringNode* String;
        };
        void* Closure;
    };

    __declspec(nothrow) Kind GetKind() const { return static_cast<Kind>(Flags & KindMask); }
    __declspec(nothrow) bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

public:
    __declspec(nothrow) void Swap(Value& other)
    {
        const unsigned long flags = Flags;
        const Extra bonus = Bonus;
        const VU payload = value;

        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;

        other.Flags = flags;
        other.Bonus = bonus;
        other.value = payload;
    }

private:
    __declspec(nothrow) void ReleaseInternal(); // Q14: Releasing a reference is nonthrowing.

    __forceinline __declspec(nothrow) void Release()
    {
        if (GetKind() > kLastPrimitive)
        {
            if (IsWeakRef())
            {
                WeakRefProxy* proxy = Bonus.Proxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= ~(KindMask | WeakRefFlag);
                Bonus.Proxy = NULL;
                value.Object = NULL;
                value.Closure = NULL;
            }
            else
            {
                ReleaseInternal();
            }
        }
    }

    __declspec(nothrow) void AddRef() const
    {
        const int kind = GetKind();
        if (kind > kLastPrimitive)
        {
            if (IsWeakRef())
                ++Bonus.Proxy->RefCount;
            else
            {
                switch (kind)
                {
                case kString:
                    ++value.String->RefCount;
                    break;
                case 16:
                case kLastClosure:
                    if (value.Closure)
                        static_cast<GASRefCountBase*>(value.Closure)->AddRef();
                    break;
                case 11:
                case kObject:
                case 13:
                case 14:
                case kLastObject:
                    if (value.Object)
                        value.Object->AddRef();
                    break;
                }
            }
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420ac900
class SlotInfo
{
public:
    enum ValTarget { TargetValue };

    __declspec(nothrow) CheckResult GetSlotValueUnsafe(VM& vm, Value& result, const Value& receiver,
                                   const VTable* vtable, ValTarget target) const; // Q14: Slot lookup returns a status.
};

// src: PC_PDB_2019 0x142073a70
class PropRef
{
public:
    __declspec(nothrow) PropRef() : Target(0), Index(0) {}

    __declspec(nothrow) operator bool() const
    {
        const unsigned char tag = static_cast<unsigned char>(Target);
        if (Receiver.IsUndefined())
            return false;
        if ((tag & ValueTag) != 0 && (Target & ~uintptr_t(ValueTag)) == 0)
            return false;
        const unsigned char objectTag = static_cast<unsigned char>(Target >> 1);
        return (objectTag & 1) == 0 || (Target & ~uintptr_t(ObjectTag)) != 0;
    }

    __forceinline __declspec(nothrow) CheckResult GetSlotValueUnsafe(VM& vm, Value& result, SlotInfo::ValTarget target) const
    {
        switch (Target & TagMask)
        {
        case 0:
            return CheckResult(static_cast<bool>(
                reinterpret_cast<const SlotInfo*>(Target)->GetSlotValueUnsafe(
                    vm, result, Receiver, NULL, target)));
        case ValueTag:
            result.Assign(*reinterpret_cast<const Value*>(Target & ~uintptr_t(ValueTag)));
            break;
        case ObjectTag:
            result.Assign(reinterpret_cast<GASRefCountBase*>(Target & ~uintptr_t(ObjectTag)));
            break;
        }
        return true;
    }

private:
    enum { ValueTag = 1, ObjectTag = 2, TagMask = ValueTag | ObjectTag };
    uintptr_t Target;
    size_t Index;
    Value Receiver;
};

enum FindPropAttr { FindPropertyForGet };

// src: PC_PDB_2019 0x14209b410
__declspec(nothrow) void FindObjProperty(PropRef& prop, VM& vm, const Value& receiver,
                     const Multiname& name, FindPropAttr attr); // Q14: Property lookup reports failure through the property reference.

// src: reasoned from the slot containers and VM reference used by traits.
class Traits : public GASRefCountBase
{
    struct SlotContainer
    {
        void* pEntries;
        size_t Size;
        size_t Capacity;
        void* pNameIndex;
    };

    SlotContainer Slots;
    SlotContainer DynamicSlots;
    const Traits* pParent;
    VTable* pVTable;
    uintptr_t Flags;

public:
    VM* pVM;
};

// src: PC_PDB_2019 0x1420aa3f0
class Object : public GASRefCountBase
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

private:
    Traits* pTraits;
    void* DynAttrs;
    class UserDataHolder* pUserDataHolder;
};

inline Value::Value(Object* object) : Flags(kObject)
{
    Bonus.Proxy = NULL;
    value.Object = object;
    if (object)
        object->AddRef();
}

// src: PC_PDB_2019 0x1420aa3f0
CheckResult Object::GetProperty(const Multiname& prop_name, Value& value)
{
    VM& vm = *pTraits->pVM;
    PropRef prop;
    {
        Value receiver(this);
        FindObjProperty(prop, vm, receiver, prop_name, FindPropertyForGet);
        receiver.ReleaseStrong();
    }
    if (prop)
    {
        Value v;
        if (prop.GetSlotValueUnsafe(vm, v, SlotInfo::TargetValue))
        {
            v.Swap(value);
            return true;
        }
    }
    return false;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Object_GetProperty

// @f4 0x1420aab10  Scaleform/gfx/as3/as3_object.cpp:2078
namespace ns_Scaleform_GFx_AS3_Class_GetPrototype {
namespace Scaleform {

template<typename T>
struct Pickable {
    T* pV;
};

namespace GFx {
namespace AS3 {

template<int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template<typename T>
struct SPtr {
    T* pObject;

    void Pick(Pickable<T> p) {
        if (p.pV != pObject) {
            if (pObject) {
                if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = p.pV;
        }
    }
};

struct LazyObj {
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0; virtual void v48() = 0; virtual void v50() = 0; virtual void v58() = 0;
    virtual void v60() = 0; virtual void v68() = 0; virtual void v70() = 0; virtual void v78() = 0;
    virtual void v80() = 0; virtual void v88() = 0; virtual void v90() = 0; virtual void v98() = 0;
    virtual void va0() = 0; virtual void va8() = 0; virtual void vb0() = 0;
    virtual void InitObj(RefCountBaseGC<328>* obj) = 0;
    virtual Pickable<RefCountBaseGC<328> > MakeObj() = 0;

    char pad08[0x40];
    SPtr<RefCountBaseGC<328> > Obj;
};

RefCountBaseGC<328>* Scaleform_GFx_AS3_Class_GetPrototype(LazyObj* apThis) {
    if (!apThis->Obj.pObject) {
        apThis->Obj.Pick(apThis->MakeObj());
        apThis->InitObj(apThis->Obj.pObject);
    }
    return apThis->Obj.pObject;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Class_GetPrototype

// @f4 0x1420ab110  Scaleform/gfx/as3/as3_traits.cpp:1618
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_GetQualifiedName {
struct Traits;
struct Object2;

struct Traits
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};


void* Scaleform_GFx_AS3_ClassTraits_Traits_GetQualifiedName(Traits* apArg1, void* apArg2)
{
    apArg1->mc8->vf5(apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_GetQualifiedName

// @f4 0x1420ab1d0  Scaleform/gfx/as3/as3_xmlsupport.cpp:267
namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetQualifiedName {
struct RefTarget;

struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
    uint32_t unk1c;
    uint32_t flags;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    RefObject* target;
};

extern uint8_t str_empty_61;
extern uint8_t str_empty_2;

void* Scaleform_GFx_ASString_operator_add_char(RefObject** target, RefObject** out, void* data);
void Scaleform_GFx_ASString_operator_add(void* token, void** out, RefObject** source);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget*);

static inline void releaseIfLast(RefObject* object)
{
    if (--(&object->refCount)[0] == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefTarget*)object);
}

void** Scaleform_GFx_AS3_XMLSupportImpl_GetQualifiedName(void** out, Holder* holder, RefObject** name, uint32_t f)
{
    RefObject* current = (&holder->target)[0];
    if (current->flags == 0)
    {
        RefObject* incoming = *name;
        *out = incoming;
        ++(&incoming->refCount)[0];
        return out;
    }

    RefObject* held;
    if (f == 0)
    {
        void* data = &str_empty_61;
        void* token = Scaleform_GFx_ASString_operator_add_char(&holder->target, &held, data);
        Scaleform_GFx_ASString_operator_add(token, out, name);
    }
    else
    {
        void* data = &str_empty_2;
        void* token = Scaleform_GFx_ASString_operator_add_char(&holder->target, &held, data);
        Scaleform_GFx_ASString_operator_add(token, out, name);
    }
    releaseIfLast(held);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupportImpl_GetQualifiedName

// @f4 0x1420ab260  Scaleform/gfx/GFx_DisplayObject.h:297
namespace ns_Scaleform_GFx_DisplayObjectBase_GetRatio {
// src: PC_PDB_2019 0x1420ab260
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    virtual float GetRatio() const;
};
}
}

float Scaleform::GFx::DisplayObjectBase::GetRatio() const
{
    return 0.0f;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetRatio

// @f4 0x1420ab270  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:896
namespace ns_Scaleform_GFx_AS3_ShapeObject_GetRatio {
namespace Scaleform {
namespace Render {
namespace ContextImpl {

// src: reasoned layouts for the render context's paged node storage.
struct SnapshotPage;
struct EntryPage;
class EntryTable;
class EntryChange;
class Snapshot;

class EntryData
{
public:
    enum EntryType : uint16_t
    {
        Type_Shape = 3
    };

    virtual ~EntryData();
    EntryType GetType() const { return Type; }

private:
    EntryType Type;
};

class Entry
{
public:
    EntryData* GetNative() const;
    EntryData* GetReadOnlyData() const;

private:
    Entry* pPrev;
    Entry* pNext;
    Entry* pPrevPropagate;
    Entry* pNextPropagate;
    Entry* pParent;
    EntryChange* pChange;
    void* pRenderData;
};

struct SnapshotPage
{
    SnapshotPage* pPrev;
    SnapshotPage* pNext;
    EntryPage* pEntryPage;
    Snapshot* pSnapshot;
    SnapshotPage* pOlderSnapshot;
    EntryData* Entries[72];
};

struct EntryPage
{
    EntryPage* pPrev;
    EntryPage* pNext;
    EntryTable* pTable;
    SnapshotPage* pDisplay;
    SnapshotPage* pActive;
    SnapshotPage* pCaptured;
    SnapshotPage* pFinal;
    Entry Entries[72];
};

inline EntryData* Entry::GetNative() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(
        reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const SnapshotPage* snapshot = page->pActive;
    const unsigned index = static_cast<unsigned>(this - page->Entries);
    return snapshot->Entries[index];
}

inline EntryData* Entry::GetReadOnlyData() const
{
    const uintptr_t address = reinterpret_cast<uintptr_t>(this);
    const EntryPage* page = reinterpret_cast<const EntryPage*>((address >> 12) << 12);
    return page->pActive->Entries[static_cast<unsigned>(this - page->Entries)];
}

} // namespace ContextImpl

class ShapeMeshProvider;

// src: reasoned names for render node types and the shape's morph state.
class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
        struct Rect
        {
            float x1, y1, x2, y2;
        };

        void* Matrix;
        void* States;
        Rect ApproxLocalBounds;
        Rect ApproxParentBounds;
        Rect OriginalBounds;
        float ColorMultiplier[4];
        float ColorOffset[4];
        void* pMask;
        void* pScale9Grid;
        void* pEffects;
        TreeNode* pParent;
    };

    ContextImpl::EntryData::EntryType GetType() const { return GetNative()->GetType(); }
};

class TreeShape : public TreeNode
{
    class NodeData : public TreeNode::NodeData
    {
    public:
        ShapeMeshProvider* pMeshProvider;
        float MorphRatio;
    };

public:
    float GetMorphRatio() const { return static_cast<const NodeData*>(GetReadOnlyData())->MorphRatio; }
};

} // namespace Render

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;
class CharacterHandle;
class MovieDefImpl;

// src: reasoned declaration of the display object's render node member.
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();

protected:
    Render::TreeNode* GetRenderNode() const { return pRenNode; }

private:
    unsigned RefCount;
    unsigned Flags;
    ASMovieRootBase* pASRoot;
    InteractiveObject* pParent;
    CharacterHandle* pNameHandle;
    MovieDefImpl* pResourceMovieDef;
    void* pGeomData;
    void* pPerspectiveData;
    void* pIndirectTransformData;
    Render::TreeNode* pRenNode;
};

namespace AS3 {

// src: PC_PDB_2019 0x1420ab270
class ShapeObject : public DisplayObjectBase
{
public:
    virtual float GetRatio() const;
};

float ShapeObject::GetRatio() const
{
    if (GetRenderNode() && GetRenderNode()->GetType() == Render::ContextImpl::EntryData::Type_Shape)
        return static_cast<const Render::TreeShape*>(GetRenderNode())->GetMorphRatio();
    return 0.0f;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_GetRatio

// @f4 0x1420ab300  Scaleform/gfx/as3/as3_index.h:144
namespace ns_Scaleform_GFx_AS3_AbsoluteIndex_GetRaw {
// src: PC_PDB_2019 0x1420ab300
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AbsoluteIndex {
public:
    __int64 GetRaw() const;
};
}
}
}

__int64 Scaleform::GFx::AS3::AbsoluteIndex::GetRaw() const
{
    return *reinterpret_cast<const __int64*>(reinterpret_cast<const char*>(this));
}
}   // namespace ns_Scaleform_GFx_AS3_AbsoluteIndex_GetRaw

// @f4 0x1420ab310  Scaleform/gfx/as3/as3_vtable.h:50
namespace ns_Scaleform_GFx_AS3_VTable_GetRaw {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The AS3 runtime value; the accessor only needs its size, the 32-byte element stride.
class Value {
public:
    unsigned long Flags;        // +0x00
    __int64 Bonus;              // +0x08
    unsigned char m_value[16];  // +0x10
};

// A method-table index: one 64-bit index by value.
class AbsoluteIndex {
public:
    __int64 Index;   // +0x00
};

// A method table: the traits pointer, then the block of methods.
class VTable {
public:
    const Value& GetRaw(AbsoluteIndex ind) const;

private:
    void* pTraits;        // +0x00
    Value* VTMethods;     // +0x08  the method block
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420ab310
const Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::VTable::GetRaw(Scaleform::GFx::AS3::AbsoluteIndex ind) const
{
    return VTMethods[(unsigned int)ind.Index];
}
}   // namespace ns_Scaleform_GFx_AS3_VTable_GetRaw

// @f4 0x1420ab320  Scaleform/gfx/as3/as3_value.h:1907
namespace ns_Scaleform_GFx_AS3_STPtr_GetRawAddr {
namespace Scaleform { namespace GFx { namespace AS3 {

class GASRefCountBase;

// Traced pointer whose low three bits carry tag flags.
class STPtr
{
public:
    GASRefCountBase* GetRawAddr() const;

    GASRefCountBase* pObject;
};

// src: PC_PDB_2019 0x1420ab320
// Returns the pointer with the tag bits cleared.
GASRefCountBase* STPtr::GetRawAddr() const
{
    return reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(pObject) & ~7ULL);
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_STPtr_GetRawAddr

// @f4 0x1420ab680  Scaleform/render/Render_Image.h:1340
namespace ns_Scaleform_Render_Image_GetRect {
struct Pair {
    int first;
    int second;
};

struct Source {
    struct VTable {
        void* slots[5];
        Pair* (*Get)(Source* self, Pair* result);
    };

    VTable* vtable;
};

struct Output {
    void* handle;
    int first;
    int second;
};

Output* Scaleform_Render_Image_GetRect(Source* source, Output* output)
{
    Pair local;
    Pair* result = source->vtable->Get(source, &local);
    memset(&output->handle, 0, sizeof(output->handle));
    int first = result->first;
    int second = result->second;
    output->second = second;
    output->first = first;
    return output;
}
}   // namespace ns_Scaleform_Render_Image_GetRect

// @f4 0x1420ab6b0  Scaleform/render/Render_Image.h:1243
namespace ns_Scaleform_Render_ImageBase_GetRect {
namespace Scaleform { namespace Render {

typedef unsigned long UInt;

template<class T>
class Size
{
public:
    T Width;
    T Height;
};

template<class T>
class Rect
{
public:
    T x1, y1, x2, y2;

    Rect() { }
    Rect(T x1_, T y1_, const Size<T>& sz)
        : x1(x1_), y1(y1_), x2(sz.Width), y2(sz.Height) { }
};

enum ImageFormat { ImageFormat_None };

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
    virtual int GetImageType() const;
    virtual ImageFormat GetFormat() const = 0;
    virtual Size<UInt> GetSize() const = 0;
    virtual Rect<UInt> GetRect() const;
};

// src: PC_PDB_2019 0x1420ab6b0
Rect<UInt> ImageBase::GetRect() const
{
    return Rect<UInt>(0, 0, GetSize());
}

}}
}   // namespace ns_Scaleform_Render_ImageBase_GetRect

// @f4 0x1420ab6e0  Scaleform/render/Render_Image.h:1474
namespace ns_Scaleform_Render_ImageDelegate_GetRect {
struct Object;
struct Image;

struct Object
{
    uint8_t pad0[0x28];
    Image* m28; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void* Scaleform_Render_ImageDelegate_GetRect(Object* apArg1, void* apArg2)
{
    apArg1->m28->vf6(apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetRect

// @f4 0x1420ab700  Scaleform/gfx/as3/as3_avmbitmap.h:80
namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetRectBounds {
struct AvmBitmap;

struct AvmBitmap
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
    virtual void vf61(void*);
};


void* Scaleform_GFx_AS3_AvmBitmap_GetRectBounds(AvmBitmap* apArg1, void* apArg2)
{
    apArg1->vf61(apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetRectBounds

// @f4 0x1420ab720  Scaleform/gfx/GFx_DisplayObjContainer.h:66
namespace ns_Scaleform_GFx_DisplayObjContainer_GetRectBounds {
struct DisplayObjContainer;

struct DisplayObjContainer
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void Scaleform_GFx_DisplayList_GetRectBounds(void*, void*);

void* Scaleform_GFx_DisplayObjContainer_GetRectBounds(DisplayObjContainer* apArg1, void* apArg2)
{
    Scaleform_GFx_DisplayList_GetRectBounds(&apArg1->md8, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_DisplayObjContainer_GetRectBounds

// @f4 0x1420ab740  Scaleform/gfx/GFx_DisplayObject.h:465
namespace ns_Scaleform_GFx_DisplayObjectBase_GetRectBounds {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_GFx_DisplayObjectBase_GetRectBounds(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetRectBounds

// @f4 0x1420ab800  Scaleform/gfx/as3/as3_vm.cpp:2195
namespace ns_Scaleform_GFx_AS3_VM_GetRegisteredClassTraits_ASString {
namespace Scaleform { namespace GFx {
class ASString;
namespace AS3 {
namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }
template <class T, int SID>
class MultinameHash {
public:
    T* Get(const ASString& name, const Instances::fl::Namespace& ns);
    void* pTable;
    uint64_t unk08;
};
class VMAppDomain {
public:
    ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    VMAppDomain* ParentDomain;                                    // 28
    MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;      // 30
};
class VM {
public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
};
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ab800
const ClassTraits::Traits* VM::GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain) {
    ClassTraits::Traits** ptr = 0;
    if (appDomain.ParentDomain)
        ptr = appDomain.ParentDomain->GetClassTrait(name, ns);
    if (ptr == 0)
        ptr = appDomain.ClassTraitsSet.Get(name, ns);
    if (ptr)
        return *ptr;
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetRegisteredClassTraits_ASString

// @f4 0x1420ab870  Scaleform/gfx/as3/as3_vm.cpp:2170
namespace ns_Scaleform_GFx_AS3_VM_GetRegisteredClassTraits_Multiname {
struct Key;

struct VM {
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
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    void* value;
};

struct VMAppDomain {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    void* ParentDomain;
    uint64_t ClassTraitsSet_Entries_mHash_pTable;
};

bool Scaleform_GFx_AS3_Multiname_IsAnyType(Key* key);
void** Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_Multiname(void* container, Key* key);
void** Scaleform_GFx_AS3_MultinameHash_Get_Multiname(void* container, Key* key);

void* Scaleform_GFx_AS3_VM_GetRegisteredClassTraits(VM* object, Key* mn, VMAppDomain* appDomain)
{
    if (Scaleform_GFx_AS3_Multiname_IsAnyType(mn))
        return object->value;

    void* container = appDomain->ParentDomain;
    void** found = container ? Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_Multiname(container, mn) : (void**)0;
    if (!found)
        found = Scaleform_GFx_AS3_MultinameHash_Get_Multiname(&appDomain->ClassTraitsSet_Entries_mHash_pTable, mn);
    return found ? *found : found;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetRegisteredClassTraits_Multiname

// @f4 0x1420ab910  Scaleform/gfx/GFx_DisplayObject.h:552
namespace ns_Scaleform_GFx_DisplayObjectBase_GetRenderContainer {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_DisplayObjectBase_GetRenderContainer();
};

int BGSActionData::Scaleform_GFx_DisplayObjectBase_GetRenderContainer() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetRenderContainer

// @f4 0x1420ab920  Scaleform/gfx/GFx_PlayerImpl.h:1194
namespace ns_Scaleform_GFx_MovieImpl_GetRenderContext {
struct MovieImpl;

struct MovieImpl
{
    uint8_t pad0[0x2fe0];
    unsigned char m2fe0; // +0x2fe0
    void* GetRenderContext();
};


void* MovieImpl::GetRenderContext()
{
    return &m2fe0;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetRenderContext

// @f4 0x1420ab930  Scaleform/gfx/GFx_PlayerImpl.h:1197
namespace ns_Scaleform_GFx_MovieImpl_GetRenderRoot {
struct MovieImpl;

struct MovieImpl
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
    void* GetRenderRoot();
};


void* MovieImpl::GetRenderRoot()
{
    return m88;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetRenderRoot

// @f4 0x1420aba00  Scaleform/gfx/GFx_ResourceHandle.h:287
namespace ns_Scaleform_GFx_ResourceBinding_GetResourceData_ResourceBindData {
namespace Scaleform {
namespace GFx {

class Resource {
public:
    void AddRef();
    void Release();
};

class ResourceBinding;

struct ResourceBindData {
    Resource* pResource;
    ResourceBinding* pBinding;

    ResourceBindData& operator=(const ResourceBindData& src) {
        if (src.pResource)
            src.pResource->AddRef();
        if (pResource)
            pResource->Release();
        pResource = src.pResource;
        pBinding = src.pBinding;
        return *this;
    }
};

class ResourceBinding {
public:
    char pad00[8];
    volatile unsigned int ResourceCount; // +8
    char pad0C[4];
    ResourceBindData* volatile pResources; // +0x10
    char pad18[0x28];
    volatile bool Frozen; // +0x40

    void GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const;
    void GetResourceData(ResourceBindData* pdata, unsigned int index) const;
};

void ResourceBinding::GetResourceData(ResourceBindData* pdata, unsigned int index) const {
    if (Frozen && index < ResourceCount) {
        *pdata = pResources[index];
        return;
    }
    GetResourceData_Locked(pdata, index);
}

}
}
}   // namespace ns_Scaleform_GFx_ResourceBinding_GetResourceData_ResourceBindData

// @f4 0x1420aba70  Scaleform/gfx/GFx_MovieDef.h:904
namespace ns_Scaleform_GFx_MovieDataDef_GetResourceHandle {
struct Object;
struct MovieDataDef;

struct Object
{
    int m0; // +0x0
};

struct MovieDataDef
{
    uint8_t pad0[0x40];
    void* pData; // +0x40
    void GetResourceHandle(void* apArg2, Object* apArg3);
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetResourceHandle(void*, void*, void*);

void MovieDataDef::GetResourceHandle(void* phandle, Object* rid)
{
    int tmp;
    void* value = pData;
    tmp = rid->m0;
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetResourceHandle(value, phandle, &tmp);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetResourceHandle

// @f4 0x1420aba90  Scaleform/gfx/as3/as3_movieroot.cpp:178
namespace ns_Scaleform_GFx_AS3_ASVM_GetResourceMovieDef {
namespace Scaleform { namespace GFx {

class MovieDefImpl;

struct MovieRootData
{
    char pad00[0x48];
    MovieDefImpl* pDef;         // 0x48
};

struct MovieRootHolder
{
    char pad00[0x10];
    MovieRootData* pData;       // 0x10
};

struct MovieRoot
{
    char pad00[0x10];
    MovieRootData* pData;
};

namespace AS3 {

struct DefOwner
{
    char pad00[0x98];
    struct { char pad[0x170]; MovieDefImpl* pDef; }* pInfo;   // 0x98
};

class Finder
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual DefOwner* FindOwner();      // 0x38
};

struct TraitsData
{
    char pad00[0x28];
    Finder* pFinder;            // 0x28
};

class Traits
{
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
    virtual void Init();        // 0x50
    char pad08[0x88 - 8];
    TraitsData* pData;          // 0x88
};

namespace Instances { namespace fl {
class Object
{
public:
    char pad00[0x28];
    Traits* pTraits;            // 0x28
};
} }

class ASVM
{
public:
    MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;
    char pad00[0x2d0];
    MovieRoot* pMovieRoot;      // 0x2d0
};

} } }

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420aba90
Scaleform::GFx::MovieDefImpl* Scaleform::GFx::AS3::ASVM::GetResourceMovieDef(Instances::fl::Object* instance) const
{
    Traits* traits = instance->pTraits;
    if (!traits->pData)
        traits->Init();
    DefOwner* owner = traits->pData->pFinder->FindOwner();
    if (owner)
        return owner->pInfo->pDef;
    return pMovieRoot->pData->pDef;
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_GetResourceMovieDef

// @f4 0x1420abb00  Scaleform/gfx/as3/as3_avmbitmap.h:66
namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetResourceMovieDef {
struct AvmBitmap;

struct AvmBitmap
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* Scaleform_GFx_AS3_AvmBitmap_GetResourceMovieDef(AvmBitmap* apArg1)
{
    return apArg1->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetResourceMovieDef

// @f4 0x1420abb10  Scaleform/gfx/GFx_DisplayObject.h:522
namespace ns_Scaleform_GFx_DisplayObjectBase_GetResourceMovieDef {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class MovieDefImpl;

class InteractiveObject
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
    virtual MovieDefImpl* GetResourceMovieDef() const;
};

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x38];
    InteractiveObject* pParentChar;
};

}}

Scaleform::GFx::MovieDefImpl* Scaleform_GFx_DisplayObjectBase_GetResourceMovieDef(const Scaleform::GFx::DisplayObjectBase* object)
{
    Scaleform::GFx::InteractiveObject* parent = object->pParentChar;
    if (parent != nullptr)
        return parent->GetResourceMovieDef();
    return nullptr;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetResourceMovieDef

// @f4 0x1420abb30  Scaleform/gfx/GFx_Resource.h:460
namespace ns_Scaleform_GFx_Resource_GetResourceReport {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_Resource_GetResourceReport();
};

int BGSActionData::Scaleform_GFx_Resource_GetResourceReport() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_Resource_GetResourceReport

// @f4 0x1420abb40  Scaleform/gfx/GFx_Resource.h:465
namespace ns_Scaleform_GFx_Resource_GetResourceType {
namespace Scaleform { namespace GFx {
class Resource {
public:
    enum ResourceType { RT_None = 0 };
    virtual ~Resource();
    virtual void* GetKey();
    virtual unsigned GetResourceTypeCode() const;
    ResourceType GetResourceType() const;
};
}}

// src: PC_PDB_2019 0x1420abb40
Scaleform::GFx::Resource::ResourceType Scaleform::GFx::Resource::GetResourceType() const {
    return static_cast<ResourceType>((GetResourceTypeCode() >> 8) & 0xff);
}
}   // namespace ns_Scaleform_GFx_Resource_GetResourceType

// @f4 0x1420abb60  Scaleform/gfx/GFx_ImageResource.h:194
struct FlagsOwner
{
    char         Unknown000[0x60];
    unsigned int Flags;
};

// Returns the object's flag word with bit 8 set (the stored value is left unchanged).
unsigned int Scaleform_GFx_ImageResource_GetResourceTypeCode(const FlagsOwner* owner)
{
    return owner->Flags | 0x100;
}

// @f4 0x1420abb70  Scaleform/gfx/GFx_Resource.h:458
namespace ns_Scaleform_GFx_Resource_GetResourceTypeCode {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_Resource_GetResourceTypeCode();
};

int BGSActionData::Scaleform_GFx_Resource_GetResourceTypeCode() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_Resource_GetResourceTypeCode

// @f4 0x1420abb80  Scaleform/gfx/as3/as3_value.h:238
namespace ns_Scaleform_GFx_AS3_ThunkInfo_GetResultType {
struct ThunkInfo;
struct Object2;

struct ThunkInfo
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* GetResultType();
};

struct Object2
{
    void* m0; // +0x0
};


void* ThunkInfo::GetResultType()
{
    return m8->m0;
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkInfo_GetResultType

// @f4 0x1420abb90  Scaleform/gfx/as3/as3_vm.h:644
namespace ns_Scaleform_GFx_AS3_CallFrame_GetReturnType {
struct Inner
{
    uint8_t unk00[0x18];
    int32_t index;
};

struct Mid
{
    uint8_t unk00[0x04];
    int32_t index;
};

struct Table
{
    uint8_t unk000[0xb0];
    void* base;
    uint8_t unk0b8[0x28];
    void* listE0;
    uint8_t unk0e8[0x70];
    void* list158;
};

struct CallFrame
{
    uint8_t unk00[0x28];
    void* unk28;
    int32_t index;
    void* GetReturnType();
};

void* CallFrame::GetReturnType()
{
    Table* table = *(Table**)((uint8_t*)unk28 + 0x98);
    Inner* inner = ((Inner**)table->list158)[index];
    Mid* mid = ((Mid**)table->listE0)[inner->index];
    return (uint8_t*)table->base + ((int64_t)mid->index << 4);
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_GetReturnType

// @f4 0x1420abbd0  Scaleform/gfx/as3/obj/as3_obj_function.h:591
namespace ns_Scaleform_GFx_AS3_Instances_Function_GetReturnType {
struct Function;

struct Function
{
    uint8_t pad0[0x28];
    void* pTraits; // +0x28
};

void Scaleform_GFx_AS3_InstanceTraits_Function_GetReturnType(void*);

void Scaleform_GFx_AS3_Instances_Function_GetReturnType(Function* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_Function_GetReturnType(apArg1->pTraits);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_GetReturnType

// @f4 0x1420abbe0  Scaleform/gfx/as3/abc/AS3_Abc.h:406
namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_GetReturnType {
struct MethodInfo {
    int32_t unk00;
    int32_t index;
};

struct ConstPool {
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t base;
};

uint64_t Scaleform_GFx_AS3_Abc_MethodInfo_GetReturnType(MethodInfo* source, ConstPool* cp)
{
    return (uint64_t)source->index * 16 + cp->base;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodInfo_GetReturnType

// @f4 0x1420abbf0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:683
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetRoot {
extern "C" bool Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_HasLoaderInfo(void* pObj);

namespace Scaleform
{
namespace GFx
{
struct AvmDisplayObjBase
{
    virtual void vf0();
    virtual AvmDisplayObjBase* GetAvmObj();
};

class DisplayObject
{
public:
    uint8_t pad00[0x38];
    DisplayObject* pParent;
    uint8_t pad40[0x2d];
    uint8_t AvmObjOffset;

    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<uint8_t*>(this) + static_cast<size_t>(AvmObjOffset) * 4)->GetAvmObj();
    }
};

namespace AS3
{
class AvmDisplayObj
{
public:
    uint8_t pad00[8];
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
    DisplayObject* pDispObj;

    void* GetAS3Obj() const
    {
        uintptr_t p = pAS3RawPtr ? reinterpret_cast<uintptr_t>(pAS3RawPtr) : reinterpret_cast<uintptr_t>(pAS3CollectiblePtr);
        if (p & 1) {
            --p;
        }
        return reinterpret_cast<void*>(p);
    }

    DisplayObject* GetRoot();
};

// src: PC_PDB_2019 0x1420abbf0
DisplayObject* AvmDisplayObj::GetRoot()
{
    if (!this) return 0;
    if (GetAS3Obj() && Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_HasLoaderInfo(GetAS3Obj())) {
        return pDispObj;
    }
    DisplayObject* parent = pDispObj->pParent;
    AvmDisplayObj* next;
    if (parent) {
        AvmDisplayObjBase* avm = parent->GetAvmObjImpl();
        next = avm ? reinterpret_cast<AvmDisplayObj*>(reinterpret_cast<uint8_t*>(avm) - 0x38) : 0;
    } else {
        next = 0;
    }
    return next->GetRoot();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetRoot

// @f4 0x1420abcb0  Scaleform/gfx/as3/as3_movieroot.cpp:3541
namespace ns_Scaleform_GFx_AS3_MovieRoot_GetRootFilePath {
namespace Scaleform
{
	class String
	{
	public:
		void Clear();
		void operator=(const char* str);
		void* pData;
	};

	namespace GFx
	{
		class MovieDefImpl
		{
		public:
			virtual void Unk00();
			virtual void Unk01();
			virtual void Unk02();
			virtual void Unk03();
			virtual void Unk04();
			virtual void Unk05();
			virtual void Unk06();
			virtual void Unk07();
			virtual void Unk08();
			virtual void Unk09();
			virtual void Unk0A();
			virtual void Unk0B();
			virtual const char* GetFileURL() const;  // 60
		};

		class MovieImpl
		{
		public:
			uint8_t unk00[0x48];
			MovieDefImpl* pMainMovieDef;  // 48
			void* pMainMovie;             // 50
		};

		class URLBuilder
		{
		public:
			static bool ExtractFilePath(String* ppath);
		};

		namespace AS3
		{
			class MovieRoot
			{
			public:
				bool GetRootFilePath(String* ppath) const;

				uint64_t unk00;        // 00
				uint64_t unk08;        // 08
				MovieImpl* pMovieImpl; // 10
			};

			// src: PC_PDB_2019 0x1420abcb0
			bool MovieRoot::GetRootFilePath(String* ppath) const
			{
				if (!pMovieImpl->pMainMovie) {
					ppath->Clear();
					return false;
				}
				*ppath = pMovieImpl->pMainMovieDef->GetFileURL();
				if (!URLBuilder::ExtractFilePath(ppath)) {
					ppath->Clear();
					return false;
				}
				return true;
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GetRootFilePath

// @f4 0x1420abd10  Scaleform/gfx/as3/as3_movieroot.cpp:4275
namespace ns_Scaleform_GFx_AS3_MovieRoot_GetRootMovie {
namespace Scaleform
{
namespace GFx
{

class DisplayObject
{
public:
    uint8_t pad00[0x38];
    DisplayObject* parent;
    uint8_t pad40[0x2A];
    uint16_t Flags;
    uint8_t pad6C[1];
    uint8_t Flags6D;
    uint8_t pad6E[0x42];

    bool IsRootMovie() const
    {
        return ((Flags >> 9) & 1) != 0;
    }
};

class DisplayObjContainer : public DisplayObject
{
};

class DisplayObjContainerRoot
{
public:
    DisplayObjContainer* root;
    uint8_t pad08[0x108];
    DisplayObjContainer* fallbackRoot;
};

class ASMovieRootBase
{
public:
    virtual DisplayObjContainer* Unk00();
    virtual DisplayObjContainer* Unk01();
    virtual DisplayObjContainer* Unk02();
    virtual DisplayObjContainer* Unk03();
    virtual DisplayObjContainer* Unk04();
    virtual DisplayObjContainer* Unk05();
    virtual DisplayObjContainer* Unk06();
    virtual DisplayObjContainer* Unk07();
    virtual DisplayObjContainer* Unk08();
    virtual DisplayObjContainer* Unk09();
    virtual DisplayObjContainer* Unk0A();
    virtual DisplayObjContainer* Unk0B();
    virtual DisplayObjContainer* Unk0C();
    virtual DisplayObjContainer* Unk0D();
    virtual DisplayObjContainer* Unk0E();
    virtual DisplayObjContainer* Unk0F();
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj) const;
};

namespace AS3
{

class MovieRoot : public ASMovieRootBase
{
public:
    uint8_t pad08[0x150];
    DisplayObjContainerRoot* pRoot;

    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj) const;
};

extern "C" DisplayObjContainer* Scaleform_GFx_AS3_AvmDisplayObj_GetRoot(DisplayObject* dobj);

// src: PC_PDB_2019 0x1420abd10
DisplayObjContainer* MovieRoot::GetRootMovie(DisplayObject* dobj) const
{
    if (!dobj)
        return pRoot->fallbackRoot;

    DisplayObjContainer* root = Scaleform_GFx_AS3_AvmDisplayObj_GetRoot((DisplayObject*)((uint8_t*)dobj + (uint64_t)dobj->Flags6D * 4));
    if (!root)
        return pRoot->fallbackRoot;

    if (root->IsRootMovie())
        return root;

    return GetRootMovie(root->parent);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GetRootMovie

// @f4 0x1420ac2f0  Scaleform/render/Render_Image.h:1473
namespace ns_Scaleform_Render_ImageDelegate_GetSize {
struct Object;
struct Image;

struct Object
{
    uint8_t pad0[0x28];
    Image* m28; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};


void* Scaleform_Render_ImageDelegate_GetSize(Object* apArg1, void* apArg2)
{
    apArg1->m28->vf5(apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetSize

// @f4 0x1420ac380  Scaleform/render/Render_TreeNode.h:552
namespace ns_Scaleform_Render_TreeContainer_GetSize {
struct HeapRegion;

struct HeapRegion {
    uint8_t unk00[0x20];
    struct HeapPageLookup* lookup;
};

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapSlotOwner {
    uint8_t unk00[0x90];
    uintptr_t info;
    uint64_t unk98;
};

uint64_t Scaleform_Render_TreeContainer_GetSize(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner* owner = (HeapSlotOwner*)region->lookup->slots[(uint32_t)index];
    uintptr_t info = owner->info;
    if (info == 0)
        return 0;
    if (info & 1)
        return *(uint64_t*)((info & 0xfffffffffffffffeULL) + 8);
    uint64_t result = (owner->unk98 != 0 ? 1 : 0);
    return result + 1;
}
}   // namespace ns_Scaleform_Render_TreeContainer_GetSize

// @f4 0x1420ac3f0  Scaleform/render/Render_TreeNode.h:453
namespace ns_Scaleform_Render_TreeNodeArray_GetSize {
struct TreeNodeArray
{
    uintptr_t value;
    void* other;
    uint64_t GetSize();
};

uint64_t TreeNodeArray::GetSize()
{
    uintptr_t value = this->value;
    if (value == 0)
        return 0;

    if (value & 1)
        return *(uint64_t*)((value & ~(uintptr_t)1) + 8);

    return (other != 0) ? 2 : 1;
}
}   // namespace ns_Scaleform_Render_TreeNodeArray_GetSize

// @f4 0x1420ac420  Scaleform/gfx/as3/as3_valuestack.h:366
int64_t Scaleform_GFx_AS3_ValueRegisterFile_GetSize(uint16_t *self)
{
  return (uint64_t)*self -
         ((int64_t)((uint64_t)(uint32_t)(*(int *)(self + 4) - *(int *)(self + 0xc)) - 0x20) >> 5
         );
}

// @f4 0x1420ac440  Scaleform/gfx/as3/as3_object.h:1027
namespace ns_Scaleform_GFx_AS3_GetSlotBoolean {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

// src: PC_PDB_2019 0x1420ac440
bool GetSlotBoolean(Object* const obj, unsigned long offset)
{
    return reinterpret_cast<const bool*>(obj)[offset];
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_GetSlotBoolean

// @f4 0x1420ac450  Scaleform/gfx/as3/as3_tracer.cpp:9088
namespace ns_Scaleform_GFx_AS3_Tracer_GetSlotCTraits {
// src: PC_PDB_2019 0x1420ac450 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASString;
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
                const ClassTraits::Traits* GetDataType(VM& vm) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetSlotInfoNum, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and pVM, GetVM; the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const;


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x20];
                VM* pVM;
                unsigned char unknown088[0x40];

                VM& GetVM() const { return *pVM; }
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value);


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, the static member GetSlotCTraits; the class has no layout here)
            class Tracer
            {
            public:
                static const ClassTraits::Traits* GetSlotCTraits(const Traits& tr, SlotIndex ind);
            };

            // src: PC_PDB_2019 0x1420ac450 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            const ClassTraits::Traits* Tracer::GetSlotCTraits(const Traits& tr, SlotIndex ind)
            {
                const SlotInfo& si = tr.GetSlotInfo(AbsoluteIndex(ind, tr));

                return si.GetDataType(tr.GetVM());
            }

        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetSlotCTraits

// @f4 0x1420ac520  Scaleform/gfx/as3/as3_traits.h:153
namespace ns_Scaleform_GFx_AS3_Slots_GetSlotInfo {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Traits.h; names and layouts from that header and the PDB.

// Scaleform::GFx::AS3::Slots::GetSlotInfo, from Src/GFx/AS3/AS3_Traits.h (public GFx 4.3.28).

struct SlotPair {
    ASStringNode* Key;
    long long Prev;
    SlotInfo Value;
};

template<class T>
struct ArrayLH {
    T* Data;
    unsigned long long Size;
    unsigned long long Capacity;
    T& operator[](unsigned long long i) { return Data[i]; }
    const T& operator[](unsigned long long i) const { return Data[i]; }
};

struct Slots {
    unsigned long long FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair> VArray;

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;
};

const SlotInfo& Slots::GetSlotInfo(AbsoluteIndex ind) const
{
    if (ind < FirstOwnSlotNum)
    {
        return Parent->GetSlotInfo(ind);
    }
    return VArray[ind.Get() - FirstOwnSlotNum].Value;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_GetSlotInfo

// @f4 0x1420ac560  Scaleform/gfx/as3/as3_traits.h:503
namespace ns_Scaleform_GFx_AS3_Traits_GetSlotInfo {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Traits.h:509.
// The target body is the original text: it forwards to Slots::GetSlotInfo. In the game's build the
// whole AS3 unit was one translation unit (AS3_All.obj), so Slots::GetSlotInfo's body was visible
// here and MSVC inlined its fast path, leaving a call only for the parent-slot case - which is
// exactly what the original does at +0x32. So the helper carries the same body from the same header
// (:159) and is marked inline, as it is there.
// Layouts are the game's own from the PDB: Slots 0x30 (FirstOwnSlotNum +0x00, Parent +0x08,
// VArray +0x10), SlotPair 0x38 with Value at +0x10, SlotInfo 0x28, AbsoluteIndex 0x8; Traits
// derives GASRefCountBase (0x28) then Slots, so FirstOwnSlotNum lands at +0x28 as the code reads it.

struct GASRefCountBase { char pad_0x28[0x28]; };

struct SlotPair {
    void* Key;
    long long Prev;
    SlotInfo Value;
};

template<class T>
struct ArrayLH {
    T* Data;
    unsigned long long Size;
    unsigned long long Capacity;
    T& operator[](unsigned long long i) { return Data[i]; }
    const T& operator[](unsigned long long i) const { return Data[i]; }
};

struct Slots {
    unsigned long long FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair> VArray;

    inline const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
        {
            return Parent->GetSlotInfo(ind);
        }
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }
};

struct Traits : GASRefCountBase, Slots {
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;
};

// Defined out of class so it is a real function with its own code, the way the game has it.
const SlotInfo& Traits::GetSlotInfo(AbsoluteIndex ind) const
{
    return Slots::GetSlotInfo(ind);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetSlotInfo

// @f4 0x1420ac5e0  Scaleform/gfx/as3/as3_traits.h:177
namespace ns_Scaleform_GFx_AS3_Slots_GetSlotName {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Traits.h and Src/GFx/GFx_ASString.h.
// Layouts: Slots and Pair from AS3_Traits.h / PDB; ASStringNode's reference count sits at +0x18 (see the game's `inc [rax+0x18]`).

struct ASStringNode {
    char pad_0x18[0x18];
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
};

struct ASString {
    ASStringNode* pNode;

    explicit ASString(ASStringNode* node) : pNode(node) { node->AddRef(); }
};

struct SlotPair {
    ASStringNode* Key;
    long long Prev;
    SlotInfo Value;
};


template<class T>
struct ArrayLH {
    T* Data;
    unsigned long long Size;
    unsigned long long Capacity;
    T& operator[](unsigned long long i) { return Data[i]; }
    const T& operator[](unsigned long long i) const { return Data[i]; }
};

struct Slots;
ASStringNode* Scaleform_GFx_AS3_Slots_GetSlotNameNode(const Slots* self, AbsoluteIndex ind);

struct Slots {
    unsigned long long FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair> VArray;

    ASStringNode* GetSlotNameNode(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
        {
            return Scaleform_GFx_AS3_Slots_GetSlotNameNode(Parent, ind);
        }
        return VArray[ind.Get() - FirstOwnSlotNum].Key;
    }

    ASString GetSlotName(AbsoluteIndex ind) const;
};

ASString Slots::GetSlotName(AbsoluteIndex ind) const
{
    return ASString(GetSlotNameNode(ind));
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_GetSlotName

// @f4 0x1420ac640  Scaleform/gfx/as3/as3_traits.h:165
namespace ns_Scaleform_GFx_AS3_Slots_GetSlotNameNode {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Traits.h; names and layouts from that header and the PDB.


struct SlotPair {
    ASStringNode* Key;
    long long Prev;
    SlotInfo Value;
};

template<class T>
struct ArrayLH {
    T* Data;
    unsigned long long Size;
    unsigned long long Capacity;
    T& operator[](unsigned long long i) { return Data[i]; }
    const T& operator[](unsigned long long i) const { return Data[i]; }
};

struct Slots {
    unsigned long long FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<SlotPair> VArray;

    ASStringNode* GetSlotNameNode(AbsoluteIndex ind) const;
};

ASStringNode* Slots::GetSlotNameNode(AbsoluteIndex ind) const
{
    if (ind < FirstOwnSlotNum)
    {
        return Parent->GetSlotNameNode(ind);
    }
    return VArray[ind.Get() - FirstOwnSlotNum].Key;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_GetSlotNameNode

// @f4 0x1420ac760  Scaleform/gfx/as3/as3_object.cpp:1902
namespace ns_Scaleform_GFx_AS3_PropRef_GetSlotValueUnsafe_VTable {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class VM;
class VTable;

struct RefCountBaseGC_328 {
    char pad00[0x20];
    unsigned int RefCount; // +0x20
    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

class Value {
public:
    struct VU {
        void* V1;
        void* V2;
        VU() {}
        VU(void* v) : V1(v) {}
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    VU Val;

    void AssignUnsafe(const Value& other);
};

class SlotInfo {
public:
    enum ValTarget {
        valGet = 0
    };
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& _this, const VTable* vt, ValTarget vtt) const;
};

struct PropRef {
    unsigned __int64 PtrBits; // +0x00
    unsigned __int64 pad08;   // +0x08
    Value This;               // +0x10

    CheckResult LocalGetSlotValueUnsafe(VM& vm, Value& value, const VTable* vt) const;
};

CheckResult PropRef::LocalGetSlotValueUnsafe(VM& vm, Value& value, const VTable* vt) const {
    bool result = true;
    unsigned __int64 p = PtrBits;
    switch (p & 3) {
    case 0:
        result = reinterpret_cast<const SlotInfo*>(p)->GetSlotValueUnsafe(vm, value, This, vt, SlotInfo::valGet);
        break;
    case 1:
        value.AssignUnsafe(*reinterpret_cast<const Value*>(p & ~static_cast<unsigned __int64>(1)));
        break;
    case 2: {
        RefCountBaseGC_328* obj = reinterpret_cast<RefCountBaseGC_328*>(p & ~static_cast<unsigned __int64>(2));
        value.Flags = (value.Flags & ~0x13u) | 0xCu;
        value.Val = Value::VU(obj);
        if (obj) {
            obj->AddRef();
        }
        break;
    }
    default:
        break;
    }
    return result;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_GetSlotValueUnsafe_VTable

// @f4 0x1420ac830  Scaleform/gfx/as3/as3_object.cpp:1879
namespace ns_Scaleform_GFx_AS3_PropRef_GetSlotValueUnsafe_SlotInfo {
// src: PC_PDB_2019 0x1420ac830

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class VTable;

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Object {
public:
    char pad[0x20];
    unsigned int RefCount;

    void AddRef() {
        ++RefCount;
        RefCount &= ~0x70400000U;
    }
};

class Value {
public:
    struct Extra {
        unsigned __int64 pad;
    };
    union VU {
        Object* VObj;
        void* p[2];
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void AssignUnsafe(const Value& other);
    void AssignUnsafe(Object* p) {
        Flags = (Flags & ~0x1FUL) | 12;
        VU v;
        v.VObj = p;
        value = v;
        if (p)
            p->AddRef();
    }
};

class SlotInfo {
public:
    enum ValTarget {
        vtDefault = 0
    };

    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& _this, const VTable* vt, ValTarget vtt) const;
};

class PropRef {
public:
    union {
        const SlotInfo* pSI;
        Value* pValue;
        Object* pObject;
    };
    unsigned __int64 SlotIndex;
    Value This;

    const SlotInfo* GetAsSlotInfo() const {
        return pSI;
    }

    Value* GetAsValue() const {
        return (Value*)((unsigned __int64)pValue & ~1ULL);
    }

    Object* GetAsObject() const {
        return (Object*)((unsigned __int64)pObject & ~2ULL);
    }

    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt) const;
};

CheckResult PropRef::GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt) const {
    bool result = true;
    switch ((unsigned __int64)pSI & 3) {
    case 0:
        result = GetAsSlotInfo()->GetSlotValueUnsafe(vm, value, This, 0, vtt);
        break;
    case 1:
        value.AssignUnsafe(*GetAsValue());
        break;
    case 2:
        value.AssignUnsafe(GetAsObject());
        break;
    default:
        break;
    }
    return result;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_PropRef_GetSlotValueUnsafe_SlotInfo

// @f4 0x1420ad240  Scaleform/gfx/as3/as3_traits.h:474
namespace ns_Scaleform_GFx_AS3_Traits_GetSlotValueUnsafe {
// src: PC_PDB_2019 0x1420ad240 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASString;
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetSlotInfoNum, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                    return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
                }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const;


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    return Slots::FindSlotInfo(name, ns);
                }


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value)
                {
                    return GetTraits().GetSlotValueUnsafe(value, AbsoluteIndex(ind, GetTraits()), this);
                }


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x1420ad240 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            CheckResult Traits::GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj) const
            {
                return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
            }

        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetSlotValueUnsafe

// @f4 0x1420ad310  Scaleform/gfx/as3/as3_vm.cpp:5412
namespace ns_Scaleform_GFx_AS3_VM_GetStackTraceASString {
struct RefTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct StringManager
{
    uint64_t unk00;
    uint64_t unk08;
    RefTarget* target;
};

struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    StringManager* inner;
    void GetStackTraceASString(RefTarget** slot);
};

void Scaleform_GFx_ASStringNode_ReleaseNode(RefTarget* target);

void VM::GetStackTraceASString(RefTarget** result)
{
    RefTarget* incoming = inner->target;
    ++incoming->refCount;

    RefTarget* previous = *result;
    if (--previous->refCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);
        *result = incoming;
    }
    else
    {
        *result = incoming;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetStackTraceASString

// @f4 0x1420ad360  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:698
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetStage {
struct AvmDisplayObj;
struct Object2;
struct Object3;

struct AvmDisplayObj
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x158];
    void* m158; // +0x158
};


void* Scaleform_GFx_AS3_AvmDisplayObj_GetStage(AvmDisplayObj* apArg1)
{
    return apArg1->m18->m20->m158;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_GetStage

// @f4 0x1420ad370  Scaleform/gfx/as3/as3_movieroot.h:943
namespace ns_Scaleform_GFx_AS3_MovieRoot_GetStage {
struct MovieRoot;

struct MovieRoot
{
    uint8_t pad0[0x158];
    void* m158; // +0x158
    void* GetStage();
};


void* MovieRoot::GetStage()
{
    return m158;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GetStage

// @f4 0x1420ad380  Scaleform/render/render_shapedatafloat.h:204
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_Array {
struct Obj
{
    char pad[80];
    int f;
    int Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_Array();
};

int Obj::Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_Array()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStartingPos_Array

// @f4 0x1420ad390  Scaleform/gfx/as3/as3_gc.h:318
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_GetState {
struct UnkObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

uint32_t Scaleform_GFx_AS3_RefCountBaseGC_328_GetState(UnkObject* obj)
{
    return (obj->unk20 >> 28) & 7;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_GetState

// @f4 0x1420ad3a0  Scaleform/gfx/as3/as3_tracer.h:181
namespace ns_Scaleform_GFx_AS3_TR_Block_GetState {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Block {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* Scaleform_GFx_AS3_TR_Block_GetState();
};

void* Block::Scaleform_GFx_AS3_TR_Block_GetState() {
    return unk18;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_Block_GetState

// @f4 0x1420ad3b0  Scaleform/gfx/as3/as3_tracer.h:700
namespace ns_Scaleform_GFx_AS3_TR_StackReader_GetState {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_GFx_AS3_TR_StackReader_GetState();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_GFx_AS3_TR_StackReader_GetState()
{
    return form;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_StackReader_GetState

// @f4 0x1420ad3c0  Scaleform/gfx/as3/as3_tracer.h:1472
namespace ns_Scaleform_GFx_AS3_Tracer_GetState {
struct Block { char pad[24]; void* s; };
struct Tracer { void* Scaleform_GFx_AS3_Tracer_GetState(const Block* b) const; };
void* Tracer::Scaleform_GFx_AS3_Tracer_GetState(const Block* b) const { return b->s; }
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetState

// @f4 0x1420ad3d0  Scaleform/gfx/GFx_DisplayObject.h:653
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_DisplayObjectBase_GetStateChangeFlags()
{
    return false;
}

// @f4 0x1420ad3e0  Scaleform/gfx/GFx_InteractiveObject.h:406
namespace ns_Scaleform_GFx_InteractiveObject_GetStateChangeFlags {
struct InteractiveObject;

struct InteractiveObject
{
    uint8_t pad0[0xba];
    unsigned short mba; // +0xba
};


int Scaleform_GFx_InteractiveObject_GetStateChangeFlags(InteractiveObject* apArg1)
{
    return apArg1->mba & 0xf;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_GetStateChangeFlags

// @f4 0x1420ad3f0  Scaleform/gfx/as3/as3_tracer.h:186
namespace ns_Scaleform_GFx_AS3_TR_Block_GetStatePtr {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Block {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* Scaleform_GFx_AS3_TR_Block_GetStatePtr();
};

void* Block::Scaleform_GFx_AS3_TR_Block_GetStatePtr() {
    return unk18;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_Block_GetStatePtr

// @f4 0x1420ad400  Scaleform/gfx/GFx_Button.h:208
void* Scaleform_GFx_Button_GetStateRenderContainer(void* base, int index)
{
    return *(void**)((uint8_t*)base + ((int64_t)index + 7) * 32);
}

// @f4 0x1420ad410  Scaleform/gfx/as3/obj/as3_obj_function.h:172
namespace ns_Scaleform_GFx_AS3_Instances_Function_GetStoredScopeStack {
struct Function
{
    char pad[72];
    char f;
    void* GetStoredScopeStack();
};

void* Function::GetStoredScopeStack()
{
    return &f;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_GetStoredScopeStack

// @f4 0x1420ad420  Scaleform/gfx/as3/as3_traits.h:453
namespace ns_Scaleform_GFx_AS3_Traits_GetStoredScopeStack {
struct Traits;

struct Traits
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    void* GetStoredScopeStack();
};


void* Traits::GetStoredScopeStack()
{
    return &ma8;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetStoredScopeStack

// @f4 0x1420ad430  Scaleform/gfx/as3/as3_vm.cpp:1336
namespace ns_Scaleform_GFx_AS3_GetStrNumber {
extern "C" double strtod_2(const char*, char**);

namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

private:
    bool Result;
};

// src: PC_PDB_2019 0x1420ad430
CheckResult GetStrNumber(ASStringNode* sn, double& result)
{
    if (!sn)
        return false;

    const unsigned int size = sn->Size;
    if (!size)
        return false;

    const char* data = sn->pData;
    if (data[0] < '0' || data[0] > '9')
        return false;

    for (unsigned int i = 1; i < size; ++i) {
        char c = data[i];
        if (c >= '0' && c <= '9')
            continue;
        if (c == '.') {
            for (unsigned int j = i + 1; j < size; ++j) {
                if (data[j] != '0')
                    return false;
            }
            break;
        }
        return false;
    }

    char* end;
    result = strtod_2(data, &end);
    return true;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_GetStrNumber

// @f4 0x1420ad520  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:445
namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_GetString {
struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t* items;
};

struct Object {
    uint64_t first;
    uint64_t second;
};

void Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(uint64_t* item, Object* out, uint32_t index);

Object* Scaleform_GFx_AS3_Abc_ConstPool_GetString(Container* self, Object* dest, uint32_t ind)
{
    Object tmp;
    Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(&self->items[ind], &tmp, ind);
    dest->first = tmp.first;
    dest->second = tmp.second;
    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_GetString

// @f4 0x1420ad5b0  Scaleform/gfx/as3/as3_movieroot.h:851
namespace ns_Scaleform_GFx_AS3_MovieRoot_GetStringManager {
struct MemoryContextImpl
{
    uint8_t unknown000[0x18];
    void* StringMgr;
};

struct MovieRoot
{
    uint8_t unknown000[0x40];
    MemoryContextImpl* inner;
};

void* Scaleform_GFx_AS3_MovieRoot_GetStringManager(MovieRoot* object)
{
    return object->inner->StringMgr;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GetStringManager

// @f4 0x1420ad5c0  Scaleform/gfx/as3/as3_vm.h:2822
namespace ns_Scaleform_GFx_AS3_Object_GetStringManager {
struct Object;
struct Traits;
struct VM;

struct Object
{
    uint8_t pad0[0x28];
    Traits* m28; // +0x28
    void* GetStringManager();
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* m80; // +0x80
};

struct VM
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* Object::GetStringManager()
{
    return m28->m80->m10;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_GetStringManager

// @f4 0x1420ad5d0  Scaleform/gfx/as3/as3_vm.h:2868
namespace ns_Scaleform_GFx_AS3_Traits_GetStringManager {
struct VM {
    uint64_t unk00;
    uint64_t unk08;
    void* value;
};

struct Traits {
    uint8_t unk00[0x80];
    VM* inner;
    void* GetStringManager();
};

void* Traits::GetStringManager()
{
    return inner->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_GetStringManager

// @f4 0x1420ad5e0  Scaleform/gfx/as3/as3_vm.h:1836
uint64_t Scaleform_GFx_AS3_VM_GetStringManager(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1420ad5f0  Scaleform/gfx/as3/as3_value.h:1166
uint64_t Scaleform_GFx_AS3_Value_GetStringNode(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1420ad600  Scaleform/gfx/as3/as3_tracer.h:1642
namespace ns_Scaleform_GFx_AS3_TR_State_GetStringType {
struct State;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct State
{
    Object2* m0; // +0x0
    void* GetStringType();
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x28];
    Object5* m28; // +0x28
};

struct Object5
{
    uint8_t pad0[0x210];
    Object6* m210; // +0x210
};

struct Object6
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* State::GetStringType()
{
    return m0->m20->m28->m28->m210->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_GetStringType

// @f4 0x1420ad620  Scaleform/gfx/as3/as3_tracer.h:1281
namespace ns_Scaleform_GFx_AS3_Tracer_GetStringType {
struct Tracer;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Tracer
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
    void* GetStringType();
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
    uint8_t pad0[0x210];
    Object5* m210; // +0x210
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* Tracer::GetStringType()
{
    return m20->m28->m28->m210->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetStringType

// @f4 0x1420ad640  Scaleform/render/render_shapedatafloat.h:203
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyle_Array {
// src: PC_PDB_2019 0x1420ad640
// Scaleform::Render::ShapeDataFloatTempl<
//     Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle
// Copies the indexed stroke style into the caller's slot.

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int N, class Policy>
class Array
{
};

template <class T, int N, class Policy>
class ArrayLH
{
public:
	T* m_pData;        // 0x0
	int m_size;        // 0x8
	int m_capacity;    // 0xc
	int m_allocFlags;  // 0x10
};

namespace Render
{

class FillStyleType
{
};

struct StrokeStyleType
{
public:
	StrokeStyleType& operator=(StrokeStyleType const& other);

	char m_data[40];
};

// Shared state of a shape data object.
class ShapeDataInterface
{
public:
	virtual ~ShapeDataInterface();

	int m_refCount;   // 0x8
	int m_flags;      // 0xc
};

template <class T>
class ShapeDataFloatTempl : public ShapeDataInterface
{
public:
	virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const;

	int Status;                                                                 // 0x10
	Scaleform::ArrayLH<FillStyleType, 2, Scaleform::ArrayDefaultPolicy> Fills;  // 0x18
	Scaleform::ArrayLH<StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> Strokes;  // 0x30
};

template <class T>
void ShapeDataFloatTempl<T>::GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const
{
	*p = Strokes.m_pData[idx - 1];
}

}   // namespace Render
}   // namespace Scaleform

template void Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int idx, Scaleform::Render::StrokeStyleType* p) const;
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyle_Array

// @f4 0x1420ad660  Scaleform/render/render_shapedatafloat.h:201
namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_Array {
struct Obj
{
    char pad[56];
    int f;
    int Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_Array();
};

int Obj::Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_Array()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_GetStrokeStyleCount_Array

// @f4 0x1420ad670  Scaleform/gfx/as3/as3_avmtextfield.cpp:54
namespace ns_Scaleform_GFx_AS3_AvmTextField_GetStyleSheet {
struct Result
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t* unk28;
};

struct AvmTextField
{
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual bool unkb8();
};

Result* Scaleform_GFx_TextField_GetCSSData(void* object);

uint8_t* Scaleform_GFx_AS3_AvmTextField_GetStyleSheet(AvmTextField* object)
{
    Result* result = Scaleform_GFx_TextField_GetCSSData(*(void**)((uint8_t*)object - 0x30));

    if (object->unkb8())
        return result->unk28 + 0x58;

    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_GetStyleSheet

// @f4 0x1420ad8b0  Scaleform/gfx/gfx_taskmanager.h:164
namespace ns_Scaleform_GFx_StateBag_GetTaskManager {
struct StateBag;
struct Object2;

struct StateBag
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetTaskManager(StateBag* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x18);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetTaskManager

// @f4 0x1420ada90  Scaleform/gfx/as3/as3_movieroot.cpp:3561
namespace ns_Scaleform_GFx_AS3_MovieRoot_GetTextAllocator {
struct MemoryHeap {
    virtual void unk00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void* PointerInHeap(uint32_t id, uint32_t flags);
};

struct SubObject {
    uint8_t unk00[0x10];
    MemoryHeap* factory;
    uint8_t ContainsBlockImpl[0x10];
    void* handle;
};

struct MovieRoot {
    uint8_t unk00[0x40];
    SubObject* sub;
};

void* Scaleform_Render_Text_Allocator_ctor(void* created, MemoryHeap* factory, uint32_t flags);
void Scaleform_RefCountNTSImpl_Release(void* handle);

void* Scaleform_GFx_AS3_MovieRoot_GetTextAllocator(MovieRoot* self)
{
    if (self->sub->handle == 0)
    {
        void* created = self->sub->factory->PointerInHeap(0x90, 0);
        void* handle;
        if (created != 0)
            handle = Scaleform_Render_Text_Allocator_ctor(created, self->sub->factory, 0);
        else
            handle = 0;

        SubObject* sub = self->sub;
        if (sub->handle != 0)
            Scaleform_RefCountNTSImpl_Release(sub->handle);
        sub->handle = handle;
    }
    return self->sub->handle;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_GetTextAllocator

// @f4 0x1420adb80  Scaleform/render/Render_Image.h:1423
uint64_t Scaleform_Render_Image_GetTexture(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1420adb90  Scaleform/render/Render_Image.h:1507
namespace ns_Scaleform_Render_ImageDelegate_GetTexture {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* m28; // +0x28
};

struct Image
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
};


void Scaleform_Render_ImageDelegate_GetTexture(ImageDelegate* apArg1)
{
    apArg1->m28->vf21();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetTexture

// @f4 0x1420adba0  Scaleform/gfx/as3/as3_avmbitmap.h:43
namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetThis {
// src: PC_PDB_2019 0x1420adba0
namespace Scaleform {
namespace GFx {
namespace AS3 {
class ShapeObject {
private:
    class Scaleform::GFx::AS3::ShapeObject * GetThis();
};
}
}
}

class Scaleform::GFx::AS3::ShapeObject * Scaleform::GFx::AS3::ShapeObject::GetThis()
{
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_GetThis

// @f4 0x1420adbb0  Scaleform/gfx/as3/as3_avmloader.h:42
namespace ns_Scaleform_GFx_AS3_AvmLoader_GetThis {
// src: PC_PDB_2019 0x1420adbb0
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmBitmap {
private:
    class Scaleform::GFx::AS3::AvmBitmap * GetThis();
};
}
}
}

class Scaleform::GFx::AS3::AvmBitmap * Scaleform::GFx::AS3::AvmBitmap::GetThis()
{
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmLoader_GetThis

// @f4 0x1420adbc0  Scaleform/gfx/as3/as3_object.h:350
namespace ns_Scaleform_GFx_AS3_PropRef_GetThis {
struct PropRef
{
    char pad[16];
    char f;
    void* Scaleform_GFx_AS3_PropRef_GetThis();
};

void* PropRef::Scaleform_GFx_AS3_PropRef_GetThis()
{
    return &f;
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_GetThis

// @f4 0x1420adbd0  Scaleform/gfx/as3/as3_avmdisplayobj.h:230
namespace ns_Scaleform_GFx_AS3_ShapeObject_GetThis {
namespace Scaleform { namespace GFx { namespace AS3 {
class AvmLoader {
public:
    AvmLoader* GetThis();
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
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
};
}}}

// src: PC_PDB_2019 0x1420adbd0
Scaleform::GFx::AS3::AvmLoader* Scaleform::GFx::AS3::AvmLoader::GetThis() {
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_GetThis

// @f4 0x1420adbe0  Scaleform/gfx/as3/obj/as3_obj_function.h:220
namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_GetThunk {
// Object read by the getter below; only the accessed field is known.
// Fields are named placeholders at their offsets.
class ThunkFunction {
public:
    void* Scaleform_GFx_AS3_Instances_ThunkFunction_GetThunk();

    void* unk00;
    void* _pRCC;
    void* pNext;
    void* pPrev;
    void* unk20;
    void* pTraits;
    void* DynAttrs;
    void* pUserDataHolder;
    void* Prototype;
    void* Thunk;
};

static_assert(offsetof(ThunkFunction, Thunk) == 0x48, "field offset");

// Returns the pointer stored at offset 0x48.
void* ThunkFunction::Scaleform_GFx_AS3_Instances_ThunkFunction_GetThunk()
{
    return Thunk;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_GetThunk

// @f4 0x1420adbf0  Scaleform/gfx/as3/as3_value.h:1738
namespace ns_Scaleform_GFx_AS3_Value_VU_GetThunkFunct {
// src: PC_PDB_2019 0x1420adbf0
namespace Scaleform { namespace GFx { namespace AS3 { struct ThunkInfo; } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Value {
class VU {
public:
    struct Scaleform::GFx::AS3::ThunkInfo const & GetThunkFunct() const;
};
}
}
}
}

struct Scaleform::GFx::AS3::ThunkInfo const & Scaleform::GFx::AS3::Value::VU::GetThunkFunct() const
{
    return **reinterpret_cast<struct Scaleform::GFx::AS3::ThunkInfo const* const*>(reinterpret_cast<const char*>(this));
}
}   // namespace ns_Scaleform_GFx_AS3_Value_VU_GetThunkFunct

// @f4 0x1420adc00  Scaleform/gfx/as3/as3_value.h:977
uint64_t Scaleform_GFx_AS3_Value_GetThunkFunct(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1420adc10  Scaleform/gfx/as3/obj/as3_obj_function.h:468
namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_GetThunkFunctionTraits {
struct Function;

struct Function
{
    uint8_t pad0[0xd8];
    void* ThunkFunctionTraits; // +0xd8
    void* GetThunkFunctionTraits();
};


void* Function::GetThunkFunctionTraits()
{
    return ThunkFunctionTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_GetThunkFunctionTraits

// @f4 0x1420adc20  Scaleform/gfx/as3/obj/as3_obj_function.h:463
namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_GetThunkTraits {
struct Function;

struct Function
{
    uint8_t pad0[0xd0];
    void* ThunkTraits; // +0xd0
    void* GetThunkTraits();
};


void* Function::GetThunkTraits()
{
    return ThunkTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_GetThunkTraits

// @f4 0x1420adc30  Scaleform/gfx/GFx_PlayerImpl.h:701
namespace ns_Scaleform_GFx_MovieImpl_GetTimeElapsedMks {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    unsigned __int64 GetTimeElapsedMks() const;

    char             Unknown000[0x250];
    unsigned __int64 TimeElapsed;
};

// src: PC_PDB_2019 0x1420adc30
// Returns the movie's elapsed time in microseconds.
unsigned __int64 MovieImpl::GetTimeElapsedMks() const
{
    return TimeElapsed;
}

} }
}   // namespace ns_Scaleform_GFx_MovieImpl_GetTimeElapsedMks

// @f4 0x1420adc40  Scaleform/gfx/as3/abc/AS3_Abc.h:1488
namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_GetTo {
// src: PC_PDB_2019 0x1420adc40
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
namespace MethodBodyInfo {
class ExceptionInfo {
public:
    unsigned long GetTo() const;
};
}
}
}
}
}

unsigned long Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo::GetTo() const
{
    return *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(this) + 0x4);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_GetTo

// @f4 0x1420addd0  Scaleform/gfx/GFx_DisplayObject.h:505
namespace ns_Scaleform_GFx_DisplayObjectBase_GetTopMostMouseEntity {
struct Object;

struct Object
{
    void* m0; // +0x0
};


int Scaleform_GFx_DisplayObjectBase_GetTopMostMouseEntity(void* apArg1, void* pt, Object* pdescr)
{
    pdescr->m0 = 0;
    return 2;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetTopMostMouseEntity

// @f4 0x1420adde0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:833
namespace ns_Scaleform_GFx_AS3_ShapeObject_GetTopMostMouseEntity {
// src: PC_PDB_2019 0x1420adde0
namespace Scaleform {
namespace Render {
template <class T> class Point { public: T x; T y; };
template <class T> class Matrix2x4;
}
template <class C> class Ptr { public: C* pObject; C* GetPtr() const { return pObject; } };
namespace GFx {
class InteractiveObject;
class CharacterDef;
class ShapeBaseCharacterDef;
class DisplayObject;
class DisplayObjectBase {
public:
    enum TopMostResult { TopMost_FoundNothing = 0, TopMost_Found = 1, TopMost_Continue = 2, TopMost_FoundDef = 3 };
    struct TopMostDescr {
        InteractiveObject* pResult;
        Render::Point<float> LocalPt;
        const InteractiveObject* pIgnoreMC;
        const DisplayObject* pHitArea;
        unsigned int ControllerIdx;
        bool TestAll;
    };
    virtual ~DisplayObjectBase();
    InteractiveObject* GetTopMostMouseEntityDef(CharacterDef* pdef, const Render::Point<float>& pt, bool testAll, const InteractiveObject* ignoreMC);
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    InteractiveObject* pParent;
};
class DisplayObject : public DisplayObjectBase {
public:
    bool TransformPointToLocalAndCheckBounds(Render::Point<float>* ppt, const Render::Point<float>& pt, bool testAll, const Render::Matrix2x4<float>* pm) const;
    void* pUnknown40; void* pUnknown48; void* pUnknown50; void* pUnknown58;
    void* pUnknown60; void* pUnknown68; void* pUnknown70; void* pUnknown78;
    void* pUnknown80; void* pUnknown88;
};
class DrawingContext {
public:
    bool DefPointTestLocal(const Render::Point<float>& pt, bool testShape, const DisplayObjectBase* pinst) const;
};
class CharacterDef {};
class ShapeBaseCharacterDef : public CharacterDef {};
namespace AS3 {
class AvmDisplayObj { public: void* pUnknown00; void* pUnknown08; void* pUnknown10; void* pUnknown18; void* pUnknown20; void* pUnknown28; void* pUnknown30; };
class ShapeObject : public DisplayObject, public AvmDisplayObj {
public:
    virtual TopMostResult GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr);
    Ptr<ShapeBaseCharacterDef> pDef;
    Ptr<DrawingContext> pDrawing;
};

DisplayObjectBase::TopMostResult ShapeObject::GetTopMostMouseEntity(const Render::Point<float>& pt, TopMostDescr* pdescr)
{
    if (pDrawing.GetPtr())
    {
        Render::Point<float> p;
        if (TransformPointToLocalAndCheckBounds(&p, pt, true, 0) &&
            pDrawing.GetPtr()->DefPointTestLocal(p, true, this))
        {
            pdescr->pResult = pParent;
            return TopMost_Found;
        }
    }
    else
    {
        pdescr->pResult = GetTopMostMouseEntityDef(pDef.GetPtr(), pt, pdescr->TestAll, pdescr->pIgnoreMC);
        if (pdescr->pResult)
            return TopMost_FoundDef;
    }
    return TopMost_Continue;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_GetTopMostMouseEntity

// @f4 0x1420ade90  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:144
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetTopParent {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct AvmInteractiveObj;
struct DisplayObject;
struct DisplayObjectBase;
struct ASMovieRootBase;

struct AvmInteractiveObj
{
    void* GetTopParent(void* ignoreLockRoot) const;
    uint8_t pad0[0x18];
    DisplayObject* m18; // +0x18
};

struct DisplayObject
{
    uint8_t pad0[0x38];
    DisplayObjectBase* m38; // +0x38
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
    virtual void* vf68(void*, void*);
    uint8_t pad8[0x18];
    ASMovieRootBase* m20; // +0x20
};

struct ASMovieRootBase
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


// src: PC_PDB_2019 0x1420ade90
void* AvmInteractiveObj::GetTopParent(void* ignoreLockRoot) const
{
    if (this->m18->m38 != 0 && this->m18->m38->m20->m20 == 2)
    {
        return this->m18->m38->vf68(ignoreLockRoot, this->m18);
    }
    return this->m18;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_GetTopParent

// @f4 0x1420adec0  Scaleform/gfx/GFx_DisplayObject.h:534
namespace ns_Scaleform_GFx_DisplayObjectBase_GetTopParent {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class InteractiveObject;

class DisplayObjectInterface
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
    virtual InteractiveObject* unknown220(bool flag);
};

class DisplayObjectBase : public DisplayObjectInterface
{
public:
    uint8_t unknown008[0x30];
    DisplayObjectBase* parent;
};

}
}

Scaleform::GFx::InteractiveObject* Scaleform_GFx_DisplayObjectBase_GetTopParent(const Scaleform::GFx::DisplayObjectBase* object, bool ignoreLockRoot)
{
    Scaleform::GFx::DisplayObjectBase* parent = object->parent;
    if (!parent)
        return nullptr;
    return parent->unknown220(ignoreLockRoot);
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetTopParent

// @f4 0x1420adee0  Scaleform/gfx/as3/as3_avmstage.h:99
namespace ns_Scaleform_GFx_AS3_Stage_GetTopParent {
// src: PC_PDB_2019 0x1420adee0

namespace Scaleform
{
namespace GFx
{
class InteractiveObject
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void reserved06();
    virtual void reserved07();
    virtual void reserved08();
    virtual void reserved09();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void reserved29();
    virtual void reserved30();
    virtual void reserved31();
    virtual void reserved32();
    virtual void reserved33();
    virtual void reserved34();
    virtual void reserved35();
    virtual void reserved36();
    virtual void reserved37();
    virtual void reserved38();
    virtual void reserved39();
    virtual void reserved40();
    virtual void reserved41();
    virtual void reserved42();
    virtual void reserved43();
    virtual void reserved44();
    virtual void reserved45();
    virtual void reserved46();
    virtual void reserved47();
    virtual void reserved48();
    virtual void reserved49();
    virtual void reserved50();
    virtual void reserved51();
    virtual void reserved52();
    virtual void reserved53();
    virtual void reserved54();
    virtual void reserved55();
    virtual void reserved56();
    virtual void reserved57();
    virtual void reserved58();
    virtual void reserved59();
    virtual void reserved60();
    virtual void reserved61();
    virtual void reserved62();
    virtual void reserved63();
    virtual void reserved64();
    virtual void reserved65();
    virtual void reserved66();
    virtual void reserved67();
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot) const;
};

namespace AS3
{
class Stage : public InteractiveObject
{
public:
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot) const;

private:
    unsigned char m_state[0x30];
    InteractiveObject* m_delegate;
};
}
}
}

Scaleform::GFx::InteractiveObject* Scaleform::GFx::AS3::Stage::GetTopParent(bool ignoreLockRoot) const
{
    if (!m_delegate)
    {
        return const_cast<Stage*>(this);
    }
    return m_delegate->GetTopParent(ignoreLockRoot);
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_GetTopParent

// @f4 0x1420ae0e0  Scaleform/gfx/GFx_DisplayObject.h:682
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_GFx_DisplayObjectBase_GetType()
{
    return 1;
}

// @f4 0x1420ae0f0  Scaleform/render/Render_Context.h:398
namespace ns_Scaleform_Render_ContextImpl_EntryData_GetType {
struct EntryData
{
    char pad[8];
    unsigned short f;
    unsigned short Scaleform_Render_ContextImpl_EntryData_GetType();
};

unsigned short EntryData::Scaleform_Render_ContextImpl_EntryData_GetType()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryData_GetType

// @f4 0x1420ae100  Scaleform/gfx/as3/abc/AS3_Abc.h:687
// src: PC_PDB_2019 0x1420ae100
// Scaleform::GFx::AS3::Abc::TraitInfo::GetType() const
// Returns the low nibble of the trait kind field (offset 0).
int Scaleform_GFx_AS3_Abc_TraitInfo_GetType(const unsigned char* kind)
{
    return *kind & 0xf;
}

// @f4 0x1420ae110  Scaleform/gfx/as3/abc/AS3_Abc.h:1754
namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_GetTypeName {
struct TraitInfo {
    uint8_t flags;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint32_t unk04;
    uint32_t unk08;
    int32_t index;
};

struct File {
    uint8_t unk00[0xb0];
    void* Const_Pool_const_multiname_Data_Data;
    uint8_t unk_b8[0x128 - 0xb8];
    void** AS3_Classes_Info_Data_Data;
};

struct Entry {
    uint8_t unk00[0x24];
    int32_t index;
};

void* Scaleform_GFx_AS3_Abc_TraitInfo_GetTypeName(TraitInfo* node, File* f)
{
    uint32_t kind = node->flags & 0xf;
    if (kind != 0 && kind != 6)
    {
        Entry* entry = (Entry*)f->AS3_Classes_Info_Data_Data[node->index];
        return (uint8_t*)f->Const_Pool_const_multiname_Data_Data + (int64_t)entry->index * 16;
    }
    return (uint8_t*)f->Const_Pool_const_multiname_Data_Data + (int64_t)node->index * 16;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_GetTypeName

// @f4 0x1420ae150  Scaleform/gfx/as3/as3_vm.h:1963
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Scaleform_GFx_AS3_VM_GetUI();
};

// Scaleform_GFx_AS3_VM_GetUI: returns the pointer stored at offset 0x20 of the object.
void * Object20::Scaleform_GFx_AS3_VM_GetUI()
{
    return this->unk20;
}

// @f4 0x1420ae160  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:423
namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_GetUInt {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

// Constant pool of an ABC file; only the unsigned-int table is used here.
class ConstPool
{
public:
    unsigned long GetUInt(unsigned __int64 ind) const;

    unsigned long        DoubleCount;
    const unsigned char* Doubles;
    long*                ConstIntData;
    unsigned __int64     ConstIntSize;
    unsigned __int64     ConstIntPolicy;
    unsigned long*       ConstUIntData;
};

// src: PC_PDB_2019 0x1420ae160
// Returns entry ind of the unsigned-int constant table.
unsigned long ConstPool::GetUInt(unsigned __int64 ind) const
{
    return ConstUIntData[ind];
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_ConstPool_GetUInt

// @f4 0x1420ae170  Scaleform/gfx/as3/as3_tracer.h:1660
namespace ns_Scaleform_GFx_AS3_TR_State_GetUIntType {
struct State;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct State
{
    Object2* m0; // +0x0
    void* GetUIntType();
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x28];
    Object5* m28; // +0x28
};

struct Object5
{
    uint8_t pad0[0x208];
    Object6* m208; // +0x208
};

struct Object6
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* State::GetUIntType()
{
    return m0->m20->m28->m28->m208->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_GetUIntType

// @f4 0x1420ae190  Scaleform/gfx/as3/as3_tracer.h:1293
namespace ns_Scaleform_GFx_AS3_Tracer_GetUIntType {
struct Tracer;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Tracer
{
    uint8_t pad0[0x20];
    Object2* CF; // +0x20
    void* GetUIntType();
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
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* Tracer::GetUIntType()
{
    return CF->m28->m28->m208->mc8;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetUIntType

// @f4 0x1420ae1b0  Scaleform/render/Render_Image.h:1484
namespace ns_Scaleform_Render_ImageDelegate_GetUVGenMatrix {
// src: PC_PDB_2019 0x1420ae1b0

namespace Scaleform
{
namespace Render
{
template <typename T>
class Matrix2x4;

class TextureManager;

// The image interface the delegate forwards to. Its full virtual order is not
// described by the shared headers; only the slot this forwarder reaches is named.
class ImageBase
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void reserved06();
    virtual void reserved07();
    virtual void reserved08();
    virtual void reserved09();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();

    virtual void GetUVNormMatrix(Matrix2x4<float>* mat, TextureManager* manager);
};

class ImageDelegate
{
public:
    virtual void GetUVNormMatrix(Matrix2x4<float>* mat, TextureManager* manager);

private:
    unsigned char m_delegateState[0x20];
    ImageBase* m_image;
};
}
}

void Scaleform::Render::ImageDelegate::GetUVNormMatrix(Matrix2x4<float>* mat, TextureManager* manager)
{
    m_image->GetUVNormMatrix(mat, manager);
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetUVGenMatrix

// @f4 0x1420ae1c0  Scaleform/render/Render_Image.h:1486
namespace ns_Scaleform_Render_ImageDelegate_GetUVNormMatrix {
struct Object;
struct Image;

struct Object
{
    uint8_t pad0[0x28];
    Image* m28; // +0x28
};

struct Image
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
};


void Scaleform_Render_ImageDelegate_GetUVNormMatrix(Object* apArg1)
{
    apArg1->m28->vf23();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetUVNormMatrix

// @f4 0x1420ae1d0  Scaleform/gfx/as3/as3_value.cpp:364
extern int v_AS3_All;
extern int S9_AS3_All;
extern void* v_Bonus_pWeakProxy_AS3_All;
void atexit_atonexit(void (*)());
void atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

void* Scaleform_GFx_AS3_Value_GetUndefined()
{
    if ((S9_AS3_All & 1) == 0)
    {
        S9_AS3_All = S9_AS3_All | 1;
        v_AS3_All = 0;
        v_Bonus_pWeakProxy_AS3_All = 0;
        atexit_atonexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
    }
    return &v_AS3_All;
}

// @f4 0x1420ae250  Scaleform/gfx/GFx_Loader.h:1435
namespace ns_Scaleform_GFx_StateBag_GetUrlNavigator {
struct StateBag;
struct Object2;

struct StateBag
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetUrlNavigator(StateBag* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x24);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetUrlNavigator

// @f4 0x1420ae270  Scaleform/render/Render_Image.h:1499
namespace ns_Scaleform_Render_ImageDelegate_GetUse {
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
};


void Scaleform_Render_ImageDelegate_GetUse(ImageDelegate* apArg1)
{
    apArg1->pImage->vf12();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_GetUse

// @f4 0x1420ae280  Scaleform/gfx/as3/as3_object.h:919
namespace ns_Scaleform_GFx_AS3_Object_GetUserData {
struct Node
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x38];
    Node* node;
    uint64_t GetUserData();
};

uint64_t Object::GetUserData()
{
    Node* node = this->node;
    if (node != nullptr)
        return node->unknown008;
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_GetUserData

// @f4 0x1420ae290  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1632
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetUserData {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void* Scaleform_GFx_Value_ObjectInterface_GetUserData(void* apArg1, Object* pdata)
{
    if (pdata != 0)
    {
        if (pdata->m38 != 0)
        {
            return pdata->m38->m8;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetUserData

// @f4 0x1420ae590  Scaleform/gfx/as3/as3_vtable.cpp:94
namespace ns_Scaleform_GFx_AS3_VTable_GetValue {
// src: PC_PDB_2019 0x1420ae590
namespace Scaleform { namespace GFx { namespace AS3 {
typedef unsigned int U32; typedef unsigned __int64 U64;
class Value {
public:
  U32 Flags; U64 Bonus; struct VU { U64 v[2]; } value;
  __forceinline bool IsWeakRef() const { return (Flags >> 9) & 1; }
  __forceinline void AddRef() const {
    int k = (int)(Flags & 0x1f);
    if ((int)k <= 9) return;
    if (IsWeakRef()) { ++*(int*)Bonus; return; }
    switch (k) {
    case 10: ++*(int*)(value.v[0] + 0x18); break;
    case 11: case 12: case 13: case 14: case 15: { int* p=(int*)value.v[0]; if(p) p[8]=(p[8]+1)&0x8fbfffff; break; }
    case 16: case 17: { int* p=(int*)value.v[1]; if(p) p[8]=(p[8]+1)&0x8fbfffff; break; }
    }
  }
  Value() {}
};
class AbsoluteIndex { public: __int64 Index; };
class VTable { public: void* pTraits; Value* VTMethods_data; Value GetValue(AbsoluteIndex ind) const; };
Value VTable::GetValue(AbsoluteIndex ind) const {
  Value* m = VTMethods_data + (U32)ind.Index;
  U32 flags = m->Flags;
  U32 type = flags & 0x1f;
  Value result;
  if (type == 6) {
    void* traits = pTraits;
    result.Flags = 7; result.Bonus = 0; result.value.v[1] = (U64)traits;
    *(U32*)&result.value.v[0] = (U32)ind.Index;
  } else {
    Value* d = &result;
    d->Flags = m->Flags;
    d->Bonus = m->Bonus;
    d->value.v[0] = m->value.v[0];
    d->value.v[1] = m->value.v[1];
    m->AddRef();
  }
  return result;
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_VTable_GetValue

// @f4 0x1420ae640  Scaleform/gfx/as3/obj/as3_obj_global.h:173
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_GetValueArray {
struct GlobalObjectCPP
{
    uint8_t unk00[0xb0];
    uint64_t Values_Data_Data;
    uint64_t GetValueArray(uint32_t index);
};

uint64_t GlobalObjectCPP::GetValueArray(uint32_t ind)
{
    return (uint64_t)ind * 32 + Values_Data_Data;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_GetValueArray

// @f4 0x1420ae650  Scaleform/gfx/as3/as3_tracer.cpp:2114
namespace ns_Scaleform_GFx_AS3_TR_State_GetValueArray_AS3_All {
// src: PC_PDB_2019 0x1420ae650
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace TR
{

// The set the state's value arrays are merged from.
enum MergeSet
{
    MERGE_SET_0,
    MERGE_SET_1,
    MERGE_SET_2
};

// One inline value array of the state.
struct ValueArray
{
    unsigned char m_data[0x20]; // 0x00
};

class State
{
public:
    ValueArray const& GetValueArray(MergeSet ms) const;

private:
    unsigned char unknown_00[0x18]; // 0x00
    ValueArray m_arrayA;            // 0x18
    ValueArray m_arrayB;            // 0x38
    ValueArray m_arrayC;            // 0x58
};

// Picks the array the merge set names.
ValueArray const& State::GetValueArray(MergeSet ms) const
{
    ValueArray const* pArray = 0;
    switch (ms)
    {
    case MERGE_SET_0:
        pArray = &m_arrayB;
        break;
    case MERGE_SET_1:
        pArray = &m_arrayC;
        break;
    case MERGE_SET_2:
        pArray = &m_arrayA;
        break;
    }
    return *pArray;
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_TR_State_GetValueArray_AS3_All

// @f4 0x1420ae670  Scaleform/gfx/as3/as3_tracer.cpp:2134
namespace ns_Scaleform_GFx_AS3_TR_State_GetValueArray_AS3_All_2 {
// src: PC_PDB_2019 0x1420ae670
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace TR
{

// The set the state's value arrays are merged from.
enum MergeSet
{
    MERGE_SET_0,
    MERGE_SET_1,
    MERGE_SET_2
};

// One inline value array of the state.
struct ValueArray
{
    unsigned char m_data[0x20]; // 0x00
};

class State
{
public:
    ValueArray const& GetValueArray(MergeSet ms) const;

private:
    unsigned char unknown_00[0x18]; // 0x00
    ValueArray m_arrayA;            // 0x18
    ValueArray m_arrayB;            // 0x38
    ValueArray m_arrayC;            // 0x58
};

// Picks the array the merge set names.
ValueArray const& State::GetValueArray(MergeSet ms) const
{
    ValueArray const* pArray = 0;
    switch (ms)
    {
    case MERGE_SET_0:
        pArray = &m_arrayB;
        break;
    case MERGE_SET_1:
        pArray = &m_arrayC;
        break;
    case MERGE_SET_2:
        pArray = &m_arrayA;
        break;
    }
    return *pArray;
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_TR_State_GetValueArray_AS3_All_2

// @f4 0x1420ae690  Scaleform/gfx/as3/abc/AS3_Abc.h:558
namespace ns_Scaleform_GFx_AS3_Abc_MetadataInfo_Item_GetValueInd {
// src: PC_PDB_2019 0x1420ae690
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
namespace MetadataInfo {
class Item {
public:
    long GetValueInd() const;
};
}
}
}
}
}

long Scaleform::GFx::AS3::Abc::MetadataInfo::Item::GetValueInd() const
{
    return *reinterpret_cast<const long*>(reinterpret_cast<const char*>(this) + 0x4);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MetadataInfo_Item_GetValueInd

// @f4 0x1420ae6a0  Scaleform/gfx/as3/as3_slot.h:273
namespace ns_Scaleform_GFx_AS3_SlotInfo_GetValueInd {
namespace Scaleform { namespace GFx { namespace AS3 {

class SlotInfo
{
public:
    long GetValueInd() const;

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    void* pNs;
    void* CTraits;
    void* File;
    const void* TI;
};

// src: PC_PDB_2019 0x1420ae6a0
long SlotInfo::GetValueInd() const
{
    return ValueInd;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_GetValueInd

// @f4 0x1420ae6b0  Scaleform/gfx/as3/as3_tracer.h:1756
namespace ns_Scaleform_GFx_AS3_TR_State_GetValueTraits {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Traits;

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    Traits* VTraits;

    enum KindType {
        kUndefined = 0,
        kClass = 8,
        kFunction = 9
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
};

class VM {
public:
    char pad00[0x1D0];
    Traits* pTraitsA; // +0x1D0
    Traits* pTraitsB; // +0x1D8
    char pad1E0[0x90];
    Traits* pTraitsUndefined; // +0x270

    Traits& GetValueTraits(const Value& v) const;
};

struct VMHolder2 {
    char pad00[0x28];
    VM* pVM;
};

struct VMHolder1 {
    char pad00[0x28];
    VMHolder2* pH2;
};

struct Holder0 {
    char pad00[0x20];
    VMHolder1* pH1;

    VM* GetVM() const { return pH1->pH2->pVM; }
};

class Helper {
public:
    Holder0* pH0;

    Traits* GetTraits(const Value& v) const;
};

Traits* Helper::GetTraits(const Value& v) const {
    Holder0* h = pH0;
    Traits* tr;
    switch (v.GetKind()) {
    case Value::kUndefined:
        tr = h->GetVM()->pTraitsUndefined;
        break;
    case Value::kClass:
        tr = v.VTraits;
        break;
    case Value::kFunction:
        tr = v.VTraits;
        break;
    default:
        tr = &h->GetVM()->GetValueTraits(v);
        break;
    }
    if (tr) {
        VM* vm = h->GetVM();
        if (tr == vm->pTraitsA)
            return vm->pTraitsB;
    }
    return tr;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_GetValueTraits

// @f4 0x1420ae730  Scaleform/gfx/as3/as3_tracer.cpp:8972
namespace ns_Scaleform_GFx_AS3_Tracer_GetValueTraits {
// src: PC_PDB_2019 0x1420ae730
// Scaleform::GFx::AS3::Tracer::GetValueTraits

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Traits;
class VM;
class MethodInfo;

class CallFrame
{
public:
    unsigned char pad_00[0x28];   // +0x00
    MethodInfo* pMI;              // +0x28
    unsigned char pad_30[0x10];   // +0x30
    Traits* pSuperTraits;         // +0x40
};

class MethodInfo
{
public:
    unsigned char pad_00[0x28];   // +0x00
    VM* pVM;                      // +0x28
};

class Value
{
public:
    unsigned int Flags;           // +0x00
    unsigned char pad_04[0x0C];   // +0x04
    void* pValue;                 // +0x10
};

class VM
{
public:
    unsigned char pad_000[0x1D0]; // +0x000
    Traits* pObjectTraits;        // +0x1D0
    Traits* pClassTraits;         // +0x1D8
    unsigned char pad_1E0[0x270 - 0x1E0];
    Traits* pDefaultTraits;       // +0x270

    Traits& Scaleform_GFx_AS3_VM_GetValueTraits(const Value& v) const;
};

class Traits
{
public:
    unsigned char pad_00[0x90];   // +0x00
    Traits* pParent;              // +0x90
};

class Tracer
{
public:
    unsigned char pad_00[0x20];   // +0x00
    const CallFrame& CF;          // +0x20

    const Traits* GetValueTraits(const Value& v, bool super_tr) const;
};

const Traits* Tracer::GetValueTraits(const Value& v, bool super_tr) const
{
    const Traits* pTraits;

    if (super_tr)
    {
        pTraits = CF.pSuperTraits;
        if (pTraits)
            goto done;
    }

    int iType = v.Flags & 0x1F;
    switch (iType)
    {
    case 0:
        pTraits = CF.pMI->pVM->pDefaultTraits;
        break;
    case 8:
        pTraits = (const Traits*)v.pValue;
        break;
    case 9:
        pTraits = (const Traits*)v.pValue;
        break;
    default:
        pTraits = &CF.pMI->pVM->Scaleform_GFx_AS3_VM_GetValueTraits(v);
        break;
    }

    if (pTraits && pTraits == CF.pMI->pVM->pObjectTraits)
        pTraits = CF.pMI->pVM->pClassTraits;

done:
    if (super_tr && pTraits)
        return pTraits->pParent;

    return pTraits;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetValueTraits

// @f4 0x1420ae7f0  Scaleform/gfx/as3/as3_vm.cpp:4802
namespace ns_Scaleform_GFx_AS3_VM_GetValueTraits {
struct Target
{
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x98];
    void* unkC8;
    void* unkD0;
    uint8_t unkD8[0x10];
    void* unkE8;
};

struct VM
{
    uint8_t unk000[0x1d8];
    Target* slot0;
    Target* slot1;
    Target* slot2;
    Target* slot3;
    Target* slot4;
    Target* slot5;
    Target* slot6;
    Target* slot7;
    uint8_t unk218[0x58];
    void* unk270;
};

struct Value
{
    uint32_t type;
    uint8_t unk04[0x0c];
    Target* target;
};

void* Scaleform_GFx_AS3_VM_GetValueTraits(VM* context, Value* v)
{
    int type = (int)(v->type & 0x1f);

    switch (type)
    {
    case 1:
        return context->slot3->unkC8;
    case 2:
        return context->slot5->unkC8;
    case 3:
        return context->slot6->unkC8;
    case 4:
        return context->slot4->unkC8;
    case 10:
        if (v->target != 0)
            return context->slot7->unkC8;
        return context->slot0->unkC8;
    case 11:
        return context->slot1->unkC8;
    case 12:
    case 13:
    case 14:
    case 15:
        if ((type >= 12 && type <= 15) || type == 10)
        {
            if (v->target == 0)
                return context->slot0->unkC8;
        }
        return v->target->unk28;
    case 5:
        return context->slot2->unkD0;
    case 7:
        return context->slot2->unkE8;
    case 9:
        return v->target;
    case 16:
        return context->slot2->unkD0;
    case 17:
        return context->slot2->unkE8;
    case 8:
        return v->target;
    default:
        return context->unk270;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetValueTraits

// @f4 0x1420ae920  Scaleform/gfx/as3/as3_value.cpp:1974
namespace ns_Scaleform_GFx_AS3_STPtr_GetValueUnsafe {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class GASRefCountBase {
public:
    uint8_t pad00[0x20];
    uint32_t refCount;
};

class Value {
public:
    struct VU {
        uint64_t first;
        uint64_t second;
    };

    uint32_t Flags;
    uint8_t pad04[4];
    uint64_t Bonus;
    VU value;
};

class STPtr {
public:
    GASRefCountBase* pObject;
    void GetValueUnsafe(Value& v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_GFx_AS3_Value_SetNull(Scaleform::GFx::AS3::Value* value);
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Function(Scaleform::GFx::AS3::Value* value, void* object);
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Namespace(Scaleform::GFx::AS3::Value* value, void* object);

// src: PC_PDB_2019 0x1420ae920
void Scaleform::GFx::AS3::STPtr::GetValueUnsafe(Scaleform::GFx::AS3::Value& v)
{
    STPtr* self = this;
    if (self->pObject == nullptr)
        goto setNull;

    uint64_t objectBits = (uint64_t)self->pObject & 0xfffffffffffffff8ui64;
    uint32_t kind = (uint32_t)self->pObject & 6U;

    Scaleform::GFx::AS3::Value::VU spare;
    spare.first = objectBits;

    switch (kind) {
    case 0:
        v.Flags &= 0xffffffecU;
        v.Flags |= 0xcU;
        break;
    case 2:
        v.Flags &= 0xffffffedU;
        v.Flags |= 0xdU;
        break;
    case 4:
        Scaleform_GFx_AS3_Value_AssignUnsafe_Function(&v, (void*)objectBits);
        return;
    case 6:
        Scaleform_GFx_AS3_Value_AssignUnsafe_Namespace(&v, (void*)objectBits);
        return;
    default:
        goto setNull;
    }

    v.value = spare;

    if (objectBits != 0) {
        Scaleform::GFx::AS3::GASRefCountBase* object = (Scaleform::GFx::AS3::GASRefCountBase*)objectBits;
        object->refCount = (object->refCount + 1U) & 0x8fbfffffU;
    }
    return;

setNull:
    Scaleform_GFx_AS3_Value_SetNull(&v);
}
}   // namespace ns_Scaleform_GFx_AS3_STPtr_GetValueUnsafe

// @f4 0x1420af0d0  Scaleform/gfx/as3/as3_vm.cpp:1288
namespace ns_Scaleform_GFx_AS3_GetVectorInd_Multiname {
// Largest value that fits a 32-bit vector index.
extern const double real_41efffffffe00000;

struct CheckResult
{
    bool Result;
};

union ValueData
{
    int AsInt;
    double AsNumber;
    void* AsString;
};

struct MultinameValue
{
    int Flags;
    unsigned int Unused04;
    unsigned __int64 Unused08;
    ValueData Data;
    unsigned __int64 Unused18;
};

struct Multiname
{
    unsigned int Kind;
    unsigned int Unused04;
    unsigned __int64 Object;
    MultinameValue Name;
};

extern CheckResult* Scaleform_GFx_AS3_GetVectorInd_ASStringNode(CheckResult* result, void* str, unsigned long& ind);
extern double modf_2(double value, double* intPart);

// src: PC_PDB_2019 0x1420af0d0  Scaleform::GFx::AS3::GetVectorInd
CheckResult* Scaleform_GFx_AS3_GetVectorInd_Multiname(CheckResult* result, const Multiname* prop_name, unsigned long& ind)
{
    bool ok = false;
    CheckResult nested;
    int value;
    double number;

    switch (prop_name->Name.Flags & 0x1f)
    {
    case 2:
        value = prop_name->Name.Data.AsInt;
        if (value < 0)
            break;
        ind = value;
        ok = true;
        break;
    case 3:
        value = prop_name->Name.Data.AsInt;
        ind = value;
        ok = true;
        break;
    case 4:
        {
            number = prop_name->Name.Data.AsNumber;
            if (number >= 0.0)
            {
                double n;
                if (modf_2(number, &n) == 0.0)
                {
                    if (number <= real_41efffffffe00000)
                    {
                        ind = (unsigned long)(__int64)number;
                        ok = true;
                    }
                }
            }
        }
        break;
    case 10:
        ok = Scaleform_GFx_AS3_GetVectorInd_ASStringNode(&nested, prop_name->Name.Data.AsString, ind)->Result;
        break;
    default:
        break;
    }

    result->Result = ok;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_GetVectorInd_Multiname

// @f4 0x1420af190  Scaleform/gfx/as3/as3_vm.cpp:1270
namespace ns_Scaleform_GFx_AS3_GetVectorInd_ASStringNode {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3 {

struct CheckResult { bool Result; CheckResult(bool r) : Result(r) {} };

extern "C" double strtod_2(const char* s, char** end);

// src: PC_PDB_2019 0x1420af190
CheckResult GetVectorInd(ASStringNode* sn, unsigned long& ind)
{
    bool ok = false;
    if (sn && sn->Size)
    {
        const char* p = sn->pData;
        unsigned int size = sn->Size;
        if ((unsigned char)(p[0] - '0') <= 9)
        {
            bool valid = true;
            for (unsigned int i = 1; i < size; ++i)
            {
                char c = p[i];
                if ((unsigned char)(c - '0') > 9)
                {
                    if (c != '.')
                    {
                        valid = false;
                        break;
                    }
                    for (unsigned int j = i + 1; j < size; ++j)
                    {
                        if (p[j] != '0')
                        {
                            valid = false;
                            break;
                        }
                    }
                    break;
                }
            }
            if (valid)
            {
            char* end;
            double d = strtod_2(p, &end);
            if (d <= 4294967295.0)
            {
                ind = (unsigned long)d;
                ok = true;
            }
            }
        }
    }
    return CheckResult(ok);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_GetVectorInd_ASStringNode

// @f4 0x1420af290  Scaleform/gfx/GFx_DisplayObject.h:384
namespace ns_Scaleform_GFx_DisplayObjectBase_GetVisible {
struct DisplayObjectBase {
    uint8_t unk00[0x6a];
    uint16_t flags;
};

uint32_t Scaleform_GFx_DisplayObjectBase_GetVisible(const DisplayObjectBase* obj)
{
    return (obj->flags >> 14) & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetVisible

// @f4 0x1420af2a0  Scaleform/gfx/as3/as3_tracer.h:1335
namespace ns_Scaleform_GFx_AS3_Tracer_GetVoidType {
struct Tracer;
struct CallFrame;
struct VMAbcFile;
struct VM;

struct Tracer
{
    uint8_t pad0[0x20];
    CallFrame* m20; // +0x20
    void* GetVoidType();
};

struct CallFrame
{
    uint8_t pad0[0x28];
    VMAbcFile* m28; // +0x28
};

struct VMAbcFile
{
    uint8_t pad0[0x28];
    VM* m28; // +0x28
};

struct VM
{
    uint8_t pad0[0x270];
    void* m270; // +0x270
};


void* Tracer::GetVoidType()
{
    return m20->m28->m28->m270;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_GetVoidType

// @f4 0x1420af2c0  Scaleform/gfx/as3/as3_value.cpp:1207
namespace ns_Scaleform_GFx_AS3_Value_GetWeakBase {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class GASRefCountBase;

class Value
{
public:
    GASRefCountBase* GetWeakBase() const;

    unsigned long Flags;                    // +0x00
    unsigned int m_pad_0004;                // +0x04
    unsigned __int64 Bonus;                 // +0x08
    GASRefCountBase* pObject;               // +0x10
    GASRefCountBase* pWeakProxy;            // +0x18
};

// src: PC_PDB_2019 0x1420af2c0
GASRefCountBase* Value::GetWeakBase() const
{
    switch (static_cast<int>(Flags & 0x1F))
    {
    case 0xB:
        return pObject;
    case 0x10:
    case 0x11:
        return pWeakProxy;
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
        return pObject;
    default:
        return nullptr;
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_GetWeakBase

// @f4 0x1420af2f0  Scaleform/gfx/GFx_Input.h:451
namespace ns_Scaleform_GFx_MouseState_GetWheelDelta {
// src: PC_PDB_2019 0x1420af2f0
namespace Scaleform {
namespace GFx {
class MouseState {
public:
    int GetWheelDelta() const;
};
}
}

int Scaleform::GFx::MouseState::GetWheelDelta() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace ns_Scaleform_GFx_MouseState_GetWheelDelta

// @f4 0x1420af300  Scaleform/gfx/as3/as3_value.h:1183
namespace ns_Scaleform_GFx_AS3_Value_GetWith {
struct Value {
    uint32_t flags;
    uint32_t GetWith();
};

uint32_t Value::GetWith()
{
    return (flags >> 8) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_GetWith

// @f4 0x1420af310  Scaleform/gfx/GFx_DisplayObject.h:438
namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldMatrix_AS3_All {
namespace Scaleform {
namespace Render {

template <typename T>
struct Matrix2x4Data {
    T m00;
    T m01;
    T m02;
    T m03;
    T m10;
    T m11;
    T m12;
    T m13;
};

template <typename T>
struct Matrix2x4 : Matrix2x4Data<T> {
};

} // namespace Render

namespace GFx {

struct DisplayObjectBase {
    Scaleform::Render::Matrix2x4<float> GetWorldMatrix() const;
};

} // namespace GFx
} // namespace Scaleform

void Scaleform_GFx_DisplayObjectBase_GetWorldMatrix(void* self, Scaleform::Render::Matrix2x4<float>* matrix);

// src: PC_PDB_2019 0x1420af310
Scaleform::Render::Matrix2x4<float> Scaleform::GFx::DisplayObjectBase::GetWorldMatrix() const
{
    Scaleform::Render::Matrix2x4<float> matrix;
    matrix.m00 = 1.0f;
    matrix.m01 = 0.0f;
    matrix.m02 = 0.0f;
    matrix.m03 = 0.0f;
    matrix.m10 = 0.0f;
    matrix.m11 = 1.0f;
    matrix.m12 = 0.0f;
    matrix.m13 = 0.0f;
    Scaleform_GFx_DisplayObjectBase_GetWorldMatrix((void*)this, &matrix);
    return matrix;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_GetWorldMatrix_AS3_All

// @f4 0x1420af610  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1459
namespace ns_Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_uint {
// src: PC_PDB_2019 0x1420af610

namespace Scaleform { namespace GFx {

class MovieImpl;

namespace AS3 {

class FrameCounter
{
public:
    void QueueFrameActions();
};

// The object that owns the frame counter (offset 0x118).
struct FrameOwner
{
    int unk000, unk004, unk008, unk00c;
    int unk010, unk014, unk018, unk01c;
    int unk020, unk024, unk028, unk02c;
    int unk030, unk034, unk038, unk03c;
    int unk040, unk044, unk048, unk04c;
    int unk050, unk054, unk058, unk05c;
    int unk060, unk064, unk068, unk06c;
    int unk070, unk074, unk078, unk07c;
    int unk080, unk084, unk088, unk08c;
    int unk090, unk094, unk098, unk09c;
    int unk0a0, unk0a4, unk0a8, unk0ac;
    int unk0b0, unk0b4, unk0b8, unk0bc;
    int unk0c0, unk0c4, unk0c8, unk0cc;
    int unk0d0, unk0d4, unk0d8, unk0dc;
    int unk0e0, unk0e4, unk0e8, unk0ec;
    int unk0f0, unk0f4, unk0f8, unk0fc;
    int unk100, unk104, unk108, unk10c;
    int unk110, unk114;
    FrameCounter* pFrameCounter;   // +0x118
};

class MovieRoot
{
public:
    enum ActionLevel
    {
        ActionLevel_Queue = 0,
        ActionLevel_Base = 1,
        ActionLevel_Clip = 3
    };

    void ExecuteActionQueue(ActionLevel level);

    int unk000, unk004, unk008, unk00c;
    int unk010, unk014, unk018, unk01c;
    int unk020, unk024, unk028, unk02c;
    int unk030, unk034, unk038, unk03c;
    int unk040, unk044, unk048, unk04c;
    int unk050, unk054, unk058, unk05c;
    int unk060, unk064, unk068, unk06c;
    int unk070, unk074, unk078, unk07c;
    int unk080, unk084, unk088, unk08c;
    int unk090, unk094, unk098, unk09c;
    int unk0a0, unk0a4, unk0a8, unk0ac;
    int unk0b0, unk0b4, unk0b8, unk0bc;
    int unk0c0, unk0c4, unk0c8, unk0cc;
    int unk0d0, unk0d4, unk0d8, unk0dc;
    int unk0e0, unk0e4, unk0e8, unk0ec;
    int unk0f0, unk0f4, unk0f8, unk0fc;
    int unk100, unk104, unk108, unk10c;
    int unk110, unk114, unk118, unk11c;
    int unk120, unk124, unk128, unk12c;
    int unk130, unk134, unk138, unk13c;
    int unk140, unk144, unk148, unk14c;
    int unk150, unk154;
    FrameOwner* pFrameOwner;   // +0x158
};

}   // namespace AS3

// The slot of a GFx value that refers to a display object.
struct ValueInfo
{
    int unk00, unk04, unk08, unk0c;
    int unk10, unk14, unk18, unk1c;
    int unk20, unk24, unk28, unk2c;
    int unk30, unk34, unk38, unk3c;
    int unk40, unk44, unk48, unk4c;
    int unk50, unk54, unk58, unk5c;
    int unk60, unk64, unk68, unk6c;
    unsigned char unk70;
    char unk71, unk72, unk73, unk74, unk75, unk76, unk77;
    int unk78;
};

struct ValueData
{
    int unk00, unk04, unk08, unk0c;
    int unk10, unk14, unk18, unk1c;
    int unk20, unk24;
    ValueInfo* pInfo;      // +0x28
    int unk30, unk34, unk38, unk3c;
    int unk40, unk44, unk48, unk4c;
    int unk50, unk54, unk58, unk5c;
    void* pDisplay;        // +0x60
};

// The display object a value refers to: its vtable slots and the flags word.
class DisplayObject
{
public:
    virtual void unk000();
    virtual void unk001();
    virtual void unk002();
    virtual void unk003();
    virtual void unk004();
    virtual void unk005();
    virtual void unk006();
    virtual void unk007();
    virtual void unk008();
    virtual void unk009();
    virtual void unk010();
    virtual void unk011();
    virtual void unk012();
    virtual void unk013();
    virtual void unk014();
    virtual void unk015();
    virtual void unk016();
    virtual void unk017();
    virtual void unk018();
    virtual void unk019();
    virtual void unk020();
    virtual void unk021();
    virtual void unk022();
    virtual void unk023();
    virtual void unk024();
    virtual void unk025();
    virtual void unk026();
    virtual void unk027();
    virtual void unk028();
    virtual void unk029();
    virtual void unk030();
    virtual void unk031();
    virtual void unk032();
    virtual void unk033();
    virtual void unk034();
    virtual void unk035();
    virtual void unk036();
    virtual void unk037();
    virtual void unk038();
    virtual void unk039();
    virtual void unk040();
    virtual void unk041();
    virtual void unk042();
    virtual void unk043();
    virtual void unk044();
    virtual void unk045();
    virtual void unk046();
    virtual void unk047();
    virtual void unk048();
    virtual void unk049();
    virtual void unk050();
    virtual void unk051();
    virtual void unk052();
    virtual void unk053();
    virtual void unk054();
    virtual void unk055();
    virtual void unk056();
    virtual void unk057();
    virtual void unk058();
    virtual void unk059();
    virtual void unk060();
    virtual void unk061();
    virtual void unk062();
    virtual void unk063();
    virtual void unk064();
    virtual void unk065();
    virtual void unk066();
    virtual void unk067();
    virtual void unk068();
    virtual void unk069();
    virtual void unk070();
    virtual void unk071();
    virtual void unk072();
    virtual void unk073();
    virtual void unk074();
    virtual void unk075();
    virtual void unk076();
    virtual void unk077();
    virtual void unk078();
    virtual void unk079();
    virtual void unk080();
    virtual void unk081();
    virtual void unk082();
    virtual void unk083();
    virtual void unk084();
    virtual void unk085();
    virtual void unk086();
    virtual void unk087();
    virtual void unk088();
    virtual void unk089();
    virtual void unk090();
    virtual void unk091();
    virtual void unk092();
    virtual void unk093();
    virtual void unk094();
    virtual void unk095();
    virtual void unk096();
    virtual void unk097();
    virtual void unk098();
    virtual void unk099();
    virtual void unk100();
    virtual void unk101();
    virtual void unk102();
    virtual void unk103();
    virtual void unk104();
    virtual void unk105();
    virtual void unk106();
    virtual void unk107();
    virtual void unk108();
    virtual void unk109();
    virtual void GotoFrame(int frame);
    virtual void unk111();
    virtual void unk112();
    virtual void unk113();
    virtual void SetPlaying(int play);

    int unk08, unk0c, unk10, unk14;
    int unk18, unk1c, unk20, unk24;
    int unk28, unk2c, unk30, unk34;
    int unk38, unk3c, unk40, unk44;
    int unk48, unk4c, unk50, unk54;
    int unk58, unk5c, unk60, unk64;
    short unk68;
    unsigned short unk6a;
};

class MovieImpl
{
public:
    int unk00, unk04, unk08, unk0c;
    int unk10, unk14;
    AS3::MovieRoot* pMovieRoot;   // +0x18
};

namespace Value {

class ObjectInterface
{
public:
    virtual void unk00();
    MovieImpl* pMovieRoot;    // +0x08

    bool GotoAndPlay(void* pdata, unsigned int frame, bool stop);
};

bool ObjectInterface::GotoAndPlay(void* pdata, unsigned int frame, bool stop)
{
    AS3::MovieRoot* pRoot = pMovieRoot->pMovieRoot;
    ValueData* pData = (ValueData*)pdata;
    ValueInfo* pInfo = pData->pInfo;

    // Only values that wrap a live display object can be moved.
    bool isObject = ((pInfo->unk70 >> 5) & 1) == 0;
    if ((unsigned)(pInfo->unk78 - 17) >= 12 || !isObject)
        return false;

    DisplayObject* pObject = (DisplayObject*)pData->pDisplay;
    bool canPlay = ((pObject->unk6a >> 10) & 1) != 0;
    if (!canPlay)
        return false;

    pObject->GotoFrame((int)frame - 1);
    pObject->SetPlaying(stop ? 1 : 0);

    pRoot->pFrameOwner->pFrameCounter->QueueFrameActions();
    pRoot->ExecuteActionQueue(AS3::MovieRoot::ActionLevel_Queue);
    pRoot->ExecuteActionQueue(AS3::MovieRoot::ActionLevel_Base);
    pRoot->ExecuteActionQueue(AS3::MovieRoot::ActionLevel_Clip);
    return true;
}

}
}}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_uint

// @f4 0x1420af6f0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1429
namespace ns_Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_char {
struct FrameCounterHolder
{
    uint8_t unk00[0x118];
    void* frameCounter;
};

struct MovieRoot
{
    uint8_t unk00[0x158];
    FrameCounterHolder* holder;
};

struct MovieImpl
{
    uint8_t unk00[0x18];
    MovieRoot* pRoot;
};

struct ObjectInterface
{
    void* unk00;
    MovieImpl* pMovieRoot;
};

struct State
{
    uint8_t unk00[0x70];
    uint8_t flags;
    uint8_t unk71[7];
    int32_t type;
};

struct DisplayObject
{
    void** vtbl;
    uint8_t unk08[0x62];
    uint16_t flags;
};

struct PData
{
    uint8_t unk00[0x28];
    State* state;
    uint8_t unk30[0x30];
    DisplayObject* display;
};

typedef bool (*ResolveFrameFn)(DisplayObject* self, void* frame, uint32_t* frameNum, bool advance);
typedef void (*GotoFrameFn)(DisplayObject* self, uint32_t frameNum);
typedef void (*SetPlayStateFn)(DisplayObject* self, int stop);

extern "C" void Scaleform_GFx_AS3_FrameCounter_QueueFrameActions(void* frameCounter);
extern "C" void Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(MovieRoot* root, uint32_t level);

// src: PC_PDB_2019 0x1420af6f0
bool Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_char(ObjectInterface* object, PData* pdata, void* frame, bool stop)
{
    MovieImpl* movie = object->pMovieRoot;
    uint32_t type = (uint32_t)pdata->state->type;
    MovieRoot* root = movie->pRoot;
    if ((uint32_t)(type - 0x11) < 0xc)
    {
        uint8_t flagBits = pdata->state->flags;
        uint8_t shifted = flagBits >> 5;
        uint8_t inverted = ~shifted;
        if ((inverted & 1) != 0)
        {
            DisplayObject* display = pdata->display;
            uint16_t displayFlags = display->flags;
            uint8_t bitFlags = (uint8_t)(displayFlags >> 10);
            if ((bitFlags & 1) != 0)
            {
                uint32_t frameNum;
                if (((ResolveFrameFn)display->vtbl[0x360 / 8])(display, frame, &frameNum, true))
                {
                    ((GotoFrameFn)display->vtbl[0x370 / 8])(display, frameNum);
                    ((SetPlayStateFn)display->vtbl[0x390 / 8])(display, stop != 0);
                    Scaleform_GFx_AS3_FrameCounter_QueueFrameActions(root->holder->frameCounter);
                    Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(root, 0);
                    Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(root, 1);
                    Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(root, 3);
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_char

// @f4 0x1420af7f0  Scaleform/gfx/GFx_InteractiveObject.h:391
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_InteractiveObject_GotoFrame() {
}

// @f4 0x1420af800  Scaleform/gfx/as3/as3_avmstage.cpp:430
struct GotoFrameTarget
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
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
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
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
};

struct StageObject
{
    uint8_t unknown000[0x110];
    GotoFrameTarget* target;
};

void Scaleform_GFx_AS3_Stage_GotoFrame(StageObject* object, unsigned int frame)
{
    GotoFrameTarget* target = object->target;
    if (target != NULL)
        target->unknown370();
}

// @f4 0x1420af820  Scaleform/gfx/as3/as3_value.h:2205
namespace ns_Scaleform_GFx_AS3_GreaterThan {
struct CheckResult
{
    unsigned char m0;
    CheckResult() {}
};

CheckResult Scaleform_GFx_AS3_AbstractLessThan(int* val_res, void* l, void* r);

CheckResult Scaleform_GFx_AS3_GreaterThan(bool& result, void* l, void* r)
{
    CheckResult res;
    int val_res = Scaleform::GFx::AS3::undefined3;
    res = Scaleform_GFx_AS3_AbstractLessThan(&val_res, r, l);
    result = val_res == Scaleform::GFx::AS3::true3;
    return res;
}
}   // namespace ns_Scaleform_GFx_AS3_GreaterThan

// @f4 0x1420af870  Scaleform/gfx/as3/as3_value.h:2233
namespace ns_Scaleform_GFx_AS3_GreaterThanOrEqual {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

Object* Scaleform_GFx_AS3_AbstractLessThan(void*, void*);

void* Scaleform_GFx_AS3_GreaterThanOrEqual(Object3* apArg1, Object2* apArg2)
{
    int tmp;
    char tmp2;
    tmp = 0;
    int value = (Scaleform_GFx_AS3_AbstractLessThan(&tmp2, &tmp))->m0;
    apArg2->m0 = (tmp == 2);
    apArg1->m0 = value;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_GreaterThanOrEqual

// @f4 0x1420af9d0  Scaleform/gfx/GFx_DisplayObject.h:287
namespace ns_Scaleform_GFx_DisplayObjectBase_Has3D {
// src: reasoned
struct PoolEntry {
    char pad[0xa];
    unsigned short flags;
};

bool Scaleform_GFx_DisplayObjectBase_Has3D(char* self)
{
    char* p = *(char**)(self + 0x48);
    if (p) {
        char* page = (char*)((unsigned long long)p & 0xfffffffffffff000ULL);
        long long idx = (p - page - 0x38) / 0x38;
        char* table = *(char**)(page + 0x20);
        PoolEntry** slots = (PoolEntry**)(table + 0x28);
        PoolEntry* e = slots[(unsigned)idx];
        if (((unsigned char)(e->flags >> 9)) & 1) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_Has3D

// @f4 0x1420afa30  Scaleform/gfx/as3/as3_avmdisplayobj.h:169
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_HasAS3Obj {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct AvmDisplayObj
{
    uint8_t unknown000[0x8];
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
    bool HasAS3Obj() const;
};

bool AvmDisplayObj::HasAS3Obj() const
{
    return pAS3RawPtr != nullptr || pAS3CollectiblePtr != nullptr;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_HasAS3Obj

// @f4 0x1420afa50  Scaleform/gfx/GFx_DisplayObject.h:252
namespace ns_Scaleform_GFx_DisplayObjectBase_HasAvmObject {
struct DisplayObjectBase;

struct DisplayObjectBase
{
    uint8_t pad0[0x6d];
    unsigned char m6d; // +0x6d
    bool HasAvmObject();
};


bool DisplayObjectBase::HasAvmObject()
{
    return (m6d != 0);
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_HasAvmObject

// @f4 0x1420afa60  Scaleform/gfx/gfx_charposinfo.h:163
namespace ns_Scaleform_GFx_CharPosInfo_HasBlendMode {
struct CharPosInfo {
    uint8_t unk00[0x62];
    uint16_t flags;
    uint32_t HasBlendMode() const;
};

uint32_t CharPosInfo::HasBlendMode() const
{
    return (flags >> 7) & 1;
}
}   // namespace ns_Scaleform_GFx_CharPosInfo_HasBlendMode

// @f4 0x1420afa70  Scaleform/gfx/gfx_charposinfo.h:64
namespace ns_Scaleform_GFx_CharPosInfoFlags_HasBlendMode {
// src: PC_PDB_2019 0x1420afa70

namespace Scaleform
{
    namespace GFx
    {
        // The packed flags of a character position record.
        class CharPosInfoFlags
        {
        public:
            bool HasBlendMode() const;

            unsigned short Flags;
        };

        // src: PC_PDB_2019 0x1420afa70
        bool CharPosInfoFlags::HasBlendMode() const
        {
            return ((Flags >> 7) & 1) != 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_CharPosInfoFlags_HasBlendMode

// @f4 0x1420afa80  Scaleform/gfx/as3/as3_avmdisplayobj.h:194
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_HasClassName {
struct AvmDisplayObj;

struct AvmDisplayObj
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    bool HasClassName();
};


bool AvmDisplayObj::HasClassName()
{
    return (m20 != 0);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_HasClassName

// @f4 0x1420afa90  Scaleform/gfx/gfx_charposinfo.h:169
namespace ns_Scaleform_GFx_CharPosInfo_HasClassName {
struct CharPosInfo {
    uint8_t unk00[0x62];
    uint16_t unk62;
    uint32_t HasClassName() const;
};

uint32_t CharPosInfo::HasClassName() const
{
    return (unk62 >> 8) & 1;
}
}   // namespace ns_Scaleform_GFx_CharPosInfo_HasClassName

// @f4 0x1420afaa0  Scaleform/gfx/gfx_charposinfo.h:70
namespace ns_Scaleform_GFx_CharPosInfoFlags_HasClassName {
struct CharPosInfoFlags {
    uint16_t flags;
    uint32_t HasClassName() const;
};

uint32_t CharPosInfoFlags::HasClassName() const
{
    return (flags >> 8) & 1;
}
}   // namespace ns_Scaleform_GFx_CharPosInfoFlags_HasClassName

// @f4 0x1420afab0  Scaleform/gfx/as3/as3_traits.h:368
namespace ns_Scaleform_GFx_AS3_Traits_HasConstructorSetup {
struct Traits;

struct Traits
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};


bool Scaleform_GFx_AS3_Traits_HasConstructorSetup(Traits* apArg1)
{
    return (apArg1->m88 != 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_HasConstructorSetup

// @f4 0x1420afac0  Scaleform/gfx/gfx_charposinfo.h:162
namespace ns_Scaleform_GFx_CharPosInfo_HasCxform {
// src: PC_PDB_2019 0x1420afac0

namespace Scaleform
{
    namespace GFx
    {
        // The packed flags of a character position record.
        class CharPosInfoFlags
        {
        public:
            unsigned short Flags;
        };

        // The placement record of one character; its flags word sits at 0x62.
        class CharPosInfo
        {
        public:
            bool HasCxform() const;

        private:
            uint8_t m_reserved[0x62];
            CharPosInfoFlags Flags;
        };

        // src: PC_PDB_2019 0x1420afac0
        bool CharPosInfo::HasCxform() const
        {
            return ((Flags.Flags >> 3) & 1) != 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_CharPosInfo_HasCxform

// @f4 0x1420afad0  Scaleform/gfx/gfx_charposinfo.h:63
namespace ns_Scaleform_GFx_CharPosInfoFlags_HasCxform {
struct CharPosInfoFlags
{
    uint16_t Flags;
    uint32_t HasCxform() const;
};

uint32_t CharPosInfoFlags::HasCxform() const
{
    return (Flags >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_CharPosInfoFlags_HasCxform

// @f4 0x1420afae0  Scaleform/gfx/as3/abc/AS3_Abc.h:740
namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_HasDefaultValue {
struct TraitInfo;

struct TraitInfo
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    bool HasDefaultValue();
};


bool TraitInfo::HasDefaultValue()
{
    return (m14 > 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_TraitInfo_HasDefaultValue

// @f4 0x1420afaf0  Scaleform/gfx/as3/as3_avmsprite.h:252
namespace ns_Scaleform_GFx_AS3_AvmSprite_HasDrawingContext {
struct AvmSprite;
struct Object2;

struct AvmSprite
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
    bool HasDrawingContext();
};

struct Object2
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};


bool AvmSprite::HasDrawingContext()
{
    return (m18->m120 != 0);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_HasDrawingContext

// @f4 0x1420afb10  Scaleform/gfx/GFx_Sprite.h:195
namespace ns_Scaleform_GFx_Sprite_HasDrawingContext {
struct Sprite;

struct Sprite
{
    uint8_t pad0[0x120];
    void* pDrawingAPI; // +0x120
    bool HasDrawingContext();
};


bool Sprite::HasDrawingContext()
{
    return (pDrawingAPI != 0);
}
}   // namespace ns_Scaleform_GFx_Sprite_HasDrawingContext

// @f4 0x1420afb20  Scaleform/gfx/as3/as3_value.h:234
namespace ns_Scaleform_GFx_AS3_ThunkInfo_HasEllipsis {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct ThunkInfo
{
    void* Method;
    const void* ArgType;
    const char* Name;
    const char* NamespaceName;

    unsigned __int64 NsKind : 4;
    unsigned __int64 CodeType_ : 2;
    unsigned __int64 MinArgNum_ : 3;
    unsigned __int64 MaxArgNum_ : 12;
    unsigned __int64 Ellipsis_ : 1;
    unsigned __int64 DefArgNum_ : 10;

    const void* DefArgValue;

    bool HasEllipsis() const;
};

// src: PC_PDB_2019 0x1420afb20
bool ThunkInfo::HasEllipsis() const
{
    return Ellipsis_ != 0;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkInfo_HasEllipsis

// @f4 0x1420afb30  Scaleform/gfx/as3/as3_movieroot.h:614
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_HasEntries {
struct ActionQueueType
{
    void* unk00;
    void* unk08;
    void* unk10;
    bool HasEntries(int index);
};

bool ActionQueueType::HasEntries(int lvl)
{
    return this[lvl].unk00 != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_HasEntries

// @f4 0x1420afb50  Scaleform/gfx/as3/as3_avmbutton.h:74
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmButton_HasEventHandler()
{
    return false;
}

// @f4 0x1420afb54
namespace ns_Scaleform_GFx_AS3_AvmButton_HasEventHandler_AS3_All_2 {
namespace Scaleform {
namespace GFx {
class EventId;
namespace AS3 {

struct AvmDisplayObjPrimaryBase {
    virtual ~AvmDisplayObjPrimaryBase();
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
    char pad[0x30];
};

struct AvmDisplayObjSecondaryBase {
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

class AvmDisplayObj : public AvmDisplayObjPrimaryBase, public AvmDisplayObjSecondaryBase {
public:
    // src: RTTI 0x1420afb54
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmDisplayObj>();
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_HasEventHandler_AS3_All_2

// @f4 0x1420afb60
namespace ns_Scaleform_GFx_AS3_AvmButton_HasEventHandler_AS3_All_3 {
namespace Scaleform {
namespace GFx {
class EventId;

namespace AS3 {
// src: reasoned from the two event dispatch interfaces
class EventDispatcher
{
public:
    virtual bool HasEventHandler(const EventId& event) const = 0;

private:
    std::aligned_storage<64, 8>::type dispatcherState;
};

class EventHandlerInterface
{
public:
    virtual bool HasEventHandler(const EventId& event) const = 0;
};

// src: PC_PDB_2019 0x1420afb60
class AvmDisplayObj : public EventDispatcher, public EventHandlerInterface
{
public:
    virtual bool HasEventHandler(const EventId& event) const override;
};

AvmDisplayObj displayObject;
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_HasEventHandler_AS3_All_3

// @f4 0x1420afb70  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:176
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmDisplayObj_HasEventHandler()
{
    return false;
}

// @f4 0x1420afb80  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:90
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmDisplayObjContainer_HasEventHandler()
{
    return false;
}

// @f4 0x1420afb84
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_HasEventHandler_AS3_All_2 {
namespace Scaleform {
namespace GFx {
class EventId;
namespace AS3 {

struct AvmButtonPrimaryBase {
    virtual ~AvmButtonPrimaryBase();
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
    char pad[0x30];
};

struct AvmButtonSecondaryBase {
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

class AvmButton : public AvmButtonPrimaryBase, public AvmButtonSecondaryBase {
public:
    // src: RTTI 0x1420afb84
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmButton>();
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_HasEventHandler_AS3_All_2

// @f4 0x1420afb90
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_HasEventHandler_AS3_All_3 {
namespace Scaleform {
namespace GFx {
class EventId;
namespace AS3 {

struct AvmButtonPrimaryBase {
    virtual ~AvmButtonPrimaryBase();
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
    char pad[0x40];
};

struct AvmButtonSecondaryBase {
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

class AvmButton : public AvmButtonPrimaryBase, public AvmButtonSecondaryBase {
public:
    // src: RTTI 0x1420afb90
    virtual bool HasEventHandler(const Scaleform::GFx::EventId& id) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmButton>();
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_HasEventHandler_AS3_All_3

// @f4 0x1420afba0  Scaleform/gfx/as3/as3_avmsprite.h:111
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmSprite_HasEventHandler()
{
    return false;
}

// @f4 0x1420afba4
namespace ns_Scaleform_GFx_AS3_AvmSprite_HasEventHandler_AS3_All_2 {
// src: PC_PDB_2019 0x1420afba4
// The tentative TraitInfo::HasDefaultValue label does not describe the thunk.
// src: reasoned from the two virtual interfaces and secondary base displacement.
struct PrimaryInterface
{
    virtual void Scaleform_GFx_AS3_AvmSprite_HasEventHandler() = 0;
    unsigned char kind;
    long name_ind;
    long SlotId;
    long Ind;
    struct ValueDetail
    {
        long index;
        long type;
    } default_value;
    struct MetaInfo
    {
        long* indices;
        size_t size;
        size_t capacity;
    } meta_info;
};

struct SecondaryInterface
{
    virtual void Scaleform_GFx_AS3_AvmSprite_HasEventHandler() = 0;
};

struct CompleteObject : PrimaryInterface, SecondaryInterface
{
    virtual void Scaleform_GFx_AS3_AvmSprite_HasEventHandler();
};

CompleteObject instance;
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_HasEventHandler_AS3_All_2

// @f4 0x1420afbb0
namespace ns_Scaleform_GFx_AS3_AvmSprite_HasEventHandler_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_HasEventHandler();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_HasEventHandler();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420afbb0
    virtual void Scaleform_GFx_AS3_AvmSprite_HasEventHandler();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_HasEventHandler_AS3_All_3

// @f4 0x1420afbbc
namespace ns_Scaleform_GFx_AS3_AvmSprite_HasEventHandler_AS3_All_4 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_HasEventHandler();
    char pad[0x48];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_HasEventHandler();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    virtual void Scaleform_GFx_AS3_AvmSprite_HasEventHandler();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_HasEventHandler_AS3_All_4

// @f4 0x1420afbd0  Scaleform/gfx/as3/as3_avmtextfield.h:104
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_AvmTextField_HasEventHandler()
{
    return false;
}

// @f4 0x1420afbd4
namespace ns_Scaleform_GFx_AS3_AvmTextField_HasEventHandler_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmTextField_HasEventHandler();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmTextField_HasEventHandler();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420afbd4
    virtual void Scaleform_GFx_AS3_AvmTextField_HasEventHandler();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_HasEventHandler_AS3_All_2

// @f4 0x1420afbe0
namespace ns_Scaleform_GFx_AS3_AvmTextField_HasEventHandler_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmTextField_HasEventHandler();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmTextField_HasEventHandler();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420afbe0
    virtual void Scaleform_GFx_AS3_AvmTextField_HasEventHandler();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_HasEventHandler_AS3_All_3

// @f4 0x1420afbf0  Scaleform/gfx/as3/as3_gc.h:306
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_HasFinalize {
struct UnkObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

uint32_t Scaleform_GFx_AS3_RefCountBaseGC_328_HasFinalize(UnkObject* obj)
{
    return (obj->flags >> 0x19) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_HasFinalize

// @f4 0x1420afc00  Scaleform/gfx/as3/as3_vm.h:536
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_VMAbcFile_HasFinalize_GC()
{
    return true;
}

// @f4 0x1420afc10  Scaleform/gfx/as3/as3_avmsprite.cpp:405
namespace ns_Scaleform_GFx_AS3_AvmSprite_HasFrameScript {
struct DisplayObject
{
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
};

struct AvmSprite
{
    uint64_t unk00;
    uint64_t unk08;
    DisplayObject* object;
    void HasFrameScript();
};

void AvmSprite::HasFrameScript()
{
    uint64_t raw = (uint64_t)this->object;
    if (raw == 0)
        raw = unk08;

    if ((raw & 1) != 0)
        raw -= 1;

    if (raw == 0)
        return;

    uint64_t raw2 = (uint64_t)this->object;
    if (raw2 == 0)
        raw2 = unk08;

    if ((raw2 & 1) != 0)
        raw2 -= 1;

    DisplayObject* object = (DisplayObject*)raw2;
    object->unka8();
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_HasFrameScript

// @f4 0x1420afc50  Scaleform/gfx/GFx_SpriteDef.h:187
namespace ns_Scaleform_GFx_SpriteDef_HasFrame_down {
namespace Scaleform
{
	namespace GFx
	{
		class SpriteDef
		{
		public:
			bool HasFrame_down() const;

			uint8_t unk00[0x58];
			uint8_t Flags;  // 58
		};

		// src: PC_PDB_2019 0x1420afc50
		bool SpriteDef::HasFrame_down() const
		{
			return ((Flags >> 1) & 1) != 0;
		}
	}
}
}   // namespace ns_Scaleform_GFx_SpriteDef_HasFrame_down

// @f4 0x1420afc60  Scaleform/gfx/GFx_SpriteDef.h:188
namespace ns_Scaleform_GFx_SpriteDef_HasFrame_over {
// src: PC_PDB_2019 0x1420afc60

namespace Scaleform
{
    namespace GFx
    {
        // A sprite definition; its flags byte sits at 0x58.
        class SpriteDef
        {
        public:
            bool HasFrame_over() const;

        private:
            uint8_t m_reserved[0x58];
            unsigned char Flags;
        };

        // src: PC_PDB_2019 0x1420afc60
        bool SpriteDef::HasFrame_over() const
        {
            return ((Flags >> 2) & 1) != 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_SpriteDef_HasFrame_over

// @f4 0x1420afc70  Scaleform/gfx/GFx_SpriteDef.h:186
namespace ns_Scaleform_GFx_SpriteDef_HasFrame_up {
struct SpriteDef;

struct SpriteDef
{
    uint8_t pad0[0x58];
    unsigned char Flags; // +0x58
    int HasFrame_up();
};


int SpriteDef::HasFrame_up()
{
    return Flags & 1;
}
}   // namespace ns_Scaleform_GFx_SpriteDef_HasFrame_up

// @f4 0x1420afc80  Scaleform/gfx/GFx_DisplayObject.h:657
namespace ns_Scaleform_GFx_DisplayObjectBase_HasIndirectTransform {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum
    {
        Mask_IndirectTransform = 0x8000
    };

    bool HasIndirectTransform() const;

    char           Unknown000[0x68];
    unsigned short ClipDepth;
    unsigned short Flags;
};

// src: PC_PDB_2019 0x1420afc80
// True when the object is drawn through an indirect transform (top flag bit).
bool DisplayObjectBase::HasIndirectTransform() const
{
    return (Flags & Mask_IndirectTransform) != 0;
}

} }
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_HasIndirectTransform

// @f4 0x1420afc90  Scaleform/gfx/GFx_DisplayObject.h:920
namespace ns_Scaleform_GFx_DisplayObject_HasInstanceBasedName {
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObject
        {
        public:
            bool HasInstanceBasedName() const;

            uint8_t  m_unk000[0x88];  // 0x000
            uint16_t m_flags;         // 0x088
        };

        bool DisplayObject::HasInstanceBasedName() const
        {
            return (m_flags >> 1) & 1;
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayObject_HasInstanceBasedName

// @f4 0x1420afca0  Scaleform/gfx/GFx_InteractiveObject.h:396
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_InteractiveObject_HasLooped()
{
    return false;
}

// @f4 0x1420b0250  Scaleform/gfx/as3/as3_object.cpp:91
namespace ns_Scaleform_GFx_AS3_HasPublicNamespace {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {

template <class T>
int ReadU30(const T*& p);

struct NamespaceInfo {
    int Kind; // +0x00
    char pad04[0x14]; // total 0x18

    bool IsPublic() const {
        return Kind == 0 || Kind == 4;
    }
};

struct Multiname {
    int Ind; // +0x00
    char pad04[8];
    int Kind; // +0x0c
};

struct ConstPool {
    char pad00[0x58];
    NamespaceInfo* Namespaces; // +0x58
    char pad60[0x10];
    const unsigned char** NamespaceSets; // +0x70
    char pad78[0x28];
    NamespaceInfo AnyNamespace; // +0xa0

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const {
        return ind == 0 ? AnyNamespace : Namespaces[ind];
    }

    bool HasPublicNamespace(const Multiname& mn) const;
};

bool ConstPool::HasPublicNamespace(const Multiname& mn) const {
    switch (mn.Kind & 3) {
    case 0:
    case 1:
        return GetNamespace(mn.Ind).IsPublic();
    }
    const unsigned char* ptr = NamespaceSets[mn.Ind];
    unsigned int count = static_cast<unsigned int>(ReadU30<unsigned char>(ptr));
    for (unsigned int i = 0; i < count; ++i) {
        unsigned int nsInd = static_cast<unsigned int>(ReadU30<unsigned char>(ptr));
        if (GetNamespace(nsInd).IsPublic()) {
            return true;
        }
    }
    return false;
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_HasPublicNamespace

// @f4 0x1420b03c0  Scaleform/gfx/as3/as3_avmtextfield.cpp:42
extern uint64_t Scaleform_GFx_TextField_GetCSSData(uint64_t);

uint8_t Scaleform_GFx_AS3_AvmTextField_HasStyleSheet(int64_t self)
{
  int64_t cSSData;

  cSSData = Scaleform_GFx_TextField_GetCSSData((uint64_t)(*(uint64_t *)(self + -0x30)));
  if ((cSSData == 0) || (*(int64_t *)(cSSData + 0x28) == 0)) {
    return 0;
  }
  return 1;
}

// @f4 0x1420b04e0  Scaleform/gfx/as3/as3_movieroot.cpp:279
namespace ns_Scaleform_GFx_AS3_MovieRoot_Init {
struct MovieRoot {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140(void* arg) = 0;

    uint64_t field08;
    void* field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t fieldB8;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t fieldE0;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t fieldF8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    void* field158;
};

void Scaleform_GFx_AS3_MovieRoot_CreateStage(MovieRoot* obj, void* arg);
void Scaleform_GFx_MovieImpl_SetLevelMovie(void* target, uint32_t reserved, void* value);

bool Scaleform_GFx_AS3_MovieRoot_Init(MovieRoot* obj, void* pmovieDef)
{
    obj->unk20();
    Scaleform_GFx_AS3_MovieRoot_CreateStage(obj, pmovieDef);
    Scaleform_GFx_MovieImpl_SetLevelMovie(obj->field10, 0, obj->field158);
    obj->unk140(obj->field158);
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_Init

// @f4 0x1420b0540  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:728
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_InitClassName {
struct Notifier;

struct AvmDisplayObj;
struct MemoryHeap;

struct AvmDisplayObj
{
    uint8_t pad0[0x18];
    void* pDispObj; // +0x18
    void* pClassName; // +0x20
    void InitClassName(void* apArg2);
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void* unk70(void*, __int64, int);
};

extern Notifier* Scaleform_Memory_pGlobalHeap;
void* memcpy_2(void*, void*, __int64);

void AvmDisplayObj::InitClassName(void* className)
{
    if (pClassName == 0)
    {
        __int64 cur = strlen((const char*)className);
        void* result = (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk70(pDispObj, cur + 1, 0);
        memcpy_2(result, className, cur + 1);
        pClassName = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_InitClassName

// @f4 0x1420b05c0  Scaleform/gfx/as3/as3_object.h:634
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Object_InitInstance() {
}

// @f4 0x1420b05d0  Scaleform/gfx/as3/as3_traits.cpp:930
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_Traits_InitOnDemand() {
}

// @f4 0x1420b05e0  Scaleform/gfx/as3/as3_traits.cpp:1447
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_InitOnDemand {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {

struct DetailData
{
    uint8_t unknown008[0x80];
    uint64_t unknown088;
};

struct Detail : DetailData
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

struct Traits
{
    uint8_t unknown000[0xc8];
    Detail* unknown0c8;
};

}
}
}
}

void Scaleform_GFx_AS3_ClassTraits_Traits_InitOnDemand(const Scaleform::GFx::AS3::ClassTraits::Traits* object)
{
    Scaleform::GFx::AS3::ClassTraits::Detail* detail = object->unknown0c8;
    if (detail->unknown088 != 0)
        return;
    detail->unknown050();
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_InitOnDemand

// @f4 0x1420b0600  Scaleform/gfx/as3/as3_object.cpp:2043
namespace ns_Scaleform_GFx_AS3_Class_InitPrototype {
namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class Value {};

            struct EmptyBase1 {};
            struct EmptyBase2 {};

            class GASRefCountBase : public EmptyBase1, public EmptyBase2 {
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
                virtual void v13();
                virtual void v14();
                virtual void v15();
                virtual void v16();
                virtual void v17();
                virtual void v18();
                virtual void v19();
                virtual void v20();
                virtual void v21();
                virtual void v22();
                uint8_t pad[32];
            };

            class Object : public GASRefCountBase {
            public:
                virtual void InitPrototype(Object& obj) const;
                uint8_t pad_obj[16];
            };

            class Class : public Object {
            public:
                virtual void InitPrototype(Object& obj) const;
                void InitPrototypeFromVTable(Object& obj, Value (Class::*fn)(const Value&) const) const;

            protected:
                void AddConstructor(Object& obj) const;

            private:
                Value ConvertCheckType(const Value& v) const;

            public:
                Class* ParentClass;
                Object* pPrototype;
            };
        }
    }
}

// src: PC_PDB_2019 0x1420b0600
void Scaleform::GFx::AS3::Class::InitPrototype(Object& obj) const {
    if (ParentClass != nullptr) {
        ParentClass->InitPrototype(obj);
    }
    InitPrototypeFromVTable(obj, &Class::ConvertCheckType);
    AddConstructor(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Class_InitPrototype

// @f4 0x1420b0670  Scaleform/gfx/as3/as3_udbase.cpp:43
void Scaleform_GFx_AS3_Class_AddConstructor();

void Scaleform_GFx_AS3_Classes_UDBase_InitPrototype(void)
{
    Scaleform_GFx_AS3_Class_AddConstructor();
    return;
}

// @f4 0x1420b08a0  Scaleform/gfx/as3/as3_object.cpp:2038
// addr: 0x1420b08a0
// src: reasoned

extern "C" void Scaleform_GFx_AS3_Class_ConvertCheckType(void);
extern "C" void Scaleform_GFx_AS3_Class_InitPrototypeFromVTable(void* this_ptr, void* obj, void* cb);

struct As3MethodPair
{
    void* func;
    uint32_t pad;
};

void Scaleform_GFx_AS3_Class_InitPrototypeFromVTableCheckType(void* this_ptr, void* obj)
{
    As3MethodPair pair;
    pair.pad = 0;
    pair.func = (void*)&Scaleform_GFx_AS3_Class_ConvertCheckType;
    As3MethodPair copy = pair;
    Scaleform_GFx_AS3_Class_InitPrototypeFromVTable(this_ptr, obj, &copy);
}

// @f4 0x1420b1340  Scaleform/gfx/as3/as3_object.cpp:1697
namespace ns_Scaleform_GFx_AS3_Object_InitializeOnDemand {
// src: PC_PDB_2019 0x1420b1340
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; } } } } }
namespace Scaleform { namespace GFx { namespace AS3 { class SlotInfo; } } }
namespace Scaleform { namespace GFx { class ASString; } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object {
public:
    virtual class Scaleform::GFx::AS3::SlotInfo const * InitializeOnDemand(class Scaleform::GFx::AS3::SlotInfo const *, class Scaleform::GFx::ASString const &, class Scaleform::GFx::AS3::Instances::fl::Namespace const &, unsigned __int64 &);
};
}
}
}

class Scaleform::GFx::AS3::SlotInfo const * Scaleform::GFx::AS3::Object::InitializeOnDemand(class Scaleform::GFx::AS3::SlotInfo const * si, class Scaleform::GFx::ASString const &, class Scaleform::GFx::AS3::Instances::fl::Namespace const &, unsigned __int64 &)
{
    return si;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_InitializeOnDemand

// @f4 0x1420b1350  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_InteractiveObject_323 {
void* memmove_2(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

namespace GFx {
class InteractiveObject
{
public:
    char pad[8];
    int RefCount;
    void AddRef() { ++RefCount; }
};
}

template<class T>
class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(const Ptr& o) { if (o.pObject) o.pObject->AddRef(); pObject = o.pObject; }
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {};

template<class D>
struct ArrayBase
{
    typedef Ptr<GFx::InteractiveObject> T;
    void InsertAt(uint64_t index, const T& val);
    D Data;
};

template<class D>
void ArrayBase<D>::InsertAt(uint64_t index, const T& val)
{
    uint64_t oldSize = Data.Size;
    Data.ResizeNoConstruct(this, oldSize + 1);
    uint64_t newSize = oldSize + 1;
    if (newSize > oldSize)
    {
        T* p = Data.Data + oldSize;
        for (uint64_t n = newSize - oldSize; n; --n, ++p)
            ::new (p) T();
    }
    if (index < Data.Size - 1)
        memmove_2(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(T));
    ::new (Data.Data + index) T(val);
}

// src: PC_PDB_2019 0x1420b1350
template struct ArrayBase<ArrayData<Ptr<GFx::InteractiveObject>, AllocatorLH<Ptr<GFx::InteractiveObject>, 323>, ArrayDefaultPolicy> >;

}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_InteractiveObject_323

// @f4 0x1420b1420  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_DisplayObjectBase {
// src: PDB 1.10.155

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObjectBase(void* self, const void* heap, size_t newSize);
extern "C" void* memmove_2(void* dst, const void* src, size_t n);

struct DisplayObjectBase {
    uint64_t f00[1];
    uint32_t RefCount;
};

struct Ptr {
    DisplayObjectBase* pObject;
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src) {
        if (src.pObject) {
            ++src.pObject->RefCount;
        }
        pObject = src.pObject;
    }
};

struct ArrDataDH {
    Ptr* Data;
    size_t Size;
    size_t Capacity;
    const void* pHeap;

    void Resize(size_t newSize) {
        size_t oldSize = Size;
        Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObjectBase(this, pHeap, newSize);
        if (newSize > oldSize) {
            Ptr* p = Data + oldSize;
            size_t cnt = newSize - oldSize;
            for (size_t i = 0; i < cnt; ++i, ++p) {
                ::new (p) Ptr();
            }
        }
    }
};

struct ArrBase {
    ArrDataDH Data;

    void InsertAt(size_t index, const Ptr& val);
};

void ArrBase::InsertAt(size_t index, const Ptr& val) {
    Data.Resize(Data.Size + 1);
    if (index < Data.Size - 1) {
        memmove_2(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(Ptr));
    }
    ::new (Data.Data + index) Ptr(val);
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_DisplayObjectBase

// @f4 0x1420b14f0  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:290
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_InsertChildToPlayList {
class AvmInteractiveObj
{
public:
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* unkc8();
public:
    void InsertChildToPlayList(void* context);
};

void Scaleform_GFx_InteractiveObject_InsertToPlayListAfter(void* context, void* result);
void Scaleform_GFx_InteractiveObject_AddToPlayList(void* context);

void AvmInteractiveObj::InsertChildToPlayList(void* ch)
{
    void* result = unkc8();

    if (result != 0)
        Scaleform_GFx_InteractiveObject_InsertToPlayListAfter(ch, result);
    else
        Scaleform_GFx_InteractiveObject_AddToPlayList(ch);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_InsertChildToPlayList

// @f4 0x1420b1530  Scaleform/gfx/as3/as3_movieroot.h:746
namespace ns_Scaleform_GFx_AS3_MovieRoot_InsertEmptyAction {
// src: PC_PDB_2019 0x1420b1530
namespace Scaleform { namespace GFx { namespace AS3 {

class MovieRoot
{
public:
    enum ActionLevel { AL_Highest, AL_High, AL_Manual, AL_Frame };
    struct ActionEntry
    {
        ActionEntry* pNextEntry;
        char data[0x60];
    };
    struct ActionQueueEntry
    {
        ActionEntry* pActionRoot;
        ActionEntry* pInsertEntry;
        ActionEntry* pLastEntry;
    };
    struct ActionQueueType
    {
        ActionEntry* GetNewEntry();
        ActionEntry* InsertEmptyAction(ActionLevel lvl)
        {
            ActionEntry* pnewEntry = GetNewEntry();
            ActionQueueEntry& queue = Entries[lvl];
            if (!queue.pInsertEntry)
            {
                pnewEntry->pNextEntry = queue.pActionRoot;
                queue.pActionRoot = pnewEntry;
            }
            else
            {
                pnewEntry->pNextEntry = queue.pInsertEntry->pNextEntry;
                queue.pInsertEntry->pNextEntry = pnewEntry;
            }
            queue.pInsertEntry = pnewEntry;
            if (!pnewEntry->pNextEntry)
                queue.pLastEntry = pnewEntry;
            ++ModId;
            return pnewEntry;
        }
        ActionQueueEntry Entries[1]; // indexed by level
        char pad18[0x90];
        int ModId;                   // 0xa8
    };
    ActionEntry* InsertEmptyAction(ActionLevel lvl);
    char pad[0x88];
    ActionQueueType ActionQueue; // 0x88
};

MovieRoot::ActionEntry* MovieRoot::InsertEmptyAction(ActionLevel lvl)
{
    return ActionQueue.InsertEmptyAction(lvl);
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_InsertEmptyAction

// @f4 0x1420b15a0  Scaleform/gfx/as3/as3_movieroot.cpp:2512
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_InsertEntry {
namespace Scaleform { namespace GFx { namespace AS3 { namespace MovieRoot {

struct ActionEntry {
    ActionEntry* next;
};

enum ActionLevel {
    ActionLevel_Base = 0
};

struct ActionQueueType {
    struct Queue {
        ActionEntry* head;
        ActionEntry* tail;
        ActionEntry* lastWithoutNext;
    };

    Queue queues[7];
    uint32_t count;

    ActionEntry* GetNewEntry();

    ActionEntry* InsertEntry(ActionLevel level);
};

ActionEntry* ActionQueueType::InsertEntry(ActionLevel lvl)
{
    ActionEntry* entry = GetNewEntry();
    Queue& queue = queues[(int)lvl];
    if (!queue.tail) {
        entry->next = queue.head;
        queue.head = entry;
    } else {
        entry->next = queue.tail->next;
        queue.tail->next = entry;
    }
    queue.tail = entry;
    if (!entry->next) {
        queue.lastWithoutNext = entry;
    }
    ++count;
    return entry;
}

}}}}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_InsertEntry

// @f4 0x1420b1650  Scaleform/render/Render_Matrix2x4.h:513
struct Vec8 {
    float x;
    float y;
    float z;
    float w;
    float a;
    float b;
    float c;
    float d;
};

void Scaleform_Render_Matrix2x4_float_SetInverse(Vec8* out, const Vec8* in);

Vec8* Scaleform_Render_Matrix2x4_float_Invert(Vec8* self)
{
    Vec8 copy;
    copy.x = self->x;
    copy.y = self->y;
    copy.z = self->z;
    copy.w = self->w;
    copy.a = self->a;
    copy.b = self->b;
    copy.c = self->c;
    copy.d = self->d;
    Scaleform_Render_Matrix2x4_float_SetInverse(self, &copy);
    return self;
}

// @f4 0x1420b18a0  Scaleform/gfx/as3/as3_movieroot.cpp:2284
namespace ns_Scaleform_GFx_AS3_MovieRoot_Invoke_AS3_All {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace GFx
{
class Value;
namespace AS3
{

class MovieRoot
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
    virtual bool unknown1d0(char const*, Value*, char const*, va_list);
};

}
}
}

bool Scaleform_GFx_AS3_MovieRoot_Invoke(Scaleform::GFx::AS3::MovieRoot* object, char const* pmethodName, Scaleform::GFx::Value* presult, char const* pargFmt, ...)
{
    va_list args;
    va_start(args, pargFmt);
    return object->unknown1d0(pmethodName, presult, pargFmt, args);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_Invoke_AS3_All

// @f4 0x1420b2bb0  Scaleform/gfx/GFx_DisplayObject.h:289
namespace ns_Scaleform_GFx_DisplayObjectBase_Is3D_AS3_All {
// src: reasoned
struct PoolEntry {
    char pad[0xa];
    unsigned short flags;
};

bool Scaleform_GFx_DisplayObjectBase_Is3D(char* self)
{
    char* p = *(char**)(self + 0x48);
    if (p) {
        char* page = (char*)((unsigned long long)p & 0xfffffffffffff000ULL);
        long long idx = (p - page - 0x38) / 0x38;
        char* table = *(char**)(page + 0x20);
        PoolEntry** slots = (PoolEntry**)(table + 0x28);
        PoolEntry* e = slots[(unsigned)idx];
        if (((unsigned char)(e->flags >> 9)) & 1) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_Is3D_AS3_All

// @f4 0x1420b2c10  Scaleform/render/Render_TreeNode.h:117
namespace ns_Scaleform_Render_TreeNode_NodeData_Is3D {
namespace Scaleform
{
namespace Render
{

namespace ContextImpl
{

class EntryData
{
public:
    virtual ~EntryData();

protected:
    unsigned short Type;

public:
    unsigned short Flags;
};

}

class TreeNode
{
public:
    class NodeData;
};

class TreeNode::NodeData : public ContextImpl::EntryData
{
public:
    bool Is3D() const;
};

enum
{
    NF_3D = 0x0200
};

// src: PC_PDB_2019 0x1420b2c10
bool TreeNode::NodeData::Is3D() const
{
    return (Flags & NF_3D) != 0;
}

}
}
}   // namespace ns_Scaleform_Render_TreeNode_NodeData_Is3D

// @f4 0x1420b2c20  Scaleform/render/Render_TreeNode.h:285
namespace ns_Scaleform_Render_TreeNode_Is3D {
struct ChunkHeader;

struct ChunkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    struct TreeNode* slots[1];
};

struct ChunkHeader
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ChunkTable* table;
};

struct TreeNode
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint16_t unk08;
    uint16_t flags0a;
    bool Is3D();
};

bool TreeNode::Is3D()
{
    uintptr_t address = (uintptr_t)this;
    ChunkHeader* chunk = (ChunkHeader*)(address & 0xfffffffffffff000);
    int64_t offset = (int64_t)(address - (uintptr_t)chunk - 0x38);
    int64_t index = offset / 56;
    TreeNode* entry = chunk->table->slots[(uint32_t)index];
    return ((entry->flags0a >> 9) & 1) != 0;
}
}   // namespace ns_Scaleform_Render_TreeNode_Is3D

// @f4 0x1420b2c70  Scaleform/gfx/GFx_InteractiveObject.h:422
namespace ns_Scaleform_GFx_InteractiveObject_IsAVM2 {
struct InteractiveObject;
struct ASMovieRootBase;

struct InteractiveObject
{
    uint8_t pad0[0x20];
    ASMovieRootBase* m20; // +0x20
    bool IsAVM2();
};

struct ASMovieRootBase
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


bool InteractiveObject::IsAVM2()
{
    return (m20->m20 == 2);
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsAVM2

// @f4 0x1420b2c80  Scaleform/gfx/as3/as3_traits.h:416
namespace ns_Scaleform_GFx_AS3_Traits_IsAbcObject {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Traits
{
public:
    bool IsAbcObject() const;
};

enum
{
    IsAbcObjectMask = 0x10
};

// src: PC_PDB_2019 0x1420b2c80
bool Traits::IsAbcObject() const
{
    return (*reinterpret_cast<const __int64*>(reinterpret_cast<const char*>(this) + 0x70) & IsAbcObjectMask) != 0;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_IsAbcObject

// @f4 0x1420b2c90  Scaleform/gfx/GFx_DisplayObject.h:858
namespace ns_Scaleform_GFx_DisplayObject_IsAcceptAnimMovesFlagSet {
struct DisplayObject
{
    uint8_t unk00[0x88];
    uint16_t flags;
    uint32_t IsAcceptAnimMovesFlagSet() const;
};

uint32_t DisplayObject::IsAcceptAnimMovesFlagSet() const
{
    return (flags >> 3) & 1;
}
}   // namespace ns_Scaleform_GFx_DisplayObject_IsAcceptAnimMovesFlagSet

// @f4 0x1420b2ca0  Scaleform/gfx/as3/as3_intervaltimer.h:62
namespace ns_Scaleform_GFx_AS3_IntervalTimer_IsActive {
struct IntervalTimer
{
    char pad[108];
    unsigned char Active;
    unsigned char Scaleform_GFx_AS3_IntervalTimer_IsActive();
};

unsigned char IntervalTimer::Scaleform_GFx_AS3_IntervalTimer_IsActive()
{
    return Active;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_IsActive

// @f4 0x1420b2cb0  Scaleform/render/Render_Context.h:257
namespace ns_Scaleform_Render_ContextImpl_Entry_PropagateNode_IsAdded {
struct PropagateNode;

struct PropagateNode
{
    void* pPrev; // +0x0
};


bool Scaleform_Render_ContextImpl_Entry_PropagateNode_IsAdded(PropagateNode* apArg1)
{
    return (apArg1->pPrev != 0);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_PropagateNode_IsAdded

// @f4 0x1420b2cc0  Scaleform/gfx/as3/as3_gc.h:544
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_IsAddingRoot {
struct UnkObject {
    uint8_t unk00[0x94];
    uint8_t flags;
};

uint32_t Scaleform_GFx_AS3_RefCountCollector_328_IsAddingRoot(const UnkObject* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_IsAddingRoot

// @f4 0x1420b2cd0  Scaleform/gfx/GFx_InteractiveObject.h:120
namespace ns_Scaleform_GFx_InteractiveObject_IsAdvanceDisabled {
struct InteractiveObject;

struct InteractiveObject
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
    bool IsAdvanceDisabled();
};


bool InteractiveObject::IsAdvanceDisabled()
{
    return ((mb8 & 0xc) != 0);
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsAdvanceDisabled

// @f4 0x1420b2ce0  Scaleform/gfx/as3/as3_gc.h:1387
namespace ns_Scaleform_GFx_AS3_WeakProxy_IsAlive {
struct WeakProxy;

struct WeakProxy
{
    uint8_t pad0[0x8];
    void* pObject; // +0x8
    bool IsAlive();
};


bool WeakProxy::IsAlive()
{
    return (pObject != 0);
}
}   // namespace ns_Scaleform_GFx_AS3_WeakProxy_IsAlive

// @f4 0x1420b2cf0  Scaleform/kernel/SF_RefCount.h:635
namespace ns_Scaleform_WeakPtrProxy_IsAlive {
struct WeakPtrProxy;

struct WeakPtrProxy
{
    uint8_t pad0[0x8];
    void* pObject; // +0x8
    bool IsAlive();
};


bool WeakPtrProxy::IsAlive()
{
    return (pObject != 0);
}
}   // namespace ns_Scaleform_WeakPtrProxy_IsAlive

// @f4 0x1420b2d00  Scaleform/gfx/as3/as3_object.h:196
namespace ns_Scaleform_GFx_AS3_Multiname_IsAnyNamespace {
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
    bool IsAnyNamespace() const;

private:
    bool IsQName() const;

    Abc::MultinameKind Kind;
    void* Obj;
};

bool Multiname::IsQName() const
{
    const int bits = Kind & Abc::MN_NS_Mask;
    return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
}

// src: PC_PDB_2019 0x1420b2d00
bool Multiname::IsAnyNamespace() const
{
    return IsQName() && Obj == 0;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_IsAnyNamespace

// @f4 0x1420b2d20  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.h:301
namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsAnyNamespace {
struct Multiname;

struct Multiname
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_Abc_Multiname_IsAnyNamespace(Multiname* apArg1)
{
    return (apArg1->m0 == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Multiname_IsAnyNamespace

// @f4 0x1420b2e50  Scaleform/gfx/as3/as3_tracer.cpp:9094
namespace ns_Scaleform_GFx_AS3_Tracer_IsAnyType {
// addr: 0x1420b2e50
// src: reasoned from instruction semantics and struct offsets

struct Node
{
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
    uint64_t value;
};

struct VM
{
    uint64_t pad[0x1d0 / 8];
    Node* second;
    Node* first;
};

struct VMAbcFile
{
    uint64_t pad[0x28 / 8];
    VM* leaf;
};

struct CallFrame
{
    uint64_t pad[0x28 / 8];
    VMAbcFile* mid;
};

struct Tracer
{
    uint64_t pad[0x20 / 8];
    CallFrame* inner;
    bool IsAnyType(uint64_t value);
};

bool Tracer::IsAnyType(uint64_t tr)
{
    VM* leaf = inner->mid->leaf;
    if (tr == leaf->first->value || tr == leaf->second->value)
        return true;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_IsAnyType

// @f4 0x1420b2e90  Scaleform/gfx/as3/as3_traits.h:409
namespace ns_Scaleform_GFx_AS3_Traits_IsArrayLike {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Traits {
    char _pad0[112];
public:
    __int64 Flags;

    // src: PC_PDB_2019 0x1420b2e90
    bool IsArrayLike() const;
};

bool Traits::IsArrayLike() const {
    return (Flags & 1) != 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Traits_IsArrayLike

// @f4 0x1420b2ea0  Scaleform/gfx/as3/as3_value.h:1184
namespace ns_Scaleform_GFx_AS3_Value_IsArtificialClass {
struct Value {
    uint32_t flags;
    uint32_t IsArtificialClass();
};

uint32_t Value::IsArtificialClass()
{
    return (flags >> 10) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsArtificialClass

// @f4 0x1420b2eb0  Scaleform/gfx/as3/as3_object.h:341
unsigned int Scaleform_GFx_AS3_PropRef_IsAsObject(const unsigned int* p) {
    return (unsigned int)(((unsigned long long)*p >> 1) & 1ULL);
}

// @f4 0x1420b2ec0  Scaleform/gfx/as3/as3_object.h:337
namespace ns_Scaleform_GFx_AS3_PropRef_IsAsValue {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class SlotInfo;
class Value;

class PropRef
{
public:
    bool IsAsValue() const;
};

bool PropRef::IsAsValue() const
{
    // A tagged reference: bit 0 of the first word marks a direct Value.
    return (*(const unsigned int*)this & 1u) != 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b2ec0
}   // namespace ns_Scaleform_GFx_AS3_PropRef_IsAsValue

// @f4 0x1420b2ed0  Scaleform/gfx/as3/as3_object.h:154
struct FlagsObject {
    uint32_t flags;
};

bool Scaleform_GFx_AS3_Multiname_IsAttr(FlagsObject* obj)
{
    return (obj->flags >> 3) & 1;
}

// @f4 0x1420b2ee0  Scaleform/gfx/GFx_TextField.h:196
struct TextField;

struct TextField
{
    uint8_t pad0[0xfc];
    int Flags; // +0xfc
    int IsAutoSize();
};


int TextField::IsAutoSize()
{
    return Flags & 1;
}

// @f4 0x1420b2fb0  Scaleform/gfx/as3/as3_tracer.h:1365
namespace ns_Scaleform_GFx_AS3_Tracer_IsBooleanType {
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

        bool IsBooleanType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b2fb0
    bool Tracer::IsBooleanType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsBoolean->GetInstanceTraits();
    }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Tracer_IsBooleanType

// @f4 0x1420b31a0  Scaleform/gfx/as3/as3_value.h:1408
namespace ns_Scaleform_GFx_AS3_Value_IsCallable_AS3_All {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Value
{
    uint32_t type;
    bool IsCallable() const;
};

bool Value::IsCallable() const
{
    int32_t kind = type & 0x1f;
    if (kind > 4 && (uint32_t)(kind - 8) > 3)
        return true;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsCallable_AS3_All

// @f4 0x1420b31c0  Scaleform/gfx/as3/as3_value.h:1407
bool Scaleform_GFx_AS3_Value_IsCallable_KindType(int k)
{
  uint32_t value1;

  if (4 < k) {
    value1 = k - 8;
    if (3 < value1) {
      return 1;
    }
  }
  return 0;
}

// @f4 0x1420b31e0  Scaleform/gfx/as3/as3_tracer.h:114
namespace ns_Scaleform_GFx_AS3_TR_Block_IsCatchBlock {
// src: PC_PDB_2019 0x1420b31e0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace TR
            {
                // One translated block of the interpreter; its type word sits at 0x14.
                class Block
                {
                public:
                    bool IsCatchBlock() const;

                private:
                    uint8_t m_reserved[0x14];
                    unsigned long Type;
                };

                // src: PC_PDB_2019 0x1420b31e0
                bool Block::IsCatchBlock() const
                {
                    return ((Type >> 2) & 1) != 0;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_Block_IsCatchBlock

// @f4 0x1420b31f0  Scaleform/gfx/as3/as3_avmsprite.h:244
namespace ns_Scaleform_GFx_AS3_AvmSprite_IsChildrenCreatedFlagSet {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class AvmSprite
{
public:
    bool IsChildrenCreatedFlagSet() const;
};

enum
{
    ChildrenCreatedFlagMask = 0x04
};

// src: PC_PDB_2019 0x1420b31f0
bool AvmSprite::IsChildrenCreatedFlagSet() const
{
    return (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x68) & ChildrenCreatedFlagMask) != 0;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_IsChildrenCreatedFlagSet

// @f4 0x1420b3200  Scaleform/gfx/as3/as3_slot.cpp:167
bool Scaleform_GFx_AS3_SlotInfo_IsClass(uint32_t *self)
{
  uint64_t value1;

  value1 = (uint64_t)(*self & 0x7c00);
  if (((*self & 0x7c00) == 0x400) ||
     ((*(uint8_t **)(self + 8) != (uint8_t *)0x0 && (value1 = 0, (**(uint8_t **)(self + 8) & 0xf) == 4))
     )) {
    return 1;
  }
  return 0;
}

// @f4 0x1420b3230  Scaleform/gfx/as3/as3_value.h:1373
namespace ns_Scaleform_GFx_AS3_Value_IsClass_AS3_All {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool Scaleform_GFx_AS3_Value_IsClass(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 0xd);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_IsClass_AS3_All

// @f4 0x1420b3240  Scaleform/gfx/as3/as3_value.h:1372
namespace ns_Scaleform_GFx_AS3_Value_IsClass_KindType {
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
        kMovieClip,
        kFunction,
        kNamespace,
        kArray,
        kQName,
        kMethodInfo,
        kClassClosure,
        kClass = 13
    };

    static bool IsClass(KindType k);
};

// src: PC_PDB_2019 0x1420b3240
bool Value::IsClass(KindType k) {
    return k == kClass;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_IsClass_KindType

// @f4 0x1420b3250  Scaleform/gfx/as3/as3_slot.cpp:177
namespace ns_Scaleform_GFx_AS3_SlotInfo_IsClassOrConst {
struct Object {
    uint8_t flags;
    uint8_t unk01[0x1f];
    uint8_t* data;
};

bool Scaleform_GFx_AS3_SlotInfo_IsClassOrConst(Object* obj)
{
    bool result = (obj->flags & 3) != 0;
    if (!result)
    {
        uint8_t* data = obj->data;
        if (data != 0)
        {
            uint32_t type = data[0] & 0xf;
            result = type == 4 || type == 6;
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_IsClassOrConst

// @f4 0x1420b3280  Scaleform/gfx/as3/as3_traits.h:410
namespace ns_Scaleform_GFx_AS3_Traits_IsClassTraits {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Traits
{
public:
    bool IsClassTraits() const;
};

enum
{
    IsClassMask = 0x20
};

// src: PC_PDB_2019 0x1420b3280
bool Traits::IsClassTraits() const
{
    return (*reinterpret_cast<const __int64*>(reinterpret_cast<const char*>(this) + 0x70) & IsClassMask) != 0;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_IsClassTraits

// @f4 0x1420b3290  Scaleform/gfx/as3/as3_slot.cpp:889
namespace ns_Scaleform_GFx_AS3_SlotInfo_IsClassType {
extern "C" int strncmp(const char*, const char*, unsigned __int64);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;

    bool operator==(const StringDataPtr& other) const {
        if (Size != other.Size) {
            return false;
        }
        if (other.pStr == pStr) {
            return true;
        }
        if (!pStr) {
            return false;
        }
        return strncmp(pStr, other.pStr, Size) == 0;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class StringView {
public:
    const char* pData;
    StringDataPtr ToStringDataPtr() const throw();
};

struct NamespaceInfo {
    int Kind;            // +0x00
    int pad04;
    void* pad08;
    unsigned __int64 Uri; // +0x10
};

struct Multiname {
    int NsInd;           // +0x00
    int pad04;
    unsigned int NameInd; // +0x08
    int pad0c;
};

struct ClassInfo {
    char pad00[0x24];
    int NameInd;         // +0x24
};

struct AbcFile {
    char pad00[0x68];
    StringView* Strings;            // +0x68
    char pad70[0x10];
    NamespaceInfo* Ns;    // +0x80
    char pad88[0x28];
    Multiname* Multinames; // +0xb0
    char padb8[0x10];
    NamespaceInfo PublicNs; // +0xc8
    char pade0[0x48];
    ClassInfo** Classes;  // +0x128
};

struct TraitInfo {
    unsigned char Kind;  // +0x00
    char pad01[0x0b];
    int TypeInd;         // +0x0c
};

}

struct VMAbcFile {
    char pad00[0x98];
    Abc::AbcFile* pAbcFile; // +0x98
};

struct SlotInfo {
    char pad00[0x18];
    VMAbcFile* pFile;     // +0x18
    Abc::TraitInfo* pTI;  // +0x20

    bool IsClassType() const;
};

bool SlotInfo::IsClassType() const {
    bool result = false;
    if (pFile && pTI) {
        Abc::AbcFile* abc = pFile->pAbcFile;
        int kind = pTI->Kind & 0xF;
        __int64 mnInd;
        if (kind == 0 || kind == 6) {
            mnInd = pTI->TypeInd;
        } else {
            mnInd = abc->Classes[pTI->TypeInd]->NameInd;
        }
        Abc::Multiname& mn = abc->Multinames[mnInd];
        __int64 nsInd = mn.NsInd;
        Abc::NamespaceInfo* ns = (nsInd == 0) ? &abc->PublicNs : &abc->Ns[nsInd];
        StringDataPtr name = abc->Strings[mn.NameInd].ToStringDataPtr();
        StringDataPtr cls = { "Class", 5 };
        if (name == cls) {
            if ((ns->Kind & ~4) == 0 && ns->Uri == 0) {
                result = true;
            }
        }
    }
    return result;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_IsClassType

// @f4 0x1420b3470  Scaleform/render/Render_Image.h:1266
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ImageBase_IsDelegate()
{
    return false;
}

// @f4 0x1420b3480  Scaleform/render/Render_Image.h:1517
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_ImageDelegate_IsDelegate()
{
    return true;
}

// @f4 0x1420b3490  Scaleform/gfx/as3/as3_gc.h:358
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_IsDeleteLast {
struct UnkObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

uint32_t Scaleform_GFx_AS3_RefCountBaseGC_328_IsDeleteLast(UnkObject* obj)
{
    return (obj->flags >> 27) & 1;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_IsDeleteLast

// @f4 0x1420b34a0  Scaleform/gfx/as3/as3_vm.cpp:1212
bool Scaleform_GFx_AS3_IsDigit(uint8_t c)
{
    return (uint8_t)(c - 0x30) <= 9;
}

// @f4 0x1420b34b0  Scaleform/gfx/GFx_DisplayObject.h:618
namespace ns_Scaleform_GFx_DisplayObjectBase_IsDisplayObjContainer {
namespace Scaleform
{
namespace GFx
{

class DisplayObjectBase
{
public:
    bool IsDisplayObjContainer() const;
};

enum
{
    Flag_DisplayObjContainer = 0x0200
};

// src: PC_PDB_2019 0x1420b34b0
bool DisplayObjectBase::IsDisplayObjContainer() const
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x6a) & Flag_DisplayObjContainer) != 0;
}

}
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_IsDisplayObjContainer

// @f4 0x1420b34c0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1017
namespace ns_Scaleform_GFx_Value_ObjectInterface_IsDisplayObjectActive {
namespace Scaleform {
namespace GFx {

namespace AS3 {

struct Traits {
    uint8_t pad0[0x70];
    uint8_t flags;
    uint8_t pad71[0x7];
    uint32_t traitsType;

    bool IsInstanceTraits() const { return ((static_cast<uint8_t>(~(flags >> 5))) & 1) != 0; }
};

struct DisplayObject {
    uint8_t pad0[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    void* pDispObj;
};

} // namespace AS3

class Value {
public:
    class ObjectInterface {
    public:
        bool IsDisplayObjectActive(void* pdata) const;
    };
};

// src: PC_PDB_2019 0x1420b34c0
bool Value::ObjectInterface::IsDisplayObjectActive(void* pdata) const {
    AS3::DisplayObject* obj = static_cast<AS3::DisplayObject*>(pdata);
    AS3::Traits* traits = obj->pTraits;
    if ((traits->traitsType - 0x11u) < 0xcu && traits->IsInstanceTraits()) {
        return obj->pDispObj != nullptr;
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_IsDisplayObjectActive

// @f4 0x1420b34f0  Scaleform/gfx/as3/as3_object.h:567
namespace ns_Scaleform_GFx_AS3_Object_DynAttrsKey_IsDoNotEnum {
namespace Scaleform {
namespace GFx {

// 8-byte Scaleform string handle used as the key's second field.
struct ASString {
    void* Data;
};

namespace AS3 {
namespace Object {

// Key identifying one dynamic attribute of an AS3 object.
struct DynAttrsKey {
    unsigned long Flags;   // offset 0
    ASString Name;         // offset 8
    bool IsDoNotEnum() const;
};

} // namespace Object
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b34f0
bool Scaleform::GFx::AS3::Object::DynAttrsKey::IsDoNotEnum() const
{
    return (Flags & 1) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_DynAttrsKey_IsDoNotEnum

// @f4 0x1420b3500  Scaleform/gfx/as3/as3_slot.h:157
namespace ns_Scaleform_GFx_AS3_SlotInfo_IsDontEnum {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }
class VMAbcFile;
namespace Abc { struct TraitInfo; }

template <class T>
class SPtr
{
    T* ptr;
public:
    SPtr() : ptr(0) {}
};

class SlotInfo
{
public:
    long ReadOnly   : 2;
    long DontEnum   : 2;
    long DontDelete : 2;
    long Internal   : 2;
    long CppBinding : 2;
    long BindType   : 5;
    long ValueInd   : 17;
    long Padding01;
    SPtr<Instances::fl::Namespace const> pNs;
    SPtr<ClassTraits::Traits const> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;

    bool IsDontEnum() const;
};

// src: PC_PDB_2019 0x1420b3500
bool Scaleform::GFx::AS3::SlotInfo::IsDontEnum() const
{
    return DontEnum != 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_IsDontEnum

// @f4 0x1420b3510  Scaleform/gfx/as3/as3_avminteractiveobj.h:153
// Reads the second bit of the flag byte at offset 0x41 of the object.
bool Scaleform_GFx_AS3_AvmInteractiveObj_IsDoubleClickEnabled(const unsigned char* object)
{
    return (object[0x41] >> 1) & 1;
}

// @f4 0x1420b3520  Scaleform/gfx/as3/as3_traits.h:911
namespace ns_Scaleform_GFx_AS3_Object_IsDynamic {
namespace Scaleform { namespace GFx { namespace AS3 {

class Traits
{
public:
    char pad[0x70];
    size_t Flags;
    bool IsDynamic() const { return (Flags & 2) != 0; }
};

class Object
{
public:
    bool IsDynamic() const;

    char pad[0x28];
    Traits* pTraits;
};

// src: PC_PDB_2019 0x1420b3520
bool Object::IsDynamic() const
{
    return pTraits->IsDynamic();
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Object_IsDynamic

// @f4 0x1420b3540  Scaleform/gfx/as3/as3_traits.h:406
// The flag word the accessor reads: a 32-bit field at +0x70 of the object.
struct FlagHolder {
    unsigned int m_prefix[28];   // +0x00 .. +0x6F
    unsigned int m_flags;        // +0x70
};

// src: no development-build name is bound to this address
unsigned int Scaleform_GFx_AS3_Traits_IsDynamic(const FlagHolder* self)
{
    unsigned __int64 flags = self->m_flags;
    return (unsigned int)((flags >> 1) & 1);
}

// @f4 0x1420b3550  Scaleform/gfx/as3/abc/as3_abc_type.h:410
namespace ns_Scaleform_GFx_AS3_ClassInfo_IsDynamicObject {
// src: PC_PDB_2019 0x1420b3550
//
// Reports whether instances of this class are dynamic objects.

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            struct TypeInfo {
                unsigned int Flags;   // +0x00
            };

            struct ClassInfo {
                const TypeInfo* Type;   // +0x00

                bool IsDynamicObject() const;
            };
        }
    }
}

bool Scaleform::GFx::AS3::ClassInfo::IsDynamicObject() const
{
    return ((Type->Flags >> 1) & 1) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassInfo_IsDynamicObject

// @f4 0x1420b3560  Scaleform/gfx/as3/abc/as3_abc_type.h:365
namespace ns_Scaleform_GFx_AS3_TypeInfo_IsDynamicObject {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo
{
    enum { kDynamicObject = 0x2 };

    bool IsDynamicObject() const;

    unsigned long         Flags;
    unsigned short        InstanceSize;
    unsigned short        ClassMethodNum;
    unsigned short        ClassMemberNum;
    unsigned short        InstanceMethodNum;
    unsigned short        InstanceMemberNum;
    const char*           Name;
    const char*           PkgName;
    const TypeInfo*       Parent;
    const TypeInfo**      Implements;
};

// src: PC_PDB_2019 0x1420b3560
// True when the type's flags mark its instances as dynamic objects.
bool TypeInfo::IsDynamicObject() const
{
    return (Flags & kDynamicObject) != 0;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_TypeInfo_IsDynamicObject

// @f4 0x1420b3570  Scaleform/kernel/sf_array.h:452
namespace ns_Scaleform_ArrayBase_IsEmpty_SPtr {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_ArrayBase_IsEmpty_SPtr(Object* apArg1)
{
    return (apArg1->m8 == 0);
}
}   // namespace ns_Scaleform_ArrayBase_IsEmpty_SPtr

// @f4 0x1420b3580  Scaleform/kernel/sf_array.h:452
namespace ns_Scaleform_ArrayBase_IsEmpty_uint64 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_ArrayBase_IsEmpty_uint64(Object* apArg1)
{
    return (apArg1->m8 == 0);
}
}   // namespace ns_Scaleform_ArrayBase_IsEmpty_uint64
