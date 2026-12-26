// src/f4staging/f4blk_140c50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "Actor.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x140c54010
namespace f4m_140c54010 {
// ActorMagicCaster is not in the shared headers yet; declare only what this
// function needs. The class name comes from the game's type information.
// src: RTTI
class ActorMagicCaster {
public:
    virtual void FUN_140c54010();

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
    unsigned int flags;  // 0xF8
};

static_assert(offsetof(ActorMagicCaster, flags) == 0xF8, "flags offset");

// Sets bit 1 of the caster flags.
void ActorMagicCaster::FUN_140c54010() {
    flags |= 2;
}
}   // namespace f4m_140c54010

// @f4 0x140c54020
namespace f4m_140c54020 {
// One row of the id table: a 16-byte record whose first word is the id.
// src: reasoned name
struct IdTableEntry {
    int32_t id;        // +0x00
    char pad04[0x0c];
};

// A 16-byte-strided table of ids.  src: reasoned name
extern "C" IdTableEntry DAT_143786490[];

// The object holding the table index.  src: reasoned name
struct TableHolder {
    char pad000[0x0f4];
    int32_t index;  // +0x0f4
};

extern "C" void* FUN_14006b2a0(void);

// Resolves the holder's index through the id table, then returns the entry of
// the object's array that the id selects.  src: reasoned name
void* GetIndexedValue(TableHolder* self)
{
    int32_t id = DAT_143786490[self->index].id;

    if (id != 0x18a)
        return *(void**)((char*)FUN_14006b2a0() + 0x20 + id * 8);

    return NULL;
}
}   // namespace f4m_140c54020

// @f4 0x140c54070
namespace f4m_140c54070 {
extern const unsigned char DAT_142c4bb83[];  // literal the shared empty string is built from
extern unsigned char DAT_1458d4170[];        // shared empty BSFixedString
extern unsigned DAT_1458d4178;               // its one-time-initialization guard
extern unsigned char DAT_1458d5130[];        // left-hand spell release event name
extern unsigned char DAT_1458d5138[];        // right-hand spell release event name

extern void FUN_141b41d40(__int64, __int64);  // BSFixedString::BSFixedString(const char*)
extern void FUN_142936bcc(__int64);           // atexit
extern void FUN_142b57d10();                  // destructor registered for the empty string

// ActorMagicCaster fields through the casting source. // src: PDB 1.10.155
struct ActorMagicCaster
{
    unsigned char reserved[0xf4];
    unsigned int eCastingSource;
};

// ActorMagicCaster::GetReleaseEvent  // src: PDB 1.10.155
// Returns the release event name for the current casting hand; the shared
// empty string covers the remaining casting sources.
void* FUN_140c54070(const ActorMagicCaster* pThis)
{
    unsigned int source = pThis->eCastingSource;
    switch (source)
    {
    case 0:
        return (void*)DAT_1458d5130;
    case 1:
        return (void*)DAT_1458d5138;
    default:
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40((__int64)DAT_1458d4170, (__int64)DAT_142c4bb83);
            FUN_142936bcc((__int64)&FUN_142b57d10);
        }
        return (void*)DAT_1458d4170;
    }
}
}   // namespace f4m_140c54070

// @f4 0x140c540e0
namespace f4m_140c540e0 {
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
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class NiControllerManager;
class BGSSaveGameBuffer;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SaveControllerManager(NiControllerManager* apManager, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);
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
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    uint8_t GetVersion() const;
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiSize, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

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
    // src: reasoned name (the form version kept in the header)
    uint8_t GetVersion() const { return ucVersion; }

    uint8_t Header[0x08];       // 18 BGSSaveLoadFormHeader
    uint8_t ucVersion;          // 20 (in the header)
    uint8_t pad21[0x28 - 0x21];
    TESForm* pForm;             // 28
};

class NiAVObject;
class NiObjectNET;
class BGSArtObject;

// src: PC_PDB_2019
class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

// src: PC_PDB_2019 (NiPointer<NiAVObject>)
struct NiAVObjectPointer
{
    NiAVObject* m_pObject;
};

// src: PC_PDB_2019
class BGSSaveLoadGame
{
public:
    // src: reasoned name (flag bit 2 of the save/load manager)
    bool GetSaveAnimationGraphs() const { return (m_flags >> 2) & 1; }

    uint8_t pad000[0x360];
    uint32_t m_flags;       // 360
};

extern BGSSaveLoadGame* DAT_145a73360;  // the save/load manager

// src: PC_PDB_2019
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
};

// src: PC_PDB_2019
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveGameBuffer* pSaveGameBuffer;     // 08
};

// src: PC_PDB_2019
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSaveAll) const;
};

// src: PC_PDB_2019
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 25

    uint8_t pad08[0x48 - 0x08];
};

// src: PC_PDB_2019
class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t CastingArtData[0xb0 - 0x68];        // 68 RefAttachTechniqueInput
    void* spCloneTask;                          // b0 NiPointer<BGSArtObjectCloneTask>
    void* pCasterActor;                         // b8 Actor*
    void* pMagicNode;                           // c0 NiNode*
    void* spLight;                              // c8 NiPointer<BSLight>
    void* pfInterruptHandler;                   // d0
    void* LoadGameSubBuffer;                    // d8 BGSLoadGameSubBuffer
    BGSArtObject* pWaitingForCastingArt;        // e0
    void* pWeaponEnchantmentController;         // e8
    float fCostCharged;                         // f0
    uint32_t eCastingSource;                    // f4 MagicSystem::CastingSource
    uint32_t uiFlags;                           // f8
};

// src: PC_PDB_2019 0x140c540e0
void ActorMagicCaster::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    MagicCaster::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fCostCharged);
    apSaveGameBuffer->SaveFormID((const TESForm*)pWaitingForCastingArt, 0);
    apSaveGameBuffer->Write(uiFlags);
    {
        __declspec(align(8)) char saveStreamStorage[sizeof(AnimationStreamSaveGame)];
        AnimationStreamSaveGame* saveStream = new (saveStreamStorage) AnimationStreamSaveGame(apSaveGameBuffer);
        const uint8_t ucversion = apSaveGameBuffer->GetVersion();
        apSaveGameBuffer->Write(ucversion);
        const uint32_t uistart = apSaveGameBuffer->StartVariableSizedValue();
        const uint32_t uiposition = apSaveGameBuffer->m_size;
        SaveAnimationGraphManager(*saveStream, DAT_145a73360->GetSaveAnimationGraphs());
        apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->m_size - uiposition, uistart);
        saveStream->AnimationStreamSaveGame::~AnimationStreamSaveGame();
    }
}
}   // namespace f4m_140c540e0

// @f4 0x140c54210
namespace f4m_140c54210 {
// src: PC_PDB_2019
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization fence (2 = ready)

// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class BGSArtObject : public TESForm
{
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class BGSLoadGameSubBuffer
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (frees the buffer, inlined)
    void FreeBuffer()
    {
        char* p = pBuffer;
        MemoryManagerAccess::Get().Deallocate(p, false);
        pBuffer = 0;
    }

    char* pBuffer;      // 00
};

// src: PC_PDB_2019
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);    // slot 26

    uint8_t pad08[0x28 - 0x08];
    void* pCurrentSpell;            // 28 (the spell being cast; tested for null in LoadGame)
    uint8_t pad30[0x48 - 0x30];
};

// src: PC_PDB_2019
class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t CastingArtData[0xb0 - 0x68];        // 68 RefAttachTechniqueInput
    void* spCloneTask;                          // b0 NiPointer<BGSArtObjectCloneTask>
    void* pCasterActor;                         // b8 Actor*
    void* pMagicNode;                           // c0 NiNode*
    void* spLight;                              // c8 NiPointer<BSLight>
    void* pfInterruptHandler;                   // d0
    BGSLoadGameSubBuffer LoadGameSubBuffer;     // d8
    BGSArtObject* pWaitingForCastingArt;        // e0
    void* pWeaponEnchantmentController;         // e8
    float fCostCharged;                         // f0
    uint32_t eCastingSource;                    // f4 MagicSystem::CastingSource
    uint32_t uiFlags;                           // f8
};

// src: PC_PDB_2019 0x140c54210
void ActorMagicCaster::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x5c);
    MagicCaster::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fCostCharged, sizeof(float), sizeof(float));
    uint32_t uiformID = 0;
    apLoadGameBuffer->LoadFormID(uiformID);
    pWaitingForCastingArt = dynamic_cast<BGSArtObject*>(TESForm::GetFormByNumericID(uiformID));
    apLoadGameBuffer->LoadDataEndian(&uiFlags, sizeof(uiFlags), sizeof(uiFlags));
    if (pCurrentSpell && eCastingSource <= 1)
        uiFlags |= 0x10;
    else
        uiFlags &= ~0x10;
    uiFlags &= ~0x20;
    LoadGameSubBuffer.FreeBuffer();
    LoadGameSubBuffer.LoadGame(apLoadGameBuffer);
    scope.Restore();
}
}   // namespace f4m_140c54210

// @f4 0x140c54350
namespace f4m_140c54350 {
struct ActorMagicCaster;
struct Object2;

struct ActorMagicCaster
{
    uint8_t pad0[0x28];
    void* m28;
    uint8_t pad30[0x88];
    Object2* pCasterActor;
    uint8_t padc0[0x34];
    int mf4;
    unsigned int uiFlags;
};

struct Object2
{
    uint8_t pad0[0x134];
    int m134;
};

extern "C" void FUN_140c66700(void*);
extern "C" void FUN_140c668f0(void*, void*);
extern "C" void FUN_140e146f0(void*, int, bool, unsigned char);

void FUN_1412bdc50(void* apLoadGameBuffer);

void FUN_140c54350(ActorMagicCaster* apThis)
{
    FUN_140c66700(apThis);
    if (apThis->m28 == 0)
    {
        FUN_140c668f0(apThis, ((void**)apThis->pCasterActor)[(__int64)apThis->mf4 + 125]);
    }
    apThis->uiFlags &= -9;
    FUN_140e146f0(apThis->pCasterActor, apThis->mf4, ((int)((unsigned int)apThis->pCasterActor->m134 >> 1) & 7) >= 3, 1);
}
}   // namespace f4m_140c54350

// @f4 0x140c543c0
namespace f4m_140c543c0 {
// src: reasoned name

extern unsigned char DAT_143786528[];
void* FUN_140c56810(void*, void*);

void* FUN_140c543c0(char* rcx)
{
    return FUN_140c56810(DAT_143786528, rcx);
}
}   // namespace f4m_140c543c0

// @f4 0x140c543e0
namespace f4m_140c543e0 {
// src: reasoned name

extern unsigned char DAT_143786528[];
void* FUN_140c564c0(void*, void*);

void* FUN_140c543e0(char* rcx)
{
    return FUN_140c564c0(DAT_143786528, rcx);
}
}   // namespace f4m_140c543e0

// @f4 0x140c54400
namespace f4m_140c54400 {
void FUN_14280f890(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c54400(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xC8));
    if (value1 != 0) {
        FUN_14280f890(arg1, value1);
    }
}
}   // namespace f4m_140c54400

// @f4 0x140c54420
namespace f4m_140c54420 {
struct Slots_140c54420
{
    char pad[0x3e8];
    void* slot[4];
};

struct ActorMagicCaster
{
    char pad0[0xb8];
    Slots_140c54420* slots;
    char pad1[0xf4 - 0xc0];
    int index;

    void* FUN_140c54420(void* a, void* b);
};

void* FUN_140c66980(ActorMagicCaster* self, void* a, void* b);

void* ActorMagicCaster::FUN_140c54420(void* a, void* b)
{
    if (!b)
    {
        Slots_140c54420* s = slots;
        if (s && (unsigned)index <= 3)
            b = s->slot[index];
    }
    return FUN_140c66980(this, a, b);
}
}   // namespace f4m_140c54420

// @f4 0x140c54450
namespace f4m_140c54450 {
struct ModeTarget;

// Mode table entry; only the action id is used here.
struct ModeEntry
{
    uint32_t actionId;
    uint8_t entryData[0xc];
};

extern ModeEntry DAT_143786494[];

// Object with a current mode index; slot 13 returns the object the mode's action applies to.
class ModeOwner
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual ModeTarget* GetTarget();

    uint8_t data08[0xec];
    int mode;  // 0xf4
};

void FUN_140c550b0(ModeTarget* target, uint32_t actionId);

// Applies the current mode's action to the target, except for modes 3 and 4 and the 0x18a action.
void FUN_140c54450(ModeOwner* owner)
{
    int mode = owner->mode;
    ModeTarget* target = owner->GetTarget();
    if (mode != 3 && mode != 4)
    {
        uint32_t actionId = DAT_143786494[mode].actionId;
        if (actionId != 0x18a)
            FUN_140c550b0(target, actionId);
    }
}
}   // namespace f4m_140c54450

// @f4 0x140c544a0
namespace f4m_140c544a0 {
// addr: 0x140c544a0
// src: RTTI, PC_PDB_2019 0x140c544a0
struct Actor_140c544a0;

struct CastingSourceEntry_140c544a0
{
    int iEvent;
    int iPad[3];
};

extern CastingSourceEntry_140c544a0 DAT_143786488[];

bool FUN_140c550b0(Actor_140c544a0* pActor, int iEvent);

struct MagicCaster_140c544a0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual Actor_140c544a0* GetCasterAsActor();


    char pad08[0x20];
    void* pCurrentSpell;
};

void FUN_140c66750(MagicCaster_140c544a0* pCaster);

struct ActorMagicCaster_140c544a0 : MagicCaster_140c544a0
{
    char pad30[0xc4];
    int eCastingSource;
    bool FUN_140c544a0();
};

inline bool PlayCastingEvent(Actor_140c544a0* pActor, int eSource)
{
    bool bResult = false;
    if (eSource != 3 && eSource != 4)
    {
        int iEvent = DAT_143786488[eSource].iEvent;
        if (iEvent != 0x18a)
        {
            bResult = FUN_140c550b0(pActor, iEvent);
        }
    }
    return bResult;
}

bool ActorMagicCaster_140c544a0::FUN_140c544a0()
{
    bool bResult = false;
    if (pCurrentSpell != 0)
    {
        int eSource = eCastingSource;
        bResult = PlayCastingEvent(GetCasterAsActor(), eSource);
    }
    else
    {
        FUN_140c66750(this);
    }
    return bResult;
}
}   // namespace f4m_140c544a0

// @f4 0x140c54510
namespace f4m_140c54510 {
// addr: 0x140c54510
// src: public symbol name, PC_PDB_2019 0x140c54510

struct Actor_140c54510;
struct MagicItem_140c54510;
struct NiNode_140c54510;
struct NiLight_140c54510;
struct BSLight_140c54510;
struct TESObjectLIGH_140c54510;
struct ShadowSceneNode_140c54510;

// A light as tracked by the shadow scene node. // src: PDB 1.10.155
struct BSLight_140c54510
{
    virtual ~BSLight_140c54510() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // 0x08
};

// Smart pointer to a reference-counted object. // src: PDB 1.10.155
template <typename T>
struct NiPointer_140c54510
{
    T* m_pObject; // 0x00
};

// An effect setting's data block, as far as the light pointer goes. // src: PDB 1.10.155
struct EffectSetting_140c54510
{
    char pad0[0x98];
    TESObjectLIGH_140c54510* pLight; // 0x98

    TESObjectLIGH_140c54510* GetLight() const { return pLight; }
};

// The subset of the Actor fields used here. // src: PDB 1.10.155
struct Actor_140c54510
{
    char pad0[0x3e8];
    MagicItem_140c54510* pSelectedSpell[2]; // 0x3e8
};

// Subset of the ActorMagicCaster vtable used here. // src: PDB 1.10.155
struct ActorMagicCasterVtbl_140c54510
{
    void* pad0[0x68 / 8];
    Actor_140c54510* (__fastcall *GetCasterAsActor)(void* self); // 0x68
    void* pad1[1];                                     // 0x70
    NiNode_140c54510* (__fastcall *GetMagicNode)(void* self);    // 0x78
};

enum PROCESS_TYPE // src: PDB 1.10.155
{
    PROCESS_TYPE_HIGH = 0
};

// Fields of ActorMagicCaster this function reads. // src: PDB 1.10.155
struct ActorMagicCaster_140c54510
{
    ActorMagicCasterVtbl_140c54510* vtable;  // 0x00
    char pad0[0xc8 - 0x08];
    NiPointer_140c54510<BSLight_140c54510> spLight;    // 0xc8
    char pad1[0xf4 - 0xd0];
    int eCastingSource;            // 0xf4

protected:
    void FUN_140c54510(); // src: PC_PDB_2019 0x140c54510
};

// MagicItem::GetAVEffect // src: PC_PDB_2019 0x140078040
EffectSetting_140c54510* FUN_140078040(MagicItem_140c54510* item);
// TESObjectLIGH::GenDynamic // src: PC_PDB_2019 0x140320a60
NiLight_140c54510* FUN_140320a60(TESObjectLIGH_140c54510* light, Actor_140c54510* caster, NiNode_140c54510* attachNode,
                       bool a4, bool a5, bool a6, void* artObject, float a8, bool a9);
// Actor::GetCurrentProcessType // src: PC_PDB_2019 0x140d73dd0
int FUN_140d73dd0(Actor_140c54510* actor);
// ShadowSceneNode::GetQueuedLight // src: PC_PDB_2019 0x142811790
BSLight_140c54510* FUN_142811790(ShadowSceneNode_140c54510* scene, NiLight_140c54510* light);

extern ShadowSceneNode_140c54510* DAT_146721b70;

// src: PC_PDB_2019 0x140c54510
void ActorMagicCaster_140c54510::FUN_140c54510()
{
    Actor_140c54510* caster = this->vtable->GetCasterAsActor(this);
    if (FUN_140d73dd0(caster) == PROCESS_TYPE_HIGH)
    {
        int castingSource = this->eCastingSource;
        MagicItem_140c54510* spell = this->vtable->GetCasterAsActor(this)->pSelectedSpell[castingSource];
        TESObjectLIGH_140c54510* light = spell != nullptr ? FUN_140078040(spell)->GetLight() : nullptr;
        if (light != nullptr)
        {
            NiNode_140c54510* magicNode = this->vtable->GetMagicNode(this);
            Actor_140c54510* casterActor = this->vtable->GetCasterAsActor(this);
            NiLight_140c54510* created = FUN_140320a60(light, casterActor, magicNode, true, true, true, nullptr, 0.0f, false);
            BSLight_140c54510* queuedLight = FUN_142811790(DAT_146721b70, created);
            BSLight_140c54510* previous = this->spLight.m_pObject;
            if (previous != queuedLight)
            {
                if (queuedLight != nullptr)
                    _InterlockedIncrement(&queuedLight->m_uiRefCount);
                this->spLight.m_pObject = queuedLight;
                if (previous != nullptr)
                {
                    uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&previous->m_uiRefCount);
                    if (newRefCount == 0)
                        previous->DeleteThis();
                }
            }
        }
    }
}
}   // namespace f4m_140c54510

// @f4 0x140c54620
namespace f4m_140c54620 {
struct Object_140c54620;
struct Object2_140c54620;
struct Object3_140c54620;
struct Object4_140c54620;
struct Object5_140c54620;

struct Object_140c54620
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

struct Object2_140c54620
{
    Object3_140c54620* m0; // +0x0
};

struct Object3_140c54620
{
    virtual void unk0();
    virtual void unk8();
    int m8; // +0x8
    uint8_t padc[0xac];
    Object4_140c54620* mb8; // +0xb8
};

struct Object4_140c54620
{
    uint8_t pad0[0x28];
    Object5_140c54620* m28; // +0x28
};

struct Object5_140c54620
{
    virtual void unk0();
    virtual void unk8();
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
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void* unk1e8(void*);
};


extern void* DAT_146721b70;
void* FUN_14280fe80(void*, Object2_140c54620*);

void FUN_140c54620(Object_140c54620* apArg1)
{
    Object2_140c54620* sub = (Object2_140c54620*)&apArg1->mc8;
    if (sub->m0 != 0)
    {
        FUN_14280fe80(DAT_146721b70, sub);
        if (sub->m0->mb8 != 0 && sub->m0->mb8->m28 != 0)
        {
            sub->m0->mb8->m28->unk1e8(sub->m0->mb8);
        }
        if (sub->m0 != 0)
        {
            Object3_140c54620* value4 = sub->m0;
            sub->m0 = 0;
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->unk8();
                return;
            }
        }
    }
}
}   // namespace f4m_140c54620

// @f4 0x140c54690
namespace f4m_140c54690 {
struct ActorValueOwner
{
};

struct Actor
{
    char pad0[0x58];
    ActorValueOwner actorValueOwner;
};

struct ActorMagicCaster;
struct MagicItem;

struct MagicItemVTable
{
    char pad0[0x358];
    int (__fastcall* GetDelivery)(MagicItem* pItem);
};

struct MagicItem
{
    MagicItemVTable* vtable;
};

struct ActorMagicCasterVTable
{
    char pad0[0xb8];
    bool (__fastcall* GetIsDualCasting)(ActorMagicCaster* pCaster);
};

struct ActorMagicCaster
{
    ActorMagicCasterVTable* vtable;
    char pad8[0x20];
    MagicItem* pCurrentSpell;
    char pad30[0x88];
    Actor* pCasterActor;
};

struct ActiveEffect
{
    char pad0[0x48];
    MagicItem* pSpell;
};

extern "C" void FUN_140c67cd0(ActorMagicCaster* pCaster, ActiveEffect* pEffect, float afStrength, bool abHostileOnly);
extern "C" float FUN_140078da0(MagicItem* pSpell, Actor* pCasterActor);
extern "C" float FUN_140666120(ActorValueOwner* pOwner, float cost);

// FUN_140c54690: ActorMagicCaster::AdjustActiveEffect  // src: PDB 1.10.155
void FUN_140c54690(ActorMagicCaster* pCaster, ActiveEffect* pEffect, float afStrength, bool abHostileOnly)
{
    FUN_140c67cd0(pCaster, pEffect, afStrength, abHostileOnly);

    MagicItem* pCurrentSpell = pCaster->pCurrentSpell;
    if (pCurrentSpell != nullptr && pCurrentSpell->vtable->GetDelivery(pCurrentSpell) != 2 &&
        pCaster->vtable->GetIsDualCasting(pCaster))
    {
        Actor* pCasterActor = pCaster->pCasterActor;
        ActorValueOwner* pOwner;
        if (pCasterActor != nullptr)
            pOwner = &pCasterActor->actorValueOwner;
        else
            pOwner = nullptr;

        float cost = FUN_140078da0(pEffect->pSpell, pCasterActor);
        float mult = FUN_140666120(pOwner, cost);
        FUN_140c67cd0(pCaster, pEffect, mult, false);
    }
}
}   // namespace f4m_140c54690

// @f4 0x140c54720
namespace f4m_140c54720 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_140c54720(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140c54720

// @f4 0x140c54730
namespace f4m_140c54730 {
// FUN_140c54730 -- ActorMagicCaster::GetThirdPersonMagicNode (PDB 1.10.155)

class BSFixedString;
class NiAVObject;
class PlayerCharacter;
class ActorMagicCaster;

extern PlayerCharacter* DAT_1459d6fd0;

const BSFixedString& GetMagicCastingNodeName(unsigned int);

struct BSUtilities
{
    static NiAVObject* GetObjectByName(NiAVObject* parent, const BSFixedString& name, bool first, bool second);
};

class ActorMagicCaster
{
public:
    NiAVObject* FUN_140c54730();
};

NiAVObject* ActorMagicCaster::FUN_140c54730()
{
    if (*(PlayerCharacter**)((char*)this + 0xb8) != DAT_1459d6fd0)
    {
        return ((NiAVObject* (*)(ActorMagicCaster*))(*(void***)this)[0x78 / 8])(this);
    }

    const BSFixedString& name = GetMagicCastingNodeName(*(unsigned int*)((char*)this + 0xf4));
    PlayerCharacter* owner = *(PlayerCharacter**)((char*)this + 0xb8);
    NiAVObject* parent = ((NiAVObject* (*)(PlayerCharacter*, int))(*(void***)owner)[0x458 / 8])(owner, 0);
    NiAVObject* node = BSUtilities::GetObjectByName(parent, name, true, true);
    if (node)
    {
        return ((NiAVObject* (*)(NiAVObject*))(*(void***)node)[0x20 / 8])(node);
    }
    return 0;
}
}   // namespace f4m_140c54730

// @f4 0x140c547c0
namespace f4m_140c547c0 {
// A reference-counted object: the deleting call is vtable slot 0, the count 0x08.  src: reasoned name
class RefObject
{
public:
    virtual void DeleteThis(uint32_t uiFlags);  // 0x00

    uint32_t m_uiRefCount;  // 0x08
};

// The argument block the method fills.  src: reasoned name
struct TargetBlock
{
    void* m_pObject;  // 0x00
};

extern "C" void FUN_141608a80(RefObject* pObject, TargetBlock* pBlock, bool bFlag);
extern "C" void FUN_141608ce0(RefObject* pObject, TargetBlock* pBlock);

// The source the result is fetched from.  src: reasoned name
class ResultSource
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual bool GetResult(RefObject** ppResult, TargetBlock* pBlock);  // 0x20
};

// The object holding the result source.  src: reasoned name
struct SourceHolder
{
    uint8_t m_uiUnk000[0x48];
    ResultSource m_kSource;  // 0x48
};

// The object this method belongs to.  src: reasoned name
struct MethodOwner
{
    uint8_t m_uiUnk000[0x70];
    SourceHolder* m_pHolder;  // 0x70
};

// Drops the reference the lookup handed back.  src: reasoned name
inline void ReleaseResult(RefObject* pResult)
{
    if (pResult != NULL)
    {
        if (_InterlockedDecrement((long*)&pResult->m_uiRefCount) == 0)
            pResult->DeleteThis(1);
    }
}

// Looks the result up through the holder and passes it to both blocks.  src: reasoned name
void ApplyResultToBlocks(MethodOwner* pThis, TargetBlock* pA, TargetBlock* pB)
{
    RefObject* pResult = NULL;
    SourceHolder* pHolder = pThis->m_pHolder;
    if (pHolder != NULL && pHolder->m_kSource.GetResult(&pResult, pB))
    {
        if (pA->m_pObject != NULL)
            FUN_141608a80(pResult, pA, true);
        if (pB->m_pObject != NULL)
            FUN_141608ce0(pResult, pB);
    }

    ReleaseResult(pResult);
}
}   // namespace f4m_140c547c0

// @f4 0x140c54850
namespace f4m_140c54850 {
uint64_t FUN_141626a00(uint64_t, uint64_t, bool);

extern unsigned char DAT_1458d50e8[];
extern unsigned char DAT_1458d50e0[];

uint8_t FUN_140c54850(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xac);
    if (value1 > 1) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_141626a00(value2, reinterpret_cast<uintptr_t>(DAT_1458d50e8), value1 == 1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0xac);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_141626a00(value5, reinterpret_cast<uintptr_t>(DAT_1458d50e0), value4 == 0);
    return 1;
}
}   // namespace f4m_140c54850

// @f4 0x140c548b0
namespace f4m_140c548b0 {
extern const unsigned char DAT_142d2d850[];
extern const unsigned char DAT_142d2d870[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned char DAT_1458d5170[];

void FUN_141b0f450(void* cbuffer, unsigned* fence);
void* FUN_141b0efd0(void* cbuffer, unsigned __int64 size, unsigned int alignment, bool inPlace);
void FUN_141b41d70(void* self, const void* source);
void FUN_140c55730(void* array, void* channel);

struct FixedString { const char* data; };

struct AnimationGraphDataChannel
{
    const void* vftable;      // 0x00
    unsigned uiRefCount;      // 0x08
    unsigned pad0c;           // 0x0c
    FixedString ChannelName;  // 0x10
    union
    {
        float fValue;
        unsigned iValue;
    } value;                  // 0x18
    int pad1c;                // 0x1c
    void* rotObject;          // 0x20
};                            // 0x28

struct ActorMagicCaster
{
    char pad[0x68];
    struct
    {
        const void* vftable;
        void* m_pObject;
    } spRoot;

    bool CreateAnimationChannels(void* arChannelA);
};

extern __declspec(thread) unsigned DAT_146a8c9c0;

// Saves the thread-local memory context on construction.
struct Marker
{
    unsigned saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5c; }
};

bool ActorMagicCaster::CreateAnimationChannels(void* arChannelA)  // src: PC_PDB_2019 0x140c548b0
{
    void* destination = arChannelA;
    Marker marker;

    if (spRoot.m_pObject != nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        AnimationGraphDataChannel* channel =
            (AnimationGraphDataChannel*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
        if (channel != nullptr)
        {
            void* root = spRoot.m_pObject;
            channel->uiRefCount = 0;
            channel->vftable = DAT_142d2d850;
            FUN_141b41d70(&channel->ChannelName, DAT_1458d5170);
            channel->value.fValue = 0.0f;
            channel->vftable = DAT_142d2d870;
            channel->rotObject = root;
            channel->value.iValue = 0;
        }
        else
        {
            channel = nullptr;
        }
        FUN_140c55730(destination, channel);
    }
    DAT_146a8c9c0 = marker.saved;
    return true;
}
}   // namespace f4m_140c548b0

// @f4 0x140c549b0
namespace f4m_140c549b0 {
struct Object;
struct ActorMagicCaster;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct ActorMagicCaster
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void FUN_1404338f0(void*, void*, void*);

bool FUN_140c549b0(ActorMagicCaster* apThis, Object* aspNewGraph)
{
    if (aspNewGraph->m0 != 0)
    {
        if (((uint8_t*)apThis - 0x48) != 0)
        {
            FUN_1404338f0(&aspNewGraph->m0->m68, &apThis->m18, aspNewGraph->m0);
            return true;
        }
        FUN_1404338f0(&aspNewGraph->m0->m68, 0, aspNewGraph->m0);
        return true;
    }
    return false;
}
}   // namespace f4m_140c549b0

// @f4 0x140c54a00
namespace f4m_140c54a00 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);

class Base_FUN_140d069a0
{
public:
    Base_FUN_140d069a0() throw();
    virtual void b0();
    char data[0x20];
};

class Member_FUN_140d06340
{
public:
    Member_FUN_140d06340() throw();
    char data[0x28];
};

class BGSLoadFormBuffer : public Base_FUN_140d069a0, public Member_FUN_140d06340
{
public:
    BGSLoadFormBuffer() throw() {}
    virtual void b0();
};

class AnimationStreamLoadGame
{
public:
    AnimationStreamLoadGame(BGSLoadFormBuffer* b) throw() : buffer(b) {}
    virtual void s0();
    BGSLoadFormBuffer* buffer;
};

void FUN_140d069d0(BGSLoadFormBuffer* self) throw();
class Loader_140c54a00;
void FUN_140d077f0(Loader_140c54a00* target, BGSLoadFormBuffer* buffer, int flag);
void FUN_140f8f910(AnimationStreamLoadGame* stream) throw();
class ActorMagicCaster;
void FUN_14081d120(ActorMagicCaster* self, AnimationStreamLoadGame* stream);

class Loader_140c54a00
{
public:
    void Free()
    {
        void* memory = data;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
        data = 0;
    }
    void* data;
};

class ActorMagicCaster
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void FUN_140c54a00();

    char pad08[0x90 - 0x08];
    Loader_140c54a00 loader;    // 0x90
};

void ActorMagicCaster::FUN_140c54a00()
{
    Loader_140c54a00* l = &loader;
    if (l->data)
    {
        BGSLoadFormBuffer buffer;
        FUN_140d077f0(l, &buffer, 0);
        AnimationStreamLoadGame stream(&buffer);
        FUN_14081d120(this, &stream);
        l->Free();
        FUN_140f8f910(&stream);
        FUN_140d069d0(&buffer);
    }
}
}   // namespace f4m_140c54a00

// @f4 0x140c54ae0
namespace f4m_140c54ae0 {
typedef uint64_t vfunc_t(...);

class BSAudioManager;
class BSSoundHandle;
class ImageSpaceModifierInstanceForm;
class NiAVObject;
class NiPoint3;
namespace BSISoundDescriptor {
struct ExtraResolutionData;
}
namespace BGSAnimSoundStateManager { BSFixedString const & QStopTag(); }
uint32_t FUN_140c54ae0(uint8_t *self,uint8_t *a1, uint8_t *a2);
class BSAudioManager {
public:
    void GetSoundHandleByName(BSSoundHandle &, char const *, float, unsigned int, BSISoundDescriptor::ExtraResolutionData *);
    float GetListenerDistance(NiPoint3 const &) const;
};
class BSSoundHandle {
public:
    bool Play();
    void SetObjectToFollow(NiAVObject *);
};
class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm * Trigger(BSFixedString const &);
    static void Stop(BSFixedString const &);
};

extern int64_t DAT_1458d5190;
extern int64_t DAT_1458d5198;
extern int64_t DAT_1459d6fd0;

uint64_t FUN_141ac9a70();

struct SoundHandle_140c54ae0 {
    uint32_t id;
    bool flag0;
    bool flag1;
    SoundHandle_140c54ae0() : id(0xffffffff), flag0(false), flag1(false) {}
};

uint32_t FUN_140c54ae0(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    uint32_t v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;
    char *v5;
    float v6;

    v2 = ((uint8_t *)&(BGSAnimSoundStateManager::QStopTag()));
    if ((*(int64_t *)v2 == *(int64_t *)(a1 + 8)) && (v1 = ((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QLength(), v1 != 0)) {
        v3 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x58) + 0x460)))(*(int64_t **)(self + 0x58));
        if (!((v3 == (uint8_t *)0x0) || (*(int64_t *)(self + 0x58) == DAT_1459d6fd0))) {
            v4 = (uint8_t *)FUN_141ac9a70();
            v6 = ((BSAudioManager *)(v4))->GetListenerDistance(*(NiPoint3 const *)((uint8_t *)(v3 + 0xa0)));
        }
        else {
            v6 = 0.0f;
        }
        SoundHandle_140c54ae0 home_10;
        v5 = ((char *)(((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QString()));
        v4 = (uint8_t *)FUN_141ac9a70();
        ((BSAudioManager *)(v4))->GetSoundHandleByName(*(BSSoundHandle *)((uint8_t *)&home_10), (char const *)(v5), v6, 0x10, (BSISoundDescriptor::ExtraResolutionData *)((uint8_t *)0x0));
        ((BSSoundHandle *)((uint8_t *)&home_10))->SetObjectToFollow((NiAVObject *)(v3));
        ((BSSoundHandle *)((uint8_t *)&home_10))->Play();
        return 0;
    }
    if ((DAT_1458d5190 == *(int64_t *)(a1 + 8)) && (v1 = ((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QLength(), v1 != 0)) {
        ImageSpaceModifierInstanceForm::Trigger(*(BSFixedString const *)((uint8_t *)(a1 + 0x10)));
        return 0;
    }
    if ((DAT_1458d5198 == *(int64_t *)(a1 + 8)) && (v1 = ((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QLength(), v1 != 0)) {
        ImageSpaceModifierInstanceForm::Stop(*(BSFixedString const *)((uint8_t *)(a1 + 0x10)));
    }
    return 0;
}
}   // namespace f4m_140c54ae0

// @f4 0x140c54c30
namespace f4m_140c54c30 {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* data;
};

extern BSFixedString DAT_1458d4fe0;
extern BSFixedString DAT_1458d4fe8;
extern BSFixedString DAT_1458d4ff0;

class ActorMagicCaster
{
public:
    char pad00[0xf4];
    int castingSource;          // 0xf4

    // src: PC_PDB_2019 0x140c54c30
    bool GetCastingString(BSFixedString& arCastingString);
};

bool ActorMagicCaster::GetCastingString(BSFixedString& arCastingString)
{
    switch (castingSource)
    {
    case 0:
        arCastingString = DAT_1458d4fe0;
        return true;
    case 1:
        arCastingString = DAT_1458d4fe8;
        return true;
    case 2:
        arCastingString = DAT_1458d4ff0;
        return true;
    }
    return false;
}
}   // namespace f4m_140c54c30

// @f4 0x140c54ca0
namespace f4m_140c54ca0 {
class TESRace;
class bhkWorld;
class TESObjectCELL;
class MagicItem;
class Actor;
class NiNode;
class TESObjectREFR;
class MagicTarget;
class BGSArtObject;
class IOManager;
namespace MagicSystem {
enum CannotCastReason;
}
class NiObjectNET : public NiRefObject {};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};
class MagicCaster {
public:
  virtual ~MagicCaster();
  virtual void Update(float afDelta);
  virtual void CastSpellImmediate(MagicItem *apSpell, bool abLoadCast,
                                  TESObjectREFR *apDesiredTarget,
                                  float afEffectivenessMult,
                                  bool abAdjustOnlyHostileEffectiveness,
                                  float afMagnitudeOverride, Actor *__formal);
  virtual MagicTarget *FindTouchTarget();
  virtual void RequestCastImpl();
  virtual bool StartChargeImpl();
  virtual void StartReadyImpl();
  virtual void StartCastImpl();
  virtual void FinishCastImpl();
  virtual void InterruptCastImpl(bool __formal);
  virtual void SpellCast(bool, unsigned int, MagicItem *);
  virtual bool CheckCast(MagicItem *, bool, float *,
                         MagicSystem::CannotCastReason *, bool);
  virtual TESObjectREFR *GetCasterStatsObject() const;
  virtual Actor *GetCasterAsActor() const;
  virtual TESObjectREFR *GetCasterObjectReference(Actor **appCasterActor) const;
  virtual NiNode *GetMagicNode();
  char castingState[0x48 - 8];
};
class CFilter {
public:
  unsigned short filterBits, group;
  CFilter(const CFilter &other);
};
class Actor {
public:
  char form[0xb8];
  TESObjectCELL *pParentCell;
  char actorState[0x3e8 - 0xc0];
  MagicItem *pSelectedSpell[4];
  char spellData[16];
  TESRace *pRace;
  CFilter GetCollisionFilter() const;
};
class IOTask {
public:
  virtual ~IOTask();
  char taskState[0x30 - 8];
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
};
class BGSArtObjectCloneTask : public IOTask {
public:
  char resources[0xc0 - 0x38];
  NiNode *spClone;
};
class IAnimationGraphManagerHolder {};
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
  char graphState[0x18];
};
struct RefAttachTechniqueInput {
  char attachData[0x18];
  int castingSource;
  void *pObject;
  TESRace *pRace;
  bhkWorld *pHavokWorld;
  unsigned uiCollisionGroup;
  BSFixedString TechniqueSuffix;
};
struct CastingFlags {
  unsigned bits;
  bool Test(unsigned n) const { return ((bits >> n) & 1) != 0; }
  void Clear(unsigned n) { bits &= ~(1u << n); }
};
template <class T> struct NiPointer {
  T *ptr;
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  __forceinline NiPointer &operator=(T *next) {
    if (ptr != next) {
      T *previous = ptr;
      ptr = next;
      if (next)
        next->IncRefCount();
      if (previous && !_InterlockedDecrement(&previous->refCount))
        delete previous;
    }
    return *this;
  }
};
class ActorMagicCaster : public MagicCaster {
public:
  SimpleAnimationGraphManagerHolder graph;
  void *eventSink;
  RefAttachTechniqueInput CastingArtData;
  NiPointer<BGSArtObjectCloneTask> spCloneTask;
  Actor *pCasterActor;
  char handlers[0xe0 - 0xc0];
  BGSArtObject *pWaitingForCastingArt;
  char chargeState[12];
  int eCastingSource;
  CastingFlags uiFlags;
  void CheckAttachCastingArt();
};
extern IOManager *DAT_145fff088;
extern BSFixedString DAT_1458d4fe0, DAT_1458d4fe8, DAT_1458d4ff0;
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
extern bool FUN_140078300(MagicItem *self) throw();
extern void FUN_140821ab0(SimpleAnimationGraphManagerHolder *self) throw();
extern bool FUN_141ca35a0(IOManager *self, class IOTask *apTask,
                          void *apTaskOwner) throw();
extern void FUN_1402e57f0(void *arspCloneTask,
                          class BGSArtObject *apArtObject) throw();
extern bool FUN_1402e57d0(BGSArtObjectCloneTask const *self) throw();
extern bool
FUN_140821a80(SimpleAnimationGraphManagerHolder const *self) throw();
extern class BSFixedString &
FUN_141b41ed0(BSFixedString *self, class BSFixedString const &aRhs) throw();
extern void FUN_141b97810(NiObjectNET *self,
                          class BSFixedString &&amName) throw();
extern bool FUN_1408218e0(SimpleAnimationGraphManagerHolder *self,
                          class NiAVObject &ar3DForInfo,
                          int aePriority) throw();
extern bool
FUN_140821a90(SimpleAnimationGraphManagerHolder const *self) throw();
extern bool FUN_14081dbb0(IAnimationGraphManagerHolder *self,
                          class NiAVObject &arNodeToAnimate,
                          bool abMapBonesC) throw();
extern void FUN_140176070(void *self, class NiAVObject *apAttaching) throw();
extern void FUN_140c56920(void *self, class NiNode *apRoot) throw();
extern class bhkWorld *FUN_1403b49a0(TESObjectCELL const *self) throw();
extern void FUN_140c538b0(ActorMagicCaster *self) throw();
extern void FUN_140c54450(ActorMagicCaster *self) throw();

// src: PC_PDB_2019 0x140c54ca0
void ActorMagicCaster::CheckAttachCastingArt() {
  if (uiFlags.Test(3) || !pWaitingForCastingArt)
    return;
  MagicItem *spell = pCasterActor->pSelectedSpell[eCastingSource];
  if (spell) {
    if (!FUN_140078300(spell))
      return;
    NiNode *root = GetMagicNode();
    if (!root)
      return;
    if (uiFlags.Test(2)) {
      FUN_140821ab0(&graph);
      if (spCloneTask) {
        FUN_141ca35a0(DAT_145fff088, spCloneTask, 0);
        spCloneTask = 0;
      }
      FUN_1402e57f0(&spCloneTask, pWaitingForCastingArt);
      uiFlags.Clear(2);
    }
    CastingArtData.castingSource = eCastingSource;
    CastingArtData.pRace = pCasterActor->pRace;
    if (!spCloneTask || !FUN_1402e57d0(spCloneTask))
      return;
    if (!FUN_140821a80(&graph)) {
      NiNode *clone = spCloneTask->spClone;
      if (clone)
        clone->IncRefCount();
      BSFixedString name;
      FUN_141b41ca0(&name);
      switch (eCastingSource) {
      case 0:
        FUN_141b41ed0(&name, DAT_1458d4fe0);
        break;
      case 1:
        FUN_141b41ed0(&name, DAT_1458d4fe8);
        break;
      case 2:
        FUN_141b41ed0(&name, DAT_1458d4ff0);
        break;
      }
      FUN_141b97810(clone, static_cast<BSFixedString &&>(name));
      bool attach = true;
      if (clone)
        attach = !FUN_1408218e0(&graph, *clone, 0);
      FUN_141b41e60(&name);
      if (clone)
        clone->DecRefCount();
      if (!attach)
        return;
    } else {
      if (!FUN_140821a90(&graph))
        return;
      NiNode *clone = spCloneTask->spClone;
      if (clone) {
        clone->IncRefCount();
        FUN_14081dbb0(&graph, *clone, true);
        clone->DecRefCount();
      }
    }
    NiNode *clone = spCloneTask->spClone;
    if (clone)
      clone->IncRefCount();
    FUN_140176070(&CastingArtData, clone);
    FUN_140c56920(&CastingArtData, root);
    CastingArtData.pHavokWorld = pCasterActor->pParentCell
                                     ? FUN_1403b49a0(pCasterActor->pParentCell)
                                     : 0;
    CastingArtData.uiCollisionGroup = pCasterActor->GetCollisionFilter().group;
    FUN_140c538b0(this);
    FUN_140821ab0(&graph);
    pWaitingForCastingArt = 0;
    spCloneTask = 0;
    if (uiFlags.Test(5)) {
      FUN_140c54450(this);
      uiFlags.Clear(5);
    }
    uiFlags.Clear(4);
    if (clone)
      clone->DecRefCount();
  } else {

    FUN_140821ab0(&graph);
    pWaitingForCastingArt = 0;
    if (spCloneTask)
      FUN_141ca35a0(DAT_145fff088, spCloneTask, 0);
    spCloneTask = 0;
  }
}
}   // namespace f4m_140c54ca0
