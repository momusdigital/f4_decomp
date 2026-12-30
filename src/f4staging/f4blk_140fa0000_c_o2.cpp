// src/f4staging/f4blk_140fa0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"

// @f4 0x140fac070
namespace f4m_140fac070 {
class Object;

class Object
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
	virtual unsigned int V40(unsigned char);
	char pad08[0x8];
	unsigned int u10;
};

extern unsigned __int64 DAT_145ac64f0;
void FUN_140d5b420(unsigned __int64, Object*);

unsigned int FUN_140fac070(Object* apThis)
{
	if (!((unsigned char)(apThis->u10 >> 5) & 1))
	{
	FUN_140d5b420(DAT_145ac64f0, apThis);
	return apThis->V40(1);

	}
	return apThis->u10 >> 5;
}
}   // namespace f4m_140fac070

// @f4 0x140fac400
namespace f4m_140fac400 {
extern "C" void FUN_140fac400(void* rcx)
{
    struct Source {
        uint64_t unk00[31];
        uintptr_t target_ptr;
    };

    Source* self = (Source*)rcx;
    uintptr_t rax = self->unk00[0x78 / 8]; 
    
    
    

    uintptr_t* ptr_field = (uintptr_t*)((uint8_t*)rcx + 0xf0);
    uintptr_t rax_val = *ptr_field;

    if (rax_val != 0)
    {
        uint16_t* target = (uint16_t*)rax_val;
        target[0x20 / 2] |= 1;
    }
}
}   // namespace f4m_140fac400

// @f4 0x140fac420
namespace f4m_140fac420 {
class Object;
class Type_145a544c8;

class Object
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
	virtual unsigned __int64 V140();
};

class Type_145a544c8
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
	virtual void V58(unsigned __int64, unsigned char);
};

extern unsigned __int64 DAT_145aa4288;
extern Type_145a544c8* DAT_145a544c8;
unsigned __int64 FUN_1400f7a80(unsigned __int64);
unsigned __int64 FUN_140493070(unsigned __int64, unsigned int);

void FUN_140fac420(Object* apThis)
{
	unsigned __int64 r0 = apThis->V140();
	if (r0)
	{
	unsigned __int64 r1 = FUN_1400f7a80(DAT_145aa4288);
	if (r1)
	{
	unsigned __int64 r2 = FUN_1400f7a80(DAT_145aa4288);
	unsigned __int64 r3 = FUN_140493070(r2, 0);
	if (r3)
	{
	Type_145a544c8* v0 = DAT_145a544c8;
	if (v0)
	{
	v0->V58(r0, 1);
	return;
	}
	}
	}
	}
}
}   // namespace f4m_140fac420

// @f4 0x140fac490
namespace f4m_140fac490 {
struct VTable
{
    void* slots[0x650 / 8];
};

struct RefFlags
{
    unsigned int b0to4 : 5;
    unsigned int b5 : 1;
    unsigned int rest : 26;
    bool bit5() const { return b5 ? true : false; }
};

struct ExplFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2to8 : 7;
    unsigned int b9 : 1;
    unsigned int rest : 22;
    bool bit1() const { return b1 ? true : false; }
    bool bit9() const { return b9 ? true : false; }
};

class Explosion
{
public:
    char unused00[8];
    RefFlags refrFlags;
    char unused14[0x528 - 0x14];
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    char unused538[0x588 - 0x538];
    void* spLight;
    char unused590[0x5c0 - 0x590];
    int iFrameCount;
    char unused5c4[0x5f8 - 0x5c4];
    ExplFlags uiFlags;

    // src: PC_PDB_2019 0x140fac490
    virtual void Update(float afDelta);
};

extern char DAT_145ac64f0[];
extern char DAT_142c48d60[];

bool FUN_140fb0a60(Explosion* self);
void FUN_140fafc30(Explosion* self);
void FUN_140d5b420(void* queue, Explosion* ref);
void FUN_140fae490(Explosion* self);

// src: PC_PDB_2019 0x140fac490
void Explosion::Update(float afDelta)
{
    if (!FUN_140fb0a60(this))
        return;

    if (fAge >= fBuildTime && !uiFlags.bit1())
    {
        VTable* vt = *(VTable**)this;
        ((void(__cdecl*)(Explosion*))vt->slots[0x640 / 8])(this);
    }

    void* light = spLight;
    ++iFrameCount;
    if (light)
    {
        void* holder = *(void**)((char*)this + 0xe0);
        void* data = *(void**)((char*)holder + 0xd8);
        float value = fAge * 2.0f / f3dLifetime;
        value = *(float*)DAT_142c48d60 - value;
        value *= *(float*)((char*)data + 0x180);
        float stored = 0.0f;
        if (value >= 0.0f)
            stored = value;
        *(float*)((char*)light + 0x144) = stored;
    }

    if (!uiFlags.bit9())
        FUN_140fafc30(this);

    float age = fAge;
    float audio = fAudioLifetime;
    float limit = f3dLifetime > audio ? f3dLifetime : audio;
    if (age > limit)
    {
        if (!refrFlags.bit5())
        {
            FUN_140d5b420(*(void**)DAT_145ac64f0, this);
            VTable* vt = *(VTable**)this;
            ((void(__cdecl*)(Explosion*, bool))vt->slots[0x140 / 8])(this, true);
        }
    }
    else
    {
        FUN_140fae490(this);
    }
    fAge += afDelta;
}
}   // namespace f4m_140fac490

// @f4 0x140fac5d0
namespace f4m_140fac5d0 {
// FUN_140fac5d0: qword field getter at far offset 0xe0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_140fac5d0(void* self) { return *(long long*)((char*)self + 0xe0); }
}   // namespace f4m_140fac5d0

// @f4 0x140fac5e0
namespace f4m_140fac5e0 {
class ChainExplosion;

bool FUN_140fac5e0(const ChainExplosion*)
{
    return false;
}
}   // namespace f4m_140fac5e0

// @f4 0x140fac5f0
namespace f4m_140fac5f0 {
class ChainExplosion;

ChainExplosion* FUN_140fac5f0(ChainExplosion* self)
{
    return self;
}
}   // namespace f4m_140fac5f0

// @f4 0x140fac600
namespace f4m_140fac600 {
class ChainExplosion;

ChainExplosion* FUN_140fac600(ChainExplosion* self)
{
    return self;
}
}   // namespace f4m_140fac600

// @f4 0x140fac610
namespace f4m_140fac610 {
struct FUN_140fac610_Data
{
    uint8_t  unk00[0x10];
    uint32_t unkLow : 13; // 0x10
    uint32_t bit13 : 1;
    uint32_t unkHigh : 18;
    bool IsBit13() const { return bit13 ? true : false; }
};

// Reasoned: whether there is no data (0xb8) or its bit 13 is set.
struct FUN_140fac610_Owner
{
    bool FUN_140fac610() const;

    uint8_t             unk00[0xb8];
    FUN_140fac610_Data* data; // 0xb8
};

bool FUN_140fac610_Owner::FUN_140fac610() const
{
    if (!data || data->IsBit13())
        return true;
    return false;
}
}   // namespace f4m_140fac610

// @f4 0x140fac640
namespace f4m_140fac640 {
class BGSSaveFormBuffer;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad30[0x110 - 0x30];
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class __declspec(align(16)) NiPoint3A
{
public:
    float x, y, z, w;
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveData(const NiPoint3A* apData, uint32_t auiSize, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019 (MagicCaster; vtable slots from the code)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, writes the caster to the save)
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class NonActorMagicCaster : public BSExtraData, public MagicCaster
{
};

// src: PC_PDB_2019 (ActorCause; layout from the code)
class ActorCause
{
public:
    uint8_t pad00[0x10];
    uint32_t uiActorCauseID;    // 10  src: reasoned name
};

// src: symbol map (BSTSmartPointerGamebryoRefCount)
struct BSTSmartPointerGamebryoRefCount
{
};

// src: symbol map (BSTSmartPointer<T, RefManager>)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

class TESObjectWEAP;

// src: PC_PDB_2019
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, ObjectRefHandle ahOwner) const;

    TESForm* pObject;           // 00
    void* spInstanceData;       // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019
class Explosion : public TESObjectREFR
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t Collector[0x520 - 0x110];                                           // 110
    void* hExplosionDBHandle;                                                   // 520
    float fAge;                                                                 // 528
    float f3dLifetime;                                                          // 52c
    float fAudioLifetime;                                                       // 530
    float fBuildTime;                                                           // 534
    float fInnerRadius;                                                         // 538
    float fOuterRadius;                                                         // 53c
    float fImageSpaceRadius;                                                    // 540
    float fDamageMult;                                                          // 544
    uint8_t TargetList[0x10];                                                   // 548
    uint8_t SoundHandleA[0x588 - 0x558];                                        // 558
    void* spLight;                                                              // 588
    ObjectRefHandle hOwner;                                                     // 590
    ObjectRefHandle hExplodedRef;                                               // 594
    ObjectRefHandle hCreatedRef;                                                // 598
    BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> spActorCause;  // 5a0
    NonActorMagicCaster* pCaster;                                               // 5a8
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;                             // 5b0
    int32_t iFrameCount;                                                        // 5c0
    NiPoint3A ClosestPoint;                                                     // 5d0
    NiPoint3A ClosestPointNormal;                                               // 5e0
    float fCalculatedDamage;                                                    // 5f0
    float fScale;                                                               // 5f4
    uint32_t uiFlags;                                                           // 5f8
};

// src: PC_PDB_2019 0x140fac640
void Explosion::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESObjectREFR::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fAge);
    apSaveGameBuffer->Write(f3dLifetime);
    apSaveGameBuffer->Write(fInnerRadius);
    apSaveGameBuffer->Write(fOuterRadius);
    apSaveGameBuffer->Write(fImageSpaceRadius);
    apSaveGameBuffer->Write(uiFlags);
    apSaveGameBuffer->Write(iFrameCount);
    apSaveGameBuffer->Write(fBuildTime);
    apSaveGameBuffer->Write(fDamageMult);
    apSaveGameBuffer->SaveData(&ClosestPoint, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->SaveData(&ClosestPointNormal, sizeof(NiPoint3A), 0);
    apSaveGameBuffer->Write(fCalculatedDamage);
    HandlePointer<TESObjectREFR> spowner = LookupHandle(hOwner);
    apSaveGameBuffer->SaveFormID(spowner.m_pointer, 0);
    if (spowner.m_pointer)
        spowner.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> spexplodedRef = LookupHandle(hExplodedRef);
    apSaveGameBuffer->SaveFormID(spexplodedRef.m_pointer, 0);
    if (spexplodedRef.m_pointer)
        spexplodedRef.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> spcreatedRef = LookupHandle(hCreatedRef);
    apSaveGameBuffer->SaveFormID(spcreatedRef.m_pointer, 0);
    if (spcreatedRef.m_pointer)
        spcreatedRef.m_pointer->DecRefHandle();
    WeaponSource.SaveGame(apSaveGameBuffer, hOwner);
    apSaveGameBuffer->Write(fScale);
    const int32_t iactorCauseID = spActorCause.m_pointer ? spActorCause.m_pointer->uiActorCauseID : -1;
    apSaveGameBuffer->Write(iactorCauseID);
    const bool bhasCaster = pCaster != 0;
    apSaveGameBuffer->Write(bhasCaster);
    if (bhasCaster)
        pCaster->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140fac640

// @f4 0x140facd20
namespace f4m_140facd20 {
// The object queried for the flag word at +0x10.  src: reasoned name
struct FlagSource {
    char pad00[0x10];
    uint32_t m_uiFlags;   // +0x10
};

// The step object: a flag source at +0xb8 and the tail dispatch at vtable
// slot 0x630.  src: reasoned name
class StepBase;

class StepVtable
{
public:
    void* m_apSlots[0xc6];                    // 0x000..0x62f
    void (*m_pfnDispatch)(StepBase* pSelf);   // 0x630
};

class StepBase
{
public:
    StepVtable* m_pVtable;                    // +0x00
    char pad08[0xb0];                         // +0x08
    FlagSource* m_pFlags;                     // +0xb8
};

// The step's per-frame update.  src: reasoned name
extern "C" void FUN_1403ef8a0(StepBase* pSelf);

// Runs the base update, then dispatches unless the object's bit 13 is clear.
// src: reasoned name
void FUN_140facd20(StepBase* pSelf)
{
    FUN_1403ef8a0(pSelf);

    FlagSource* pFlags = pSelf->m_pFlags;
    if (pFlags != NULL)
    {
        uint8_t uiBit = (uint8_t)(pFlags->m_uiFlags >> 0x0d) & 1;
        if (uiBit == 0)
            return;
    }

    pSelf->m_pVtable->m_pfnDispatch(pSelf);
}
}   // namespace f4m_140facd20

// @f4 0x140facd70
namespace f4m_140facd70 {
extern void* DAT_145a6ad70;
void FUN_1403ef9b0(void*);
void FUN_140fa9d90(void*, void*);

void FUN_140facd70(void* apArg1)
{
    FUN_1403ef9b0(apArg1);
    FUN_140fa9d90(DAT_145a6ad70, apArg1);
}
}   // namespace f4m_140facd70

// @f4 0x140facda0
namespace f4m_140facda0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
  uint32_t saved;
};

struct NiPoint3 {
  float x, y, z;
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
extern NiPoint3 DAT_145c08da0;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, uint32_t *apuiInitFence) throw();
inline void MemoryFree(void *apMem) throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  DAT_1438cc980.Deallocate(apMem, false);
}

extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *self) throw();
extern void FUN_140fb65c0(void *self, void *apDeallocateFn, void *apArg) throw();

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() throw() {
    if (data) {
      BSTArrayHeapAllocator::Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};

class ActorCause {
public:
  void DecRefCount() throw();
};

template <class T> class BSTSmartPointer {
public:
  T *ptr;
  void reset() throw() {
    if (ptr) {
      T *old = ptr;
      ptr = 0;
      old->DecRefCount();
    }
  }
};

class BGSLoadFormBuffer;

class TESObjectREFR {
public:
  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer) throw();
  char refData[0x110 - 8];
};

class Explosion : public TESObjectREFR {
public:
  class ExplodedLimb;
  class ExplosionTarget {
  public:
    uint32_t hRef;
    uint32_t uiFlags;
    float fHitFromExplosionSqrLen;
    BSTArray<ExplodedLimb> LimbArray;
    static void operator delete(void *apMem) throw() { MemoryFree(apMem); }
  };

  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);

  char explosionData[0x544 - 0x110];
  float fDamageMult;
  BSSimpleList<ExplosionTarget *> TargetList;
  char sounds[0x5a0 - 0x558];
  BSTSmartPointer<ActorCause> spActorCause;
  char sourceData[0x5d0 - 0x5a8];
  NiPoint3A ClosestPoint;
  NiPoint3A ClosestPointNormal;
  float fCalculatedDamage;
  float fScale;
  uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140facda0
void Explosion::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
  ScopedMemoryContext context(0x5d);
  TESObjectREFR::Revert(apLoadGameBuffer);
  uiFlags = 0;
  spActorCause.reset();
  fDamageMult = 1.0f;
  ClosestPoint = DAT_145c08da0;
  ClosestPointNormal = DAT_145c08da0;
  while (TargetList.m_pkNext || TargetList.m_item) {
    delete TargetList.m_item;
    BSSimpleList<ExplosionTarget *> *pNext = TargetList.m_pkNext;
    if (pNext) {
      TargetList.m_pkNext = pNext->m_pkNext;
      TargetList.m_item = pNext->m_item;
      pNext->m_pkNext = 0;
      FUN_140fb65c0(pNext, 0, 0);
      MemoryFree(pNext);
    } else {
      TargetList.m_item = 0;
    }
  }
}
}   // namespace f4m_140facda0
