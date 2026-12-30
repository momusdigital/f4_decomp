// Functions of Havok/common/base/reflection/hkClass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>
#include <emmintrin.h>
#include "shared/hkObj.h"
#include "types/hkClass.h"
#include "types/hkClassEnum.h"
#include "types/hkCustomAttributes.h"

// @f4 0x1414ff350  Havok/common/base/reflection/hkClass.cpp:47
namespace ns_hkClass_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
};

Object* hkClass_ctor(Object* apThis, unsigned __int64 className, unsigned __int64 parentClass, int objectSizeInBytes, void*, int numImplementedInterfaces, unsigned __int64 declaredEnums, int numDeclaredEnums, unsigned __int64 members, int numMembers, unsigned __int64 defaults, unsigned __int64 attrs, unsigned int flags, unsigned int version)
{
	apThis->u0 = className;
	apThis->u8 = parentClass;
	apThis->u14 = (unsigned int)numImplementedInterfaces;
	apThis->u10 = (unsigned int)objectSizeInBytes;
	apThis->u18 = declaredEnums;
	apThis->u20 = (unsigned int)numDeclaredEnums;
	apThis->u28 = members;
	apThis->u30 = (unsigned int)numMembers;
	apThis->u38 = defaults;
	apThis->u40 = attrs;
	apThis->u48 = (unsigned int)flags;
	apThis->u4c = (unsigned int)version;
	return apThis;
}
}   // namespace ns_hkClass_ctor

// @f4 0x1414ff3b0  Havok/common/base/reflection/hkClass.cpp:63
namespace ns_hkClass_getName {
__int64 hkClass_getName(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkClass_getName

// @f4 0x1414ff3c0  Havok/common/base/reflection/hkClass.cpp:71
const char* hkClass_getName(const hkClass* descriptor);
int hkString_strCmp(const char* left, const char* right);


bool hkClass::equals(const hkClass* other) const
{
    if (!other)
        return false;
    return (this == other ||
        hkString_strCmp(hkClass_getName(this), hkClass_getName(other)) == 0) ? 1 : 0;
}

// @f4 0x1414ff420  Havok/common/base/reflection/hkClass.cpp:82
namespace ns_hkClass_getParent {
struct hkClass {
    uint64_t m_name;
    hkClass* m_parent;
    const hkClass* getParent() const;
};

const hkClass*hkClass::getParent() const {
    return m_parent;
}
}   // namespace ns_hkClass_getParent

// @f4 0x1414ff430  Havok/common/base/reflection/hkClass.cpp:87
namespace ns_hkClass_getParent_2 {
struct hkClass {
    uint64_t m_name;
    hkClass* m_parent;
    hkClass* getParent();
};

hkClass* hkClass::getParent() {
    return m_parent;
}
}   // namespace ns_hkClass_getParent_2

// @f4 0x1414ff440  Havok/common/base/reflection/hkClass.cpp:92
namespace ns_hkClass_getInheritanceDepth {
struct hkClass
{
    void* m_name;
    hkClass* m_parent;   // 0x08
};

int hkClass_getInheritanceDepth(const hkClass* node)
{
    int count = 0;
    while (node)
    {
        node = node->m_parent;
        ++count;
    }
    return count;
}
}   // namespace ns_hkClass_getInheritanceDepth

// @f4 0x1414ff470  Havok/common/base/reflection/hkClass.cpp:104
extern "C" void* hkClass_getName(void* self);
extern "C" int hkString_strCmp(void* a, void* b);
extern "C" void* hkClass_getParent(void* self);

extern "C" uint8_t* hkClass_isSuperClass(void* a, uint8_t* out, void* b)
{
    void* rbx = b;
    if (rbx != nullptr) {
        do {
            void* rdi = hkClass_getName(a);
            void* rax = hkClass_getName(rbx);
            if (hkString_strCmp(rax, rdi) == 0) {
                *out = 1;
                return out;
            }
            rbx = hkClass_getParent(rbx);
        } while (rbx != nullptr);
    }
    *out = 0;
    return out;
}

// @f4 0x1414ff500  Havok/common/base/reflection/hkClass.cpp:129
namespace ns_hkClass_getNumInterfaces {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x14
struct hkClass {
    void* m_name;            // 00
    hkClass* m_parent;   // 08
    int m_objectSize;              // 10
    int m_numImplementedInterfaces;              // 14
    int getNumInterfaces() const;
};

// src: reasoned; sums the +0x14 counts of the node and every node after it. Name unknown.
int hkClass::getNumInterfaces() const
{
    const hkClass* n = m_parent;
    int total = m_numImplementedInterfaces;
    for (; n; n = n->m_parent) {
        total += n->m_numImplementedInterfaces;
    }
    return total;
}
}   // namespace ns_hkClass_getNumInterfaces

// @f4 0x1414ff530  Havok/common/base/reflection/hkClass.cpp:139
// src: reasoned; a stub that reports no value.
int hkClass_getDeclaredInterface()
{
    return 0;
}

// @f4 0x1414ff540  Havok/common/base/reflection/hkClass.cpp:144
namespace ns_hkClass_getNumDeclaredInterfaces {
struct hkClass
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int m_objectSize;
    int m_numImplementedInterfaces;
    int getNumDeclaredInterfaces() const;
};
int hkClass::getNumDeclaredInterfaces() const
{
    return m_numImplementedInterfaces;
}
}   // namespace ns_hkClass_getNumDeclaredInterfaces

// @f4 0x1414ff550  Havok/common/base/reflection/hkClass.cpp:154
// hkClass::getEnum - look up an enum by its index in the class hierarchy.
// Enum indices run from the most derived class down the parent chain, so the index is
// reduced by each class' declared-enum count until it lands inside one class' table.
// src: PC_PDB_2019 0x1414ff550


class hkClassMember;


const hkClassEnum& hkClass::getEnum(int enumIndex) const {
    const hkClass* pClass = this;
    int iRemaining = enumIndex - getNumEnums();
    while (pClass != NULL) {
        iRemaining += pClass->m_numDeclaredEnums;
        if (iRemaining >= 0) {
            return pClass->m_declaredEnums[iRemaining];
        }
        pClass = pClass->m_parent;
    }
    return m_declaredEnums[0];
}

// @f4 0x1414ff5c0  Havok/common/base/reflection/hkClass.cpp:173
extern "C" int hkClass_getNumEnums(void* self);
extern "C" void* hkClass_getEnum(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getEnumByName(void* self, void* key)
{
    int index = 0;
    if (hkClass_getNumEnums(self) > 0) {
        do {
            void* elem = hkClass_getEnum(self, index);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumEnums(self));
    }
    return nullptr;
}

// @f4 0x1414ff640  Havok/common/base/reflection/hkClass.cpp:149
namespace ns_hkClass_getNumEnums {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x20
struct hkClass {
    void* m_name;            // 00
    hkClass* m_parent;   // 08
    void* unk10;            // 10
    hkClassEnum* m_declaredEnums;            // 18
    int m_numDeclaredEnums;              // 20
    int getNumEnums() const;
};

// src: reasoned; sums the +0x20 counts of the node and every node after it. Name unknown.
int hkClass::getNumEnums() const
{
    const hkClass* n = m_parent;
    int total = m_numDeclaredEnums;
    for (; n; n = n->m_parent) {
        total += n->m_numDeclaredEnums;
    }
    return total;
}
}   // namespace ns_hkClass_getNumEnums

// @f4 0x1414ff670  Havok/common/base/reflection/hkClass.cpp:199
namespace ns_hkClass_getDeclaredEnum {

// src: reasoned layout: an element array pointer at +0x18
struct hkClass {
    void* m_name;                  // 00
    hkClass* m_parent;                  // 08
    void* unk10;                  // 10
    hkClassEnum* m_declaredEnums;  // 18
    hkClassEnum* getDeclaredEnum(int i) const;
};

// src: reasoned; address of element i. Name unknown.
hkClassEnum*hkClass::getDeclaredEnum(int enumIndex) const
{
    return &m_declaredEnums[enumIndex];
}
}   // namespace ns_hkClass_getDeclaredEnum

// @f4 0x1414ff690  Havok/common/base/reflection/hkClass.cpp:186
namespace ns_hkClass_getDeclaredEnumByName {
class hkClass;
extern "C" int hkClass_getNumDeclaredEnums(void* self);
extern "C" void* hkClass_getDeclaredEnum(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getDeclaredEnumByName(void* self, void* name)
{
    int index = 0;
    if (hkClass_getNumDeclaredEnums(self) > 0) {
        do {
            void* elem = hkClass_getDeclaredEnum(self, index);
            if (hkString_strCmp(*(void**)elem, name) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumDeclaredEnums(self));
    }
    return nullptr;
}
}   // namespace ns_hkClass_getDeclaredEnumByName

// @f4 0x1414ff710  Havok/common/base/reflection/hkClass.cpp:205
int hkClass::getNumDeclaredEnums() const
{
    return m_numDeclaredEnums;
}

// @f4 0x1414ff720  Havok/common/base/reflection/hkClass.cpp:215
namespace ns_hkClass_getMember {
extern "C" int hkClass_getNumMembers(void* self);

class hkClassMember;
struct hkClass {
    uint8_t unk00[8];
    hkClass* m_parent;
    uint8_t unk10[0x18];
    void* m_declaredMembers;
    uint8_t unk30[0x8];
    int unk38;
};

extern "C" void* hkClass_getMember(hkClass* self, int memberIndex)
{
    hkClass* node = self;
    int diff = memberIndex - hkClass_getNumMembers(self);
    if (node != nullptr) {
        do {
            diff += *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(node) + 0x30);
            if (diff >= 0) {
                return static_cast<uint8_t*>(node->m_declaredMembers) + static_cast<int64_t>(diff) * 40;
            }
            node = node->m_parent;
        } while (node != nullptr);
    }
    return self->m_declaredMembers;
}
}   // namespace ns_hkClass_getMember

// @f4 0x1414ff790  Havok/common/base/reflection/hkClass.cpp:234
void hkClass_getMember();

void hkClass_getMember_2(void)
{
    hkClass_getMember();
    return;
}

// @f4 0x1414ff7a0  Havok/common/base/reflection/hkClass.cpp:264
namespace ns_hkClass_getMemberByName {
class hkClass;
extern "C" int hkClass_getNumMembers(void* self);
extern "C" void* hkClass_getMember(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getMemberByName(void* self, void* name)
{
    int index = 0;
    if (hkClass_getNumMembers(self) > 0) {
        do {
            void* elem = hkClass_getMember(self, index);
            if (hkString_strCmp(*(void**)elem, name) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumMembers(self));
    }
    return nullptr;
}
}   // namespace ns_hkClass_getMemberByName

// @f4 0x1414ff820  Havok/common/base/reflection/hkClass.cpp:277
namespace ns_hkClass_getMemberIndexByName {
// Stand-in for the owning list and one of its 40-byte string entries. The entry's
// name pointer is the only field this lookup reads.
struct NameList;
struct NameListEntry {
    const char* name;
};

extern "C" int hkClass_getNumMembers(NameList* list);
extern "C" NameListEntry* hkClass_getMember(NameList* list, int index);
extern "C" int hkString_strCmp(const char* a, const char* b);

// Returns the first index whose entry name equals `name`, or -1 when none matches.
int hkClass_getMemberIndexByName(NameList* list, const char* name)
{
    int index = 0;
    int count = hkClass_getNumMembers(list);
    if (count > 0) {
        do {
            NameListEntry* entry = hkClass_getMember(list, index);
            if (hkString_strCmp(entry->name, name) == 0)
                return index;
            ++index;
            count = hkClass_getNumMembers(list);
        } while (index < count);
    }
    return -1;
}
}   // namespace ns_hkClass_getMemberIndexByName

// @f4 0x1414ff8a0  Havok/common/base/reflection/hkClass.cpp:291
extern "C" int hkClass_getNumMembers(void* self);
extern "C" void* hkClass_getMember(void* self, uint32_t index);
extern "C" int hkString_strCasecmp(void* a, void* b);

extern "C" int hkClass_getMemberIndexByNameCaseInsensitive(void* self, void* key)
{
    int32_t i = 0;
    int32_t count = hkClass_getNumMembers(self);
    if (count > 0) {
        do {
            void* elem = hkClass_getMember(self, (uint32_t)i);
            if (hkString_strCasecmp(*(void**)elem, key) == 0) {
                return i;
            }
            ++i;
        } while (i < hkClass_getNumMembers(self));
    }
    return -1;
}

// @f4 0x1414ff920  Havok/common/base/reflection/hkClass.cpp:210
namespace ns_hkClass_getNumMembers {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x30
class hkClassEnum;
class hkClassMember;
struct hkClass {
    void* m_name;            // 00
    hkClass* m_parent;   // 08
    void* unk10;            // 10
    hkClassEnum* m_declaredEnums;            // 18
    void* unk20;            // 20
    hkClassMember* m_declaredMembers;            // 28
    int m_numDeclaredMembers;              // 30
    int getNumMembers() const;
};

// src: reasoned; sums the +0x30 counts of the node and every node after it. Name unknown.
int hkClass::getNumMembers() const
{
    const hkClass* n = m_parent;
    int total = m_numDeclaredMembers;
    for (; n; n = n->m_parent) {
        total += n->m_numDeclaredMembers;
    }
    return total;
}
}   // namespace ns_hkClass_getNumMembers

// @f4 0x1414ff950  Havok/common/base/reflection/hkClass.cpp:245
namespace ns_hkClass_getDeclaredMember {
// src: reasoned; a 40-byte element
struct hkClassMember {
    void* unk[5];
};

// src: reasoned layout: an element array pointer at +0x28
class hkClassEnum;
struct hkClass {
    void* m_name;                  // 00
    hkClass* m_parent;                  // 08
    void* unk10;                  // 10
    hkClassEnum* m_declaredEnums;                  // 18
    void* unk20;                  // 20
    hkClassMember* m_declaredMembers;  // 28
    hkClassMember* getDeclaredMember(int i) const;
};

// src: reasoned; address of element i. Name unknown.
hkClassMember*hkClass::getDeclaredMember(int i) const
{
    return &m_declaredMembers[i];
}
}   // namespace ns_hkClass_getDeclaredMember

// @f4 0x1414ff970  Havok/common/base/reflection/hkClass.cpp:251
namespace ns_hkClass_getDeclaredMemberByName {
class hkClass;
extern "C" int hkClass_getNumDeclaredMembers(void* self);
extern "C" void* hkClass_getDeclaredMember(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getDeclaredMemberByName(void* self, void* name)
{
    int index = 0;
    if (hkClass_getNumDeclaredMembers(self) > 0) {
        do {
            void* elem = hkClass_getDeclaredMember(self, index);
            if (hkString_strCmp(*(void**)elem, name) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumDeclaredMembers(self));
    }
    return nullptr;
}
}   // namespace ns_hkClass_getDeclaredMemberByName

// @f4 0x1414ff9f0  Havok/common/base/reflection/hkClass.cpp:304
extern "C" int hkClass_getNumDeclaredMembers(void* self);
extern "C" void* hkClass_getDeclaredMember(void* self, uint32_t index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" int hkClass_getDeclaredMemberIndexByName(void* self, void* key)
{
    int32_t i = 0;
    int32_t count = hkClass_getNumDeclaredMembers(self);
    if (count > 0) {
        do {
            void* elem = hkClass_getDeclaredMember(self, (uint32_t)i);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return i;
            }
            ++i;
        } while (i < hkClass_getNumDeclaredMembers(self));
    }
    return -1;
}

// @f4 0x1414ffa70  Havok/common/base/reflection/hkClass.cpp:240
int hkClass::getNumDeclaredMembers() const
{
    return m_numDeclaredMembers;
}

// @f4 0x1414ffa80  Havok/common/base/reflection/hkClass.cpp:317
int hkClass::getObjectSize() const
{
    return m_objectSize;
}

// @f4 0x1414ffa90  Havok/common/base/reflection/hkClass.cpp:322

// Sets the 32-bit field at offset 0x10.
void hkClass::setObjectSize(int value)
{
    m_objectSize = value;
}

// @f4 0x1414ffaa0  Havok/common/base/reflection/hkClass.cpp:327
namespace ns_hkClass_hasVtable {
extern "C" void* hkClass_getParent(void* self);

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint8_t* hkClass_hasVtable(Node* self, uint8_t* out)
{
    Node* node = reinterpret_cast<Node*>(hkClass_getParent(self));
    if (node != nullptr) {
        do {
            self = node;
            node = reinterpret_cast<Node*>(hkClass_getParent(node));
        } while (node != nullptr);
    }
    *out = (self->unk14 != 0) ? 1 : 0;
    return out;
}
}   // namespace ns_hkClass_hasVtable

// @f4 0x1414ffaf0  Havok/common/base/reflection/hkClass.cpp:393
namespace ns_hkClass_hasDefault {
class hkClass;
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* hkClass_retrieveMember(void*, void*, int, void*, void*);

unsigned int hkClass_hasDefault(void* apThis, int memberIndex)
{
    __int64 member;
    unsigned char defaultPtr[12];
    int tmp3;
    return ((hkClass_retrieveMember(apThis, &tmp3, memberIndex, defaultPtr, &member))->m0 == 0);
}
}   // namespace ns_hkClass_hasDefault

// @f4 0x1414ffb30  Havok/common/base/reflection/hkClass.cpp:400
namespace ns_hkClass_hasDeclaredDefault {
struct hkClass
{
    char pad00[0x38];
    uint32_t* m_defaults;       // 0x38

    int hkClass_hasDeclaredDefault(int index);
};

int hkClass::hkClass_hasDeclaredDefault(int declaredIndex)
{
    if (m_defaults)
    {
        uint32_t v = m_defaults[declaredIndex];
        if (((v + 0x80000000) & 0x80000000) != 0 || v == 0xfffffffe)
            return 1;
    }
    return 0;
}
}   // namespace ns_hkClass_hasDeclaredDefault

// @f4 0x1414ffb60  Havok/common/base/reflection/hkClass.cpp:419
namespace ns_hkClass_getDefault_hkStreamWriter {
class hkStreamWriter
{
public:
    virtual void v00();
    virtual void v08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void Put(void* object, uint32_t value);     // 0x28
};

void hkClass_retrieveMember(void* self, int* result, uint32_t arg, void** first, void** second);
uint32_t hkClassMember_getSizeInBytes(void* object);

int* hkClass_getDefault_hkStreamWriter(void* self, int* result, uint32_t memberIndex, hkStreamWriter* writer)
{
    void* defaultPtr = 0;
    void* second = 0;
    hkClass_retrieveMember(self, result, memberIndex, &defaultPtr, &second);
    if (*result == 0)
        writer->Put(defaultPtr, hkClassMember_getSizeInBytes(second));
    return result;
}
}   // namespace ns_hkClass_getDefault_hkStreamWriter

// @f4 0x1414ffbd0  Havok/common/base/reflection/hkClass.cpp:407
namespace ns_hkClass_getDefault {
struct MemberDescriptor;
struct MemberTable;

enum LookupStatus
{
    MemberFound,
    MemberMissing
};

LookupStatus* hkClass_retrieveMember(MemberTable* table, LookupStatus* status, int32_t index,
                          const char** name, const MemberDescriptor** descriptor);

const char* hkClass_getDefault(MemberTable* table, int32_t memberIndex)
{
    LookupStatus res;
    const char* defaultPtr = 0;
    const MemberDescriptor* member;
    hkClass_retrieveMember(table, &res, memberIndex, &defaultPtr, &member);
    return res == MemberFound ? defaultPtr : 0;
}
}   // namespace ns_hkClass_getDefault

// @f4 0x1414ffc20  Havok/common/base/reflection/hkClass.cpp:432
namespace ns_hkClass_getDeclaredDefault_hkStreamWriter {
extern const uint8_t s_defaultClassBuffer[];

// Field description, 0x28 bytes each.
struct hkClassMember
{
    uint8_t data[0x28];
};

uint32_t hkClassMember_getSizeInBytes(hkClassMember* field);

// Receives field values; slot 5 takes the value's data and its size.
struct hkStreamWriter
{
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void VisitField(const void* data, uint32_t size);
};

// Outcome of an operation: 0 on success.
struct OpResult
{
    int code;

    explicit OpResult(int code) : code(code) {}
};

struct hkClass
{
    uint8_t pad00[0x28];
    hkClassMember* m_declaredMembers;   // 0x28
    uint8_t pad30[8];
    int32_t* m_defaults;    // 0x38: per-field byte offsets from this table; -2 means default value

    OpResult hkClass_getDeclaredDefault_hkStreamWriter(int index, hkStreamWriter* visitor);
};

// Hands one field's data to the visitor; fails when the field has no stored value.
OpResult hkClass::hkClass_getDeclaredDefault_hkStreamWriter(int declaredIndex, hkStreamWriter* writer)
{
    if (m_defaults)
    {
        int32_t offset = m_defaults[declaredIndex];
        if (offset >= 0 || offset == -2)
        {
            const void* data = offset == -2 ? s_defaultClassBuffer : (const uint8_t*)m_defaults + offset;
            writer->VisitField(data, hkClassMember_getSizeInBytes(&m_declaredMembers[declaredIndex]));
            return OpResult(0);
        }
    }
    return OpResult(1);
}
}   // namespace ns_hkClass_getDeclaredDefault_hkStreamWriter

// @f4 0x1414ffcd0  Havok/common/base/reflection/hkClass.cpp:451
namespace ns_hkClass_getDefault_hkTypedUnion {
struct hkClassMember {
    uint8_t unk00[0x18];
    uint8_t m_type;
};

union OutputValue {
    uint64_t handle;
    uint32_t number;
};

struct Output {
    uint32_t type;
    uint8_t unk04[0x0c];
    OutputValue value;
    uint64_t result;
};

struct Object {
    uint8_t unk00[0x10];
    uint16_t size;
};

extern "C" void hkClass_retrieveMember(void* context, int* status, void* source, uint64_t* outValue, hkClassMember** outObject);
extern "C" uint64_t hkClassMember_getClass(hkClassMember* node);
extern "C" uint64_t hkClassMember_getEnumClass(hkClassMember* node);
extern "C" uint32_t hkClassMember_getEnumValue(hkClassMember* node, uint64_t value);
extern "C" Object* hkClassMember_getClassMemberTypeProperties(uint32_t code);
extern "C" void hkString_memCpy(void* out, uint64_t value, int32_t size);

int* hkClass_getDefault_hkTypedUnion(void* context, int* status, void* memberIndex, Output* out)
{
    uint64_t value = 0;
    hkClassMember* member = 0;
    int error = 0;

    hkClass_retrieveMember(context, status, memberIndex, &value, &member);

    if (*status != error)
        return status;

    hkClassMember* object = member;
    uint8_t kind = object->m_type;
    if (kind == 0x14) {
        uint64_t result = hkClassMember_getClass(object);
        out->type = 0x14;
        out->value.handle = value;
        out->result = result;
    } else if (kind == 0x18) {
        uint64_t stored = hkClassMember_getEnumClass(object);
        uint32_t number = hkClassMember_getEnumValue(object, value);
        out->type = 0x18;
        out->value.number = number;
        out->result = stored;
    } else {
        uint32_t code = kind;
        Object* entry = hkClassMember_getClassMemberTypeProperties(code);
        if (entry->size <= 0x40) {
            out->type = code;
            hkString_memCpy(&out->value, value, (int16_t)entry->size);
        } else {
            error = 1;
        }
        *status = error;
    }

    return status;
}
}   // namespace ns_hkClass_getDefault_hkTypedUnion

// @f4 0x1414ffdb0  Havok/common/base/reflection/hkClass.cpp:477
namespace ns_hkClass_getDeclaredDefault {
struct hkClass {
    uint64_t m_name;
    uint64_t m_parent;
    uint64_t unk10;
    uint64_t m_declaredEnums;
    uint64_t unk20;
    uint64_t m_declaredMembers;
    uint64_t unk30;
    int32_t* m_defaults;
    void* getDeclaredDefault(int index);
};

extern uint8_t s_defaultClassBuffer;

void* hkClass::getDeclaredDefault(int declaredIndex) {
    if (m_defaults != 0) {
        int value = m_defaults[declaredIndex];
        if (value >= 0 || value == -2) {
            if (value == -2)
                return &s_defaultClassBuffer;
            return reinterpret_cast<char*>(m_defaults) + value;
        }
    }
    return 0;
}
}   // namespace ns_hkClass_getDeclaredDefault

// @f4 0x1414ffdf0  Havok/common/base/reflection/hkClass.cpp:491
namespace ns_hkClass_getDeclaredDefault_hkTypedUnion {
// src: PC_PDB_2019 0x1414ffdf0
// Havok/Common/Base/Reflection/hkClass.cpp (hkClass.obj)

extern "C" const char s_defaultClassBuffer[];   // s_defaultClassBuffer

const hkClassEnum& hkClassMember_getEnumClass(const hkClassMember* member);                   // hkClassMember::getEnumType
int hkClassMember_getEnumValue(const hkClassMember* member, const void* memberAddress);         // hkClassMember::getEnumValue
void hkString_memCpy(void* dst, const void* src, int nbytes);                       // hkString::memCpy

class hkTypedUnion
{
	public:
		struct ObjectVariant
		{
			void* m_object;
			const hkClass* m_class;
		};
		struct EnumVariant
		{
			int m_value;
			const hkClassEnum* m_enum;
		};
		union Storage
		{
			hkUint8 m_simple[64];
			ObjectVariant m_variant;
			EnumVariant m_enumVariant;
			hkQuadReal m_align;
		};

		inline hkResult setSimple(hkClassMember::Type type, const void* data);
		inline void setObject(void* object, const hkClass* klass);
		inline void setEnum(int value, const hkClassEnum* klass);

	private:
		hkEnum<hkClassMember::Type, hkInt32> m_type;
		Storage m_elem;
};

__forceinline hkResult hkTypedUnion::setSimple(hkClassMember::Type type, const void* data)
{
	const hkClassMember::TypeProperties& props = hkClassMember::getClassMemberTypeProperties(type);
	if( hkUint16(props.m_size) <= sizeof(m_elem.m_simple) )
	{
		m_type = type;
		hkString_memCpy( m_elem.m_simple, data, props.m_size );
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}

inline void hkTypedUnion::setObject(void* object, const hkClass* klass)
{
	m_type = hkClassMember::TYPE_POINTER;
	m_elem.m_variant.m_object = object;
	m_elem.m_variant.m_class = klass;
}

inline void hkTypedUnion::setEnum(int value, const hkClassEnum* klass)
{
	m_type = hkClassMember::TYPE_ENUM;
	m_elem.m_enumVariant.m_value = value;
	m_elem.m_enumVariant.m_enum = klass;
}

class hkClass
{
	public:
		const hkClassMember& getDeclaredMember(int i) const { return m_declaredMembers[i]; }
		hkBool32 hasDeclaredDefault(int declaredIndex) const;
		const void* getDeclaredDefault(int declaredIndex) const;
		hkResult getDeclaredDefault(int declaredIndex, hkTypedUnion& value) const;

	protected:
		const char* m_name;
		const hkClass* m_parent;
		int m_objectSize;
		int m_numImplementedInterfaces;
		const class hkClassEnum* m_declaredEnums;
		int m_numDeclaredEnums;
		const class hkClassMember* m_declaredMembers;
		int m_numDeclaredMembers;
		const void* m_defaults;
		const hkCustomAttributes* m_attributes;
		hkUint32 m_flags;
		int m_describedVersion;
};

inline hkBool32 hkClass::hasDeclaredDefault(int declaredIndex) const
{
	if( m_defaults )
	{
		int offset = static_cast<const int*>(m_defaults)[declaredIndex];
		return offset >= 0 || offset == hkClassMember::HK_CLASS_ZERO_DEFAULT;
	}
	return false;
}

hkResult hkClass::getDeclaredDefault(int declaredIndex, hkTypedUnion& value) const
{
	if( hasDeclaredDefault(declaredIndex) )
	{
		hkResult result = HK_SUCCESS;
		int offset = static_cast<const int*>(m_defaults)[declaredIndex];
		const void* defaultPtr = offset == hkClassMember::HK_CLASS_ZERO_DEFAULT
			? s_defaultClassBuffer
			: (static_cast<const char*>(m_defaults) + offset);
		const hkClassMember& mem = getDeclaredMember(declaredIndex);
		if( mem.getType() == hkClassMember::TYPE_POINTER )
		{
			value.setObject( *static_cast<void* const*>(defaultPtr), mem.getClass() );
		}
		else if( mem.getType() == hkClassMember::TYPE_ENUM || mem.getType() == hkClassMember::TYPE_FLAGS )
		{
			const hkClassEnum& e = hkClassMember_getEnumClass(&mem);
			value.setEnum( hkClassMember_getEnumValue(&mem, defaultPtr), &e );
		}
		else
		{
			result = value.setSimple( mem.getType(), defaultPtr );
		}
		return result;
	}
	return HK_FAILURE;
}
}   // namespace ns_hkClass_getDeclaredDefault_hkTypedUnion

// @f4 0x1414fff60  Havok/common/base/reflection/hkClass.cpp:340
namespace ns_hkClass_getSignature {
extern "C" void* hkCrc32StreamWriter_vftable;
extern "C" void hkClass_writeSignature(void* self, void* state);
extern "C" void* hkClass_getParent(void* self);

struct hkClass {
    void* m_name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t m_objectSize;
};

struct State {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" uint32_t hkClass_getSignature(hkClass* self, int signatureFlags)
{
    uint8_t recurse = static_cast<uint8_t>(~signatureFlags) & 1;
    State crc;
    crc.unk08 = 0xffff0001U;
    crc.unk10 = 0xffffffffU;
    crc.vtable = &hkCrc32StreamWriter_vftable;
    if (self != nullptr) {
        do {
            hkClass_writeSignature(self, &crc);
            if (recurse == 0) {
                break;
            }
            self = static_cast<hkClass*>(hkClass_getParent(self));
        } while (self != nullptr);
    }
    return ~crc.unk10;
}
}   // namespace ns_hkClass_getSignature

// @f4 0x1414fffe0  Havok/common/base/reflection/hkClass.cpp:354
int hkClass::getDescribedVersion() const
{
    return m_describedVersion;
}

// @f4 0x141500280  Havok/common/base/reflection/hkClass.cpp:605
namespace ns_hkClass_getAttribute {
struct Part;
#ifdef __clang__
const void* hkCustomAttributes_getAttribute(Part*, const char*)
    __asm__("?hkCustomAttributes_getAttribute@ns_hkClass_getAttribute@@YAHPEAUPart@1@@Z");
#else
int hkCustomAttributes_getAttribute(Part* part);
#endif

// An object with an optional part at +0x40.  src: reasoned name
struct hkClass {
    char unknown000[0x40];
    Part* m_attributes;

#ifdef __clang__
    const void* hkClass_getAttribute(const char* name)
        __asm__("?hkClass_getAttribute@hkClass@ns_hkClass_getAttribute@@QEAAHXZ");
#else
    int hkClass_getAttribute();
#endif
};

#ifdef __clang__
const void* hkClass::hkClass_getAttribute(const char* name)
{
    return m_attributes ? hkCustomAttributes_getAttribute(m_attributes, name) : nullptr;
}
#else
// Hands the part on when there is one.
int hkClass::hkClass_getAttribute()
{
    if (m_attributes)
        return hkCustomAttributes_getAttribute(m_attributes);
    return 0;
}
#endif
}   // namespace ns_hkClass_getAttribute

// @f4 0x1415002a0  Havok/common/base/reflection/hkClass.cpp:610
namespace ns_hkClass_getFlags {
struct hkClass {
    uint64_t m_name;
    uint64_t m_parent;
    uint64_t unk10;
    uint64_t m_declaredEnums;
    uint64_t unk20;
    uint64_t m_declaredMembers;
    uint64_t unk30;
    uint64_t m_defaults;
    uint64_t m_attributes;
    uint8_t unk48;
    void* getFlags();
};

void* hkClass::getFlags() {
    return &unk48;
}
}   // namespace ns_hkClass_getFlags

// @f4 0x1415002b0  Havok/common/base/reflection/hkClass.cpp:615
namespace ns_hkClass_getFlags_2 {
struct hkClass {
    uint64_t m_name;
    uint64_t m_parent;
    uint64_t unk10;
    uint64_t m_declaredEnums;
    uint64_t unk20;
    uint64_t m_declaredMembers;
    uint64_t unk30;
    uint64_t m_defaults;
    uint64_t m_attributes;
    uint8_t unk48;
    void* getFlags();
};

void* hkClass::getFlags() {
    return &unk48;
}
}   // namespace ns_hkClass_getFlags_2

// @f4 0x1415002c0  Havok/common/base/reflection/hkClass.cpp:365
#pragma push_macro("HK_CLASS_ZERO_DEFAULT")


#define HK_CLASS_ZERO_DEFAULT -2

extern const char s_defaultClassBuffer[];   // hkClass zero-default storage


static inline const void* getDefaultPtr(const void* defaults, int offset)
{
    if (offset == HK_CLASS_ZERO_DEFAULT)
        return s_defaultClassBuffer;
    return static_cast<const char*>(defaults) + offset;
}

// src: PC_PDB_2019 0x1415002c0
hkResult hkClass::retrieveMember(int memberIndex, const void*& defaultOut, const hkClassMember*& memberOut) const
{
    int localIndex = memberIndex - getNumMembers();
    const hkClass* c = this;
    while (c)
    {
        localIndex += c->m_numDeclaredMembers;
        if (localIndex >= 0)
        {
            if (c->m_defaults)
            {
                int defaultOffset = static_cast<const int*>(c->m_defaults)[localIndex];
                if (defaultOffset >= 0 || defaultOffset == HK_CLASS_ZERO_DEFAULT)
                {
                    defaultOut = getDefaultPtr(c->m_defaults, defaultOffset);
                    memberOut = &c->m_declaredMembers[localIndex];
                    return HK_SUCCESS;
                }
            }
            return HK_FAILURE;
        }
        c = c->m_parent;
    }
    return HK_FAILURE;
}
#pragma pop_macro("HK_CLASS_ZERO_DEFAULT")

// @f4 0x1415003e0  Havok/common/base/system/io/writer/crc/hkcrcstreamwriter.h:36
namespace ns_hkCrc32StreamWriter_operator_delete {
struct ScriptReference;

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void Reset();
    virtual void Resolve(ScriptReference* reference, uint32_t index);
};

struct ThreadScriptState
{
    uint64_t executionState[11];
    hkMemoryAllocator* dispatcher;
};

struct ScriptReference
{
    void* type;
    uint16_t flags;
    uint16_t index;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);

void hkCrc32StreamWriter_operator_delete(ScriptReference* p, uintptr_t nbytes)
{
    const uint16_t index = p->index;
    if (index != UINT16_MAX)
        nbytes = index;

    ThreadScriptState* thread = static_cast<ThreadScriptState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    thread->dispatcher->Resolve(p, static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkCrc32StreamWriter_operator_delete

// @f4 0x141500450
namespace ns_hkCrcStreamWriter_unsigned_int_3988292384_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkCrcStreamWriterUnsignedInt3988292384; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkCrcStreamWriterUnsignedInt3988292384(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkCrcStreamWriter_unsigned_int_3988292384_scalar_deleting_dtor

// @f4 0x1415004b0
namespace ns_hkCrc32StreamWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkCrc32StreamWriter_scalar_deleting_dtor

// @f4 0x1415005a0  Havok/common/base/reflection/hkCustomAttributes.h:24
namespace ns_hkCustomAttributes_getAttribute {
struct Entry {
    uint64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct hkCustomAttributes {
    Entry* m_attributes;
    int32_t m_numAttributes;
    Entry* getAttribute(void* context) const;
};

int hkString_strCmp(uint64_t key, void* context);

Entry*hkCustomAttributes::getAttribute(void* id) const
{
    int index = 0;
    if (m_numAttributes > 0)
    {
        do
        {
            uint64_t itemOffset = (uint64_t)index * sizeof(Entry);
            char* itemBase = (char*)m_attributes;
            if (hkString_strCmp(*(uint64_t*)(itemBase + itemOffset), id) == 0)
                return (Entry*)((char*)&m_attributes[index] + 8);
            ++index;
        } while (index < m_numAttributes);
    }
    return 0;
}
}   // namespace ns_hkCustomAttributes_getAttribute

// @f4 0x141500680  Havok/common/base/types/hkTypedUnion.inl:161
namespace ns_hkTypedUnion_setEnum {
class hkClassEnum;
// src: reasoned layout: a tagged value (kind 0x18 holds a 32-bit value)
struct hkTypedUnion {
    unsigned int m_type;   // 00
    unsigned int unk04;  // 04
    void* unk08;         // 08
    int m_elem_m_int32;           // 10
    unsigned int unk14;  // 14
    void* m_elem_m_variant_m_class;         // 18
    void setEnum(int value, void* extra);
};

// src: reasoned; sets kind 0x18 with a 32-bit value and the extra pointer. Name unknown.
void hkTypedUnion::setEnum(int val, void* eklass)
{
    m_type = 0x18;
    m_elem_m_int32 = val;
    m_elem_m_variant_m_class = eklass;
}
}   // namespace ns_hkTypedUnion_setEnum

// @f4 0x141500690  Havok/common/base/types/hkTypedUnion.inl:154
namespace ns_hkTypedUnion_setObject {
class hkClass;
// src: reasoned layout: a tagged value (kind 0x14 holds a 64-bit value)
struct hkTypedUnion {
    unsigned int m_type;   // 00
    unsigned int unk04;  // 04
    void* unk08;         // 08
    void* m_elem_m_int64;         // 10
    void* m_elem_m_variant_m_class;         // 18
    void setObject(void* value, void* extra);
};

// src: reasoned; sets kind 0x14 with a pointer-sized value and the extra pointer. Name unknown.
void hkTypedUnion::setObject(void* orig, void* klass)
{
    m_type = 0x14;
    m_elem_m_int64 = orig;
    m_elem_m_variant_m_class = klass;
}
}   // namespace ns_hkTypedUnion_setObject

// @f4 0x1415006a0  Havok/common/base/types/hkTypedUnion.inl:168
namespace ns_hkTypedUnion_setSimple {
// Havok 2014 class-member support types (hkClass.obj).


// Storage large enough for the widest class member type (16 ints = 64 bytes).
union hkTypedUnionStorage  // src: PDB 1.10.155
{
    bool m_bool;
    char m_char;
    int m_int32;
    unsigned int m_uint32;
    __int64 m_int64;
    unsigned __int64 m_uint64;
    float m_float;
    float m_float4[4];
    float m_float12[12];
    float m_float16[16];
    int m_maxSize[16];
};

struct hkTypedUnion  // src: PDB 1.10.155
{
    hkResult* setSimple(hkResult* result, const void* orig, int type);

    int m_type;
    __declspec(align(16)) hkTypedUnionStorage m_elem;
};

struct hkClassMemberTypeProperties  // src: PDB 1.10.155
{
    unsigned char m_type;
    char m_pad[7];
    const char* m_name;
    __int16 m_size;
    __int16 m_align;
};

hkClassMemberTypeProperties* hkClassMember_getClassMemberTypeProperties(int type);  // hkClassMember::getClassMemberTypeProperties  // src: PDB 1.10.155
void* hkString_memCpy(void* dst, const void* src, int size);  // hkString::memCpy  // src: PDB 1.10.155

// hkTypedUnion::setSimple
hkResult* hkTypedUnion::setSimple(hkResult* result, const void* orig, int type)
{
    const hkClassMemberTypeProperties* properties = hkClassMember_getClassMemberTypeProperties(type);

    if (properties->m_size <= 0x40u)
    {
        m_type = type;
        hkString_memCpy(&m_elem, orig, properties->m_size);
        result->m_enum = HK_SUCCESS;
    }
    else
    {
        result->m_enum = HK_FAILURE;
    }
    return result;
}
}   // namespace ns_hkTypedUnion_setSimple
