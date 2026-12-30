// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <setjmp.h>
#include <intrin.h>
#include <emmintrin.h>
#include <math.h>
#include <stdint.h>
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/Container.h"

// @f4 0x141a5b430  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:54
namespace ns_hkbInternal_hks_FrequencyProfiler_opcodeFrequency {
uint64_t hkbInternal_hks_FrequencyProfiler_opcodeFrequency(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_opcodeFrequency

// @f4 0x141a5b440  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:204
namespace ns_hkbInternal_hks_GettableProfiler_opcodeFrequency {
namespace hkbInternal
{
	namespace hks
	{
		class GettableProfiler
		{
		public:
			virtual ~GettableProfiler();
			virtual unsigned __int64 opcodeFrequency() const;

			unsigned char pad08[0x10 - 8];
			unsigned __int64* m_opcodeCounts[14];
		};
	}
}

// src: PC_PDB_2019 0x141a5b440
static inline unsigned __int64 SumCounts(const unsigned __int64* apCounts)
{
	unsigned __int64 sum = 0;
	for (int i = 0; i < 14; ++i)
	{
		sum += apCounts[i];
	}
	return sum;
}

unsigned __int64 hkbInternal::hks::GettableProfiler::opcodeFrequency() const
{
	unsigned __int64 total = 0;
	for (int i = 0; i < 14; ++i)
	{
		if (m_opcodeCounts[i])
		{
			total += SumCounts(m_opcodeCounts[i]);
		}
	}
	return total;
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_opcodeFrequency

// @f4 0x141a5b4a0  Havok/script/vm/virtualmachine/memoryutils.h:117
namespace ns_hkbInternal_hks_StringPinner_pin {
namespace hkbInternal {
struct lua_State;
namespace hks {
enum AllocTypes { AllocTypes_Dummy = 0 };
void* getMemoryNoHeader(lua_State* L, size_t size, AllocTypes type);

// src: reasoned
class InternString {
public:
    uint64_t pad0;
    unsigned __int64 m_lengthbits;
};

// src: PC_PDB_2019 0x141a5b4a0
class StringPinner {
public:
    struct Node {
        InternString* m_strings[32];
        Node* m_prev;
    };
    lua_State* m_state;
    StringPinner* m_prev;
    InternString** m_nextStringsPlace;
    Node m_firstNode;
    Node* m_currentNode;
    void pin(InternString* str);
};

void StringPinner::pin(InternString* str) {
    unsigned char pinned = (unsigned char)(str->m_lengthbits >> 62) & 1;
    if (!pinned) {
        *m_nextStringsPlace = str;
        str->m_lengthbits |= 0x4000000000000000ULL;
        if (m_nextStringsPlace == &m_currentNode->m_strings[31]) {
            Node* n = (Node*)getMemoryNoHeader(m_state, 0x108, (AllocTypes)0x1f);
            n->m_prev = m_currentNode;
            m_currentNode = n;
            m_nextStringsPlace = n->m_strings;
        } else {
            m_nextStringsPlace = m_nextStringsPlace + 1;
        }
    }
}
} }
}   // namespace ns_hkbInternal_hks_StringPinner_pin

// @f4 0x141a5b520  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:381
namespace ns_hkbInternal_hks_HksDynamicVector_pop_BlockState {
struct Object;

struct Object
{
    uint8_t pad0[0x130];
    void* m130; // +0x130
};

void hkbInternal_hks_HksDynamicVector_decrement_BlockState(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_BlockState(Object* apArg1)
{
    void* value = apArg1->m130;
    hkbInternal_hks_HksDynamicVector_decrement_BlockState(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_BlockState

// @f4 0x141a5b540  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:381
namespace ns_hkbInternal_hks_HksDynamicVector_pop_ConstructorState {
struct Object;

struct Object
{
    uint8_t pad0[0x470];
    void* m470; // +0x470
};

void hkbInternal_hks_HksDynamicVector_decrement_ConstructorState(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_ConstructorState(Object* apArg1)
{
    void* value = apArg1->m470;
    hkbInternal_hks_HksDynamicVector_decrement_ConstructorState(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_ConstructorState

// @f4 0x141a5b560  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:381
namespace ns_hkbInternal_hks_HksDynamicVector_pop_ExpDescription {
extern void hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(void);

uint64_t hkbInternal_hks_HksDynamicVector_pop_ExpDescription(int64_t self)
{
  uint64_t value1;

  value1 = *(uint64_t *)(self + 0x3b0);
  hkbInternal_hks_HksDynamicVector_decrement_ExpDescription();
  return value1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_ExpDescription

// @f4 0x141a5b580  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:381
namespace ns_hkbInternal_hks_HksDynamicVector_pop_ExpListEntry {
struct Object;

struct Object
{
    uint8_t pad0[0x590];
    void* m590; // +0x590
};

void hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_ExpListEntry(Object* apArg1)
{
    void* value = apArg1->m590;
    hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_ExpListEntry

// @f4 0x141a5b5a0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:381
namespace ns_hkbInternal_hks_HksDynamicVector_pop_FunctionGenerationState_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x7870];
    void* m7870; // +0x7870
};

void hkbInternal_hks_HksDynamicVector_decrement_FunctionGenerationState_4(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_FunctionGenerationState_4(Object* apArg1)
{
    void* value = apArg1->m7870;
    hkbInternal_hks_HksDynamicVector_decrement_FunctionGenerationState_4(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_FunctionGenerationState_4

// @f4 0x141a5b5c0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:381
namespace ns_hkbInternal_hks_HksDynamicVector_pop_LoopState {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};

void hkbInternal_hks_HksDynamicVector_decrement_LoopState(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_LoopState(Object* apArg1)
{
    void* value = apArg1->m90;
    hkbInternal_hks_HksDynamicVector_decrement_LoopState(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_LoopState

// @f4 0x141a5b5e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:381
namespace ns_hkbInternal_hks_HksDynamicVector_pop_TypeInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};

void hkbInternal_hks_HksDynamicVector_decrement_TypeInfo(Object*);

void* hkbInternal_hks_HksDynamicVector_pop_TypeInfo(Object* apArg1)
{
    void* value = apArg1->m90;
    hkbInternal_hks_HksDynamicVector_decrement_TypeInfo(apArg1);
    return value;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_pop_TypeInfo

// @f4 0x141a5b670  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:415
namespace ns_hkbInternal_hks_Visitor_post_StructProto {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<const hksInstruction>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b670
void hkbInternal::hks::Visitor::post(Method::Array<const hksInstruction>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_StructProto

// @f4 0x141a5b680  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:403
namespace ns_hkbInternal_hks_Visitor_post_ResumeData_Entry {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(ResumeData_Entry& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b680
void hkbInternal::hks::Visitor::post(ResumeData_Entry& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_ResumeData_Entry

// @f4 0x141a5b690  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:397
namespace ns_hkbInternal_hks_Visitor_post_hksInstruction {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<Method*>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b690
void hkbInternal::hks::Visitor::post(Method::Array<Method*>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_hksInstruction

// @f4 0x141a5b6a0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:410
namespace ns_hkbInternal_hks_Visitor_post_uint {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<unsigned int>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b6a0
void hkbInternal::hks::Visitor::post(Method::Array<unsigned int>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_uint

// @f4 0x141a5b6b0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:399
namespace ns_hkbInternal_hks_Visitor_post_Method_Array {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<HksObject>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b6b0
void hkbInternal::hks::Visitor::post(Method::Array<HksObject>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_Method_Array

// @f4 0x141a5b6c0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:411
namespace ns_hkbInternal_hks_Visitor_post_Array_InternString {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::hksInstruction)
struct hksInstruction {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Entry), 32 bytes
union ResumeData_Entry {
    uint8_t m_data[32];
};

}
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::Array<InternString*>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5b6c0
void hkbInternal::hks::Visitor::post(Method::Array<InternString*>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_Array_InternString

// @f4 0x141a5b6d0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:398
namespace ns_hkbInternal_hks_Visitor_post_Array_HksObject {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_Array_HksObject();
};

void Visitor::hkbInternal_hks_Visitor_post_Array_HksObject()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_Array_HksObject

// @f4 0x141a5b6e0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:412
namespace ns_hkbInternal_hks_Visitor_post_Array_LocalInfo {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_LocalInfo();
};

void Visitor::hkbInternal_hks_Visitor_post_LocalInfo()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_Array_LocalInfo

// @f4 0x141a5b6f0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:401
namespace ns_hkbInternal_hks_Visitor_post_ActivationRecord {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_ActivationRecord();
};

void Visitor::hkbInternal_hks_Visitor_post_ActivationRecord()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_ActivationRecord

// @f4 0x141a5b700  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:393
namespace ns_hkbInternal_hks_Visitor_post_ApiStack {
// Base visitor for the script stack machine; post() is the callback invoked
// after a stack frame is visited. It has no work to do in this implementation.
// src: PC_PDB_2019 0x141a5b700
namespace hkbInternal {
namespace hks {

struct ApiStack;

class Visitor {
public:
    virtual void post(ApiStack& stack);
};

void Visitor::post(ApiStack& stack) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_post_ApiStack

// @f4 0x141a5b710  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:381
namespace ns_hkbInternal_hks_Visitor_post_GreyStack {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_GreyStack();
};

void Visitor::hkbInternal_hks_Visitor_post_GreyStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_GreyStack

// @f4 0x141a5b720  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:394
namespace ns_hkbInternal_hks_Visitor_post_HksObject {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_HksObject();
};

void Visitor::hkbInternal_hks_Visitor_post_HksObject()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_HksObject

// @f4 0x141a5b730  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:413
namespace ns_hkbInternal_hks_Visitor_post_Method_LocalInfo {
namespace hkbInternal {
namespace hks {

struct StructProto;
struct ProtoList {
    StructProto** m_protoList;
    unsigned short m_protoSize;
    unsigned short m_protoAllocSize;
};

class Visitor {
protected:
    struct Node;
    virtual void post(ProtoList& a_protoList);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5b730
void hkbInternal::hks::Visitor::post(hkbInternal::hks::ProtoList& a_protoList) {
}
}   // namespace ns_hkbInternal_hks_Visitor_post_Method_LocalInfo

// @f4 0x141a5b740  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:396
namespace ns_hkbInternal_hks_Visitor_post_MethodCache {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_HksClosure();
};

void Visitor::hkbInternal_hks_Visitor_post_HksClosure()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_MethodCache

// @f4 0x141a5b750  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:416
namespace ns_hkbInternal_hks_Visitor_post_ProtoList {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_ProtoList();
};

void Visitor::hkbInternal_hks_Visitor_post_ProtoList()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_ProtoList

// @f4 0x141a5b760  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:407
namespace ns_hkbInternal_hks_Visitor_post_ResumeData_CClosure {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_ResumeData_CClosure();
};

void Visitor::hkbInternal_hks_Visitor_post_ResumeData_CClosure()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_ResumeData_CClosure

// @f4 0x141a5b770  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:406
namespace ns_hkbInternal_hks_Visitor_post_ResumeData_Closure {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_ResumeData_Closure();
};

void Visitor::hkbInternal_hks_Visitor_post_ResumeData_Closure()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_ResumeData_Closure

// @f4 0x141a5b780  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:404
namespace ns_hkbInternal_hks_Visitor_post_ResumeData_State {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_ResumeData_State();
};

void Visitor::hkbInternal_hks_Visitor_post_ResumeData_State()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_ResumeData_State

// @f4 0x141a5b790  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:405
namespace ns_hkbInternal_hks_Visitor_post_ResumeData_Table {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_ResumeData_Table();
};

void Visitor::hkbInternal_hks_Visitor_post_ResumeData_Table()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_ResumeData_Table

// @f4 0x141a5b7a0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:408
namespace ns_hkbInternal_hks_Visitor_post_ResumeData_Userdata {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_ResumeData_Userdata();
};

void Visitor::hkbInternal_hks_Visitor_post_ResumeData_Userdata()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_ResumeData_Userdata

// @f4 0x141a5b7b0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:402
namespace ns_hkbInternal_hks_Visitor_post_ResumeStack {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_ResumeStack();
};

void Visitor::hkbInternal_hks_Visitor_post_ResumeStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_ResumeStack

// @f4 0x141a5b7c0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:380
namespace ns_hkbInternal_hks_Visitor_post_WeakStack {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_WeakStack();
};

void Visitor::hkbInternal_hks_Visitor_post_WeakStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_WeakStack

// @f4 0x141a5b7d0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:400
namespace ns_hkbInternal_hks_Visitor_post_CallStack {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_CallStack();
};

void Visitor::hkbInternal_hks_Visitor_post_CallStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_CallStack

// @f4 0x141a5b7e0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:392
namespace ns_hkbInternal_hks_Visitor_post_GarbageCollector {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_GarbageCollector();
};

void Visitor::hkbInternal_hks_Visitor_post_GarbageCollector()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_GarbageCollector

// @f4 0x141a5b7f0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:391
namespace ns_hkbInternal_hks_Visitor_post_MemoryManager {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    // src: PC_PDB_2019 (hkbInternal::hks::Method::DebugInfo)
    struct DebugInfo {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method::DebugInfo* obj);
};

}
}

// The base visitor ignores debug info nodes.
// src: PC_PDB_2019 0x141a5b7f0
void hkbInternal::hks::Visitor::post(Method::DebugInfo* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_MemoryManager

// @f4 0x141a5b800  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:395
namespace ns_hkbInternal_hks_Visitor_post_StringTable {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::StringTable), a class
class StringTable {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(StringTable& obj);
};

}
}

// The base visitor ignores string tables.
// src: PC_PDB_2019 0x141a5b800
void hkbInternal::hks::Visitor::post(StringTable& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_StringTable

// @f4 0x141a5b810  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:409
namespace ns_hkbInternal_hks_Visitor_post_DebugInfo {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksClosure), a struct
struct HksClosure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(HksClosure* obj);
};

}
}

// The base visitor ignores closures.
// src: PC_PDB_2019 0x141a5b810
void hkbInternal::hks::Visitor::post(HksClosure* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_DebugInfo

// @f4 0x141a5b820  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:370
namespace ns_hkbInternal_hks_Visitor_post_HashTable {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HashTable), a struct
struct HashTable {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(HashTable* obj);
};

}
}

// The base visitor ignores hash tables.
// src: PC_PDB_2019 0x141a5b820
void hkbInternal::hks::Visitor::post(HashTable* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_HashTable

// @f4 0x141a5b830  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:377
namespace ns_hkbInternal_hks_Visitor_post_HksClosure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(Method* obj);
};

}
}

// The base visitor ignores methods.
// src: PC_PDB_2019 0x141a5b830
void hkbInternal::hks::Visitor::post(Method* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_HksClosure

// @f4 0x141a5b840  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:384
namespace ns_hkbInternal_hks_Visitor_post_HksGlobal {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksGlobal), a struct
struct HksGlobal {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void post(HksGlobal* obj);
};

}
}

// The base visitor ignores global objects.
// src: PC_PDB_2019 0x141a5b840
void hkbInternal::hks::Visitor::post(HksGlobal* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_HksGlobal

// @f4 0x141a5b850  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:378
namespace ns_hkbInternal_hks_Visitor_post_Method {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_Method();
};

void Visitor::hkbInternal_hks_Visitor_post_Method()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_Method

// @f4 0x141a5b860  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:375
namespace ns_hkbInternal_hks_Visitor_post_UserData {
namespace hkbInternal
{
namespace hks
{
struct UserData;

class Visitor
{
protected:
    virtual void post(UserData*);
};
}
}

// src: PC_PDB_2019 0x141a5b860
void hkbInternal::hks::Visitor::post(hkbInternal::hks::UserData*)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_UserData

// @f4 0x141a5b870  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:379
namespace ns_hkbInternal_hks_Visitor_post_WeakStack_Entry {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_WeakStack_Entry();
};

void Visitor::hkbInternal_hks_Visitor_post_WeakStack_Entry()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_WeakStack_Entry

// @f4 0x141a5b880  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:376
namespace ns_hkbInternal_hks_Visitor_post_cclosure {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_cclosure();
};

void Visitor::hkbInternal_hks_Visitor_post_cclosure()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_cclosure

// @f4 0x141a5b890  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:367
namespace ns_hkbInternal_hks_Visitor_post_lua_State {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_lua_State();
};

void Visitor::hkbInternal_hks_Visitor_post_lua_State()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_lua_State

// @f4 0x141a5b8a0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:369
namespace ns_hkbInternal_hks_Visitor_post_InternString {
namespace hkbInternal {
namespace hks {

class InternString;

class Visitor {
protected:
    virtual void post(InternString* string);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5b8a0
void hkbInternal::hks::Visitor::post(hkbInternal::hks::InternString*) {}
}   // namespace ns_hkbInternal_hks_Visitor_post_InternString

// @f4 0x141a5b8b0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:387
namespace ns_hkbInternal_hks_Visitor_post_LuaPlus {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_LuaPlus();
};

void Visitor::hkbInternal_hks_Visitor_post_LuaPlus()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_LuaPlus

// @f4 0x141a5b8c0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:372
namespace ns_hkbInternal_hks_Visitor_post_StructInst {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_StructInst();
};

void Visitor::hkbInternal_hks_Visitor_post_StructInst()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_StructInst

// @f4 0x141a5b8d0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:368
namespace ns_hkbInternal_hks_Visitor_post_UpValue {
struct Visitor
{
    void hkbInternal_hks_Visitor_post_UpValue();
};

void Visitor::hkbInternal_hks_Visitor_post_UpValue()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_post_UpValue

// @f4 0x141a5b8e0  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:31
namespace ns_hkbInternal_hks_ChunkVisitor_pre_HashTable {
struct ChunkVisitor;

struct ChunkVisitor
{
    virtual void reset();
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
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void visit_chunk();
};


void hkbInternal_hks_ChunkVisitor_pre_HashTable(ChunkVisitor* apArg1)
{
    apArg1->visit_chunk();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_HashTable

// @f4 0x141a5b8f0  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:35
namespace ns_hkbInternal_hks_ChunkVisitor_pre_HksClosure {
struct ChunkVisitor;

struct ChunkVisitor
{
    virtual void reset();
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
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void visit_chunk();
};


void hkbInternal_hks_ChunkVisitor_pre_HksClosure(ChunkVisitor* apArg1)
{
    apArg1->visit_chunk();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_HksClosure

// @f4 0x141a5b900  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:40
namespace ns_hkbInternal_hks_ChunkVisitor_pre_HksGlobal {
class hkBaseObject { public: virtual void zz_vfun(); };

// src: PC_PDB_2019 0x141a5b900
void hkBaseObject::zz_vfun() {}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_HksGlobal

// @f4 0x141a5b910  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:36
namespace ns_hkbInternal_hks_ChunkVisitor_pre_Method {
struct ChunkVisitor;

struct ChunkVisitor
{
    virtual void reset();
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
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void visit_chunk();
};


void hkbInternal_hks_ChunkVisitor_pre_Method(ChunkVisitor* apArg1)
{
    apArg1->visit_chunk();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_Method

// @f4 0x141a5b920  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:33
namespace ns_hkbInternal_hks_ChunkVisitor_pre_UserData {
struct ChunkVisitor;

struct ChunkVisitor
{
    virtual void reset();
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
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void visit_chunk();
};


void hkbInternal_hks_ChunkVisitor_pre_UserData(ChunkVisitor* apArg1)
{
    apArg1->visit_chunk();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_UserData

// @f4 0x141a5b930  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:34
namespace ns_hkbInternal_hks_ChunkVisitor_pre_cclosure {
struct ChunkVisitor;

struct ChunkVisitor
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
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void hkbInternal_hks_ChunkVisitor_pre_cclosure(ChunkVisitor* apArg1)
{
    apArg1->vf158();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_cclosure

// @f4 0x141a5b940  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:27
namespace ns_hkbInternal_hks_ChunkVisitor_pre_lua_State {
struct ChunkVisitor;

struct ChunkVisitor
{
    virtual void reset();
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
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void visit_chunk();
};


void hkbInternal_hks_ChunkVisitor_pre_lua_State(ChunkVisitor* apArg1)
{
    apArg1->visit_chunk();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_lua_State

// @f4 0x141a5b950  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:29
namespace ns_hkbInternal_hks_ChunkVisitor_pre_InternString {
typedef void (*Callback0V)(void);

void hkbInternal_hks_ChunkVisitor_pre_InternString(int64_t *self,int64_t obj)
{
  if ((obj == 0) || ((*(uint64_t *)(obj + 8) & 0x8000000000000000) != 0)) {
    return;
  }
                     ((Callback0V)(*(uint64_t *)(*self + 0x4f0)))();
  return;
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_InternString

// @f4 0x141a5b980  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:42
namespace ns_hkbInternal_hks_ChunkVisitor_pre_LuaPlus {
// src: PC_PDB_2019 0x141a5b980
namespace hkbInternal {
namespace LuaPlus {
class LuaObject;
}
namespace hks {
class ChunkVisitor {
public:
    virtual void pre(LuaPlus::LuaObject* p);
};
}
}

void hkbInternal::hks::ChunkVisitor::pre(hkbInternal::LuaPlus::LuaObject* p)
{
    (void)p;
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_LuaPlus

// @f4 0x141a5b990  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:28
namespace ns_hkbInternal_hks_ChunkVisitor_pre_UpValue {
struct ChunkVisitor;

struct ChunkVisitor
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
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
};


void hkbInternal_hks_ChunkVisitor_pre_UpValue(ChunkVisitor* apArg1)
{
    apArg1->vf158();
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_pre_UpValue

// @f4 0x141a5b9a0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:124
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hksInstruction {
struct MemoryAllocationsByType
{
    uint8_t unknown000[0xb8];
    uint64_t unknown0b8;
    uint8_t unknown0c0[0xb0];
    uint64_t unknown170;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_hksInstruction(MemoryAllocationsByType* counter, const uint32_t& obj)
{
    uint64_t amount = (uint64_t)obj << 2;
    if (amount != 0)
    {
        counter->unknown0b8 += amount;
        counter->unknown170++;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_hksInstruction

// @f4 0x141a5b9c0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:126
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_uint {
struct MemoryAllocationsByType
{
    uint8_t unknown000[0xa0];
    uint64_t unknown0a0;
    uint8_t unknown0a8[0xb0];
    uint64_t unknown158;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_uint(MemoryAllocationsByType* object, const uint32_t& obj)
{
    uint64_t amount = (uint64_t)obj << 2;
    if (amount != 0)
    {
        object->unknown0a0 += amount;
        ++object->unknown158;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_uint

// @f4 0x141a5b9e0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:129
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_Method_Array {
struct MemoryAllocationsByType
{
    uint8_t unknown000[0xc8];
    uint64_t unknown0c8;
    uint8_t unknown0d0[0xb0];
    uint64_t unknown180;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_Method_Array(MemoryAllocationsByType* container, const uint32_t& obj)
{
    uint64_t bytes = uint64_t(obj) << 3;
    if (bytes != 0)
    {
        container->unknown0c8 += bytes;
        ++container->unknown180;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_Method_Array

// @f4 0x141a5ba00  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:127
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_Array_InternString {
struct MemoryAllocationsByType
{
    uint8_t unknown000[0xa8];
    uint64_t unknown0a8;
    uint8_t unknown0b0[0xb0];
    uint64_t unknown160;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_Array_InternString(MemoryAllocationsByType* object, const uint32_t& obj)
{
    uint64_t bytes = (uint64_t)obj << 3;
    if (bytes != 0)
    {
        object->unknown0a8 += bytes;
        object->unknown160++;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_Array_InternString

// @f4 0x141a5ba20  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:125
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_HksObject {
struct MemoryAllocationsByType
{
    uint8_t unknown000[0xc0];
    uint64_t unknown0c0;
    uint8_t unknown0c8[0xb0];
    uint64_t unknown178;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_HksObject(MemoryAllocationsByType* object, const uint32_t& obj)
{
    uint64_t amount = (uint64_t)obj << 4;
    if (amount != 0)
    {
        object->unknown0c0 += amount;
        ++object->unknown178;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_HksObject

// @f4 0x141a5ba40  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:128
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_LocalInfo {
struct MemoryAllocationsByType
{
    uint8_t unknown000[0xb0];
    uint64_t unknown0b0;
    uint8_t unknown0b8[0xb0];
    uint64_t unknown168;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_LocalInfo(MemoryAllocationsByType* object, const uint32_t& obj)
{
    uint64_t bytes = (uint64_t)obj << 4;
    if (bytes != 0)
    {
        object->unknown0b0 += bytes;
        ++object->unknown168;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_LocalInfo

// @f4 0x141a5ba60  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:120
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_ApiStack {
namespace hkbInternal {

struct HksObject { char data[16]; };

namespace hks {

struct ApiStack
{
    HksObject* top;         // 0x00
    HksObject* base;        // 0x08
    HksObject* alloc_top;   // 0x10
    HksObject* bottom;      // 0x18
};

class Visitor
{
public:
    virtual ~Visitor();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void pre(ApiStack& obj);
    char pad08[0x10];
};

class MemoryAllocationsByType : public Visitor
{
public:
    virtual void pre(ApiStack& obj);
    unsigned long long m_bytes[23];     // 0x18
    unsigned long long m_count[23];     // 0xd0
};
// src: PC_PDB_2019 0x141a5ba60
void MemoryAllocationsByType::pre(ApiStack& obj)
{
    unsigned int size = !obj.bottom ? 0 : (unsigned int)((obj.alloc_top - obj.bottom) + 5) * (unsigned int)sizeof(HksObject);
    size_t bytes = size;
    if (bytes)
    {
        m_bytes[2] += bytes;
        m_count[2]++;
    }
}
}}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_ApiStack

// @f4 0x141a5baa0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:107
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_GreyStack {
namespace hkbInternal { namespace hks { namespace GarbageCollector {

struct GreyStack
{
    int m_first;
    int m_field4;
    int m_field8;
    int m_fieldC;
    unsigned __int64 m_field10;
};

struct MemoryAllocationsByType
{
    void pre(GreyStack& stack);
};

void MemoryAllocationsByType::pre(GreyStack& obj)
{
    unsigned __int64 delta = obj.m_field10 << 4;
    if (delta == 0)
        return;
    *(__int64*)(this + 0x40) += delta;
    ++*(unsigned __int64*)(this + 0xf8);
}

} } }
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_GreyStack

// @f4 0x141a5bac0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:123
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_ResumeStack {
// src: PC_PDB_2019 0x141a5bac0
void hkbInternal_hks_MemoryAllocationsByType_pre_ResumeStack(void* self, void* obj) {
    unsigned long long count = (unsigned long long)*(unsigned int*)((char*)obj + 0xc) << 5;
    if (count) {
        *(long long*)((char*)self + 0x48) += count;
        ++*(long long*)((char*)self + 0x100);
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_ResumeStack

// @f4 0x141a5bae0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:106
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_WeakStack {
// src: PC_PDB_2019 0x141a5bae0
void hkbInternal_hks_MemoryAllocationsByType_pre_WeakStack(void* self, void* obj) {
    unsigned long long count = (unsigned long long)(unsigned int)*(int*)((char*)obj + 0xc) << 4;
    if (count) {
        *(long long*)((char*)self + 0x50) += count;
        ++*(long long*)((char*)self + 0x108);
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_WeakStack

// @f4 0x141a5bb00  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:122
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_CallStack {
void hkbInternal_hks_MemoryAllocationsByType_pre_CallStack(int64_t self,int64_t *obj)
{
  int64_t value1;

  if (*obj != 0) {
    value1 = ((obj[1] - *obj) / 0x18) * 0x18;
    if (value1 != 0) {
      *(int64_t *)(self + 0x20) = *(int64_t *)(self + 0x20) + value1;
      *(int64_t *)(self + 0xd8) = *(int64_t *)(self + 0xd8) + 1;
    }
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_CallStack

// @f4 0x141a5bb50  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:109
void hkbInternal_hks_MemoryAllocationsByType_pre_GarbageCollector(int64_t self,int64_t obj)
{
  int64_t value1;

  value1 = *(int64_t *)(obj + 0x98) * 8;
  if (value1 != 0) {
    *(int64_t *)(self + 0x40) = *(int64_t *)(self + 0x40) + value1;
    *(int64_t *)(self + 0xf8) = *(int64_t *)(self + 0xf8) + 1;
  }
  return;
}

// @f4 0x141a5bb70  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:121
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_StringTable {
struct MemoryAllocationsByType
{
    uint8_t pad00[0x30];
    uint64_t total;
    uint8_t pad38[0xe8 - 0x38];
    uint64_t count;
};

struct StringTable
{
    uint8_t pad00[0xc];
    uint32_t m_mask;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_StringTable(MemoryAllocationsByType* counter, StringTable* obj)
{
    uint64_t amount = (uint64_t)(obj->m_mask + 1) << 3;
    if (amount != 0)
    {
        counter->total += amount;
        ++counter->count;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_StringTable

// @f4 0x141a5bb90  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:88
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_HashTable {
unsigned __int64 hkbInternal_hks_HashTable_getHashPartBytes(unsigned int part);

struct HashTable
{
    unsigned __int64 m_allocated;
    int m_f8;
    int m_fc;
    int m_f10;
    int m_f14;
    int m_f18;
    unsigned int m_part;
    int m_f20;
    int m_f24;
    int m_f28;
    int m_f2c;
    unsigned int m_buckets;
};

namespace hkbInternal {
namespace hks {

struct MemoryAllocationsByType
{
    virtual void pre(HashTable* table);
};

}

}

// src: PC_PDB_2019 0x141a5bb90
void hkbInternal::hks::MemoryAllocationsByType::pre(HashTable* obj)
{
    if (obj)
    {
        unsigned __int64 bytes = obj->m_allocated >> 10;
        if (bytes)
        {
            *(unsigned __int64*)((char*)this + 0x60) += bytes;
            ++*(unsigned __int64*)((char*)this + 0x118);
        }
    }
    unsigned __int64 tableBytes = (unsigned __int64)obj->m_buckets << 4;
    if (tableBytes)
    {
        *(unsigned __int64*)((char*)this + 0x70) += tableBytes;
        ++*(unsigned __int64*)((char*)this + 0x128);
    }
    unsigned int part = obj->m_part + 1;
    unsigned __int64 partBytes = hkbInternal_hks_HashTable_getHashPartBytes(part);
    if (partBytes)
    {
        *(unsigned __int64*)((char*)this + 0x68) += partBytes;
        ++*(unsigned __int64*)((char*)this + 0x120);
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_HashTable

// @f4 0x141a5bbf0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:104
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_HksClosure {
void hkbInternal_hks_MemoryAllocationsByType_pre_HksClosure(int64_t self,uint64_t *obj)
{
  if ((obj != (uint64_t *)0x0) && ((*obj >> 10) != 0)){
    *(int64_t *)(self + 0x88) = *(int64_t *)(self + 0x88) + (*obj >> 10);
    *(int64_t *)(self + 0x140) = *(int64_t *)(self + 0x140) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_HksClosure

// @f4 0x141a5bc20  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:113
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_HksGlobal {
struct MemoryAllocationsByType
{
    void hkbInternal_hks_MemoryAllocationsByType_pre_HksGlobal();
};

void MemoryAllocationsByType::hkbInternal_hks_MemoryAllocationsByType_pre_HksGlobal()
{
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_HksGlobal

// @f4 0x141a5bc30  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:105
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_Method {
void hkbInternal_hks_MemoryAllocationsByType_pre_Method(int64_t self,uint64_t *obj)
{
  if ((obj != (uint64_t *)0x0) && ((*obj >> 10) != 0)){
    *(int64_t *)(self + 0x98) = *(int64_t *)(self + 0x98) + (*obj >> 10);
    *(int64_t *)(self + 0x150) = *(int64_t *)(self + 0x150) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_Method

// @f4 0x141a5bc60  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:102
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_UserData {
// src: PC_PDB_2019 0x141a5bc60
void hkbInternal_hks_MemoryAllocationsByType_pre_UserData(void* self, void* obj) {
    unsigned long long count = *(unsigned long long*)obj >> 0xa;
    if (count) {
        *(long long*)((char*)self + 0x58) += count;
        ++*(long long*)((char*)self + 0x110);
    }
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_UserData

// @f4 0x141a5bc80  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:103
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_cclosure {
void hkbInternal_hks_MemoryAllocationsByType_pre_cclosure(int64_t self,uint64_t *obj)
{
  if ((obj != (uint64_t *)0x0) && ((*obj >> 10) != 0)){
    *(int64_t *)(self + 0x80) = *(int64_t *)(self + 0x80) + (*obj >> 10);
    *(int64_t *)(self + 0x138) = *(int64_t *)(self + 0x138) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_cclosure

// @f4 0x141a5bcb0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:82
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_lua_State {
void hkbInternal_hks_MemoryAllocationsByType_pre_lua_State(int64_t self,uint64_t *obj)
{
  if ((obj != (uint64_t *)0x0) && ((*obj >> 10) != 0)){
    *(int64_t *)(self + 0x18) = *(int64_t *)(self + 0x18) + (*obj >> 10);
    *(int64_t *)(self + 0xd0) = *(int64_t *)(self + 0xd0) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_lua_State

// @f4 0x141a5bcd0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:84
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_InternString {
struct MemoryAllocationsByType
{
    char pad00[0x38];
    uint64_t total;
    char pad40[0xf0 - 0x40];
    uint64_t count;
};

struct InternString
{
    uint64_t unk00;
    uint64_t value;
};

void hkbInternal_hks_MemoryAllocationsByType_pre_InternString(MemoryAllocationsByType* counter, InternString* obj)
{
    uint64_t value = obj->value;
    if (value & 0x8000000000000000ULL)
        return;

    value &= 0x3FFFFFFFFFFFFFFFULL;
    value += 0x1b;
    if (value == 0)
        return;

    counter->total += value;
    ++counter->count;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_InternString

// @f4 0x141a5bd10  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:116
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_LuaPlus {
struct MemoryAllocationsByType
{
    void hkbInternal_hks_MemoryAllocationsByType_pre_LuaPlus();
};

void MemoryAllocationsByType::hkbInternal_hks_MemoryAllocationsByType_pre_LuaPlus()
{
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_LuaPlus

// @f4 0x141a5bd20  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:96
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_StructInst {
void hkbInternal_hks_MemoryAllocationsByType_pre_StructInst(int64_t self,uint64_t *obj)
{
  int64_t value1;

  if ((obj != (uint64_t *)0x0) && ((*obj >> 10) != 0)){
    *(int64_t *)(self + 0x78) = *(int64_t *)(self + 0x78) + (*obj >> 10);
    *(int64_t *)(self + 0x130) = *(int64_t *)(self + 0x130) + 1;
  }
  value1 = (uint64_t)*(uint8_t *)((int64_t)obj[3] + *(int64_t *)obj[3] * 0x18 + 0x19) * 8 +
          0x18;
  if (value1 != 0) {
    *(int64_t *)(self + 0x78) = *(int64_t *)(self + 0x78) + value1;
    *(int64_t *)(self + 0x130) = *(int64_t *)(self + 0x130) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_StructInst

// @f4 0x141a5bd70  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:83
namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_UpValue {
void hkbInternal_hks_MemoryAllocationsByType_pre_UpValue(int64_t self,uint64_t *obj)
{
  if ((obj != (uint64_t *)0x0) && ((*obj >> 10) != 0)){
    *(int64_t *)(self + 0x90) = *(int64_t *)(self + 0x90) + (*obj >> 10);
    *(int64_t *)(self + 0x148) = *(int64_t *)(self + 0x148) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_pre_UpValue

// @f4 0x141a5bda0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:362
namespace ns_hkbInternal_hks_Visitor_pre_StructProto {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_StructProto();
};

void Visitor::hkbInternal_hks_Visitor_pre_StructProto()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_StructProto

// @f4 0x141a5bdb0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:350
namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_Entry {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_ResumeData_Entry();
};

void Visitor::hkbInternal_hks_Visitor_pre_ResumeData_Entry()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_Entry

// @f4 0x141a5bdc0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:344
namespace ns_hkbInternal_hks_Visitor_pre_hksInstruction {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_hksInstruction();
};

void Visitor::hkbInternal_hks_Visitor_pre_hksInstruction()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_hksInstruction

// @f4 0x141a5bdd0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:357
class hkVisitorTag
{
public:
    virtual void hkbInternal_hks_Visitor_pre_uint();
};

// src: PC_PDB_2019 0x141a5bdd0
void hkVisitorTag::hkbInternal_hks_Visitor_pre_uint()
{
}

// @f4 0x141a5bde0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:346
namespace ns_hkbInternal_hks_Visitor_pre_Method_Array {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_Method_Array();
};

void Visitor::hkbInternal_hks_Visitor_pre_Method_Array()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_Method_Array

// @f4 0x141a5bdf0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:358
namespace ns_hkbInternal_hks_Visitor_pre_Array_InternString {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method::Array<InternString*>& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bdf0
void hkbInternal::hks::Visitor::pre(Method::Array<InternString*>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_Array_InternString

// @f4 0x141a5be00  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:345
namespace ns_hkbInternal_hks_Visitor_pre_Array_HksObject {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CallStack)
class CallStack {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::CallStack::ActivationRecord)
    struct ActivationRecord {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(CallStack::ActivationRecord& obj);
};

}
}

// The base visitor ignores activation records.
// src: PC_PDB_2019 0x141a5be00
void hkbInternal::hks::Visitor::pre(CallStack::ActivationRecord& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_Array_HksObject

// @f4 0x141a5be10  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:359
namespace ns_hkbInternal_hks_Visitor_pre_Array_LocalInfo {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    struct LocalInfo {
        uint8_t m_data[16];
    };

    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method::Array<Method::LocalInfo>& obj);
};

}
}

// The base visitor ignores local-info arrays.
// src: PC_PDB_2019 0x141a5be10
void hkbInternal::hks::Visitor::pre(Method::Array<Method::LocalInfo>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_Array_LocalInfo

// @f4 0x141a5be20  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:348
namespace ns_hkbInternal_hks_Visitor_pre_ActivationRecord {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector::GreyStack)
    struct GreyStack {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(GarbageCollector::GreyStack& obj);
};

}
}

// The base visitor ignores grey stacks.
// src: PC_PDB_2019 0x141a5be20
void hkbInternal::hks::Visitor::pre(GarbageCollector::GreyStack& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_ActivationRecord

// @f4 0x141a5be30  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:340
namespace ns_hkbInternal_hks_Visitor_pre_ApiStack {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ApiStack)
struct ApiStack {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ApiStack& obj);
};

}
}

// The base visitor ignores the API stack.
// src: PC_PDB_2019 0x141a5be30
void hkbInternal::hks::Visitor::pre(ApiStack& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_ApiStack

// @f4 0x141a5be40  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:328
namespace ns_hkbInternal_hks_Visitor_pre_GreyStack {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    struct LocalInfo {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method::LocalInfo& obj);
};

}
}

// The base visitor ignores local info.
// src: PC_PDB_2019 0x141a5be40
void hkbInternal::hks::Visitor::pre(Method::LocalInfo& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_GreyStack

// @f4 0x141a5be50  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:341
namespace ns_hkbInternal_hks_Visitor_pre_HksObject {
// src: PC_PDB_2019 0x141a5be50
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned char v[8];
};

namespace hks {

class Visitor {
protected:
    virtual void pre(HksObject& obj);
};

void Visitor::pre(HksObject&) {
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_pre_HksObject

// @f4 0x141a5be60  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:360
namespace ns_hkbInternal_hks_Visitor_pre_Method_LocalInfo {
namespace hkbInternal {
namespace hks {

struct ProtoList;

class Visitor {
protected:
    virtual void pre(ProtoList&);
};

// src: PC_PDB_2019 0x141a5be60
void Visitor::pre(ProtoList&) {
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_pre_Method_LocalInfo

// @f4 0x141a5be70  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:343
namespace ns_hkbInternal_hks_Visitor_pre_MethodCache {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksClosure), a struct
struct HksClosure {
    // src: PC_PDB_2019 (hkbInternal::hks::HksClosure::MethodCache)
    struct MethodCache {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(HksClosure::MethodCache& obj);
};

}
}

// The base visitor ignores closure method caches.
// src: PC_PDB_2019 0x141a5be70
void hkbInternal::hks::Visitor::pre(HksClosure::MethodCache& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_MethodCache

// @f4 0x141a5be80  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:363
namespace ns_hkbInternal_hks_Visitor_pre_ProtoList {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Closure), a struct
struct ResumeData_Closure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_Closure& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5be80
void hkbInternal::hks::Visitor::pre(ResumeData_Closure& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_ProtoList

// @f4 0x141a5be90  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:354
namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_CClosure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_CClosure), a struct
struct ResumeData_CClosure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_CClosure& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5be90
void hkbInternal::hks::Visitor::pre(ResumeData_CClosure& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_CClosure

// @f4 0x141a5bea0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:353
namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_Closure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Table), a struct
struct ResumeData_Table {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_Table& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5bea0
void hkbInternal::hks::Visitor::pre(ResumeData_Table& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_Closure

// @f4 0x141a5beb0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:351
namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_State {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_State), a struct
struct ResumeData_State {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(ResumeData_State& obj);
};

}
}

// The base visitor ignores this resume-data node.
// src: PC_PDB_2019 0x141a5beb0
void hkbInternal::hks::Visitor::pre(ResumeData_State& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_State

// @f4 0x141a5bec0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:352
namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_Table {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector::ResumeStack)
    struct ResumeStack {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(GarbageCollector::ResumeStack& obj);
};

}
}

// The base visitor ignores resume stacks.
// src: PC_PDB_2019 0x141a5bec0
void hkbInternal::hks::Visitor::pre(GarbageCollector::ResumeStack& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_Table

// @f4 0x141a5bed0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:355
namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_Userdata {
namespace hkbInternal {
namespace hks {

struct ResumeData_Header { uint64_t reserved; };
struct UserData;

struct ResumeData_Userdata {
    ResumeData_Header h;
    UserData* m_data;
};

struct Node;

class Visitor {
protected:
    virtual void pre(ResumeData_Userdata& data);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5bed0
void hkbInternal::hks::Visitor::pre(hkbInternal::hks::ResumeData_Userdata& data)
{
    (void)data;
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_ResumeData_Userdata

// @f4 0x141a5bee0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:349
namespace ns_hkbInternal_hks_Visitor_pre_ResumeStack {
// src: PC_PDB_2019 0x141a5bee0
// hkbInternal::hks::Visitor::pre(hkbInternal::hks::CallStack&) — slot 93; no work to do.
namespace hkbInternal {
namespace hks {

class CallStack;

class Visitor {
public:
    virtual void pre(CallStack&);
};

void Visitor::pre(CallStack&) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_pre_ResumeStack

// @f4 0x141a5bef0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:327
namespace ns_hkbInternal_hks_Visitor_pre_WeakStack {
// A visitor base whose pre hook has nothing to do: it just returns.
class hkBaseObject {
public:
    virtual void hkbInternal_hks_Visitor_pre_WeakStack();
};

// src: PC_PDB_2019 0x141a5bef0
void hkBaseObject::hkbInternal_hks_Visitor_pre_WeakStack() {}
}   // namespace ns_hkbInternal_hks_Visitor_pre_WeakStack

// @f4 0x141a5bf00  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:347
namespace ns_hkbInternal_hks_Visitor_pre_CallStack {
namespace hkbInternal { namespace hks {

class MemoryManager;

class Visitor {
protected:
    virtual void pre(MemoryManager&);
};

} }

// src: PC_PDB_2019 0x141a5bf00
void hkbInternal::hks::Visitor::pre(hkbInternal::hks::MemoryManager&) {}
}   // namespace ns_hkbInternal_hks_Visitor_pre_CallStack

// @f4 0x141a5bf10  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:339
namespace ns_hkbInternal_hks_Visitor_pre_GarbageCollector {
// src: PC_PDB_2019 0x141a5bf10
class hkBaseObject {
public:
    virtual void hkbInternal_hks_Visitor_pre_GarbageCollector();
};

void hkBaseObject::hkbInternal_hks_Visitor_pre_GarbageCollector() {}
}   // namespace ns_hkbInternal_hks_Visitor_pre_GarbageCollector

// @f4 0x141a5bf20  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:338
namespace ns_hkbInternal_hks_Visitor_pre_MemoryManager {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_MemoryManager();
};

void Visitor::hkbInternal_hks_Visitor_pre_MemoryManager()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_MemoryManager

// @f4 0x141a5bf30  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:342
namespace ns_hkbInternal_hks_Visitor_pre_StringTable {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_StringTable();
};

void Visitor::hkbInternal_hks_Visitor_pre_StringTable()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_StringTable

// @f4 0x141a5bf40  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:356
namespace ns_hkbInternal_hks_Visitor_pre_DebugInfo {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_DebugInfo();
};

void Visitor::hkbInternal_hks_Visitor_pre_DebugInfo()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_DebugInfo

// @f4 0x141a5bf50  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:317
namespace ns_hkbInternal_hks_Visitor_pre_HashTable {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HashTable), a struct
struct HashTable {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(HashTable* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf50
void hkbInternal::hks::Visitor::pre(HashTable* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_HashTable

// @f4 0x141a5bf60  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:324
namespace ns_hkbInternal_hks_Visitor_pre_HksClosure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(Method* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf60
void hkbInternal::hks::Visitor::pre(Method* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_HksClosure

// @f4 0x141a5bf70  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:331
namespace ns_hkbInternal_hks_Visitor_pre_HksGlobal {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksGlobal), a struct
struct HksGlobal {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(HksGlobal* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf70
void hkbInternal::hks::Visitor::pre(HksGlobal* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_HksGlobal

// @f4 0x141a5bf80  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:325
namespace ns_hkbInternal_hks_Visitor_pre_Method {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::WeakStack_Entry), a struct
struct WeakStack_Entry {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(WeakStack_Entry* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf80
void hkbInternal::hks::Visitor::pre(WeakStack_Entry* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_Method

// @f4 0x141a5bf90  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:322
namespace ns_hkbInternal_hks_Visitor_pre_UserData {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::UserData), a struct
struct UserData {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(UserData* obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5bf90
void hkbInternal::hks::Visitor::pre(UserData* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_UserData

// @f4 0x141a5bfa0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:326
namespace ns_hkbInternal_hks_Visitor_pre_WeakStack_Entry {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void pre(lua_State* obj);
};

}
}

// The base visitor ignores the Lua state.
// src: PC_PDB_2019 0x141a5bfa0
void hkbInternal::hks::Visitor::pre(hkbInternal::lua_State* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_WeakStack_Entry

// @f4 0x141a5bfb0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:323
namespace ns_hkbInternal_hks_Visitor_pre_cclosure {
namespace hkbInternal {
namespace hks {

struct cclosure;

class Visitor {
protected:
    // src: PC_PDB_2019 0x141a5bfb0
    virtual void pre(cclosure* closure);
};

void Visitor::pre(cclosure* closure) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_pre_cclosure

// @f4 0x141a5bfc0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:314
namespace ns_hkbInternal_hks_Visitor_pre_lua_State {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_lua_State();
};

void Visitor::hkbInternal_hks_Visitor_pre_lua_State()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_lua_State

// @f4 0x141a5bfd0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:316
namespace ns_hkbInternal_hks_Visitor_pre_InternString {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_InternString();
};

void Visitor::hkbInternal_hks_Visitor_pre_InternString()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_InternString

// @f4 0x141a5bfe0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:334
namespace ns_hkbInternal_hks_Visitor_pre_LuaPlus {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_LuaPlus();
};

void Visitor::hkbInternal_hks_Visitor_pre_LuaPlus()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_LuaPlus

// @f4 0x141a5bff0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:319
namespace ns_hkbInternal_hks_Visitor_pre_StructInst {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_StructInst();
};

void Visitor::hkbInternal_hks_Visitor_pre_StructInst()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_StructInst

// @f4 0x141a5c000  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:315
namespace ns_hkbInternal_hks_Visitor_pre_UpValue {
struct Visitor
{
    void hkbInternal_hks_Visitor_pre_UpValue();
};

void Visitor::hkbInternal_hks_Visitor_pre_UpValue()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_pre_UpValue

// @f4 0x141a5c010  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:663
namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_BlockState {
struct BlockState {
    int m_breakList;              // 00
    int m_hasUpvals;              // 04
    int m_isBreakable;            // 08
    unsigned short m_numActVars;  // 0c
};

struct Node {
    BlockState m_items[16];  // 000
    BlockState* m_begin;     // 100
    Node* m_next;            // 108
    Node* m_prev;            // 110
};

struct Iterator {
    void* m_container;                // 00
    Node* m_iterNode;       // 08
    BlockState* m_iterPos;  // 10
    unsigned int m_index;             // 18
};

// src: PC_PDB_2019 0x141a5c010 (hkbInternal::hks::HksDynamicVector<CodeGenerator::BlockState,16,2>::iterator::prev)
// Steps back one element, to the last element of the previous node at a node's start; null past the beginning.
BlockState* hkbInternal_hks_HksDynamicVector_iterator_prev_BlockState(Iterator* it)
{
    if (!it->m_iterPos) {
        return 0;
    }
    if (it->m_iterPos == it->m_iterNode->m_begin) {
        Node* prev = it->m_iterNode->m_prev;
        if (prev) {
            it->m_iterNode = prev;
            BlockState* last = prev->m_begin + 15;
            it->m_index--;
            it->m_iterPos = last;
        } else {
            it->m_iterNode = prev;
            it->m_iterPos = 0;
        }
    } else {
        it->m_index--;
        it->m_iterPos--;
    }
    return it->m_iterPos;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_BlockState

// @f4 0x141a5c070  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:663
namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_ExpDescription {
namespace hkbInternal {
namespace hks {

class CodeGenerator {
public:
    class ExpDescription {
    public:
        uint8_t pad[112];
    };
};

template <typename T, int N1, int N2>
class HksDynamicVector {
public:
    struct Node {
        T m_elements[N1];
        T* m_begin;
        Node* m_next;
        Node* m_prev;
    };

    class iterator {
    public:
        T* prev();

        HksDynamicVector* m_container;
        Node* m_iterNode;
        T* m_iterPos;
        unsigned int m_index;
    };
};

// src: PC_PDB_2019 0x141a5c070
template <>
CodeGenerator::ExpDescription*
HksDynamicVector<CodeGenerator::ExpDescription, 4, 2>::iterator::prev() {
    if (!m_iterPos) {
        return nullptr;
    }
    if (m_iterPos == m_iterNode->m_begin) {
        Node* prevNode = m_iterNode->m_prev;
        if (prevNode) {
            m_iterNode = prevNode;
            m_iterPos = prevNode->m_begin + 3;
            --m_index;
        } else {
            m_iterNode = nullptr;
            m_iterPos = nullptr;
        }
    } else {
        --m_index;
        --m_iterPos;
    }
    return m_iterPos;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_ExpDescription

// @f4 0x141a5c0d0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:663
namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_FunctionGenerationState_4 {
struct FunctionGenerationState;

struct Container
{
    uint64_t unk00;
    FunctionGenerationState* unk08;
    FunctionGenerationState* current;
    int32_t index;
};

struct FunctionGenerationState
{
    uint8_t unk0000[0x1e10];
    FunctionGenerationState* owner;
    uint8_t unk1e18[0x7840 - 0x1e18];
    FunctionGenerationState* first;
    uint8_t unk7848[0x7850 - 0x7848];
    FunctionGenerationState* next;
};

FunctionGenerationState* hkbInternal_hks_HksDynamicVector_iterator_prev_FunctionGenerationState_4(Container* container)
{
    FunctionGenerationState* node = container->current;
    if (node == 0)
        return node;

    FunctionGenerationState* owner = container->unk08;
    if (node == owner->first)
    {
        FunctionGenerationState* next = owner->next;
        if (next != 0)
        {
            container->unk08 = next;
            FunctionGenerationState* result = (FunctionGenerationState*)((uint8_t*)next->first + 0x5a30);
            container->index--;
            container->current = result;
            return result;
        }
        container->unk08 = next;
        container->current = next;
        return next;
    }
    container->index--;
    FunctionGenerationState* result = (FunctionGenerationState*)((uint8_t*)node - 0x1e10);
    container->current = result;
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_FunctionGenerationState_4

// @f4 0x141a5c130  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:663
namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_TypeInfo {
// hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo* hkbInternal::hks::HksDynamicVector<TypeInfo,4,2>::iterator::prev()
// src: PC_PDB_2019 0x141a5c130
struct TypeInfo
{
    int m_type;
    const void* m_proto;
    int m_isStaticType;
};

struct Node
{
    char storage[0x60];
    TypeInfo* m_items;
    Node* m_next;
    Node* m_prev;
};

struct Iterator
{
    void* m_container;
    Node* m_iterNode;
    TypeInfo* m_iterPos;
    unsigned int m_index;
    TypeInfo* hkbInternal_hks_HksDynamicVector_iterator_prev_TypeInfo();
};

TypeInfo* Iterator::hkbInternal_hks_HksDynamicVector_iterator_prev_TypeInfo()
{
    if (!m_iterPos)
        return m_iterPos;
    if (m_iterPos == m_iterNode->m_items)
    {
        Node* p = m_iterNode->m_prev;
        if (p)
        {
            m_iterNode = p;
            TypeInfo* pos = p->m_items + 3;
            --m_index;
            m_iterPos = pos;
            return pos;
        }
        m_iterNode = p;
        m_iterPos = 0;
        return 0;
    }
    --m_index;
    return --m_iterPos;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_iterator_prev_TypeInfo

// @f4 0x141a5c180  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:40
namespace ns_hkbInternal_hks_FrequencyProfiler_profile {
// src: PC_PDB_2019 0x141a5c180
namespace hkbInternal { struct HksObject; }
namespace hkbInternal { struct lua_State; }
namespace hkbInternal {
namespace hks {
class FrequencyProfiler {
public:
    virtual void profile(struct hkbInternal::lua_State *, struct hkbInternal::HksObject const *, struct hkbInternal::HksObject *, unsigned int);
};
}
}

void hkbInternal::hks::FrequencyProfiler::profile(struct hkbInternal::lua_State *, struct hkbInternal::HksObject const *, struct hkbInternal::HksObject *, unsigned int)
{
    ++*reinterpret_cast<__int64*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_profile

// @f4 0x141a5c190  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:159
namespace ns_hkbInternal_hks_GettableProfiler_profile {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?profile@GettableProfiler@hks@hkbInternal@@UEAAXPEAUlua_State@3@PEBUHksObject@3@PEAU53@I@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class GettableProfiler;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class IProfiler;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class IProfiler
	{
	public:
		virtual ~IProfiler();
		const char* m_opcodeName;
	};
}}
namespace hkbInternal { namespace hks {
	class GettableProfiler : public hkbInternal::hks::IProfiler
	{
	public:
		class NodeB;
		class NodeC;
		class NodeB
		{
		public:
			void inc(hkbInternal::lua_State * s, unsigned int b, bool hasMt, unsigned int c);
			hkbInternal::hks::GettableProfiler::NodeC* m_children[14];
			unsigned __int64 m_mtFreq[14];
		};
		virtual void profile(hkbInternal::lua_State * s, hkbInternal::HksObject const * consts, hkbInternal::HksObject * fp, unsigned int instruction);
		hkbInternal::hks::GettableProfiler::NodeB m_operandTypeFreq;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	int hks_obj_getmetatable(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj, hkbInternal::HksObject * ret);
}
namespace hkbInternal { namespace hks {
static inline int getMetatable(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    HksObject* obj = top + index;
    if (obj >= s->m_apistack.base && hks_obj_getmetatable(s, obj, top))
    {
        s->m_apistack.top = top + 1;
        return 1;
    }
    return 0;
}

void GettableProfiler::profile(lua_State* s, const HksObject* consts, HksObject* fp, unsigned int instruction)
{
    bool hasMt = false;
    const HksObject& objB = fp[(instruction >> 17) & 0xff];
    unsigned int typeB1 = (objB.t & 0xf) + 1;
    HksObject* top = s->m_apistack.top;
    *top++ = objB;
    s->m_apistack.top = top;
    if (getMetatable(s, -1))
    {
        hasMt = true;
        s->m_apistack.top--;
    }
    int c = (instruction >> 8) & 0x1ff;
    const HksObject* objC = c >= 0x100 ? &consts[c & 0xff] : &fp[c];
    unsigned int typeC = objC->t & 0xf;
    m_operandTypeFreq.inc(s, typeB1, hasMt, typeC + 1);
}
}}
}   // namespace ns_hkbInternal_hks_GettableProfiler_profile

// @f4 0x141a5c280  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:353
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_push {
extern void hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_increment(void);

int hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_push(int64_t self,uint32_t *obj)
{
  **(uint32_t **)(self + 0x438) = *obj;
  hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_increment();
  return *(int *)(self + 0x440) + -1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_push

// @f4 0x141a5c2b0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:353
extern void hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_increment(void);

int hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_push(int64_t self,uint64_t *obj)
{
  **(uint64_t **)(self + 0x78) = *obj;
  hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_increment();
  return *(int *)(self + 0x80) + -1;
}

// @f4 0x141a5c2e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:353
extern void hkbInternal_hks_HksDynamicVector_increment_Action(void);

int hkbInternal_hks_HksDynamicVector_push_Preprocessor(int64_t self,uint64_t *obj)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(self + 0x638);
  *value1 = *obj;
  value1[1] = obj[1];
  value1[2] = obj[2];
  value1[3] = obj[3];
  value1[4] = obj[4];
  value1[5] = obj[5];
  hkbInternal_hks_HksDynamicVector_increment_Action();
  return *(int *)(self + 0x640) + -1;
}

// @f4 0x141a5c340  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:353
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_push {
struct HksObject {
    uint64_t first;
    uint64_t second;
};

struct OwnerObject {
    uint64_t unk00[71];
    HksObject* destination;
    uint32_t count;
};

void hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_increment(OwnerObject* self);

uint32_t hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_push(OwnerObject* self, const HksObject* obj)
{
    HksObject* destination = self->destination;
    destination->first = obj->first;
    destination->second = obj->second;
    hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_increment(self);
    return self->count - 1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_push

// @f4 0x141a5c380  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:353
namespace ns_hkbInternal_hks_HksDynamicVector_push_ExpDescription {
extern void hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign(uint64_t);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_4(uint64_t);

int hkbInternal_hks_HksDynamicVector_push_ExpDescription(int64_t self)
{
  hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign((uint64_t)(*(uint64_t *)(self + 0x1f8)));
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_4((uint64_t)(self));
  return *(int *)(self + 0x200) + -1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_push_ExpDescription

// @f4 0x141a5c3b0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:353
namespace ns_hkbInternal_hks_HksDynamicVector_push_FunctionGenerationState {
extern void hkbInternal_hks_HksDynamicVector_increment_TypeInfo(void);

int hkbInternal_hks_HksDynamicVector_push_FunctionGenerationState(int64_t self,uint64_t *obj)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(self + 0x98);
  *value1 = *obj;
  value1[1] = obj[1];
  value1[2] = obj[2];
  hkbInternal_hks_HksDynamicVector_increment_TypeInfo();
  return *(int *)(self + 0xa0) + -1;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_push_FunctionGenerationState

// @f4 0x141a5c470  Havok/script/vm/virtualmachine/kernel/CallStack.inl:62
namespace ns_hkbInternal_hks_CallStack_pushRecord {
namespace hkbInternal {

struct lua_State;

namespace hks {

class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;                   // 0x00
        const void* m_returnAddress;    // 0x08
        short m_tailCallDepth;          // 0x10
        short m_numVarargs;             // 0x12
        int m_numExpectedReturns;       // 0x14
    };

private:
    void grow(lua_State* s);
    ActivationRecord& pushRecord(lua_State* s);

    ActivationRecord* m_records;        // 0x00
    ActivationRecord* m_lastrecord;     // 0x08
    ActivationRecord* m_current;        // 0x10
};

// src: PC_PDB_2019 0x141a5c470
CallStack::ActivationRecord& CallStack::pushRecord(lua_State* s)
{
    ActivationRecord* next = m_current + 1;
    if (next == m_lastrecord)
    {
        grow(s);
        next = m_current + 1;
    }
    m_current = next;
    return *next;
}

} }
}   // namespace ns_hkbInternal_hks_CallStack_pushRecord

// @f4 0x141a5c4b0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1195
namespace ns_hkbInternal_hks_GarbageCollector_pushVisitStack {
namespace hkbInternal {

struct lua_State;

namespace hks {

enum AllocTypes { ALLOC_RESUME_STACK = 0x17 };

class MemoryManager
{
public:
    void* allocateNoHeader(size_t size, AllocTypes type);
    void release(void* ptr, size_t size, AllocTypes type);
};

int OutOfMemoryError(lua_State* apState, size_t size);

union ResumeData_Entry
{
    char bytes[32];
};

} // namespace hks

struct lua_State
{
    char pad00[0x10];
    hks::MemoryManager* m_memory;       // 0x10
};

namespace hks {

class GarbageCollector
{
private:
    ResumeData_Entry* pushVisitStack(int numExtraElements);

    char pad00[0x48];
    lua_State* m_mainState;             // 0x48
    char pad50[8];
    MemoryManager* m_memory;            // 0x58
    char pad60[8];
    ResumeData_Entry* m_resumeData;     // 0x68
    int m_resumeSize;                   // 0x70
    int m_resumeCapacity;               // 0x74
};

// src: PC_PDB_2019 0x141a5c4b0
ResumeData_Entry* GarbageCollector::pushVisitStack(int numExtraElements)
{
    int oldSize = m_resumeSize;
    int oldCapacity = m_resumeCapacity;
    m_resumeSize = oldSize + numExtraElements;
    if (m_resumeSize > oldCapacity)
    {
        int newCapacity = m_resumeSize + 8;
        size_t newBytes = (size_t)newCapacity * sizeof(ResumeData_Entry);
        void* newData = m_memory->allocateNoHeader(newBytes, ALLOC_RESUME_STACK);
        while (!newData)
        {
            OutOfMemoryError(m_mainState, newBytes);
            newData = m_memory->allocateNoHeader(newBytes, ALLOC_RESUME_STACK);
        }
        memcpy(newData, m_resumeData, (size_t)oldSize * sizeof(ResumeData_Entry));
        m_mainState->m_memory->release(m_resumeData, (size_t)oldCapacity * sizeof(ResumeData_Entry), ALLOC_RESUME_STACK);
        m_resumeData = (ResumeData_Entry*)newData;
        m_resumeCapacity = newCapacity;
    }
    return m_resumeData + oldSize;
}

} }
}   // namespace ns_hkbInternal_hks_GarbageCollector_pushVisitStack

// @f4 0x141a5c5a0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:554
namespace ns_hkbInternal_hks_Serializer_readInt {
struct Serializer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t* base;
    uint64_t limit;
    uint64_t position;
    uint32_t readInt();
};

void hkbInternal_hks_Serializer_read(Serializer* reader, uint32_t* out, uint32_t size);

uint32_t Serializer::readInt()
{
    uint64_t position = this->position;
    if (position + 4 <= limit) {
        this->position = position + 4;
        return *reinterpret_cast<uint32_t*>(base + position);
    }

    uint32_t ret;
    hkbInternal_hks_Serializer_read(this, &ret, 4);
    return ret;
}
}   // namespace ns_hkbInternal_hks_Serializer_readInt

// @f4 0x141a5c5e0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:568
namespace ns_hkbInternal_hks_Serializer_readKsSize {
// src: PC_PDB_2019 0x141a5c5e0

namespace hkbInternal {
struct lua_State;

namespace hks {

class Serializer {
    lua_State* m_state;
    void* m_reader;
    void* m_writer;
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void read(void* dst, unsigned __int64 size);
    unsigned __int64 readKsSize();
};

unsigned __int64 Serializer::readKsSize() {
    unsigned __int64 ret;
    if (m_bufferPos + sizeof(ret) <= m_bufferSize) {
        unsigned __int64 pos = m_bufferPos;
        m_bufferPos += sizeof(ret);
        ret = *reinterpret_cast<const unsigned __int64*>(m_buffer + pos);
    } else {
        read(&ret, sizeof(ret));
    }
    return ret;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_readKsSize

// @f4 0x141a5c680  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:399
namespace ns_hkbInternal_hks_HksDynamicVector_reset_NamePart {
// hkbInternal::hks::HksDynamicVector<CodeGenerator::NamePart, 4, 2>::reset
// src: PC_PDB_2019 0x141a5c680

namespace hkbInternal {

namespace hks {

enum AllocTypes { ALLOC_DYNAMIC_VECTOR = 0x21 };

class MemoryManager {
public:
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    void* m_pad00[2];             // 00
    hks::MemoryManager* m_memory;  // 10
};

namespace hks {

class CodeGenerator {
public:
    struct NamePart {
        void* m_data[2];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    void reset()
    {
        unsigned int numKept = 0;
        unsigned int i = 0;
        Chunk* chunk = m_first;
        while (chunk) {
            Chunk* current = chunk;
            chunk = chunk->m_next;
            if (i == NUM_SPARE - 1) {
                current->m_next = 0;
                numKept = i + 1;
            } else if (i >= NUM_SPARE) {
                m_L->m_memory->release(current, sizeof(Chunk), ALLOC_DYNAMIC_VECTOR);
            } else {
                ++numKept;
            }
            ++i;
        }
        m_current = &m_inlineChunk;
        m_size = 0;
        m_top = m_current->m_begin;
        m_last = 0;
        m_capacity = numKept * CHUNK_SIZE;
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::NamePart ElementType;
typedef HksDynamicVector<ElementType, 4, 2> VectorType;

template void VectorType::reset();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_reset_NamePart

// @f4 0x141a5c740  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:399
namespace ns_hkbInternal_hks_HksDynamicVector_reset_FunctionGenerationState {
struct lua_State
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Node
{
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
    Node* next;
};

struct Inner
{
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
};

struct Object
{
    lua_State* unk00;
    Inner unk08;
    Node* listHead;
    void* unk88;
    void* unk90;
    void* unk98;
    uint32_t unkA0;
    uint32_t unkA4;
};

void hkbInternal_hks_MemoryManager_release(void* owner, Node* node, uint32_t first, uint32_t second);

void hkbInternal_hks_HksDynamicVector_reset(Object* object)
{
    Node* node = object->listHead;
    uint32_t count = 0;
    uint32_t index = 0;

    while (node != 0) {
        Node* current = node;
        node = node->next;
        if (index == 1) {
            current->next = 0;
            count = index + 1;
        } else if (index >= 2) {
            hkbInternal_hks_MemoryManager_release(object->unk00->unk10, current, 0x78, 0x21);
        } else {
            ++count;
        }
        ++index;
    }

    Inner* inner = &object->unk08;
    object->unk88 = inner;
    object->unkA0 = 0;
    object->unk98 = inner->unk60;
    object->unkA4 = count * 4;
    object->unk90 = 0;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_reset_FunctionGenerationState

// @f4 0x141a5c820  Havok/script/vm/virtualmachine/vm-core.inl:43
namespace ns_hkbInternal_hks_runProtected {
// src: PC_PDB_2019 0x141a5c820
namespace hkbInternal {

struct hksInstruction;

namespace hks {
struct CallSite
{
    jmp_buf m_jumpBuffer;
    CallSite* m_prev;
};
}

struct lua_State
{
    char pad[0x90];
    hks::CallSite* m_callsite;   // +0x90
    char pad98[0x2c];
    int m_errorStatus;           // +0xc4
};

namespace hks {

int runProtected(lua_State* s, void (*f)(lua_State*, void*, int, const hksInstruction*), void* arg, int numResults)
{
    CallSite callsite;
    callsite.m_prev = s->m_callsite;
    s->m_callsite = &callsite;
    int status = setjmp(callsite.m_jumpBuffer);
    if (status == 0)
        f(s, arg, numResults, 0);
    else
        s->m_errorStatus = 0;
    s->m_callsite = s->m_callsite->m_prev;
    return status;
}

}
}
}   // namespace ns_hkbInternal_hks_runProtected

// @f4 0x141a5ca60  Havok/script/vm/virtualmachine/hksstruct.h:472
namespace ns_hkbInternal_hks_StructInst_setHksObject {
struct HksObject
{
    uint8_t unk00[8];
    uint64_t value;
};

struct StructSlot
{
    uint8_t unk00[0x11];
    uint8_t index;
};


struct lua_State
{
    uint8_t unk00[0x10];
    uint8_t* inner;
};

void hkbInternal_hks_GarbageCollector_writeBarrier(void* target, void* self, void* source);

void hkbInternal_hks_StructInst_setHksObject(void* self, lua_State* s, StructSlot* slot, HksObject* obj)
{
    uint8_t index = slot->index;
    uint8_t low = index & 7;
    uint64_t high = index & 0xFFFFFFFFFFFFFFF8;
    uint8_t tag = *(uint8_t*)obj & 0xF;
    *(uint8_t*)((uint8_t*)self + low + high * 8 + 0x10) = tag;

    uint8_t index2 = slot->index;
    *(uint64_t*)((uint8_t*)self + index2 * 8 + 0x10) = obj->value;

    uint8_t* inner = s->inner + 0x58;
    if (*(uint32_t*)(inner + 0x60) == 1)
        hkbInternal_hks_GarbageCollector_writeBarrier(inner, self, obj);
}
}   // namespace ns_hkbInternal_hks_StructInst_setHksObject

// @f4 0x141a5caf0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:234
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_setLexer {
// src: PC_PDB_2019 0x141a5caf0
namespace hkbInternal { namespace hks { class CompilerLexer; } }
namespace hkbInternal {
namespace hks {
class SimpleCompilerState {
public:
    virtual void setLexer(class hkbInternal::hks::CompilerLexer *);
};
}
}

void hkbInternal::hks::SimpleCompilerState::setLexer(class hkbInternal::hks::CompilerLexer * lexer)
{
    *reinterpret_cast<class hkbInternal::hks::CompilerLexer **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10) = lexer;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_setLexer

// @f4 0x141a5cb00  Havok/script/vm/virtualmachine/compiler/CompilerStateInterface.h:61
namespace ns_hkbInternal_hks_SimpleCompilerState_setLexer {
struct SimpleCompilerState
{
    char pad[16];
    __int64 m_lexer;
    void hkbInternal_hks_SimpleCompilerState_setLexer(__int64 v);
};

void SimpleCompilerState::hkbInternal_hks_SimpleCompilerState_setLexer(__int64 lexer)
{
    m_lexer = lexer;
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_setLexer

// @f4 0x141a5cb10  Havok/script/vm/virtualmachine/memory/memorychunk.h:163
namespace ns_hkbInternal_hks_ChunkList_setList {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
namespace hks {

struct ChunkHeader
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

class ChunkList
{
public:
    ChunkHeader m_head;
};

}
}

void hkbInternal_hks_ChunkList_setList(hkbInternal::hks::ChunkList* object, hkbInternal::hks::ChunkList& other)
{
    object->m_head.unknown008 = other.m_head.unknown008;
    other.m_head.unknown008 = 0;
}
}   // namespace ns_hkbInternal_hks_ChunkList_setList

// @f4 0x141a5cb30  Havok/script/vm/virtualmachine/memory/MemoryManager.h:82
namespace ns_hkbInternal_hks_MemoryManager_setNewAllocations {
// src: PC_PDB_2019 0x141a5cb30  void hkbInternal::hks::MemoryManager::setNewAllocations(hkbInternal::hks::MemoryManager::ChunkColor color)
struct hkbInternal_hks_MemoryManager_setNewAllocations
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    void set(int v);
};

void hkbInternal_hks_MemoryManager_setNewAllocations::set(int color)
{
    value = color;
}
}   // namespace ns_hkbInternal_hks_MemoryManager_setNewAllocations

// @f4 0x141a5cb40  Havok/script/vm/debugger/Breakpoint.h:187
namespace ns_hkbInternal_hks_Breakpoint_setNext {
struct Breakpoint;

struct Breakpoint
{
    uint8_t pad0[0x400];
    void* m_next; // +0x400
    void setNext(void* apArg2);
};


void Breakpoint::setNext(void* next)
{
    m_next = next;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_setNext

// @f4 0x141a5cb50  Havok/script/vm/virtualmachine/memory/memorychunk.h:99
namespace ns_hkbInternal_hks_ChunkHeader_setNext {
// src: PC_PDB_2019 0x141a5cb50
namespace hkbInternal {
namespace hks {
class ChunkHeader {
public:
    void setNext(class hkbInternal::hks::ChunkHeader *);
};
}
}

void hkbInternal::hks::ChunkHeader::setNext(class hkbInternal::hks::ChunkHeader * next)
{
    *reinterpret_cast<class hkbInternal::hks::ChunkHeader **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = next;
}
}   // namespace ns_hkbInternal_hks_ChunkHeader_setNext

// @f4 0x141a5cb60  Havok/script/vm/debugger/Breakpoint.h:202
namespace ns_hkbInternal_hks_Breakpoint_setNextInChain {
struct Breakpoint;

struct Breakpoint
{
    uint8_t pad0[0x408];
    void* m_nextInChain; // +0x408
    void setNextInChain(void* apArg2);
};


void Breakpoint::setNextInChain(void* bp)
{
    m_nextInChain = bp;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_setNextInChain

// @f4 0x141a5cb70  Havok/script/vm/virtualmachine/kstable/table.h:414
namespace ns_hkbInternal_hks_HashTable_setNextIterNode {
struct HashTable
{
    uint8_t unk00[0x1c];
    uint32_t count;
    void* data;
    void setNextIterNode(void* pos, void* value);
};

void HashTable::setNextIterNode(void* node, void* nextNode)
{
    char* data = (char*)this->data;
    int64_t byteDiff = (char*)node - data;
    int64_t index = byteDiff >> 5;
    index += (int64_t)(count + 1);
    char* dest = data - (index * 8);
    *(void**)(dest - 8) = nextNode;
}
}   // namespace ns_hkbInternal_hks_HashTable_setNextIterNode

// @f4 0x141a5cb90  Havok/script/vm/virtualmachine/kstable/table.h:378
namespace ns_hkbInternal_hks_HashTable_setNextNodeInChain {
namespace hkbInternal { namespace hks {

struct HashTable
{
    struct Node
    {
        int m_unused;
    };
    void setNextNodeInChain(const Node* node, Node* next);
};

void HashTable::setNextNodeInChain(const Node* node, Node* nextNode)
{
    char* base = *(char**)(this + 0x20);
    __int64 index = ((__int64)(const char*)node - (__int64)base) >> 5;
    char* slot = base - (index * 8 + 8);
    *(Node**)slot = nextNode;
}

} }
}   // namespace ns_hkbInternal_hks_HashTable_setNextNodeInChain

// @f4 0x141a5cbb0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h:506
namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setNumericValue {
namespace hkbInternal {
namespace hks {
namespace CodeGenerator {

class ExpDescription {
public:
    int m_kind;       // ExpressionKind at offset 0
    int unk04;        // padding to align m_data at offset 8
    float m_number;   // unnamed m_data union at offset 8
    void setNumericValue(float number);
};

} // namespace CodeGenerator
} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5cbb0
void hkbInternal::hks::CodeGenerator::ExpDescription::setNumericValue(float number)
{
    m_number = number;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setNumericValue

// @f4 0x141a5cbc0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:239
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_setOwner {
namespace hkbInternal { namespace hks {
class Preprocessor { public:
 class PreprocessorStateProxy { public:
  unsigned __int64 baseState[4]; Preprocessor* m_owner;
  void setOwner(Preprocessor* owner);
 };
};
// src: PC_PDB_2019 0x141a5cbc0
void Preprocessor::PreprocessorStateProxy::setOwner(Preprocessor* owner) { m_owner = owner; }
} }
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_setOwner

// @f4 0x141a5cbd0  Havok/script/vm/virtualmachine/memory/GarbageCollector.h:639
namespace ns_hkbInternal_hks_GarbageCollector_setPause {
struct GarbageCollector;

struct GarbageCollector
{
    uint8_t pad0[0x110];
    int m110; // +0x110
    int setPause(int apArg2);
};


int GarbageCollector::setPause(int pause)
{
    int value = m110;
    m110 = pause;
    return value;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_setPause

// @f4 0x141a5cbe0  Havok/script/vm/virtualmachine/kstable/table.h:428
namespace ns_hkbInternal_hks_HashTable_setPrevIterNode {
struct HashTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t count;
    uint64_t* data;
    void setPrevIterNode(uint64_t index, uint64_t value);
};

void HashTable::setPrevIterNode(uint64_t node, uint64_t nextNode)
{
    uint64_t* data = this->data;
    int64_t delta = (int64_t)(node - (uint64_t)data) >> 5;
    uint64_t offset = (uint64_t)(count * 2 + 2) + (uint64_t)delta;
    data[-(int64_t)offset - 1] = nextNode;
}
}   // namespace ns_hkbInternal_hks_HashTable_setPrevIterNode

// @f4 0x141a5cc10  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h:511
namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setProto {
struct ExpDescription
{
    char pad[16];
    __int64 m_data_d_m_proto;
    void setProto(__int64 v);
};

void ExpDescription::setProto(__int64 proto)
{
    m_data_d_m_proto = proto;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setProto

// @f4 0x141a5cc20  Havok/script/vm/virtualmachine/hksstruct.h:135
namespace ns_hkbInternal_hks_StructSlot_setProtoIndex {
// src: PC_PDB_2019 0x141a5cc20
namespace hkbInternal {
namespace hks {
class StructSlot {
public:
    void setProtoIndex(unsigned short);
};
}
}

void hkbInternal::hks::StructSlot::setProtoIndex(unsigned short newIndex)
{
    *reinterpret_cast<unsigned short*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = newIndex;
}
}   // namespace ns_hkbInternal_hks_StructSlot_setProtoIndex

// @f4 0x141a5cc30  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h:58
namespace ns_hkbInternal_hks_CodeGenerator_setStateInterface {
struct CodeGenerator;

struct CodeGenerator
{
    uint8_t pad0[0x20];
    void* m_stateInterface; // +0x20
};


void* hkbInternal_hks_CodeGenerator_setStateInterface(CodeGenerator* apArg1, void* newInterface)
{
    void* value = apArg1->m_stateInterface;
    apArg1->m_stateInterface = newInterface;
    return value;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_setStateInterface

// @f4 0x141a5cc40  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h:521
namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setStructIndex {
struct HksObject
{
    uint64_t first;
    uint64_t second;
};

struct ExpDescription
{
    uint8_t unknown000[0x18];
    uint64_t first;
    uint64_t m_data_d_m_structIndex_v;
    void setStructIndex(const HksObject* source);
};

void ExpDescription::setStructIndex(const HksObject* obj)
{
    first = obj->first;
    m_data_d_m_structIndex_v = obj->second;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_setStructIndex

// @f4 0x141a5cc50  Havok/script/vm/virtualmachine/kstable/table.h:107
namespace ns_hkbInternal_hks_HashTable_Node_setValue {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {

struct HksObject
{
    uint64_t unknown000;
    uint64_t unknown008;
};

namespace hks {

class HashTable
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };
};

}

}

void hkbInternal_hks_HashTable_Node_setValue(hkbInternal::hks::HashTable::Node* object, const hkbInternal::HksObject reg)
{
    object->m_value.unknown000 = reg.unknown000;
    object->m_value.unknown008 = reg.unknown008;
}
}   // namespace ns_hkbInternal_hks_HashTable_Node_setValue

// @f4 0x141a5cc60  Havok/script/vm/virtualmachine/hksstruct.h:443
struct SlotTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t slots[1];
};

struct SlotIndex
{
    uint8_t unk00[0x11];
    uint8_t index;
};

void hkbInternal_hks_StructInst_setValue(SlotTable* table, SlotIndex* key, uint64_t value)
{
    table->slots[key->index] = value;
}

// @f4 0x141a5cc70  Havok/script/vm/virtualmachine/kstable/table.h:112
namespace ns_hkbInternal_hks_HashTable_Node_setValueObject {
// addr: 0x141a5cc70
// src: REASONED: copies the 16-byte pair a neighbour stores at +0x10; the address is
// unnamed in the symbol map.

struct HksObject
{
    const void* pFirst;
    const void* pSecond;
};

struct Node
{
    unsigned char m_reserved00[0x10];
    HksObject m_value;
    void setValueObject(const HksObject& v);
};

void Node::setValueObject(const HksObject& o)
{
    HksObject tmp = o;
    m_value = tmp;
}
}   // namespace ns_hkbInternal_hks_HashTable_Node_setValueObject

// @f4 0x141a5cc80  Havok/script/vm/virtualmachine/hksstruct.h:448
namespace ns_hkbInternal_hks_StructInst_setValuePosOffset {
// An object holding a table of pointers at offset 0x10.
class StructInst {
public:
    void hkbInternal_hks_StructInst_setValuePosOffset(unsigned int index, void* value);

    uint8_t unk00[0x10];
    void* entries[1];   // 10
};

// Stores the pointer in the given slot of the table.
void StructInst::hkbInternal_hks_StructInst_setValuePosOffset(unsigned int offset, void* value)
{
    entries[offset] = value;
}
}   // namespace ns_hkbInternal_hks_StructInst_setValuePosOffset

// @f4 0x141a5cc90  Havok/script/vm/virtualmachine/hksstruct.h:438
namespace ns_hkbInternal_hks_StructInst_setValueType {
struct StructSlot {
    void* m_name;                       // +0x00
    unsigned short m_protoIndex;        // +0x08
    unsigned char m_type;               // +0x0A
    int m_specialSlot;                  // +0x0C
    unsigned char m_slotIndex;          // +0x10
    unsigned char m_slotPosIndex;       // +0x11
};

struct StructInst {
    void* unk00;                        // +0x00
    void* unk08;                        // +0x08
    unsigned char m_slotStorage[128];   // +0x10
    void setValueType(StructSlot const* slot, int type);
};

// src: PC_PDB_2019 0x141a5cc90
void StructInst::setValueType(StructSlot const* slot, int type)
{
    unsigned int pos = slot->m_slotPosIndex;
    unsigned long long low = pos & 7;
    unsigned long long high = pos & 0xfffffffffffffff8ULL;
    m_slotStorage[high * 8 + low] = (unsigned char)type;
}
}   // namespace ns_hkbInternal_hks_StructInst_setValueType

// @f4 0x141a5ccb0  Havok/script/vm/virtualmachine/hksstruct.h:421
namespace ns_hkbInternal_hks_StructInst_setValueTypePosOffset {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    enum HksObjectType
    {
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint8_t unknown000[0x10];
        };

        struct HksValue
        {
            uint8_t unknown000[8];
        };

        struct StructInst
        {
            ChunkHeader header;
            HksValue unknown010[2];
        };
    }
}

void hkbInternal_hks_StructInst_setValueTypePosOffset(hkbInternal::hks::StructInst* object, uint32_t offset, hkbInternal::HksObjectType type)
{
    uint64_t slot = offset & 7;
    uint64_t index = (uint64_t)offset & 0xfffffffffffffff8ULL;
    object->unknown010[index].unknown000[slot] = (uint8_t)type;
}
}   // namespace ns_hkbInternal_hks_StructInst_setValueTypePosOffset

// @f4 0x141a5ccd0  Havok/script/vm/virtualmachine/memory/memorychunk.h:54
namespace ns_hkbInternal_hks_GenericChunkHeader_setWhite {
struct GenericChunkHeader { unsigned __int64 f; void hkbInternal_hks_GenericChunkHeader_setWhite(); };
void GenericChunkHeader::hkbInternal_hks_GenericChunkHeader_setWhite() { f &= ~1ull; }
}   // namespace ns_hkbInternal_hks_GenericChunkHeader_setWhite

// @f4 0x141a5cce0  Havok/script/vm/virtualmachine/Metatable.h:272
namespace ns_hkbInternal_hks_settable_event {
namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
struct HashTable;
struct StructInst;
}

union HksValue
{
    hks::HashTable* table;
    hks::StructInst* instance;
    uint64_t bits;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void* nodes;
    uint32_t nodeCount;
    uint32_t nodeCapacity;
    HashTable* m_meta;

    void tableInsert(lua_State* state, const HksObject* key, const HksObject* value);
};

struct StructInst
{
    void* type;
    void* values;
    uint64_t fieldState;
    uint64_t objectState;
    HashTable* m_flags;

    void insert(lua_State* state, const HksObject* key, const HksObject* value);
};

enum HksType
{
    HKS_TYPE_TABLE = 5,
    HKS_TYPE_STRUCT = 12
};

inline unsigned int getType(HksObject object)
{
    return object.t & 0xf;
}

inline HashTable* getTable(HksObject object)
{
    return object.v.table;
}

inline StructInst* getStruct(HksObject object)
{
    return object.v.instance;
}

void settable_event_outofline(lua_State* s, HksObject table, const HksObject* key,
                             const HksObject* value, const hksInstruction* PC, unsigned int counter);

// src: PC_PDB_2019 0x141a5cce0
void settable_event(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (getType(table) == HKS_TYPE_TABLE) {
        HashTable* hash = getTable(table);
        if (hash->m_meta == 0)
            return hash->tableInsert(s, key, value);
    } else if (getType(table) == HKS_TYPE_STRUCT) {
        StructInst* instance = getStruct(table);
        if (instance->m_flags == 0)
            return instance->insert(s, key, value);
    }
    settable_event_outofline(s, table, key, value, PC, counter);
}

}}
}   // namespace ns_hkbInternal_hks_settable_event

// @f4 0x141a5cd70  Havok/script/vm/virtualmachine/Metatable.h:332
namespace ns_hkbInternal_hks_settable_event_number {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?settable_event_number@hks@hkbInternal@@YAXPEAUlua_State@2@UHksObject@2@MPEBU42@PEBUhksInstruction@2@I@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct hksInstruction
	{
		unsigned int code;
	};
}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		void insertNumber(hkbInternal::lua_State * s, float key, hkbInternal::HksObject const * value);
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		hkbInternal::hks::HashTable * ensureBackTableForNumberInsert(hkbInternal::lua_State * s, unsigned int arraySize, unsigned int hashSize, float key);
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	struct Metatable
	{
	};
}}
namespace hkbInternal { namespace hks {
	void settable_event_number(hkbInternal::lua_State * s, hkbInternal::HksObject table, float key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
namespace hkbInternal { namespace hks {
	void settable_event_outofline_number(hkbInternal::lua_State * s, hkbInternal::HksObject table, float key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
namespace hkbInternal { namespace hks {
inline unsigned hksTypeOf(HksObject o) { return o.t & 0xf; }
inline HashTable* hksTableOf(HksObject o) { return o.v.table; }
inline StructInst* hksStructOf(HksObject o) { return o.v.tstruct; }
void settable_event_number(lua_State* s, HksObject table, float key, const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (hksTypeOf(table) == 5)
    {
        HashTable* t = hksTableOf(table);
        if (t->m_meta == 0)
        {
            t->insertNumber(s, key, value);
            return;
        }
    }
    else if (hksTypeOf(table) == 12)
    {
        StructInst* st = hksStructOf(table);
        if (st->m_slotStorage[2].ptr == 0)
        {
            HashTable* back = st->ensureBackTableForNumberInsert(s, 0, 0, key);
            back->insertNumber(s, key, value);
            return;
        }
    }
    settable_event_outofline_number(s, table, key, value, PC, counter);
}
}}
}   // namespace ns_hkbInternal_hks_settable_event_number

// @f4 0x141a5ce60  Havok/script/vm/virtualmachine/Metatable.h:302
namespace ns_hkbInternal_hks_settable_event_string {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
struct HashTable;
struct StructInst;
}

union HksValue
{
    hks::HashTable* table;
    hks::StructInst* instance;
    uint64_t bits;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void* nodes;
    uint32_t nodeCount;
    uint32_t nodeCapacity;
    HashTable* m_meta;
};

struct StructInst
{
    void* type;
    void* values;
    uint64_t fieldState;
    uint64_t objectState;
    HashTable* m_flags;
};

enum HksType
{
    HKS_TYPE_TABLE = 5,
    HKS_TYPE_STRUCT = 12
};

inline unsigned int getType(HksObject object)
{
    return object.t & 0xf;
}

inline HashTable* getTable(HksObject object)
{
    return object.v.table;
}

inline StructInst* getStruct(HksObject object)
{
    return object.v.instance;
}

void hkbInternal_hks_HashTable_insertString(HashTable* hash, lua_State* state, const HksObject* key, const HksObject* value);
void hkbInternal_hks_StructInst_insertString(StructInst* instance, lua_State* state, const HksObject* key, const HksObject* value);
void settable_event_outofline_string(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter);

// src: PC_PDB_2019 0x141a5ce60
void settable_event(lua_State* s, HksObject table, const HksObject* key,
                   const HksObject* value, const hksInstruction* PC, unsigned int counter)
{
    if (getType(table) == HKS_TYPE_TABLE) {
        HashTable* hash = getTable(table);
        if (hash->m_meta == 0)
            return hkbInternal_hks_HashTable_insertString(hash, s, key, value);
    } else if (getType(table) == HKS_TYPE_STRUCT) {
        StructInst* instance = getStruct(table);
        if (instance->m_flags == 0)
            return hkbInternal_hks_StructInst_insertString(instance, s, key, value);
    }
    settable_event_outofline_string(s, table, key, value, PC, counter);
}

}}
}   // namespace ns_hkbInternal_hks_settable_event_string

// @f4 0x141a5cf10  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:224
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_hkbScriptInternal {
typedef uint64_t (*Callback0R)(void);
extern void hkbInternal_hks_SimpleCompilerState_signalError_CompilerToken(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_hkbScriptInternal(int64_t *self,uint64_t message)
{
  uint64_t value1;

  value1 = ((Callback0R)(*(uint64_t *)(*self + 0x38)))();
  hkbInternal_hks_SimpleCompilerState_signalError_CompilerToken((uint64_t)(self), (uint64_t)(message), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_hkbScriptInternal

// @f4 0x141a5cf40  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:219
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_CompilerToken {
void hkbInternal_hks_SimpleCompilerState_signalError_CompilerToken();

void hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_CompilerToken(void)
{
    hkbInternal_hks_SimpleCompilerState_signalError_CompilerToken();
    return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_signalError_CompilerToken

// @f4 0x141a5cf50  VC/math.h:539
namespace ns_sinh {
void sinhf_2();

void sinh(void)
{
    sinhf_2();
    return;
}
}   // namespace ns_sinh

// @f4 0x141a5cf60  Havok/script/vm/virtualmachine/State.h:83
namespace ns_hkbInternal_hks_ApiStack_size {
struct ApiStack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int64_t size();
};

int64_t ApiStack::size()
{
    return (int64_t)(unk10 - unk18) >> 4;
}
}   // namespace ns_hkbInternal_hks_ApiStack_size

// @f4 0x141a5cf70  Havok/script/vm/virtualmachine/kernel/Method.h:108
namespace ns_hkbInternal_hks_Method_sizeofDebugInfo {
namespace hkbInternal { namespace hks {

struct Method
{
    struct DebugInfo
    {
        int m_first;
        int m_field8;
        int m_fieldC;
        int m_field10;
        int m_field14;
        int m_field18;
        int m_field1C;
        int m_field20;
        int m_field24;
        int m_field28;
        int m_field2C;
        int m_field30;
        int m_field34;
        int m_field38;
        int m_field3C;
    };
    static unsigned __int64 sizeofDebugInfo(const DebugInfo* info);
};

unsigned __int64 Method::sizeofDebugInfo(const DebugInfo* d)
{
    unsigned __int64 a = (unsigned int)d->m_fieldC;
    unsigned __int64 b = (unsigned int)d->m_field1C;
    unsigned __int64 c = (unsigned int)d->m_field3C;
    return (a + 2 * (b + 2 * c) + 0x12) * 4;
}

} }
}   // namespace ns_hkbInternal_hks_Method_sizeofDebugInfo

// @f4 0x141a5cf90  Havok/script/vm/virtualmachine/hksstruct.h:84
namespace ns_hkbInternal_hks_StructUtil_slotIndexToPosIndex {
// addr: 0x141a5cf90
// src: reasoned name
int64_t hkbInternal_hks_StructUtil_slotIndexToPosIndex(uint32_t index)
{
    uint64_t r8 = index;
    uint64_t rcx = index;
    uint64_t rdx;
    _umul128(r8, 0x2492492492492493ull, &rdx);
    rcx -= rdx;
    rcx >>= 1;
    rcx += rdx;
    rcx >>= 2;
    uint64_t rax = rcx * 7;
    r8 -= rax;
    rax = (rcx << 3) + 1;
    return rax + r8;
}
}   // namespace ns_hkbInternal_hks_StructUtil_slotIndexToPosIndex

// @f4 0x141a5cfd0  Havok/script/vm/virtualmachine/State.h:429
namespace ns_hkbInternal_hks_stateCheckStack {
struct lua_State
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
    uint64_t data;
    uint64_t unk50;
    uint64_t end;
};

bool hkbInternal_hks_stateCheckStack(lua_State* s, int extra)
{
    uint64_t address = (uint64_t)(int64_t)extra * 16 + s->data;
    return address > s->end;
}
}   // namespace ns_hkbInternal_hks_stateCheckStack

// @f4 0x141a5cff0  Havok/script/vm/virtualmachine/State.h:442
namespace ns_hkbInternal_hks_stateCheckStackPtr {
struct lua_State;

struct lua_State
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};


bool hkbInternal_hks_stateCheckStackPtr(lua_State* s, void* newptr)
{
    return (newptr > s->m58);
}
}   // namespace ns_hkbInternal_hks_stateCheckStackPtr

// @f4 0x141a5d000  Havok/script/vm/virtualmachine/vm-aux.cpp:1004
namespace ns_hkbInternal_stateGetStackPosition {
struct lua_State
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
    uint64_t end;
    uint64_t begin;
};

int hkbInternal_stateGetStackPosition(lua_State* state, int n)
{
    if ((uint32_t)(n + 0x270f) <= 0x270f)
    {
        int64_t count = (int64_t)(state->end - state->begin) >> 4;
        return (int)count + 1 + n;
    }
    return n;
}
}   // namespace ns_hkbInternal_stateGetStackPosition

// @f4 0x141a5d030  Havok/script/vm/virtualmachine/State.h:346
namespace ns_hkbInternal_hks_stateIsMain {
struct lua_State;
struct HksGlobal;

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
};

struct HksGlobal
{
    uint8_t pad0[0x200];
    void* m_root; // +0x200
};


bool hkbInternal_hks_stateIsMain(lua_State* s)
{
    return (s->m10->m_root == s);
}
}   // namespace ns_hkbInternal_hks_stateIsMain

// @f4 0x141a5d040  Havok/script/vm/virtualmachine/vm-core.inl:25
namespace ns_hkbInternal_hks_statePopCallsite {
struct lua_State;
struct CallSite;

struct lua_State
{
    uint8_t pad0[0x90];
    CallSite* m90; // +0x90
};

struct CallSite
{
    uint8_t pad0[0x100];
    void* m_prev; // +0x100
};


void* hkbInternal_hks_statePopCallsite(lua_State* s)
{
    void* value = s->m90;
    s->m90 = (CallSite*)s->m90->m_prev;
    return value;
}
}   // namespace ns_hkbInternal_hks_statePopCallsite

// @f4 0x141a5d060  Havok/script/vm/virtualmachine/vm-core.inl:13
namespace ns_hkbInternal_hks_statePushCallsite {
void hkbInternal_hks_statePushCallsite(int64_t s,int64_t callsite)
{
  *(uint64_t *)(callsite + 0x100) = *(uint64_t *)(s + 0x90);
  *(int64_t *)(s + 0x90) = callsite;
  return;
}
}   // namespace ns_hkbInternal_hks_statePushCallsite

// @f4 0x141a5d080  Havok/script/vm/virtualmachine/memory/GarbageCollector.h:619
namespace ns_hkbInternal_hks_GarbageCollector_stop {
struct GarbageCollector;

struct GarbageCollector
{
    uint8_t pad0[0x118];
    unsigned char m118; // +0x118
    void stop();
};


void GarbageCollector::stop()
{
    m118 = 1;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_stop

// @f4 0x141a5d090  Havok/script/vm/virtualmachine/string/InternString.h:309
namespace ns_hkbInternal_hks_stringHash {
namespace hkbInternal {
namespace hks {

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

// Computes the Havok Script lookup3-based string hash over up to 31 bytes.
// src: PC_PDB_2019 0x141a5d090
uint32_t stringHash(const char* key, size_t length) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(length);
    size_t n = (length < 31) ? length : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(key)[0];
        b += reinterpret_cast<const uint32_t*>(key)[1];
        c += reinterpret_cast<const uint32_t*>(key)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        key += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(key)[0];
        b += reinterpret_cast<const uint32_t*>(key)[1];
        c += reinterpret_cast<const uint32_t*>(key)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        key += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(key);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(key);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_stringHash

// @f4 0x141a5d300  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:309
namespace ns_hkbInternal_hks_Visitor_target_StructProto {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_StructProto();
};

void Visitor::hkbInternal_hks_Visitor_target_StructProto()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_StructProto

// @f4 0x141a5d310  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:296
namespace ns_hkbInternal_hks_Visitor_target_ResumeData_Entry {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_ResumeData_Entry();
};

void Visitor::hkbInternal_hks_Visitor_target_ResumeData_Entry()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_ResumeData_Entry

// @f4 0x141a5d320  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:290
namespace ns_hkbInternal_hks_Visitor_target_hksInstruction {
// src: PC_PDB_2019 0x141a5d320
// hkbInternal::hks::Visitor::target(Method::Array<Method*>&)
// Virtual slot 59: the default visitor callback does nothing.

namespace hkbInternal {
namespace hks {

struct Method
{
    template <class T>
    struct Array;
};

class Visitor
{
protected:
    virtual void target(Method::Array<Method*>&);
};

void Visitor::target(Method::Array<Method*>&)
{
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_target_hksInstruction

// @f4 0x141a5d330  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:303
namespace ns_hkbInternal_hks_Visitor_target_uint {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_uint();
};

void Visitor::hkbInternal_hks_Visitor_target_uint()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_uint

// @f4 0x141a5d340  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:292
namespace ns_hkbInternal_hks_Visitor_target_Method_Array {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_Method_Array();
};

void Visitor::hkbInternal_hks_Visitor_target_Method_Array()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_Method_Array

// @f4 0x141a5d350  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:304
namespace ns_hkbInternal_hks_Visitor_target_Array_InternString {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_InternString();
};

void Visitor::hkbInternal_hks_Visitor_target_InternString()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_Array_InternString

// @f4 0x141a5d360  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:291
namespace ns_hkbInternal_hks_Visitor_target_Array_HksObject {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_HksObject();
};

void Visitor::hkbInternal_hks_Visitor_target_HksObject()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_Array_HksObject

// @f4 0x141a5d370  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:305
namespace ns_hkbInternal_hks_Visitor_target_Array_LocalInfo {
class Visitor { public: virtual void hkbInternal_hks_Visitor_target_LocalInfo(); };

// src: PC_PDB_2019 0x141a5d370
void Visitor::hkbInternal_hks_Visitor_target_LocalInfo() {}
}   // namespace ns_hkbInternal_hks_Visitor_target_Array_LocalInfo

// @f4 0x141a5d380  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:294
namespace ns_hkbInternal_hks_Visitor_target_ActivationRecord {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_ActivationRecord();
};

void Visitor::hkbInternal_hks_Visitor_target_ActivationRecord()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_ActivationRecord

// @f4 0x141a5d390  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:286
namespace ns_hkbInternal_hks_Visitor_target_ApiStack {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ApiStack), a struct
struct ApiStack {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(ApiStack& obj);
};

}
}

// The base visitor ignores this node kind.
// src: PC_PDB_2019 0x141a5d390
void hkbInternal::hks::Visitor::target(ApiStack& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_ApiStack

// @f4 0x141a5d3a0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:274
namespace ns_hkbInternal_hks_Visitor_target_GreyStack {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method), a struct
struct Method {
    struct LocalInfo {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(Method::LocalInfo& obj);
};

}
}

// The base visitor ignores local info.
// src: PC_PDB_2019 0x141a5d3a0
void hkbInternal::hks::Visitor::target(Method::LocalInfo& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_GreyStack

// @f4 0x141a5d3b0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:287
namespace ns_hkbInternal_hks_Visitor_target_HksObject {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::HksObject), 16 bytes
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(HksObject& obj);
};

}
}

// The base visitor ignores objects.
// src: PC_PDB_2019 0x141a5d3b0
void hkbInternal::hks::Visitor::target(hkbInternal::HksObject& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_HksObject

// @f4 0x141a5d3c0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:306
namespace ns_hkbInternal_hks_Visitor_target_Method_LocalInfo {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ProtoList), a struct
struct ProtoList {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(ProtoList& obj);
};

}
}

// The base visitor ignores prototype lists.
// src: PC_PDB_2019 0x141a5d3c0
void hkbInternal::hks::Visitor::target(ProtoList& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_Method_LocalInfo

// @f4 0x141a5d3d0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:289
namespace ns_hkbInternal_hks_Visitor_target_MethodCache {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::HksClosure), a struct
struct HksClosure {
    struct MethodCache {
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(HksClosure::MethodCache& obj);
};

}
}

// The base visitor ignores closure method caches.
// src: PC_PDB_2019 0x141a5d3d0
void hkbInternal::hks::Visitor::target(HksClosure::MethodCache& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_MethodCache

// @f4 0x141a5d3e0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:310
namespace ns_hkbInternal_hks_Visitor_target_ProtoList {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::ResumeData_Closure), a struct
struct ResumeData_Closure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(ResumeData_Closure& obj);
};

}
}

// The base visitor ignores resume-data closures.
// src: PC_PDB_2019 0x141a5d3e0
void hkbInternal::hks::Visitor::target(ResumeData_Closure& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_ProtoList

// @f4 0x141a5d3f0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:300
namespace ns_hkbInternal_hks_Visitor_target_ResumeData_CClosure {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_ResumeData_CClosure();
};

void Visitor::hkbInternal_hks_Visitor_target_ResumeData_CClosure()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_ResumeData_CClosure

// @f4 0x141a5d400  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:299
namespace ns_hkbInternal_hks_Visitor_target_ResumeData_Closure {
// src: PC_PDB_2019 0x141a5d400
// hkbInternal::hks::Visitor, virtual function slot 50.

namespace hkbInternal {

struct lua_State;

namespace hks {

struct ResumeData_Header {
    uint64_t data;
};
struct HashTable;

struct ResumeData_Table {
    ResumeData_Header h;       // +0
    HashTable* m_table;        // +8
    unsigned int m_arrayIndex; // +16
    unsigned int m_hashIndex;  // +20
    int m_weakness;            // +24
};

class Visitor {
public:
    struct Node;
    virtual ~Visitor() {}
protected:
    virtual void target(ResumeData_Table&);
    Node* visited;    // +8
    lua_State* m_state; // +16
};

void Visitor::target(ResumeData_Table&) {
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_target_ResumeData_Closure

// @f4 0x141a5d410  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:297
namespace ns_hkbInternal_hks_Visitor_target_ResumeData_State {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_ResumeData_State();
};

void Visitor::hkbInternal_hks_Visitor_target_ResumeData_State()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_ResumeData_State

// @f4 0x141a5d420  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:298
namespace ns_hkbInternal_hks_Visitor_target_ResumeData_Table {
namespace hkbInternal {
namespace hks {

struct GarbageCollector {
    struct ResumeStack;
};

class Visitor {
public:
    virtual void target(GarbageCollector::ResumeStack&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5d420
void hkbInternal::hks::Visitor::target(GarbageCollector::ResumeStack&) {}
}   // namespace ns_hkbInternal_hks_Visitor_target_ResumeData_Table

// @f4 0x141a5d430  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:301
namespace ns_hkbInternal_hks_Visitor_target_ResumeData_Userdata {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_ResumeData_Userdata();
};

void Visitor::hkbInternal_hks_Visitor_target_ResumeData_Userdata()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_ResumeData_Userdata

// @f4 0x141a5d440  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:295
namespace ns_hkbInternal_hks_Visitor_target_ResumeStack {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_ResumeStack();
};

void Visitor::hkbInternal_hks_Visitor_target_ResumeStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_ResumeStack

// @f4 0x141a5d450  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:273
namespace ns_hkbInternal_hks_Visitor_target_WeakStack {
namespace hkbInternal {
namespace hks {

namespace GarbageCollector {
struct WeakStack;
}

class Visitor {
protected:
    virtual void target(GarbageCollector::WeakStack&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5d450
void hkbInternal::hks::Visitor::target(hkbInternal::hks::GarbageCollector::WeakStack&) {}
}   // namespace ns_hkbInternal_hks_Visitor_target_WeakStack

// @f4 0x141a5d460  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:293
namespace ns_hkbInternal_hks_Visitor_target_CallStack {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_CallStack();
};

void Visitor::hkbInternal_hks_Visitor_target_CallStack()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_CallStack

// @f4 0x141a5d470  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:285
namespace ns_hkbInternal_hks_Visitor_target_GarbageCollector {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_GarbageCollector();
};

void Visitor::hkbInternal_hks_Visitor_target_GarbageCollector()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_GarbageCollector

// @f4 0x141a5d480  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:284
namespace ns_hkbInternal_hks_Visitor_target_MemoryManager {
namespace hkbInternal {
namespace hks {
namespace Method {
struct DebugInfo;
}
class Visitor {
protected:
    virtual void target(Method::DebugInfo* p);
};
}
}

// src: PC_PDB_2019 0x141a5d480
void hkbInternal::hks::Visitor::target(Method::DebugInfo*) {}
}   // namespace ns_hkbInternal_hks_Visitor_target_MemoryManager

// @f4 0x141a5d490  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:288
namespace ns_hkbInternal_hks_Visitor_target_StringTable {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_StringTable();
};

void Visitor::hkbInternal_hks_Visitor_target_StringTable()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_StringTable

// @f4 0x141a5d4a0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:302
namespace ns_hkbInternal_hks_Visitor_target_DebugInfo {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_DebugInfo();
};

void Visitor::hkbInternal_hks_Visitor_target_DebugInfo()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_DebugInfo

// @f4 0x141a5d4b0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:263
namespace ns_hkbInternal_hks_Visitor_target_HashTable {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_HashTable();
};

void Visitor::hkbInternal_hks_Visitor_target_HashTable()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_HashTable

// @f4 0x141a5d4c0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:270
namespace ns_hkbInternal_hks_Visitor_target_HksClosure {
// src: PC_PDB_2019 0x141a5d4c0
namespace hkbInternal {
namespace hks {

struct Method;

class Visitor {
protected:
    virtual void target(Method*);
};

void Visitor::target(Method*)
{
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_target_HksClosure

// @f4 0x141a5d4d0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:277
namespace ns_hkbInternal_hks_Visitor_target_HksGlobal {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_HksGlobal();
};

void Visitor::hkbInternal_hks_Visitor_target_HksGlobal()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_HksGlobal

// @f4 0x141a5d4e0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:271
namespace ns_hkbInternal_hks_Visitor_target_Method {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_Method();
};

void Visitor::hkbInternal_hks_Visitor_target_Method()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_Method

// @f4 0x141a5d4f0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:268
namespace ns_hkbInternal_hks_Visitor_target_UserData {
struct Visitor
{
    void hkbInternal_hks_Visitor_target_UserData();
};

void Visitor::hkbInternal_hks_Visitor_target_UserData()
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_UserData

// @f4 0x141a5d500  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:272
namespace ns_hkbInternal_hks_Visitor_target_WeakStack_Entry {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(lua_State* obj);
};

}
}

// The base visitor ignores the Lua state.
// src: PC_PDB_2019 0x141a5d500
void hkbInternal::hks::Visitor::target(hkbInternal::lua_State* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_WeakStack_Entry

// @f4 0x141a5d510  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:269
namespace ns_hkbInternal_hks_Visitor_target_cclosure {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::cclosure), a struct
struct cclosure {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(cclosure* obj);
};

}
}

// The base visitor ignores C closures.
// src: PC_PDB_2019 0x141a5d510
void hkbInternal::hks::Visitor::target(cclosure* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_cclosure

// @f4 0x141a5d520  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:260
namespace ns_hkbInternal_hks_Visitor_target_lua_State {
namespace hkbInternal {
namespace LuaPlus {

// src: PC_PDB_2019 (hkbInternal::LuaPlus::LuaObject), a class
class LuaObject;

}

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(LuaPlus::LuaObject* obj);
};

}
}

// The base visitor ignores Lua objects.
// src: PC_PDB_2019 0x141a5d520
void hkbInternal::hks::Visitor::target(hkbInternal::LuaPlus::LuaObject* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_lua_State

// @f4 0x141a5d530  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:262
namespace ns_hkbInternal_hks_Visitor_target_InternString {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::InternString), 56 bytes
class InternString {
public:
    uint8_t m_data[56];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(InternString* obj);
};

}
}

// The base visitor ignores interned strings.
// src: PC_PDB_2019 0x141a5d530
void hkbInternal::hks::Visitor::target(InternString* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_InternString

// @f4 0x141a5d540  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:280
namespace ns_hkbInternal_hks_Visitor_target_LuaPlus {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::UpValue), a class
class UpValue {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(UpValue* obj);
};

}
}

// The base visitor ignores up values.
// src: PC_PDB_2019 0x141a5d540
void hkbInternal::hks::Visitor::target(UpValue* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_LuaPlus

// @f4 0x141a5d550  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:265
namespace ns_hkbInternal_hks_Visitor_target_StructInst {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::StructInst), a class
class StructInst {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void target(StructInst* obj);
};

}
}

// The base visitor ignores struct instances.
// src: PC_PDB_2019 0x141a5d550
void hkbInternal::hks::Visitor::target(StructInst* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_StructInst

// @f4 0x141a5d560  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:261
namespace ns_hkbInternal_hks_Visitor_target_UpValue {
namespace hkbInternal {
namespace hks {

class UpValue;

class Visitor {
protected:
    virtual void target(UpValue* value);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a5d560
void hkbInternal::hks::Visitor::target(hkbInternal::hks::UpValue* value)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_target_UpValue

// @f4 0x141a5d570  Havok/script/vm/virtualmachine/metamethod.h:53
namespace ns_hkbInternal_hks_Metatable_toStruct {
namespace hkbInternal
{
    namespace hks
    {
        struct StructInst;

        class Metatable
        {
        public:
            StructInst* toStruct() const;
        };

        // A metatable pointer with its low tag bit set refers to a struct instance:
        // clearing the bit gives the instance.
        // src: PC_PDB_2019 0x141a5d570
        StructInst* Metatable::toStruct() const
        {
            return reinterpret_cast<StructInst*>(reinterpret_cast<size_t>(this) & ~static_cast<size_t>(1));
        }
    }
}
}   // namespace ns_hkbInternal_hks_Metatable_toStruct

// @f4 0x141a5d580  Havok/script/vm/virtualmachine/metamethod.h:60
// src: PC_PDB_2019 0x141a5d580  hkbInternal::hks::HashTable* hkbInternal::hks::Metatable::toTable() const
struct hkbInternal_hks_Metatable_toTable
{
    hkbInternal_hks_Metatable_toTable();
};

hkbInternal_hks_Metatable_toTable::hkbInternal_hks_Metatable_toTable()
{
}

// @f4 0x141a5d590  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:309
namespace ns_hkbInternal_hks_toboolean_reg {
namespace hkbInternal {
union HksValue {
    int boolean;
    double number;
    void* ptr;
};
struct HksObject {
    unsigned int t;
    HksValue v;
};
namespace hks {
// src: PC_PDB_2019 0x141a5d590
int toboolean_reg(HksObject o) {
    const __m128i value = _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&o)));
    if ((value.m128i_u8[0] & 0xf) != 0) {
        if ((static_cast<unsigned char>(_mm_cvtsi128_si32(value)) & 0xf) != 1 ||
            _mm_cvtsi128_si32(_mm_srli_si128(value, 8)) != 0)
            return 1;
    }
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_toboolean_reg

// @f4 0x141a5d5c0  Havok/script/vm/virtualmachine/utils.h:40
namespace ns_hkbInternal_hks_tonumber {
struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        uint32_t intValue;
        void* ptr;
    } data;
};

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

int hkbInternal_hks_stringToNumber(void* data, uint64_t count, float* out);

int hkbInternal_hks_tonumber(HksObject* node, float* dd)
{
    uint32_t kind = node->t & 0xf;
    if (kind == 3) {
        *(uint32_t*)dd = node->data.intValue;
        return 0;
    }
    if (kind == 4) {
        RefCounted* ref = (RefCounted*)node->data.ptr;
        uint64_t count = ref->unk08 & 0x3fffffffffffffffULL;
        float result;
        if (hkbInternal_hks_stringToNumber((char*)ref + 0x14, count, &result) != 0) {
            *dd = result;
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_tonumber

// @f4 0x141a5d950  Havok/script/vm/virtualmachine/visitors/ChunkVisitor.h:23
namespace ns_hkbInternal_hks_ChunkVisitor_visit_chunk {
namespace hkbInternal { namespace hks {
class GenericChunkHeader {
public:
    unsigned __int64 m_flags;
};
class ChunkVisitor {
public:
    virtual ~ChunkVisitor() {}
    virtual void visit_chunk(GenericChunkHeader* obj);
};
class ReachableChunksAreValid : public ChunkVisitor {
public:
    virtual void visit_chunk(GenericChunkHeader* obj);
};
} }

// src: PC_PDB_2019 0x141a5d950
void hkbInternal::hks::ReachableChunksAreValid::visit_chunk(GenericChunkHeader* obj) {}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_visit_chunk

// @f4 0x141a5d960  Havok/script/vm/virtualmachine/visitors/ReachableChunksAreValid.h:34
namespace ns_hkbInternal_hks_ReachableChunksAreValid_visit_chunk_ChunkHeader {
namespace hkbInternal {
namespace hks {

class ChunkHeader;
class ChunkVisitor;

class ReachableChunksAreValid {
public:
    virtual void visit_chunk(ChunkHeader* obj);
};

// src: PC_PDB_2019 0x141a5d960
void ReachableChunksAreValid::visit_chunk(ChunkHeader*) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_ReachableChunksAreValid_visit_chunk_ChunkHeader

// @f4 0x141a5d970  Havok/script/vm/virtualmachine/visitors/ReachableChunksAreValid.h:22
namespace ns_hkbInternal_hks_ReachableChunksAreValid_visit_chunk_GenericChunkHeader {
struct ReachableChunksAreValid
{
    void hkbInternal_hks_ReachableChunksAreValid_visit_chunk();
};

void ReachableChunksAreValid::hkbInternal_hks_ReachableChunksAreValid_visit_chunk()
{
}
}   // namespace ns_hkbInternal_hks_ReachableChunksAreValid_visit_chunk_GenericChunkHeader

// @f4 0x141a5d980  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:159
namespace ns_hkbInternal_hks_Visitor_visit_item_Metatable {
extern "C" void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst(void* self, void* item);
extern "C" void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(void* self, void* item);

void hkbInternal_hks_Visitor_visit_item_Metatable(void* self, void* t)
{
    if (t == 0)
        return;
    if (((unsigned __int64)t & 1) != 0)
        hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst(self, (void*)((unsigned __int64)t & ~1ull));
    else
        hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(self, t);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_Metatable

// @f4 0x141a5d9a0  Havok/script/vm/virtualmachine/vm-core.inl:37
namespace ns_hkbInternal_hks_vm_call {
namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;
}

// The interpreter's call routine; it takes the argument count widened to 64 bits.
void hkbInternal_hks_vm_call_internal(hkbInternal::lua_State* s, __int64 nargs, int nresults, hkbInternal::hksInstruction const* pc);

namespace hkbInternal
{
    namespace hks
    {
        // Calls the function below the nargs arguments on the stack of s.
        // src: PC_PDB_2019 0x141a5d9a0
        void vm_call(lua_State* s, int nargs, int nresults, hksInstruction const* pc)
        {
            hkbInternal_hks_vm_call_internal(s, nargs, nresults, pc);
        }
    }
}
}   // namespace ns_hkbInternal_hks_vm_call

// @f4 0x141a5d9b0  Havok/script/vm/virtualmachine/lib/lib-serialize.h:48
namespace ns_hkbInternal_hks_MemoryBuffer_write {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class MemoryBuffer
        {
        public:
            char* m_data;
            uint64_t m_size;
            uint64_t m_curr;
            lua_State* m_state;

            void grow();
            int write(lua_State* s, void const* data, uint64_t numBytes);
        };
    }
}

// src: PC_PDB_2019 0x141a5d9b0
int hkbInternal::hks::MemoryBuffer::write(hkbInternal::lua_State* s, void const* data, uint64_t numBytes)
{
    uint64_t remaining = numBytes;
    uint8_t const* source = (uint8_t const*)data;
    if (remaining != 0)
    {
        do
        {
            if (m_curr == m_size)
                grow();
            uint8_t value = *source;
            uint64_t offset = m_curr;
            char* buffer = m_data;
            buffer[offset] = (char)value;
            ++m_curr;
            ++source;
            --remaining;
        } while (remaining != 0);
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_MemoryBuffer_write

// @f4 0x141a5da70  VC/math.h:388
namespace ns_frexpf {
// src: PC_PDB_2019 0x141a5da70

float frexpf(float _X, int* _Y)
{
    return (float)frexp((double)_X, _Y);
}
}   // namespace ns_frexpf

// @f4 0x141a5da90  VC/math.h:396
namespace ns_ldexpf {
// src: PC_PDB_2019 0x141a5da90

float ldexpf(float _X, int _Y)
{
    return (float)ldexp((double)_X, _Y);
}
}   // namespace ns_ldexpf

// @f4 0x142ae6cc0  Havok/script/vm/virtualmachine/string/StaticString.cpp:25
namespace ns_init_hkbInternal_hks_StaticStringCache_s_strings {
struct LuaShortString {
    uint64_t header;
    uint64_t lengthAndFlags;
    uint32_t hash;
    char text[30];
};

extern LuaShortString hkbInternal_hks_StaticStringCache_s_strings[];
extern void hkbInternal_hkss_stringCopy(char* buffer, size_t capacity, const char* text);

template<size_t N>
static void InitString(LuaShortString& entry, const char (&name)[N], uint32_t hash) {
    entry.lengthAndFlags = (uint64_t(1) << 63) | (N - 1);
    entry.hash = hash;
    hkbInternal_hkss_stringCopy(entry.text, sizeof(entry.text), name);
}

void init_hkbInternal_hks_StaticStringCache_s_strings() {
    hkbInternal_hkss_stringCopy(hkbInternal_hks_StaticStringCache_s_strings[0].text, sizeof(hkbInternal_hks_StaticStringCache_s_strings[0].text), "__mode");
    InitString(hkbInternal_hks_StaticStringCache_s_strings[1], "__index", 0xf6fa1f49u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[2], "__newindex", 0xb62369cu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[3], "__add", 0x9d679cbfu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[4], "__sub", 0x33cd504bu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[5], "__mul", 0x146aac39u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[6], "__div", 0x65b334cu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[7], "__mod", 0x83fefdb8u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[8], "__pow", 0x613c2ca1u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[9], "__concat", 0x80a05bf3u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[10], "__len", 0xf20d5abdu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[11], "__unm", 0xfa71ddb8u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[12], "__le", 0xe0ca2e36u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[13], "__eq", 0xb3f92b90u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[14], "__lt", 0x9cbc9a2bu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[15], "__gc", 0xa9c1d5bcu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[16], "__call", 0xee42e51fu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[17], "__viz", 0x487a8256u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[18], "__self", 0x5ab21669u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[19], "arg", 0xa549bb93u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[20], "n", 0xd7939498u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[21], "Error: Out of memory.", 0xc8adcef2u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[22], "KoreInternal_GCFinalizerState", 0xb91a1df1u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[23], "__structmeta", 0xd22fc9c8u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[24], "__structbacking", 0xb1c83739u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[25], "__testdummy", 0xecd42f88u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[26], "no value", 0x55e3312du);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[27], "nil", 0x6b8ba168u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[28], "boolean", 0x2c3ac6u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[29], "userdata", 0xcbd10a3fu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[30], "number", 0xcf453f2u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[31], "string", 0xc536ee64u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[32], "table", 0x419d59b7u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[33], "function", 0x1accfe46u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[34], "userdata", 0xcbd10a3fu);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[35], "thread", 0xa15d5cdau);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[36], "function", 0x1accfe46u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[37], "function", 0x1accfe46u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[38], "ui64", 0x39022129u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[39], "struct", 0xde375174u);
    InitString(hkbInternal_hks_StaticStringCache_s_strings[40], "__isUsedForReffing", 0xc5a886b4u);
}
}   // namespace ns_init_hkbInternal_hks_StaticStringCache_s_strings

// @f4 0x142ae7400  Havok/script/vm/virtualmachine/vm-core.cpp:57
namespace ns_init_hkbInternal_s_defaultCompilerSettings {
extern unsigned char s_defaultCompilerSettings[];
void hkbInternal_HksCompilerSettings_ctor(void*);

void init_hkbInternal_s_defaultCompilerSettings()
{
    hkbInternal_HksCompilerSettings_ctor(s_defaultCompilerSettings);
}
}   // namespace ns_init_hkbInternal_s_defaultCompilerSettings
