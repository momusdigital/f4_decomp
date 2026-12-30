// Functions of lib/expat-2.1.0/xmlparse in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include <stddef.h>
#include <string.h>
#include <atomic>
#include <new>
#include <xmmintrin.h>

// @f4 0x142355a60
extern "C" int64_t _time64(int64_t* timer);
extern "C" void srand(uint32_t seed);
extern "C" int rand();

int generate_hash_secret_salt()
{
    int64_t now = _time64(nullptr);
    uint32_t divisor = 0xffffffffu;
    uint32_t seed = (uint32_t)(now % (int64_t)divisor);
    srand(seed);
    return rand();
}

// @f4 0x142355ad0
// Frees each element of an XML parser node list through the owner's callbacks.
// Nodes are 0x28 bytes: next pointer at +0x08, payload pointer at +0x20.
// The owner holds the release callback at +0x28.
// src: PDB 1.10.155 (sub_142355AD0), name reasoned from caller XML_ParserFree

void FreeXmlNodeList(__int64* a1, __int64* a2)  // src: reasoned
{
    __int64* owner = a2;
    __int64* link = a1;
    __int64* node = a1;
    if (a1 == nullptr)
        return;

    do
    {
        link = (__int64*)link[1];                                  // next node
        ((__int64(__fastcall*)(__int64))owner[5])(node[4]);        // release payload
        ((__int64(__fastcall*)(__int64))owner[5])((__int64)node);  // release node
        node = link;
    } while (link != nullptr);
}

// @f4 0x142355b70
namespace ns_XML_SetUserData {
struct TargetStruct
{
    void* unk00;
    void* unk08;
};

extern "C" void XML_SetUserData(TargetStruct* self, void* val)
{
    void* old_val = self->unk00;
    self->unk00 = val;

    if (self->unk08 == old_val)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_XML_SetUserData

// @f4 0x142355b90
namespace ns_XML_GetBase {
struct Obj {
    char m_pad_0x0[0x2b0];
    void* m_value;
};

void* XML_GetBase(Obj* self) { return self->m_value; }
}   // namespace ns_XML_GetBase

// @f4 0x142355ba0
namespace ns_XML_GetSpecifiedAttributeCount {
struct Obj {
    char m_pad[0x2dc];
    int m_value;
};

int XML_GetSpecifiedAttributeCount(Obj* self) { return self->m_value; }
}   // namespace ns_XML_GetSpecifiedAttributeCount

// @f4 0x142355bb0
namespace ns_XML_GetIdAttributeIndex {
struct Obj {
    char m_pad[0x2e0];
    int m_value;
};

int XML_GetIdAttributeIndex(Obj* self) { return self->m_value; }
}   // namespace ns_XML_GetIdAttributeIndex

// @f4 0x142355bc0
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    void* first;
    void* second;
};

// src: reasoned - assigns the record's pair of object pointers.
void SetRecordObjectPair(Record* record, void* first, void* second)
{
    record->first = first;
    record->second = second;
}

// @f4 0x142355bd0
// Object holding a pointer-sized handle at 0x68.
struct HandleHolder {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    uint64_t unk40;  // 0x40
    uint64_t unk48;  // 0x48
    uint64_t unk50;  // 0x50
    uint64_t unk58;  // 0x58
    uint64_t unk60;  // 0x60
    void*    handle; // 0x68
};

void XML_SetStartElementHandler(HandleHolder* object, void* handle)
{
    object->handle = handle;
}

// @f4 0x142355be0
namespace ns_XML_SetEndElementHandler {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* value70;
};

void XML_SetEndElementHandler(Setter* self, void* value) {
    self->value70 = value;
}
}   // namespace ns_XML_SetEndElementHandler

// @f4 0x142355bf0
namespace ns_XML_SetCharacterDataHandler {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* f70;
    void* value78;
};

void XML_SetCharacterDataHandler(Setter* self, void* value) {
    self->value78 = value;
}
}   // namespace ns_XML_SetCharacterDataHandler

// @f4 0x142355c00
namespace ns_XML_SetProcessingInstructionHandler {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void XML_SetProcessingInstructionHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetProcessingInstructionHandler

// @f4 0x142355c10
namespace ns_XML_SetCommentHandler {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void XML_SetCommentHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetCommentHandler

// @f4 0x142355c20
namespace ns_XML_SetCdataSectionHandler {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned __int64 u98;
};

void XML_SetCdataSectionHandler(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u90 = auiArg1;
	apThis->u98 = auiArg2;
}
}   // namespace ns_XML_SetCdataSectionHandler

// @f4 0x142355c30
// mov qword ptr [rcx + 0x90], rdx. // src: reasoned name

void XML_SetStartCdataSectionHandler(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x90) = a2;
}

// @f4 0x142355c40
namespace ns_XML_SetEndCdataSectionHandler {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void XML_SetEndCdataSectionHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetEndCdataSectionHandler

// @f4 0x142355c50
namespace ns_XML_SetDefaultHandler {
struct Object
{
	char pad00[0xa0];
	void* pValue;
	char pada8[0x1a8];
	unsigned char uiValue;
};

void XML_SetDefaultHandler(Object* apThis, void* apValue)
{
	apThis->pValue = apValue;
	apThis->uiValue = 0;
}
}   // namespace ns_XML_SetDefaultHandler

// @f4 0x142355c60
namespace ns_XML_SetDefaultHandlerExpand {
struct Object
{
	char pad00[0xa0];
	void* pValue;
	char pada8[0x1a8];
	unsigned char uiValue;
};

void XML_SetDefaultHandlerExpand(Object* apThis, void* apValue)
{
	apThis->pValue = apValue;
	apThis->uiValue = 1;
}
}   // namespace ns_XML_SetDefaultHandlerExpand

// @f4 0x142355c70
namespace ns_XML_SetDoctypeDeclHandler {
struct Object;

struct Object
{
	char pad00[0xa8];
	unsigned __int64 ua8;
	unsigned __int64 ub0;
};

void XML_SetDoctypeDeclHandler(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->ua8 = auiArg1;
	apThis->ub0 = auiArg2;
}
}   // namespace ns_XML_SetDoctypeDeclHandler

// @f4 0x142355c80
namespace ns_XML_SetStartDoctypeDeclHandler {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void XML_SetStartDoctypeDeclHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetStartDoctypeDeclHandler

// @f4 0x142355c90
namespace ns_XML_SetEndDoctypeDeclHandler {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void XML_SetEndDoctypeDeclHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetEndDoctypeDeclHandler

// @f4 0x142355ca0
namespace ns_XML_SetUnparsedEntityDeclHandler {
struct Obj {
    char m_pad_0x0[0xb8];
    void* m_value;
};

void XML_SetUnparsedEntityDeclHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetUnparsedEntityDeclHandler

// @f4 0x142355cb0
namespace ns_XML_SetNotationDeclHandler {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void XML_SetNotationDeclHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetNotationDeclHandler

// @f4 0x142355cc0
namespace ns_XML_SetNamespaceDeclHandler {
struct Object;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};

void XML_SetNamespaceDeclHandler(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->uc8 = auiArg1;
	apThis->ud0 = auiArg2;
}
}   // namespace ns_XML_SetNamespaceDeclHandler

// @f4 0x142355cd0
namespace ns_XML_SetStartNamespaceDeclHandler {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void XML_SetStartNamespaceDeclHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetStartNamespaceDeclHandler

// @f4 0x142355ce0
namespace ns_XML_SetEndNamespaceDeclHandler {
struct Obj {
    char m_pad_0x0[0xd0];
    void* m_value;
};

void XML_SetEndNamespaceDeclHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetEndNamespaceDeclHandler

// @f4 0x142355cf0
namespace ns_XML_SetNotStandaloneHandler {
struct Obj {
    char m_pad_0x0[0xd8];
    void* m_value;
};

void XML_SetNotStandaloneHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetNotStandaloneHandler

// @f4 0x142355d00
namespace ns_XML_SetExternalEntityRefHandler {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void XML_SetExternalEntityRefHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetExternalEntityRefHandler

// @f4 0x142355d10
// Reasoned: sets the owner at 0xe8 (itself when none is given).
struct XML_SetExternalEntityRefHandlerArg_Object
{
    void XML_SetExternalEntityRefHandlerArg(XML_SetExternalEntityRefHandlerArg_Object* owner);

    uint8_t               unk00[0xe8];
    XML_SetExternalEntityRefHandlerArg_Object* owner; // 0xe8
};

void XML_SetExternalEntityRefHandlerArg_Object::XML_SetExternalEntityRefHandlerArg(XML_SetExternalEntityRefHandlerArg_Object* o)
{
    owner = o ? o : this;
}

// @f4 0x142355d30
namespace ns_XML_SetSkippedEntityHandler {
struct Obj {
    char m_pad_0x0[0xf0];
    void* m_value;
};

void XML_SetSkippedEntityHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetSkippedEntityHandler

// @f4 0x142355d40
namespace ns_XML_SetUnknownEncodingHandler {
struct Object;

struct Object
{
	char pad00[0xf8];
	unsigned __int64 uf8;
	char pad100[0xe8];
	unsigned __int64 u1e8;
};

void XML_SetUnknownEncodingHandler(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->uf8 = auiArg1;
	apThis->u1e8 = auiArg2;
}
}   // namespace ns_XML_SetUnknownEncodingHandler

// @f4 0x142355d50
namespace ns_XML_SetElementDeclHandler {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

void XML_SetElementDeclHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetElementDeclHandler

// @f4 0x142355d60
namespace ns_XML_SetAttlistDeclHandler {
struct Owner {
    void XML_SetAttlistDeclHandler(void* value);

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
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    void* unk108;
};

// Stores the pointer at 0x108.
void Owner::XML_SetAttlistDeclHandler(void* value)
{
    unk108 = value;
}
}   // namespace ns_XML_SetAttlistDeclHandler

// @f4 0x142355d70
namespace ns_XML_SetEntityDeclHandler {
struct Owner
{
    uint8_t unk000[0x110];
    void* target;  // 0x110

    void XML_SetEntityDeclHandler(void* newTarget);
};

// Sets the target pointer.
void Owner::XML_SetEntityDeclHandler(void* newTarget)
{
    target = newTarget;
}
}   // namespace ns_XML_SetEntityDeclHandler

// @f4 0x142355d80
namespace ns_XML_SetXmlDeclHandler {
struct Obj {
    char m_pad_0x0[0x118];
    void* m_value;
};

void XML_SetXmlDeclHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_XML_SetXmlDeclHandler

// @f4 0x142355d90
uint32_t XML_SetParamEntityParsing(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x380);
    if (!(value1 == 1)) {
        if (!(value1 == 3)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x38c) = static_cast<uint32_t>(arg2);
            return 1;
        }
        return 0;
    }
    return 0;
}

// @f4 0x142355db0
uint32_t XML_SetHashSalt(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x380);
    if (!(value1 == 1)) {
        if (!(value1 == 3)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x390) = static_cast<uint32_t>(arg2);
            return 1;
        }
        return 0;
    }
    return 0;
}

// @f4 0x142355f70
struct Actor
{
    uint8_t unknown000[0x220];
    uint32_t state220;
    uint8_t unknown224[0x15c];
    uint32_t state380;
    uint8_t unknown384[4];
    uint8_t flag388;
};

int XML_StopParser(Actor* actor, bool enable)
{
    switch (actor->state380)
    {
    case 2:
        actor->state220 = 0x24;
        return 0;
    case 3:
        if (enable)
        {
            actor->state220 = 0x21;
            return 0;
        }
        actor->state380 = 2;
        return 1;
    default:
        if (enable)
        {
            if (actor->flag388 != 0)
            {
                actor->state220 = 0x25;
                return 0;
            }
            actor->state380 = 3;
            return 1;
        }
        actor->state380 = 2;
        return 1;
    }
}

// @f4 0x142355fe0
namespace ns_XML_GetParsingStatus {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x380];
	unsigned __int64 u380;
};

struct Arg1
{
	unsigned __int64 u0;
};

void XML_GetParsingStatus(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 u3802 = apThis->u380;
	apArg1->u0 = u3802;
}
}   // namespace ns_XML_GetParsingStatus

// @f4 0x142355ff0
namespace ns_XML_GetErrorCode {
struct Obj {
    char m_pad[0x220];
    int m_value;
};

int XML_GetErrorCode(Obj* self) { return self->m_value; }
}   // namespace ns_XML_GetErrorCode

// @f4 0x142356000
// Reasoned: the current read address (base at 0x228 plus the consumed bytes, truncated), or -1 without a base.
struct XML_GetCurrentByteIndex_Reader
{
    int32_t XML_GetCurrentByteIndex() const;

    uint8_t  unk000[0x48];
    uint32_t end;   // 0x48
    uint32_t unk4C;
    uint32_t left;  // 0x50
    uint8_t  unk54[0x1d4];
    uint8_t* base;  // 0x228
};

int32_t XML_GetCurrentByteIndex_Reader::XML_GetCurrentByteIndex() const
{
    if (base)
        return (int32_t)(uintptr_t)(base + (uint32_t)(end - left));
    return -1;
}

// @f4 0x142356020
namespace ns_XML_GetCurrentByteCount {
struct TargetStruct
{
    uint8_t unk00[0x228];
    uint64_t sub_228;
    uint64_t sub_230;
};

extern "C" int64_t XML_GetCurrentByteCount(TargetStruct* self)
{
    if (self->sub_230 != 0)
    {
        if (self->sub_228 != 0)
        {
            return self->sub_230 - self->sub_228;
        }
    }

    return 0;
}
}   // namespace ns_XML_GetCurrentByteCount

// @f4 0x142356040
uint64_t XML_GetInputContext(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x228);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x228);
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
            *reinterpret_cast<uint32_t*>(arg2) = (value3 - value4);
            const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
            *reinterpret_cast<uint32_t*>(arg3) = (value6 - value7);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            return value9;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x1423562b0
char storeRawNames(int64_t);
int doContent(int64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, bool);

int externalEntityContentProcessor(int64_t a1,uint64_t a2,uint64_t a3,uint64_t a4)
{
    char v1;
    struct { int v; } w_v2;

    w_v2.v = doContent(a1,1,*(uint64_t *)(a1 + 0x120),a2,a3,a4, *(char *)(a1 + 900) == '\0');
    if ((w_v2.v == 0) && (v1 = storeRawNames(a1), v1 == '\0')) {
        return 1;
    }
    return w_v2.v;
}

// @f4 0x1423568a0
namespace ns_errorProcessor {
// Same code as 0x142355ff0 (matched). Original name unknown.
struct Obj {
    char m_pad[0x220];
    int m_value;
};

int errorProcessor(Obj* self) { return self->m_value; }
}   // namespace ns_errorProcessor

// @f4 0x1423568b0
// normalizeLines: normalizes CRLF and lone CR line endings to LF in place.
void normalizeLines(char* text)
{
    char* read = text;
    for (;;) {
        if (!*read)
            return;
        if (*read == '\r')
            break;
        ++read;
    }

    char* write = read;
    do {
        if (*read == '\r') {
            *write++ = '\n';
            ++read;
            if (*read == '\n')
                ++read;
        } else {
            *write++ = *read++;
        }
    } while (*read);
    *write = '\0';
}

// @f4 0x142356b80
bool keyeq(const char* left, const char* right)
{
    while (*left == *right)
    {
        if (*left == '\0')
            return true;
        ++left;
        ++right;
    }
    return false;
}

// @f4 0x142356f30
namespace ns_hashTableDestroy {
struct Cls {
    void** data;
    uint8_t unk08[0x8];
    uint64_t count;
    uint8_t unk18[0x8];
    void** vtable;
};

extern "C" void hashTableDestroy(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            void** vt = self->vtable;
            reinterpret_cast<void(*)(void*)>(vt[2])(item);
            ++i;
        } while (i < self->count);
    }
    void** vt = self->vtable;
    reinterpret_cast<void(*)(void*)>(vt[2])(self->data);
}
}   // namespace ns_hashTableDestroy

// @f4 0x142356fa0
namespace ns_hashTableIterInit {
struct SourceStruct {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

struct TargetStruct {
    uint64_t field_0x00;
    uint64_t field_0x08;
};

extern "C" void hashTableIterInit(TargetStruct* a, SourceStruct* b);

void hashTableIterInit(TargetStruct* a, SourceStruct* b) {
    uint64_t unk_field_0x002 = b->unk_field_0x00;
    a->field_0x00 = unk_field_0x002;
    uint64_t rax = b->unk_field_0x10;
    uint64_t rdx = unk_field_0x002 + (rax * 8);
    a->field_0x08 = rdx;
}
}   // namespace ns_hashTableIterInit

// @f4 0x142356fc0
// src: PC_PDB_2019 0x142356fc0
struct Stack
{
    void** sp;                // 0x00
    void** volatile end;      // 0x08
};

void* hashTableIterNext(Stack* self)
{
    while (self->sp != self->end)
    {
        void* v = *self->sp++;
        if (v)
            return v;
    }
    return nullptr;
}

// @f4 0x142357020
namespace ns_poolClear {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};


static inline void Help_1(Object*& apArg1)
{
    apArg1->m8 = apArg1->m0;
    apArg1->m0 = 0;
    apArg1->m20 = 0;
}

int poolClear(Object* apArg1)
{
    if (!apArg1->m8)
    {
        {
            Object*& apArg1_in1 = apArg1;
            apArg1_in1->m8 = apArg1_in1->m0;
            apArg1_in1->m0 = 0;
            apArg1_in1->m20 = 0;
        }
        apArg1->m18 = 0;
        apArg1->m10 = 0;
        return 0;
    }
    if (apArg1->m0 != 0)
    {

        void* value3;
        void* value4;
        auto t1 = apArg1->m0;
        Object2* cur = (Object2*)((t1));
        do
        {
            value3 = cur->m0;
            cur->m0 = apArg1->m8;
            value4 = (&apArg1->m8)[0];
            apArg1->m8 = cur;
            cur = (Object2*)value3;
        } while (cur);
    }
    apArg1->m0 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m18)[0] = 0;
    apArg1->m10 = 0;
    return 0;
}
}   // namespace ns_poolClear

// @f4 0x142357080
namespace ns_poolDestroy {
struct Cls {
    void* head;
    void* unk08;
    uint8_t unk10[0x18];
    void* vtable;
};

extern "C" void poolDestroy(Cls* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            void* next = *static_cast<void**>(node);
            void** vt = static_cast<void**>(self->vtable);
            typedef void (*FreeFn)(void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vt[2]);
            fn(node);
            node = next;
        } while (node != nullptr);
    }
    void* node2 = self->unk08;
    if (node2 != nullptr) {
        do {
            void* next = *static_cast<void**>(node2);
            void** vt = static_cast<void**>(self->vtable);
            typedef void (*FreeFn)(void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vt[2]);
            fn(node2);
            node2 = next;
        } while (node2 != nullptr);
    }
}
}   // namespace ns_poolDestroy

// @f4 0x1423574f0
struct Inner {
    uint8_t pad0[0x150];
    uint32_t offset;
    uint32_t pad154;
    uint32_t count;
};

struct Builder;

extern "C" void build_node(Builder* self, uint32_t zero, void* mem, void** cur, void** extra);

struct Builder {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    void* (*alloc)(int64_t size);
    uint8_t pad18[0x288];
    Inner* inner;
    void* build_model();
};

void* Builder::build_model()
{
    Inner* in = inner;
    void* mem = alloc((int32_t)((in->count << 5) + in->offset));
    if (!mem)
        return nullptr;
    void* endp = (uint8_t*)mem + ((uint64_t)in->count << 5);
    void* cur = (uint8_t*)mem + 0x20;
    build_node(this, 0, mem, &cur, &endp);
    return mem;
}

// @f4 0x142357b40
namespace ns_initializeEncoding {
typedef uint64_t (*HelperCallback_37)(uint64_t, uint64_t, uint64_t);
uint64_t handleUnknownEncoding(uint64_t, uint64_t);

extern unsigned char XmlInitEncodingNS[];
extern unsigned char XmlInitEncoding[];

uint64_t initializeEncoding(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1d0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1c8);
    const uint64_t callResult1 = reinterpret_cast<HelperCallback_37>((value1 != 0) ? reinterpret_cast<uintptr_t>(XmlInitEncodingNS) : reinterpret_cast<uintptr_t>(XmlInitEncoding))((arg1 + 0x128), arg1 + 0x120, value2);
    if (!(static_cast<uint32_t>(callResult1) == 0)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1c8);
    return handleUnknownEncoding(arg1, value4);
}
}   // namespace ns_initializeEncoding

// @f4 0x142358320
namespace ns_poolAppend {
// State of one walk. The layout is offset-derived from what this reads: the value handed to
// the walker on every step, the position the walker reads through, and the result kept for a
// walk that lands where it was meant to.
struct WalkOwner
{
    uint64_t reserved00; // +0x00
    uint64_t reserved08; // +0x08
    uint64_t context;    // +0x10
    void *position;      // +0x18
    void *result;        // +0x20
};

struct Walker;

// Takes one step of a walk. It is given the position to read from and may hand back the
// entry it stopped on through the cursor.
typedef void (*WalkStepFn)(Walker *self, void **cursor, void *wanted, void **position,
                           uint64_t context);

// A walk is driven through a table of entry points; the table itself is the first argument
// of every one of them. Only the step at +0x78 is used here.
struct Walker
{
    void *entries[15]; // +0x00 .. +0x70
    WalkStepFn step;   // +0x78
};

extern "C" {
// Reports whether the walk may be advanced one more step.
bool poolGrow(WalkOwner *owner);
}

// Advances the walk until the cursor reaches the entry we are looking for, and hands back the
// owner's result. A walk that runs out of steps before that has no result.
void *poolAppend(WalkOwner *owner, Walker *walker, void *cursor, void *wanted)
{
    if (owner->position == 0 && !poolGrow(owner)) {
        return 0;
    }

    walker->step(walker, &cursor, wanted, &owner->position, owner->context);

    while (cursor != wanted) {
        if (!poolGrow(owner)) {
            return 0;
        }

        walker->step(walker, &cursor, wanted, &owner->position, owner->context);
    }

    return owner->result;
}
}   // namespace ns_poolAppend

// @f4 0x1423583c0
uint64_t poolGrow(uint64_t);

uint64_t poolCopyString(int64_t argument1,char *argument2)

{
  uint64_t value1;
  char value2;

  do {
    if (*(int64_t *)(argument1 + 0x18) == *(int64_t *)(argument1 + 0x10)) {
      value2 = (char)(poolGrow((uint64_t)(argument1)));
      if (value2 == '\0') {
        return 0;
      }
    }
    **(char **)(argument1 + 0x18) = *argument2;
    *(int64_t *)(argument1 + 0x18) = *(int64_t *)(argument1 + 0x18) + 1;
    value2 = *argument2;
    argument2 = argument2 + 1;
  } while (value2 != '\0');
  value1 = *(uint64_t *)(argument1 + 0x20);
  *(uint64_t *)(argument1 + 0x20) = *(uint64_t *)(argument1 + 0x18);
  return value1;
}

// @f4 0x142358430
namespace ns_poolCopyStringN {
struct Writer {
    uint8_t unk00[0x10];
    uint8_t* cur;
    uint8_t* end;
    uint8_t* unk20;
};

bool poolGrow(Writer* writer);

void* poolCopyStringN(Writer* writer, const uint8_t* src, int count)
{
    if (writer->end == 0 && !poolGrow(writer))
        return 0;

    while (count > 0)
    {
        if (writer->end == writer->cur && !poolGrow(writer))
            return 0;

        *writer->end = *src;
        ++writer->end;
        ++src;
        --count;
    }

    uint8_t* end = writer->end;
    uint8_t* prev = writer->unk20;
    writer->unk20 = end;
    return prev;
}
}   // namespace ns_poolCopyStringN

// @f4 0x1423584c0
namespace ns_poolAppendString {
extern "C" bool poolGrow(void* self);

struct Cls {
    uint8_t unk00[0x10];
    void* begin;
    void* end;
    void* result;
};

extern "C" void* poolAppendString(Cls* self, const char* str)
{
    if (*str != 0) {
        do {
            if (self->end == self->begin) {
                if (!poolGrow(self)) {
                    return nullptr;
                }
            }
            *static_cast<uint8_t*>(self->end) = static_cast<uint8_t>(*str);
            ++str;
            self->end = static_cast<uint8_t*>(self->end) + 1;
        } while (*str != 0);
    }
    return self->result;
}
}   // namespace ns_poolAppendString

// @f4 0x142358520
namespace ns_poolStoreString {
// A chunked read buffer: blocks are linked through their first qword, carry a
// 32-bit payload length at +8, and the payload starts at +0xc.  The reader keeps
// a cursor and the bounds of the current block.  src: modding community
struct ChunkedReadBuffer {
    void* currentBlock;   // +0x00
    void* nextBlock;      // +0x08
    char* blockEnd;       // +0x10
    char* readPos;        // +0x18
    char* blockData;      // +0x20
    void* allocator;      // +0x28
};

extern "C" {
    bool poolGrow(void* buffer);
    void* poolAppend(void* buffer, void* a, void* b, void* c);
}

// poolStoreString: consume one byte from the chunked read buffer.
void* poolStoreString(ChunkedReadBuffer* buffer, void* a, void* b, void* c) {
    if (!poolAppend(buffer, a, b, c))
        return nullptr;
    if (buffer->readPos == buffer->blockEnd && !poolGrow(buffer))
        return nullptr;
    *buffer->readPos = '\0';
    ++buffer->readPos;
    return buffer->blockData;
}
}   // namespace ns_poolStoreString

// @f4 0x142358570
namespace ns_getElementType {
// src: reasoned names from the element type lookup and string pool operations.
struct ENCODING;
struct BLOCK;
struct ATTRIBUTE_ID;
struct DEFAULT_ATTRIBUTE;
struct NAMED;
struct PREFIX;
struct XML_Memory_Handling_Suite;

struct HASH_TABLE {
    NAMED** entries;
    unsigned char power;
    size_t size;
    size_t used;
    const XML_Memory_Handling_Suite* memory;
};

struct STRING_POOL {
    BLOCK* blocks;
    BLOCK* freeBlocks;
    const char* end;
    char* ptr;
    char* start;
    const XML_Memory_Handling_Suite* memory;
};

struct DTD {
    HASH_TABLE generalEntities;
    HASH_TABLE elementTypes;
    HASH_TABLE attributeIds;
    HASH_TABLE prefixes;
    STRING_POOL pool;
};

struct XML_ParserStruct {
    // The parser state preceding the DTD is opaque here.
    std::aligned_storage<0x2a8, 8>::type parserState;
    DTD* dtd;
};

struct ELEMENT_TYPE {
    const char* name;
    PREFIX* prefix;
    const ATTRIBUTE_ID* idAttribute;
    int defaultAttributeCount;
    int defaultAttributeCapacity;
    DEFAULT_ATTRIBUTE* defaultAttributes;
};

extern "C" const char* poolStoreString(STRING_POOL* pool, const ENCODING* encoding,
                                     const char* start, const char* end);
extern "C" ELEMENT_TYPE* lookup_2(XML_ParserStruct* parser, HASH_TABLE* table, const char* name,
                                    size_t createSize);
extern "C" int setElementTypePrefix(XML_ParserStruct* parser, ELEMENT_TYPE* elementType);

// src: reasoned from the element type lookup and initialization.
ELEMENT_TYPE* getElementType(XML_ParserStruct* parser, const ENCODING* encoding, const char* start,
                             const char* end) {
    DTD* dtd = parser->dtd;
    const char* name = poolStoreString(&dtd->pool, encoding, start, end);
    if (!name) {
        return nullptr;
    }

    ELEMENT_TYPE* elementType = lookup_2(parser, &dtd->elementTypes, name, sizeof(ELEMENT_TYPE));
    if (!elementType) {
        return nullptr;
    }

    if (elementType->name != name) {
        dtd->pool.ptr = dtd->pool.start;
    } else {
        dtd->pool.start = dtd->pool.ptr;
        if (!setElementTypePrefix(parser, elementType)) {
            return nullptr;
        }
    }
    return elementType;
}
}   // namespace ns_getElementType

// @f4 0x1423587e0
namespace ns_XML_SetBase {
extern "C" void* poolCopyString(void* self);

struct Cls {
    uint8_t unk00[0x2a8];
    void* ptr2a8;
    void* ptr2b0;
};

extern "C" int XML_SetBase(Cls* self, void* arg)
{
    if (arg != nullptr) {
        void* result = poolCopyString(static_cast<uint8_t*>(self->ptr2a8) + 0xa0);
        if (result == nullptr) {
            return 0;
        }
        self->ptr2b0 = result;
        return 1;
    }
    self->ptr2b0 = nullptr;
    return 1;
}
}   // namespace ns_XML_SetBase

// @f4 0x142359d30
extern "C" int generate_hash_secret_salt(void* self);
extern "C" bool setContext(void* self, const char* name);

extern "C" bool startParsing(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<int*>(p + 0x390) == 0) {
        *reinterpret_cast<int*>(p + 0x390) = generate_hash_secret_salt(self);
    }
    if (p[0x1D0] != 0) {
        return setContext(self, "xml=http://www.w3.org/XML/1998/namespace");
    }
    return true;
}

// @f4 0x14235a8e0
namespace ns_externalEntityInitProcessor2 {
struct ResolveHost;
typedef int (*ResolveHandler)(ResolveHost* host, uint64_t key, uint64_t expected, uint64_t* out);

struct ResolveOps;
typedef int (*ResolveCall)(ResolveOps* ops, uint64_t key, uint64_t expected, uint64_t* value);
struct ResolveOps {
    void* reserved;
    ResolveCall resolve;       // +8
};

struct ResolveHost {
    uint8_t pad0[0x120];
    ResolveOps* ops;           // +0x120
    uint8_t pad1[0xf0];
    ResolveHandler handler;    // +0x218
    uint8_t pad2[0x8];
    uint64_t lastKey;          // +0x228
    uint8_t pad3[0x154];
    uint8_t locked;            // +0x384
};

extern int externalEntityInitProcessor3(ResolveHost* host, uint64_t key, uint64_t expected, uint64_t* out);

int externalEntityInitProcessor2(ResolveHost* self, uint64_t key, uint64_t expected, uint64_t* out)
{
    uint64_t value = key;
    int status = self->ops->resolve(self->ops, key, expected, &value);
    switch (status) {
    case 14:
        key = value;
        if (key == expected) {
            if (!self->locked) {
                *out = key;
                return 0;
            }
        }
        break;
    case -1:
        if (!self->locked) {
            *out = key;
            return 0;
        }
        self->lastKey = key;
        return 5;
    case -2:
        if (!self->locked) {
            *out = key;
            return 0;
        }
        self->lastKey = key;
        return 6;
    }
    self->handler = externalEntityInitProcessor3;
    return externalEntityInitProcessor3(self, key, expected, out);
}
}   // namespace ns_externalEntityInitProcessor2

// @f4 0x14235b4b0
namespace ns_externalEntityInitProcessor {
extern "C" int initializeEncoding(void* self, void* a, void* b, void* c);
extern "C" void externalEntityInitProcessor2(void* self, void* a, void* b, void* c);

struct Cls {
    uint8_t unk00[0x218];
    void* fn218;
};

extern "C" void externalEntityInitProcessor(Cls* self, void* a, void* b, void* c)
{
    if (initializeEncoding(self, a, b, c) == 0) {
        self->fn218 = &externalEntityInitProcessor2;
        externalEntityInitProcessor2(self, a, b, c);
    }
}
}   // namespace ns_externalEntityInitProcessor

// @f4 0x14235c0c0
char storeRawNames(int64_t);
int doContent(int64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, bool);

int contentProcessor(int64_t a1,uint64_t a2,uint64_t a3,uint64_t a4)
{
    char v1;
    struct { int v; } w_v2;

    w_v2.v = doContent(a1,0,*(uint64_t *)(a1 + 0x120),a2,a3,a4, *(char *)(a1 + 900) == '\0');
    if ((w_v2.v == 0) && (v1 = storeRawNames(a1), v1 == '\0')) {
        return 1;
    }
    return w_v2.v;
}

// @f4 0x14235da10
namespace ns_prologProcessor {
// src: reasoned
struct Impl {
    int (*pfnSlot0)(Impl* self, uint64_t a, uint64_t b, uint64_t* pOut);
};
struct Obj {
    char pad[0x120];
    Impl* pImpl;
    char pad2[0x384 - 0x128];
    bool bFlag;
};

uint64_t doProlog(Obj* self, Impl* pImpl, uint64_t a, uint64_t b, int r, uint64_t tmp, uint64_t c, bool flag);

// src: reasoned
uint64_t prologProcessor(Obj* self, uint64_t a, uint64_t b, uint64_t c) {
    uint64_t tmp = a;
    int r = self->pImpl->pfnSlot0(self->pImpl, a, b, &tmp);
    return doProlog(self, self->pImpl, a, b, r, tmp, c, !self->bFlag);
}
}   // namespace ns_prologProcessor

// @f4 0x14235dc90
namespace ns_prologInitProcessor {
struct Object;

typedef void (*Callback)(Object* object, void* a, void* b, void* c);

struct Object
{
    char pad000[0x218];
    Callback callback;    // 0x218

    void prologInitProcessor(void* a, void* b, void* c);
};

int initializeEncoding(Object* object);
void prologProcessor(Object* object, void* a, void* b, void* c);

void Object::prologInitProcessor(void* a, void* b, void* c)
{
    if (!initializeEncoding(this))
    {
        callback = prologProcessor;
        prologProcessor(this, a, b, c);
    }
}
}   // namespace ns_prologInitProcessor

// @f4 0x14235ddf0
#pragma push_macro("FASTCALL")
#pragma push_macro("PTRCALL")
#pragma push_macro("PTRFASTCALL")
#pragma push_macro("XMLCALL")
#pragma push_macro("XML_DTD")
#pragma push_macro("XML_FALSE")
#pragma push_macro("XML_N_LITERAL_TYPES")
#pragma push_macro("XML_N_STATES")
#pragma push_macro("XML_TRUE")
#pragma push_macro("attlistDeclHandler")
#pragma push_macro("buffer")
#pragma push_macro("bufferEnd")
#pragma push_macro("bufferPtr")
#pragma push_macro("characterDataHandler")
#pragma push_macro("commentHandler")
#pragma push_macro("curBase")
#pragma push_macro("declAttributeId")
#pragma push_macro("declAttributeIsCdata")
#pragma push_macro("declAttributeIsId")
#pragma push_macro("declAttributeType")
#pragma push_macro("declElementType")
#pragma push_macro("declEntity")
#pragma push_macro("declNotationName")
#pragma push_macro("declNotationPublicId")
#pragma push_macro("defaultExpandInternalEntities")
#pragma push_macro("defaultHandler")
#pragma push_macro("doctypeName")
#pragma push_macro("doctypePubid")
#pragma push_macro("doctypeSysid")
#pragma push_macro("elementDeclHandler")
#pragma push_macro("encoding")
#pragma push_macro("endCdataSectionHandler")
#pragma push_macro("endDoctypeDeclHandler")
#pragma push_macro("endElementHandler")
#pragma push_macro("endNamespaceDeclHandler")
#pragma push_macro("entityDeclHandler")
#pragma push_macro("errorCode")
#pragma push_macro("eventEndPtr")
#pragma push_macro("eventPtr")
#pragma push_macro("externalEntityRefHandler")
#pragma push_macro("externalEntityRefHandlerArg")
#pragma push_macro("handlerArg")
#pragma push_macro("hash_secret_salt")
#pragma push_macro("inheritedBindings")
#pragma push_macro("initEncoding")
#pragma push_macro("isParamEntity")
#pragma push_macro("nSpecifiedAtts")
#pragma push_macro("notStandaloneHandler")
#pragma push_macro("notationDeclHandler")
#pragma push_macro("openInternalEntities")
#pragma push_macro("paramEntityParsing")
#pragma push_macro("parentParser")
#pragma push_macro("parseEndByteIndex")
#pragma push_macro("parseEndPtr")
#pragma push_macro("position")
#pragma push_macro("positionPtr")
#pragma push_macro("processingInstructionHandler")
#pragma push_macro("processor")
#pragma push_macro("prologState")
#pragma push_macro("protocolEncodingName")
#pragma push_macro("ps_parsing")
#pragma push_macro("skippedEntityHandler")
#pragma push_macro("startCdataSectionHandler")
#pragma push_macro("startDoctypeDeclHandler")
#pragma push_macro("startElementHandler")
#pragma push_macro("startNamespaceDeclHandler")
#pragma push_macro("tagLevel")
#pragma push_macro("tagStack")
#pragma push_macro("tempPool")
#pragma push_macro("unknownEncodingData")
#pragma push_macro("unknownEncodingMem")
#pragma push_macro("unknownEncodingRelease")
#pragma push_macro("unparsedEntityDeclHandler")
#pragma push_macro("useForeignDTD")
#pragma push_macro("userData")
#pragma push_macro("xmlDeclHandler")
namespace ns_parserInit {
/* expat 2.1.0, xmlparse.c: parserInit, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */


// src: expat 2.1.0 winconfig.h
#define XML_DTD 1

// src: expat 2.1.0 expat_external.h
#define XMLCALL __cdecl
typedef char XML_Char;
typedef long XML_Index;
typedef unsigned long XML_Size;

// src: expat 2.1.0 expat.h
struct XML_ParserStruct;
typedef struct XML_ParserStruct *XML_Parser;
typedef unsigned char XML_Bool;
#define XML_TRUE   ((XML_Bool) 1)
#define XML_FALSE  ((XML_Bool) 0)

enum XML_Error {
  XML_ERROR_NONE,
  XML_ERROR_NO_MEMORY,
  XML_ERROR_SYNTAX,
  XML_ERROR_NO_ELEMENTS,
  XML_ERROR_INVALID_TOKEN,
  XML_ERROR_UNCLOSED_TOKEN,
  XML_ERROR_PARTIAL_CHAR,
  XML_ERROR_TAG_MISMATCH,
  XML_ERROR_DUPLICATE_ATTRIBUTE,
  XML_ERROR_JUNK_AFTER_DOC_ELEMENT,
  XML_ERROR_PARAM_ENTITY_REF,
  XML_ERROR_UNDEFINED_ENTITY,
  XML_ERROR_RECURSIVE_ENTITY_REF,
  XML_ERROR_ASYNC_ENTITY,
  XML_ERROR_BAD_CHAR_REF,
  XML_ERROR_BINARY_ENTITY_REF,
  XML_ERROR_ATTRIBUTE_EXTERNAL_ENTITY_REF,
  XML_ERROR_MISPLACED_XML_PI,
  XML_ERROR_UNKNOWN_ENCODING,
  XML_ERROR_INCORRECT_ENCODING,
  XML_ERROR_UNCLOSED_CDATA_SECTION,
  XML_ERROR_EXTERNAL_ENTITY_HANDLING,
  XML_ERROR_NOT_STANDALONE,
  XML_ERROR_UNEXPECTED_STATE,
  XML_ERROR_ENTITY_DECLARED_IN_PE,
  XML_ERROR_FEATURE_REQUIRES_XML_DTD,
  XML_ERROR_CANT_CHANGE_FEATURE_ONCE_PARSING,
  /* Added in 1.95.7. */
  XML_ERROR_UNBOUND_PREFIX,
  /* Added in 1.95.8. */
  XML_ERROR_UNDECLARING_PREFIX,
  XML_ERROR_INCOMPLETE_PE,
  XML_ERROR_XML_DECL,
  XML_ERROR_TEXT_DECL,
  XML_ERROR_PUBLICID,
  XML_ERROR_SUSPENDED,
  XML_ERROR_NOT_SUSPENDED,
  XML_ERROR_ABORTED,
  XML_ERROR_FINISHED,
  XML_ERROR_SUSPEND_PE,
  /* Added in 2.0. */
  XML_ERROR_RESERVED_PREFIX_XML,
  XML_ERROR_RESERVED_PREFIX_XMLNS,
  XML_ERROR_RESERVED_NAMESPACE_URI
};

enum XML_Content_Type {
  XML_CTYPE_EMPTY = 1,
  XML_CTYPE_ANY,
  XML_CTYPE_MIXED,
  XML_CTYPE_NAME,
  XML_CTYPE_CHOICE,
  XML_CTYPE_SEQ
};

enum XML_Content_Quant {
  XML_CQUANT_NONE,
  XML_CQUANT_OPT,
  XML_CQUANT_REP,
  XML_CQUANT_PLUS
};
typedef struct XML_cp XML_Content;

typedef void (XMLCALL *XML_ElementDeclHandler) (void *userData,
                                                const XML_Char *name,
                                                XML_Content *model);

typedef void (XMLCALL *XML_AttlistDeclHandler) (
                                    void            *userData,
                                    const XML_Char  *elname,
                                    const XML_Char  *attname,
                                    const XML_Char  *att_type,
                                    const XML_Char  *dflt,
                                    int              isrequired);

typedef void (XMLCALL *XML_XmlDeclHandler) (void           *userData,
                                            const XML_Char *version,
                                            const XML_Char *encoding,
                                            int             standalone);

typedef struct {
  void *(*malloc_fcn)(size_t size);
  void *(*realloc_fcn)(void *ptr, size_t size);
  void (*free_fcn)(void *ptr);
} XML_Memory_Handling_Suite;

typedef void (XMLCALL *XML_StartElementHandler) (void *userData,
                                                 const XML_Char *name,
                                                 const XML_Char **atts);

typedef void (XMLCALL *XML_EndElementHandler) (void *userData,
                                               const XML_Char *name);

typedef void (XMLCALL *XML_CharacterDataHandler) (void *userData,
                                                  const XML_Char *s,
                                                  int len);

typedef void (XMLCALL *XML_ProcessingInstructionHandler) (
                                                void *userData,
                                                const XML_Char *target,
                                                const XML_Char *data);

typedef void (XMLCALL *XML_CommentHandler) (void *userData,
                                            const XML_Char *data);
typedef void (XMLCALL *XML_StartCdataSectionHandler) (void *userData);
typedef void (XMLCALL *XML_EndCdataSectionHandler) (void *userData);

typedef void (XMLCALL *XML_DefaultHandler) (void *userData,
                                            const XML_Char *s,
                                            int len);

typedef void (XMLCALL *XML_StartDoctypeDeclHandler) (
                                            void *userData,
                                            const XML_Char *doctypeName,
                                            const XML_Char *sysid,
                                            const XML_Char *pubid,
                                            int has_internal_subset);
typedef void (XMLCALL *XML_EndDoctypeDeclHandler)(void *userData);

typedef void (XMLCALL *XML_EntityDeclHandler) (
                              void *userData,
                              const XML_Char *entityName,
                              int is_parameter_entity,
                              const XML_Char *value,
                              int value_length,
                              const XML_Char *base,
                              const XML_Char *systemId,
                              const XML_Char *publicId,
                              const XML_Char *notationName);

typedef void (XMLCALL *XML_UnparsedEntityDeclHandler) (
                                    void *userData,
                                    const XML_Char *entityName,
                                    const XML_Char *base,
                                    const XML_Char *systemId,
                                    const XML_Char *publicId,
                                    const XML_Char *notationName);

typedef void (XMLCALL *XML_NotationDeclHandler) (
                                    void *userData,
                                    const XML_Char *notationName,
                                    const XML_Char *base,
                                    const XML_Char *systemId,
                                    const XML_Char *publicId);

typedef void (XMLCALL *XML_StartNamespaceDeclHandler) (
                                    void *userData,
                                    const XML_Char *prefix,
                                    const XML_Char *uri);

typedef void (XMLCALL *XML_EndNamespaceDeclHandler) (
                                    void *userData,
                                    const XML_Char *prefix);
typedef int (XMLCALL *XML_NotStandaloneHandler) (void *userData);

typedef int (XMLCALL *XML_ExternalEntityRefHandler) (
                                    XML_Parser parser,
                                    const XML_Char *context,
                                    const XML_Char *base,
                                    const XML_Char *systemId,
                                    const XML_Char *publicId);

typedef void (XMLCALL *XML_SkippedEntityHandler) (
                                    void *userData,
                                    const XML_Char *entityName,
                                    int is_parameter_entity);

typedef struct {
  int map[256];
  void *data;
  int (XMLCALL *convert)(void *data, const char *s);
  void (XMLCALL *release)(void *data);
} XML_Encoding;

typedef int (XMLCALL *XML_UnknownEncodingHandler) (
                                    void *encodingHandlerData,
                                    const XML_Char *name,
                                    XML_Encoding *info);

enum XML_Parsing {
  XML_INITIALIZED,
  XML_PARSING,
  XML_FINISHED,
  XML_SUSPENDED
};

typedef struct {
  enum XML_Parsing parsing;
  XML_Bool finalBuffer;
} XML_ParsingStatus;

enum XML_ParamEntityParsing {
  XML_PARAM_ENTITY_PARSING_NEVER,
  XML_PARAM_ENTITY_PARSING_UNLESS_STANDALONE,
  XML_PARAM_ENTITY_PARSING_ALWAYS
};

// src: expat 2.1.0 internal.h
#define FASTCALL
#define PTRCALL
#define PTRFASTCALL

// src: expat 2.1.0 xmltok.h
#define XML_N_STATES 4
#define XML_N_LITERAL_TYPES 2

typedef struct position {
  /* first line and first column are 0 not 1 */
  XML_Size lineNumber;
  XML_Size columnNumber;
} POSITION;

typedef struct {
  const char *name;
  const char *valuePtr;
  const char *valueEnd;
  char normalized;
} ATTRIBUTE;
struct encoding;
typedef struct encoding ENCODING;

typedef int (PTRCALL *SCANNER)(const ENCODING *,
                               const char *,
                               const char *,
                               const char **);

struct encoding {
  SCANNER scanners[XML_N_STATES];
  SCANNER literalScanners[XML_N_LITERAL_TYPES];
  int (PTRCALL *sameName)(const ENCODING *,
                          const char *,
                          const char *);
  int (PTRCALL *nameMatchesAscii)(const ENCODING *,
                                  const char *,
                                  const char *,
                                  const char *);
  int (PTRFASTCALL *nameLength)(const ENCODING *, const char *);
  const char *(PTRFASTCALL *skipS)(const ENCODING *, const char *);
  int (PTRCALL *getAtts)(const ENCODING *enc,
                         const char *ptr,
                         int attsMax,
                         ATTRIBUTE *atts);
  int (PTRFASTCALL *charRefNumber)(const ENCODING *enc, const char *ptr);
  int (PTRCALL *predefinedEntityName)(const ENCODING *,
                                      const char *,
                                      const char *);
  void (PTRCALL *updatePosition)(const ENCODING *,
                                 const char *ptr,
                                 const char *end,
                                 POSITION *);
  int (PTRCALL *isPublicId)(const ENCODING *enc,
                            const char *ptr,
                            const char *end,
                            const char **badPtr);
  void (PTRCALL *utf8Convert)(const ENCODING *enc,
                              const char **fromP,
                              const char *fromLim,
                              char **toP,
                              const char *toLim);
  void (PTRCALL *utf16Convert)(const ENCODING *enc,
                               const char **fromP,
                               const char *fromLim,
                               unsigned short **toP,
                               const unsigned short *toLim);
  int minBytesPerChar;
  char isUtf8;
  char isUtf16;
};

typedef struct {
  ENCODING initEnc;
  const ENCODING **encPtr;
} INIT_ENCODING;
// XmlInitEncoding (src: expat 2.1.0 xmltok.h), declared and called through its placeholder XmlInitEncoding: the shared symbol map does not name it
int XmlInitEncoding(INIT_ENCODING *, const ENCODING **, const char *name);

// src: expat 2.1.0 xmlrole.h
typedef struct prolog_state {
  int (PTRCALL *handler) (struct prolog_state *state,
                          int tok,
                          const char *ptr,
                          const char *end,
                          const ENCODING *enc);
  unsigned level;
  int role_none;
  unsigned includeLevel;
  int documentEntity;
  int inEntityValue;
} PROLOG_STATE;
// XmlPrologStateInit (src: expat 2.1.0 xmlrole.h), declared and called through its placeholder XmlPrologStateInit: the shared symbol map does not name it
void XmlPrologStateInit(PROLOG_STATE *);

// src: expat 2.1.0 xmlparse.c
typedef const XML_Char *KEY;

typedef struct {
  KEY name;
} NAMED;

typedef struct {
  NAMED **v;
  unsigned char power;
  size_t size;
  size_t used;
  const XML_Memory_Handling_Suite *mem;
} HASH_TABLE;

typedef struct binding {
  struct prefix *prefix;
  struct binding *nextTagBinding;
  struct binding *prevPrefixBinding;
  const struct attribute_id *attId;
  XML_Char *uri;
  int uriLen;
  int uriAlloc;
} BINDING;

typedef struct prefix {
  const XML_Char *name;
  BINDING *binding;
} PREFIX;

typedef struct {
  const XML_Char *str;
  const XML_Char *localPart;
  const XML_Char *prefix;
  int strLen;
  int uriLen;
  int prefixLen;
} TAG_NAME;

typedef struct tag {
  struct tag *parent;           /* parent of this element */
  const char *rawName;          /* tagName in the original encoding */
  int rawNameLength;
  TAG_NAME name;                /* tagName in the API encoding */
  char *buf;                    /* buffer for name components */
  char *bufEnd;                 /* end of the buffer */
  BINDING *bindings;
} TAG;

typedef struct {
  const XML_Char *name;
  const XML_Char *textPtr;
  int textLen;                  /* length in XML_Chars */
  int processed;                /* # of processed bytes - when suspended */
  const XML_Char *systemId;
  const XML_Char *base;
  const XML_Char *publicId;
  const XML_Char *notation;
  XML_Bool open;
  XML_Bool is_param;
  XML_Bool is_internal; /* true if declared in internal subset outside PE */
} ENTITY;

typedef struct {
  enum XML_Content_Type         type;
  enum XML_Content_Quant        quant;
  const XML_Char *              name;
  int                           firstchild;
  int                           lastchild;
  int                           childcnt;
  int                           nextsib;
} CONTENT_SCAFFOLD;

typedef struct block {
  struct block *next;
  int size;
  XML_Char s[1];
} BLOCK;

typedef struct {
  BLOCK *blocks;
  BLOCK *freeBlocks;
  const XML_Char *end;
  XML_Char *ptr;
  XML_Char *start;
  const XML_Memory_Handling_Suite *mem;
} STRING_POOL;

typedef struct attribute_id {
  XML_Char *name;
  PREFIX *prefix;
  XML_Bool maybeTokenized;
  XML_Bool xmlns;
} ATTRIBUTE_ID;

typedef struct {
  const ATTRIBUTE_ID *id;
  XML_Bool isCdata;
  const XML_Char *value;
} DEFAULT_ATTRIBUTE;

typedef struct {
  unsigned long version;
  unsigned long hash;
  const XML_Char *uriName;
} NS_ATT;

typedef struct {
  const XML_Char *name;
  PREFIX *prefix;
  const ATTRIBUTE_ID *idAtt;
  int nDefaultAtts;
  int allocDefaultAtts;
  DEFAULT_ATTRIBUTE *defaultAtts;
} ELEMENT_TYPE;

typedef struct {
  HASH_TABLE generalEntities;
  HASH_TABLE elementTypes;
  HASH_TABLE attributeIds;
  HASH_TABLE prefixes;
  STRING_POOL pool;
  STRING_POOL entityValuePool;
  /* false once a parameter entity reference has been skipped */
  XML_Bool keepProcessing;
  /* true once an internal or external PE reference has been encountered;
     this includes the reference to an external subset */
  XML_Bool hasParamEntityRefs;
  XML_Bool standalone;
  /* indicates if external PE has been read */
  XML_Bool paramEntityRead;
  HASH_TABLE paramEntities;
  PREFIX defaultPrefix;
  /* === scaffolding for building content model === */
  XML_Bool in_eldecl;
  CONTENT_SCAFFOLD *scaffold;
  unsigned contentStringLen;
  unsigned scaffSize;
  unsigned scaffCount;
  int scaffLevel;
  int *scaffIndex;
} DTD;

typedef struct open_internal_entity {
  const char *internalEventPtr;
  const char *internalEventEndPtr;
  struct open_internal_entity *next;
  ENTITY *entity;
  int startTagLevel;
  XML_Bool betweenDecl; /* WFC: PE Between Declarations */
} OPEN_INTERNAL_ENTITY;

typedef enum XML_Error PTRCALL Processor(XML_Parser parser,
                                         const char *start,
                                         const char *end,
                                         const char **endPtr);
/* expat declares prologInitProcessor static (file-local); the game keeps it as a function of its own, so it is declared here without static, because C cannot declare a static function without its body. */
// prologInitProcessor (src: expat 2.1.0 xmlparse.c), declared and used through its placeholder prologInitProcessor: the shared symbol map does not name it
Processor prologInitProcessor;

/* expat declares poolCopyString static (file-local); the game calls it out of line, so it is declared here without static, because C cannot declare a static function without its body. */
// poolCopyString (src: expat 2.1.0 xmlparse.c), declared and called through its placeholder poolCopyString: the shared symbol map does not name it
const XML_Char * FASTCALL
poolCopyString(STRING_POOL *pool, const XML_Char *s);

struct XML_ParserStruct {
  /* The first member must be userData so that the XML_GetUserData
     macro works. */
  void *m_userData;
  void *m_handlerArg;
  char *m_buffer;
  const XML_Memory_Handling_Suite m_mem;
  /* first character to be parsed */
  const char *m_bufferPtr;
  /* past last character to be parsed */
  char *m_bufferEnd;
  /* allocated end of buffer */
  const char *m_bufferLim;
  XML_Index m_parseEndByteIndex;
  const char *m_parseEndPtr;
  XML_Char *m_dataBuf;
  XML_Char *m_dataBufEnd;
  XML_StartElementHandler m_startElementHandler;
  XML_EndElementHandler m_endElementHandler;
  XML_CharacterDataHandler m_characterDataHandler;
  XML_ProcessingInstructionHandler m_processingInstructionHandler;
  XML_CommentHandler m_commentHandler;
  XML_StartCdataSectionHandler m_startCdataSectionHandler;
  XML_EndCdataSectionHandler m_endCdataSectionHandler;
  XML_DefaultHandler m_defaultHandler;
  XML_StartDoctypeDeclHandler m_startDoctypeDeclHandler;
  XML_EndDoctypeDeclHandler m_endDoctypeDeclHandler;
  XML_UnparsedEntityDeclHandler m_unparsedEntityDeclHandler;
  XML_NotationDeclHandler m_notationDeclHandler;
  XML_StartNamespaceDeclHandler m_startNamespaceDeclHandler;
  XML_EndNamespaceDeclHandler m_endNamespaceDeclHandler;
  XML_NotStandaloneHandler m_notStandaloneHandler;
  XML_ExternalEntityRefHandler m_externalEntityRefHandler;
  XML_Parser m_externalEntityRefHandlerArg;
  XML_SkippedEntityHandler m_skippedEntityHandler;
  XML_UnknownEncodingHandler m_unknownEncodingHandler;
  XML_ElementDeclHandler m_elementDeclHandler;
  XML_AttlistDeclHandler m_attlistDeclHandler;
  XML_EntityDeclHandler m_entityDeclHandler;
  XML_XmlDeclHandler m_xmlDeclHandler;
  const ENCODING *m_encoding;
  INIT_ENCODING m_initEncoding;
  const ENCODING *m_internalEncoding;
  const XML_Char *m_protocolEncodingName;
  XML_Bool m_ns;
  XML_Bool m_ns_triplets;
  void *m_unknownEncodingMem;
  void *m_unknownEncodingData;
  void *m_unknownEncodingHandlerData;
  void (XMLCALL *m_unknownEncodingRelease)(void *);
  PROLOG_STATE m_prologState;
  Processor *m_processor;
  enum XML_Error m_errorCode;
  const char *m_eventPtr;
  const char *m_eventEndPtr;
  const char *m_positionPtr;
  OPEN_INTERNAL_ENTITY *m_openInternalEntities;
  OPEN_INTERNAL_ENTITY *m_freeInternalEntities;
  XML_Bool m_defaultExpandInternalEntities;
  int m_tagLevel;
  ENTITY *m_declEntity;
  const XML_Char *m_doctypeName;
  const XML_Char *m_doctypeSysid;
  const XML_Char *m_doctypePubid;
  const XML_Char *m_declAttributeType;
  const XML_Char *m_declNotationName;
  const XML_Char *m_declNotationPublicId;
  ELEMENT_TYPE *m_declElementType;
  ATTRIBUTE_ID *m_declAttributeId;
  XML_Bool m_declAttributeIsCdata;
  XML_Bool m_declAttributeIsId;
  DTD *m_dtd;
  const XML_Char *m_curBase;
  TAG *m_tagStack;
  TAG *m_freeTagList;
  BINDING *m_inheritedBindings;
  BINDING *m_freeBindingList;
  int m_attsSize;
  int m_nSpecifiedAtts;
  int m_idAttIndex;
  ATTRIBUTE *m_atts;
  NS_ATT *m_nsAtts;
  unsigned long m_nsAttsVersion;
  unsigned char m_nsAttsPower;
  POSITION m_position;
  STRING_POOL m_tempPool;
  STRING_POOL m_temp2Pool;
  char *m_groupConnector;
  unsigned int m_groupSize;
  XML_Char m_namespaceSeparator;
  XML_Parser m_parentParser;
  XML_ParsingStatus m_parsingStatus;
  XML_Bool m_isParamEntity;
  XML_Bool m_useForeignDTD;
  enum XML_ParamEntityParsing m_paramEntityParsing;
  unsigned long m_hash_secret_salt;
};
#define userData (parser->m_userData)
#define handlerArg (parser->m_handlerArg)
#define startElementHandler (parser->m_startElementHandler)
#define endElementHandler (parser->m_endElementHandler)
#define characterDataHandler (parser->m_characterDataHandler)
#define processingInstructionHandler (parser->m_processingInstructionHandler)
#define commentHandler (parser->m_commentHandler)
#define startCdataSectionHandler (parser->m_startCdataSectionHandler)
#define endCdataSectionHandler (parser->m_endCdataSectionHandler)
#define defaultHandler (parser->m_defaultHandler)
#define startDoctypeDeclHandler (parser->m_startDoctypeDeclHandler)
#define endDoctypeDeclHandler (parser->m_endDoctypeDeclHandler)
#define unparsedEntityDeclHandler (parser->m_unparsedEntityDeclHandler)
#define notationDeclHandler (parser->m_notationDeclHandler)
#define startNamespaceDeclHandler (parser->m_startNamespaceDeclHandler)
#define endNamespaceDeclHandler (parser->m_endNamespaceDeclHandler)
#define notStandaloneHandler (parser->m_notStandaloneHandler)
#define externalEntityRefHandler (parser->m_externalEntityRefHandler)
#define externalEntityRefHandlerArg (parser->m_externalEntityRefHandlerArg)
#define skippedEntityHandler (parser->m_skippedEntityHandler)
#define elementDeclHandler (parser->m_elementDeclHandler)
#define attlistDeclHandler (parser->m_attlistDeclHandler)
#define entityDeclHandler (parser->m_entityDeclHandler)
#define xmlDeclHandler (parser->m_xmlDeclHandler)
#define encoding (parser->m_encoding)
#define initEncoding (parser->m_initEncoding)
#define unknownEncodingMem (parser->m_unknownEncodingMem)
#define unknownEncodingData (parser->m_unknownEncodingData)
#define unknownEncodingRelease (parser->m_unknownEncodingRelease)
#define protocolEncodingName (parser->m_protocolEncodingName)
#define prologState (parser->m_prologState)
#define processor (parser->m_processor)
#define errorCode (parser->m_errorCode)
#define eventPtr (parser->m_eventPtr)
#define eventEndPtr (parser->m_eventEndPtr)
#define positionPtr (parser->m_positionPtr)
#define position (parser->m_position)
#define openInternalEntities (parser->m_openInternalEntities)
#define defaultExpandInternalEntities (parser->m_defaultExpandInternalEntities)
#define tagLevel (parser->m_tagLevel)
#define buffer (parser->m_buffer)
#define bufferPtr (parser->m_bufferPtr)
#define bufferEnd (parser->m_bufferEnd)
#define parseEndByteIndex (parser->m_parseEndByteIndex)
#define parseEndPtr (parser->m_parseEndPtr)
#define curBase (parser->m_curBase)
#define declEntity (parser->m_declEntity)
#define doctypeName (parser->m_doctypeName)
#define doctypeSysid (parser->m_doctypeSysid)
#define doctypePubid (parser->m_doctypePubid)
#define declAttributeType (parser->m_declAttributeType)
#define declNotationName (parser->m_declNotationName)
#define declNotationPublicId (parser->m_declNotationPublicId)
#define declElementType (parser->m_declElementType)
#define declAttributeId (parser->m_declAttributeId)
#define declAttributeIsCdata (parser->m_declAttributeIsCdata)
#define declAttributeIsId (parser->m_declAttributeIsId)
#define inheritedBindings (parser->m_inheritedBindings)
#define tagStack (parser->m_tagStack)
#define nSpecifiedAtts (parser->m_nSpecifiedAtts)
#define tempPool (parser->m_tempPool)
#define parentParser (parser->m_parentParser)
#define ps_parsing (parser->m_parsingStatus.parsing)
#define isParamEntity (parser->m_isParamEntity)
#define useForeignDTD (parser->m_useForeignDTD)
#define paramEntityParsing (parser->m_paramEntityParsing)
#define hash_secret_salt (parser->m_hash_secret_salt)

// src: f4decomp symbol map
/* expat declares this function static (file-local); it is written here with external linkage, because the checker cannot see a static function that nothing in this file calls. */
void
parserInit(XML_Parser parser, const XML_Char *encodingName)
{
  processor = prologInitProcessor;
  XmlPrologStateInit(&prologState);
  protocolEncodingName = (encodingName != NULL
                          ? poolCopyString(&tempPool, encodingName)
                          : NULL);
  curBase = NULL;
  XmlInitEncoding(&initEncoding, &encoding, 0);
  userData = NULL;
  handlerArg = NULL;
  startElementHandler = NULL;
  endElementHandler = NULL;
  characterDataHandler = NULL;
  processingInstructionHandler = NULL;
  commentHandler = NULL;
  startCdataSectionHandler = NULL;
  endCdataSectionHandler = NULL;
  defaultHandler = NULL;
  startDoctypeDeclHandler = NULL;
  endDoctypeDeclHandler = NULL;
  unparsedEntityDeclHandler = NULL;
  notationDeclHandler = NULL;
  startNamespaceDeclHandler = NULL;
  endNamespaceDeclHandler = NULL;
  notStandaloneHandler = NULL;
  externalEntityRefHandler = NULL;
  externalEntityRefHandlerArg = parser;
  skippedEntityHandler = NULL;
  elementDeclHandler = NULL;
  attlistDeclHandler = NULL;
  entityDeclHandler = NULL;
  xmlDeclHandler = NULL;
  bufferPtr = buffer;
  bufferEnd = buffer;
  parseEndByteIndex = 0;
  parseEndPtr = NULL;
  declElementType = NULL;
  declAttributeId = NULL;
  declEntity = NULL;
  doctypeName = NULL;
  doctypeSysid = NULL;
  doctypePubid = NULL;
  declAttributeType = NULL;
  declNotationName = NULL;
  declNotationPublicId = NULL;
  declAttributeIsCdata = XML_FALSE;
  declAttributeIsId = XML_FALSE;
  memset(&position, 0, sizeof(POSITION));
  errorCode = XML_ERROR_NONE;
  eventPtr = NULL;
  eventEndPtr = NULL;
  positionPtr = NULL;
  openInternalEntities = NULL;
  defaultExpandInternalEntities = XML_TRUE;
  tagLevel = 0;
  tagStack = NULL;
  inheritedBindings = NULL;
  nSpecifiedAtts = 0;
  unknownEncodingMem = NULL;
  unknownEncodingRelease = NULL;
  unknownEncodingData = NULL;
  parentParser = NULL;
  ps_parsing = XML_INITIALIZED;
#ifdef XML_DTD
  isParamEntity = XML_FALSE;
  useForeignDTD = XML_FALSE;
  paramEntityParsing = XML_PARAM_ENTITY_PARSING_NEVER;
#endif
  hash_secret_salt = 0;
}
}   // namespace ns_parserInit
#pragma pop_macro("FASTCALL")
#pragma pop_macro("PTRCALL")
#pragma pop_macro("PTRFASTCALL")
#pragma pop_macro("XMLCALL")
#pragma pop_macro("XML_DTD")
#pragma pop_macro("XML_FALSE")
#pragma pop_macro("XML_N_LITERAL_TYPES")
#pragma pop_macro("XML_N_STATES")
#pragma pop_macro("XML_TRUE")
#pragma pop_macro("attlistDeclHandler")
#pragma pop_macro("buffer")
#pragma pop_macro("bufferEnd")
#pragma pop_macro("bufferPtr")
#pragma pop_macro("characterDataHandler")
#pragma pop_macro("commentHandler")
#pragma pop_macro("curBase")
#pragma pop_macro("declAttributeId")
#pragma pop_macro("declAttributeIsCdata")
#pragma pop_macro("declAttributeIsId")
#pragma pop_macro("declAttributeType")
#pragma pop_macro("declElementType")
#pragma pop_macro("declEntity")
#pragma pop_macro("declNotationName")
#pragma pop_macro("declNotationPublicId")
#pragma pop_macro("defaultExpandInternalEntities")
#pragma pop_macro("defaultHandler")
#pragma pop_macro("doctypeName")
#pragma pop_macro("doctypePubid")
#pragma pop_macro("doctypeSysid")
#pragma pop_macro("elementDeclHandler")
#pragma pop_macro("encoding")
#pragma pop_macro("endCdataSectionHandler")
#pragma pop_macro("endDoctypeDeclHandler")
#pragma pop_macro("endElementHandler")
#pragma pop_macro("endNamespaceDeclHandler")
#pragma pop_macro("entityDeclHandler")
#pragma pop_macro("errorCode")
#pragma pop_macro("eventEndPtr")
#pragma pop_macro("eventPtr")
#pragma pop_macro("externalEntityRefHandler")
#pragma pop_macro("externalEntityRefHandlerArg")
#pragma pop_macro("handlerArg")
#pragma pop_macro("hash_secret_salt")
#pragma pop_macro("inheritedBindings")
#pragma pop_macro("initEncoding")
#pragma pop_macro("isParamEntity")
#pragma pop_macro("nSpecifiedAtts")
#pragma pop_macro("notStandaloneHandler")
#pragma pop_macro("notationDeclHandler")
#pragma pop_macro("openInternalEntities")
#pragma pop_macro("paramEntityParsing")
#pragma pop_macro("parentParser")
#pragma pop_macro("parseEndByteIndex")
#pragma pop_macro("parseEndPtr")
#pragma pop_macro("position")
#pragma pop_macro("positionPtr")
#pragma pop_macro("processingInstructionHandler")
#pragma pop_macro("processor")
#pragma pop_macro("prologState")
#pragma pop_macro("protocolEncodingName")
#pragma pop_macro("ps_parsing")
#pragma pop_macro("skippedEntityHandler")
#pragma pop_macro("startCdataSectionHandler")
#pragma pop_macro("startDoctypeDeclHandler")
#pragma pop_macro("startElementHandler")
#pragma pop_macro("startNamespaceDeclHandler")
#pragma pop_macro("tagLevel")
#pragma pop_macro("tagStack")
#pragma pop_macro("tempPool")
#pragma pop_macro("unknownEncodingData")
#pragma pop_macro("unknownEncodingMem")
#pragma pop_macro("unknownEncodingRelease")
#pragma pop_macro("unparsedEntityDeclHandler")
#pragma pop_macro("useForeignDTD")
#pragma pop_macro("userData")
#pragma pop_macro("xmlDeclHandler")

// @f4 0x14235e0f0
namespace ns_externalParEntInitProcessor {
struct Object;

extern void entityValueInitProcessor(Object* object, void* arg2, void* arg3, void* arg4);
extern void externalParEntProcessor(Object* object, void* arg2, void* arg3, void* arg4);

struct Sub {
    uint8_t unk000[0x103];
    uint8_t flag103;
};

struct Object {
    uint8_t unk000[0x210];
    uint32_t mode210;
    uint8_t unk214[0x4];
    void* handler218;
    uint8_t unk220[0x88];
    Sub* sub2a8;
};

int initializeEncoding(Object* object);

void externalParEntInitProcessor(Object* object, void* arg2, void* arg3, void* arg4)
{
    if (initializeEncoding(object) != 0)
        return;

    object->sub2a8->flag103 = 1;

    if (object->mode210 != 0)
    {
        object->handler218 = entityValueInitProcessor;
        entityValueInitProcessor(object, arg2, arg3, arg4);
    }
    else
    {
        object->handler218 = externalParEntProcessor;
        externalParEntProcessor(object, arg2, arg3, arg4);
    }
}
}   // namespace ns_externalParEntInitProcessor

// @f4 0x14235e750
void parserCreate(void*, void*, void*, int);

void XML_ParserCreate_MM(void* apArg1, void* apArg2, void* apArg3)
{
    parserCreate(apArg1, apArg2, apArg3, 0);
}

// @f4 0x14235e760
void XML_ParserCreate_MM(void*, int, int);

void XML_ParserCreate(void* apArg1)
{
    XML_ParserCreate_MM(apArg1, 0, 0);
}

// @f4 0x14235e770
// Reasoned: XML_ParserCreate_MM with no first value and the byte passed by address.
struct XML_ParserCreateNS_Object
{
    void* XML_ParserCreate_MM(void* first, const uint8_t* value);
    void* XML_ParserCreateNS(uint8_t value);
};

void* XML_ParserCreateNS_Object::XML_ParserCreateNS(uint8_t value)
{
    uint8_t copy = value;
    return XML_ParserCreate_MM(NULL, &copy);
}
