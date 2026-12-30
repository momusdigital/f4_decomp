// src/f4staging/f4blk_1403f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x1403f5060
namespace f4m_1403f5060 {
struct TESObjectREFR;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;

struct TESObjectREFR
{
    uint8_t pad0[0x14];
    unsigned int m14; // +0x14
    uint8_t pad18[0xe8];
    void* m100; // +0x100
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0xec];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object5
{
    uint8_t pad0[0x4];
    float m4; // +0x4
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned int m30; // +0x30
};

struct Object7
{
    void* m0; // +0x0
};

struct Object8
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    unsigned int m8; // +0x8
};

struct Object10
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object11
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0xec];
    void* m100; // +0x100
};

struct Object12
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object13
{
    virtual void vf0();
    virtual void* vf1();
    unsigned int m8; // +0x8
};


void* FUN_14000ab60(void*, void*);
void* FUN_14000ac90(void*, void*);
Object6* FUN_14008da30(void*);
Object5* FUN_14008e820(void*, void*);
void* FUN_14008ec40(void*, void*);
void* FUN_14008f050(void*);
void* FUN_1400a3a40(void*, int, float);
void* FUN_140482070(void*);

void FUN_1403f5060(TESObjectREFR* apThis)
{
    Object3* tmp;
    Object11* tmp2;
    void* result;
    Object2* value20;
    Object2* cur;
    void* value3;
    void* result2;
    void* value12;
    void* value10;
    void* value11;
    Object4* value5;
    Object5* result3;
    Object6* result4;
    void* result5;
    void* result6;
    void* value19;
    Object9* sub2;
    void* value16;
    long result7;
    void* result8;
    void* result9;
    Object10* value34;
    Object10* cur2;
    void* result10;
    void* value27;
    void* value25;
    Object6* result11;
    void* value33;
    Object13* sub3;
    void* value30;
    long result12;
    void* result13;
    result = FUN_14008f050(apThis->m100);
    value20 = (Object2*)result;
    if (result != 0)
    {
        cur = (Object2*)result;
        Object7* sub;
        Object8* value13;
        do
        {
            if (!(cur->m8 != 0 || cur->m0 != 0))
            {
                goto L_d8;
            }
            value3 = cur->m0;
            tmp = 0;
            result2 = FUN_14000ab60(value3, &tmp);
            value12 = cur;
            value13 = (Object8*)tmp;
            if (tmp != 0)
            {
                value10 = cur;
                value11 = tmp;
                if ((((uint8_t)(tmp->m10 >> 10) & 1)) != 0)
                {
                    value5 = (Object4*)tmp;
                    result3 = (Object5*)(FUN_14008e820(tmp->m100, apThis));
                    if (result3 != 0)
                    {
                        result4 = (Object6*)FUN_14008da30(value5->m100);
                        result5 = FUN_1400a3a40(&result4->m18, apThis->m14, result3->m4);
                    }
                    result6 = FUN_14008ec40(value5->m100, apThis);
                    value10 = result3;
                    value11 = value5;
                }
                value12 = value10;
                value13 = (Object8*)value11;
            }
            sub = (Object7*)((uint8_t*)cur + 8);
            value19 = sub->m0;
            if (value13 != 0)
            {
                sub2 = (Object9*)&value13->m20;
                value16 = sub->m0;
                result7 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
                if (((result7 - 1) & 0x3ff) == 0)
                {
                    result8 = sub2->vf1();
                }
                value19 = value16;
            }
            cur = (Object2*)value19;
        } while (cur != 0);
        value20 = cur;
    }
    L_d8: ;
    result9 = FUN_140482070(apThis);
    value34 = (Object10*)result9;
    if (result9 != 0)
    {
        cur2 = (Object10*)result9;
        Object12* value28;
        do
        {
            if (!(cur2->m8 != 0 || cur2->m0 != 0))
            {
                goto L_154;
            }
            tmp2 = 0;
            result10 = FUN_14000ac90(cur2, &tmp2);
            value28 = (Object12*)tmp2;
            if (tmp2 != 0)
            {
                value27 = tmp2;
                if ((((uint8_t)(tmp2->m10 >> 10) & 1)) != 0)
                {
                    value25 = tmp2;
                    result11 = (Object6*)FUN_14008da30(tmp2->m100);
                    result11->m30 = apThis->m14;
                    value27 = value25;
                }
                value28 = (Object12*)value27;
            }
            value33 = cur2->m8;
            if (value28 != 0)
            {
                sub3 = (Object13*)&value28->m20;
                value30 = cur2->m8;
                result12 = _InterlockedExchangeAdd((long*)&sub3->m8, -1);
                if (((result12 - 1) & 0x3ff) == 0)
                {
                    result13 = sub3->vf1();
                }
                value33 = value30;
            }
            cur2 = (Object10*)value33;
        } while (cur2 != 0);
        value34 = cur2;
    }
    L_154: ;
}
}   // namespace f4m_1403f5060

// @f4 0x1403f51d0
namespace f4m_1403f51d0 {
struct BSReadWriteLock {
    unsigned int writerThread;
    volatile unsigned int lock;
};
struct BaseExtraList {
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};
struct PromotedOwners : BSTArrayHeapAllocator, BSTArrayBase {
};
struct ExtraPromotedRef : BSExtraData {
    PromotedOwners owners;
};
struct ExtraDataList {
    unsigned int refCount;
    BaseExtraList extraData;
    BSReadWriteLock extraRWLock;
};
struct TESObjectREFR {
    char pad0[0x100];
    ExtraDataList* spExtraList;
};

extern "C" void FUN_141b10930(BSReadWriteLock* lock);
extern "C" void FUN_141b10bf0(BSReadWriteLock* lock);
extern "C" ExtraPromotedRef* FUN_140080680(BaseExtraList* list, unsigned char type);

struct ReadGuard {
    BSReadWriteLock* pLock;
    explicit ReadGuard(BSReadWriteLock* lock) : pLock(lock) { FUN_141b10930(pLock); }
    ~ReadGuard() { if (pLock != nullptr) FUN_141b10bf0(pLock); }
};

bool FUN_1403f51d0(TESObjectREFR* self) // src: PDB 1.10.155 TESObjectREFR::IsPromoted
{
    ExtraDataList* extraList = self->spExtraList;
    ExtraPromotedRef* promoted;
    {
        ReadGuard guard(&extraList->extraRWLock);
        promoted = FUN_140080680(&extraList->extraData, 0x8C);
    }
    return promoted != nullptr && promoted->owners.size != 0;
}
}   // namespace f4m_1403f51d0

// @f4 0x1403f5240
namespace f4m_1403f5240 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::GetAllowPromoteToPersistent, slot 0x59.
extern "C" bool FUN_1403f5240(const TESObjectREFR*)
{
    return true;
}
}   // namespace f4m_1403f5240

// @f4 0x1403f5250
namespace f4m_1403f5250 {
struct Form_1403f5250
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

struct Reference_1403f5250
{
    uint8_t         unk00[0x10];
    uint32_t        flags; // 0x10, bits 5 and 14
    uint8_t         unk14[0xcc];
    Form_1403f5250* base;  // 0xe0
};

// True for a live reference when a target is given, or when its base is not of type 0x28/0x29.
bool FUN_1403f5250(const Reference_1403f5250* ref, void* target)
{
    if (ref)
    {
        uint32_t f = ref->flags;
        if (!((uint8_t)(f >> 5) & 1) && !((uint8_t)(f >> 14) & 1))
        {
            if (target)
            {
                return true;
            }
            bool result = true;
            uint32_t type = ref->base->formType;
            switch (type)
            {
            case 0x28:
            case 0x29:
                result = false;
                break;
            }
            return result;
        }
    }
    return false;
}
}   // namespace f4m_1403f5250

// @f4 0x1403f52a0
namespace f4m_1403f52a0 {
extern void* DAT_1459d6f48;

struct Reference_1403f52a0
{
    uint8_t  unk00[0x10];
    uint32_t flags; // 0x10
    uint8_t  unk14[0xcc];
    void*    unkE0; // 0xe0
};

// True for a live reference (flag bits 5 and 14 clear) whose 0xe0 field is DAT_1459d6f48.
bool FUN_1403f52a0(const Reference_1403f52a0* ref)
{
    bool result = false;
    if (ref)
    {
        uint32_t f = ref->flags;
        if (!((uint8_t)(f >> 5) & 1) && !((uint8_t)(f >> 14) & 1))
        {
            if (ref->unkE0 == DAT_1459d6f48)
            {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_1403f52a0

// @f4 0x1403f52f0
namespace f4m_1403f52f0 {
struct NativeObject_1403f52f0
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint32_t flags;         
};

void* FUN_14040f290(NativeObject_1403f52f0* source, void* target);

bool FUN_1403f52f0(NativeObject_1403f52f0* source, void* target)
{
    bool result = false;
    if (source != nullptr)
    {
        uint32_t flags = source->flags;
        if (((uint8_t)(flags >> 5) & 1) == 0 && ((uint8_t)(flags >> 14) & 1) == 0 && target != nullptr)
        {
            void* assigned = FUN_14040f290(source, target);
            if (assigned == target)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_1403f52f0

// @f4 0x1403f5360
namespace f4m_1403f5360 {
// addr: 0x1403f5360
// src: reasoned

struct Data1403f5360
{
    char unk00[0x40];
    uint8_t flags;   // 40
    char unk41[0xc8 - 0x41];
    void* node;      // c8
};

class Reference1403f5360
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual Data1403f5360* GetData();   // slot 190

    char unk08[0x10 - 0x08];
    uint32_t flags;          // 10
    char unk14[0xb8 - 0x14];
    Data1403f5360* data;     // b8
};

bool FUN_1403f5360(Reference1403f5360* reference)
{
    if (!reference || static_cast<bool>((reference->flags >> 5) & 1) || static_cast<bool>((reference->flags >> 14) & 1))
        return false;

    void* node = 0;
    Data1403f5360* loaded = reference->data;
    if (!loaded)
        loaded = reference->GetData();
    if (loaded && !(loaded->flags & 1))
        node = loaded->node;

    return node ? true : false;
}
}   // namespace f4m_1403f5360

// @f4 0x1403f53d0
namespace f4m_1403f53d0 {
struct FormData_1403f53d0 {
    uint8_t unk00[0x1a];         
    uint8_t type;                
};

struct Form_1403f53d0 {
    uint8_t unk00[0x10];         
    uint32_t flags;              
    uint32_t unk14;              
    uint8_t unk18[0xc8];         
    FormData_1403f53d0* data;    
};

struct Other_1403f53d0 {
    uint8_t unk00[0x14];         
    uint32_t unk14;              
    uint8_t unk18[0xe8];         
    void* unk100;                
};

void* FUN_14008e820(void* obj, Form_1403f53d0* form);
void FUN_14008ea30(void* obj, Form_1403f53d0* form);
bool FUN_1404812d0(Other_1403f53d0* other);
void FUN_14008ec40(void* obj, Form_1403f53d0* form);

bool FUN_1403f53d0(Form_1403f53d0* form, Other_1403f53d0* other)
{
    if (!form)
        return false;

    uint32_t flags = form->flags;
    if (((uint8_t)(flags >> 5) & 1) || ((uint8_t)(flags >> 14) & 1))
        return false;

    uint32_t type = form->data->type;
    if (type == 0x28 || type == 0x29)
        return false;

    bool result = false;
    if (other) {
        if (form->unk14 != other->unk14) {
            if (!FUN_14008e820(other->unk100, form)) {
                FUN_14008ea30(other->unk100, form);
                if (FUN_1404812d0(other))
                    result = true;
                FUN_14008ec40(other->unk100, form);
            } else {
                result = true;
            }
        }
    } else {
        result = true;
    }
    return result;
}
}   // namespace f4m_1403f53d0

// @f4 0x1403f54c0
namespace f4m_1403f54c0 {
struct BGSRefAlias;

struct TESForm {
    virtual ~TESForm();
    uint8_t formHeader[0x08];
    uint32_t formFlags;
    uint8_t formMid[0x06];
    uint8_t formType;
    uint8_t formTail[0x05];

    bool IsDeleted() const {
        return ((formFlags >> 5) & 1) != 0;
    }

    bool IsDisabled() const {
        return ((formFlags >> 14) & 1) != 0;
    }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndHandle;

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t GetRefCount() const {
        return static_cast<uint32_t>(refCountAndHandle) & 0x3FFu;
    }
};

struct TESObjectREFR : public TESForm, public BSHandleRefObject {
    uint8_t refData[0xE0 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    TESForm* baseObject;
};

struct ObjectRefHandle;
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_14000a8a0(ObjectRefHandle* outHandle, TESObjectREFR* ref);
extern "C" ObjectRefHandle* FUN_140481b10(BGSRefAlias* alias, ObjectRefHandle* outHandle);
extern "C" bool FUN_14000ac90(const ObjectRefHandle* handle, TESObjectREFR** outRef);
extern "C" void FUN_140481b40(BGSRefAlias* alias, const ObjectRefHandle* handle, bool flag);
extern "C" bool FUN_140481c80(BGSRefAlias* alias);

struct ObjectRefHandle {
    uint32_t value;

    ObjectRefHandle() {}

    __forceinline explicit ObjectRefHandle(TESObjectREFR* ref) {
        if (ref && ref->GetRefCount() == 0) {
            value = DAT_1438cce04;
        } else {
            FUN_14000a8a0(this, ref);
        }
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;

    explicit NiPointer(T* adoptedPtr = nullptr) : ptr(adoptedPtr) {}

    ~NiPointer() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* Get() const {
        return ptr;
    }
};

// CheckRefMatchesAlias  // src: reasoned
bool FUN_1403f54c0(TESObjectREFR* ref, BGSRefAlias* alias) {
    ObjectRefHandle refHandle;
    refHandle = ObjectRefHandle(ref);

    if (!ref) {
        return false;
    }
    if (ref->IsDeleted()) {
        return false;
    }
    if (ref->IsDisabled()) {
        return false;
    }
    uint32_t baseType = ref->baseObject->formType;
    if (baseType == 0x28 || baseType == 0x29) {
        return false;
    }

    bool matched = false;
    if (alias) {
        ObjectRefHandle prevHandleBuf;
        ObjectRefHandle* prevHandle = FUN_140481b10(alias, &prevHandleBuf);
        TESObjectREFR* prevRaw = nullptr;
        FUN_14000ac90(prevHandle, &prevRaw);

        ObjectRefHandle tempHandle = refHandle;
        FUN_140481b40(alias, &tempHandle, false);
        if (FUN_140481c80(alias)) {
            matched = true;
        }

        NiPointer<TESObjectREFR> prevRef(prevRaw);
        ObjectRefHandle restoreHandle(prevRef.Get());
        FUN_140481b40(alias, &restoreHandle, false);
    }

    return matched;
}
}   // namespace f4m_1403f54c0

// @f4 0x1403f5710
namespace f4m_1403f5710 {
class TESBoundObject;

void* FUN_140154b60(TESBoundObject* object, uint32_t type);

class TESObjectREFR
{
public:
    static bool IsInventoriedRef(TESObjectREFR* ref, int64_t context);

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsTemporaryFlag() const { return (formFlags >> 14) & 1; }

    char pad00[0x10];
    uint32_t formFlags;  // 10
    char pad14[0xE0 - 0x14];
    TESBoundObject* baseObject;  // E0
};

// src: PC_PDB_2019 0x1403f5710
bool TESObjectREFR::IsInventoriedRef(TESObjectREFR* ref, int64_t context)
{
    bool result = false;
    if (ref && !ref->IsDeleted() && !ref->IsTemporaryFlag() && ref->baseObject) {
        if (FUN_140154b60(ref->baseObject, 0x544E4343)) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1403f5710

// @f4 0x1403f5810
namespace f4m_1403f5810 {
struct TESBoundObject
{
    void** vtable;
    void* unk08;
    unsigned int formFlags, formID;
    unsigned short unk18;
    unsigned char cFormType;
};

struct OBJ_REFR
{
    void* unk00;
    float angleX, angleY, angleZ;
    float positionX, positionY, positionZ;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    void** vtable;
    void* unk08;
    unsigned int iFormFlags;
    unsigned int formID;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0;
    void* pParentCell;
    OBJ_REFR data;

    static bool IsWaterRef(TESObjectREFR* apRef, __int64);
};

// src: PC_PDB_2019 0x1403f5810
bool TESObjectREFR::IsWaterRef(TESObjectREFR* apRef, __int64)
{
    if (apRef != nullptr)
    {
        unsigned int iFormFlags = apRef->iFormFlags;
        unsigned char hasFormFlag20 = (unsigned char)((unsigned int)iFormFlags >> 5) & 1;
        if (hasFormFlag20 == 0)
        {
            unsigned char hasFormFlag4000 = (unsigned char)((unsigned int)iFormFlags >> 14) & 1;
            if (hasFormFlag4000 == 0)
            {
                TESBoundObject* pObjectReference = apRef->data.pObjectReference;
                int formType = pObjectReference->cFormType;
                if (formType != 40 && formType != 41)
                {
                    pObjectReference = apRef->data.pObjectReference;
                    if (pObjectReference != nullptr)
                    {
                        if (pObjectReference->cFormType == 27 &&
                            reinterpret_cast<void* (*)(TESBoundObject*)>(pObjectReference->vtable[75])(
                                pObjectReference) != nullptr)
                            return true;
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1403f5810

// @f4 0x1403f5870
namespace f4m_1403f5870 {
// Stand-in for a game form: flags at +0x10, form type byte at +0x1a.
struct Form_FUN_1403f5870
{
	virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59(); virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64(); virtual void Slot65(); virtual void Slot66(); virtual void Slot67(); virtual void Slot68(); virtual void Slot69(); virtual void Slot70(); virtual void Slot71(); virtual void Slot72(); virtual void Slot73(); virtual void Slot74();
	virtual void* Slot75();
	int unk08;
	int unk0c;
	unsigned int flags;
	int unk14;
	short unk18;
	unsigned char formType;
};

// Stand-in for a placed reference: parent at +0xb8, base form at +0xe0.
struct Ref_FUN_1403f5870
{
	void* vtbl;
	int unk08;
	int unk0c;
	unsigned int flags;
	int unk14;
	bool IsDeleted() const { return (flags >> 5) & 1; }
	void* unk18; void* unk20; void* unk28; void* unk30; void* unk38; void* unk40; void* unk48; void* unk50; void* unk58; void* unk60; void* unk68; void* unk70; void* unk78; void* unk80; void* unk88; void* unk90; void* unk98; void* unka0; void* unka8; void* unkb0;
	void* parent;
	void* unkc0; void* unkc8; void* unkd0; void* unkd8;
	Form_FUN_1403f5870* baseForm;
};

bool FUN_1403f5870(Ref_FUN_1403f5870* ref, void* parent)
{
	if (!ref || ref->IsDeleted() || ref->parent != parent)
		return false;
	Form_FUN_1403f5870* base = ref->baseForm;
	if (base && base->formType == 0x1b && base->Slot75())
		return false;
	return true;
}
}   // namespace f4m_1403f5870

// @f4 0x1403f5910
namespace f4m_1403f5910 {
struct FlagObject_1403f5910 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t flags;              
};

struct SourceObject_1403f5910 {
    uint8_t unk00[0x48];         
    uint64_t unk48;              
};

extern uint8_t DAT_145fff0f8;

bool FUN_14081cdb0(void* state);
FlagObject_1403f5910* FUN_140422040(void* target, void* data, bool* changed);
FlagObject_1403f5910* FUN_141cadef0(void* target);
void FUN_1404237e0(void* target, bool** changed);

void FUN_1403f5910(SourceObject_1403f5910* source, void* target)
{
    bool changed;

    if (FUN_14081cdb0(&source->unk48))
    {
        FUN_140422040(target, &DAT_145fff0f8, &changed)->flags |= 0x100;
        return;
    }

    FlagObject_1403f5910* object = FUN_141cadef0(target);
    if (!object)
        return;

    uint32_t flags = object->flags;
    if ((uint8_t)(flags >> 6) & 1)
    {
        flags |= (1 << 8);
        object->flags = flags;
        return;
    }

    if (!(flags & 1))
        return;

    changed = false;
    bool* changedPtr = &changed;
    FUN_1404237e0(target, &changedPtr);
    if (changed)
        object->flags |= 0x100;
}
}   // namespace f4m_1403f5910

// @f4 0x1403f59c0
namespace f4m_1403f59c0 {
// Source: disassembly of 0x1403f59c0, 0x1404159b0, 0x1400ef770, 0x1400ef790 + pdb_class NiTimeController, NiTFlags,
// NiObjectNET, NiAVObject, NiTransform, NiMatrix3, NiPoint4, NiBound, NiNode, NiTArray, NiTObjectArray, BSGeometry, NiProperty;
// pdb_function names of the NiObject vftable slots 2-39 (read from the exe's NiTimeController vftable); shared NiRefObject.h,
// NiPoint3.h, BSFixedString.h.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

template<class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // src: PC_PDB_2019 0x141ba4a90 (vftable slot 2)
    virtual NiNode* IsNode();   // src: PC_PDB_2019 0x140037620 (vftable slot 4)
    virtual const NiNode* IsNode() const;   // src: PC_PDB_2019 0x140037630 (vftable slot 3)
    virtual NiSwitchNode* IsSwitchNode();   // src: PC_PDB_2019 0x140037680 (vftable slot 5)
    virtual BSFadeNode* IsFadeNode();   // src: PC_PDB_2019 0x1400375a0 (vftable slot 6)
    virtual BSMultiBoundNode* IsMultiBoundNode();   // src: PC_PDB_2019 0x1400375e0 (vftable slot 7)
    virtual BSGeometry* IsGeometry();   // src: PC_PDB_2019 0x1400375b0 (vftable slot 8)
    virtual NiTriStrips* IsTriStrips();   // src: PC_PDB_2019 0x1400376a0 (vftable slot 9)
    virtual BSTriShape* IsTriShape();   // src: PC_PDB_2019 0x140037690 (vftable slot 10)
    virtual BSDynamicTriShape* IsDynamicTriShape();   // src: PC_PDB_2019 0x140037590 (vftable slot 11)
    virtual BSSegmentedTriShape* IsSegmentedTriShape();   // src: PC_PDB_2019 0x140037660 (vftable slot 12)
    virtual BSSubIndexTriShape* IsSubIndexTriShape();   // src: PC_PDB_2019 0x140037670 (vftable slot 13)
    virtual NiGeometry* IsNiGeometry();   // src: PC_PDB_2019 0x1400375f0 (vftable slot 14)
    virtual NiTriBasedGeom* IsNiTriBasedGeom();   // src: PC_PDB_2019 0x140037600 (vftable slot 15)
    virtual NiTriShape* IsNiTriShape();   // src: PC_PDB_2019 0x140037610 (vftable slot 16)
    virtual NiParticles* IsParticlesGeom();   // src: PC_PDB_2019 0x140037650 (vftable slot 17)
    virtual NiParticleSystem* IsParticleSystem();   // src: PC_PDB_2019 0x140037640 (vftable slot 18)
    virtual BSLines* IsLinesGeom();   // src: PC_PDB_2019 0x1400375d0 (vftable slot 19)
    virtual NiLight* IsLight();   // src: PC_PDB_2019 0x1400375c0 (vftable slot 20)
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();   // src: PC_PDB_2019 0x140037570 (vftable slot 21)
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();   // src: PC_PDB_2019 0x140037550 (vftable slot 22)
    virtual bhkRigidBody* IsBhkRigidBody() const;   // src: PC_PDB_2019 0x140037580 (vftable slot 23)
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();   // src: PC_PDB_2019 0x140037560 (vftable slot 24)
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();   // src: PC_PDB_2019 0x1400376b0 (vftable slot 25)
    virtual NiObject* CreateClone(NiCloningProcess&);   // src: PC_PDB_2019 0x141b94990 (vftable slot 26)
    virtual void LoadBinary(NiStream& kStream);   // src: PC_PDB_2019 0x141ba6580 (vftable slot 27)
    virtual void LinkObject(NiStream& kStream);   // src: PC_PDB_2019 0x141ba6680 (vftable slot 28)
    virtual bool RegisterStreamables(NiStream& kStream);   // src: PC_PDB_2019 0x141ba66e0 (vftable slot 29)
    virtual void SaveBinary(NiStream& kStream);   // src: PC_PDB_2019 0x141ba6730 (vftable slot 30)
    virtual bool IsEqual(NiObject* pkObject);   // src: PC_PDB_2019 0x141ba6840 (vftable slot 31)
    virtual void ProcessClone(NiCloningProcess& kCloning);   // src: PC_PDB_2019 0x141ba6f70 (vftable slot 32)
    virtual unsigned int GetBlockAllocationSize() const;   // src: PC_PDB_2019 0x141b94e70 (vftable slot 33)
    virtual void PostLinkObject(NiStream&);   // src: PC_PDB_2019 0x141b94e80 (vftable slot 34)
    virtual const NiRTTI* GetStreamableRTTI() const;   // src: PC_PDB_2019 0x141b94e90 (vftable slot 35)
    virtual void SetGroup(NiObjectGroup*);   // src: PC_PDB_2019 0x141b94ea0 (vftable slot 36)
    virtual NiObjectGroup* GetGroup() const;   // src: PC_PDB_2019 0x141b94eb0 (vftable slot 37)
    virtual void FUN_141b94ec0();   // src: reasoned (vftable slot 38 is 0x141b94ec0, a bare ret 0; the 2019 name there is unverified)
    virtual NiControllerManager* IsNiControllerManager();   // src: PC_PDB_2019 0x141b94ed0 (vftable slot 39)

    // @f4-second-body 0x1400ef770
    bool IsExactKindOf(const NiRTTI* pkRTTI) const { return GetRTTI() == pkRTTI; }
    // @f4-second-body 0x1400ef790
    static bool IsExactKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)   // Q14: if/return form (not ?:) gives the game's cmove register
            return false;
        return pkObject->IsExactKindOf(pkRTTI);
    }
};

template<class T, class C> class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }   // src: reasoned (byte test of the flags then shr 5, disasm 0x1404159b0)
    T Flags;
};

class NiTimeController : public NiObject
{
public:
    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    class NiObjectNET* m_pkTarget;
    bool GetManagerControlled() const { return m_uFlags.GetBit(0x20); }   // src: reasoned (flag bit 0x20 tested before the IsNiControllerManager slot, disasm 0x1404159b0)
    NiTimeController* GetNext() const { return m_spNext; }   // src: reasoned (reads m_spNext, disasm 0x1404159b0)
    NiPointer<NiTimeController> m_spNext;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
    NiTimeController* GetControllers() const { return m_spControllers; }   // src: reasoned (reads m_spControllers, disasm 0x1403f59c0)
};

class NiPoint4
{
public:
    float m_pt[4];
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template<class T> class NiTNewInterface;

template<class T, class A> class NiTArray
{
public:
    virtual ~NiTArray();   // src: reasoned (pdb_class puts m_pBase at +0x8 with no base class, so a vftable pointer is at +0x0)
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned int GetSize() const { return m_usSize; }   // src: reasoned (reads m_usSize, disasm 0x1403f59c0)
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }   // src: reasoned (indexes m_pBase, disasm 0x1403f59c0)
};

template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class NiProperty : public NiObjectNET
{
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class TESObjectREFR
{
public:
    static bool HasTimeControllers(NiAVObject* ap3D, bool abExcludeManagerControlled);
};

// NiBillboardNode::ms_RTTI (returned by NiBillboardNode::GetRTTI 0x140648a30; no map name)
extern "C" const NiRTTI DAT_145c0a1f8;

namespace {
// @f4-second-body 0x1404159b0
bool CheckTimeControllers(NiTimeController* apCont, bool abExcludeManagerControlled)   // src: PC_PDB_2019 0x1404159b0
{
    bool bResult = false;   // src: reasoned (result flag, disasm 0x1404159b0); Q14: one result local keeps the jmp tail call (no loop)
    if (apCont)
    {
        if (abExcludeManagerControlled && (apCont->GetManagerControlled() || apCont->IsNiControllerManager()))
            bResult = CheckTimeControllers(apCont->GetNext(), abExcludeManagerControlled);
        else
            bResult = true;
    }
    return bResult;
}
}

// src: PC_PDB_2019 0x1403f59c0
bool TESObjectREFR::HasTimeControllers(NiAVObject* ap3D, bool abExcludeManagerControlled)
{
    bool bResult = false;   // src: reasoned (result flag, disasm 0x1403f59c0)
    if (ap3D)
    {
        if (CheckTimeControllers(ap3D->GetControllers(), abExcludeManagerControlled))
            bResult = true;
        else if (NiObject::IsExactKindOf(&DAT_145c0a1f8, ap3D))   // Q14: if / else-if form gives the game's cmove
            bResult = true;
        BSGeometry* pGeom = ap3D->IsGeometry();   // src: reasoned (IsGeometry result, disasm 0x1403f59c0)
        if (!bResult)
        {
            if (pGeom)
            {
                if (pGeom->spProperties[1])
                    bResult = CheckTimeControllers(pGeom->spProperties[1]->GetControllers(), abExcludeManagerControlled);
                if (!bResult && pGeom->spProperties[0])
                    bResult = CheckTimeControllers(pGeom->spProperties[0]->GetControllers(), abExcludeManagerControlled);
            }
            if (!bResult)
            {
                NiNode* pNode = ap3D->IsNode();   // src: reasoned (IsNode result, disasm 0x1403f59c0)
                if (pNode)
                {
                    unsigned int uiSize = pNode->m_kChildren.GetSize();   // src: reasoned (child count, disasm 0x1403f59c0)
                    for (unsigned int i = 0; i < uiSize; ++i)   // src: reasoned (child index, disasm 0x1403f59c0)
                    {
                        if (HasTimeControllers(pNode->m_kChildren.GetAt(i), false))
                        {
                            bResult = true;   // Q14: set-and-break (not return true) gives the game's register for bResult
                            break;
                        }
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403f59c0

// @f4 0x1403f5b20
namespace f4m_1403f5b20 {
class NiAVObject;
class NiNode;
class bhkNPCollisionObject;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PDB 1.10.155
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode2();
};

class NiAVObject : public NiObject
{
public:
    char pad_008[0x118];
};

// src: PDB 1.10.155
class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);   // src: PDB 1.10.155
    bool IsActive() const;                                                       // src: PDB 1.10.155
};

class TESObjectREFR
{
public:
    static bool IsHavokStillActive(NiAVObject* ap3D);   // src: PC_PDB_2019 0x1403f5b20
};

// src: PC_PDB_2019 0x1403f5b20
bool TESObjectREFR::IsHavokStillActive(NiAVObject* ap3D)
{
    bool bActive = false;
    if (ap3D)
    {
        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(ap3D);
        if (pCollisionObject && pCollisionObject->IsActive())
        {
            bActive = true;
        }
        else
        {
            NiNode* pNode = ap3D->IsNode2();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.m_usSize;
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    if (IsHavokStillActive(pNode->m_kChildren.m_pBase[i].m_pObject))
                    {
                        bActive = true;
                        break;
                    }
                }
            }
        }
    }
    return bActive;
}
}   // namespace f4m_1403f5b20

// @f4 0x1403f5bf0
namespace f4m_1403f5bf0 {
struct ParentCell;
struct ReferenceTarget;
struct CellAttachments;

// Reference-count block embedded in a reference; the low ten bits hold the count.
struct ReferenceHandle
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceState;

    void IncrementReference() { _InterlockedIncrement(&referenceState); }
    void DecrementReference()
    {
        if (((_InterlockedExchangeAdd(&referenceState, -1) - 1) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    virtual void ReferenceVirtual000();
    virtual void ReferenceVirtual001();
    virtual void ReferenceVirtual002();
    virtual void ReferenceVirtual003();
    virtual void ReferenceVirtual004();
    virtual void ReferenceVirtual005();
    virtual void ReferenceVirtual006();
    virtual void ReferenceVirtual007();
    virtual void ReferenceVirtual008();
    virtual void ReferenceVirtual009();
    virtual void ReferenceVirtual010();
    virtual void ReferenceVirtual011();
    virtual void ReferenceVirtual012();
    virtual void ReferenceVirtual013();
    virtual void ReferenceVirtual014();
    virtual void ReferenceVirtual015();
    virtual void ReferenceVirtual016();
    virtual void ReferenceVirtual017();
    virtual void ReferenceVirtual018();
    virtual void ReferenceVirtual019();
    virtual void ReferenceVirtual020();
    virtual void ReferenceVirtual021();
    virtual void ReferenceVirtual022();
    virtual void ReferenceVirtual023();
    virtual void ReferenceVirtual024();
    virtual void ReferenceVirtual025();
    virtual void ReferenceVirtual026();
    virtual void ReferenceVirtual027();
    virtual void ReferenceVirtual028();
    virtual void ReferenceVirtual029();
    virtual void ReferenceVirtual030();
    virtual void ReferenceVirtual031();
    virtual void ReferenceVirtual032();
    virtual void ReferenceVirtual033();
    virtual void ReferenceVirtual034();
    virtual void ReferenceVirtual035();
    virtual void ReferenceVirtual036();
    virtual void ReferenceVirtual037();
    virtual void ReferenceVirtual038();
    virtual void ReferenceVirtual039();
    virtual void ReferenceVirtual040();
    virtual void ReferenceVirtual041();
    virtual void ReferenceVirtual042();
    virtual void ReferenceVirtual043();
    virtual void ReferenceVirtual044();
    virtual void ReferenceVirtual045();
    virtual void ReferenceVirtual046();
    virtual void ReferenceVirtual047();
    virtual void ReferenceVirtual048();
    virtual void ReferenceVirtual049();
    virtual void ReferenceVirtual050();
    virtual void ReferenceVirtual051();
    virtual void ReferenceVirtual052();
    virtual void ReferenceVirtual053();
    virtual void ReferenceVirtual054();
    virtual void ReferenceVirtual055();
    virtual void ReferenceVirtual056();
    virtual void ReferenceVirtual057();
    virtual void ReferenceVirtual058();
    virtual void ReferenceVirtual059();
    virtual void ReferenceVirtual060();
    virtual void ReferenceVirtual061();
    virtual void ReferenceVirtual062();
    virtual void ReferenceVirtual063();
    virtual void ReferenceVirtual064();
    virtual void ReferenceVirtual065();
    virtual void ReferenceVirtual066();
    virtual void ReferenceVirtual067();
    virtual void ReferenceVirtual068();
    virtual void ReferenceVirtual069();
    virtual void ReferenceVirtual070();
    virtual void ReferenceVirtual071();
    virtual void ReferenceVirtual072();
    virtual void ReferenceVirtual073();
    virtual void ReferenceVirtual074();
    virtual void ReferenceVirtual075();
    virtual void ReferenceVirtual076();
    virtual void ReferenceVirtual077();
    virtual void ReferenceVirtual078();
    virtual void ReferenceVirtual079();
    virtual void ReferenceVirtual080();
    virtual void ReferenceVirtual081();
    virtual void ReferenceVirtual082();
    virtual void ReferenceVirtual083();
    virtual void ReferenceVirtual084();
    virtual void ReferenceVirtual085();
    virtual void ReferenceVirtual086();
    virtual void ReferenceVirtual087();
    virtual void ReferenceVirtual088();
    virtual void ReferenceVirtual089();
    virtual void ReferenceVirtual090();
    virtual void ReferenceVirtual091();
    virtual void ReferenceVirtual092();
    virtual void ReferenceVirtual093();
    virtual void ReferenceVirtual094();
    virtual void ReferenceVirtual095();
    virtual void ReferenceVirtual096();
    virtual void ReferenceVirtual097();
    virtual void ReferenceVirtual098();
    virtual void ReferenceVirtual099();
    virtual void ReferenceVirtual100();
    virtual void ReferenceVirtual101();
    virtual void ReferenceVirtual102();
    virtual void ReferenceVirtual103();
    virtual void ReferenceVirtual104();
    virtual void ReferenceVirtual105();
    virtual void ReferenceVirtual106();
    virtual void ReferenceVirtual107();
    virtual void ReferenceVirtual108();
    virtual void ReferenceVirtual109();
    virtual void ReferenceVirtual110();
    virtual void ReferenceVirtual111();
    virtual void ReferenceVirtual112();
    virtual void ReferenceVirtual113();
    virtual void ReferenceVirtual114();
    virtual void ReferenceVirtual115();
    virtual void ReferenceVirtual116();
    virtual void ReferenceVirtual117();
    virtual void ReferenceVirtual118();
    virtual void ReferenceVirtual119();
    virtual void ReferenceVirtual120();
    virtual void ReferenceVirtual121();
    virtual void ReferenceVirtual122();
    virtual void ReferenceVirtual123();
    virtual void ReferenceVirtual124();
    virtual void ReferenceVirtual125();
    virtual void ReferenceVirtual126();
    virtual void ReferenceVirtual127();
    virtual void ReferenceVirtual128();
    virtual void ReferenceVirtual129();
    virtual void ReferenceVirtual130();
    virtual void ReferenceVirtual131();
    virtual void ReferenceVirtual132();
    virtual void ReferenceVirtual133();
    virtual void ReferenceVirtual134();
    virtual void ReferenceVirtual135();
    virtual void ReferenceVirtual136();
    virtual void ReferenceVirtual137();
    virtual void ReferenceVirtual138();
    virtual void ReferenceVirtual139();
    virtual ReferenceTarget* GetTarget();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    ReferenceHandle handle;
    uint64_t reserved30[17];
    ParentCell* parentCell;
};

// Object that is told about the reference's target.
struct AttachedController
{
    virtual void ControllerVirtual000();
    virtual void ControllerVirtual001();
    virtual void ControllerVirtual002();
    virtual void ControllerVirtual003();
    virtual void ControllerVirtual004();
    virtual void ControllerVirtual005();
    virtual void ControllerVirtual006();
    virtual void ControllerVirtual007();
    virtual void ControllerVirtual008();
    virtual void ControllerVirtual009();
    virtual void ControllerVirtual010();
    virtual void ControllerVirtual011();
    virtual void ControllerVirtual012();
    virtual void ControllerVirtual013();
    virtual void ControllerVirtual014();
    virtual void ControllerVirtual015();
    virtual void ControllerVirtual016();
    virtual void ControllerVirtual017();
    virtual void ControllerVirtual018();
    virtual void ControllerVirtual019();
    virtual void ControllerVirtual020();
    virtual void ControllerVirtual021();
    virtual void ControllerVirtual022();
    virtual void ControllerVirtual023();
    virtual void ControllerVirtual024();
    virtual void ControllerVirtual025();
    virtual void ControllerVirtual026();
    virtual void ControllerVirtual027();
    virtual void ControllerVirtual028();
    virtual void ControllerVirtual029();
    virtual void ControllerVirtual030();
    virtual void ControllerVirtual031();
    virtual void ControllerVirtual032();
    virtual void ControllerVirtual033();
    virtual void ControllerVirtual034();
    virtual void ControllerVirtual035();
    virtual void ControllerVirtual036();
    virtual void ControllerVirtual037();
    virtual void ControllerVirtual038();
    virtual void ControllerVirtual039();
    virtual void ControllerVirtual040();
    virtual void ControllerVirtual041();
    virtual void ControllerVirtual042();
    virtual void ControllerVirtual043();
    virtual void ControllerVirtual044();
    virtual void ControllerVirtual045();
    virtual void ControllerVirtual046();
    virtual void ControllerVirtual047();
    virtual void ControllerVirtual048();
    virtual void ControllerVirtual049();
    virtual void ControllerVirtual050();
    virtual void ControllerVirtual051();
    virtual void ControllerVirtual052();
    virtual void ControllerVirtual053();
    virtual void ControllerVirtual054();
    virtual void ControllerVirtual055();
    virtual void ControllerVirtual056();
    virtual void ControllerVirtual057();
    virtual void SetTarget(ReferenceTarget* target, bool immediately);
};

struct CellAttachments
{
    uint8_t reserved000[0x128];
    AttachedController** controllers;
    uint16_t capacity;
    uint16_t count;
};

ObjectReference* FUN_140408580(const uint32_t* handle);
CellAttachments* FUN_1403b30f0(ParentCell* cell);

// Looks up the reference behind handle; for a reference that is not an actor and lies in a cell, hands its target to
// the cell's fifth attached controller.
void FUN_1403f5bf0(const uint32_t* handle)
{
    ObjectReference* reference = FUN_140408580(handle);
    if (reference)
    {
        reference->handle.IncrementReference();
        ObjectReference* actor = reference->formType == 0x41 ? reference : 0;
        if (!actor && reference->parentCell)
        {
            ReferenceTarget* target = reference->GetTarget();
            CellAttachments* attachments = FUN_1403b30f0(reference->parentCell);
            AttachedController* controller = 0;
            if (attachments && 4 < attachments->count)
            {
                controller = attachments->controllers[4];
            }
            if (target && controller)
            {
                controller->SetTarget(target, true);
            }
        }
        reference->handle.DecrementReference();
    }
}
}   // namespace f4m_1403f5bf0

// @f4 0x1403f5cc0
namespace f4m_1403f5cc0 {
struct Object;
struct Object2;

struct Object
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
    virtual void* vf140();
    uint8_t pad8[0x12];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
    uint8_t pad2c[0x8c];
    void* mb8; // +0xb8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void* FUN_1403e0090(void*, Object*, int, int);
unsigned char FUN_1403f5b20(void*);
Object* FUN_140408580();

void FUN_1403f5cc0()
{
    Object* result = (Object*)FUN_140408580();
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m28);
        if ((result->m1a == 0x41 ? result : 0) == 0 && result->mb8 != (result->m1a == 0x41 ? result : 0))
        {
            void* result2 = result->vf140();
            unsigned char result3 = FUN_1403f5b20(result2);
            if (result3 == 0)
            {
                FUN_1403e0090(result->mb8, result, 0, 0);
            }
        }
        Object2* sub = (Object2*)&result->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
            return;
        }
    }
}
}   // namespace f4m_1403f5cc0

// @f4 0x1403f5d50
namespace f4m_1403f5d50 {
// Callee: returns whether the list holds an entry matching the reference's state.
uint8_t FUN_1400989a0(void* extraData);

// Queries the extra-data list owned by this reference.
uint8_t FUN_1403f5d50(void* self)
{
    return FUN_1400989a0(*(void**)((uint8_t*)self + 0x100));
}
}   // namespace f4m_1403f5d50

// @f4 0x1403f5e90
namespace f4m_1403f5e90 {
// True when the reference has extra data of type 0x88 (ExtraDataList at +0x100, looked up under its lock by
// FUN_140080680) and that extra data agrees (FUN_1400c01b0). Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock1403f5e90
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void FUN_141b10930(BSReadWriteLock1403f5e90* lock) throw();   // BSReadWriteLock::LockForWrite
void FUN_141b10bf0(BSReadWriteLock1403f5e90* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock1403f5e90
{
    BSAutoWriteLock1403f5e90(BSReadWriteLock1403f5e90* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoWriteLock1403f5e90()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    BSReadWriteLock1403f5e90* lock;
};

struct BSExtraData1403f5e90
{
    bool FUN_1400c01b0() const;
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList1403f5e90
{
    BSExtraData1403f5e90* FUN_140080680(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList1403f5e90
{
    BSExtraData1403f5e90* GetByType(uint8_t type)
    {
        BSAutoWriteLock1403f5e90 locker(&lock);
        return list.FUN_140080680(type);
    }

    void* vtable;                        // 00
    BaseExtraList1403f5e90 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock1403f5e90 lock;       // 20
};

struct Reference1403f5e90
{
    bool HasActiveExtra();

    char unk000[0x100];
    ExtraDataList1403f5e90* extraList;   // 100
};

bool Reference1403f5e90::HasActiveExtra()
{
    BSExtraData1403f5e90* extra = extraList->GetByType(0x88);
    return extra && extra->FUN_1400c01b0();
}
}   // namespace f4m_1403f5e90

// @f4 0x1403f5f00
namespace f4m_1403f5f00 {
uint32_t FUN_1403f5f00(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
        if (!(value2 != 0x2d)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
            if (!(value3 == 0)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x1c0);
                return value4;
            }
            return (static_cast<uint32_t>(value1) | 0xffffffffu);
        }
        return (static_cast<uint32_t>(value1) | 0xffffffffu);
    }
    return (static_cast<uint32_t>(value1) | 0xffffffffu);
}
}   // namespace f4m_1403f5f00

// @f4 0x1403f5f30
namespace f4m_1403f5f30 {
uint32_t FUN_1403f5f30(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
        if (!(value2 != 0x2d)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
            if (!(value3 == 0)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x200);
                return value4;
            }
            return (static_cast<uint32_t>(value1) | 0xffffffffu);
        }
        return (static_cast<uint32_t>(value1) | 0xffffffffu);
    }
    return (static_cast<uint32_t>(value1) | 0xffffffffu);
}
}   // namespace f4m_1403f5f30

// @f4 0x1403f5f60
namespace f4m_1403f5f60 {
struct FUN_1403f5f60_Sub {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct FUN_1403f5f60_Result {
    uint8_t unk00[0x1c4];
    uint32_t unk1c4;
};

struct FUN_1403f5f60_Obj {
    void** vtable;
};

extern "C" int32_t FUN_1403f5f60(FUN_1403f5f60_Obj* self)
{
    FUN_1403f5f60_Sub* sub = *reinterpret_cast<FUN_1403f5f60_Sub**>(reinterpret_cast<uint8_t*>(self) + 0xe0);
    if (sub != nullptr && sub->unk1a == 0x2D) {
        void** vtable = self->vtable;
        typedef FUN_1403f5f60_Result* (*GetFunc)(FUN_1403f5f60_Obj*);
        FUN_1403f5f60_Result* result = reinterpret_cast<GetFunc>(vtable[0x488 / 8])(self);
        if (result != nullptr) {
            return static_cast<int32_t>(result->unk1c4);
        }
    }
    return -1;
}
}   // namespace f4m_1403f5f60
