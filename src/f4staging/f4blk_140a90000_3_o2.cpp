// src/f4staging/f4blk_140a90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <atomic>

// @f4 0x140a931b0
namespace f4m_140a931b0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x118 guarded by the lock at +0x11c.
struct LockedFlagF118L11c {
    char unk00[0x118];
    bool flag;            // 118
    char pad[0x3];
    BSSpinLock lock;      // 11c
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool FUN_140a931b0(LockedFlagF118L11c* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140a931b0

// @f4 0x140a932e0
namespace f4m_140a932e0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);

struct LockedHolder_140a932e0 {
    uint8_t unk000[0x1a0];
    uint8_t state1a0;
    uint8_t flag1a1;
    uint8_t unk1a2[0x1a4 - 0x1a2];
    BSSpinLock lock;
};

bool FUN_140a932e0(LockedHolder_140a932e0* holder)
{
    BSSpinLock* lock = &holder->lock;
    FUN_1400244d0(lock, 0);

    bool result = false;
    if (holder->flag1a1 != 0)
    {
        result = (holder->state1a0 == 1);
    }

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace f4m_140a932e0

// @f4 0x140a93360
namespace f4m_140a93360 {
class TESObjectREFR; // src: PDB 1.10.155
class TESKey;        // src: PDB 1.10.155
struct REFR_LOCK;    // src: PDB 1.10.155

// src: PDB 1.10.155
struct ExtraLock : BSExtraData
{
	REFR_LOCK* pLock;
};

// src: PDB 1.10.155
struct REFR_LOCK
{
	uint8_t cBaseLevel;
	TESKey* pKey;
	char cFlags;
	uint32_t uiNumTries;
};

// TESObjectREFR::GetExtraLock // src: PDB 1.10.155
ExtraLock* FUN_140480070(TESObjectREFR* arContainerRef);
// TESObjectREFR::GetLock // src: PDB 1.10.155
REFR_LOCK* FUN_14047fee0(TESObjectREFR* arContainerRef);

// `anonymous namespace'::IsContainerLocked // src: PDB 1.10.155
bool FUN_140a93360(TESObjectREFR* arContainerRef)
{
	REFR_LOCK* pLock;
	if (FUN_140480070(arContainerRef) != nullptr)
		pLock = FUN_140480070(arContainerRef)->pLock;
	else
		pLock = FUN_14047fee0(arContainerRef);

	if (pLock != nullptr && (pLock->cFlags & 1) != 0)
		return true;
	return false;
}
}   // namespace f4m_140a93360

// @f4 0x140a933b0
namespace f4m_140a933b0 {
extern uint64_t DAT_145a65a60;
extern uint64_t DAT_145a65a68;
extern uint64_t DAT_145a65a70;
extern uint64_t DAT_145a65a78;
extern uint64_t DAT_145a65a80;
extern uint64_t DAT_145a65a88;

uint64_t* FUN_140a933b0(int index)
{
    uint64_t* result = 0;
    switch (index)
    {
    case 0:
        result = &DAT_145a65a60;
        break;
    case 2:
    case 3:
        result = &DAT_145a65a68;
        break;
    case 1:
        result = &DAT_145a65a70;
        break;
    case 4:
        result = &DAT_145a65a78;
        break;
    case 5:
        result = &DAT_145a65a80;
        break;
    case 6:
    case 7:
        result = &DAT_145a65a88;
        break;
    }
    return result;
}
}   // namespace f4m_140a933b0

// @f4 0x140a93440
namespace f4m_140a93440 {
struct Object;
struct Type1_e0;
struct Local8;

struct Object
{
	char pad00[0xe0];
	Type1_e0* pe0;
	char pade8[0x18];
	unsigned __int64 u100;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local8
{
	char pad00[0x8];
};

unsigned int FUN_1401439b0();
unsigned __int64 FUN_140411410(Object*, void*);
unsigned __int64 FUN_14008f490(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_140143720(Object*, unsigned char, unsigned int);

unsigned __int64 FUN_140a93440(Object* apThis)
{
	Local8 kLocal8;
	unsigned __int64 v2;
	v2 = (unsigned __int64)apThis->pe0;
	if (apThis->pe0->u1a == 0x1f)
	{
	unsigned int r0 = FUN_1401439b0();
	unsigned int v0 = (unsigned int)r0 - 3;
	if ((v0))
	{
	if ((v0 - 1))
	{
	return v0 - 1;
	}
	unsigned __int64 v1 = apThis->u100;
	unsigned __int64 r1 = FUN_140411410(apThis, &kLocal8);
	unsigned __int64 r2 = FUN_14008f490(v1, r1);
	return r2;
	}
	unsigned __int64 r3 = FUN_140143720(apThis, 1, 0);
	v2 = r3;
	}
	return v2;
}
}   // namespace f4m_140a93440

// @f4 0x140a934b0
namespace f4m_140a934b0 {
struct ExtraDataList_140a934b0;
struct TESFurniture_140a934b0;

struct KeywordForm_140a934b0
{
    virtual void Unknown0();
    virtual bool HasKeyword(void* apKeyword, void* apArg);
};

struct TESFurniture_140a934b0
{
    char pad00[0x1a];
    unsigned char cFormType;                     // 0x1a
    char pad1b[0xd8 - 0x1b];
    KeywordForm_140a934b0 keywordForm;           // 0xd8
    char pade0[0x178 - 0xe0];
    unsigned char cType;                         // 0x178
};

struct TESObjectREFR_140a934b0
{
    char pad00[0xe0];
    TESFurniture_140a934b0* pObjectReference;    // 0xe0
    char pade8[0x100 - 0xe8];
    ExtraDataList_140a934b0* pExtraList;         // 0x100
};

extern "C" unsigned __int64 DAT_145aa4388;

extern "C" bool FUN_14047c9a0(TESObjectREFR_140a934b0* apRef) throw();
extern "C" int FUN_1401439b0(TESObjectREFR_140a934b0* apRef) throw();
extern "C" void FUN_140143720(TESObjectREFR_140a934b0* apRef, bool aOpen, bool aForce) throw();
extern "C" unsigned __int64 FUN_140411410(TESObjectREFR_140a934b0* apRef, unsigned int* apHandle) throw();
extern "C" void FUN_14008f490(ExtraDataList_140a934b0* apList, unsigned __int64 aHandle) throw();
extern "C" void* FUN_1401e29d0() throw();
extern "C" bool FUN_1403151f0(TESFurniture_140a934b0* apFurniture, void* apRef) throw();
extern "C" void FUN_1403f7650(void* apPlayer) throw();

void CloseContainer(TESObjectREFR_140a934b0* arContainer) // src: PC_PDB_2019 0x140a934b0
{
    TESFurniture_140a934b0* pObjectReference =
        FUN_14047c9a0(arContainer) ? arContainer->pObjectReference : nullptr;
    ExtraDataList_140a934b0* pPtr;
    unsigned int handle;

    if (arContainer->pObjectReference->cFormType == 31)
    {
        switch (FUN_1401439b0(arContainer))
        {
        case 1:
            FUN_140143720(arContainer, false, false);
            return;
        case 2:
            pPtr = arContainer->pExtraList;
            FUN_14008f490(pPtr, FUN_140411410(arContainer, &handle));
            return;
        }
    }
    else if (pObjectReference != nullptr)
    {
        if (pObjectReference->keywordForm.HasKeyword(FUN_1401e29d0(), nullptr)
            || (FUN_1403151f0(pObjectReference, nullptr) && pObjectReference->cType == 8))
        {
            FUN_1403f7650((void*)DAT_145aa4388);
        }
    }
}
}   // namespace f4m_140a934b0

// @f4 0x140a93730
namespace f4m_140a93730 {
class CopySource;
struct CopyResult;

void FUN_140a93640(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* FUN_140a93730(const CopySourceHolder* holder, CopyResult* out)
{
    FUN_140a93640(holder->source, out);
    return out;
}
}   // namespace f4m_140a93730

// @f4 0x140a93760
namespace f4m_140a93760 {
inline long AtomicDecrementXadd(volatile long* v) { long count = _InterlockedExchangeAdd(v, -1) - 1; return count; }

struct BSPointerHandle_140a93760
{
    BSPointerHandle_140a93760(const BSPointerHandle_140a93760& aRhs) throw() : uiHandle(aRhs.uiHandle) {}
    BSPointerHandle_140a93760& operator=(const BSPointerHandle_140a93760& aRhs) throw() { uiHandle = aRhs.uiHandle; return *this; }

    uint32_t uiHandle;
};

template <class T>
class BSTOptional_140a93760
{
public:
    BSTOptional_140a93760& operator=(const T& aValue) throw()
    {
        if (bHasValue)
            Value = aValue;
        else
        {
            new (&Value) T(aValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

struct RefBase_140a93760
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;
};

struct Info_140a93760
{
    char pad[0x1a];
    uint8_t kind;               // 0x1a
};

struct Reference_140a93760
{
    char pad00[0x20];
    RefBase_140a93760 ref;      // 0x20
    char pad30[0xe0 - 0x30];
    Info_140a93760* info;       // 0xe0
};

struct BSPointerHandle_140a93760;
struct Part_140a93760
{
    BSPointerHandle_140a93760 FUN_140411410();
};

struct Lambda_140a93640
{
    BSPointerHandle_140a93760 FUN_140a93640() const;
};

struct Cache_140a93760
{
    BSTOptional_140a93760<BSPointerHandle_140a93760> handle;  // 0x00
    Lambda_140a93640* getter;                                   // 0x08
};

void FUN_14000ab60(const BSPointerHandle_140a93760* handle, Reference_140a93760** reference);
Part_140a93760* FUN_1401f5800(Reference_140a93760* reference);
bool FUN_14040c6d0(Part_140a93760* part);
bool FUN_1403151f0(Info_140a93760* info, void* arg);

// src: PC_PDB_2019 0x140a93760 (HUDQuickContainerDataModel.cpp lambda operator())
struct Getter_140a93760
{
    Cache_140a93760* cache;

    BSPointerHandle_140a93760 FUN_140a93760() const;
};

BSPointerHandle_140a93760 Getter_140a93760::FUN_140a93760() const
{
    Cache_140a93760* c = cache;
    if (!c->handle.bHasValue)
    {
        BSPointerHandle_140a93760 handle = c->getter->FUN_140a93640();
        c->handle = handle;
    }
    BSPointerHandle_140a93760 result(c->handle.Value);
    Reference_140a93760* spcontainer = 0;
    FUN_14000ab60(&result, &spcontainer);
    Reference_140a93760* ref = spcontainer;
    if (ref->info->kind == 0x2a)
    {
        Part_140a93760* part = FUN_1401f5800(ref);
        if (part && !FUN_14040c6d0(part) && ref->info && FUN_1403151f0(ref->info, 0))
        {
            result = part->FUN_140411410();
        }
    }
    RefBase_140a93760* r = &ref->ref;
    if ((AtomicDecrementXadd(&r->refCount) & 0x3ff) == 0)
        r->Destroy();
    return result;
}
}   // namespace f4m_140a93760

// @f4 0x140a93850
namespace f4m_140a93850 {
class CopySource;
struct CopyResult;

void FUN_140a93760(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* FUN_140a93850(const CopySourceHolder* holder, CopyResult* out)
{
    FUN_140a93760(holder->source, out);
    return out;
}
}   // namespace f4m_140a93850

// @f4 0x140a93880
namespace f4m_140a93880 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    void* m0;
};

void FUN_14000ab60(void*, void*);
void FUN_140a93640(void*, void*);

void* FUN_140a93880(Object* apArg1, Object3* apArg2)
{
    int tmp;
    Object2* value = apArg1->m0;
    if (value->m4 == 0)
    {
        FUN_140a93640(value->m8, &tmp);
        if (value->m4 == 0)
        {
            (&value->m0)[0] = tmp;
            value->m4 = 1;
        }
        else
        {
            (&value->m0)[0] = tmp;
        }
    }
    apArg2->m0 = 0;
    FUN_14000ab60(value, apArg2);
    return apArg2;
}
}   // namespace f4m_140a93880

// @f4 0x140a93930
namespace f4m_140a93930 {
struct Object;
struct Object2;
struct Object3;
struct Object5;

struct Object
{
    void* m0;
    Object3* m8;
    void* m10;
    Object5* m18;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t m0;
    uint8_t m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object5
{
    uint32_t m0;
    uint8_t m4;
    uint8_t pad5[0x3];
    void* m8;
};

bool FUN_140a91a40(void*, void*);
void FUN_140a93640(void*, void*);
Object2* FUN_140a9e540(void*);

bool FUN_140a93930(Object* apArg1)
{
    int tmp;
    int tmp2;
    if (FUN_140a9e540(apArg1->m0)->m0 != 0)
    {
        Object3* value4 = apArg1->m8;
        if (value4->m1 == 0)
        {
            (&value4->m0)[0] = *(uint8_t*)((uint8_t*)value4->m8 + 0x118);
            value4->m1 = 1;
        }
        if (value4->m0 == 0)
        {
            Object5* value6 = apArg1->m18;
            if (value6->m4 == 0)
            {
                Object5* value5 = value6;
                FUN_140a93640(value5->m8, &tmp);
                int result = (&tmp)[0];
                if (value5->m4 == 0)
                {
                    (&value5->m0)[0] = result;
                    value5->m4 = 1;
                    value6 = value5;
                }
                else
                {
                    (&value5->m0)[0] = result;
                }
            }
            tmp2 = value6->m0;
            if (FUN_140a91a40(apArg1->m10, &tmp2))
            {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140a93930

// @f4 0x140a939e0
namespace f4m_140a939e0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag byte at +0x100 kept under its spin lock at +0x108.
struct LockedFlagOwner_108_100 {
    char unk000[0x100];
    bool flag;  // 100
    char unk101[0x7];
    BSSpinLock lock;  // 108
};

// src: reasoned name. A functor holding the object.
struct LockedFlagReader_108_100 {
    LockedFlagOwner_108_100* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Reads the owner's flag under its lock.
bool FUN_140a939e0(LockedFlagReader_108_100* reader)
{
    LockedFlagOwner_108_100* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    return owner->flag;
}
}   // namespace f4m_140a939e0

// @f4 0x140a93a60
namespace f4m_140a93a60 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x48.
struct ValueSource {
    char unk00[0x48];
    char value[1];  // 48
};

void FUN_140a8f960(CopiedValue* out, const void* value);  // builds the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder {
    ValueSource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Builds out from the held source's value and returns it.
CopiedValue* FUN_140a93a60(const ValueSourceHolder* holder, CopiedValue* out)
{
    FUN_140a8f960(out, holder->source->value);
    return out;
}
}   // namespace f4m_140a93a60

// @f4 0x140a93aa0
namespace f4m_140a93aa0 {
extern "C" void* FUN_140a9f040(void* self);

struct Cls_140a93aa0 {
    void* unk00;
};

struct Out_140a93aa0 {
    uint32_t value;
};

extern "C" Out_140a93aa0* FUN_140a93aa0(Cls_140a93aa0* self, Out_140a93aa0* out)
{
    void* p = FUN_140a9f040(self->unk00);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x88);
    out->value = v;
    return out;
}
}   // namespace f4m_140a93aa0

// @f4 0x140a93af0
namespace f4m_140a93af0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0;
    Object2* m8;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object4
{
    uint8_t pad0[0x88];
    int m88;
};

void FUN_140a93640(void*, void*);
Object4* FUN_140a9f040(void*);

bool FUN_140a93af0(Object* apArg1)
{
    int tmp;
    Object2* value3 = apArg1->m8;
    if (apArg1->m8->m4 == 0)
    {
        Object2* value = apArg1->m8;
        FUN_140a93640(apArg1->m8->m8, &tmp);
        int result = *(int*)((uint8_t*)&tmp + 0);
        if (value->m4 == 0)
        {
            (&value->m0)[0] = result;
            value->m4 = 1;
        }
        else
        {
            (&value->m0)[0] = result;
        }
        value3 = value;
    }
    Object3* value7 = apArg1->m0;
    if (apArg1->m0->m4 == 0)
    {
        Object3* value4 = apArg1->m0;
        Object4* result2 = FUN_140a9f040(apArg1->m0->m8);
        if (value4->m4 == 0)
        {
            (&value4->m0)[0] = result2->m88;
            value4->m4 = 1;
        }
        else
        {
            (&value4->m0)[0] = result2->m88;
        }
        value7 = value4;
    }
    return (value7->m0 != value3->m0);
}
}   // namespace f4m_140a93af0

// @f4 0x140a93b80
namespace f4m_140a93b80 {
extern "C" void* FUN_140a9f040(void* self);

struct Cls_140a93b80 {
    void* unk00;
};

struct Field_140a93b80 {
    uint8_t unk00[0x8c];
    uint32_t value;
};

extern "C" uint32_t* FUN_140a93b80(Cls_140a93b80* self, uint32_t* out)
{
    Field_140a93b80* p = static_cast<Field_140a93b80*>(FUN_140a9f040(self->unk00));
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t v = p->value;
    *out = v;
    return out;
}
}   // namespace f4m_140a93b80

// @f4 0x140a93bd0
namespace f4m_140a93bd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0;
    Object2* m8;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    uint8_t pad0[0x8c];
    int m8c;
};

struct Object4
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

void FUN_140a93760(void*, void*);
Object3* FUN_140a9f040(void*);

bool FUN_140a93bd0(Object* apArg1)
{
    int tmp;
    Object2* value4 = apArg1->m8;
    if (apArg1->m8->m4 == 0)
    {
        Object2* value = apArg1->m8;
        Object3* result = FUN_140a9f040(apArg1->m8->m8);
        if (value->m4 == 0)
        {
            (&value->m0)[0] = result->m8c;
            value->m4 = 1;
        }
        else
        {
            (&value->m0)[0] = result->m8c;
        }
        value4 = value;
    }
    Object4* value7 = apArg1->m0;
    if (apArg1->m0->m4 == 0)
    {
        Object4* value5 = apArg1->m0;
        FUN_140a93760(apArg1->m0->m8, &tmp);
        if (value5->m4 == 0)
        {
            (&value5->m0)[0] = tmp;
            value5->m4 = 1;
        }
        else
        {
            (&value5->m0)[0] = tmp;
        }
        value7 = value5;
    }
    return (value7->m0 != value4->m0);
}
}   // namespace f4m_140a93bd0

// @f4 0x140a93c60
namespace f4m_140a93c60 {
// The cached type descriptor of the lazily initialised value.  src: reasoned name
struct TypeDescriptor {
    uint8_t m_pad00[0x88];
    uint32_t m_field88;  // +0x88
};

// The source the descriptor is resolved from.  src: reasoned name
struct DescriptorSource {
    uint8_t m_pad00[0x08];
};

// The lazily initialised state.  src: reasoned name
struct CachedState {
    uint32_t m_value;            // +0x00
    uint8_t m_ready;             // +0x04
    uint8_t m_pad05[3];
    DescriptorSource* m_source;  // +0x08
};

// The wrapper holding the state pointer.  src: reasoned name
struct StateWrapper {
    CachedState* m_state;  // +0x00
};

// Resolves the source to its type descriptor.  src: traced callee
extern "C" TypeDescriptor* FUN_140a9f040(DescriptorSource* source);
// Looks the value up for the state into the caller's slot.  src: traced callee
extern "C" void FUN_14000ab60(CachedState* state, void** out);

// Returns the cached value for the state, resolving its type on first use.
// src: reasoned name
void** GetCachedValue(StateWrapper* wrapper, void** out)
{
    CachedState* state = wrapper->m_state;

    if (state->m_ready == 0) {
        uint32_t& value = FUN_140a9f040(state->m_source)->m_field88;
        state->m_value = value;
        if (state->m_ready == 0)
            state->m_ready = 1;
    }

    *out = 0;
    FUN_14000ab60(state, out);

    return out;
}
}   // namespace f4m_140a93c60

// @f4 0x140a93ce0
namespace f4m_140a93ce0 {
struct Object;
struct Type1_0;
struct Result1;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Membera0_Result1
{
	char data[0x8];
};

struct Result1
{
	char pad00[0xa0];
	Membera0_Result1 ka0;
};

unsigned char FUN_140a939e0(void*);
Result1* FUN_140a9f040(unsigned __int64);
unsigned int FUN_141b42a90(void*);

unsigned char FUN_140a93ce0(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = FUN_140a939e0(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Result1* r1 = FUN_140a9f040(apThis->u8);
	unsigned int r2 = FUN_141b42a90(&r1->ka0);
	if ((unsigned int)r2)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a93ce0

// @f4 0x140a93d70
namespace f4m_140a93d70 {
extern "C" bool FUN_140a939e0(void* self);
extern "C" bool FUN_140a93930(void* self);

struct Cls_140a93d70 {
    void* unk00;
    void* unk08;
};

struct Node_140a93d70 {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    uint8_t unk08[1];
};

extern "C" bool FUN_140a93d70(Cls_140a93d70* self)
{
    Node_140a93d70* a = static_cast<Node_140a93d70*>(self->unk00);
    if (a->flag1 == 0) {
        bool r = FUN_140a939e0(a->unk08);
        a->flag0 = r;
        if (a->flag1 == 0) {
            a->flag1 = 1;
        }
    }
    Node_140a93d70* b = static_cast<Node_140a93d70*>(self->unk08);
    if (b->flag1 == 0) {
        bool r = FUN_140a93930(b->unk08);
        b->flag0 = r;
        if (b->flag1 == 0) {
            b->flag1 = 1;
        }
    }
    return a->flag0 != b->flag0;
}
}   // namespace f4m_140a93d70

// @f4 0x140a93e00
namespace f4m_140a93e00 {
class GlobalCallTarget;
class GlobalCallValue;

extern GlobalCallTarget* DAT_1458d0898;  // the target of the call

GlobalCallValue* FUN_14204c270(void* first, void* second);   // makes the value from the arguments
void FUN_142042160(GlobalCallTarget* target, GlobalCallValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Makes the value from the arguments and passes it to
// 0x142042160 on the global target (read before the first call).
void FUN_140a93e00(void* first, void* second)
{
    GlobalCallTarget* target = DAT_1458d0898;
    FUN_142042160(target, FUN_14204c270(first, second));
}
}   // namespace f4m_140a93e00

// @f4 0x140a93e30
namespace f4m_140a93e30 {
class GlobalCallTarget;
class GlobalCallValue;

extern GlobalCallTarget* DAT_1458d0898;  // the target of the call

GlobalCallValue* FUN_14204c270(void* first, void* second);   // makes the value from the arguments
void FUN_142042160(GlobalCallTarget* target, GlobalCallValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Makes the value from the arguments and passes it to
// 0x142042160 on the global target (read before the first call).
void FUN_140a93e30(void* first, void* second)
{
    GlobalCallTarget* target = DAT_1458d0898;
    FUN_142042160(target, FUN_14204c270(first, second));
}
}   // namespace f4m_140a93e30

// @f4 0x140a93e90
namespace f4m_140a93e90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x88];
    int m88; // +0x88
};

struct Object5
{
    unsigned char m0; // +0x0
};

unsigned char FUN_140a93930(void*);
Object5* FUN_140a9e710(void*, void*);

// src: PC_PDB_2019 names this a lambda's operator(), which has no name a source can spell, so the placeholder stays
bool FUN_140a93e90(Object* apArg1)
{
    Object2* value2 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        value->m0 = FUN_140a93930(&apArg1->m0->m8);
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value2 = value;
    }
    if (value2->m0 != 0)
    {
        Object3* value6 = apArg1->m8;
        if (apArg1->m8->m4 == 0)
        {
            Object3* value3 = apArg1->m8;
            apArg1->m8->m0 = apArg1->m8->m8->m88;
            value3->m4 = 1;
            value6 = value3;
        }
        if (value6->m0 == 2 && (FUN_140a9e710(apArg1->m10, value6))->m0 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a93e90

// @f4 0x140a93f20
namespace f4m_140a93f20 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Returns a copy of the info block (+0x20) of the first entry in the referenced small array (BSTSmallArray layout:
// top bit of the capacity word marks the inline buffer): its BSString text (set via FUN_140044040, "" when empty),
// counted object, value and flag. Real names unknown.

extern const char DAT_142c4bb83[];   // ""

// src: modding community (BSStringT<char>)
struct BSString140abaed0
{
    BSString140abaed0(const BSString140abaed0& other) : data(0), length(0), capacity(0)
    {
        FUN_140044040(other.data ? other.data : DAT_142c4bb83, 0);
    }
    void FUN_140044040(const char* text, uint32_t length) throw();

    char* data;         // 00
    uint16_t length;    // 08
    uint16_t capacity;  // 0a
};

// src: Gamebryo (NiRefObject)
struct NiRefObject140abaed0
{
    void* vtable;                 // 00
    volatile long m_uiRefCount;   // 08
};

// src: Gamebryo (NiPointer<T> copy)
struct NiPointer140abaed0
{
    NiPointer140abaed0(const NiPointer140abaed0& other) : m_pObject(other.m_pObject)
    {
        if (other.m_pObject)
            _InterlockedIncrement(&other.m_pObject->m_uiRefCount);
    }

    NiRefObject140abaed0* m_pObject;
};

struct Info140abaed0
{
    BSString140abaed0 text;          // 00
    NiPointer140abaed0 object;       // 10
    uint32_t value;                  // 18
    bool flag;                       // 1c
};

struct Entry140abaed0
{
    char unk00[0x20];
    Info140abaed0 info;              // 20
};

struct EntrySmallArray140abaed0
{
    const Entry140abaed0& front() const
    {
        const Entry140abaed0* items = (capacity & 0x80000000) ? (const Entry140abaed0*)local : (const Entry140abaed0*)heap;
        return items[0];
    }

    uint32_t capacity;   // 00
    union
    {
        void* heap;      // 08
        char local[8];
    };
};

struct Owner140abaed0
{
    Info140abaed0 GetFirstInfo_140a93f20() const;

    EntrySmallArray140abaed0* entries;   // 00
};

Info140abaed0 Owner140abaed0::GetFirstInfo_140a93f20() const
{
    return entries->front().info;
}
}   // namespace f4m_140a93f20

// @f4 0x140a93fb0
namespace f4m_140a93fb0 {
class NameKeyFB0;
const char** FUN_140a9e1a0(NameKeyFB0* key);  // the name slot for the key

extern const char DAT_142c4bb83[];  // the empty text

// src: reasoned name. Returns the held key's name, or the empty text.
const char* FUN_140a93fb0(NameKeyFB0* const* holder)
{
    const char* name = *FUN_140a9e1a0(*holder);
    const char* result = DAT_142c4bb83;
    if (name) {
        result = name;
    }
    return result;
}
}   // namespace f4m_140a93fb0
