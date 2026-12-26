// src/f4staging/f4blk_140550000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x14055d030
namespace f4m_14055d030 {
struct UnknownData
{
    uint8_t unknown000[0x170];
    uint32_t unknown170;
};

struct ObjectData
{
    uint8_t unknown000[0x100];
    UnknownData* unknown100;
};

bool FUN_14055d030(ObjectData* object)
{
    UnknownData* data = object->unknown100;
    bool result = false;
    if (data != nullptr && data->unknown170 == 5)
        result = true;
    return result;
}
}   // namespace f4m_14055d030

// @f4 0x14055d060
namespace f4m_14055d060 {
void FUN_14055e040(void* object, uint8_t** valuePtr);

void FUN_14055d060(uint8_t value, void* object)
{
    if (object != nullptr)
    {
        uint8_t* valuePtr = &value;
        FUN_14055e040(object, &valuePtr);
    }
}
}   // namespace f4m_14055d060

// @f4 0x14055d0a0
namespace f4m_14055d0a0 {
// The wrapper carrying the value pointer.  src: reasoned name
struct ValueRef {
    const uint32_t* m_pValue;   // +0x00
};

// Runs the operation on the object with the value.  src: traced callee
extern "C" void FUN_14055e1c0(void* pObject, ValueRef* pRef);

// Runs the operation when the object is present.  src: reasoned name
void FUN_14055d0a0(uint32_t uValue, void* pObject)
{
    if (pObject == NULL)
        return;

    ValueRef ref;
    ref.m_pValue = &uValue;

    FUN_14055e1c0(pObject, &ref);
}
}   // namespace f4m_14055d0a0

// @f4 0x14055d0e0
namespace f4m_14055d0e0 {
void FUN_14055df80(void* object, uint8_t** valuePtr);

void FUN_14055d0e0(uint8_t value, void* object)
{
    if (object != nullptr)
    {
        uint8_t* valuePtr = &value;
        FUN_14055df80(object, &valuePtr);
    }
}
}   // namespace f4m_14055d0e0

// @f4 0x14055d120
namespace f4m_14055d120 {
struct Target_14055d120 { char pad[8]; };

void FUN_14055e100(Target_14055d120* self, void** args);

void FUN_14055d120(Target_14055d120* self, uint32_t a, uint32_t b, uint8_t c, uint64_t d)
{
    if (self) {
        void* args[4] = { &a, &b, &c, &d };
        FUN_14055e100(self, args);
    }
}
}   // namespace f4m_14055d120

// @f4 0x14055d2f0
namespace f4m_14055d2f0 {
typedef void vcall_t(uint8_t *, uint8_t *, uint32_t, uint8_t *, uint8_t *);

class TESModel;
namespace BSModelDB {
namespace DBTraits {
struct ArgsType;
}
}
namespace TESModelDB {
class TESQueuedHandles;
}
void FUN_14055d2f0(uint8_t *self, uint8_t *a1,uint32_t a2,uint8_t *a3);
namespace TESModelDB {
class TESQueuedHandles {
public:
    void AddRequest(TESModel *, BSModelDB::DBTraits::ArgsType const &);
};
}

uint8_t * FUN_14007a5e0(uint8_t *);

void FUN_14055d2f0(uint8_t *self, uint8_t *a1,uint32_t a2,uint8_t *a3)
{
    int64_t v1;
    uint32_t v2;
    uint8_t *v3;
    int64_t *v4;
    struct { uint32_t f0; uint32_t f4; uint8_t f1; } m_s18;

    v2 = ((BSFixedString *)((uint8_t *)(self + 0x58)))->QLength();
    if (v2 != 0) {
        m_s18.f0 = 1;
        m_s18.f4 = 0;
        m_s18.f1 = m_s18.f1 & 0xed | 0x2d;
        v3 = FUN_14007a5e0(a1);
        ((TESModelDB::TESQueuedHandles *)(*(uint8_t **)v3))->AddRequest((TESModel *)((uint8_t *)(self + 0x50)), *(BSModelDB::DBTraits::ArgsType const *)((uint8_t *)&m_s18.f0));
    }
    v1 = *(int64_t *)(self + 0x88);
    if (v1 != 0) {
        (*(vcall_t **)(*(int64_t *)(v1 + 0x20) + 0x38))((uint8_t *)(v1 + 0x20),a1,a2,a3,0);
    }
    if (*(int64_t *)(self + 0x90) != 0) {
        v4 = (int64_t *)(*(int64_t *)(self + 0x90) + 0xc0);
        (*(vcall_t **)(*v4 + 0x38))((uint8_t *)(v4),a1,a2,a3,0);
    }
    v1 = *(int64_t *)(self + 0xa0);
    if (v1 != 0) {
        (*(vcall_t **)(*(int64_t *)(v1 + 0x20) + 0x38))((uint8_t *)(v1 + 0x20),a1,a2,a3,0);
    }
    if (*(int64_t *)(self + 0xa8) != 0) {
        v4 = (int64_t *)(*(int64_t *)(self + 0xa8) + 0xc0);
        (*(vcall_t **)(*v4 + 0x38))((uint8_t *)(v4),a1,a2,a3,0);
    }
    v1 = *(int64_t *)(self + 0xe8);
    if (v1 != 0) {
        (*(vcall_t **)(*(int64_t *)(v1 + 0x20) + 0x38))((uint8_t *)(v1 + 0x20),a1,a2,a3,0);
    }
    v1 = *(int64_t *)(self + 0xf0);
    if (v1 != 0) {
        (*(vcall_t **)(*(int64_t *)(v1 + 0x20) + 0x38))((uint8_t *)(v1 + 0x20),a1,a2,a3,0);
    }
    return;
}
}   // namespace f4m_14055d2f0

// @f4 0x14055d460
namespace f4m_14055d460 {
class Provider
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* GetResource();    // 0x38
    uint8_t state[8];               // 0x8
};

void FUN_1402eb140(void* p);
void FUN_1402eb200(void* p);
void FUN_1402edb90(void* p);
void FUN_1404acea0(void* p);
int FUN_141b42170(void* p);

struct Object_14055d460
{
    uint8_t pad[0x50];
    Provider provider;      // 0x50
    uint8_t pad58[0x30 - 8];
    void* a;                // 0x88
    void* b;                // 0x90
    uint8_t pad98[8];
    void* c;                // 0xa0
    void* d;                // 0xa8
    uint8_t padb0[0x38];
    void* e;                // 0xe8
    void* f;                // 0xf0

    void FUN_14055d460();
};

void Object_14055d460::FUN_14055d460()
{
    if (FUN_141b42170(provider.state))
        FUN_1402eb200(provider.GetResource());
    if (a)
        FUN_1402eb140(a);
    if (b)
        FUN_1402edb90(b);
    if (c)
        FUN_1402eb140(c);
    if (d)
        FUN_1402edb90(d);
    if (e)
        FUN_1404acea0(e);
    if (f)
        FUN_1404acea0(f);
}
}   // namespace f4m_14055d460

// @f4 0x14055d510
namespace f4m_14055d510 {
typedef uint64_t code_t(...);

uint32_t FUN_140043820(int64_t a1);
void FUN_141b9d510(int64_t a1, uint32_t a2, uint32_t a3, char a4);

int64_t FUN_14055d510(uint64_t* a1, int64_t* a2)
{
    uint32_t subCount;
    int64_t geometry = (**(code_t **)(*a2 + 0x1d8))(a2);
    if (geometry != 0)
    {
        uint32_t index = 0;
        subCount = FUN_140043820(geometry);
        if (subCount == 0)
            return 0;
        do
        {
            if (*(uint8_t*)*a1 == index)
            {
                FUN_141b9d510(geometry, *(uint8_t*)*a1, 0xff, 1);
            }
            ++index;
            subCount = FUN_140043820(geometry);
        } while (index < subCount);
        return 0;
    }
    return geometry;
}
}   // namespace f4m_14055d510

// @f4 0x14055d5a0
namespace f4m_14055d5a0 {
int FUN_140043820(__int64);
void FUN_141b9d510(__int64, int, int, int);
int FUN_141b9d810(__int64, int);
int FUN_141b9d860(__int64, int, int);

__int64 FUN_14055d5a0(__int64 a0, __int64 a1)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    __int64 v1023;
    unsigned int v1024;
    unsigned int v1029;
    __int64 v1038;
    unsigned int v1039;
    __int64 v1040;
    unsigned int v1045;
    unsigned int v1054;
    unsigned int v1055;
    unsigned int v1063;
    __int64 v1089;
    unsigned int v1094;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a1));
    v1013 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1006) + 472)))((__int64)(v1008));
    v1022 = (__int64)(v1013);
    if (v1013 != (__int64)0) {
        v1023 = (__int64)(v1013);
        v1024 = (unsigned int)((unsigned int)0);
        v1029 = (int)FUN_140043820((__int64)(v1023));
        if (v1029 != (unsigned int)0) {
            do {
                v1038 = (__int64)(*(__int64*)((char*)(v1007)));
                if ((int)*(int*)((char*)(v1038)) == (int)(v1024)) {
                    v1039 = (unsigned int)(v1024);
                    v1040 = (__int64)(v1022);
                    v1045 = (int)FUN_141b9d810((__int64)(v1040), (int)((int)(v1039)));
                    v1054 = (unsigned int)(v1045);
                    if (v1045 != (unsigned int)0) {
                        for (v1055 = (unsigned int)0; v1055 < v1054; v1055 = (unsigned int)(v1055 + (unsigned int)1)) {
                            v1063 = (int)FUN_141b9d860((__int64)(v1022), (int)((int)(v1024)), (int)((int)(v1055)));
                            if (v1063 == (unsigned int)102) {
                                FUN_141b9d510((__int64)(v1022), (int)((int)(v1024)), (int)((int)(v1055)), 0);
                            }
                        }
                    }
                }
                v1089 = (__int64)(v1022);
                v1024 = (unsigned int)(v1024 + (unsigned int)1);
                v1094 = (int)FUN_140043820((__int64)(v1089));
            } while (v1024 < v1094);
            return (__int64)((int)(unsigned int)0);
        }
        return (__int64)((int)(unsigned int)0);
    }
    return (__int64)(v1013);
}
}   // namespace f4m_14055d5a0

// @f4 0x14055d6a0
namespace f4m_14055d6a0 {
class TESForm;

// Reference with a virtual type query in slot 47 and a parent pointer at +0xb8.
class TESObjectREFR {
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual int32_t GetKind();  // slot 47

    void* GetParent() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(this) + 0xb8); }
};

// Object whose parent pointer sits at +0x108.
struct ParentHolder {
    void* GetParent() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(this) + 0x108); }
};

struct ReferenceList {
    void FUN_14055e540(TESObjectREFR* const* reference);
};

TESForm* FUN_140c7c130(TESObjectREFR* reference);

// Collects references of kind 9 with the wanted base form and the holder's parent.
struct ReferenceCollector {
    TESForm* const* baseForm;
    const ParentHolder* holder;
    ReferenceList* results;

    int32_t FUN_14055d6a0(TESObjectREFR* reference);
};

int32_t ReferenceCollector::FUN_14055d6a0(TESObjectREFR* reference) {
    if (reference->GetKind() == 9) {
        TESObjectREFR* candidate = reference;
        if (FUN_140c7c130(reference) == *baseForm && reference->GetParent() == holder->GetParent())
            results->FUN_14055e540(&candidate);
    }
    return 1;
}
}   // namespace f4m_14055d6a0

// @f4 0x14055d720
namespace f4m_14055d720 {
// FUN_14055d720: name unknown, no shared symbol binds this address.
// The first argument points at a byte flag; the second yields a per-instance list
// through a virtual method, which is walked and updated by index.

extern "C" unsigned int FUN_140043820(void* a);
extern "C" void FUN_141b9d510(void* a, unsigned int index, unsigned int count, bool flag);
// The source object's virtual table; the list accessor sits at a fixed slot.
struct WideVtableObj {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void slot47() = 0;
    virtual void slot48() = 0;
    virtual void slot49() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void slot55() = 0;
    virtual void slot56() = 0;
    virtual void slot57() = 0;
    virtual void slot58() = 0;
    virtual void* getList() = 0;
};
int FUN_14055d720(unsigned char** holder, WideVtableObj* source)
{
    void* list = source->getList();
    if (list) {
        unsigned int i = 0;
        if (FUN_140043820(list) == 0) return 2;
        do {
            if (**holder != i) FUN_141b9d510(list, i, 0xFF, true);
            ++i;
        } while (i < FUN_140043820(list));
        return 2;
    }
    return 2;
}
}   // namespace f4m_14055d720

// @f4 0x14055d7d0
namespace f4m_14055d7d0 {
struct WorkList_14055d7d0;

uint32_t FUN_140043820(WorkList_14055d7d0* list);
uint32_t FUN_141b9d810(WorkList_14055d7d0* list, uint32_t index);
uint32_t FUN_141b9d860(WorkList_14055d7d0* list, uint32_t index, uint32_t subIndex);
void FUN_141b9d370(WorkList_14055d7d0* list, uint32_t index, uint32_t subIndex, bool flag);
void FUN_141b9d510(WorkList_14055d7d0* list, uint32_t index, uint32_t subIndex, bool flag);

struct SourceObject_14055d7d0 {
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
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual WorkList_14055d7d0* getWorkList();
};

struct Context_14055d7d0 {
    uint32_t* unk00;    
    uint32_t* unk08;    
    uint8_t* unk10;     
    uint8_t* unk18;     
};

int FUN_14055d7d0(Context_14055d7d0* context, SourceObject_14055d7d0* source)
{
    WorkList_14055d7d0* list = source->getWorkList();
    if (list != 0) {
        for (uint32_t index = 0; index < FUN_140043820(list); ++index) {
            uint32_t count = FUN_141b9d810(list, index);
            if (count != 0) {
                if (index == *context->unk00) {
                    for (uint32_t sub = 0; sub < count; ++sub) {
                        uint32_t value = FUN_141b9d860(list, index, sub);
                        if (value == *context->unk08)
                            FUN_141b9d370(list, index, sub, false);
                        else if (*context->unk10 != 0 || (*context->unk08 - 100 <= 1 && value == 0x66))
                            FUN_141b9d510(list, index, sub, false);
                    }
                } else if (*context->unk08 == 100) {
                    for (uint32_t sub = 0; sub < count; ++sub) {
                        if (FUN_141b9d860(list, index, sub) == 101)
                            FUN_141b9d510(list, index, sub, false);
                    }
                }
            } else {
                if (*context->unk10 != 0)
                    FUN_141b9d510(list, index, 0xff, true);
            }
        }
    }
    int result = 2;
    if (*context->unk18 != 0)
        result = 0;
    return result;
}
}   // namespace f4m_14055d7d0

// @f4 0x14055d960
namespace f4m_14055d960 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14055d960(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14055d960

// @f4 0x14055d9e0
namespace f4m_14055d9e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14055d9e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14055d9e0

// @f4 0x14055da60
namespace f4m_14055da60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14055da60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14055da60

// @f4 0x14055daf0
namespace f4m_14055daf0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14055daf0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14055daf0

// @f4 0x14055db10
namespace f4m_14055db10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14055db10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14055db10

// @f4 0x14055db40
namespace f4m_14055db40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14055db40(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14055db40

// @f4 0x14055db90
namespace f4m_14055db90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14055db90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14055db90

// @f4 0x14055dc10
namespace f4m_14055dc10 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14055dc10(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14055dc10

// @f4 0x14055dc60
namespace f4m_14055dc60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14055dc60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14055dc60

// @f4 0x14055de00
namespace f4m_14055de00 {
// FUN_14055de00: runs the update on the list at +0x118 while holding the spin lock at +0x130.

void FUN_1400244d0(BSSpinLock* a_lock, const char* a_name) throw();

struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        FUN_1400244d0(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct GuardedList
{
    void FUN_14055dcc0(void* a_arg) throw();
};

struct LockedListOwner
{
    void FUN_14055de00(void* a_arg);

    unsigned char pad000[0x118];
    GuardedList list;
    unsigned char pad119[0x17];
    BSSpinLock lock;
};

void LockedListOwner::FUN_14055de00(void* a_arg)
{
    ScopedSpinLock locker(&lock);
    list.FUN_14055dcc0(a_arg);
}
}   // namespace f4m_14055de00

// @f4 0x14055df80
namespace f4m_14055df80 {
struct Node_14055df80;
struct Leaf_14055df80;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14055df80 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14055df80* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14055df80* AsLeaf();
};

struct Node_14055df80 {
    uint8_t unk00[0x128];
    Object_14055df80** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14055d720(void* visitor, Leaf_14055df80* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14055df80(Object_14055df80* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14055df80* leaf = object->AsLeaf()) {
            result = FUN_14055d720(visitor, leaf);
        } else if (Node_14055df80* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14055df80* child = node->children[i];
                result = FUN_14055df80(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14055df80
