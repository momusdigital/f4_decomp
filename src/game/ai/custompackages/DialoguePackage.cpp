// Functions of game/ai/custompackages/DialoguePackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ReferenceHandle.h"
#include "shared/TwoPointers.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/HandleManager.h"

// @f4 0x140f52820  bsmain/BSModelDB.h:365
TwoPointers* DialoguePackage_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140f52840  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool DialoguePackage_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::DialoguePackage_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140f52880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialoguePackage_lambda_3917b636_ctor {
// DialoguePackage_lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self { int value; };
Self* DialoguePackage_lambda_3917b636_ctor(Self* self, Self* _AeNewPriority) {
    self->value = _AeNewPriority->value;
    return self;
}
}   // namespace ns_DialoguePackage_lambda_3917b636_ctor

// @f4 0x140f52890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialoguePackage_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DialoguePackage_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DialoguePackage_lambda_3917b636_operator_call

// @f4 0x140f528e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialoguePackage_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialoguePackage_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_DialoguePackage_lambda_4b841932_operator_call

// @f4 0x140f52aa0  game/ai/custompackages/DialoguePackage.cpp:46
namespace ns_DialoguePackage_dtor {
// The package manager keeps raw pointers to the package it is currently
// using; both slots have to be cleared when the package goes away.
struct DialoguePackageRegistry {
    char reserved[0x9f8];
    void* activePackage;
    void* pendingPackage;
};

extern "C" DialoguePackageRegistry* pPlayer_2;
extern "C" void TESPackage_dtor(void* package);

class DialoguePackage {
public:
    virtual ~DialoguePackage();

private:
    char reserved[0xc8];
    void* dialogueData;
};

// src: RTTI (the vtable written at entry is ??_7DialoguePackage@@6B@)
DialoguePackage::~DialoguePackage() {
    if (this == pPlayer_2->activePackage)
        pPlayer_2->activePackage = nullptr;
    if (this == pPlayer_2->pendingPackage)
        pPlayer_2->pendingPackage = nullptr;
    dialogueData = nullptr;
    TESPackage_dtor(this);
}
}   // namespace ns_DialoguePackage_dtor

// @f4 0x140f52af0  game/ai/custompackages/DialoguePackage.cpp:72
void TESForm_Copy();

void DialoguePackage_Copy(void)
{
    TESForm_Copy();
    return;
}

// @f4 0x140f52b00  game/ai/custompackages/DialoguePackage.cpp:82
namespace ns_DialoguePackage_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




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
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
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

// src: PC_PDB_2019
class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad20[0xc8 - 0x20];
};

// src: PC_PDB_2019
class DialoguePackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    ActorHandle hTalkingActor;              // c8
    ObjectRefHandle hGenericSecondLoc;      // cc
    ActorHandle hActor;                     // d0
    ActorHandle hTargetActor;               // d4
    bool bActorHeadTrack;                   // d8
    bool bCreatedPack;                      // d9
    float fEventWaitTimer;                  // dc
    float fListenTimer;                     // e0
    bool bSceneGenerated;                   // e4
};

// src: PC_PDB_2019 0x140f52b00
void DialoguePackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);

    HandlePointer<Actor> spActor = LookupHandle(hActor);
    apSaveGameBuffer->SaveFormID(spActor.m_pointer, 0);
    if (spActor.m_pointer)
        spActor.m_pointer->DecRefCount();
    HandlePointer<Actor> spTargetActor = LookupHandle(hTargetActor);
    apSaveGameBuffer->SaveFormID(spTargetActor.m_pointer, 0);
    if (spTargetActor.m_pointer)
        spTargetActor.m_pointer->DecRefCount();
    HandlePointer<TESObjectREFR> spSecondLoc = LookupHandle(hGenericSecondLoc);
    apSaveGameBuffer->SaveFormID(spSecondLoc.m_pointer, 0);
    if (spSecondLoc.m_pointer)
        spSecondLoc.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(bActorHeadTrack);
    apSaveGameBuffer->Write(bCreatedPack);
}
}   // namespace ns_DialoguePackage_SaveGame

// @f4 0x140f52c80  game/ai/custompackages/DialoguePackage.cpp:96
class DialoguePackageLoadBuffer;
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(DialoguePackageLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(DialoguePackageLoadBuffer* buffer, uint32_t* handle);                            // reads a reference handle
void BGSLoadGameBuffer_LoadDataEndian(DialoguePackageLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes

// src: RTTI (.?AVDialoguePackage@@, a TESPackage); fields from this function
struct DialoguePackageLoadView {
    uint8_t unk00[0xcc];
    uint32_t unkCC;   // CC (a reference handle)
    uint32_t unkD0;   // D0 (a form ID)
    uint32_t unkD4;   // D4 (a form ID)
    uint8_t unkD8;    // D8
    uint8_t unkD9;    // D9
};

void TESPackage_LoadGame(DialoguePackageLoadView* package, DialoguePackageLoadBuffer* buffer);  // TESPackage's load

// src: RTTI (slot 18 of DialoguePackage's vtable); the function's name is not known. Loads the base package, then the
// form IDs at +0xD0 and +0xD4, the handle at +0xCC and the bytes at +0xD8 and +0xD9.
void DialoguePackage_LoadGame(DialoguePackageLoadView* package, DialoguePackageLoadBuffer* buffer)
{
    TESPackage_LoadGame(package, buffer);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(buffer, &package->unkD0);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(buffer, &package->unkD4);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(buffer, &package->unkCC);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkD8, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkD9, 1, 1);
}

// @f4 0x140f52d10  game/ai/custompackages/DialoguePackage.cpp:110
void TESForm_InitLoadGame();

void DialoguePackage_InitLoadGame(void)
{
    TESForm_InitLoadGame();
    return;
}

// @f4 0x140f52d20  game/ai/custompackages/DialoguePackage.cpp:120
namespace ns_DialoguePackage_IsPackageOwner {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class TESFileArray;
struct Actor
{
    const void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    NiRefObject handleRef;
};

struct DialoguePackage
{
    uint8_t ownerState[0xd0];
    ReferenceHandle target;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const ReferenceHandle* handle, Actor** reference);

bool DialoguePackage_IsPackageOwner(DialoguePackage* owner, Actor* apOwner)
{
    Actor* resolved = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&owner->target, &resolved);
    const bool matches = resolved == apOwner;
    if (resolved)
    {
        resolved->handleRef.Release();
    }
    return matches;
}
}   // namespace ns_DialoguePackage_IsPackageOwner

// @f4 0x140f52ef0  game/ai/custompackages/DialoguePackage.cpp:155
struct DialoguePackage;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct DialoguePackage
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x3];
    int hTargetActor_iBits; // +0xd4
    uint8_t padd8[0xc];
    unsigned char bSceneGenerated; // +0xe4
    void SetSceneGenerated(bool abFlag);
};

struct Object2
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object3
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
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void* vf250(DialoguePackage*, int, unsigned char, unsigned char);
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* Actor_StopMoving(void*, float);

void DialoguePackage::SetSceneGenerated(bool abFlag)
{
    Object2* tmp;
    Object3* tmp2;
    int tmp3;
    Object6* value16;
    void* result;
    int value2;
    void* result2;
    void* value10;
    Object4* value11;
    void* value8;
    void* value9;
    void* value4;
    void* value5;
    void* result3;
    void* result4;
    void* value15;
    Object5* sub;
    long result5;
    void* result6;
    int value21;
    Object7* sub2;
    long result7;
    void* result8;
    bSceneGenerated = abFlag;
    tmp = 0;
    result = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&md0, &tmp);
    tmp3 = hTargetActor_iBits;
    value2 = hTargetActor_iBits;
    tmp2 = 0;
    result2 = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp3, &tmp2);
    value10 = tmp;
    value11 = (Object4*)tmp2;
    if (tmp != 0)
    {
        if (tmp2 == 0)
        {
            value16 = (Object6*)tmp;
            goto L_ba;
        }
        value8 = tmp;
        value9 = tmp2;
        if (tmp->m300 != 0)
        {
            value4 = tmp;
            value5 = tmp2;
            result3 = tmp2->vf250(this, 0, 1, 0);
            result4 = Actor_StopMoving(value5, 1.0f);
            value8 = value4;
            value9 = value5;
        }
        value10 = value8;
        value11 = (Object4*)value9;
    }
    value15 = value10;
    if (value11 != 0)
    {
        sub = (Object5*)&value11->m20;
        result5 = _InterlockedDecrement((long*)&sub->m8);
        if (((result5) & 0x3ff) == 0)
        {
            result6 = sub->vf1();
        }
        value15 = tmp;
    }
    value16 = (Object6*)value15;
    L_ba: ;
    value21 = -1;
    if (value16 != 0)
    {
        sub2 = (Object7*)&value16->m20;
        result7 = _InterlockedDecrement((long*)&sub2->m8);
        if (((result7) & 0x3ff) == 0)
        {
            result8 = sub2->vf1();
        }
        value21 = result7;
    }
}

// @f4 0x140f52fe0  game/ai/custompackages/DialoguePackage.cpp:58
namespace ns_DialoguePackage_GetActorStartedConversation {
// DialoguePackage_GetActorStartedConversation: returns the 32-bit handle at +0xD0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct DialoguePackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t pPackData;  // 30
    uint64_t pPackLoc;  // 38
    uint64_t pPackTarg;  // 40
    uint64_t pIdleCollection;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t packConditions;  // 60
    uint64_t pCombatStyle;  // 68
    uint64_t pOwnerQuest;  // 70
    uint64_t OnBegin_pIdle;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t OnEnd_pIdle;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t OnChange_pIdle;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint32_t hActor;  // D0

    Handle DialoguePackage_GetActorStartedConversation();
};

Handle DialoguePackage::DialoguePackage_GetActorStartedConversation()
{
    return Handle(hActor);
}
}   // namespace ns_DialoguePackage_GetActorStartedConversation

// @f4 0x140f53000  game/ai/custompackages/DialoguePackage.cpp:63
namespace ns_DialoguePackage_GetTargetOfConversation {
// DialoguePackage_GetTargetOfConversation: returns the 32-bit handle at +0xD4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct DialoguePackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t pPackData;  // 30
    uint64_t pPackLoc;  // 38
    uint64_t pPackTarg;  // 40
    uint64_t pIdleCollection;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t packConditions;  // 60
    uint64_t pCombatStyle;  // 68
    uint64_t pOwnerQuest;  // 70
    uint64_t OnBegin_pIdle;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t OnEnd_pIdle;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t OnChange_pIdle;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint32_t hActor;  // D0
    uint32_t hTargetActor;  // D4

    Handle DialoguePackage_GetTargetOfConversation();
};

Handle DialoguePackage::DialoguePackage_GetTargetOfConversation()
{
    return Handle(hTargetActor);
}
}   // namespace ns_DialoguePackage_GetTargetOfConversation

// @f4 0x140f53020  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialoguePackage_lambda_b0a4483b_ctor {
// DialoguePackage_lambda_b0a4483b_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self { int value; };
Self* DialoguePackage_lambda_b0a4483b_ctor(Self* self, Self* _AeNewPriority) {
    self->value = _AeNewPriority->value;
    return self;
}
}   // namespace ns_DialoguePackage_lambda_b0a4483b_ctor

// @f4 0x140f53030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialoguePackage_lambda_b0a4483b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DialoguePackage_lambda_b0a4483b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DialoguePackage_lambda_b0a4483b_operator_call

// @f4 0x140f530b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialoguePackage_lambda_ceffc73d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DialoguePackage_lambda_ceffc73d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DialoguePackage_lambda_ceffc73d_operator_call

// @f4 0x140f53140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialoguePackage_lambda_3767e075_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DialoguePackage_lambda_3767e075_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DialoguePackage_lambda_3767e075_operator_call

// @f4 0x140f53160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialoguePackage_lambda_3767e075_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool DialoguePackage_lambda_3767e075_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DialoguePackage_lambda_3767e075_helper_func_cdecl

// @f4 0x140f531b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialoguePackage_lambda_40a47cdb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialoguePackage_lambda_40a47cdb_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_DialoguePackage_lambda_40a47cdb_operator_call

// @f4 0x140f53200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialoguePackage_lambda_40a47cdb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialoguePackage_lambda_40a47cdb_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_DialoguePackage_lambda_40a47cdb_helper_func_cdecl

// @f4 0x142ab19d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialoguePackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialoguePackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialoguePackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialoguePackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialoguePackage

// @f4 0x142ab1a00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DialoguePackage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab1a10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialoguePackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialoguePackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialoguePackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialoguePackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialoguePackage

// @f4 0x142ab1a20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialoguePackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialoguePackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialoguePackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialoguePackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialoguePackage

// @f4 0x142ab1a30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialoguePackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialoguePackage();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialoguePackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialoguePackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialoguePackage

// @f4 0x142ab1a40  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DialoguePackage {
extern float DEG_1_DialoguePackage;
extern float DEG_15_DialoguePackage;

// Derives one global setting from another at startup.
void init_DEG_15_DialoguePackage()
{
    DEG_15_DialoguePackage = DEG_1_DialoguePackage * 15.0f;
}
}   // namespace ns_init_DEG_15_DialoguePackage

// @f4 0x142ab1a60  bscore/bscoremath.h:44
extern float DEG_TO_RAD_DialoguePackage;
extern float DEG_1_DialoguePackage;

void init_DEG_1_DialoguePackage()
{
    DEG_1_DialoguePackage = DEG_TO_RAD_DialoguePackage;
}

// @f4 0x142ab1a80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DialoguePackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DialoguePackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DialoguePackage, 0);
}

// @f4 0x142ab1a90  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DialoguePackage {
extern float fHk2BSScaleSC_DialoguePackage;
extern float fBS2HkScaleSC_DialoguePackage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_DialoguePackage()
{
    fBS2HkScaleSC_DialoguePackage = 1.0f / fHk2BSScaleSC_DialoguePackage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DialoguePackage

// @f4 0x142ab1ab0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialoguePackage {
extern float DEG_15_DialoguePackage;
extern float fMaxAngleToConsiderForwardC_DialoguePackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DialoguePackage()
{
    fMaxAngleToConsiderForwardC_DialoguePackage = DEG_15_DialoguePackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialoguePackage

// @f4 0x142ab1ad0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DialoguePackage {
extern float DEG_1_DialoguePackage;
extern float fSmallAngleS_DialoguePackage;

void init_Movement_Constants_fSmallAngleS_DialoguePackage()
{
    fSmallAngleS_DialoguePackage = DEG_1_DialoguePackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DialoguePackage

// @f4 0x142ab1af0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialoguePackage {
extern float DEG_1_DialoguePackage;
extern float fSmallAngleSpeedS_DialoguePackage;

void init_Movement_Constants_fSmallAngleSpeedS_DialoguePackage()
{
    fSmallAngleSpeedS_DialoguePackage = DEG_1_DialoguePackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialoguePackage

// @f4 0x142ab1b10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DialoguePackage {
extern float fBS2HkScaleSC_DialoguePackage;
extern float vBS2HkScaleSC_DialoguePackage;
extern float vBS2HkScaleSC_m128_f32_1_DialoguePackage;
extern float vBS2HkScaleSC_m128_f32_2_DialoguePackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_DialoguePackage()
{
    vBS2HkScaleSC_DialoguePackage = fBS2HkScaleSC_DialoguePackage;
    vBS2HkScaleSC_m128_f32_1_DialoguePackage = fBS2HkScaleSC_DialoguePackage;
    vBS2HkScaleSC_m128_f32_2_DialoguePackage = fBS2HkScaleSC_DialoguePackage;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DialoguePackage

// @f4 0x142ab1b40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DialoguePackage {
extern float fHk2BSScaleSC_DialoguePackage;
extern float vHk2BSScaleSC_DialoguePackage;
extern float vHk2BSScaleSC_m128_f32_1_DialoguePackage;
extern float vHk2BSScaleSC_m128_f32_2_DialoguePackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_DialoguePackage()
{
    vHk2BSScaleSC_DialoguePackage = fHk2BSScaleSC_DialoguePackage;
    vHk2BSScaleSC_m128_f32_1_DialoguePackage = fHk2BSScaleSC_DialoguePackage;
    vHk2BSScaleSC_m128_f32_2_DialoguePackage = fHk2BSScaleSC_DialoguePackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DialoguePackage

// @f4 0x142be6670
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142be66d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialoguePackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialoguePackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialoguePackage

// @f4 0x142be66e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialoguePackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialoguePackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialoguePackage

// @f4 0x142be66f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialoguePackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialoguePackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialoguePackage
