// src/f4staging/f4blk_141270000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <stdlib.h>
#include <type_traits>

// @f4 0x14127a000
namespace f4m_14127a000 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char DAT_142bf1b00[];
extern unsigned char DAT_142bf1b40[];
extern unsigned char DAT_142d13ef0[];
extern unsigned char DAT_142d13f08[];
extern unsigned char DAT_142d13f20[];
extern unsigned char DAT_142d13f38[];
extern unsigned char DAT_142d17fe8[];
extern unsigned char DAT_142d18000[];
extern unsigned char DAT_142d18d68[];
extern unsigned char DAT_142d18d80[];
extern unsigned char DAT_142d87ad0[];
extern unsigned char DAT_142d87ae8[];
extern unsigned char DAT_142d87b00[];
extern unsigned char DAT_142d87b18[];
extern unsigned char DAT_142d87b30[];
extern unsigned char DAT_142d87b48[];
extern unsigned char DAT_142d87b68[];
extern unsigned char DAT_142d87c48[];
extern unsigned char DAT_142d87c60[];
extern unsigned char DAT_142d88528[];
extern unsigned char DAT_142d88540[];
extern unsigned char DAT_145a601b0[];
extern unsigned char DAT_145a60560[];
extern unsigned char DAT_145a60570[];
extern unsigned char DAT_145a65618[];
extern unsigned char DAT_145a65ed8[];
extern unsigned char DAT_145a66008[];
extern unsigned char DAT_145a66340[];
extern unsigned char DAT_145adb9f0[];
extern unsigned char DAT_145adb9f8[];
extern unsigned char DAT_145adba00[];
extern unsigned char DAT_145adba08[];
void FUN_140304270(__int64, unsigned char);
void FUN_140821720(__int64);
void FUN_140a19200(__int64, __int64);
void FUN_140a196e0(__int64, __int64);
void FUN_140a838e0(__int64, __int64);
void FUN_140aa9af0(__int64, __int64);
__int64 FUN_140ae59b0(__int64, int, float, int);
void FUN_140ae5ad0(__int64);
__int64 FUN_140ae5ca0(__int64);
__int64 FUN_14127dc50();
__int64 FUN_14127dcf0();
void FUN_141288960(__int64, __int64);
void FUN_141288b00(__int64, __int64);
void FUN_141288ca0(__int64, __int64);
void FUN_1412894c0(__int64, __int64);
void FUN_141b10fc0(__int64);
void FUN_141b111f0(__int64);
void FUN_141b11250(__int64);
void FUN_141b41d40(__int64, __int64);
void FUN_141b41e60(__int64);
void FUN_142936bcc(__int64);

void FUN_14127a000(__int64 obj)
{
    unsigned int value;
    unsigned int value2;
    __int64 value3;
    unsigned int value4;
    __int64 value5;
    unsigned int value6;
    unsigned int value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    __int64 value11;
    __int64 value12;
    __int64 value13;
    __int64 value14;
    __int64 value15;
    __int64 value16;
    __int64 ptr;
    __int64 ptr2;
    __int64 index;
    unsigned int value17;
    __int64 count;
    __int64 value18;
    __int64 value19;
    __int64 value20;
    __int64 value21;
    __int64 value22;
    __int64 value23;
    __int64 value24;
    __int64 ptr3;
    __int64 ptr4;
    __int64 value25;
    __int64 value26;
    __int64 value27;
    __int64 value28;
    __int64 value29;
    __int64 value30;
    __int64 value31;
    __int64 value32;
    __int64 value33;
    __int64 value34;
    __int64 value35;
    __int64 value36;
    __int64 value37;
    __int64 value38;
    __int64 value39;
    __int64 value40;
    __int64 value41;
    __int64 value42;
    unsigned char flag;
    unsigned char flag2;
    __int64 ptr5;
    int value43;
    __int64 ptr6;
    int value44;
    __int64 ptr7;
    int value45;
    *(__int64*)obj = (__int64)DAT_142d87b68;
    *(__int64*)((char*)obj + 0x18) = (__int64)DAT_142d87c48;
    *(__int64*)((char*)obj + 0x20) = (__int64)DAT_142d87c60;
    value = *(int*)DAT_145adb9f8;
    flag = (unsigned char)((unsigned char)value & 1);
    if (flag == 0) {
        value2 = value | 1;
        *(int*)DAT_145adb9f8 = value2;
        FUN_141b41d40((__int64)DAT_145adb9f0, (__int64)DAT_142d88528);
        FUN_142936bcc((__int64)DAT_142bf1b40);
    }
    value3 = FUN_140ae5ca0((__int64)DAT_145adb9f0);
    if (value3 == 0) {
        value4 = (unsigned int)value3 + 6;
        value3 = FUN_140ae59b0((__int64)DAT_145adb9f0, value4, (float)0, 0);
        if (value3 == 0) goto done;
    }
    value5 = value3;
    FUN_140ae5ad0(value5);
    done:
    value6 = *(int*)DAT_145adba08;
    flag2 = (unsigned char)((unsigned char)value6 & 1);
    if (flag2 == 0) {
        value7 = value6 | 1;
        *(int*)DAT_145adba08 = value7;
        FUN_141b41d40((__int64)DAT_145adba00, (__int64)DAT_142d88540);
        FUN_142936bcc((__int64)DAT_142bf1b00);
    }
    value8 = FUN_140ae5ca0((__int64)DAT_145adba00);
    if (value8 == 0) {
        value9 = (unsigned int)value8 + 6;
        value8 = FUN_140ae59b0((__int64)DAT_145adba00, value9, (float)0, 0);
        if (value8 == 0) goto done2;
    }
    value10 = value8;
    FUN_140ae5ad0(value10);
    done2:
    value11 = FUN_14127dc50();
    value12 = obj + 24;
    value13 = value11;
    FUN_141288ca0(value13, value12);
    value14 = FUN_14127dcf0();
    value15 = obj + 32;
    value16 = value14;
    FUN_141288b00(value16, value15);
    ptr = *(__int64*)((char*)obj + 0x168);
    if (ptr != 0) {
        ptr5 = (__int64)(int*)((char*)ptr + 8);
        value43 = _InterlockedDecrement((long*)ptr5);
        if (value43 == 0) {
            *(__int64*)ptr;
            ((VObject*)ptr)->Unk_01();
        }
    }
    ptr2 = obj + 320;
    index = *(__int64*)ptr2;
    if (index != 0) {
        value17 = *(int*)((char*)ptr2 + 0x10);
        if (value17 != 0) {
            count = value17;
            do {
                value18 = index;
                FUN_141b41e60(value18);
                index = index + 8;
                count = count - 1;
            } while (count != 0);
        }
        value19 = ptr2;
        FUN_141b111f0(value19);
        *(int*)((char*)ptr2 + 0x10) = 0;
    }
    value20 = ptr2 + 16;
    FUN_141b10fc0(value20);
    value21 = ptr2;
    FUN_141b11250(value21);
    value22 = obj + 296;
    FUN_140304270(value22, 1);
    value23 = obj + 312;
    FUN_141b10fc0(value23);
    value24 = obj + 296;
    FUN_141b11250(value24);
    ptr3 = *(__int64*)((char*)obj + 0xf0);
    if (ptr3 != 0) {
        ptr6 = (__int64)(int*)((char*)ptr3 + 8);
        value44 = _InterlockedDecrement((long*)ptr6);
        if (value44 == 0) {
            *(__int64*)ptr3;
            ((VObject2*)ptr3)->Unk_01();
        }
    }
    ptr4 = *(__int64*)((char*)obj + 0xe8);
    if (ptr4 != 0) {
        ptr7 = (__int64)(int*)((char*)ptr4 + 8);
        value45 = _InterlockedDecrement((long*)ptr7);
        if (value45 == 0) {
            *(__int64*)ptr4;
            ((VObject3*)ptr4)->Unk_01();
        }
    }
    *(__int64*)((char*)obj + 0xc0) = (__int64)DAT_142d87b48;
    value25 = *(__int64*)DAT_145a66008;
    if (value25 != 0) {
        value26 = obj + 192;
        value27 = value25 + 16;
        FUN_141288960(value27, value26);
    }
    if (*(unsigned char*)((char*)obj + 0xcc) != 0) {
        *(unsigned char*)((char*)obj + 0xcc) = 0;
    }
    *(__int64*)((char*)obj + 0xc0) = (__int64)DAT_142d87b30;
    *(__int64*)((char*)obj + 0xa0) = (__int64)DAT_142d18000;
    value28 = *(__int64*)DAT_145a65618;
    if (value28 != 0) {
        value29 = obj + 160;
        value30 = value28 + 16;
        FUN_140a838e0(value30, value29);
    }
    if (*(unsigned char*)((char*)obj + 0xac) != 0) {
        *(unsigned char*)((char*)obj + 0xac) = 0;
    }
    *(__int64*)((char*)obj + 0xa0) = (__int64)DAT_142d17fe8;
    *(__int64*)((char*)obj + 0x80) = (__int64)DAT_142d18d80;
    value31 = *(__int64*)DAT_145a65ed8;
    if (value31 != 0) {
        value32 = obj + 128;
        value33 = value31 + 16;
        FUN_140aa9af0(value33, value32);
    }
    if (*(unsigned char*)((char*)obj + 0x8c) != 0) {
        *(unsigned char*)((char*)obj + 0x8c) = 0;
    }
    *(__int64*)((char*)obj + 0x80) = (__int64)DAT_142d18d68;
    *(__int64*)((char*)obj + 0x68) = (__int64)DAT_142d13f38;
    value34 = *(__int64*)DAT_145a60570;
    if (value34 != 0) {
        value35 = obj + 104;
        value36 = value34 + 16;
        FUN_140a196e0(value36, value35);
    }
    if (*(unsigned char*)((char*)obj + 0x71) != 0) {
        *(unsigned char*)((char*)obj + 0x71) = 0;
    }
    *(__int64*)((char*)obj + 0x68) = (__int64)DAT_142d13f20;
    *(__int64*)((char*)obj + 0x48) = (__int64)DAT_142d13f08;
    value37 = *(__int64*)DAT_145a60560;
    if (value37 != 0) {
        value38 = obj + 72;
        value39 = value37 + 16;
        FUN_140a19200(value39, value38);
    }
    if (*(unsigned char*)((char*)obj + 0x58) != 0) {
        *(unsigned char*)((char*)obj + 0x58) = 0;
    }
    *(__int64*)((char*)obj + 0x48) = (__int64)DAT_142d13ef0;
    *(__int64*)((char*)obj + 0x30) = (__int64)DAT_142d87b18;
    value40 = *(__int64*)DAT_145a66340;
    if (value40 != 0) {
        value41 = obj + 48;
        value42 = value40 + 16;
        FUN_1412894c0(value42, value41);
    }
    if (*(unsigned char*)((char*)obj + 0x39) != 0) {
        *(unsigned char*)((char*)obj + 0x39) = 0;
    }
    *(__int64*)((char*)obj + 0x30) = (__int64)DAT_142d87b00;
    *(__int64*)((char*)obj + 0x20) = (__int64)DAT_142d87ae8;
    *(__int64*)((char*)obj + 0x18) = (__int64)DAT_142d87ad0;
    *(__int64*)DAT_145a601b0 = 0;
    FUN_140821720(obj);
}
}   // namespace f4m_14127a000

// @f4 0x14127aa80
namespace f4m_14127aa80 {
class Type_145aa4388;
struct Object;

class Type_145aa4388
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual unsigned __int64 V145();
};

struct Object
{
	char pad00[0x15c];
	unsigned char u15c;
};

extern Type_145aa4388* DAT_145aa4388;
unsigned __int64 FUN_1401e2c10();

unsigned char FUN_14127aa80(Object* apThis)
{
	unsigned __int64 r0 = DAT_145aa4388->V145();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_1401e2c10();
	unsigned __int64 v1 = r1;
	if (v0 == v1)
	{
	if (apThis->u15c)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14127aa80

// @f4 0x14127aae0
namespace f4m_14127aae0 {
struct RefCountedObject
{
    virtual void Delete(uint32_t flags);
    volatile long references;
};

struct ObjectReference
{
    RefCountedObject* object;

    void Release()
    {
        RefCountedObject* target = object;
        if (target && !_InterlockedDecrement(&target->references))
            target->Delete(1);
    }
};

struct QueryObject
{
    typedef bool (*QueryFunction)(QueryObject*, ObjectReference*);
    const uintptr_t* dispatch;

    bool Query(ObjectReference* result)
    {
        const size_t querySlot = 4;
        return reinterpret_cast<QueryFunction>(dispatch[querySlot])(this, result);
    }
};

struct RenderState;
struct RenderController
{
    typedef void (*SetEnabledFunction)(RenderController*, bool);
    const uintptr_t* dispatch;

    void SetEnabled(bool enabled)
    {
        const size_t setEnabledSlot = 45;
        reinterpret_cast<SetEnabledFunction>(dispatch[setEnabledSlot])(this, enabled);
    }
};

struct RenderView : QueryObject
{
    RenderState* GetState()
    {
        return *reinterpret_cast<RenderState**>(reinterpret_cast<char*>(this) + 0xe0);
    }

    RenderController* GetController()
    {
        return *reinterpret_cast<RenderController**>(reinterpret_cast<char*>(this) + 0xf0);
    }
};

struct ViewService
{
    QueryObject* GetQuery()
    {
        return reinterpret_cast<QueryObject*>(reinterpret_cast<char*>(this) + 0x48);
    }
};

extern ViewService* DAT_145aa4388;
void FUN_140396840(RenderState* state, float scale, void* options);
void FUN_141608a80(RefCountedObject* service, ObjectReference* view, bool enabled);

void FUN_14127aae0(RenderView* view)
{
    if (RenderController* controller = view->GetController())
        controller->SetEnabled(false);
    FUN_140396840(view->GetState(), 1.0f, 0);

    QueryObject* service = DAT_145aa4388->GetQuery();
    ObjectReference serviceObject = {};
    ObjectReference viewObject = {};
    if (service->Query(&serviceObject) && view->Query(&viewObject))
        FUN_141608a80(serviceObject.object, &viewObject, true);
    viewObject.Release();
    serviceObject.Release();
}
}   // namespace f4m_14127aae0

// @f4 0x14127abb0
namespace f4m_14127abb0 {
class Object;
class Type1_f0;
struct Type_145aa4388;
struct Local10;
class Type4_0;
struct Local8;
class Type6_0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned char V4(void*);
	char pad08[0xd8];
	unsigned __int64 ue0;
	char pade8[0x8];
	Type1_f0* pf0;
};

class Type1_f0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

class Member48_Type_145aa4388
{
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned char V4(void*);
};

struct Type_145aa4388
{
	char pad00[0x48];
	Member48_Type_145aa4388 k48;
};

struct Local10
{
	Type4_0* p0;
};

class Type4_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Local8
{
	Type6_0* p0;
};

class Type6_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern Type_145aa4388* DAT_145aa4388;
void FUN_140396c50(unsigned __int64);
void FUN_141608ce0(Type4_0*, void*);

void FUN_14127abb0(Object* apThis)
{
	Local8 kLocal8;
	Local10 kLocal10;
	Type1_f0* v0 = (Type1_f0*)apThis->pf0;
	if (v0)
	{
	v0->V45(1);
	}
	FUN_140396c50(apThis->ue0);
	kLocal10.p0 = 0;
	kLocal8.p0 = 0;
	unsigned char r2 = DAT_145aa4388->k48.V4(&kLocal10);
	if ((unsigned char)r2)
	{
	unsigned char r3 = apThis->V4(&kLocal8);
	if ((unsigned char)r3)
	{
	FUN_141608ce0(kLocal10.p0, &kLocal8);
	}
	}
	Type6_0* v1 = (Type6_0*)kLocal8.p0;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type4_0* v2 = (Type4_0*)kLocal10.p0;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
}
}   // namespace f4m_14127abb0

// @f4 0x14127ac70
namespace f4m_14127ac70 {
struct Obj { char m_pad[1]; };
Obj* FUN_14127ac70(Obj* self) { return (Obj*)((char*)self + 0xf0); }
}   // namespace f4m_14127ac70

// @f4 0x14127ac80
namespace f4m_14127ac80 {
void FUN_14127c020(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14127ac80(char* p0)
{
    FUN_14127c020((p0 - 0x18));
    return 0;
}
}   // namespace f4m_14127ac80

// @f4 0x14127aca0
namespace f4m_14127aca0 {
// src: RTTI and modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        const long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (!remaining)
            DeleteThis();
    }

private:
    long m_uiRefCount;
};

// src: RTTI and modding community
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};
class TESImageSpaceModifier;

// src: modding community
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        if (pointer != object) {
            T* old = pointer;
            if (object)
                object->IncRefCount();
            pointer = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x140ae59b0
enum UI_DEPTH_PRIORITY {
    kPowerArmorDepth = 6  // src: renderer creation for the power armor HUD
};

namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& name);
    static Renderer* Create(const BSFixedString& name, UI_DEPTH_PRIORITY priority, float fov, bool);
    void Release();
};
}

// src: modding community
enum BSEventNotifyControl {
    kContinue
};

// src: PC_PDB_2019 0x14127aca0
namespace ExitPowerArmor {
struct Event {};
}

namespace PreloadPowerArmor {
struct Event;
}

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

// src: PC_PDB_2019 0x14081ddc0
class IAnimationGraphManagerHolder {
protected:
    virtual ~IAnimationGraphManagerHolder();
    void ClearAnimationGraphManager();
};

class BSAnimationGraphLoadTask;

// src: PC_PDB_2019 0x1408216e0
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    BSAnimationGraphLoadTask* loadingTask;
    BSSpinLock loadingTaskLock;
};

// src: PC_PDB_2019 0x14127aca0
class BSIntrusiveRefCounted {
    unsigned int refCount;
};

struct BSTSingletonSDMOpStaticBuffer;
template <class T, class Allocator>
class BSTSingletonSDM {
    bool isConstructed;
};

template <class T, class Allocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    void Clear(bool freeMemory);
};

namespace BSResource {
template <class T, class Args>
class Entry;
template <class Traits>
class EntryDB;
template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};
template <class Entry, class DB>
class RHandleType;
}

namespace BSModelDB {
struct DBTraits;
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef BSResource::Entry<NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelEntryDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

// src: PC_PDB_2019 0x14127aca0
class PowerArmorGeometry
    : public SimpleAnimationGraphManagerHolder,
      public BSIntrusiveRefCounted,
      public BSTSingletonSDM<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<PreloadPowerArmor::Event>,
      public BSTEventSink<ExitPowerArmor::Event> {
public:
    virtual ~PowerArmorGeometry();
    virtual BSEventNotifyControl ProcessEvent(const PreloadPowerArmor::Event&, BSTEventSource<PreloadPowerArmor::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const ExitPowerArmor::Event& event, BSTEventSource<ExitPowerArmor::Event>* source);

private:
    // src: PC_PDB_2019 0x14127bfe0
    Interface3D::Renderer* GetRenderer(const BSFixedString& name)
    {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(name);
        return renderer ? renderer : Interface3D::Renderer::Create(name, kPowerArmorDepth, 0.0f, false);
    }

    std::aligned_storage<24, 8>::type PipboySpotLightEvent;
    std::aligned_storage<32, 8>::type NextAmmoCount;
    std::aligned_storage<24, 8>::type PlayerReloaded;
    std::aligned_storage<32, 8>::type RadsCount;
    std::aligned_storage<32, 8>::type RadsPercentOfLethal;
    std::aligned_storage<32, 8>::type RadiationSourceCount;
    TESImageSpaceModifier* pPAPipboyEffect;
    NiPointer<NiNode> spPADashDials;
    NiPointer<NiNode> spPipboyPAGlass;
    NiAVObject* pPADashLightSpot;
    NiAVObject* pPADashLightScope;
    NiAVObject* pPADashLightAux;
    NiAVObject* pPADash;
    NiAVObject* pPlane;
    NiAVObject* pCompass;
    BSTArray<ModelHandle, BSTArrayHeapAllocator> Queued3D;
    std::aligned_storage<32, 8>::type ValidHUDModes;
    float fRadiationSmoother;
    NiPointer<NiNode> spdbHUDRain;
};

// src: PC_PDB_2019 renderer-name statics and their initialization guards
extern BSFixedString DAT_145adb9f0;
extern unsigned int DAT_145adb9f8;
extern BSFixedString DAT_145adba00;
extern unsigned int DAT_145adba08;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bf1b40();
void FUN_142bf1b00();

// src: renderer name string
inline const BSFixedString& PowerArmorRendererName()
{
    const unsigned int initialized = DAT_145adb9f8;
    if (!(initialized & 1)) {
        DAT_145adb9f8 = initialized | 1;
        FUN_141b41d40(&DAT_145adb9f0, "PowerArmorRenderer");
        atexit(FUN_142bf1b40);
    }

    return DAT_145adb9f0;
}

// src: renderer name string
inline const BSFixedString& HUDRainRendererName()
{
    const unsigned int initialized = DAT_145adba08;
    if (!(initialized & 1)) {
        DAT_145adba08 = initialized | 1;
        FUN_141b41d40(&DAT_145adba00, "HUDRainRenderer");
        atexit(FUN_142bf1b00);
    }

    return DAT_145adba00;
}

// src: PC_PDB_2019 0x14127aca0
BSEventNotifyControl PowerArmorGeometry::ProcessEvent(const ExitPowerArmor::Event& event, BSTEventSource<ExitPowerArmor::Event>* source)
{
    SimpleAnimationGraphManagerHolder::ClearAnimationGraphManager();
    Queued3D.Clear(true);
    this->GetRenderer(PowerArmorRendererName())->Release();
    spPADashDials = nullptr;
    this->GetRenderer(HUDRainRendererName())->Release();
    spdbHUDRain = nullptr;
    spPipboyPAGlass = nullptr;
    return kContinue;
}
}   // namespace f4m_14127aca0
