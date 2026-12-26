// src/f4staging/f4blk_140f90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140f94a80
namespace f4m_140f94a80 {
class BSAnimationGraphManager;
class NiRefObject;

class BSStringPoolEntry;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BGSActionData
{
public:
    uint8_t data[0x28];
    BSFixedString actionName;
};

class TESActionData : public BGSActionData
{
};

struct NiRefObject_1416a7500
{
    virtual void DeleteThis(int flags) = 0;
    long refCount;
};

struct Entry_1416a7500
{
    BSFixedString first;
    BSFixedString second;
    NiRefObject_1416a7500* object;
    bool found;
};

extern "C" uint32_t FUN_141b42170(const BSFixedString* str);
extern "C" void FUN_141b41e60(BSFixedString* str);
extern "C" void FUN_1416a7500(Entry_1416a7500* request, const BSFixedString* key, const BSFixedString* tag, BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>* manager);
extern "C" void FUN_1405150c0(BSAnimationGraphManager* manager, const Entry_1416a7500* request);

namespace
{
    // src: PC_PDB_2019 0x140f94a80
    bool RunActionOnActorHelper(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspManager, TESActionData& arActionData, BSFixedString const& arDynamicAnimationFilenameC)
    {
        bool result = false;
        if (aspManager.pPtr != 0)
        {
            if (FUN_141b42170(&arActionData.actionName) != 0)
            {
                if (FUN_141b42170(&arDynamicAnimationFilenameC) != 0)
                {
                    Entry_1416a7500 request;
                    FUN_1416a7500(&request, &arActionData.actionName, &arDynamicAnimationFilenameC, &aspManager);
                    FUN_1405150c0(aspManager.pPtr, &request);

                    NiRefObject_1416a7500* object = request.object;
                    result = request.found;
                    if (object != 0)
                    {
                        if (_InterlockedDecrement(&object->refCount) == 0)
                            object->DeleteThis(1);
                    }
                    FUN_141b41e60(&request.second);
                    FUN_141b41e60(&request.first);
                }
                else if (FUN_141b42170(&arDynamicAnimationFilenameC) == 0)
                {
                    uintptr_t* vtable = *(uintptr_t**)&arActionData;
                    result = ((bool (__fastcall *)(TESActionData*))vtable[5])(&arActionData);
                }
            }
        }
        return result;
    }
}
}   // namespace f4m_140f94a80

// @f4 0x140f94b80
namespace f4m_140f94b80 {
struct Arg1;
struct Object;
struct Type2_0;

struct Member1c8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x1c8];
	Member1c8_Arg1 k1c8;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned char u0;
};

unsigned char FUN_1416fccd0(void*);

unsigned int FUN_140f94b80(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = FUN_1416fccd0(&apArg1->k1c8);
	apThis->p0->u0 = (unsigned char)r0;
	return 1;
}
}   // namespace f4m_140f94b80

// @f4 0x140f94bb0
namespace f4m_140f94bb0 {
struct FUN_140f94bb0_Info {
    char unknown0[0x3c];
    float value;
};

class FUN_140f94bb0_Reference {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void Slot08B();
    virtual void Slot08C();
    virtual void Slot08D();
    virtual void Slot08E();
    virtual void Slot08F();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Describe(FUN_140f94bb0_Info* info);

    char unknown8[0x12];
    uint8_t formType;
};

struct FUN_140f94bb0_Node {
    char unknown0[0x380];
    FUN_140f94bb0_Reference* reference;
};

struct FUN_140f94bb0_Holder {
    char unknown0[0x30];
    FUN_140f94bb0_Node* node;
};

struct FUN_140f94bb0_Owner {
    char unknown0[0x80];
    FUN_140f94bb0_Holder* holder;
};

struct FUN_140f94bb0_Source {
    FUN_140f94bb0_Owner* owner;
    FUN_140f94bb0_Holder* holder;

    bool FUN_140f94bb0(void* output);
};

void FUN_140d705e0(FUN_140f94bb0_Reference* reference, FUN_140f94bb0_Info* info);
void FUN_140834350(void* output, FUN_140f94bb0_Info* info);

extern float DAT_142c48d60;

// Builds the info for the source's reference and copies it to the output; false when no reference is available.
bool FUN_140f94bb0_Source::FUN_140f94bb0(void* output)
{
    FUN_140f94bb0_Holder* current = holder;
    if (!current) {
        current = owner->holder;
    }
    if (current && current->node) {
        FUN_140f94bb0_Reference* reference = current->node->reference;
        if (reference) {
            FUN_140f94bb0_Info info;
            info.value = DAT_142c48d60;
            FUN_140f94bb0_Reference* typed = reference->formType == 0x41 ? reference : 0;
            if (typed) {
                FUN_140d705e0(typed, &info);
                FUN_140834350(output, &info);
                return true;
            }
            reference->Describe(&info);
            FUN_140834350(output, &info);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f94bb0

// @f4 0x140f94c70
namespace f4m_140f94c70 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f94c70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f94c70

// @f4 0x140f94cf0
namespace f4m_140f94cf0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f94cf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f94cf0

// @f4 0x140f94d80
namespace f4m_140f94d80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f94d80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f94d80

// @f4 0x140f94dd0
namespace f4m_140f94dd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f94dd0(ManagedObject* const& object)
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
}   // namespace f4m_140f94dd0

// @f4 0x140f94e50
namespace f4m_140f94e50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f94e50(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f94e50

// @f4 0x140f94e70
namespace f4m_140f94e70 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f94e70(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f94e70

// @f4 0x140f94ee0
namespace f4m_140f94ee0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140f94ee0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f94ee0

// @f4 0x140f94f20
namespace f4m_140f94f20 {
void FUN_1400115b0(void* apArg1);

int FUN_140f94f20(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f94f20

// @f4 0x140f94f50
namespace f4m_140f94f50 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
};

struct Object
{
	unsigned __int64 u0;
};

void FUN_140e71390(unsigned __int64, Arg1*, unsigned int, void*);

unsigned int FUN_140f94f50(Object* apThis, Arg1* apArg1)
{
	FUN_140e71390(apThis->u0, apArg1, apArg1->u8, &apArg1->k10);
	return 1;
}
}   // namespace f4m_140f94f50

// @f4 0x140f94f90
namespace f4m_140f94f90 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
};

struct Object
{
	unsigned __int64 u0;
};

void FUN_140e71390(unsigned __int64, Arg1*, unsigned int, void*);

unsigned int FUN_140f94f90(Object* apThis, Arg1* apArg1)
{
	FUN_140e71390(apThis->u0, apArg1, apArg1->u8, &apArg1->k10);
	return 1;
}
}   // namespace f4m_140f94f90

// @f4 0x140f94fe0
namespace f4m_140f94fe0 {
struct Form_140f94fe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f94fe0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f94fe0** form);

struct Functor_140f94fe0
{
    const uint8_t* formType;
    Collector_140f94fe0** collector;

    uint32_t operator()(Form_140f94fe0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f94fe0(Functor_140f94fe0* self, Form_140f94fe0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f94fe0
