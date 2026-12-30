// Functions of game/script/bindings/BGSGameBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <memory>
#include "Actor.h"
#include "NiPointer.h"
#include "BSScrapArray.h"
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stddef.h>
#include "shared/BSScriptStackFrame.h"
#include "shared/Collector.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/HandlePolicy.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "shared/ActorHandle.h"
#include "TESObjectREFR.h"
#include "shared/TESObjectWEAP.h"
#include "shared/Form.h"
#include "types/ScrapHeap.h"
#include "types/BSInputEnableManager.h"
#include "TESForm.h"
#include "types/PlayerCamera.h"
#include "enums/BSContainer.h"
#include "enums/ENUM_LOD_MULT.h"
#include "shared/BGSSaveLoadManager.h"

// @f4 0x1413bfb20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameBindings_lambda_3917b636_operator_call

// @f4 0x1413bfb70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameBindings_lambda_4b841932_operator_call

// @f4 0x1413bfbe0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSGameBindings_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1413bfc40  bsmain/Setting.h:728
namespace ns_BGSGameBindings_lambda_8070c6ed_operator_call {
namespace {

// A single byte-sized state flag stored by the owner.
struct StateFlag {
    bool value;
};

// The polymorphic helper consulted by the owner.
struct StateProbe {
    virtual void probe0() = 0;
    virtual void probe1() = 0;
    virtual void probe2() = 0;
    virtual void probe3() = 0;
    virtual bool evaluate(StateFlag* flag) = 0;
};

// Owner layout: byte flags first, the probe object second.
struct StateOwner {
    StateFlag* flags;
    StateProbe* probe;
};

} // namespace

// BGSGameBindings_lambda_8070c6ed_operator_call: 43 bytes.
// If a flag is supplied, ask the probe to evaluate it and fold the
// answer into the owner's flag byte. Always succeeds.
int BGSGameBindings_lambda_8070c6ed_operator_call(StateOwner* self, void* unused, StateFlag* apSetting)
{
    if (apSetting)
        self->flags->value &= self->probe->evaluate(apSetting);
    return true;
}
}   // namespace ns_BGSGameBindings_lambda_8070c6ed_operator_call

// @f4 0x1413bfc90  game/ai/AIProcess.h:1380
namespace ns_BGSGameBindings_lambda_7cfad79c_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t BGSGameBindings_lambda_7cfad79c_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSGameBindings_lambda_7cfad79c_operator_call

// @f4 0x1413bfcc0  game/ai/AIProcess.h:1395
namespace ns_BGSGameBindings_lambda_55f3e88c_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t BGSGameBindings_lambda_55f3e88c_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSGameBindings_lambda_55f3e88c_operator_call

// @f4 0x1413bfce0  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSGameBindings_lambda_04a9f9a4_operator_call: notify the optional object, then report success.
int BGSGameBindings_lambda_04a9f9a4_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x1413bfd10  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameBindings_lambda_04a9f9a4_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1413bfd40  game/script/bindings/BGSGameBindings.cpp:140
namespace ns_GameScript_PlayBinkFunctor_operator_call {
struct InitObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t initialized;
};

struct Output {
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

struct StateGlobal {
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
    uint32_t flags;
};

extern uint8_t Main_bGameSystemsShouldUpdate;
extern StateGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint8_t atexit_BSScript_Variable_QNoneValue_noneVar;

void nsPlayBinkMenu_PlayBink(uint64_t* target);
void atexit_atonexit(uint8_t* data);
void BSScript_Variable_Assign(Output* output, StateGlobal* state);

Output* GameScript_PlayBinkFunctor_operator_call(InitObject* object, Output* result)
{
    if (!object->initialized)
    {
        Main_bGameSystemsShouldUpdate = 0;
        nsPlayBinkMenu_PlayBink(&object->unk10);
        object->initialized = 1;
    }

    uint32_t flags = BSScript_Variable_QNoneValue_noneVar.flags;
    if (!(flags & 1))
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_noneVar.flags = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    result->unk00 = 0;
    (&result->unk00Low)[0] = 0;
    result->unk08 = 0;
    BSScript_Variable_Assign(result, &BSScript_Variable_QNoneValue_noneVar);
    return result;
}
}   // namespace ns_GameScript_PlayBinkFunctor_operator_call

// @f4 0x1413bfdd0  game/script/bindings/BGSGameBindings.cpp:161
extern "C" {
__declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);
const char* BSFixedString_QString(const void*);
uint32_t BSStorage_PrepareStreamBuffer(void*, size_t);
uint32_t BSStorage_Write_unsigned_int(void*, uint32_t);
}

struct StreamBuf {
    char* base;
    size_t size;
    char* cur;
};

struct StorageObj {
    void** vtbl;
    uint64_t pad8;
    StreamBuf* buf;
    uint8_t buffered;

    uint32_t WriteRaw(size_t size, const void* data) {
        typedef uint32_t (*Fn)(StorageObj*, size_t, const void*);
        return ((Fn)vtbl[5])(this, size, data);
    }

    __forceinline uint32_t WriteString(const char* s) {
        uint32_t len = s ? (uint32_t)strlen(s) : 0;
        if (buffered && buf) {
            uint32_t err = BSStorage_PrepareStreamBuffer(this, (size_t)len + 4);
            if (err != 0) {
                return err;
            }
            StreamBuf* b = buf;
            uint32_t len2 = s ? (uint32_t)strlen(s) : 0;
            *(uint32_t*)b->cur = len2;
            b->cur += 4;
            if (len2 != 0) {
                memcpy_s(b->cur, (size_t)(b->base + b->size - b->cur), s, len2);
                b->cur += len2;
            }
            return 0;
        }
        uint32_t err = BSStorage_Write_unsigned_int(this, len);
        if (err != 0) {
            return err;
        }
        if (len != 0) {
            return WriteRaw(len, s);
        }
        return 0;
    }

    __forceinline uint32_t WriteU32(uint32_t v) {
        if (buffered && buf) {
            uint32_t err = BSStorage_PrepareStreamBuffer(this, 4);
            if (err != 0) {
                return err;
            }
            StreamBuf* b = buf;
            *(uint32_t*)b->cur = v;
            b->cur += 4;
            return 0;
        }
        return WriteRaw(4, &v);
    }
};

struct EntryObj {
    uint8_t pad0[0x10];
    uint64_t fixedStr;
    uint32_t val18;
};

extern "C" bool GameScript_PlayBinkFunctor_SaveImpl(const EntryObj* self, StorageObj* storage) {
    const char* s = BSFixedString_QString(&self->fixedStr);
    return storage->WriteString(s) == 0 && storage->WriteU32(self->val18) == 0;
}

// @f4 0x1413bff20  game/script/bindings/BGSGameBindings.cpp:175
namespace ns_GameScript_PlayBinkFunctor_LoadImpl {
// Objects that count the references held to them. A polymorphic class keeps the count behind its vtable.
struct BSIntrusiveRefCounted
{
    volatile long lRefCount;
};

namespace BSStorageDefs
{
    enum ErrorCode { kNone = 0 };

    enum SeekMode { kBegin = 0 };

    class StreamBuffer;
}

// A byte stream something saves itself to and loads itself from.
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned long GetBufferSize() const = 0;
    virtual unsigned long GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(long long a_position, BSStorageDefs::SeekMode a_mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned long a_size, void* a_buffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned long a_size, const void* a_buffer) = 0;

    // Reads one value of any type; what was read is kept only when the read succeeded.
    template <class T>
    BSStorageDefs::ErrorCode Read(T& a_val) const
    {
        __declspec(align(8)) T temp;   // Q14: 8-byte aligned read temporary
        BSStorageDefs::ErrorCode err = Read(sizeof(T), &temp);
        if (err == BSStorageDefs::kNone)
            a_val = temp;
        return err;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedString& a_string, bool abShortLength) const;

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                                          // 0x18
};

namespace BSScript
{
    // A script virtual machine. Objects that keep one hold its reference count.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };
}

namespace GameScript
{
    // The game's holder of the script virtual machine.
    class GameVM
    {
    public:
        void* unk00;   // 0x00
        void* unk08;   // 0x08
        void* unk10;   // 0x10
        void* unk18;   // 0x18
        void* unk20;   // 0x20
        void* unk28;   // 0x28
        void* unk30;   // 0x30
        void* unk38;   // 0x38
        void* unk40;   // 0x40
        void* unk48;   // 0x48
        void* unk50;   // 0x50
        void* unk58;   // 0x58
        void* unk60;   // 0x60
        void* unk68;   // 0x68
        void* unk70;   // 0x70
        void* unk78;   // 0x78
        void* unk80;   // 0x80
        void* unk88;   // 0x88
        void* unk90;   // 0x90
        void* unk98;   // 0x98
        void* unkA0;   // 0xa0
        void* unkA8;   // 0xa8
        BSScript::IVirtualMachine* virtualMachine;   // 0xb0
    };

    extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;   // GameVM* pinstanceS: the game's one virtual machine holder

    // A functor the game thread runs later; a smart pointer keeps it alive until then.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor();
        virtual void Run() = 0;
        virtual bool IsLatent() const = 0;
        virtual bool NeedsSave() const { return false; }
        virtual unsigned int GetFunctorTypeID() const = 0;
        virtual bool SaveImpl(BSStorage& a_storage) const = 0;
        virtual bool LoadImpl(const BSStorage& a_storage, unsigned int auiVersion, bool& abDone) = 0;

        // Writes the functor's type and the stack it belongs to, then lets the functor write its own data.
        bool Save(BSStorage& a_storage) const;

    protected:
        unsigned int uiStackID;   // 0x0c

    private:
        // Reads the stack the functor belongs to, then lets the functor read its own data.
        bool Load(const BSStorage& a_storage, unsigned int auiVersion, bool& abDone);
    };

    namespace
    {
        // What the functor needs to know about the movie it plays.
        struct MovieData
        {
            BSFixedString sFileName;
            unsigned int uiFlags;
            unsigned int uiUninitialized;
            bool bStarted;
            BSScript::IVirtualMachine* pVM;
            void SetOptions(bool abInterruptible, bool abLetterBoxed, bool abAudioMuted, bool abMusicMuted)
            {
                if (abInterruptible)
                    uiFlags |= 1;
                else
                    uiFlags &= ~1u;
                if (abLetterBoxed)
                    uiFlags |= 2;
                else
                    uiFlags &= ~2u;
                if (abAudioMuted)
                    uiFlags |= 4;
                else
                    uiFlags &= ~4u;
                if (abMusicMuted)
                    uiFlags |= 8;
                else
                    uiFlags &= ~8u;
                uiFlags &= ~0x10u;
            }
        };

        class PlayBinkFunctor : public DelayFunctor
        {
        public:
            void Run() override;
            bool LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool&) override;

        private:
            MovieData m_data;
        };
    }
}

// src: PC_PDB_2019 0x1413bff20
bool GameScript::PlayBinkFunctor::LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool&)
{
    bool bResult = aStorage.ReadString(m_data.sFileName, false) == BSStorageDefs::kNone;

    if (aScriptSaveVersion >= 14)
    {
        unsigned int uiReadFlags;
        bResult = bResult && aStorage.Read(uiReadFlags) == BSStorageDefs::kNone;
        if (bResult)
            m_data.uiFlags = uiReadFlags;
    }
    else
    {
        bool bInterruptible = false;
        bool bAudioMuted = false;
        bool bMusicMuted = false;
        bool bLetterBoxed = false;

        bResult = bResult && aStorage.Read(bInterruptible) == BSStorageDefs::kNone
            && aStorage.Read(bAudioMuted) == BSStorageDefs::kNone
            && aStorage.Read(bMusicMuted) == BSStorageDefs::kNone
            && aStorage.Read(bLetterBoxed) == BSStorageDefs::kNone;

        m_data.SetOptions(bInterruptible, bLetterBoxed, bAudioMuted, bMusicMuted);
    }

    BSScript::IVirtualMachine* pOld = m_data.pVM;
    BSScript::IVirtualMachine* pNew = BSTSingletonSDMBase_pinstanceS_GameVM->virtualMachine;
    if (pNew != pOld)
    {
        if (pNew)
            _InterlockedIncrement(&pNew->lRefCount);
        m_data.pVM = pNew;
        if (pOld)
        {
            if (_InterlockedDecrement(&pOld->lRefCount) == 0)
                delete pOld;
        }
    }

    return bResult;
}
}   // namespace ns_GameScript_PlayBinkFunctor_LoadImpl

// @f4 0x1413c01f0  game/script/bindings/BGSGameBindings.cpp:235
namespace ns_GameScript_st_Game_AddAchievement {
// Stand-in for the script VM. Virtual slots 0-60 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void Slot60() {}
    virtual void LogError(void* errorMessage, unsigned int stackId) {}
};

struct BSAwardsSystemUtility {
    virtual void Slot00() {}
    virtual void DoInitialize() {}
    virtual void DoClearAward() {}
    virtual void DoDestroy() {}
    virtual void DoRegister() {}
    virtual void AwardAchievement(int achievementID) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    char* message;
    BSFixedString name;
};

int BSsprintf_char_uint64(char* buffer, unsigned long long size, const char* format, ...);
bool TESDataHandler_CheckModsLoaded(void* handler, bool checkAll);
BSAwardsSystemUtility* BSAwardsSystemUtility_QInstance();
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;

// Papyrus native: formats an achievement message, posts it as a script error and awards the achievement
// when the game's mod check passes.
void GameScript_st_Game_AddAchievement(IVirtualMachine* apVM, unsigned int auiStackID, void* self, int arg1)
{
    char sbuffer[0x400];
    BSsprintf_char_uint64(sbuffer, 0x400, "*Achievement %d awarded - a winnar is you!*", arg1);
    CachedErrorMessageImpl errorMessage;
    BSScript_ICachedErrorMessage_ctor(&errorMessage);
    errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
    errorMessage.message = sbuffer;
    BSFixedString_ctor(&errorMessage.name);
    apVM->LogError(&errorMessage, 0);
    BSFixedString_dtor(&errorMessage.name);
    BSScript_ICachedErrorMessage_dtor(&errorMessage);
    if (!TESDataHandler_CheckModsLoaded(BSTSingletonSDMBase_pinstanceS_TESDataHandler, true)) {
        BSAwardsSystemUtility* awards = BSAwardsSystemUtility_QInstance();
        awards->AwardAchievement(arg1);
    }
}
}   // namespace ns_GameScript_st_Game_AddAchievement

// @f4 0x1413c02b0  game/script/bindings/BGSGameBindings.cpp:253
namespace ns_GameScript_st_Game_AddPerkPoints {
namespace BSScript { class IVirtualMachine; }

class PlayerCharacter : public Actor
{
public:
    uint64_t unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528;
    uint64_t unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;
    uint64_t unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618;
    uint64_t unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668;
    uint64_t unk670, unk678, unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8, unk700, unk708;
    uint64_t unk710, unk718, unk720, unk728, unk730, unk738, unk740, unk748, unk750, unk758;
    uint64_t unk760, unk768, unk770, unk778, unk780, unk788, unk790, unk798, unk7a0, unk7a8;
    uint64_t unk7b0, unk7b8, unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838, unk840, unk848;
    uint64_t unk850, unk858, unk860, unk868, unk870, unk878, unk880, unk888, unk890, unk898;
    uint64_t unk8a0, unk8a8, unk8b0, unk8b8, unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8;
    uint64_t unk8f0, unk8f8, unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978, unk980, unk988;
    uint64_t unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8, unk9c0, unk9c8, unk9d0, unk9d8;
    uint64_t unk9e0, unk9e8, unk9f0, unk9f8, unka00, unka08, unka10, unka18, unka20, unka28;
    uint64_t unka30, unka38, unka40, unka48, unka50, unka58, unka60, unka68, unka70, unka78;
    uint64_t unka80, unka88, unka90, unka98, unkaa0, unkaa8, unkab0, unkab8, unkac0, unkac8;
    uint64_t unkad0, unkad8, unkae0, unkae8, unkaf0, unkaf8, unkb00, unkb08, unkb10, unkb18;
    uint64_t unkb20, unkb28, unkb30, unkb38, unkb40, unkb48, unkb50, unkb58, unkb60, unkb68;
    uint64_t unkb70, unkb78, unkb80, unkb88, unkb90, unkb98, unkba0, unkba8, unkbb0, unkbb8;
    uint64_t unkbc0, unkbc8, unkbd0, unkbd8, unkbe0, unkbe8, unkbf0, unkbf8, unkc00, unkc08;
    uint64_t unkc10, unkc18, unkc20, unkc28, unkc30, unkc38, unkc40, unkc48, unkc50, unkc58;
    uint64_t unkc60, unkc68, unkc70, unkc78, unkc80, unkc88, unkc90, unkc98, unkca0, unkca8;
    uint64_t unkcb0, unkcb8, unkcc0, unkcc8, unkcd0, unkcd8, unkce0, unkce8;
    uint8_t cMurder;
    uint8_t ucPerkPoints;   // 0xcf1
};
static_assert(offsetof(PlayerCharacter, ucPerkPoints) == 0xcf1, "the perk point count of the player");
extern NiPointer<PlayerCharacter> pPlayer;

// stores the perk point count and tells the listeners
void PlayerCharacter_SetPerkCount(PlayerCharacter* apPlayer, uint8_t aucPerkPoints);

namespace GameScript {

// src: STRING "AddPerkPoints" (native function of the script class Game)
void st_Game_AddPerkPoints(BSScript::IVirtualMachine*, unsigned int, void*, int arg1)
{
    const int iMaxPerkPoints = 255;
    const int iPerkPoints = pPlayer->ucPerkPoints;
    if (iPerkPoints < iMaxPerkPoints && arg1 > 0)
    {
        const int iNewPoints = iPerkPoints + arg1;
        PlayerCharacter_SetPerkCount(pPlayer, iNewPoints > iMaxPerkPoints ? static_cast<uint8_t>(iMaxPerkPoints) : static_cast<uint8_t>(iNewPoints));
    }
}

}
}   // namespace ns_GameScript_st_Game_AddPerkPoints

// @f4 0x1413c02f0  game/script/bindings/BGSGameBindings.cpp:268
namespace ns_GameScript_st_Game_Error {
struct Object;

struct Object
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
    virtual void unk1e0(void*, int, int);
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_vftable[];
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_ctor(void*, int, void*, void*);
void BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_st_Game_Error(Object* apArg1, int auiStackID, void* apArg3, void* arg1)
{
    StackObj20 tmp;
    void* tmp2;
    unsigned char tmp3[16];
    tmp2 = arg1;
    BSScript_ICachedErrorMessage_ctor(&tmp, auiStackID, apArg3, arg1);
    tmp.m0 = BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_vftable;
    tmp.m8 = &tmp2;
    BSFixedString_ctor(tmp3);
    apArg1->unk1e0(&tmp, auiStackID, 2);
    BSFixedString_dtor(tmp3);
    BSScript_ICachedErrorMessage_dtor(&tmp);
}
}   // namespace ns_GameScript_st_Game_Error

// @f4 0x1413c03a0  game/script/bindings/BGSGameBindings.cpp:289
namespace ns_GameScript_st_Game_FadeOutGame {
namespace BSScript { class IVirtualMachine; }

class IFadeDoneCallback;

namespace SendUIMessage {
void ShowFaderMenu(bool abFadingOut, bool abBlackFade, float afFadeDuration, bool abStayFaded, float afSecsBeforeFade,
    IFadeDoneCallback* apCallback, bool abPauseGame, unsigned int auiStackID);
}

namespace GameScript {

// src: STRING "FadeOutGame" (native function of the script class Game)
void st_Game_FadeOutGame(BSScript::IVirtualMachine*, unsigned int, void*, bool arg1, bool arg2, float arg3, float arg4, bool arg5)
{
    SendUIMessage::ShowFaderMenu(arg1, arg2, arg4, arg5, arg3, 0, true, 0);
}

}
}   // namespace ns_GameScript_st_Game_FadeOutGame

// @f4 0x1413c03e0  game/script/bindings/BGSGameBindings.cpp:300
namespace ns_GameScript_st_Game_FastTravel {
void BSFixedString_ctor(FixedString* self) throw();
void BSFixedString_dtor(FixedString* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    ErrorMessageBase_BSScript_ICachedErrorMessage_ctor() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger
{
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
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

extern void* pPlayer_2;
void* TESObjectREFR_GetHandle(void* obj, void** arg) throw();
void PlayerCharacter_QueueFastTravel(void* a, void* b, int c);

void GameScript_st_Game_FastTravel(BSScript::Logger* apVM, uint32_t auiStackID, uint32_t unused, void* obj)
{
    if (obj)
    {
        void* scratch;
        void* mgr = pPlayer_2;
        PlayerCharacter_QueueFastTravel(mgr, TESObjectREFR_GetHandle(obj, &scratch), 0);
        return;
    }
    BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot fast-travel to a None object's location");
    apVM->Log(&msg, auiStackID, 2);
    BSFixedString_dtor(&msg.text);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace ns_GameScript_st_Game_FastTravel

// @f4 0x1413c07c0  game/script/bindings/BGSGameBindings.cpp:354
namespace ns_BGSGameBindings_lambda_0f6520bf_operator_call {
// src: PC_PDB_2019 0x1413c07c0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t BGSGameBindings_lambda_0f6520bf_operator_call(uint64_t self, uint8_t* apForm)
{
    uint64_t l18[2];
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint32_t t3;
    uint32_t addUninitialized;
    if (((uint64_t)apForm != (uint64_t)0)) {
        t0 = *(uint64_t*)(apForm);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x170))(apForm);
        if (((uint8_t)r1 != (uint8_t)0x0)) {
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)self);
            t3 = *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
            *(uint64_t*)(l18) = (uint64_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t2;
            addUninitialized = BSTArrayBase_AddUninitialized((uint8_t*)(t2 + (uint64_t)0x18), ((uint8_t*)l18), t3, 8);
            if (((*(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8) + ((uint64_t)addUninitialized * (uint64_t)8)) != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8) + ((uint64_t)addUninitialized * (uint64_t)8))) = (uint64_t)apForm;
                return BSContainer::Continue;
            } else {
                return BSContainer::Continue;
            }
        } else {
            return BSContainer::Continue;
        }
    } else {
        return BSContainer::Continue;
    }
}
}   // namespace ns_BGSGameBindings_lambda_0f6520bf_operator_call

// @f4 0x1413c0b80  game/script/bindings/BGSGameBindings.cpp:418
namespace ns_BGSGameBindings_lambda_81d0e461_operator_call {
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool IsCollectible();
};


struct FormCollection {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct FormCollector {
    uint32_t BGSGameBindings_lambda_81d0e461_operator_call(TESForm* form);

    FormCollection* collection;
};

// Collects forms that qualify; always continues.
uint32_t FormCollector::BGSGameBindings_lambda_81d0e461_operator_call(TESForm* apForm) {
    if (apForm && apForm->IsCollectible()) {
        FormCollection* target = collection;
        uint32_t index = target->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&target->allocator), target->allocator.capacity, sizeof(TESForm*));
        TESForm** slot = static_cast<TESForm**>(target->allocator.data) + index;
        if (slot) {
            *slot = apForm;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameBindings_lambda_81d0e461_operator_call

// @f4 0x1413c0c10  game/script/bindings/BGSGameBindings.cpp:449
namespace ns_GameScript_st_Game_FindClosestActor {
struct NiRefObject {
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long refCount;
	long DecRef()
	{
		return _InterlockedDecrement(&refCount) & 0x3ff;
	}
	void Release()
	{
		if (DecRef() == 0) {
			DeleteThis();
		}
	}
};

class Actor {
public:
	char unused[0x20];
	NiRefObject refBase;
};

template <class T>
class NiPointer {
public:
	T* ptr;
	NiPointer() : ptr(0) {}
};

class ProcessLists {
public:
	void GetClosestActorWithinRangeOfPoint(const NiPoint3& point, float range, NiPointer<Actor>& out) const;
};


extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: PC_PDB_2019 0x1413c0c10
Actor* GameScript_st_Game_FindClosestActor(void* apVM, unsigned int auiStackID, void*, float arg1, float arg2, float arg3, float arg4)
{
	NiPointer<Actor> spret;
	NiPoint3 pt = { arg1, arg2, arg3 };
	BSTSingletonSDMBase_pinstanceS_ProcessLists->GetClosestActorWithinRangeOfPoint(pt, arg4, spret);
	Actor* actor = spret.ptr;
	Actor* result = 0;
	if (actor) {
		actor->refBase.Release();
		result = actor;
	}
	return result;
}
}   // namespace ns_GameScript_st_Game_FindClosestActor

// @f4 0x1413c0ca0  game/script/bindings/BGSGameBindings.cpp:469
namespace ns_GameScript_st_Game_FindRandomActor {
// src: PC_PDB_2019 0x1413c0ca0
// GameScript::`anonymous namespace'::st_Game_FindRandomActor
// Game/Script/Bindings/BGSGameBindings.cpp

struct BSScrapArrayAllocator {
    ScrapHeap* block;
    void* data;
    uint32_t capacity;
};

struct ActorArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void ProcessLists_GetActorsWithinRangeOfPoint_BSScrapArray(void* processLists, const NiPoint3& point, float radius, ActorArray& actors);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self);
extern uint32_t BSRandom_UnsignedInt_uint(uint32_t bound);
}

inline void ReleaseItems(ActorArray& actors, uint32_t count)
{
    RefCounted** items = (RefCounted**)actors.allocator.data;
    for (uint32_t i = 0; i < count; ++i) {
        RefCounted* ref = items[i];
        if (ref) {
            RefCounted* object = (RefCounted*)((char*)ref + 0x20);
            const long previous = _InterlockedExchangeAdd(&object->refCount, -1);
            if (((previous - 1) & 0x3ff) == 0) {
                void** vtable = object->vtable;
                ((void (*)(RefCounted*))vtable[1])(object);
            }
        }
    }
}

Actor* st_Game_FindRandomActor(void* apVM, unsigned int auiStackID, void* arg0,
                               float arg1, float arg2, float arg3, float arg4)
{
    Actor* found = 0;
    ActorArray actors;
    actors.allocator.block = 0;
    actors.allocator.data = 0;
    actors.allocator.capacity = 0;
    BSTArrayBase_ctor(&actors.base);

    NiPoint3 point;
    point.x = arg1;
    point.y = arg2;
    point.z = arg3;
    ProcessLists_GetActorsWithinRangeOfPoint_BSScrapArray(BSTSingletonSDMBase_pinstanceS_ProcessLists, point, arg4, actors);

    if (actors.base.size) {
        uint32_t index = BSRandom_UnsignedInt_uint(actors.base.size);
        found = ((Actor**)actors.allocator.data)[index];
    }

    if (actors.allocator.data) {
        ReleaseItems(actors, actors.base.size);
        BSScrapArrayAllocator_Deallocate(&actors.allocator);
        actors.base.size = 0;
    }
    BSTArrayBase_dtor(&actors.base);
    return found;
}
}   // namespace ns_GameScript_st_Game_FindRandomActor

// @f4 0x1413c0dc0  game/script/bindings/BGSGameBindings.cpp:485
namespace ns_GameScript_st_Game_ShowFirstPersonGeometry {
// Minimal private layouts until the shared headers define these types.
struct BipedAnim {
  volatile long refCount;
  ~BipedAnim();
  void RemoveAllParts();
};
enum RESET_3D_FLAGS { RESET_3D_MODEL = 1 };
struct AIProcess {
  void Set3DUpdateFlag(RESET_3D_FLAGS flag);
};
struct MemoryManager {
  void Deallocate(void* mem, bool aligned);

 protected:
  static void UpdateInitState(char* mgr, unsigned int* fence);
  friend void GameScript_st_Game_ShowFirstPersonGeometry(void*, unsigned int, void*, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;  // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;   // uiinitFence

struct PlayerCharacter {
  virtual void vfunc0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void vfunc5();
  virtual void vfunc6();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void vfunc50();
  virtual void vfunc51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void vfunc76();
  virtual void vfunc77();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void vfunc112();
  virtual void vfunc113();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual void vfunc139();
  virtual void vfunc140();
  virtual void GetFullyLoaded3D();
  virtual void Is3rdPersonVisible();
  virtual void PopulateGraphProjectsToLoad();
  virtual void GetTESModel();
  virtual void GetVisualsRace();
  virtual void GetPhysicsTransform();
  virtual void GetBoundMin();
  virtual void GetBoundMax();
  virtual void GetBehaviorRootNameOverrides();
  virtual void GetBehaviorRootNameReplacement();
  virtual void GetBehaviorRootData();
  virtual void OnHeadInitialized();
  virtual void InitNonNPCAnimation();
  virtual void CheckAndFixSkinAndBoneOrder();
  virtual void ModifyAnimationUpdateData();
  virtual void ShouldSaveAnimationOnUnloading();
  virtual void ShouldSaveAnimationOnSaving();
  virtual void ShouldPerformRevert();
  virtual void UpdateAnimation();
  virtual void CollectPickNodes();
  virtual BipedAnim** GetBipedAnim(bool firstPerson);
  char unk08[0x2f8];
  AIProcess* currentProcess;
  char unk308[0xdfe - 0x308];
  unsigned char hideFirstPerson : 5;
  unsigned char firstPersonGeometryHidden : 1;
  unsigned char flagsHigh : 2;
};
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x1413c0dc0
void GameScript_st_Game_ShowFirstPersonGeometry(void* apVM, unsigned int auiStackID, void* formal, bool arg1) {
  PlayerCharacter* player = pPlayer_2;
  if (arg1) {
    player->currentProcess->Set3DUpdateFlag(RESET_3D_MODEL);
  } else {
    BipedAnim** ref = player->GetBipedAnim(true);
    BipedAnim* anim = *ref;
    if (*ref) {
      _InterlockedIncrement(&anim->refCount);
    }
    if (anim != 0) {
      anim->RemoveAllParts();
      if (_InterlockedDecrement(&anim->refCount) == 0) {
        anim->~BipedAnim();
        if (MemoryManager_Instance_uiinitFence != 2) {
          MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(anim, false);
      }
    }
  }
  pPlayer_2->firstPersonGeometryHidden = !arg1;
}
}   // namespace ns_GameScript_st_Game_ShowFirstPersonGeometry

// @f4 0x1413c0e80  game/script/bindings/BGSGameBindings.cpp:509
namespace ns_GameScript_st_Game_ShowAllMapMarkers {
struct Item;

struct Param
{
    void* value;
};

struct Manager
{
    char pad00[0x758];
    Item** data;      // 0x758
    uint32_t capacity;          // 0x760
    uint32_t pad764;
    uint32_t size;              // 0x768

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

int BGSGameBindings_lambda_94d793a7_operator_call(Param* param, Item* item);

void GameScript_st_Game_ShowAllMapMarkers(void* apVM, void* auiStackID, void* unused3)
{
    Param param;
    Manager* manager = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    Item** it = manager->begin();
    Item** last = manager->end();
    for (; it != last; ++it)
    {
        if (*it && !BGSGameBindings_lambda_94d793a7_operator_call(&param, *it))
            break;
    }
}
}   // namespace ns_GameScript_st_Game_ShowAllMapMarkers

// @f4 0x1413c10a0  game/script/bindings/BGSGameBindings.cpp:548
namespace ns_GameScript_st_Game_GetFormFromFile {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
unsigned __int64 BSFixedString_QString(unsigned __int64);
unsigned __int64 TESDataHandler_GetListFile(unsigned __int64, unsigned __int64);
unsigned char TESFile_IsCompiledFile(unsigned __int64);
void TESFile_AdjustFormIDFileIndex(unsigned __int64, void*);
#ifdef __clang__
// The script binder receives a TESForm pointer. Keep the unit's symbol
// names while preserving the entire pointer returned by the lookup.
struct TESForm;
TESForm* TESForm_GetFormByNumericID(unsigned int)
    __asm__("?TESForm_GetFormByNumericID@ns_GameScript_st_Game_GetFormFromFile@@YAII@Z");
TESForm* GameScript_st_Game_GetFormFromFile(void*, void*, void*, unsigned int, unsigned __int64)
    __asm__("?GameScript_st_Game_GetFormFromFile@ns_GameScript_st_Game_GetFormFromFile@@YAIPEAX00I_K@Z");
TESForm* GameScript_st_Game_GetFormFromFile(void*, void*, void*, unsigned int arg1, unsigned __int64 arg2)
#else
unsigned int TESForm_GetFormByNumericID(unsigned int);

unsigned int GameScript_st_Game_GetFormFromFile(void*, void*, void*, unsigned int arg1, unsigned __int64 arg2)
#endif
{
	unsigned __int64 string = BSFixedString_QString(arg2);
	unsigned __int64 listFile = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, string);
	if (listFile)
	{
	unsigned char compiledFile = TESFile_IsCompiledFile(listFile);
	if ((unsigned char)compiledFile)
	{
	TESFile_AdjustFormIDFileIndex(listFile, &arg1);
	return TESForm_GetFormByNumericID(arg1);
	}
	}
	return 0;
}
}   // namespace ns_GameScript_st_Game_GetFormFromFile

// @f4 0x1413c1110  game/script/bindings/BGSGameBindings.cpp:604
namespace ns_GameScript_st_Game_GetGameSettingFloat {
namespace BSScript {
class IVirtualMachine;
}

const char* BSFixedString_QString(const BSFixedString* self);
void GameScript_GetGameSettingValue_float(const char* name, int kind, const char* typeName, BSScript::IVirtualMachine* apVM,
                   unsigned int auiStackID, float* out);

// src: PC_PDB_2019 0x1413c1110
float GameScript_st_Game_GetGameSettingFloat(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
{
    float fretVal = 0.0f;
    GameScript_GetGameSettingValue_float(BSFixedString_QString(&arg1), 5, "float", apVM, auiStackID, &fretVal);
    return fretVal;
}
}   // namespace ns_GameScript_st_Game_GetGameSettingFloat

// @f4 0x1413c1170  game/script/bindings/BGSGameBindings.cpp:616
namespace ns_GameScript_st_Game_GetGameSettingInt {
namespace BSScript {
class IVirtualMachine;
}

extern void* BSFixedString_QString(BSFixedString const& s);
extern int GameScript_GetGameSettingValue_int(void* name, int type, void* dflt, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, int* outVal);
extern char str_int;

// src: PC_PDB_2019 0x1413c1170
int st_Game_GetGameSettingInt(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, BSFixedString const& arg1)
{
    int iretVal = 0;
    GameScript_GetGameSettingValue_int(BSFixedString_QString(arg1), 3, &str_int, apVM, auiStackID, &iretVal);
    return iretVal;
}
}   // namespace ns_GameScript_st_Game_GetGameSettingInt

// @f4 0x1413c11d0  game/script/bindings/BGSGameBindings.cpp:628
namespace ns_GameScript_st_Game_GetGameSettingString {
struct VirtualMachine;

struct BSFixedString {
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& rhs);
    const char* data;
};

const char* BSFixedString_QString(BSFixedString* text);
void GameScript_GetGameSettingValue_char(const char* text, int32_t typeCode, const char* typeName, VirtualMachine* virtualMachine, uint32_t stackId, const char** value);

// Papyrus global native: returns the value of the named game setting as a string, or an empty string.
BSFixedString GameScript_st_Game_GetGameSettingString(VirtualMachine* apVM, uint32_t auiStackID, void* staticTag, BSFixedString* arg1)
{
    const char* sretVal = "";
    GameScript_GetGameSettingValue_char(BSFixedString_QString(arg1), 6, "string", apVM, auiStackID, &sretVal);
    return BSFixedString(sretVal);
}
}   // namespace ns_GameScript_st_Game_GetGameSettingString

// @f4 0x1413c1250  game/script/bindings/BGSGameBindings.cpp:637
namespace ns_GameScript_st_Game_GetPlayer {
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* pPlayer_2;

void* GameScript_st_Game_GetPlayer()
{
    return pPlayer_2;
}
}   // namespace ns_GameScript_st_Game_GetPlayer

// @f4 0x1413c14e0  game/script/bindings/BGSGameBindings.cpp:674
namespace ns_GameScript_st_Game_GetPlayerGrabbedRef {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

struct NiRefObject {
    virtual void Slot00() {}
    virtual void Destroy() {}
    uint32_t m_uiRefCount;
};

struct TESObjectREFR {
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject counter;
};

struct SmartPtr {
    TESObjectREFR* object;
    SmartPtr() : object(nullptr) {}
};

struct PlayerCharacterStandIn {
    char field_0000[0xb5c];
    uint32_t grabbedRefHandle;
};

extern PlayerCharacterStandIn* __restrict pPlayer_2;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, SmartPtr& target);

struct VirtualMachine;

// Papyrus native: returns the reference the player is holding, with its count restored.
TESObjectREFR* GameScript_st_Game_GetPlayerGrabbedRef(VirtualMachine* apVM, unsigned int auiStackID, void* self)
{
    unsigned int handle = pPlayer_2->grabbedRefHandle;
    SmartPtr spgrab;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, spgrab);
    if (nullptr != spgrab.object) {
        NiRefObject* counter;
        counter = &spgrab.object->counter;
        uint32_t newRefCount = static_cast<uint64_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&counter->m_uiRefCount), -1)) - 1;
        if ((newRefCount & 0x3ff) == 0) {
            counter->Destroy();
        }
    }
    return spgrab.object;
}
}   // namespace ns_GameScript_st_Game_GetPlayerGrabbedRef

// @f4 0x1413c1550  game/script/bindings/BGSGameBindings.cpp:687
namespace ns_GameScript_st_Game_GetPlayersLastRiddenHorse {
struct Actor;
struct PlayerCharacter;


// Smart pointer wrapper: the resolved object pointer is the first field.  // src: reasoned
struct LastRiddenMountPtr
{
    Actor* spObject;
};

// Refcounted subobject embedded in Actor; slot 1 releases it.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    NiRefObject handleRefObject;  // src: PDB 1.10.155
};

extern "C" {
extern PlayerCharacter* pPlayer_2;  // the player  // src: PDB 1.10.155
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, LastRiddenMountPtr* result);  // GetSmartPointer
}

// PlayerCharacter vtable: the mount query sits at slot 285 (0x8e8).  // src: reasoned
struct PlayerCharacter
{
    virtual void vtblSlot000() = 0;
    virtual void vtblSlot001() = 0;
    virtual void vtblSlot002() = 0;
    virtual void vtblSlot003() = 0;
    virtual void vtblSlot004() = 0;
    virtual void vtblSlot005() = 0;
    virtual void vtblSlot006() = 0;
    virtual void vtblSlot007() = 0;
    virtual void vtblSlot008() = 0;
    virtual void vtblSlot009() = 0;
    virtual void vtblSlot010() = 0;
    virtual void vtblSlot011() = 0;
    virtual void vtblSlot012() = 0;
    virtual void vtblSlot013() = 0;
    virtual void vtblSlot014() = 0;
    virtual void vtblSlot015() = 0;
    virtual void vtblSlot016() = 0;
    virtual void vtblSlot017() = 0;
    virtual void vtblSlot018() = 0;
    virtual void vtblSlot019() = 0;
    virtual void vtblSlot020() = 0;
    virtual void vtblSlot021() = 0;
    virtual void vtblSlot022() = 0;
    virtual void vtblSlot023() = 0;
    virtual void vtblSlot024() = 0;
    virtual void vtblSlot025() = 0;
    virtual void vtblSlot026() = 0;
    virtual void vtblSlot027() = 0;
    virtual void vtblSlot028() = 0;
    virtual void vtblSlot029() = 0;
    virtual void vtblSlot030() = 0;
    virtual void vtblSlot031() = 0;
    virtual void vtblSlot032() = 0;
    virtual void vtblSlot033() = 0;
    virtual void vtblSlot034() = 0;
    virtual void vtblSlot035() = 0;
    virtual void vtblSlot036() = 0;
    virtual void vtblSlot037() = 0;
    virtual void vtblSlot038() = 0;
    virtual void vtblSlot039() = 0;
    virtual void vtblSlot040() = 0;
    virtual void vtblSlot041() = 0;
    virtual void vtblSlot042() = 0;
    virtual void vtblSlot043() = 0;
    virtual void vtblSlot044() = 0;
    virtual void vtblSlot045() = 0;
    virtual void vtblSlot046() = 0;
    virtual void vtblSlot047() = 0;
    virtual void vtblSlot048() = 0;
    virtual void vtblSlot049() = 0;
    virtual void vtblSlot050() = 0;
    virtual void vtblSlot051() = 0;
    virtual void vtblSlot052() = 0;
    virtual void vtblSlot053() = 0;
    virtual void vtblSlot054() = 0;
    virtual void vtblSlot055() = 0;
    virtual void vtblSlot056() = 0;
    virtual void vtblSlot057() = 0;
    virtual void vtblSlot058() = 0;
    virtual void vtblSlot059() = 0;
    virtual void vtblSlot060() = 0;
    virtual void vtblSlot061() = 0;
    virtual void vtblSlot062() = 0;
    virtual void vtblSlot063() = 0;
    virtual void vtblSlot064() = 0;
    virtual void vtblSlot065() = 0;
    virtual void vtblSlot066() = 0;
    virtual void vtblSlot067() = 0;
    virtual void vtblSlot068() = 0;
    virtual void vtblSlot069() = 0;
    virtual void vtblSlot070() = 0;
    virtual void vtblSlot071() = 0;
    virtual void vtblSlot072() = 0;
    virtual void vtblSlot073() = 0;
    virtual void vtblSlot074() = 0;
    virtual void vtblSlot075() = 0;
    virtual void vtblSlot076() = 0;
    virtual void vtblSlot077() = 0;
    virtual void vtblSlot078() = 0;
    virtual void vtblSlot079() = 0;
    virtual void vtblSlot080() = 0;
    virtual void vtblSlot081() = 0;
    virtual void vtblSlot082() = 0;
    virtual void vtblSlot083() = 0;
    virtual void vtblSlot084() = 0;
    virtual void vtblSlot085() = 0;
    virtual void vtblSlot086() = 0;
    virtual void vtblSlot087() = 0;
    virtual void vtblSlot088() = 0;
    virtual void vtblSlot089() = 0;
    virtual void vtblSlot090() = 0;
    virtual void vtblSlot091() = 0;
    virtual void vtblSlot092() = 0;
    virtual void vtblSlot093() = 0;
    virtual void vtblSlot094() = 0;
    virtual void vtblSlot095() = 0;
    virtual void vtblSlot096() = 0;
    virtual void vtblSlot097() = 0;
    virtual void vtblSlot098() = 0;
    virtual void vtblSlot099() = 0;
    virtual void vtblSlot100() = 0;
    virtual void vtblSlot101() = 0;
    virtual void vtblSlot102() = 0;
    virtual void vtblSlot103() = 0;
    virtual void vtblSlot104() = 0;
    virtual void vtblSlot105() = 0;
    virtual void vtblSlot106() = 0;
    virtual void vtblSlot107() = 0;
    virtual void vtblSlot108() = 0;
    virtual void vtblSlot109() = 0;
    virtual void vtblSlot110() = 0;
    virtual void vtblSlot111() = 0;
    virtual void vtblSlot112() = 0;
    virtual void vtblSlot113() = 0;
    virtual void vtblSlot114() = 0;
    virtual void vtblSlot115() = 0;
    virtual void vtblSlot116() = 0;
    virtual void vtblSlot117() = 0;
    virtual void vtblSlot118() = 0;
    virtual void vtblSlot119() = 0;
    virtual void vtblSlot120() = 0;
    virtual void vtblSlot121() = 0;
    virtual void vtblSlot122() = 0;
    virtual void vtblSlot123() = 0;
    virtual void vtblSlot124() = 0;
    virtual void vtblSlot125() = 0;
    virtual void vtblSlot126() = 0;
    virtual void vtblSlot127() = 0;
    virtual void vtblSlot128() = 0;
    virtual void vtblSlot129() = 0;
    virtual void vtblSlot130() = 0;
    virtual void vtblSlot131() = 0;
    virtual void vtblSlot132() = 0;
    virtual void vtblSlot133() = 0;
    virtual void vtblSlot134() = 0;
    virtual void vtblSlot135() = 0;
    virtual void vtblSlot136() = 0;
    virtual void vtblSlot137() = 0;
    virtual void vtblSlot138() = 0;
    virtual void vtblSlot139() = 0;
    virtual void vtblSlot140() = 0;
    virtual void vtblSlot141() = 0;
    virtual void vtblSlot142() = 0;
    virtual void vtblSlot143() = 0;
    virtual void vtblSlot144() = 0;
    virtual void vtblSlot145() = 0;
    virtual void vtblSlot146() = 0;
    virtual void vtblSlot147() = 0;
    virtual void vtblSlot148() = 0;
    virtual void vtblSlot149() = 0;
    virtual void vtblSlot150() = 0;
    virtual void vtblSlot151() = 0;
    virtual void vtblSlot152() = 0;
    virtual void vtblSlot153() = 0;
    virtual void vtblSlot154() = 0;
    virtual void vtblSlot155() = 0;
    virtual void vtblSlot156() = 0;
    virtual void vtblSlot157() = 0;
    virtual void vtblSlot158() = 0;
    virtual void vtblSlot159() = 0;
    virtual void vtblSlot160() = 0;
    virtual void vtblSlot161() = 0;
    virtual void vtblSlot162() = 0;
    virtual void vtblSlot163() = 0;
    virtual void vtblSlot164() = 0;
    virtual void vtblSlot165() = 0;
    virtual void vtblSlot166() = 0;
    virtual void vtblSlot167() = 0;
    virtual void vtblSlot168() = 0;
    virtual void vtblSlot169() = 0;
    virtual void vtblSlot170() = 0;
    virtual void vtblSlot171() = 0;
    virtual void vtblSlot172() = 0;
    virtual void vtblSlot173() = 0;
    virtual void vtblSlot174() = 0;
    virtual void vtblSlot175() = 0;
    virtual void vtblSlot176() = 0;
    virtual void vtblSlot177() = 0;
    virtual void vtblSlot178() = 0;
    virtual void vtblSlot179() = 0;
    virtual void vtblSlot180() = 0;
    virtual void vtblSlot181() = 0;
    virtual void vtblSlot182() = 0;
    virtual void vtblSlot183() = 0;
    virtual void vtblSlot184() = 0;
    virtual void vtblSlot185() = 0;
    virtual void vtblSlot186() = 0;
    virtual void vtblSlot187() = 0;
    virtual void vtblSlot188() = 0;
    virtual void vtblSlot189() = 0;
    virtual void vtblSlot190() = 0;
    virtual void vtblSlot191() = 0;
    virtual void vtblSlot192() = 0;
    virtual void vtblSlot193() = 0;
    virtual void vtblSlot194() = 0;
    virtual void vtblSlot195() = 0;
    virtual void vtblSlot196() = 0;
    virtual void vtblSlot197() = 0;
    virtual void vtblSlot198() = 0;
    virtual void vtblSlot199() = 0;
    virtual void vtblSlot200() = 0;
    virtual void vtblSlot201() = 0;
    virtual void vtblSlot202() = 0;
    virtual void vtblSlot203() = 0;
    virtual void vtblSlot204() = 0;
    virtual void vtblSlot205() = 0;
    virtual void vtblSlot206() = 0;
    virtual void vtblSlot207() = 0;
    virtual void vtblSlot208() = 0;
    virtual void vtblSlot209() = 0;
    virtual void vtblSlot210() = 0;
    virtual void vtblSlot211() = 0;
    virtual void vtblSlot212() = 0;
    virtual void vtblSlot213() = 0;
    virtual void vtblSlot214() = 0;
    virtual void vtblSlot215() = 0;
    virtual void vtblSlot216() = 0;
    virtual void vtblSlot217() = 0;
    virtual void vtblSlot218() = 0;
    virtual void vtblSlot219() = 0;
    virtual void vtblSlot220() = 0;
    virtual void vtblSlot221() = 0;
    virtual void vtblSlot222() = 0;
    virtual void vtblSlot223() = 0;
    virtual void vtblSlot224() = 0;
    virtual void vtblSlot225() = 0;
    virtual void vtblSlot226() = 0;
    virtual void vtblSlot227() = 0;
    virtual void vtblSlot228() = 0;
    virtual void vtblSlot229() = 0;
    virtual void vtblSlot230() = 0;
    virtual void vtblSlot231() = 0;
    virtual void vtblSlot232() = 0;
    virtual void vtblSlot233() = 0;
    virtual void vtblSlot234() = 0;
    virtual void vtblSlot235() = 0;
    virtual void vtblSlot236() = 0;
    virtual void vtblSlot237() = 0;
    virtual void vtblSlot238() = 0;
    virtual void vtblSlot239() = 0;
    virtual void vtblSlot240() = 0;
    virtual void vtblSlot241() = 0;
    virtual void vtblSlot242() = 0;
    virtual void vtblSlot243() = 0;
    virtual void vtblSlot244() = 0;
    virtual void vtblSlot245() = 0;
    virtual void vtblSlot246() = 0;
    virtual void vtblSlot247() = 0;
    virtual void vtblSlot248() = 0;
    virtual void vtblSlot249() = 0;
    virtual void vtblSlot250() = 0;
    virtual void vtblSlot251() = 0;
    virtual void vtblSlot252() = 0;
    virtual void vtblSlot253() = 0;
    virtual void vtblSlot254() = 0;
    virtual void vtblSlot255() = 0;
    virtual void vtblSlot256() = 0;
    virtual void vtblSlot257() = 0;
    virtual void vtblSlot258() = 0;
    virtual void vtblSlot259() = 0;
    virtual void vtblSlot260() = 0;
    virtual void vtblSlot261() = 0;
    virtual void vtblSlot262() = 0;
    virtual void vtblSlot263() = 0;
    virtual void vtblSlot264() = 0;
    virtual void vtblSlot265() = 0;
    virtual void vtblSlot266() = 0;
    virtual void vtblSlot267() = 0;
    virtual void vtblSlot268() = 0;
    virtual void vtblSlot269() = 0;
    virtual void vtblSlot270() = 0;
    virtual void vtblSlot271() = 0;
    virtual void vtblSlot272() = 0;
    virtual void vtblSlot273() = 0;
    virtual void vtblSlot274() = 0;
    virtual void vtblSlot275() = 0;
    virtual void vtblSlot276() = 0;
    virtual void vtblSlot277() = 0;
    virtual void vtblSlot278() = 0;
    virtual void vtblSlot279() = 0;
    virtual void vtblSlot280() = 0;
    virtual void vtblSlot281() = 0;
    virtual void vtblSlot282() = 0;
    virtual void vtblSlot283() = 0;
    virtual void vtblSlot284() = 0;
    virtual ActorHandle* QLastRiddenMount(char& aOut, void* aFormal) = 0;  // src: PDB 1.10.155
};

Actor* GameScript_st_Game_GetPlayersLastRiddenHorse(void* apVM, unsigned int auiStackID, void* aFormal)
{
    char mountQueryResult;
    ActorHandle* handle = pPlayer_2->QLastRiddenMount(mountQueryResult, aFormal);

    LastRiddenMountPtr spmount;
    spmount.spObject = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &spmount);

    Actor* result = spmount.spObject;
    if (result != nullptr)
    {
        NiRefObject* ref = &result->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
        result = spmount.spObject;
    }
    return result;
}
}   // namespace ns_GameScript_st_Game_GetPlayersLastRiddenHorse

// @f4 0x1413c15c0  game/script/bindings/BGSGameBindings.cpp:699
namespace ns_GameScript_st_Game_GetRealHoursPassed {
extern int64_t pPlayer_2;
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

float GameScript_st_Game_GetRealHoursPassed(void)
{
    int64_t v1;
    uint64_t UVar2;
    float v3;

    v1 = pPlayer_2;
    if ((*(uint8_t *)(pPlayer_2 + 0xe02) & 0x20) == 0) {
        UVar2 = GetTickCount64();
        *(int64_t *)(v1 + 0xc10) = *(int64_t *)(v1 + 0xc10) + (UVar2 - *(int64_t *)(v1 + 0xc08));
        if ((*(uint8_t *)(v1 + 0xe02) & 0x20) == 0) {
            UVar2 = GetTickCount64();
            *(uint64_t *)(v1 + 0xc08) = UVar2;
        }
    }
    v3 = (float)*(int64_t *)(v1 + 0xc10);
    if (*(int64_t *)(v1 + 0xc10) < 0) {
        v3 = v3 + 1.8446744e+19f;
    }
    return v3 * 0.001f * 0.016666668f * 0.016666668f;
}
}   // namespace ns_GameScript_st_Game_GetRealHoursPassed

// @f4 0x1413c1640  game/script/bindings/BGSGameBindings.cpp:711
float GamePlayFormulas_GetRequiredExperiencePoints(int index);

int64_t GameScript_st_Game_GetXPForLevel(int32_t unk0, int32_t unk1, int32_t unk2, int32_t index)
{
    if (index != 0)
        return (int64_t)GamePlayFormulas_GetRequiredExperiencePoints(index);
    return 0;
}

// @f4 0x1413c1670  game/script/bindings/BGSGameBindings.cpp:726
namespace ns_GameScript_st_Game_IncrementSkill {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct ActorValueInfo {
    unsigned char field_00[0x170];
    int eAVType;
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
void GameScript_LogFormError_TESForm(ActorValueInfo* form, const char* message, IVirtualMachine* vm, unsigned int stackId, int severity);
void PlayerCharacter_IncrementSkill(void* player, ActorValueInfo* skill, int count);
extern void* pPlayer_2;
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

// Papyrus native: increments a skill on the player by aiCount.
void GameScript_st_Game_IncrementSkill(IVirtualMachine* apVM, unsigned int auiStackID, void* unused, ActorValueInfo* arg1, int arg2)
{
    if (arg1 == 0) {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = "Cannot increment a None skill";
        BSFixedString_ctor(&errorMessage.name);
        apVM->LogError(&errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
        return;
    }
    if (arg1->eAVType != 2) {
        return GameScript_LogFormError_TESForm(arg1, "is not a skill", apVM, auiStackID, 2);
    }
    return PlayerCharacter_IncrementSkill(pPlayer_2, arg1, arg2);
}
}   // namespace ns_GameScript_st_Game_IncrementSkill

// @f4 0x1413c1750  game/script/bindings/BGSGameBindings.cpp:741
namespace ns_GameScript_st_Game_IncrementStat {
// src: PC_PDB_2019 0x1413c1750

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* a_string) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();
    bool operator==(const BSFixedString& a_rhs) const { return data == a_rhs.data; }

    void* data;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

}  // namespace Internal

namespace ErrorLogger {
enum Severity {
    kInfo,
    kWarning,
    kError,
    kFatal
};
}  // namespace ErrorLogger

class IVirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void ReportError(const ICachedErrorMessage& message, unsigned int stackId, ErrorLogger::Severity severity);
};

}  // namespace BSScript

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

namespace MiscStatManager {
bool QueryStat(const BSFixedString& a_name, int& a_value);
int ModVal(const BSFixedString& a_name, int a_amount, bool a_flag);
}

namespace GameScript {
namespace {
void st_Game_IncrementStat(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1, int arg2) throw()
{
    bool denied = arg1 == BSFixedString("Game Difficulty") || arg1 == BSFixedString("Survival Denied");
    if (denied) {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Nope.");
        apVM->ReportError(error, auiStackID, BSScript::ErrorLogger::kError);
    }
    int iunused;
    if (!MiscStatManager::QueryStat(arg1, iunused)) {
        char smessageBuffer[256];
        FormatTextBuffer(smessageBuffer, 0x100, "Misc stat \"%s\" is not a stat.", arg1.QString());
        BSScript::Internal::CachedErrorMessageImpl<char*> error(smessageBuffer);
        apVM->ReportError(error, auiStackID, BSScript::ErrorLogger::kError);
    } else {
        MiscStatManager::ModVal(arg1, arg2, true);
    }
}
}
}
}   // namespace ns_GameScript_st_Game_IncrementStat

// @f4 0x1413c1900  game/script/bindings/BGSGameBindings.cpp:765
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsActivateControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsActivateControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->OtherEventEnabled(2);
}
}   // namespace ns_GameScript_st_Game_IsActivateControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1920  game/script/bindings/BGSGameBindings.cpp:776
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsVATSControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsVATSControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->OtherEventEnabled(0x10);
}
}   // namespace ns_GameScript_st_Game_IsVATSControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1940  game/script/bindings/BGSGameBindings.cpp:787
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
void PlayerControls_QAllowChangePOV(void*);

void GameScript_st_Game_IsCamSwitchControlsEnabled()
{
    PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls);
}

// @f4 0x1413c1960  game/script/bindings/BGSGameBindings.cpp:798
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsFastTravelControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsFastTravelControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->OtherEventEnabled(4);
}
}   // namespace ns_GameScript_st_Game_IsFastTravelControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1980  game/script/bindings/BGSGameBindings.cpp:809
namespace ns_GameScript_st_Game_IsFastTravelEnabled {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

bool PlayerCharacter_CanFastTravel(char*, uint32_t, void*);
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_st_Game_IsFastTravelEnabled(char* apVM, uint32_t auiStackID)
{
    struct Local20 {
        char* f0;
        uint32_t f8;
    };
    Local20 failureMessage;
    char* value1 = pPlayer_2;
    uint32_t value2 = auiStackID | 0xffffffff;
    failureMessage.f0 = 0;
    failureMessage.f8 = 0;
    bool result3 = PlayerCharacter_CanFastTravel(value1, value2, &failureMessage);
    char* value4 = failureMessage.f0;
    if (value4 != 0) {
        int value5 = MemoryManager_Instance_uiinitFence;
        if (value5 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value4, false);
    }
    return result3;
}
}   // namespace ns_GameScript_st_Game_IsFastTravelEnabled

// @f4 0x1413c1a00  game/script/bindings/BGSGameBindings.cpp:821
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsFavoritesControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsFavoritesControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->OtherEventEnabled(0x20);
}
}   // namespace ns_GameScript_st_Game_IsFavoritesControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a20  game/script/bindings/BGSGameBindings.cpp:832
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsFightingControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsFightingControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->UserEventEnabled(0x40);
}
}   // namespace ns_GameScript_st_Game_IsFightingControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a40  game/script/bindings/BGSGameBindings.cpp:843
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsJournalControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsJournalControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->OtherEventEnabled(1);
}
}   // namespace ns_GameScript_st_Game_IsJournalControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a60  game/script/bindings/BGSGameBindings.cpp:854
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsJumpingControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsJumpingControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->UserEventEnabled(0x400);
}
}   // namespace ns_GameScript_st_Game_IsJumpingControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a80  game/script/bindings/BGSGameBindings.cpp:865
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsLookingControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsLookingControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->UserEventEnabled(2);
}
}   // namespace ns_GameScript_st_Game_IsLookingControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1aa0  game/script/bindings/BGSGameBindings.cpp:876
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsMenuControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsMenuControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->UserEventEnabled(0x100);
}
}   // namespace ns_GameScript_st_Game_IsMenuControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1ac0  game/script/bindings/BGSGameBindings.cpp:887
namespace ns_GameScript_st_Game_IsMovementControlsEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

uint8_t BSInputEnableManager_UserEventEnabled(void*, uint32_t);

bool GameScript_st_Game_IsMovementControlsEnabled()
{
    if (BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 1) != 0) {
        if (BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 1024) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_st_Game_IsMovementControlsEnabled

// @f4 0x1413c1b10  game/script/bindings/BGSGameBindings.cpp:899
namespace ns_GameScript_st_Game_IsPluginInstalled {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void* TESDataHandler_GetListFile(void*, void*);
uint8_t TESFile_IsCompiledFile(void*);
void* BSFixedString_QString(void*);

bool GameScript_st_Game_IsPluginInstalled(void*, void*, void*, void* arg1)
{
    void* result = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, BSFixedString_QString(arg1));
    if (result != 0) {
        if (TESFile_IsCompiledFile(result) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_st_Game_IsPluginInstalled

// @f4 0x1413c1b50  game/script/bindings/BGSGameBindings.cpp:911
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace ns_GameScript_st_Game_IsSneakingControlsEnabled {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
#endif
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool GameScript_st_Game_IsSneakingControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)->UserEventEnabled(0x80);
}
}   // namespace ns_GameScript_st_Game_IsSneakingControlsEnabled
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1b70  game/script/bindings/BGSGameBindings.cpp:922
void TaskQueueInterface_QueuePlayerPassTime(void*, unsigned, unsigned);
extern void* TaskQueueInterface_pInstance;

void GameScript_st_Game_PassTime(void*, void*, void*, unsigned value)
{
    TaskQueueInterface_QueuePlayerPassTime(TaskQueueInterface_pInstance, value, 0);
}

// @f4 0x1413c1c80  game/script/bindings/BGSGameBindings.cpp:965
namespace ns_GameScript_st_Game_QueryStat {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageBufferImpl : CachedErrorMessageBase {
    char* message;
    BSFixedString name;
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;

bool MiscStatManager_QueryStat(const BSFixedString* name, int* value);
const char* BSFixedString_QString(const BSFixedString* name);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus global native: returns the value of a named misc stat; an unknown name reports an error and returns 0.
int GameScript_st_Game_QueryStat(IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString* arg1)
{
    int iunused;
    if (!MiscStatManager_QueryStat(arg1, &iunused)) {
        char smessageBuffer[0x100];
        FormatTextBuffer(smessageBuffer, sizeof(smessageBuffer), "Misc stat \"%s\" is not a stat.", BSFixedString_QString(arg1));
        CachedErrorMessageBufferImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
        errorMessage.message = smessageBuffer;
        BSFixedString_ctor(&errorMessage.name);
        apVM->LogError(&errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
        return 0;
    }
    return iunused;
}
}   // namespace ns_GameScript_st_Game_QueryStat

// @f4 0x1413c1d50  game/script/bindings/BGSGameBindings.cpp:983
namespace ns_GameScript_st_Game_QuitToMainMenu {
struct Result1;

struct Result1
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* GameScript_FadeThenMainMenuCallback_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void SendUIMessage_StartLoadingScreenFade(unsigned char, float, Result1*, float);

void GameScript_st_Game_QuitToMainMenu()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = GameScript_FadeThenMainMenuCallback_vftable;
	}
	SendUIMessage_StartLoadingScreenFade(1, 1.0f, r1, 0.0f);
}
}   // namespace ns_GameScript_st_Game_QuitToMainMenu

// @f4 0x1413c1dc0  game/script/bindings/BGSGameBindings.cpp:994
#pragma push_macro("F4_QUEUE_MANAGER_DECL")
namespace ns_GameScript_st_Game_RequestAutosave {
#ifndef F4_QUEUE_MANAGER_DECL
#define F4_QUEUE_MANAGER_DECL
class Manager { public: void QueueTask(unsigned); };
#endif
extern void* pSaveLoadManager;

void GameScript_st_Game_RequestAutosave()
{
    static_cast<Manager*>(pSaveLoadManager)->QueueTask(BGSSaveLoadManager::QUEUED_AUTO_SAVE);
}
}   // namespace ns_GameScript_st_Game_RequestAutosave
#pragma pop_macro("F4_QUEUE_MANAGER_DECL")

// @f4 0x1413c1de0  game/script/bindings/BGSGameBindings.cpp:1005
namespace ns_GameScript_st_Game_RequestModel {
class NiNode;


namespace BSResource
{
    // Result of a resource database request. // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        RC_OK = 0
    };

    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class EntryT>
    class EntryQueue
    {
    public:
        void Push(EntryT* apEntry);  // 0x14000e6f0 for the model database

        BSSpinLock Lock;
        EntryT* pHead;
        EntryT* pTail;
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);  // 0x141b6e100
    };

    // A ring of entry queues. New work goes to the queue before the current one,
    // so the background thread reaches it one full pass later.
    template <class EntryT, unsigned int N>
    class EntryQueueRing
    {
    public:
        void Push(EntryT* apEntry)
        {
            unsigned __int64 uiQueue = uiCurrentQueue + (N - 1);
            uiQueue &= N - 1;
            Queues[uiQueue].Push(apEntry);
        }

        EntryQueue<EntryT> Queues[N];
        volatile unsigned int uiCurrentQueue;
    };

    // A resource database. // src: PC_PDB_2019
    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        char Unknown[0x88700];
        EntryQueueRing<EntryType, 512> ReleaseQueue;
    };

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;
    };
}

namespace BSModelDB
{
    // src: PC_PDB_2019 (BSModelDB::DBTraits)
    struct DBTraits
    {
        typedef NiPointer<NiNode> DataType;

        // Arguments of a model request. // src: PC_PDB_2019 (BSModelDB::DBTraits::ArgsType)
        struct ArgsType
        {
            unsigned int eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };

    typedef BSResource::EntryDB<DBTraits> DB;
    typedef BSResource::RHandleType<DB::EntryType, DB> Handle;

    // src: PC_PDB_2019 0x141c8de20
    BSResource::ErrorCode Request(const char* apFilename, Handle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

// BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS
extern "C" BSModelDB::DB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSScript
{
    class IVirtualMachine;
}

namespace GameScript
{
    namespace
    {
        // Game.RequestModel(string): asks the model database to start loading a model,
        // then lets go of the handle at once.
        // src: PC_PDB_2019 0x1413c1de0
        void st_Game_RequestModel(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
        {
            BSModelDB::Handle handle;
            handle.pEntry = nullptr;

            BSModelDB::DBTraits::ArgsType args;
            args.eLODFadeMult = LOD_MULT_NONE;
            args.uiLoadLevel = 0;
            args.bPrepareAfterLoad = true;
            args.bFaceGenModel = false;
            args.bUseErrorMarker = true;
            args.bPerformProcess = true;
            args.bCreateFadeNode = false;
            args.bLoadTextures = true;

            BSModelDB::Request(arg1.QString(), handle, args, 1);

            // The handle going out of scope: give the entry back to the database.
            BSModelDB::DB::EntryType* pEntry = handle.pEntry;
            if (pEntry)
            {
                BSModelDB::DB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                {
                    pDB->ReleaseQueue.Push(pEntry);
                }
            }

            (void)apVM;
            (void)auiStackID;
        }
    }
}
}   // namespace ns_GameScript_st_Game_RequestModel

// @f4 0x1413c1e80  game/script/bindings/BGSGameBindings.cpp:1017
#pragma push_macro("F4_QUEUE_MANAGER_DECL")
namespace ns_GameScript_st_Game_RequestSave {
#ifndef F4_QUEUE_MANAGER_DECL
#define F4_QUEUE_MANAGER_DECL
class Manager { public: void QueueTask(unsigned); };
#endif
extern void* pSaveLoadManager;

void GameScript_st_Game_RequestSave()
{
    static_cast<Manager*>(pSaveLoadManager)->QueueTask(BGSSaveLoadManager::QUEUED_FORCE_SAVE);
}
}   // namespace ns_GameScript_st_Game_RequestSave
#pragma pop_macro("F4_QUEUE_MANAGER_DECL")

// @f4 0x1413c1ea0  game/script/bindings/BGSGameBindings.cpp:1029
namespace ns_GameScript_st_Game_RewardPlayerXP {
namespace BSScript { class IVirtualMachine; }


class PlayerCharacter : public Actor
{
};
extern NiPointer<PlayerCharacter> pPlayer;

namespace GameScript {

// src: STRING "RewardPlayerXP" (native function of the script class Game)
void st_Game_RewardPlayerXP(BSScript::IVirtualMachine*, unsigned int, void*, unsigned int arg1, bool arg2)
{
    pPlayer->RewardExperience(static_cast<float>(arg1), arg2, 0, 0);
}

}
}   // namespace ns_GameScript_st_Game_RewardPlayerXP

// @f4 0x1413c1ed0  game/script/bindings/BGSGameBindings.cpp:1042
namespace ns_GameScript_st_Game_ShakeCamera {
struct NiPoint3
{
    float x;
    float y;
    float z;

    void Set(float newX, float newY, float newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct SceneReference
{
    unsigned char referenceState[0xd0];
    NiPoint3 position;
};

extern SceneReference* pPlayer_2;
void ShakeCamera(float intensity, const NiPoint3& position, float duration, float rangeScale);

void GameScript_st_Game_ShakeCamera(void*, void*, uint32_t, const SceneReference* arg1,
                  float arg2, float arg3)
{
    const float fullIntensity = 1.0f;
    float strength = arg2;
    if (strength > 0.0f)
    {
        if (strength > fullIntensity)
            strength = fullIntensity;
    }
    else
        strength = 0.0f;

    NiPoint3 kshakePos;
    if (arg1)
    {
        kshakePos.Set(arg1->position.x, arg1->position.y, arg1->position.z);
    }
    else
    {
        const SceneReference* fallback = pPlayer_2;
        kshakePos.x = fallback->position.x;
        kshakePos.y = fallback->position.y;
        kshakePos.z = fallback->position.z;
    }
    ShakeCamera(strength, kshakePos, arg3, 1.0f);
}
}   // namespace ns_GameScript_st_Game_ShakeCamera

// @f4 0x1413c1f80  game/script/bindings/BGSGameBindings.cpp:1067
namespace ns_GameScript_st_Game_ShakeController {
// src: PC_PDB_2019 0x1413c1f80

namespace BSScript
{
	class IVirtualMachine;
}

namespace Rumble
{
	enum RUMBLE_TYPE
	{
		RUMBLE_LARGE = 0,
		RUMBLE_SMALL = 1
	};

	void AddDiscreteRumble(RUMBLE_TYPE aeType, float afIntensity, float afDuration);
}

template <class T>
inline T Clamp(T arValue, T arMin, T arMax)
{
	T result = arMax;
	if (arValue > arMin)
	{
		if (arValue > arMax)
			return result;
	}
	else
	{
		arValue = arMin;
	}
	return arValue;
}

void GameScript_st_Game_ShakeController(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apSelf, float arg1, float arg2, float arg3)
{
	arg1 = Clamp(arg1, 0.0f, 1.0f);
	arg2 = Clamp(arg2, 0.0f, 1.0f);
	Rumble::AddDiscreteRumble(Rumble::RUMBLE_SMALL, arg1, arg3);
	Rumble::AddDiscreteRumble(Rumble::RUMBLE_LARGE, arg2, arg3);
}
}   // namespace ns_GameScript_st_Game_ShakeController

// @f4 0x1413c1ff0  game/script/bindings/BGSGameBindings.cpp:1084
namespace ns_GameScript_st_Game_SetSittingRotation {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern float DEG_TO_RAD_BGSGameBindings;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
void PlayerCamera_SetSittingRotation(void*, float);

void GameScript_st_Game_SetSittingRotation(void* apVM, void* auiStackID, void* apArg3, float arg1)
{
    PlayerCamera_SetSittingRotation(BSTSingletonSDMBase_pinstanceS_PlayerCamera, DEG_TO_RAD_BGSGameBindings * arg1);
}
}   // namespace ns_GameScript_st_Game_SetSittingRotation

// @f4 0x1413c2010  game/script/bindings/BGSGameBindings.cpp:1096
namespace ns_GameScript_st_Game_PlayEventCamera {
struct ErrorMessage
{
    void* vtable;
    const char* text;
};

struct TargetVtable
{
    void* unk00[60];
    void (*unk1e0)(void*, ErrorMessage*, uint32_t, uint32_t);
};

struct FixedString
{
    void* data;
    uint64_t unk08;
};

struct MessageTarget
{
    TargetVtable* vtable;
};

extern "C" {
extern void* BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern const char str_Missing_CameraShot_for_PlayEventCamera[];
extern const char str_Missing_attach_reference_for_PlayEventCa[];
void PlayerCamera_PlayDialogueCameraEventCam(void* global, void* cameraShot, void* attach, void* attach2);
}

void BSScript_ICachedErrorMessage_ctor(void*, int, void*, void*);
void BSScript_ICachedErrorMessage_dtor(void*);
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);

static inline void ReportMissing(MessageTarget* target, uint32_t code, const char* text)
{
    ErrorMessage message;
    reinterpret_cast<void (*)(ErrorMessage*)>(&BSScript_ICachedErrorMessage_ctor)(&message);
    FixedString fixedText;
    message.text = text;
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(&fixedText);
    target->vtable->unk1e0(target, &message, code, 2);
    BSFixedString_dtor(&fixedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}

void GameScript_st_Game_PlayEventCamera(MessageTarget* apVM, uint32_t auiStackID, void* unused, void* arg1, void* arg2)
{
    if (arg1 != 0)
    {
        if (arg2 != 0)
        {
            PlayerCamera_PlayDialogueCameraEventCam(BSTSingletonSDMBase_pinstanceS_PlayerCamera, arg1, arg2, arg2);
            return;
        }
    }
    else
    {
        ReportMissing(apVM, auiStackID, str_Missing_CameraShot_for_PlayEventCamera);
        if (arg2 != 0)
            return;
    }
    ReportMissing(apVM, auiStackID, str_Missing_attach_reference_for_PlayEventCa);
}
}   // namespace ns_GameScript_st_Game_PlayEventCamera

// @f4 0x1413c2130  game/script/bindings/BGSGameBindings.cpp:1117
namespace ns_GameScript_st_Game_Warning {
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

void GameVM_LogMessage(void*, void*, uint32_t);
void* BSFixedString_QString(void*);

void GameScript_st_Game_Warning(void*, void*, void*, void* arg1)
{
    GameVM_LogMessage(BSTSingletonSDMBase_pinstanceS_GameVM, BSFixedString_QString(arg1), 1);
}
}   // namespace ns_GameScript_st_Game_Warning

// @f4 0x1413c2160  game/script/bindings/BGSGameBindings.cpp:1135
namespace ns_GameScript_st_Game_GetAggressionAV {
struct Ret {
    char m_pad_0x0[0x10];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* GameScript_st_Game_GetAggressionAV() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x10); }
}   // namespace ns_GameScript_st_Game_GetAggressionAV

// @f4 0x1413c2180  game/script/bindings/BGSGameBindings.cpp:1141
namespace ns_GameScript_st_Game_GetConfidenceAV {
// GameScript_st_Game_GetConfidenceAV: the pointer at +0x98 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    void*    value;  // 98
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* GameScript_st_Game_GetConfidenceAV()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_GameScript_st_Game_GetConfidenceAV

// @f4 0x1413c21a0  game/script/bindings/BGSGameBindings.cpp:1147
namespace ns_GameScript_st_Game_GetSuspiciousAV {
// GameScript_st_Game_GetSuspiciousAV: the pointer at +0x250 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    void*    value;  // 250
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* GameScript_st_Game_GetSuspiciousAV()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_GameScript_st_Game_GetSuspiciousAV

// @f4 0x1413c21c0  game/script/bindings/BGSGameBindings.cpp:1153
namespace ns_GameScript_st_Game_GetHealthAV {
// GameScript_st_Game_GetHealthAV: the pointer at +0xD8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    void*    value;  // D8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* GameScript_st_Game_GetHealthAV()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_GameScript_st_Game_GetHealthAV

// @f4 0x1413c21e0  game/script/bindings/BGSGameBindings.cpp:1159
namespace ns_GameScript_st_Game_GetStrengthAV {
// GameScript_st_Game_GetStrengthAV: the pointer at +0x248 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    void*    value;  // 248
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* GameScript_st_Game_GetStrengthAV()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_GameScript_st_Game_GetStrengthAV

// @f4 0x1413c2200  game/script/bindings/BGSGameBindings.cpp:1165
namespace ns_GameScript_st_Game_GetPerceptionAV {
// GameScript_st_Game_GetPerceptionAV: the pointer at +0x170 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    void*    value;  // 170
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* GameScript_st_Game_GetPerceptionAV()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_GameScript_st_Game_GetPerceptionAV

// @f4 0x1413c2220  game/script/bindings/BGSGameBindings.cpp:1171
namespace ns_GameScript_st_Game_GetEnduranceAV {
// GameScript_st_Game_GetEnduranceAV: the pointer at +0xC0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    void*    value;  // C0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* GameScript_st_Game_GetEnduranceAV()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_GameScript_st_Game_GetEnduranceAV

// @f4 0x1413c2240  game/script/bindings/BGSGameBindings.cpp:1177
namespace ns_GameScript_st_Game_GetCharismaAV {
// GameScript_st_Game_GetCharismaAV: the pointer at +0x88 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    void*    value;  // 88
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* GameScript_st_Game_GetCharismaAV()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_GameScript_st_Game_GetCharismaAV

// @f4 0x1413c2260  game/script/bindings/BGSGameBindings.cpp:1183
namespace ns_GameScript_st_Game_GetIntelligenceAV {
// GameScript_st_Game_GetIntelligenceAV: the pointer at +0x100 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    void*    value;  // 100
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* GameScript_st_Game_GetIntelligenceAV()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_GameScript_st_Game_GetIntelligenceAV

// @f4 0x1413c2280  game/script/bindings/BGSGameBindings.cpp:1189
namespace ns_GameScript_st_Game_GetAgilityAV {
struct Ret {
    char m_pad_0x0[0x18];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* GameScript_st_Game_GetAgilityAV() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x18); }
}   // namespace ns_GameScript_st_Game_GetAgilityAV

// @f4 0x1413c22a0  game/script/bindings/BGSGameBindings.cpp:1195
namespace ns_GameScript_st_Game_GetLuckAV {
// GameScript_st_Game_GetLuckAV: the pointer at +0x140 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    void*    value;  // 140
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* GameScript_st_Game_GetLuckAV()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_GameScript_st_Game_GetLuckAV

// @f4 0x1413c5770  game/script/bindings/BGSGameBindings.cpp:1211
namespace ns_GameScript_BindGameToScript_st_Game_ClearTempEffects_Game_ClearTempEffects {
// Same code as 0x140cbd370 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void ProcessLists_DetachTempEffects(void*, int);

void GameScript_BindGameToScript_st_Game_ClearTempEffects_Game_ClearTempEffects()
{
    ProcessLists_DetachTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, 0);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_ClearTempEffects_Game_ClearTempEffects

// @f4 0x1413c5790  game/script/bindings/BGSGameBindings.cpp:1212
namespace ns_GameScript_BindGameToScript_st_Game_ClearPrison_Game_ClearPrison {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* pPlayer_2;
void PlayerCharacter_ClearPrison(void*);

void GameScript_BindGameToScript_st_Game_ClearPrison_Game_ClearPrison()
{
    PlayerCharacter_ClearPrison(pPlayer_2);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_ClearPrison_Game_ClearPrison

// @f4 0x1413c57b0  game/script/bindings/BGSGameBindings.cpp:1213
extern uint8_t ImageSpaceEffectHDR_UsePipboyScreenMask;

// GameScript_BindGameToScript_st_Game_EnablePipboyHDRMask_Game_EnablePipboyHDRMask: stores the low byte of the fourth argument into the global at 0x1438c9814.
void GameScript_BindGameToScript_st_Game_EnablePipboyHDRMask_Game_EnablePipboyHDRMask(int unused1, int unused2, int unused3, uint8_t value)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;
    ImageSpaceEffectHDR_UsePipboyScreenMask = value;
}

// @f4 0x1413c57c0  game/script/bindings/BGSGameBindings.cpp:1223
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern int BSShaderManager_St_uiFrameCount;
extern int BSShaderManager_St_uiForceDisableFrame;
extern unsigned char BSShaderManager_St_PendingForceDisableSSR;
extern unsigned char BSShaderManager_St_PendingForceDisableGodrays;
extern unsigned char BSShaderManager_St_PendingForceDisableDirLights;

int GameScript_BindGameToScript_st_Game_ForceDisableSSRGodraysDirLight_Game_ForceDisableSSRGodraysDirLight(void* apArg1, void* apArg2, void* apArg3, unsigned char apArg4, unsigned char apArg5, unsigned char apArg6)
{
    BSShaderManager_St_PendingForceDisableSSR = apArg4;
    BSShaderManager_St_PendingForceDisableGodrays = apArg5;
    BSShaderManager_St_PendingForceDisableDirLights = apArg6;
    BSShaderManager_St_uiForceDisableFrame = BSShaderManager_St_uiFrameCount;
    return BSShaderManager_St_uiFrameCount;
}

// @f4 0x1413c57f0  game/script/bindings/BGSGameBindings.cpp:1224
namespace ns_GameScript_BindGameToScript_st_Game_ForceThirdPerson_Game_ForceThirdPerson {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
void PlayerCamera_Force3rdPerson(void*);

void GameScript_BindGameToScript_st_Game_ForceThirdPerson_Game_ForceThirdPerson()
{
    PlayerCamera_Force3rdPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_ForceThirdPerson_Game_ForceThirdPerson

// @f4 0x1413c5810  game/script/bindings/BGSGameBindings.cpp:1225
namespace ns_GameScript_BindGameToScript_st_Game_ForceFirstPerson_Game_ForceFirstPerson {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
void PlayerCamera_Force1stPerson(void*);

void GameScript_BindGameToScript_st_Game_ForceFirstPerson_Game_ForceFirstPerson()
{
    PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_ForceFirstPerson_Game_ForceFirstPerson

// @f4 0x1413c5830  game/script/bindings/BGSGameBindings.cpp:1228
namespace ns_GameScript_BindGameToScript_st_Game_GetDifficulty_Game_GetDifficulty {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* pPlayer_2;
void PlayerCharacter_GetDifficultyLevel(void*);

void GameScript_BindGameToScript_st_Game_GetDifficulty_Game_GetDifficulty()
{
    PlayerCharacter_GetDifficultyLevel(pPlayer_2);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_GetDifficulty_Game_GetDifficulty

// @f4 0x1413c5850  game/script/bindings/BGSGameBindings.cpp:1229

// GameScript_BindGameToScript_st_Game_GetForm_Game_GetForm: forwards the fourth argument (numeric form ID) to TESForm::GetFormByNumericID.
TESForm* GameScript_BindGameToScript_st_Game_GetForm_Game_GetForm(int unused1, int unused2, int unused3, uint32_t formID)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;
    return TESForm::GetFormByNumericID(formID);
}

// @f4 0x1413c5860  game/script/bindings/BGSGameBindings.cpp:1237
// Same code as 0x14019c020 (matched). Original name unknown.
void RadioManager_QCurrentPlayerFreq();

void GameScript_BindGameToScript_st_Game_GetPlayerRadioFrequency_Game_GetPlayerRadioFrequency(void)
{
    RadioManager_QCurrentPlayerFreq();
    return;
}

// @f4 0x1413c5870  game/script/bindings/BGSGameBindings.cpp:1243
// Same code as 0x14019c020 (matched). Original name unknown.
void HUDMenuUtils_InitializeMarkerDistances();

void GameScript_BindGameToScript_st_Game_InitializeMarkerDistances_Game_InitializeMarkerDistances(void)
{
    HUDMenuUtils_InitializeMarkerDistances();
    return;
}

// @f4 0x1413c5880  game/script/bindings/BGSGameBindings.cpp:1255
namespace ns_GameScript_BindGameToScript_st_Game_IsPlayerInRadioRange_Game_IsPlayerInRadioRange {
namespace RadioManager { bool IsPlayerInOuterRange(float); }

bool GameScript_BindGameToScript_st_Game_IsPlayerInRadioRange_Game_IsPlayerInRadioRange(void*, void*, void*, float arg1)
{
    return RadioManager::IsPlayerInOuterRange(arg1);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_IsPlayerInRadioRange_Game_IsPlayerInRadioRange

// @f4 0x1413c5890  game/script/bindings/BGSGameBindings.cpp:1256
void RadioManager_IsPlayerListening(float);

void GameScript_BindGameToScript_st_Game_IsPlayerListening_Game_IsPlayerListening(void*, void*, void*, float value)
{
    RadioManager_IsPlayerListening(value);
}

// @f4 0x1413c58a0  game/script/bindings/BGSGameBindings.cpp:1257
// Same code as 0x14019c020 (matched). Original name unknown.
void RadioManager_QPlayerRadioEnabled();

void GameScript_BindGameToScript_st_Game_IsPlayerRadioOn_Game_IsPlayerRadioOn(void)
{
    RadioManager_QPlayerRadioEnabled();
    return;
}

// @f4 0x1413c58b0  game/script/bindings/BGSGameBindings.cpp:1261
struct Record { unsigned char unknown[0x40]; unsigned state; };
extern Record* BSTSingletonSDMBase_pinstanceS_VATS;

bool GameScript_BindGameToScript_st_Game_IsVATSPlaybackActive_Game_IsVATSPlaybackActive()
{
    return BSTSingletonSDMBase_pinstanceS_VATS->state != 0;
}

// @f4 0x1413c58d0  game/script/bindings/BGSGameBindings.cpp:1264
// Same code as 0x14019c020 (matched). Original name unknown.
void LooksMenuUtils_PreCacheCharGenData();

void GameScript_BindGameToScript_st_Game_PrecacheCharGen_Game_PrecacheCharGen(void)
{
    LooksMenuUtils_PreCacheCharGenData();
    return;
}

// @f4 0x1413c58e0  game/script/bindings/BGSGameBindings.cpp:1265
// Same code as 0x14019c020 (matched). Original name unknown.
void LooksMenuUtils_ClearCachedCharGenData();

void GameScript_BindGameToScript_st_Game_PrecacheCharGenClear_Game_PrecacheCharGenClear(void)
{
    LooksMenuUtils_ClearCachedCharGenData();
    return;
}

// @f4 0x1413c58f0  game/script/bindings/BGSGameBindings.cpp:1272
namespace ns_GameScript_BindGameToScript_st_Game_ServeTime_Game_ServeTime {
struct Service;
struct Operations { void* preceding[219]; void (*invoke)(Service*); };
struct Service { Operations* operations; };
extern void* pPlayer_2;

void GameScript_BindGameToScript_st_Game_ServeTime_Game_ServeTime()
{
    Service* service = static_cast<Service*>(pPlayer_2);
    service->operations->invoke(service);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_ServeTime_Game_ServeTime

// @f4 0x1413c5910  game/script/bindings/BGSGameBindings.cpp:1273
namespace ns_GameScript_BindGameToScript_st_Game_SetCameraTarget_Game_SetCameraTarget {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

void GameScript_BindGameToScript_st_Game_SetCameraTarget_Game_SetCameraTarget(void*, void*, void*, Actor* arg1)
{
    static_cast<PlayerCamera*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera)->SetCameraTarget(arg1);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_SetCameraTarget_Game_SetCameraTarget

// @f4 0x1413c5930  game/script/bindings/BGSGameBindings.cpp:1274
void SendHUDMessage_SetCharGenHUDMode(unsigned);

void GameScript_BindGameToScript_st_Game_SetCharGenHUDMode_Game_SetCharGenHUDMode(void*, void*, void*, unsigned value)
{
    SendHUDMessage_SetCharGenHUDMode(value);
}

// @f4 0x1413c5940  game/script/bindings/BGSGameBindings.cpp:1275
namespace ns_GameScript_BindGameToScript_st_Game_SetInChargen_Game_SetInChargen {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xcf2];
    unsigned char mcf2; // +0xcf2
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern Object* pPlayer_2;

Object2* GameScript_BindGameToScript_st_Game_SetInChargen_Game_SetInChargen(void* apArg1, void* apArg2, void* apArg3, bool arg1, bool arg2, bool arg3)
{
    Object2* value3;
    if (arg1 != 0)
    {
        Object2* sub = (Object2*)&pPlayer_2->mcf2;
        sub->m0 |= 1;
        value3 = sub;
    }
    else
    {
        Object3* sub2 = (Object3*)&pPlayer_2->mcf2;
        sub2->m0 &= -2;
        value3 = (Object2*)sub2;
    }
    if (arg2 != 0)
    {
        value3->m0 |= 2;
    }
    else
    {
        value3->m0 &= -3;
    }
    if (arg3 != 0)
    {
        value3->m0 |= 4;
        return value3;
    }
    value3->m0 &= -5;
    return value3;
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_SetInChargen_Game_SetInChargen

// @f4 0x1413c5980  game/script/bindings/BGSGameBindings.cpp:1276
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

void SendHUDMessage_ShowPerkVaultBoyOnHUD(void*, void*, void*, void*);

void GameScript_BindGameToScript_st_Game_ShowPerkVaultBoyOnHUD_Game_ShowPerkVaultBoyOnHUD(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    SendHUDMessage_ShowPerkVaultBoyOnHUD(apArg4, apArg5, apArg3, apArg4);
}

// @f4 0x1413c59a0  game/script/bindings/BGSGameBindings.cpp:1277
namespace SendHUDMessage { void SetInsideMemoryHUDMode(bool); }

void GameScript_BindGameToScript_st_Game_SetInsideMemoryHUDMode_Game_SetInsideMemoryHUDMode(void*, void*, void*, bool enabled)
{
    SendHUDMessage::SetInsideMemoryHUDMode(enabled);
}

// @f4 0x1413c59b0  game/script/bindings/BGSGameBindings.cpp:1278
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* pPlayer_2;
void PlayerCharacter_SetAIControlledPackage(void*, int);

void GameScript_BindGameToScript_st_Game_SetPlayerAIDriven_Game_SetPlayerAIDriven(void* apArg1, void* apArg2, void* apArg3, unsigned char apArg4)
{
    PlayerCharacter_SetAIControlledPackage(pPlayer_2, apArg4);
}

// @f4 0x1413c59d0  game/script/bindings/BGSGameBindings.cpp:1279
namespace ns_GameScript_BindGameToScript_st_Game_SetPlayerOnElevator_Game_SetPlayerOnElevator {
void PlayerCharacter_SetOnElevator(void*, bool);
extern void* pPlayer_2;

void GameScript_BindGameToScript_st_Game_SetPlayerOnElevator_Game_SetPlayerOnElevator(void*, void*, void*, bool arg1)
{
    PlayerCharacter_SetOnElevator(pPlayer_2, arg1);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_SetPlayerOnElevator_Game_SetPlayerOnElevator

// @f4 0x1413c59f0  game/script/bindings/BGSGameBindings.cpp:1280
namespace ns_GameScript_BindGameToScript_st_Game_SetPlayerRadioFrequency_Game_SetPlayerRadioFrequency {
namespace RadioManager { void TunePlayerRadio(float, bool); }

void GameScript_BindGameToScript_st_Game_SetPlayerRadioFrequency_Game_SetPlayerRadioFrequency(void*, void*, void*, float arg1)
{
    RadioManager::TunePlayerRadio(arg1, false);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_SetPlayerRadioFrequency_Game_SetPlayerRadioFrequency

// @f4 0x1413c5a00  game/script/bindings/BGSGameBindings.cpp:1281
namespace ns_GameScript_BindGameToScript_st_Game_SetPlayerReportCrime_Game_SetPlayerReportCrime {
void PlayerCharacter_SetReportCrime(void*, bool);
extern void* pPlayer_2;

void GameScript_BindGameToScript_st_Game_SetPlayerReportCrime_Game_SetPlayerReportCrime(void*, void*, void*, bool arg1)
{
    PlayerCharacter_SetReportCrime(pPlayer_2, arg1);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_SetPlayerReportCrime_Game_SetPlayerReportCrime

// @f4 0x1413c5a20  game/script/bindings/BGSGameBindings.cpp:1285
// Same code as 0x14019c020 (matched). Original name unknown.
void SendHUDMessage_ShowFatigueWarningOnHUD();

void GameScript_BindGameToScript_st_Game_ShowFatigueWarningOnHUD_Game_ShowFatigueWarningOnHUD(void)
{
    SendHUDMessage_ShowFatigueWarningOnHUD();
    return;
}

// @f4 0x1413c5a30  game/script/bindings/BGSGameBindings.cpp:1286
// Same code as 0x14019c020 (matched). Original name unknown.
void TitleSequenceMenu_ShowTitleSequenceMenu();

void GameScript_BindGameToScript_st_Game_ShowTitleSequenceMenu_Game_ShowTitleSequenceMenu(void)
{
    TitleSequenceMenu_ShowTitleSequenceMenu();
    return;
}

// @f4 0x1413c5a40  game/script/bindings/BGSGameBindings.cpp:1287
// Same code as 0x14019c020 (matched). Original name unknown.
void TitleSequenceMenu_HideTitleSequenceMenu();

void GameScript_BindGameToScript_st_Game_HideTitleSequenceMenu_Game_HideTitleSequenceMenu(void)
{
    TitleSequenceMenu_HideTitleSequenceMenu();
    return;
}

// @f4 0x1413c5a50  game/script/bindings/BGSGameBindings.cpp:1288
void TitleSequenceMenu_StartSequence(void*);

void GameScript_BindGameToScript_st_Game_StartTitleSequence_Game_StartTitleSequence(void*, void*, void*, void* value)
{
    TitleSequenceMenu_StartSequence(value);
}

// @f4 0x1413c5a60  game/script/bindings/BGSGameBindings.cpp:1289
void GenericMenu_ShowPipboyBootSequence(void*);

void GameScript_BindGameToScript_st_Game_ShowPipboyBootSequence_Game_ShowPipboyBootSequence(void*, void*, void*, void* value)
{
    GenericMenu_ShowPipboyBootSequence(value);
}

// @f4 0x1413c5a70  game/script/bindings/BGSGameBindings.cpp:1290
// Same code as 0x14019c020 (matched). Original name unknown.
void GenericMenu_ShowPipboyPlugin();

void GameScript_BindGameToScript_st_Game_ShowPipboyPlugin_Game_ShowPipboyPlugin(void)
{
    GenericMenu_ShowPipboyPlugin();
    return;
}

// @f4 0x1413c5a80  game/script/bindings/BGSGameBindings.cpp:1291
namespace ns_GameScript_BindGameToScript_st_Game_ShowRaceMenu_Game_ShowRaceMenu {
class TESObjectREFR;
namespace LooksMenuUtils { void ShowLooksMenu(TESObjectREFR*, unsigned, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*); }

void GameScript_BindGameToScript_st_Game_ShowRaceMenu_Game_ShowRaceMenu(void*, void*, void*, TESObjectREFR* arg1, unsigned arg2, TESObjectREFR* arg3, TESObjectREFR* arg4, TESObjectREFR* arg5)
{
    LooksMenuUtils::ShowLooksMenu(arg1, arg2, arg3, arg4, arg5);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_ShowRaceMenu_Game_ShowRaceMenu

// @f4 0x1413c5ab0  game/script/bindings/BGSGameBindings.cpp:1292
// Same code as 0x14019c020 (matched). Original name unknown.
void nsSPECIALMenu_ShowMenu();

void GameScript_BindGameToScript_st_Game_ShowSPECIALMenu_Game_ShowSPECIALMenu(void)
{
    nsSPECIALMenu_ShowMenu();
    return;
}

// @f4 0x1413c5ac0  game/script/bindings/BGSGameBindings.cpp:1293
void UIUtils_ShowTrainingMenu(void*);

void GameScript_BindGameToScript_st_Game_ShowTrainingMenu_Game_ShowTrainingMenu(void*, void*, void*, void* value)
{
    UIUtils_ShowTrainingMenu(value);
}

// @f4 0x1413c5ad0  game/script/bindings/BGSGameBindings.cpp:1294
enum ScreenSplatterType { DefaultSplatter = 0 };
class ScreenSplatter { public: static void Activate(unsigned, float, ScreenSplatterType); };

void GameScript_BindGameToScript_st_Game_TriggerScreenBlood_Game_TriggerScreenBlood(void*, void*, void*, unsigned count)
{
    ScreenSplatter::Activate(count, 0.0f, DefaultSplatter);
}

// @f4 0x1413c5af0  game/script/bindings/BGSGameBindings.cpp:1296
namespace ns_GameScript_BindGameToScript_st_Game_StartDialogueCameraOrCenterOnTarget_Game_StartDialogueCameraOrCe {
class TESObjectREFR;
namespace BSScript { class IVirtualMachine; }

class PlayerCharacter
{
public:
    void StartDialogueCameraOrCenterOnTarget(TESObjectREFR* apTarget);
};

extern NiPointer<PlayerCharacter> pPlayer;

namespace GameScript
{
// src: reasoned name, the native Game.StartDialogueCameraOrCenterOnTarget
void st_Game_StartDialogueCameraOrCenterOnTarget(BSScript::IVirtualMachine*, unsigned int, void*, TESObjectREFR* arg1)
{
    pPlayer->StartDialogueCameraOrCenterOnTarget(arg1);
}
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_StartDialogueCameraOrCenterOnTarget_Game_StartDialogueCameraOrCe

// @f4 0x1413c5b10  game/script/bindings/BGSGameBindings.cpp:1297
namespace ns_GameScript_BindGameToScript_st_Game_StopDialogueCamera_Game_StopDialogueCamera {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* pPlayer_2;
void PlayerCharacter_StopDialogueCamera(void*, int, int, unsigned char);

void GameScript_BindGameToScript_st_Game_StopDialogueCamera_Game_StopDialogueCamera(void* apArg1, void* apArg2, void* apArg3, bool arg1, bool arg2)
{
    PlayerCharacter_StopDialogueCamera(pPlayer_2, arg1, arg2, arg1);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_StopDialogueCamera_Game_StopDialogueCamera

// @f4 0x1413c5b30  game/script/bindings/BGSGameBindings.cpp:1298
namespace ns_GameScript_BindGameToScript_st_Game_TurnPlayerRadioOn_Game_TurnPlayerRadioOn {
namespace RadioManager { void EnablePlayerRadio(bool, bool); }

void GameScript_BindGameToScript_st_Game_TurnPlayerRadioOn_Game_TurnPlayerRadioOn(void*, void*, void*, bool arg1)
{
    RadioManager::EnablePlayerRadio(arg1, true);
}
}   // namespace ns_GameScript_BindGameToScript_st_Game_TurnPlayerRadioOn_Game_TurnPlayerRadioOn

// @f4 0x1413c5b50  game/script/bindings/BGSGameBindings.cpp:1299
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
void BSInputDeviceManager_QUsingGamepad(void*);

void GameScript_BindGameToScript_st_Game_UsingGamepad_Game_UsingGamepad()
{
    BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
}

// @f4 0x1413c5b80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameBindings_lambda_c9b04b66_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameBindings_lambda_c9b04b66_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameBindings_lambda_c9b04b66_operator_call

// @f4 0x1413c5c00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameBindings_lambda_64e8d56b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameBindings_lambda_64e8d56b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameBindings_lambda_64e8d56b_operator_call

// @f4 0x1413c5c90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameBindings_lambda_4621e94e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameBindings_lambda_4621e94e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameBindings_lambda_4621e94e_operator_call

// @f4 0x1413c5cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameBindings_lambda_4621e94e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameBindings_lambda_4621e94e_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSGameBindings_lambda_4621e94e_helper_func_cdecl

// @f4 0x1413c5d20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameBindings_lambda_e164cd1f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameBindings_lambda_e164cd1f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameBindings_lambda_e164cd1f_operator_call

// @f4 0x1413c5d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameBindings_lambda_e164cd1f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameBindings_lambda_e164cd1f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameBindings_lambda_e164cd1f_helper_func_cdecl

// @f4 0x1413c5e10  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameBindings(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameBindings(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings

// @f4 0x1413c6270  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_Actor_BGSGameBindings(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x41: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x41, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x41, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_Actor_BGSGameBindings(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings

// @f4 0x1413c66f0  game/ai/AIProcess.h:1441
namespace ns_BGSGameBindings_lambda_4878ac00_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t BGSGameBindings_lambda_4878ac00_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameBindings_lambda_4878ac00_operator_call

// @f4 0x1413c6730  game/ai/AIProcess.h:1453
namespace ns_BGSGameBindings_lambda_d8d26994_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSGameBindings_lambda_d8d26994_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameBindings_lambda_d8d26994_operator_call

// @f4 0x1413c6750  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameBindings {
struct ObjectTypeInfo
{
    virtual void* destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Object
{
    void* field_00;
    ObjectTypeInfo* shared;
};

struct Wrapper
{
    Object* node;
};

struct IObjectHandlePolicy
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct IVirtualMachine
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameBindings(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->uiRefCount));
    }
    if (arVM->slot_60(&shared->field_10, &value)) {
        void* item = akHandlePolicy->slot_38(0x40, akCObj);
        if (akHandlePolicy->slot_08(value, item) || item == akHandlePolicy->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameBindings

// @f4 0x1413c6820  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameBindings {

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct Object {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    Object* data;  // 00
};

struct IObjectHandlePolicy {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct IVirtualMachine : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_TESForm_BGSGameBindings(Owner* owner, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (arVM->Lookup(&object->name, &index)) {
        void* item = akHandlePolicy->Find(0, akCObj);
        if (akHandlePolicy->IsValidIndex(index, item) || item == akHandlePolicy->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameBindings

// @f4 0x1413c68f0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameBindings {
struct ObjectTypeInfo;
struct SharedCountedVTable {
    void (*destroy)(ObjectTypeInfo* self, uint32_t flags);
};
struct ObjectTypeInfo {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Object {
    void* field_00;
    ObjectTypeInfo* shared;
};

struct Holder {
    Object* pair;
};

struct IObjectHandlePolicy;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(IObjectHandlePolicy* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(IObjectHandlePolicy* self);
    void* (*open)(IObjectHandlePolicy* self, uint32_t kind, void* context);
};
struct IObjectHandlePolicy {
    SinkVTable* vtable;
};

struct IVirtualMachine;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(IVirtualMachine* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(IVirtualMachine* self);
};
struct IVirtualMachine {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_Actor_BGSGameBindings(Holder* holder, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (arVM->vtable->probe(arVM, &held->payload, &value)) {
        void* item = akHandlePolicy->vtable->open(akHandlePolicy, 0x41, akCObj);
        if (akHandlePolicy->vtable->accept(akHandlePolicy, value, item) || item == akHandlePolicy->vtable->current(akHandlePolicy)) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vtable->target(arVM), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameBindings

// @f4 0x1413c69c0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_ActorValueInfo_BGSGameBindings {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    ObjectTypeInfo* ref;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct IVirtualMachine {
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
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(IVirtualMachine*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, IObjectHandlePolicy* ctx, IVirtualMachine* tgt);
};

void __fastcall Self::ApplyValue(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM) {
    ObjectTypeInfo* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (arVM->Resolve(sp->data, &id)) {
        void* val = akHandlePolicy->v7(0x62, akCObj);
        if (akHandlePolicy->v1(id, val) || val == akHandlePolicy->v6()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_ActorValueInfo_BGSGameBindings

// @f4 0x1413c6ab0  game/ai/AIProcess.h:1441
namespace ns_BGSGameBindings_lambda_f5036393_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BGSGameBindings_lambda_f5036393_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSGameBindings_lambda_f5036393_operator_call

// @f4 0x1413c6b00  bscore/bstarrayalg.h:351
namespace ns_AddUnique_Actor_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_Actor_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_Actor_BSScrapArrayAllocator

// @f4 0x1413c6bb0  bscore/bstarrayalg.h:197
// An array of pointer-sized items held after an 8-byte header:
// data +8, capacity +0x10, size +0x18.
struct PtrArray {
    void* unk00;
    void** data;       // +0x08
    uint32_t capacity; // +0x10
    uint32_t pad14;
    uint32_t size;     // +0x18
    int Find_Actor_ArrayEqualFunctor_Actor_Actor_BSScrapArrayAllocator_Actor(void* const& item, uint32_t start) const;
};

// Returns the index of the first item equal to item at or after start, or -1.
int PtrArray::Find_Actor_ArrayEqualFunctor_Actor_Actor_BSScrapArrayAllocator_Actor(void* const& item, uint32_t start) const
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        if (data[i] == item)
            result = i;
    }
    return result;
}

// @f4 0x1413c6c00  bscore/bstarrayalg.h:220
namespace ns_Find_Actor_BSScrapArrayAllocator_Actor {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_Actor_BSScrapArrayAllocator_Actor(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_Actor_BSScrapArrayAllocator_Actor

// @f4 0x1413c6c50  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_94d793a7 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int BGSGameBindings_lambda_94d793a7_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && BGSGameBindings_lambda_94d793a7_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_94d793a7

// @f4 0x1413c6cc0  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_0f6520bf {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};


// A BSScrapArray<TESForm*>.
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:

    void Add(TESForm* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESForm*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
    }
};

// The lambda's captures: the array each matching form is added to.
struct Unknown_Lambda {
    Unknown_ScrapArray& rForms;
};

// A position in a BSTArray.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then arrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1413c6cc0 (BGSListForm::ForEachInList<lambda>)
    void ForEachInList(const Unknown_Lambda& arFunc);

    Unknown_Array arrayOfForms;
};

void BGSListForm::ForEachInList(const Unknown_Lambda& arFunc)
{
    for (auto& pForm : arrayOfForms) {
        TESForm* apForm = pForm;
        if (apForm && apForm->IsBoundObject()) {
            arFunc.rForms.Add(apForm);
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_0f6520bf

// @f4 0x1413c6d90  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_81d0e461 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};


// A BSScrapArray<TESForm*>.
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:

    void Add(TESForm* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESForm*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
    }
};

// The lambda's captures: the array each matching form is added to.
struct Unknown_Lambda {
    Unknown_ScrapArray& rForms;
};

// A position in a BSTArray.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then arrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1413c6d90 (BGSListForm::ForEachInList<lambda>)
    void ForEachInList(const Unknown_Lambda& arFunc);

    Unknown_Array arrayOfForms;
};

void BGSListForm::ForEachInList(const Unknown_Lambda& arFunc)
{
    for (auto& pForm : arrayOfForms) {
        TESForm* apForm = pForm;
        if (apForm && apForm->IsBoundObject()) {
            arFunc.rForms.Add(apForm);
        }
    }
}


}   // namespace ns_BGSListForm_ForEachInList_lambda_81d0e461

// @f4 0x1413c74c0  bssystem/BSStorage.h:177
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSStorage_Read_bool(char* self, char* arkValue)
{
    uint8_t out1;
    char* value1 = *reinterpret_cast<char**>(self);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, uint8_t*)>(self))[4](self, 1, &out1);
    if (result2 == 0) {
        uint8_t value3 = out1;
        *arkValue = value3;
    }
    return result2;
}

// @f4 0x1413c74f0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_TESBoundObject_ctor_BGSGameBindings {
class TESBoundObject;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<TESBoundObject*>: a BSTArray<TESBoundObject*, BSScrapArrayAllocator>.
class TESBoundObjectPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    TESBoundObjectPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESBoundObjectPtrScrapArray* TESBoundObjectPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(TESBoundObject*));
    return this;
}
}   // namespace ns_BSScrapArray_TESBoundObject_ctor_BGSGameBindings

// @f4 0x1413c7560  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiPointer_Actor_ctor_BGSGameBindings {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_NiPointer_Actor_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_NiPointer_Actor_ctor_BGSGameBindings

// @f4 0x1413c7590  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_BGSGameBindings {
class TESBoundObject;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
class TESBoundObjectPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    TESBoundObjectPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESBoundObjectPtrScrapBSTArray* TESBoundObjectPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(TESBoundObject*));
    return this;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_BGSGameBindings

// @f4 0x1413c7600  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_ctor_BGSGameBindings {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_NiPointer_Actor_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_Actor_BSScrapArrayAllocator_ctor_BGSGameBindings

// @f4 0x1413c7630  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_ctor

// @f4 0x1413c7670  game/script/BGSGameScriptDelayFunctor.h:131
namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_PlayBinkFunctor {
// GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>
struct PlayBinkFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_PlayBinkFunctor[];  // ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, PlayBinkFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<PlayBinkFunctor,25> (constructor: vtable store, then registers the factory)
PlayBinkFunctorFactory* PlayBinkFunctorFactory_Construct(PlayBinkFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_PlayBinkFunctor;
    GameScript_DelayFunctorFactory_RegisterFactory(0x19, factory);
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_ctor_PlayBinkFunctor

// @f4 0x1413c76a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_int_ctor {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context


struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript
{
    struct StaticFunctionTag;

    // Script type descriptor: raw type id in the low dword (5 = bool, 4 = float).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2.
    class BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    // src: RTTI (vtable ??_7?$NativeFunction0@UStaticFunctionTag@BSScript@@H@BSScript@@6B@)
    template <class Base, class R>
    class NativeFunction0 : public BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        NativeFunction0(const char* name, const char* className, void* function);
        virtual ~NativeFunction0();

        void* callback;              // 0x50
    };
}

// Registers the return type (int ()) of a static function under memory context 0x12.
template <>
BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::NativeFunction0(const char* name, const char* className, void* function)
    : BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(name, className, true, 0), callback(function)
{
    ScopedMemoryContext context(0x12);
    returnType = TypeInfo(3);
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_int_ctor

// @f4 0x1413c7720  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_ctor {
extern __declspec(thread) uint32_t etMemContextS;
extern const void* const BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_vftable; // BSScript::NativeFunction0<BSScript::StaticFunctionTag, float> vtable

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSScript {

struct StaticFunctionTag {
};

class NativeFunctionBase;
}

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(BSScript::NativeFunctionBase* function, const char* name, const char* className, bool isStatic,
                   uint32_t paramCount);

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// The base of native script functions; its constructor is out of line.
class NativeFunctionBase
{
public:
    NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t paramCount)
    {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, className, isStatic, paramCount);
    }

    const void* vtable;
    char header[0x20];
    TypeInfo returnType;
    char parameters[0x20];
};

// NativeFunction0<StaticFunctionTag, float>: a static native function with no parameters returning a float.
class StaticFloatNativeFunction0 : public NativeFunctionBase
{
public:
    typedef float (*Callback)(StaticFunctionTag* base);

    StaticFloatNativeFunction0(const char* name, const char* className, Callback callback);

    Callback callback;
};

// src: RTTI (BSScript::NativeFunction0<BSScript::StaticFunctionTag, float> vtable); float is script type 4
StaticFloatNativeFunction0::StaticFloatNativeFunction0(const char* name, const char* className, Callback callback)
    : NativeFunctionBase(name, className, true, 0), callback(callback)
{
    vtable = &BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_vftable;
    ScopedThreadContext scope(etMemContextS);
    returnType = TypeInfo(4);
}
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_ctor

// @f4 0x1413c7ad0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_ctor {
struct StaticFunctionTag;
typedef bool (*StaticBoolCallback)(StaticFunctionTag*);

union ScriptType
{
    void* complexType;
    uint32_t rawType;

    ScriptType() : complexType(0) {}

    void SetBool()
    {
        rawType = 5;
    }
};

struct NativeArgument;

struct NativeFunction
{
    const void* vtable;
    uint32_t referenceCount;
    const char* functionName;
    const char* className;
    const char* stateName;
    ScriptType resultType;
    NativeArgument* arguments;
    uint32_t argumentCapacity;
    uint32_t argumentCount;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t flags;
    const char* documentation;
    StaticBoolCallback callback;
};

extern const void* BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_vftable[];
extern __declspec(thread) int32_t etMemContextS;

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* className,
                   bool isStatic, uint32_t parameterCount);

struct AllocationScope
{
    int32_t previous;

    void Enter()
    {
        previous = etMemContextS;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

NativeFunction* BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_ctor(NativeFunction* function, const char* asName,
                              const char* asObjName, StaticBoolCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, asName, asObjName, true, 0);
    function->callback = apStub;
    function->vtable = BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_vftable;

    AllocationScope scope;
    scope.Enter();
    ScriptType result;
    result.SetBool();
    function->resultType = result;
    scope.Leave();
    return function;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_ctor

// @f4 0x1413c7b50  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_int {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_int[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_int(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_int;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_int

// @f4 0x1413c7bf0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_BGSGameBindings {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_StaticFunctionTag_uint[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_StaticFunctionTag_BGSGameBindings(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_StaticFunctionTag_uint;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_BGSGameBindings

// @f4 0x1413c7c90  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_float_BSFixedString {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_float_BSFixedString[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_float_BSFixedString(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_float_BSFixedString;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_float_BSFixedString

// @f4 0x1413c7e40  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_BSFixedString_BGSGameBindings {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString_2[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_StaticFunctionTag_BSFixedString_BGSGameBindings(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString_2;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(2);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_BSFixedString_BGSGameBindings

// @f4 0x1413c7ee0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_int_ctor

// @f4 0x1413c7f80  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_BGSGameBindings_2 {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_StaticFunctionTag_uint_2[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_StaticFunctionTag_BGSGameBindings_2(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_StaticFunctionTag_uint_2;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_BGSGameBindings_2

// @f4 0x1413c8020  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_ctor

// @f4 0x1413c81c0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_ctor

// @f4 0x1413c8380  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_int {
class BSFixedString;
namespace BSScript {
    struct StaticFunctionTag;
}

typedef void (*ScriptCallback)(BSScript::StaticFunctionTag*, const BSFixedString&, int32_t);

struct TypeInfo {
    enum PrimitiveKind { kNone = 0, kString = 2, kInteger = 3 };

    struct Primitive {
        uint32_t kind;
        uint32_t detail;
    };

    union {
        uint64_t encoding;
        Primitive primitive;
    };

    TypeInfo& operator=(const TypeInfo& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit TypeInfo(PrimitiveKind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct NativeArgument {
    BSFixedString* name;
    TypeInfo type;
};

struct NativeFunction {
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    TypeInfo returnType;
    NativeArgument* arguments;
    uint32_t argumentCount;
    uint32_t argumentCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    ScriptCallback callback;
};

extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_int[];
extern __declspec(thread) int32_t etMemContextS;

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, uint32_t);

struct AllocationContext {
    int32_t previous;
    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

NativeFunction* BSScript_NativeFunction2_ctor_int(NativeFunction* function, const char* asName,
    const char* asObjName, ScriptCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, asName, asObjName, true, 2);
    function->callback = apStub;
    function->dispatch = BSScript_NativeFunction2_vftable_StaticFunctionTag_int;

    AllocationContext context;
    context.Enter(0x12);
    function->returnType = TypeInfo(TypeInfo::kNone);
    function->arguments[0].type = TypeInfo(TypeInfo::kString);
    function->arguments[1].type = TypeInfo(TypeInfo::kInteger);
    context.Leave();
    return function;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_int

// @f4 0x1413c8430  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_StaticFunctionTag_BSFixedString_float {
class BSFixedString;
namespace BSScript {
    struct StaticFunctionTag;
}

typedef void (*ScriptCallback)(BSScript::StaticFunctionTag*, const BSFixedString&, float);

struct ScriptType {
    enum PrimitiveKind { kNone = 0, kString = 2, kFloat = 4 };

    struct Primitive {
        uint32_t kind;
        uint32_t detail;
    };

    union {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(PrimitiveKind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct NativeArgument {
    BSFixedString* name;
    ScriptType type;
};

struct NativeFunction {
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    NativeArgument* arguments;
    uint32_t argumentCount;
    uint32_t argumentCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    ScriptCallback callback;
};

extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_float[];
extern __declspec(thread) int32_t etMemContextS;

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, uint32_t);

struct AllocationContext {
    int32_t previous;
    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

NativeFunction* BSScript_NativeFunction2_ctor_StaticFunctionTag_BSFixedString_float(NativeFunction* function, const char* asName,
    const char* asObjName, ScriptCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, asName, asObjName, true, 2);
    function->callback = apStub;
    function->dispatch = BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_float;

    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(ScriptType::kNone);
    function->arguments[0].type = ScriptType(ScriptType::kString);
    function->arguments[1].type = ScriptType(ScriptType::kFloat);
    context.Leave();
    return function;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_StaticFunctionTag_BSFixedString_float

// @f4 0x1413c8600  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_StaticFunctionTag_bool {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_StaticFunctionTag_uint_bool[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_StaticFunctionTag_bool(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_vftable_StaticFunctionTag_uint_bool;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_StaticFunctionTag_bool

// @f4 0x1413c8960  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_BSScript_StaticFunctionTag_void_bool_bool_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_StaticFunctionTag_bool[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_BSScript_StaticFunctionTag_void_bool_bool_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_vftable_StaticFunctionTag_bool;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_BSScript_StaticFunctionTag_void_bool_bool_ctor

// @f4 0x1413c8a10  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_float {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction3_vftable_StaticFunctionTag_float[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor_StaticFunctionTag_float(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 3);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction3_vftable_StaticFunctionTag_float;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_float

// @f4 0x1413c8c30  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_bool {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction3_vftable_StaticFunctionTag_bool[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor_StaticFunctionTag_bool(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 3);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction3_vftable_StaticFunctionTag_bool;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_bool

// @f4 0x1413c9000  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction5_ctor_StaticFunctionTag_TESForm {
class TESForm;
class TESObjectREFR;
namespace BSScript { struct StaticFunctionTag; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(IVirtualMachine*, unsigned, ObjectTypePtr&);
};
class IVirtualMachine {
public:
    VMMethods* methods;
};
enum FormType { Form = 0, Reference = 64 };
enum ScriptType { Object = 1, Float = 4 };

template<FormType Form> inline TypeInfo formType(IVirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction5_vftable_StaticFunctionTag_TESForm;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, void*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x1413c9000
NativeFunction5<StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, true, 5);
    dispatch = &BSScript_NativeFunction5_vftable_StaticFunctionTag_TESForm;
    callback = apStub;
    MemoryContext context(18);
    result = formType<Reference>(apVM.ptr);
    parameters.entries[0].type = formType<Form>(apVM.ptr);
    parameters.entries[1].type = TypeInfo(Float);
    parameters.entries[2].type = TypeInfo(Float);
    parameters.entries[3].type = TypeInfo(Float);
    parameters.entries[4].type = TypeInfo(Float);
    context.restore();
}
}
}   // namespace ns_BSScript_NativeFunction5_ctor_StaticFunctionTag_TESForm

// @f4 0x1413c91a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction5_ctor_StaticFunctionTag_TESObjectREFR {
class TESObjectREFR;
namespace BSScript { struct StaticFunctionTag; }
struct VirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(VirtualMachine*, unsigned, ObjectTypePtr&);
};
struct VirtualMachine {
    VMMethods* methods;
};
enum FormType { Reference = 64 };
enum ScriptType { None = 0, Object = 1, Integer = 3 };

template<FormType Form> inline TypeInfo formType(VirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
    typedef void (*Callback)(BSScript::StaticFunctionTag*, TESObjectREFR*, unsigned, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*);
    Callback callback;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction5_vftable_StaticFunctionTag_uint;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, unsigned) throw();

NativeFunction* BSScript_NativeFunction5_ctor_StaticFunctionTag_TESObjectREFR(NativeFunction* function, const char* asName, const char* asObjName,
                        NativeFunction::Callback apStub, VirtualMachine** apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, asName, asObjName, true, 5);
    function->dispatch = &BSScript_NativeFunction5_vftable_StaticFunctionTag_uint;
    function->callback = apStub;
    MemoryContext context(18);
    function->result = TypeInfo(None);
    function->parameters.entries[0].type = formType<Reference>(*apVM);
    function->parameters.entries[1].type = TypeInfo(Integer);
    function->parameters.entries[2].type = formType<Reference>(*apVM);
    function->parameters.entries[3].type = formType<Reference>(*apVM);
    function->parameters.entries[4].type = formType<Reference>(*apVM);
    context.restore();
    return function;
}
}   // namespace ns_BSScript_NativeFunction5_ctor_StaticFunctionTag_TESObjectREFR

// @f4 0x1413c93e0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction5_ctor_StaticFunctionTag_bool {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction5_vftable_StaticFunctionTag_bool[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction5_ctor_StaticFunctionTag_bool(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 5);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction5_vftable_StaticFunctionTag_bool;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(4);
		kArray[3].kType = TypeInfo(4);
		kArray[4].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction5_ctor_StaticFunctionTag_bool

// @f4 0x1413c94e0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction6_ctor_StaticFunctionTag {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction6_vftable_StaticFunctionTag[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction6_ctor_StaticFunctionTag(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 6);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction6_vftable_StaticFunctionTag;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
		kArray[3].kType = TypeInfo(5);
		kArray[4].kType = TypeInfo(5);
		kArray[5].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction6_ctor_StaticFunctionTag

// @f4 0x1413c9600  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction6_ctor {
class BSFixedString;

namespace BSScript
{
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct StaticFunctionTag;

    // Stand-in for the latent-function base class; its constructor is BSScript_NativeFunction6_ctor_StaticFunctionTag.
    class NativeLatentFunctionBase_BSScript_NativeFunction6_ctor_StaticFunctionTag
    {
    public:
        NativeLatentFunctionBase_BSScript_NativeFunction6_ctor_StaticFunctionTag(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunctionBase_BSScript_NativeFunction6_ctor_StaticFunctionTag();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        char pad30[0x10];
        bool flag;                   // 0x40
        char pad41;
        bool latent;                 // 0x42
    };

    // src: RTTI (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@AEBVBSFixedString@@I@BSScript@@6B@)
    template <class Base, class R, class A1, class A2, class A3, class A4, class A5, class A6>
    class NativeLatentFunction6 : public NativeLatentFunctionBase_BSScript_NativeFunction6_ctor_StaticFunctionTag
    {
    public:
        NativeLatentFunction6(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunction6();
    };
}

template <>
BSScript::NativeLatentFunction6<BSScript::StaticFunctionTag, void, const BSFixedString&, bool, bool, bool, bool, bool>::NativeLatentFunction6(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra)
    : NativeLatentFunctionBase_BSScript_NativeFunction6_ctor_StaticFunctionTag(name, className, parameterCount, extra)
{
    extra = TypeInfo(0);
    returnType = extra;
    bool* l = &latent;
    *l = true;
}
}   // namespace ns_BSScript_NativeLatentFunction6_ctor

// @f4 0x1413c9670  game/interface/menus/PlayBinkMenu.h:48
namespace ns_nsPlayBinkMenu_InitData_ctor_BGSGameBindings {
struct InitData
{
	char pad00[0x8];
	unsigned int DataFlags;
};
void BSFixedString_ctor(InitData* apThis);

InitData* nsPlayBinkMenu_InitData_ctor_BGSGameBindings(InitData* apThis)
{
	BSFixedString_ctor(apThis);
	apThis->DataFlags = 0;
	return apThis;
}
}   // namespace ns_nsPlayBinkMenu_InitData_ctor_BGSGameBindings

// @f4 0x1413c97d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_dtor

// @f4 0x1413c97f0  game/script/BGSGameScriptDelayFunctor.h:132
namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_PlayBinkFunctor {
// GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>
struct PlayBinkFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_PlayBinkFunctor[];  // ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(PlayBinkFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<PlayBinkFunctor,25> (destructor: unregisters the type, then the base destructor)
void PlayBinkFunctorFactory_Destruct(PlayBinkFunctorFactory* factory)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_PlayBinkFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x19);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_dtor_PlayBinkFunctor

// @f4 0x1413c9a60
namespace ns_GameScript_PlayBinkFunctor_dtor {
void BSFixedString_dtor(char*);
void GameScript_DelayFunctor_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_PlayBinkFunctor_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x28));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    BSFixedString_dtor((self + 0x10));
    GameScript_DelayFunctor_dtor(self);
}
}   // namespace ns_GameScript_PlayBinkFunctor_dtor

// @f4 0x1413c9ab0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5d7495b6 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_5d7495b6 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_5d7495b6* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_5d7495b6* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_5d7495b6* CachedErrorMessageImpl_5d7495b6::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5d7495b6

// @f4 0x1413c9b20
namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_PlayBinkFunctor {
// GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>
struct PlayBinkFunctorFactory
{
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_PlayBinkFunctor[];  // ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> vftable

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(PlayBinkFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<PlayBinkFunctor,25>, virtual slot 0 (scalar deleting destructor)
PlayBinkFunctorFactory* PlayBinkFunctorFactory_ScalarDeletingDestructor(PlayBinkFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = GameScript_ConcreteDelayFunctorFactory_vftable_PlayBinkFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x19);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_scalar_deleting_dtor_PlayBinkFunctor

// @f4 0x1413c9b90
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_int(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_int

// @f4 0x1413c9bf0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_float

// @f4 0x1413c9c50
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_StaticFunctionTag_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_StaticFunctionTag_Actor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_StaticFunctionTag_Actor

// @f4 0x1413c9cb0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR

// @f4 0x1413c9d10
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_ActorValueInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_ActorValueInfo(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_ActorValueInfo

// @f4 0x1413c9d70
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_ArrayWrapper_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_ArrayWrapper_Actor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_ArrayWrapper_Actor

// @f4 0x1413c9dd0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_StaticFunctionTag_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_StaticFunctionTag_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_StaticFunctionTag_bool

// @f4 0x1413c9e30
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_int_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_int_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_int_BSFixedString

// @f4 0x1413c9e90
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BGSGameBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BGSGameBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BGSGameBindings

// @f4 0x1413c9ef0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BSFixedString

// @f4 0x1413c9f50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESForm_int(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1413c9fb0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_BGSGameBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_BGSGameBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_BGSGameBindings

// @f4 0x1413ca010
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_int(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_int

// @f4 0x1413ca070
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BGSGameBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BGSGameBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BGSGameBindings_2

// @f4 0x1413ca0d0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BGSGameBindings {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BGSGameBindings(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BGSGameBindings(uint32_t deletionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_float_BGSGameBindings

// @f4 0x1413ca130
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_Actor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_Actor

// @f4 0x1413ca190
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_bool_float {
struct LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager* pool, int* initFlag);
void MemoryManager_Deallocate(LocalMemoryManager* pool, void* block, int flags);
void BSScript_NF_util_NativeFunctionBase_dtor(void* object);

// src: reasoned name (scalar deleting destructor: runs the destructor, then returns the block to the heap)
void* ScalarDeletingDestructor(void* object, unsigned int flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_bool_float

// @f4 0x1413ca1f0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_TESForm

// @f4 0x1413ca250
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_int(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_int

// @f4 0x1413ca2b0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_float

// @f4 0x1413ca310
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSSoundDescriptorForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSSoundDescriptorForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSSoundDescriptorForm

// @f4 0x1413ca370
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_bool_BGSGameBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_bool_BGSGameBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_bool_BGSGameBindings

// @f4 0x1413ca3d0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_ActorValueInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_ActorValueInfo(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_ActorValueInfo

// @f4 0x1413ca430
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSCameraShot {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSCameraShot(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSCameraShot

// @f4 0x1413ca490
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_bool_BGSGameBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_bool_BGSGameBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_bool_BGSGameBindings_2

// @f4 0x1413ca4f0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_float

// @f4 0x1413ca550
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR_float

// @f4 0x1413ca5b0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_bool

// @f4 0x1413ca610
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_StaticFunctionTag {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_dtor_StaticFunctionTag(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_StaticFunctionTag

// @f4 0x1413ca670
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BGSListForm {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction5_scalar_deleting_dtor_BGSListForm(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction5_scalar_deleting_dtor_BGSListForm(uint32_t deletionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BGSListForm

// @f4 0x1413ca6d0
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_TESForm {
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager initFence

extern void BSScript_NF_util_NativeFunctionBase_dtor(void *thisPtr);                        // BSScript::NF_util::NativeFunctionBase::~NativeFunctionBase  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, TESForm *, float, float, float, float>::`scalar deleting destructor'  // src: PDB 1.10.155
void *BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_TESForm(void *thisPtr, int shouldDeallocate)
{
    BSScript_NF_util_NativeFunctionBase_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_TESForm

// @f4 0x1413ca730
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_TESObjectREFR

// @f4 0x1413ca790
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_bool {
struct MemoryManager;
struct HeapObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSScript_NF_util_NativeFunctionBase_dtor(HeapObject* object);

HeapObject* BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_bool(HeapObject* object, uint32_t destroyFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);
    if (destroyFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_bool

// @f4 0x1413ca7f0
namespace ns_BSScript_NativeFunction6_scalar_deleting_dtor_StaticFunctionTag {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction6_scalar_deleting_dtor_StaticFunctionTag(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction6_scalar_deleting_dtor_StaticFunctionTag

// @f4 0x1413ca850
namespace ns_BSScript_NativeLatentFunction6_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction6_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction6_scalar_deleting_dtor

// @f4 0x1413ca8b0
namespace ns_GameScript_FadeThenMainMenuCallback_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IFadeDoneCallback, vtable slot 0 is its scalar deleting destructor)
class IFadeDoneCallback
{
public:
	virtual ~IFadeDoneCallback() {}

	void* GameScript_FadeThenMainMenuCallback_scalar_deleting_dtor(unsigned int flags);
};

void* IFadeDoneCallback::GameScript_FadeThenMainMenuCallback_scalar_deleting_dtor(unsigned int flags)
{
	this->IFadeDoneCallback::~IFadeDoneCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_GameScript_FadeThenMainMenuCallback_scalar_deleting_dtor

// @f4 0x1413ca900
namespace ns_GameScript_PlayBinkFunctor_scalar_deleting_dtor {
// A refcounted object with a virtual destructor.
struct IVirtualMachine
{
    virtual ~IVirtualMachine();
    volatile long refCount;  // 0x08
};

// The functor that plays a Bink movie.
struct PlayBinkFunctor
{
    void* vtable;            // 0x00
    unsigned char pad08[8];
    void* name;              // 0x10
    unsigned char pad18[0x10];
    IVirtualMachine* object;      // 0x28
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void GameScript_DelayFunctor_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Destroys the functor and, when deleting is set, frees its storage.
extern "C" PlayBinkFunctor* GameScript_PlayBinkFunctor_scalar_deleting_dtor(PlayBinkFunctor* self, uint32_t deleting)
{
    IVirtualMachine* object = self->object;
    if (object != 0)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    BSFixedString_dtor(&self->name);
    GameScript_DelayFunctor_dtor(self);

    if ((deleting & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_GameScript_PlayBinkFunctor_scalar_deleting_dtor

// @f4 0x1413ca990  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_int {
struct Variant {
    uint64_t a;
    uint64_t b;
};

extern "C" uint32_t BSScript_TypeInfo_GetRawType(Variant* v);
extern "C" void BSScript_Variable_Cleanup(Variant* v);

bool BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_int(void* unused, uint32_t (*fn)(void*, uint32_t, uint32_t), void* apVM, uint32_t auiStackID, Variant* arRetValue)
{
    uint32_t r = fn(apVM, auiStackID, 0);
    uint64_t t = 0;
    ((uint32_t*)&t)[0] = 3;
    Variant tmp;
    tmp.a = t;
    tmp.b = 0;
    uint64_t val;
    if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
        val = r;
    } else {
        val = tmp.b;
    }
    uint64_t oldA = arRetValue->a;
    arRetValue->a = tmp.a;
    uint64_t oldB = arRetValue->b;
    tmp.a = oldA;
    tmp.b = oldB;
    arRetValue->b = val;
    BSScript_Variable_Cleanup(&tmp);
    return true;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_int

// @f4 0x1413caa10  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_int_BSFixedString {
struct TypeInfo { uint32_t value; uint32_t reserved; };
struct Variable { TypeInfo count; void* link; };
typedef int (*SwapCallback)(void* a, int b, void* c, void* d);
int BSScript_TypeInfo_GetRawType(Variable* n);
void BSScript_Variable_Cleanup(Variable* n);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_int_BSFixedString(void* unused, SwapCallback cb, void* p1, void* apVM, int auiStackID, Variable* arRetValue)
{
    int r = cb(apVM, auiStackID, nullptr, p1);
    TypeInfo tmp = {};
    tmp.value = 3;
    Variable scratch;
    scratch.count = tmp;
    scratch.link = nullptr;
    int st = BSScript_TypeInfo_GetRawType(&scratch);
    uint64_t nl = (st == 3) ? (uint64_t)(uint32_t)r : (uint64_t)scratch.link;
    uint64_t oc = *(uint64_t*)&scratch.count;
    uint64_t hc = *(uint64_t*)&arRetValue->count;
    *(uint64_t*)&arRetValue->count = oc;
    *(uint64_t*)&scratch.count = hc;
    uint64_t hl = (uint64_t)arRetValue->link;
    scratch.link = (void*)hl;
    arRetValue->link = (void*)nl;
    BSScript_Variable_Cleanup(&scratch);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_int_BSFixedString

// @f4 0x1413cac50  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_Actor_1 {
typedef uint64_t (*HelperCallback_15)(uint64_t, uint32_t, uint32_t);
uint64_t BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Variable_Cleanup(uint64_t, uint64_t);

uint8_t BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_Actor_1(uint64_t arg1, uint64_t apStub, uint64_t apVM, uint64_t auiStackID, uint64_t arRetValue)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback_15>(apStub)(apVM, static_cast<uint32_t>(auiStackID), 0);
    BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings(reinterpret_cast<uintptr_t>(&localState1), callResult1, apVM);
    const uint64_t value12 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arRetValue);
    *reinterpret_cast<uint64_t*>(arRetValue) = value12;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arRetValue + 0x8);
    localState1.value1 = value4;
    const uint64_t value22 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arRetValue + 0x8) = value22;
    BSScript_Variable_Cleanup(reinterpret_cast<uintptr_t>(&localState1), arRetValue);
    return 1;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_Actor_1

// @f4 0x1413cacb0  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_StaticFunctionTag {
struct Variable
{
    uint64_t first;
    uint64_t second;
};

typedef void* (*Callback)(void* object, int index, void* extra, float a, float b, float c, float d);

Variable* BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings(Variable* out, void* value, void* object);
void BSScript_Variable_Cleanup(Variable* handle);

bool BSScript_NativeFunction4_StubHandler_CallStub_StaticFunctionTag(void* unused, Callback apStub, float p1, float p2, float p3, float p4, void* apVM, int auiStackID, Variable* arRetValue)
{
    void* value = apStub(apVM, auiStackID, 0, p1, p2, p3, p4);
    Variable temp;
    BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings(&temp, value, apVM);
    uint64_t oldFirst = arRetValue->first;
    arRetValue->first = temp.first;
    uint64_t oldSecond = arRetValue->second;
    temp.first = oldFirst;
    uint64_t tempSecond = temp.second;
    temp.second = oldSecond;
    arRetValue->second = tempSecond;
    BSScript_Variable_Cleanup(&temp);
    return true;
}
}   // namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_StaticFunctionTag

// @f4 0x1413cad50  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESForm_int {
struct Variable {
    uint64_t first;
    uint64_t second;
};

extern "C" {
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(Variable* self, void* value, void* arg);
void BSScript_Variable_Cleanup(Variable* self);
}

typedef uint64_t (*CallFn)(void*, int32_t, int32_t, int32_t);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESForm_int(void* a1, CallFn apStub, int32_t p1, void* apVM, int32_t auiStackID, Variable* arRetValue)
{
    uint64_t result = apStub(apVM, auiStackID, 0, p1);
    Variable local;
    BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(&local, (void*)result, apVM);

    uint64_t t1 = local.first;
    uint64_t t2 = arRetValue->first;
    arRetValue->first = t1;
    uint64_t t3 = arRetValue->second;
    local.first = t2;
    uint64_t t4 = local.second;
    local.second = t3;
    arRetValue->second = t4;

    BSScript_Variable_Cleanup(&local);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESForm_int

// @f4 0x1413cadc0  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_TESForm {
struct ScriptVM;
struct ScriptObject;
struct NativeArguments;
struct NativeFunction;

struct ScriptValue
{
    uintptr_t type;
    uintptr_t payload;
};

typedef ScriptObject* (*NativeCallback)(ScriptVM*, uint32_t, void*, uint32_t,
                                       const NativeArguments*);

void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(ScriptValue* value, ScriptObject* object, ScriptVM* vm);
void BSScript_Variable_Cleanup(ScriptValue* value);

bool BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_TESForm(NativeFunction*, NativeCallback apStub, uint32_t p1,
                   const NativeArguments* p2, ScriptVM* apVM, uint32_t auiStackID,
                   ScriptValue* arRetValue)
{
    ScriptValue value;
    BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(&value, apStub(apVM, auiStackID, 0, p1, p2), apVM);
    std::swap(arRetValue->type, value.type);
    std::swap(value.payload, arRetValue->payload);
    BSScript_Variable_Cleanup(&value);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_TESForm

// @f4 0x1413cae30  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1 {
typedef uint64_t (*HelperCallback_15)(uint64_t, uint32_t, uint32_t);
uint64_t BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Variable_Cleanup(uint64_t, uint64_t);

uint8_t BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1(uint64_t arg1, uint64_t apStub, uint64_t apVM, uint64_t auiStackID, uint64_t arRetValue)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback_15>(apStub)(apVM, static_cast<uint32_t>(auiStackID), 0);
    BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings(reinterpret_cast<uintptr_t>(&localState1), callResult1, apVM);
    const uint64_t value12 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arRetValue);
    *reinterpret_cast<uint64_t*>(arRetValue) = value12;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arRetValue + 0x8);
    localState1.value1 = value4;
    const uint64_t value22 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arRetValue + 0x8) = value22;
    BSScript_Variable_Cleanup(reinterpret_cast<uintptr_t>(&localState1), arRetValue);
    return 1;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1

// @f4 0x1413cae90  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_BGSListForm {
// src: PC_PDB_2019 0x1413cae90

class TESObjectREFR;
class BGSListForm;

namespace BSScript
{
    struct TypeInfo
    {
        void* m_type;                                   // 0x00
    };

    class Variable
    {
    public:
        TypeInfo VarType;                               // 0x00
        unsigned __int64 uiValue;                       // 0x08
    };

    namespace Internal
    {
        class VirtualMachine;
    }
}

typedef TESObjectREFR* (*StubFn)(BSScript::Internal::VirtualMachine*, unsigned int, void*,
                                 BGSListForm*, float, float, float, float);

void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings(BSScript::Variable& out, TESObjectREFR* object, BSScript::Internal::VirtualMachine* vm);
void BSScript_Variable_Cleanup(BSScript::Variable& var);

bool BSScript_NativeFunction5_StubHandler_CallStub_BGSListForm(BSScript::Variable& formal, StubFn apStub, BGSListForm* p1,
                   float p2, float p3, float p4, float p5,
                   BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID,
                   BSScript::Variable& arRetValue)
{
    (void)formal;

    TESObjectREFR* object = apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5);

    BSScript::Variable value;
    BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings(value, object, apVM);

    BSScript::TypeInfo const type = value.VarType;
    value.VarType = arRetValue.VarType;
    arRetValue.VarType = type;

    unsigned __int64 const uiValue = value.uiValue;
    value.uiValue = arRetValue.uiValue;
    arRetValue.uiValue = uiValue;

    BSScript_Variable_Cleanup(value);

    return true;
}
}   // namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_BGSListForm

// @f4 0x1413caf40  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_TESForm {
class TESObjectREFR;
class TESForm;

namespace BSScript {

class IVirtualMachine;
namespace Internal { class VirtualMachine; }

struct StaticFunctionTag
{
};

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    uintptr_t uiRawType;
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup();
};

}   // namespace BSScript

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> (src: PC_PDB_2019)
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);

namespace BSScript {

// src: PC_PDB_2019 (BSScript::NativeFunction5<Base, R, A1..A5>)
template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

    template <class T1, class T2, class T3, class T4, class T5, class T6, int N, class Dummy>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, R (*apStub)(IVirtualMachine*, unsigned int, void*, A1, A2, A3, A4, A5),
                             A1 p1, A2 p2, A3 p3, A4 p4, A5 p5,
                             Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue);
    };
};

}   // namespace BSScript

class BSScript::IVirtualMachine
{
};

class BSScript::Internal::VirtualMachine : public BSScript::IVirtualMachine
{
};

// src: PC_PDB_2019 0x1413caf40
// Calls the static native function and stores its result in the return variable.
template <>
template <>
bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float>::StubHandler<
    TESObjectREFR*, TESForm*, float, float, float, float, 1,
    BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float>::DummyStruct>::
    CallStub(Variable&, TESObjectREFR* (*apStub)(IVirtualMachine*, unsigned int, void*, TESForm*, float, float, float, float),
             TESForm* p1, float p2, float p3, float p4, float p5, Internal::VirtualMachine* apVM, unsigned int auiStackID,
             Variable& arRetValue)
{
    Variable kResult = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings(apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5), *apVM);
    arRetValue = static_cast<Variable&&>(kResult);
    return true;
}
}   // namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_TESForm

// @f4 0x1413caff0  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_ActorValueInfo {
typedef uint64_t (*HelperCallback_15)(uint64_t, uint32_t, uint32_t);
uint64_t BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameBindings(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Variable_Cleanup(uint64_t, uint64_t);

uint8_t BSScript_NativeFunction0_StubHandler_CallStub_ActorValueInfo(uint64_t arg1, uint64_t apStub, uint64_t apVM, uint64_t auiStackID, uint64_t arRetValue)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback_15>(apStub)(apVM, static_cast<uint32_t>(auiStackID), 0);
    BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameBindings(reinterpret_cast<uintptr_t>(&localState1), callResult1, apVM);
    const uint64_t value12 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arRetValue);
    *reinterpret_cast<uint64_t*>(arRetValue) = value12;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arRetValue + 0x8);
    localState1.value1 = value4;
    const uint64_t value22 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arRetValue + 0x8) = value22;
    BSScript_Variable_Cleanup(reinterpret_cast<uintptr_t>(&localState1), arRetValue);
    return 1;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_ActorValueInfo

// @f4 0x1413cb050  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_ArrayWrapper {

extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

// The variable a native function returns: destroyed when the call's temporary ends.  src: reasoned
struct ReturnedVariable : PapyrusVariable
{
    ~ReturnedVariable() { BSScript_Variable_Cleanup(this); }
};

// Copies a value into the result slot (swap with a fresh copy; the old result is destroyed).  src: reasoned
__forceinline void PackVariable(PapyrusVariable* result, const PapyrusVariable& value)
{
    PapyrusVariable copy;
    BSScript_Variable_Assign(&copy, &value);
    PapyrusVariable packed;
    BSScript_Variable_Assign(&packed, &copy);
    BSScript_Variable_Cleanup(&copy);
    uint64_t swapped = result->rawType;
    result->rawType = packed.rawType;
    packed.rawType = swapped;
    swapped = packed.value;
    packed.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&packed);
}

typedef ReturnedVariable (*NativeFunction)(void* vm, uint32_t stackID, void* base);

// src: reasoned name (calls the static native function pointer with no base object and moves the variable it returns into the result)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    PackVariable(arRetValue, apStub(apVM, auiStackID, 0));
    return true;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_ArrayWrapper

// @f4 0x1413cb1a0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_int_1 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_int_1

// @f4 0x1413cb250  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_float_1 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, float second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* p1, float p2, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_float_1

// @f4 0x1413cb300  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSSoundDescriptorForm {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_BGSSoundDescriptorForm: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSSoundDescriptorForm(ItemSource*, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSSoundDescriptorForm

// @f4 0x1413cb3b0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_int {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, uint32_t first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, uint32_t p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_int

// @f4 0x1413cb460  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_1_BGSGameBindings_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, uint32_t first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, uint32_t p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_1_BGSGameBindings_2

// @f4 0x1413cb510  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_bool_1_BGSGameBindings {
// BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, bool>::StubHandler<
//     void, unsigned int, bool, 1, ...>::CallStub  // src: PDB 1.10.155
//
// The call stub of a static script function that takes an unsigned int and a bool and returns void.
// It runs the marshalled native function and returns "none" as the script result.

namespace BSScript
{
	class Variable;
}

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* a_var);
// BSScript::Variable::Assign  // src: PDB 1.10.155
void BSScript_Variable_Assign(BSScript::Variable* a_lhs, const BSScript::Variable* a_rhs);
// atexit  // src: PDB 1.10.155
int atexit_atonexit(void (*a_destructor)());
// dynamic atexit destructor of the shared none value  // src: PDB 1.10.155
void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace BSScript
{
	class IComplexType;
	class IVirtualMachine;

	// A script value's type tag: a built-in type or a complex type pointer.  // src: PDB 1.10.155
	class TypeInfo
	{
	public:
		enum RawType : unsigned int
		{
			kNone = 0
		};

		union UData
		{
			RawType eRawType;
			IComplexType* pComplexTypeInfo;
		};

		UData uData;  // 00
	};

	// One script value: its type tag and a 64-bit payload.  // src: PDB 1.10.155
	class Variable
	{
	public:
		TypeInfo VarType;           // 00
		unsigned __int64 uiValue;   // 08
	};
}

extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;   // the shared "none" value
extern unsigned BSScript_Variable_QNoneValue_local_static_guard;             // its initialization guard

// The native function as the virtual machine calls it.
typedef void (*StubFunction)(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apContext,
	unsigned int uiArg, bool bArg);

char BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_bool_1_BGSGameBindings(void* pFormal, StubFunction apStub, unsigned int p1, bool p2, BSScript::IVirtualMachine* apVM,
	unsigned int auiStackID, BSScript::Variable* arRetValue)
{
	apStub(apVM, auiStackID, nullptr, p1, p2);

	// The shared none value is built on first use.
	if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
	{
		BSScript_Variable_QNoneValue_local_static_guard |= 1;
		BSScript_Variable_QNoneValue_noneVar.VarType.uData.pComplexTypeInfo = nullptr;
		BSScript_Variable_QNoneValue_noneVar.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
		BSScript_Variable_QNoneValue_noneVar.uiValue = 0;
		atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
	}

	// Clear the caller's result slot and hand the none value to it.
	BSScript::Variable result;
	result.VarType.uData.pComplexTypeInfo = nullptr;
	result.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
	result.uiValue = 0;
	BSScript_Variable_Assign(&result, &BSScript_Variable_QNoneValue_noneVar);

	BSScript::TypeInfo savedType = result.VarType;
	result.VarType = arRetValue->VarType;
	arRetValue->VarType = savedType;
	unsigned __int64 savedValue = result.uiValue;
	result.uiValue = arRetValue->uiValue;
	arRetValue->uiValue = savedValue;

	BSScript_Variable_Cleanup(&result);
	return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_bool_1_BGSGameBindings

// @f4 0x1413cb5c0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_float_BGSGameBindings {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, float first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, float p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_float_BGSGameBindings

// @f4 0x1413cb670  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_float {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, float first, float second, float third);

// src: reasoned name (calls the static native function pointer with no base object and 3 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, float p1, float p2, float p3, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2, p3);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_float

// @f4 0x1413cb730  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Actor_1 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Actor_1: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Actor_1(ItemSource*, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1);
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Actor_1

// @f4 0x1413cb7e0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_ActorValueInfo {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_ActorValueInfo

// @f4 0x1413cb890  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSCameraShot {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_BGSCameraShot: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSCameraShot(ItemSource*, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSCameraShot

// @f4 0x1413cb940  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second, void* third, void* fourth, void* fifth);

// src: reasoned name (calls the static native function pointer with no base object and 5 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* p1, uint32_t p2, void* p3, void* p4, void* p5, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_1

// @f4 0x1413cba20  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_float_1 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, float second, float third);

// src: reasoned name (calls the static native function pointer with no base object and 3 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* p1, float p2, float p3, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2, p3);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_TESObjectREFR_float_1

// @f4 0x1413cbae0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_bool_1_BGSGameBindings_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, bool first, bool second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, bool p1, bool p2, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_bool_1_BGSGameBindings_2

// @f4 0x1413cbb90  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_bool_1 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, bool first, bool second, float third, float fourth, bool fifth);

// src: reasoned name (calls the static native function pointer with no base object and 5 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, bool p1, bool p2, float p3, float p4, bool p5, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_bool_1

// @f4 0x1413cbc80  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_bool_1 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, bool first, bool second, bool third);

// src: reasoned name (calls the static native function pointer with no base object and 3 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, bool p1, bool p2, bool p3, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2, p3);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_bool_1

// @f4 0x1413cbd40  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_bool_1 {
extern "C" {
    uint32_t BSScript_TypeInfo_GetRawType(const void* var);
    void BSScript_Variable_Cleanup(void* var);
}

struct TypeInfo {
    uint64_t raw;
    TypeInfo(uint32_t t = 0) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = t; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;

    Variable(TypeInfo t) : type(t), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other) {
        TypeInfo t = type;
        uint64_t v = value;
        type = other.type;
        other.type = t;
        value = other.value;
        other.value = v;
    }
};

// Invokes a native static script function and packs its return value into outResult.
// src: PC_PDB_2019 0x1413cbd40
bool CallStub(
    Variable& self,
    bool (*apStub)(void*, uint32_t, void*),
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    (void)self;
    bool ret = apStub(apVM, auiStackID, nullptr);
    Variable temp(TypeInfo(5));
    if (BSScript_TypeInfo_GetRawType(&temp) == 5) {
        temp.value = ret ? 1ull : 0ull;
    }
    temp.Swap(arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_bool_1

// @f4 0x1413cbeb0  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_float_1 {
// A value's type: a small type code, or a pointer to a complex type.
union TypeInfo
{
    TypeInfo() {}
    TypeInfo(uint32_t code)
    {
        raw = 0;
        this->code = code;
    }

    uint32_t code;
    uint64_t raw;
};

struct Variable
{
    uint32_t BSScript_TypeInfo_GetRawType() const; // the type code

    void SetBool(bool flag)
    {
        if (BSScript_TypeInfo_GetRawType() == 5)
        {
            value = flag;
        }
    }
    void BSScript_Variable_Cleanup();           // destructor

    TypeInfo type;  // 0x00
    uint64_t           value; // 0x08
};

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

typedef uint8_t (*Getter)(void* object, uint32_t index, void* unk, float argument);

struct Owner
{
    bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_float_1(Getter getter, float argument, void* object, uint32_t index, Variable* result);
};

// Calls the getter and returns its answer as a boolean script variable.
bool Owner::BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_float_1(Getter apStub, float p1, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    uint8_t answer = apStub(apVM, auiStackID, NULL, p1);
    Variable variable;
    variable.type = TypeInfo(5);
    variable.value = 0;
    variable.SetBool(answer != 0);
    Swap(variable.type, arRetValue->type);
    Swap(variable.value, arRetValue->value);
    variable.BSScript_Variable_Cleanup();
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_float_1

// @f4 0x1413cbf50  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_PlayBinkFunctor {
// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString() throw();  // Q14: The movie name is default-constructed without an exception cleanup.
    ~BSFixedString();

private:
    const char* data;  // src: reasoned from the interned string handle
};

// src: PC_PDB_2019 0x1413cbf50
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }

    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && ptr->DecRefCount() == 0)
            delete ptr;
    }
};

// src: PC_PDB_2019 0x1413cbf50
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* ptr) : pPtr(ptr)
    {
        RefCountPolicy::Acquire(pPtr);
    }

    ~BSTSmartPointer()
    {
        RefCountPolicy::Release(pPtr);
    }

    BSTSmartPointer& operator=(T* ptr)
    {
        BSTSmartPointer replacement(ptr);
        if (pPtr != replacement.pPtr)
            std::swap(pPtr, replacement.pPtr);
        return *this;
    }

private:
    T* pPtr;
};

// src: RTTI
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;  // src: reasoned from intrusive ownership
};

namespace BSScript
{
class IVirtualMachine;  // src: PC_PDB_2019 script binding parameters
}

namespace GameScript
{
// src: RTTI
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : stackID(0) {}
    virtual ~DelayFunctor();

private:
    unsigned int stackID;  // src: reasoned from the stored script state
};

namespace
{
// src: reasoned from the movie name and playback options
struct BinkPlaybackRequest
{
    BinkPlaybackRequest() : stackID(0) {}

    BSFixedString movieName;
    unsigned int stackID;
    bool interruptible;
    bool muteAudio;
    bool muteMusic;
    bool letterbox;
    bool suspendOverlays;
};

// src: RTTI
class PlayBinkFunctor : public DelayFunctor
{
public:
    PlayBinkFunctor() : virtualMachine(0) {}
    virtual ~PlayBinkFunctor();

    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    void operator delete(void* ptr)
    {
        MemoryManager::Instance().Deallocate(ptr, false);
    }

private:
    BinkPlaybackRequest playback;             // src: reasoned from the script binding arguments
    BSScript::IVirtualMachine* virtualMachine;  // src: reasoned from the latent script call
};
}

// src: RTTI
class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

// src: RTTI
template <class T, int TypeID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x1413cbf50
template <>
void ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new PlayBinkFunctor;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_PlayBinkFunctor

// @f4 0x1413cc010  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_TESForm_CreateVarFromValue_BGSGameBindings {
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(void* apThis);

void* BSScript_TypeTraits_TESForm_CreateVarFromValue_BGSGameBindings(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_CreateVarFromValue_BGSGameBindings

// @f4 0x1413cc030  bsscript/bsscripttypetraitsobject.inl:433
namespace ns_BSScript_TypeTraits_ActorValueInfo_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameBindings(void* apThis);

void* BSScript_TypeTraits_ActorValueInfo_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameBindings(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_ActorValueInfo_CreateVarFromValue

// @f4 0x1413cc050  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSGameBindings {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x62)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x62u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x62u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSGameBindings

// @f4 0x1413cc110  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSCameraShot_ExtractFromVariable {
namespace BSScript
{
    class Object
    {
    public:
        uint64_t BSScript_Object_GetHandle();  // reads the bound handle under the object's lock
    };

    struct ObjectPointer
    {
        Object* object;
    };

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t type, uint64_t handle);
        virtual bool Unk02();
        virtual bool IsHandleObjectAvailable(uint64_t handle);
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void* GetObjectForHandle(uint32_t type, uint64_t handle);
    };

    class Variable
    {
    public:
        uint32_t BSScript_TypeInfo_GetRawType() const;              // raw type
        const ObjectPointer& BSScript_Variable_AsObjectReference() const;  // bound object (empty pointer when not an object)

        bool IsObject() const { return BSScript_TypeInfo_GetRawType() == 1; }
    };
}

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;  // the script object handle policy

// Returns the game object of handle type 0x63 bound to a script variable, or null when the variable holds
// no object, its handle is of another type, or the handle's object is not available.
void* BSScript_TypeTraits_BGSCameraShot_ExtractFromVariable(const BSScript::Variable* akVar)
{
    BSScript::Object* object = 0;
    bool valid = akVar->IsObject();
    if (valid)
    {
        object = akVar->BSScript_Variable_AsObjectReference().object;
        if (!object)
            valid = false;
    }
    if (valid)
    {
        if (BSScript_Object_pHandlePolicy->HandleIsType(0x63, object->BSScript_Object_GetHandle()))
        {
            BSScript::Object* bound = akVar->BSScript_Variable_AsObjectReference().object;
            if (bound)
            {
                uint64_t handle = bound->BSScript_Object_GetHandle();
                if (BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(handle))
                    return BSScript_Object_pHandlePolicy->GetObjectForHandle(0x63, handle);
            }
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_BGSCameraShot_ExtractFromVariable

// @f4 0x1413cc1d0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSListForm_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x5e)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x5eu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x5eu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSListForm_ExtractFromVariable

// @f4 0x1413cc290  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x84)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x84u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x84u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable

// @f4 0x1413cc370  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_GetErrorMsg {
void BSFixedString_ctor_char(char**, char*);
void atexit_atonexit(char*);
void BSFixedString_operator_assign(char*, char*);
extern char atexit_BSFixedString_QEmptyString_empty_address[];
extern char str_empty[];
extern char* BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_GetErrorMsg(char* self, char* arMessage)
{
    uint32_t value1 = BSFixedString_QEmptyString_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        BSFixedString_QEmptyString_local_static_guard = value2;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    char* value6 = BSFixedString_QEmptyString_empty;
    char* value7 = *reinterpret_cast<char**>((self + 0x10));
    if (value7 == value6) {
        char* value8 = *reinterpret_cast<char**>((self + 0x8));
        char* value9 = *reinterpret_cast<char**>(value8);
        BSFixedString_operator_assign((self + 0x10), value9);
    }
    BSFixedString_operator_assign(arMessage, (self + 0x10));
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5d7495b6_GetErrorMsg

// @f4 0x1413cc3f0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_ActorValueInfo_GetFromStackFrame_BGSGameBindings {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSGameBindings(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSGameBindings(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_ActorValueInfo_GetFromStackFrame_BGSGameBindings

// @f4 0x1413cc430  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSCameraShot_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSCameraShot_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSCameraShot_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSCameraShot_GetFromStackFrame

// @f4 0x1413cc470  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSListForm_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSListForm_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSListForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSListForm_GetFromStackFrame

// @f4 0x1413cc4b0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSSoundDescriptorForm_GetFromStackFrame {
// BSScript_TypeTraits_BGSSoundDescriptorForm_GetFromStackFrame: reads element a_index (part a_part) of a script array into a_out when the
// index is in range; returns null otherwise.

struct ScriptVariable;
struct ScriptVM;

struct StackFrame
{
    void* BSScript_TypeTraits_BGSSoundDescriptorForm_GetFromStackFrame(unsigned int a_index, unsigned int a_part, void* a_out);

    ScriptVM* vm;
    unsigned char pad08[0x30];
    unsigned int uiSize;
};

ScriptVariable* BSScript_Stack_GetStackFrameVariable(ScriptVM* a_vm, StackFrame* a_array, unsigned int a_index, unsigned int a_part);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(ScriptVariable* a_variable, void* a_out);

void* StackFrame::BSScript_TypeTraits_BGSSoundDescriptorForm_GetFromStackFrame(unsigned int auiIndex, unsigned int auiPageHint, void* arVM)
{
    if (auiIndex < uiSize) {
        return BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(vm, this, auiIndex, auiPageHint), arVM);
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundDescriptorForm_GetFromStackFrame

// @f4 0x1413cc4f0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_PlayBinkFunctor {
namespace GameScript {
namespace {
class PlayBinkFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kPlayBinkFunctorTypeID = 25;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<PlayBinkFunctor, kPlayBinkFunctorTypeID>*)
{
    return kPlayBinkFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_PlayBinkFunctor

// @f4 0x1413cc500  game/script/bindings/BGSGameBindings.cpp:120
namespace ns_GameScript_PlayBinkFunctor_GetType {
namespace GameScript {
namespace {
class PlayBinkFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const PlayBinkFunctor*)
{
    return 25;
}
}
}   // namespace ns_GameScript_PlayBinkFunctor_GetType

// @f4 0x1413cc510  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BSScript_StaticFunctionTag_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_int_HasStub

// @f4 0x1413cc520  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_HasStub

// @f4 0x1413cc530  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BSScript_StaticFunctionTag_Actor_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_Actor_HasStub

// @f4 0x1413cc540  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_HasStub_StaticFunctionTag_TESObjectREFR {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_StaticFunctionTag_TESObjectREFR(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_HasStub_StaticFunctionTag_TESObjectREFR

// @f4 0x1413cc550  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_HasStub_ActorValueInfo {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_ActorValueInfo(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_HasStub_ActorValueInfo

// @f4 0x1413cc560  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_HasStub_Actor {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_Actor(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_HasStub_Actor

// @f4 0x1413cc570  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_HasStub

// @f4 0x1413cc580  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_int {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_int(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_int

// @f4 0x1413cc590  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_uint_BGSGameBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_StaticFunctionTag_uint_BGSGameBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_uint_BGSGameBindings

// @f4 0x1413cc5a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_float_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_float_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_float_BSFixedString

// @f4 0x1413cc5b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_TESForm_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_StaticFunctionTag_TESForm_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_TESForm_int_HasStub

// @f4 0x1413cc5c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_BSFixedString_BGSGameBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_StaticFunctionTag_BSFixedString_BGSGameBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_BSFixedString_BGSGameBindings

// @f4 0x1413cc5d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_int_HasStub

// @f4 0x1413cc5e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_uint_BGSGameBindings_2 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_StaticFunctionTag_uint_BGSGameBindings_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_StaticFunctionTag_uint_BGSGameBindings_2

// @f4 0x1413cc5f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_float_HasStub

// @f4 0x1413cc600  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_Actor_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_void_Actor_HasStub

// @f4 0x1413cc610  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_HasStub

// @f4 0x1413cc620  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESForm_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESForm_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESForm_uint

// @f4 0x1413cc630  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_int {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_int(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_int

// @f4 0x1413cc640  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_float

// @f4 0x1413cc650  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_BGSSoundDescriptorForm {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_BGSSoundDescriptorForm(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_BGSSoundDescriptorForm

// @f4 0x1413cc660  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_uint_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_uint_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_uint_bool

// @f4 0x1413cc670  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_ActorValueInfo_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_ActorValueInfo_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_ActorValueInfo_uint

// @f4 0x1413cc680  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_BGSCameraShot {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_BGSCameraShot(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_BGSCameraShot

// @f4 0x1413cc690  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_bool

// @f4 0x1413cc6a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_StaticFunctionTag_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_float

// @f4 0x1413cc6b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_TESObjectREFR_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_StaticFunctionTag_TESObjectREFR_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_TESObjectREFR_float

// @f4 0x1413cc6c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_StaticFunctionTag_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_bool

// @f4 0x1413cc6d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction4_HasStub_StaticFunctionTag {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction4_HasStub_StaticFunctionTag(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction4_HasStub_StaticFunctionTag

// @f4 0x1413cc6e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_BGSListForm {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_BGSListForm(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_BGSListForm

// @f4 0x1413cc6f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_StaticFunctionTag_TESForm {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_StaticFunctionTag_TESForm(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_StaticFunctionTag_TESForm

// @f4 0x1413cc700  bsscript/bsscriptnativefunctionimpl.inl:160
bool BSScript_NativeFunction5_HasStub_StaticFunctionTag_uint(void* apThis)
{
	return *(void**)((unsigned char*)apThis + 0x50) != 0;
}

// @f4 0x1413cc710  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_StaticFunctionTag_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_StaticFunctionTag_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_StaticFunctionTag_bool

// @f4 0x1413cc720  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction6_HasStub_StaticFunctionTag {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction6_HasStub_StaticFunctionTag(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction6_HasStub_StaticFunctionTag

// @f4 0x1413cc730  game/script/bindings/BGSGameBindings.cpp:113
// Always true (a trivial override).
bool GameScript_PlayBinkFunctor_IsLatent()
{
    return true;
}

// @f4 0x1413cc740  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_int {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_int(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_int(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_int

// @f4 0x1413cc7a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_float {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_float(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, float>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_float(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_float

// @f4 0x1413cc800  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_StaticFunctionTag_Actor {
class Actor;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings(Actor* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    Callback function = callback;
    R value = function(arVM, auiStackID, 0);
    Variable packed = BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings(value, arVM);
    std::swap(arRetVal.type, packed.type);
    std::swap(packed.value.raw, arRetVal.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_StaticFunctionTag_Actor

// @f4 0x1413cc890  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR {
struct ScriptVM;
struct ScriptStack;
struct TESForm;

struct ScriptValue
{
    uintptr_t type;
    uintptr_t payload;
};

struct StackFrame
{
    ScriptStack* stack;
};

typedef TESForm* (*NativeCallback)(ScriptVM* vm, uint32_t stackId, void* staticTag);

uint32_t BSScript_Stack_GetPageForFrame(ScriptStack* stack, const StackFrame* frame);
void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings(ScriptValue* value, TESForm* form, ScriptVM* vm);
void BSScript_Variable_Cleanup(ScriptValue* value);

struct NativeFunction
{
    void* vtable;
    const char* functionName;
    const char* className;
    const char* stateName;
    uint64_t returnType;
    uint64_t parameterInfo[5];
    NativeCallback callback;

    bool BSScript_NativeFunction0_MarshallAndDispatch(const ScriptValue* self, ScriptVM* vm, uint32_t stackId,
                       ScriptValue& result, const StackFrame& frame);
};

bool NativeFunction::BSScript_NativeFunction0_MarshallAndDispatch(const ScriptValue*, ScriptVM* arVM, uint32_t auiStackID,
                                  ScriptValue& arRetVal, const StackFrame& arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame.stack, &arStackFrame);

    const NativeCallback invoke = callback;
    ScriptValue value;
    BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameBindings(&value, invoke(arVM, auiStackID, 0), arVM);
    std::swap(arRetVal.type, value.type);
    std::swap(value.payload, arRetVal.payload);
    BSScript_Variable_Cleanup(&value);
    return true;
}
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR

// @f4 0x1413cc920  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_ActorValueInfo {
class ActorValueInfo;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameBindings(const ActorValueInfo* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    Callback function = callback;
    R value = function(arVM, auiStackID, 0);
    Variable packed = BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameBindings(value, arVM);
    std::swap(arRetVal.type, packed.type);
    std::swap(packed.value.raw, arRetVal.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, const ActorValueInfo*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_ActorValueInfo

// @f4 0x1413cc9b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_ArrayWrapper_Actor {
struct ScriptStackFrameArgs
{
    void* first;
};

struct ScriptNativeCall
{
    char pad00[0x50];
    void* callback;

    bool Run(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args);
};

void BSScript_Stack_GetPageForFrame(void* first, ScriptStackFrameArgs* args);
bool BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_ArrayWrapper(void* vm, void* callback, void* stack, uint32_t stackId, void* policy);

// src: reasoned name (prepares the argument frame, then forwards to the callback dispatcher)
bool ScriptNativeCall::Run(void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, ScriptStackFrameArgs* arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame->first, arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_ArrayWrapper(arSelf, callback, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_ArrayWrapper_Actor

// @f4 0x1413cca10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_StaticFunctionTag_bool {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_bool_1(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_bool_1(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_StaticFunctionTag_bool

// @f4 0x1413cca70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_int_BSFixedString {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct StackFrame {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t uiSize;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_int_BSFixedString(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_int(NativeFunctionOwner* owner, void* arSelf, void* arVM, int32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    int32_t value = BSScript_Stack_GetPageForFrame(arStackFrame->object, arStackFrame);
    BSFixedString* name;
    if (arStackFrame->uiSize > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->object, arStackFrame, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_int_BSFixedString(arSelf, owner->handler, name, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_int_BSFixedString

// @f4 0x1413ccb40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BGSGameBindings {
// The table object the parameters come from; only the byte-typed count is read here.
// src: reasoned name
struct StackFrame
{
    void* m_pOwner;         // +0x00
    uint8_t m_unknown08[0x30];
    uint32_t m_uiCount;     // +0x38
};

// The object whose callback is invoked.  src: reasoned name
struct CallbackOwner
{
    uint8_t m_unknown00[0x50];
    void* m_pCallback;      // +0x50
};

extern "C" int BSScript_Stack_GetPageForFrame(void* owner, StackFrame* table);
extern "C" void* BSScript_Stack_GetStackFrameVariable(void* owner, StackFrame* table, uint32_t flags, int index);
extern "C" int BSScript_TypeInfo_GetRawType(void* object);
extern "C" int BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_1_BGSGameBindings(void* a, void* callback, int value, void* d, int e, void* f);

// Picks the value the callback should see from the table and forwards everything to
// the callback helper.  src: reasoned name
int BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BGSGameBindings(CallbackOwner* self, void* arSelf, void* arVM, int auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    int index = BSScript_Stack_GetPageForFrame(arStackFrame->m_pOwner, arStackFrame);
    int value;
    if (arStackFrame->m_uiCount > 0)
    {
        void* object = BSScript_Stack_GetStackFrameVariable(arStackFrame->m_pOwner, arStackFrame, 0, index);
        if (BSScript_TypeInfo_GetRawType(object) == 3)
        {
            value = *(int*)((char*)object + 8);
            value = value < 0 ? 0 : value;
        }
        else
            value = 0;
    }
    else
        value = 0;
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_1_BGSGameBindings(arSelf, self->m_pCallback, value, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BGSGameBindings

// @f4 0x1413ccbf0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_float_BSFixedString {
struct StackFrame;
struct VMState;
struct VMHandle;

// Script stack: only the argument count is read here.
struct StackFrame
{
    StackFrame* frame;
    uint8_t headerData[0x30];
    uint32_t argumentCount;  // 0x38
};

// Native function binding taking one string argument; the native callback sits at 0x50.
struct NativeStringFunction
{
    uint8_t headerData[0x50];
    void* callback;  // 0x50
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern FixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

uint32_t BSScript_Stack_GetPageForFrame(StackFrame* frame, StackFrame* stack);
void* BSScript_Stack_GetStackFrameVariable(StackFrame* frame, StackFrame* stack, uint32_t index, uint32_t offset);
FixedString* BSScript_Variable_AsStringReference(void* variable);
void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_float_BSFixedString(VMState* vm, void* callback, FixedString* argument, VMHandle* handle, uint32_t stackID, void* result);

// Call: unpacks the string argument (or an empty string when none was passed) and invokes the callback.
bool BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_float(NativeStringFunction* function, VMState* arSelf, VMHandle* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t offset = BSScript_Stack_GetPageForFrame(arStackFrame->frame, arStackFrame);
    FixedString* argument;
    if (arStackFrame->argumentCount > 0)
    {
        argument = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->frame, arStackFrame, 0, offset));
    }
    else
    {
        argument = &BSFixedString_QEmptyString_empty;
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
        }
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_float_BSFixedString(arSelf, function->callback, argument, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_float_BSFixedString

// @f4 0x1413cccc0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESForm_int {
class TESForm;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline int UnpackInt(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 3 ? variable->value.i : 0;
}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(TESForm* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Reads the arguments, calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    Callback function = callback;
    R value = function(arVM, auiStackID, 0, arg1);
    Variable packed = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(value, arVM);
    std::swap(arRetVal.type, packed.type);
    std::swap(packed.value.raw, arRetVal.value.raw);
    return true;
}

template bool NativeFunction1<BSScript::StaticFunctionTag, TESForm*, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESForm_int

// @f4 0x1413ccd90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BSFixedString_BGSGameBindings {
class BSFixedString;
class Variable;
class Stack;
class VirtualMachine;

struct StackFrame {
    Stack* parent;
    uint8_t unk08[0x30];
    uint32_t argCount;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*func)());
void BSFixedString_ctor_char(BSFixedString* string, const char* text);

uint32_t BSScript_Stack_GetPageForFrame(Stack* stack, StackFrame* frame);
Variable* BSScript_Stack_GetStackFrameVariable(Stack* stack, StackFrame* frame, uint32_t index, uint32_t offset);
BSFixedString* BSScript_Variable_AsStringReference(Variable* variable);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_BSFixedString_BGSGameBindings(VirtualMachine* vm, void* callback, BSFixedString* arg, void* registry, uint32_t stackID, void* result);

struct NativeFunction {
    uint8_t unk00[0x50];
    void* callback;
    bool BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BSFixedString_BGSGameBindings(VirtualMachine* vm, void* registry, uint32_t stackID, void* result, StackFrame* frame);
};

// Unpacks the string argument (or an empty string when none was passed) and calls the native callback.
bool NativeFunction::BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BSFixedString_BGSGameBindings(VirtualMachine* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t offset = BSScript_Stack_GetPageForFrame(arStackFrame->parent, arStackFrame);
    BSFixedString* arg;
    if (arStackFrame->argCount > 0) {
        arg = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->parent, arStackFrame, 0, offset));
    } else {
        arg = &BSFixedString_QEmptyString_empty;
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_BSFixedString_BGSGameBindings(arSelf, callback, arg, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BSFixedString_BGSGameBindings

// @f4 0x1413cce60  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_int {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline int UnpackInt(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 3 ? variable->value.i : 0;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_int(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, int>::Callback callback, int arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_int(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_int

// @f4 0x1413ccf00  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BGSGameBindings_2 {
struct Stack;
struct VM;
struct StaticFunctionTag;
struct NativeFunction;

struct Variable
{
    uint64_t type;
    int32_t integer;
};

struct StackFrame
{
    Stack* stack;
    StackFrame* previous;
    NativeFunction* function;
    void* objectType;
    uint64_t instruction;
    uint64_t selfValue[2];
    uint32_t argumentCount;
};

typedef void (*NativeCallback)(VM* vm, uint32_t stackId, StaticFunctionTag* tag, uint32_t argument);

struct NativeFunction
{
    const void* dispatch;
    uint64_t functionMetadata[9];
    NativeCallback callback;

    bool BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BGSGameBindings_2(Variable* self, VM* vm, uint32_t stackId, Variable* result, StackFrame* frame);
};

uint32_t BSScript_Stack_GetPageForFrame(Stack* stack, StackFrame* frame);
Variable* BSScript_Stack_GetStackFrameVariable(Stack* stack, StackFrame* frame, uint32_t argument, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const Variable* value);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_1_BGSGameBindings_2(Variable* self, NativeCallback callback, uint32_t argument,
                   VM* vm, uint32_t stackId, Variable* result);

inline uint32_t ReadUnsignedArgument(StackFrame* frame)
{
    const uint32_t page = BSScript_Stack_GetPageForFrame(frame->stack, frame);
    if (frame->argumentCount > 0)
    {
        const Variable* argument = BSScript_Stack_GetStackFrameVariable(frame->stack, frame, 0, page);
        if (BSScript_TypeInfo_GetRawType(argument) == 3)
        {
            const int32_t value = argument->integer;
            return value < 0 ? 0 : value;
        }
    }
    return 0;
}

bool NativeFunction::BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BGSGameBindings_2(Variable* arSelf, VM* arVM, uint32_t auiStackID,
                                  Variable* arRetVal, StackFrame* arStackFrame)
{
    const uint32_t argument = ReadUnsignedArgument(arStackFrame);
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_1_BGSGameBindings_2(arSelf, callback, argument, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BGSGameBindings_2

// @f4 0x1413ccfb0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_float_BGSGameBindings {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_float_BGSGameBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_float_BGSGameBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_float_BGSGameBindings

// @f4 0x1413cd050  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_Actor {
class Actor;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Actor_1(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_Actor_1(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_Actor

// @f4 0x1413cd0f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_bool_float {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_float_1(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_float_1(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, bool, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_bool_float

// @f4 0x1413cd190  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_TESForm {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(Variable* out, void* obj, void* vm);
void BSScript_Variable_Cleanup(Variable* var);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline uint32_t UnpackUInt(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        const Variable* v = BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx);
        if (BSScript_TypeInfo_GetRawType(v) == 3) {
            int32_t raw = v->intVal;
            return raw < 0 ? 0 : static_cast<uint32_t>(raw);
        }
    }
    return 0;
}

typedef void* (*CbFn)(void*, uint32_t, void*, uint32_t, const BSFixedString*);
static inline bool CallDirectObj(
    CbFn fn,
    uint32_t a0,
    const BSFixedString* a1,
    void* vm,
    uint32_t stackId,
    Variable& outResult)
{
    void* ret = fn(vm, stackId, 0, a0, a1);
    Variable tmp;
    BSScript_Internal_CreateVarFromValue_TESForm_BGSGameBindings(&tmp, ret, vm);
    uint64_t t0 = outResult.type;
    outResult.type = tmp.type;
    tmp.type = t0;
    uint64_t t1 = tmp.raw;
    tmp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&tmp);
    return true;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413cd190
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    uint32_t a0 = UnpackUInt(arStackFrame, 0, baseIdx);
    const BSFixedString* a1 = UnpackString(arStackFrame, 1, baseIdx);
    return CallDirectObj(reinterpret_cast<CbFn>(this->callback), a0, a1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_TESForm

// @f4 0x1413cd2d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_BSFixedString_int {
struct StackFrame {
    void* node;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

struct SourceObject {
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
    void* unk50;
};

struct ResultObject {
    uint64_t unk00;
    uint32_t value;
};

extern unsigned char BSFixedString_QEmptyString_empty[];
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();
extern "C" int __cdecl atexit(void (*)(void));

uint32_t BSScript_Stack_GetPageForFrame(void* node, StackFrame* ctx);
void* BSScript_Stack_GetStackFrameVariable(void* node, StackFrame* ctx, uint32_t index, uint32_t value);
void* BSScript_Variable_AsStringReference(void* obj);
void BSFixedString_ctor_char(void* str, const char* text);
uint32_t BSScript_TypeInfo_GetRawType(void* obj);
bool BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_int(void* target, void* field, void* text, uint32_t extra, uint64_t third, uint32_t fourth, void* fifth);

bool BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_int(SourceObject* source, void* arSelf, uint64_t arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(arStackFrame->node, arStackFrame);
    void* text;
    if (arStackFrame->count > 0) {
        text = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->node, arStackFrame, 0, index));
    } else {
        uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
        text = BSFixedString_QEmptyString_empty;
        if ((flags & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard = flags | 1;
            BSFixedString_ctor_char(text, (const char*)str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
    }
    uint32_t extra;
    if (arStackFrame->count > 1) {
        ResultObject* obj = (ResultObject*)BSScript_Stack_GetStackFrameVariable(arStackFrame->node, arStackFrame, 1, index);
        if (BSScript_TypeInfo_GetRawType(obj) == 3) {
            extra = obj->value;
        } else {
            extra = 0;
        }
    } else {
        extra = 0;
    }
    return BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_int(arSelf, source->unk50, text, extra, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_BSFixedString_int

// @f4 0x1413cd3e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_BSFixedString_float {
struct Holder
{
    uint8_t unk00[0x50];
    void* unk50;
};

struct StackFrame
{
    void* unk00;
    uint8_t unk08[0x30];
    uint32_t count;
};

struct Item
{
    uint64_t unk00;
    float unk08;
};

extern "C" {
extern uint8_t BSFixedString_QEmptyString_empty[];
extern int BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern uint8_t atexit_BSFixedString_QEmptyString_empty[];

uint32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* state);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* state, uint32_t flag, uint32_t index);
void* BSScript_Variable_AsStringReference(void* item);
uint32_t BSScript_TypeInfo_GetRawType(void* item);
void atexit_atonexit(void* data);
void BSFixedString_ctor_char(void* str, const char* text);
void BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_float_1(void* a, void* b, void* c, float d, uint64_t e, uint32_t f, uint64_t g);
}

extern "C" void BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_float(Holder* first, void* arSelf, void* arVM, uint32_t auiStackID, uint64_t arRetVal, StackFrame* arStackFrame)
{
    uint32_t base = BSScript_Stack_GetPageForFrame(arStackFrame->unk00, arStackFrame);
    void* name;
    if (arStackFrame->count > 0)
    {
        void* entry = BSScript_Stack_GetStackFrameVariable(arStackFrame->unk00, arStackFrame, 0, base);
        name = BSScript_Variable_AsStringReference(entry);
    }
    else
    {
        int flag = BSFixedString_QEmptyString_local_static_guard;
        name = BSFixedString_QEmptyString_empty;
        if ((flag & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = flag | 1;
            BSFixedString_ctor_char(name, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
    }

    float value;
    if (arStackFrame->count > 1)
    {
        Item* item = (Item*)BSScript_Stack_GetStackFrameVariable(arStackFrame->unk00, arStackFrame, 1, base);
        if (BSScript_TypeInfo_GetRawType(item) == 4)
            value = item->unk08;
        else
            value = 0.0f;
    }
    else
    {
        value = 0.0f;
    }

    BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_float_1(arSelf, first->unk50, name, value, (uint64_t)arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_BSFixedString_float

// @f4 0x1413cd4f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSSoundDescriptorForm {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t __fastcall BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
Variable* __fastcall BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString* __fastcall BSScript_Variable_AsStringReference(const Variable* var);
void __fastcall BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int __fastcall atexit_atonexit(void (*fn)());
void* __fastcall BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const Variable* var, void* vm);
bool __fastcall BSScript_NativeFunction2_StubHandler_CallStub_BGSSoundDescriptorForm(Variable* self, void* callback, const BSFixedString* a0, void* a1, void* vm, uint32_t stackId, Variable* outResult);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413cd4f0
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.GetParent(), &arStackFrame);

    const BSFixedString* a0;
    if (0 < arStackFrame.GetSize()) {
        a0 = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 0, baseIdx));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
        }
        a0 = &BSFixedString_QEmptyString_empty;
    }

    void* a1;
    if (1 < arStackFrame.GetSize()) {
        a1 = BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 1, baseIdx), arVM);
    } else {
        a1 = 0;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_BGSSoundDescriptorForm(&arSelf, this->callback, a0, a1, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSSoundDescriptorForm

// @f4 0x1413cd600  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_bool_BGSGameBindings {
struct Entry
{
	char pad[8];
	union {
		int32_t intValue;
		uint64_t rawValue;
	};
};

struct StackFrame
{
	void* vm;               // 0x00
	char pad08[0x38 - 8];
	uint32_t count;         // 0x38
};

struct Owner
{
	char pad[0x50];
	void* target;           // 0x50
	void BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_bool(void* a, void* b, uint32_t c, void* d, StackFrame* args);
};

uint32_t BSScript_Stack_GetPageForFrame(void* vm, StackFrame* args);
Entry* BSScript_Stack_GetStackFrameVariable(void* vm, StackFrame* args, uint32_t index, uint32_t base);
int BSScript_TypeInfo_GetRawType(Entry* entry);
void BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_bool_1_BGSGameBindings(void* a, void* target, uint32_t first, bool second, void* b, uint32_t c, void* d);

void Owner::BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_bool(void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
	uint32_t base = BSScript_Stack_GetPageForFrame(arStackFrame->vm, arStackFrame);
	uint32_t first;
	if (arStackFrame->count > 0) {
		Entry* e = BSScript_Stack_GetStackFrameVariable(arStackFrame->vm, arStackFrame, 0, base);
		if (BSScript_TypeInfo_GetRawType(e) == 3) {
			int32_t v = e->intValue;
			first = v < 0 ? 0 : v;
		} else
			first = 0;
	} else
		first = 0;
	bool second;
	if (arStackFrame->count > 1) {
		Entry* e = BSScript_Stack_GetStackFrameVariable(arStackFrame->vm, arStackFrame, 1, base);
		if (BSScript_TypeInfo_GetRawType(e) == 5)
			second = e->rawValue != 0;
		else
			second = false;
	} else
		second = false;
	BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_bool_1_BGSGameBindings(arSelf, target, first, second, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_bool_BGSGameBindings

// @f4 0x1413cd700  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_ActorValueInfo {
class ActorValueInfo;

namespace BSScript {

struct StaticFunctionTag;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        void* p;
    } value;
};

struct StackFrame {
    Stack* parent;
    uint8_t unk08[0x30];
    uint32_t argCount;
};

template <class Base, class Result, class Arg0, class Arg1> class NativeFunction2 {
public:
    typedef Result (*Callback)(Base*, Arg0, Arg1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& resultValue,
                             const StackFrame& frame) const;

    uint8_t unk00[0x50];
    Callback callback;
};

}  // namespace BSScript

using namespace BSScript;

uint32_t BSScript_Stack_GetPageForFrame(Stack* stack, const StackFrame& frame);
Variable* BSScript_Stack_GetStackFrameVariable(Stack* stack, const StackFrame& frame, uint32_t index, uint32_t offset);
ActorValueInfo* BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSGameBindings(Variable* variable, IVirtualMachine& vm);
int BSScript_TypeInfo_GetRawType(Variable* variable);
bool BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_ActorValueInfo(Variable& baseValue, NativeFunction2<StaticFunctionTag, void, ActorValueInfo*, unsigned int>::Callback callback,
                   ActorValueInfo* arg0, uint32_t arg1, IVirtualMachine& vm, uint32_t stackID, Variable& resultValue);

inline uint32_t UnpackUInt(Variable* variable) {
    if (BSScript_TypeInfo_GetRawType(variable) == 3) {
        int32_t number = variable->value.i;
        return number < 0 ? 0 : number;
    }
    return 0;
}

// src: RTTI
template <>
bool NativeFunction2<StaticFunctionTag, void, ActorValueInfo*, unsigned int>::MarshallAndDispatch(
    Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const {
    uint32_t offset = BSScript_Stack_GetPageForFrame(arStackFrame.parent, arStackFrame);
    ActorValueInfo* arg0 = arStackFrame.argCount > 0 ? BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSGameBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, arStackFrame, 0, offset), arVM) : 0;
    uint32_t arg1 = arStackFrame.argCount > 1 ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, arStackFrame, 1, offset)) : 0;

    return BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_ActorValueInfo(arSelf, callback, arg0, arg1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_ActorValueInfo

// @f4 0x1413cd7f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSCameraShot {
class BGSCameraShot;
class TESObjectREFR;

namespace BSScript
{
    struct StaticFunctionTag;
    class Variable;
    class IVirtualMachine;
    namespace Internal
    {
        class VirtualMachine;
    }
    class StackFrame;

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPage);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;          // 00
        char pad08[0x30];         // 08
        unsigned int uiSize;      // 38
    };

    template <typename T>
    struct TypeTraits
    {
        static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    };

    template <typename Tag, typename Ret, typename A1, typename A2>
    class NativeFunction2
    {
    public:
        struct DummyStruct;
        typedef Ret (*StubFn)(IVirtualMachine*, unsigned int, void*, A1, A2);

        template <typename R, typename B1, typename B2, int N, typename D>
        struct StubHandler
        {
            static bool CallStub(Variable& arSelf, Ret (*apStub)(IVirtualMachine*, unsigned int, void*, B1, B2), B1 a1, B2 a2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetVal);
        };

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

        char pad08[0x48];         // 08
        StubFn pStub;             // 50
    };
}

// src: PC_PDB_2019 0x1413cd7f0
bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BGSCameraShot*, TESObjectREFR*>::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    unsigned int auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    BGSCameraShot* a1 = (arStackFrame.uiSize > 0)
        ? TypeTraits<BGSCameraShot*>::ExtractFromVariable(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage), (IVirtualMachine&)arVM)
        : 0;

    TESObjectREFR* a2 = (arStackFrame.uiSize > 1)
        ? TypeTraits<TESObjectREFR*>::ExtractFromVariable(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage), (IVirtualMachine&)arVM)
        : 0;

    return StubHandler<void, BGSCameraShot*, TESObjectREFR*, 1, DummyStruct>::CallStub(arSelf, pStub, a1, a2, &arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSCameraShot

// @f4 0x1413cd8d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_bool_BGSGameBindings_2 {
// src: PC_PDB_2019 0x1413cd8d0
// BSScript::NativeFunction2<StaticFunctionTag, void, bool, bool>::MarshallAndDispatch: reads the two bool arguments
// from the caller's stack frame (false when missing or not a bool) and runs the native through its call stub.

struct PapyrusVariable;

namespace BSScript
{
    struct StaticFunctionTag;
    class StackFrame;

    // src: PC_PDB_2019
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5
        };

        RawType GetRawType() const;

        unsigned __int64 uiRawType;
    };

    // src: PC_PDB_2019
    class Variable
    {
    public:
        TypeInfo VarType;           // 00
        unsigned __int64 uiValue;   // 08
    };

    // src: PC_PDB_2019
    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
    };

    // src: PC_PDB_2019
    class StackFrame
    {
    public:
        Stack& rkParent;            // 00
        char pad08[0x30];
        unsigned int uiSize;        // 38
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    // Unpacks a bool argument: false unless the variable really holds a bool.
    inline bool UnpackBool(const Variable& arVar)
    {
        if (arVar.VarType.GetRawType() == TypeInfo::kBool)
            return arVar.uiValue != 0;
        return false;
    }
}

namespace BSScript
{
    // Argument auiIndex of the frame as a bool (false when the frame has fewer arguments).
    inline bool GetBoolArg(const StackFrame& arStackFrame, unsigned int auiIndex, unsigned int auiPage)
    {
        if (arStackFrame.uiSize > auiIndex)
            return UnpackBool(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, auiIndex, auiPage));
        return false;
    }
}

typedef void (*NativeBoolBoolStub)(void* apSelf, unsigned int auiStackID, void* apVM, bool abArg1, bool abArg2);

// BSScript::NativeFunction2<StaticFunctionTag,void,bool,bool>::StubHandler<...>::CallStub
bool BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_bool_1_BGSGameBindings_2(void* apSelf, NativeBoolBoolStub apStub, bool abArg1, bool abArg2, void* apVM,
    unsigned int auiStackID, PapyrusVariable* apRetVal);

namespace BSScript
{
    // src: PC_PDB_2019 (only what this function uses)
    template <class Base, class R, class A1, class A2>
    class NativeFunction2
    {
    protected:
        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
            Variable& arRetVal, const StackFrame& arStackFrame) const;

    public:
        char pad08[0x48];
        NativeBoolBoolStub pStub;   // 50
    };

    template <class Base, class R, class A1, class A2>
    bool NativeFunction2<Base, R, A1, A2>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM,
        unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const
    {
        unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
        bool bArg1 = GetBoolArg(arStackFrame, 0, uiPage);
        bool bArg2 = GetBoolArg(arStackFrame, 1, uiPage);
        return BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_bool_1_BGSGameBindings_2(&arSelf, pStub, bArg1, bArg2, &arVM, auiStackID, (PapyrusVariable*)&arRetVal);
    }

    template bool NativeFunction2<StaticFunctionTag, void, bool, bool>::MarshallAndDispatch(Variable& arSelf,
        Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
        const StackFrame& arStackFrame) const;
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_bool_BGSGameBindings_2

// @f4 0x1413cd9d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_float {
struct VMArgList;

// Value cell in the frame: the type tag, then the numeric payload at +0x08.
struct VMValue {
    uint64_t tag;
    float number;
};

// Argument frame: the argument list at +0x00 and the argument count at +0x38.
struct StackFrame {
    VMArgList* argList;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t numArgs;
};

// Binding object whose pointer field at +0x50 is passed on to the implementation.
struct NativeBinding {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* target;
};

uint32_t BSScript_Stack_GetPageForFrame(VMArgList* argList, StackFrame* state);
VMValue* BSScript_Stack_GetStackFrameVariable(VMArgList* argList, StackFrame* state, uint32_t index, uint32_t offset);
uint32_t BSScript_TypeInfo_GetRawType(VMValue* value);
bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_float_1(void* context, void* target, float first, float second, float third, void* extra, uint32_t mode, void* argument);

// Reads one float argument; zero when the argument is missing or not a number.
static inline float ReadFloatArgument(StackFrame* state, uint32_t index, uint32_t offset)
{
    if (state->numArgs > index) {
        VMValue* cell = BSScript_Stack_GetStackFrameVariable(state->argList, state, index, offset);
        float result;
        if (BSScript_TypeInfo_GetRawType(cell) == 4) {
            result = cell->number;
        } else {
            result = 0.0f;
        }
        return result;
    }
    return 0.0f;
}

// Forwards three optional float arguments from the frame to the bound implementation.
bool BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag(NativeBinding* binding, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t offset = BSScript_Stack_GetPageForFrame(arStackFrame->argList, arStackFrame);
    float first = ReadFloatArgument(arStackFrame, 0, offset);
    float second = ReadFloatArgument(arStackFrame, 1, offset);
    float third = ReadFloatArgument(arStackFrame, 2, offset);
    return BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_float_1(arSelf, binding->target, first, second, third, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_float

// @f4 0x1413cdb20  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR_float {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413cdb20
template <>
bool NativeFunction3<StaticFunctionTag, void, TESObjectREFR*, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    TESObjectREFR* arg1 = TypeTraits<TESObjectREFR* >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    return StubHandler<void, TESObjectREFR*, float, float, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR_float

// @f4 0x1413cdc70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_bool {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413cdc70
template <>
bool NativeFunction3<StaticFunctionTag, void, bool, bool, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    bool arg1 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    bool arg2 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    bool arg3 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    return StubHandler<void, bool, bool, bool, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_bool

// @f4 0x1413cdda0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_StaticFunctionTag {
class Actor;

namespace BSScript
{
class IVirtualMachine;
class StackFrame;

class Variable;

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

class StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};

} // namespace Internal

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    void Swap(Variable& arOther)
    {
        TypeInfo kType = varType;
        varType = arOther.varType;
        arOther.varType = kType;
        unsigned __int64 uiValue = value.u;
        value.u = arOther.value.u;
        arOther.value.u = uiValue;
    }

    TypeInfo varType;
    union
    {
        int i;
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<float>
{
    static float ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kFloat)
            return arVar.value.f;
        return 0.0f;
    }
    static float GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0.0f;
    }
};

Variable BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings(Actor* apValue, IVirtualMachine& arVM);

// src: PC_PDB_2019 (NativeFunction4)
template <class Self, class R, class A1, class A2, class A3, class A4> class NativeFunction4
{
public:
    typedef R (*Function)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4);

    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    Function pFunction;
};

// src: PC_PDB_2019 0x1413cdda0
template <>
bool NativeFunction4<StaticFunctionTag, Actor*, float, float, float, float>::MarshallAndDispatch(Variable&, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
                                                                                               const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    float p1 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    float p2 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    float p3 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    float p4 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    Function pFunc = pFunction;
    Variable kResult(BSScript_Internal_CreateVarFromValue_Actor_BGSGameBindings(pFunc(&arVM, auiStackID, 0, p1, p2, p3, p4), arVM));
    kResult.Swap(arRetVal);
    return true;
}
} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_StaticFunctionTag

// @f4 0x1413cdf60  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_BGSListForm {
// src: PC_PDB_2019 0x1413cdf60
// BSScript::NativeFunction5<StaticFunctionTag, TESObjectREFR*, BGSListForm*, float, float, float, float>::MarshallAndDispatch

struct Stack;
struct VirtualMachine;
struct BGSListForm;
struct TESObjectREFR;

struct Variable
{
    uint64_t varType;
    union
    {
        uint64_t uiValue;
        float fValue;
    };
};

struct StackFrame
{
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    Variable self;
    uint32_t size;
    bool instructionsValid;
};

typedef TESObjectREFR* (*NativeCallback)(void* vm, uint32_t stackId, void* tag, BGSListForm* list,
                                         float a, float b, float c, float d);

uint32_t BSScript_Stack_GetPageForFrame(Stack* stack, const StackFrame* frame);
Variable* BSScript_Stack_GetStackFrameVariable(Stack* stack, const StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const Variable* value);
BGSListForm* BSScript_TypeTraits_BGSListForm_ExtractFromVariable(const Variable* value, VirtualMachine* vm);
bool BSScript_NativeFunction5_StubHandler_CallStub_BGSListForm(Variable& self, NativeCallback callback, BGSListForm* list, float a, float b, float c,
                   float d, VirtualMachine* vm, uint32_t stackId, Variable& result);

inline float FloatFromVariable(const Variable& argument)
{
    if (BSScript_TypeInfo_GetRawType(&argument) == 4)
        return argument.fValue;
    return 0.0f;
}

inline float ExtractFloat(const StackFrame& frame, uint32_t index, uint32_t page)
{
    if (frame.size > index)
        return FloatFromVariable(*BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
    return 0.0f;
}

inline BGSListForm* ExtractList(const StackFrame& frame, uint32_t index, uint32_t page, VirtualMachine& vm)
{
    if (frame.size > index)
        return BSScript_TypeTraits_BGSListForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page), &vm);
    return 0;
}

struct NativeFunction5
{
    const void* vtable;
    uint64_t metadata[9];
    NativeCallback callback;

    bool MarshallAndDispatch(Variable& arSelf, VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal,
                               const StackFrame& arStackFrame) const;
};

bool NativeFunction5::MarshallAndDispatch(Variable& arSelf, VirtualMachine& arVM, uint32_t auiStackID,
                                    Variable& arRetVal, const StackFrame& arStackFrame) const
{
    const uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSListForm* const list = ExtractList(arStackFrame, 0, page, arVM);
    const float a = ExtractFloat(arStackFrame, 1, page);
    const float b = ExtractFloat(arStackFrame, 2, page);
    const float c = ExtractFloat(arStackFrame, 3, page);
    const float d = ExtractFloat(arStackFrame, 4, page);
    return BSScript_NativeFunction5_StubHandler_CallStub_BGSListForm(arSelf, callback, list, a, b, c, d, &arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_BGSListForm

// @f4 0x1413ce130  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_StaticFunctionTag_TESForm {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413ce130
template <>
bool NativeFunction5<StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    TESForm* arg1 = TypeTraits<TESForm* >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    float arg5 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<TESObjectREFR*, TESForm*, float, float, float, float, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_StaticFunctionTag_TESForm

// @f4 0x1413ce300  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR {
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
struct StaticFunctionTag;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction5<...>::StubHandler<...>::CallStub).
bool BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_1(BSScript::Variable& arSelf, void (*apStub)(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, TESObjectREFR*, unsigned int, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*),
    TESObjectREFR* aArg1, unsigned int aArg2, TESObjectREFR* aArg3, TESObjectREFR* aArg4, TESObjectREFR* aArg5, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
        {
            int i = arVar.value.i;
            return i < 0 ? 0 : i;
        }
        return 0;
    }
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction5)
template <class Self, class R, class A1, class A2, class A3, class A4, class A5> class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4, A5);
};

// src: PC_PDB_2019 0x1413ce300
template <>
bool NativeFunction5<StaticFunctionTag, void, TESObjectREFR*, unsigned int, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    Stack* pStack = arStackFrame.pParent;
    unsigned int uiPage = pStack->GetPageForFrame(&arStackFrame);
    TESObjectREFR* p1 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    unsigned int p2 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    TESObjectREFR* p4 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    TESObjectREFR* p5 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 4, uiPage, arVM);
    return BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_1(arSelf, pStub, p1, p2, p3, p4, p5, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_StaticFunctionTag_TESObjectREFR

// @f4 0x1413ce490  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_StaticFunctionTag_bool {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413ce490
template <>
bool NativeFunction5<StaticFunctionTag, void, bool, bool, float, float, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    bool arg1 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    bool arg2 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    bool arg5 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<void, bool, bool, float, float, bool, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_StaticFunctionTag_bool

// @f4 0x1413ce660  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction6_MarshallAndDispatch_StaticFunctionTag {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t __fastcall BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
Variable* __fastcall BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString* __fastcall BSScript_Variable_AsStringReference(const Variable* var);
void __fastcall BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int __fastcall atexit_atonexit(void (*fn)());
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const Variable* var);
bool __fastcall BSScript_NativeFunction6_StubHandler_CallStub_StaticFunctionTag(Variable* self, void* callback, const BSFixedString* a0, bool a1, bool a2, bool a3, bool a4, bool a5, void* vm, uint32_t stackId, Variable* outResult);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
}

static inline bool UnpackBool(const Variable* var) {
    if (BSScript_TypeInfo_GetRawType(var) == 5) {
        return var->raw != 0;
    }
    return false;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413ce660
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.GetParent(), &arStackFrame);

    const BSFixedString* a0;
    if (0 < arStackFrame.GetSize()) {
        a0 = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 0, baseIdx));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
        }
        a0 = &BSFixedString_QEmptyString_empty;
    }

    bool a1;
    if (1 < arStackFrame.GetSize()) {
        a1 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 1, baseIdx));
    } else {
        a1 = false;
    }

    bool a2;
    if (2 < arStackFrame.GetSize()) {
        a2 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 2, baseIdx));
    } else {
        a2 = false;
    }

    bool a3;
    if (3 < arStackFrame.GetSize()) {
        a3 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 3, baseIdx));
    } else {
        a3 = false;
    }

    bool a4;
    if (4 < arStackFrame.GetSize()) {
        a4 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 4, baseIdx));
    } else {
        a4 = false;
    }

    bool a5;
    if (5 < arStackFrame.GetSize()) {
        a5 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 5, baseIdx));
    } else {
        a5 = false;
    }

    return BSScript_NativeFunction6_StubHandler_CallStub_StaticFunctionTag(&arSelf, this->callback, a0, a1, a2, a3, a4, a5, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction6_MarshallAndDispatch_StaticFunctionTag

// @f4 0x1413ce880  game/script/bindings/BGSGameBindings.cpp:954
extern char* appMain;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_FadeThenMainMenuCallback_OnFadeComplete()
{
    char* v1 = appMain;
    *((v1 + 0x25)) = 0x1;
}

// @f4 0x1413ce890  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_ActorValueInfo_QTypeInfo_BGSGameBindings {
class ObjectTypeInfo
{
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;      // 0x08
};

struct Variant
{
    explicit Variant(uint32_t t) : raw(0) { type = t; }
    Variant(const Variant& o) : raw(o.raw) {}
    union
    {
        uint64_t raw;
        uint32_t type;
    };
};

class IVirtualMachine
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual bool Get(uint32_t id, ObjectTypeInfo** out);
};

Variant BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(ObjectTypeInfo** holder, uint32_t flag);

Variant BSScript_TypeTraits_ActorValueInfo_QTypeInfo(IVirtualMachine* arVM)
{
    ObjectTypeInfo* pobjType = 0;
    bool ok = arVM->Get(0x62, &pobjType);
    Variant result = ok ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&pobjType, 0) : Variant(1);
    ObjectTypeInfo* p = pobjType;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy(1);
    return result;
}
}   // namespace ns_BSScript_TypeTraits_ActorValueInfo_QTypeInfo_BGSGameBindings

// @f4 0x1413ceb50  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_ActorValueInfo_TypeMatches_BGSGameBindings {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x62, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_ActorValueInfo_TypeMatches_BGSGameBindings

// @f4 0x1413cebb0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSCameraShot_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x63, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSCameraShot_TypeMatches

// @f4 0x1413cec10  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSListForm_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x5e, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSListForm_TypeMatches

// @f4 0x1413cec70  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSSoundDescriptorForm_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x84, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundDescriptorForm_TypeMatches

// @f4 0x1413cece0  game/script/bindings/BGSGameBindings.cpp:107
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void UI_GetMenuOpen_BSFixedString(void*, void*);
void* InterfaceStrings_QPlayBinkMenu();

void GameScript_PlayBinkFunctor_WantsRequeue()
{
    void* value = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    UI_GetMenuOpen_BSFixedString(value, InterfaceStrings_QPlayBinkMenu());
}

// @f4 0x142ad8dc0  bscore/bscoremath.h:47
extern float DEG_1_BGSGameBindings;
extern float DEG_15_BGSGameBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameBindings()
{
    DEG_15_BGSGameBindings = DEG_1_BGSGameBindings * 15.0f;
}

// @f4 0x142ad8de0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSGameBindings {
extern float DEG_TO_RAD_BGSGameBindings;
extern float DEG_1_BGSGameBindings;

void init_DEG_1_BGSGameBindings()
{
    DEG_1_BGSGameBindings = DEG_TO_RAD_BGSGameBindings;
}
}   // namespace ns_init_DEG_1_BGSGameBindings

// @f4 0x142ad8e00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameBindings, 0);
}

// @f4 0x142ad8e10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameBindings {
extern float fHk2BSScaleSC_BGSGameBindings;
extern float fBS2HkScaleSC_BGSGameBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameBindings()
{
    fBS2HkScaleSC_BGSGameBindings = 1.0f / fHk2BSScaleSC_BGSGameBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameBindings

// @f4 0x142ad8e30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameBindings {
extern float DEG_15_BGSGameBindings;
extern float fMaxAngleToConsiderForwardC_BGSGameBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameBindings()
{
    fMaxAngleToConsiderForwardC_BGSGameBindings = DEG_15_BGSGameBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameBindings

// @f4 0x142ad8e50  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSGameBindings {
extern float DEG_15_BGSGameBindings;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSGameBindings;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSGameBindings()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSGameBindings = DEG_15_BGSGameBindings;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSGameBindings

// @f4 0x142ad8e70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameBindings {
extern float DEG_1_BGSGameBindings;
extern float fSmallAngleS_BGSGameBindings;

void init_Movement_Constants_fSmallAngleS_BGSGameBindings()
{
    fSmallAngleS_BGSGameBindings = DEG_1_BGSGameBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameBindings

// @f4 0x142ad8e90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameBindings {
extern float DEG_1_BGSGameBindings;
extern float fSmallAngleSpeedS_BGSGameBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameBindings()
{
    fSmallAngleSpeedS_BGSGameBindings = DEG_1_BGSGameBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameBindings

// @f4 0x142ad8eb0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameBindings

// @f4 0x142ad8ee0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameBindings

// @f4 0x142ad8f10  game/script/bindings/BGSGameBindings.cpp:135
namespace ns_init_GameScript_sPlayBinkFunctorFactory {
extern unsigned char sPlayBinkFunctorFactory[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_GameScript_sPlayBinkFunctorFactory();

void init_GameScript_sPlayBinkFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x19, sPlayBinkFunctorFactory);
    atexit_atonexit(atexit_GameScript_sPlayBinkFunctorFactory);
}
}   // namespace ns_init_GameScript_sPlayBinkFunctorFactory

// @f4 0x142ad8f40  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameBindings

// @f4 0x142ad8f70  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameBindings

// @f4 0x142ad8fa0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameBindings

// @f4 0x142ad8fd0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameBindings

// @f4 0x142ad9000  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameBindings {
extern float fBS2HkScaleSC_BGSGameBindings;
extern float vBS2HkScaleSC_BGSGameBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSGameBindings()
{
	vBS2HkScaleSC_BGSGameBindings = fBS2HkScaleSC_BGSGameBindings;
	vBS2HkScaleSC_m128_f32_1_BGSGameBindings = fBS2HkScaleSC_BGSGameBindings;
	vBS2HkScaleSC_m128_f32_2_BGSGameBindings = fBS2HkScaleSC_BGSGameBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameBindings

// @f4 0x142ad9030  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameBindings {
extern float fHk2BSScaleSC_BGSGameBindings;
extern float vHk2BSScaleSC_BGSGameBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSGameBindings()
{
	vHk2BSScaleSC_BGSGameBindings = fHk2BSScaleSC_BGSGameBindings;
	vHk2BSScaleSC_m128_f32_1_BGSGameBindings = fHk2BSScaleSC_BGSGameBindings;
	vHk2BSScaleSC_m128_f32_2_BGSGameBindings = fHk2BSScaleSC_BGSGameBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameBindings

// @f4 0x142bf9600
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

// @f4 0x142bf96c0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameBindings

// @f4 0x142bf96d0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameBindings

// @f4 0x142bf96e0
namespace ns_atexit_GameScript_sPlayBinkFunctorFactory {
// GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>, the global factory instance.
struct PlayBinkFunctorFactory {
    const void* vtable;
};

extern const void* const GameScript_ConcreteDelayFunctorFactory_vftable_PlayBinkFunctor[]; // ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> vftable
extern PlayBinkFunctorFactory sPlayBinkFunctorFactory;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);
void GameScript_DelayFunctorFactory_dtor(PlayBinkFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<PlayBinkFunctor,25> (static initializer of the global factory instance)
void atexit_GameScript_sPlayBinkFunctorFactory()
{
    sPlayBinkFunctorFactory.vtable = GameScript_ConcreteDelayFunctorFactory_vftable_PlayBinkFunctor;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x19);
    GameScript_DelayFunctorFactory_dtor(&sPlayBinkFunctorFactory);
}
}   // namespace ns_atexit_GameScript_sPlayBinkFunctorFactory

// @f4 0x142bf9710
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameBindings

// @f4 0x142bf9720
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameBindings() { BSFixedString_dtor(&sStateVarNameC_BGSGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameBindings

// @f4 0x142bf9730
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameBindings

// @f4 0x142bf9740
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSGameBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameBindings
