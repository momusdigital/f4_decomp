// Functions of shared/tesforms/character/BGSNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "TESForm.h"
#include "shared/IFormFactory.h"

// @f4 0x14056e290  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSNote_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSNote_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSNote_lambda_3917b636_operator_call

// @f4 0x14056e2e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSNote_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSNote_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSNote_lambda_4b841932_operator_call

// @f4 0x14056e440  shared/tesforms/character/BGSNote.cpp:76
namespace ns_BGSNote_dtor {
extern "C" void TESForm_ClearData(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BGSPickupPutdownSounds_dtor(void* self);
extern "C" void TESTexture_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void TESModel_dtor(void* self);
extern "C" void TESValueForm_dtor(void* self);
extern "C" void TESWeightForm_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);

extern "C" uint8_t BGSNote_vftable_TESBoundObject[];
extern "C" uint8_t BGSNote_vftable_TESWeightForm[];
extern "C" uint8_t BGSNote_vftable_TESValueForm[];
extern "C" uint8_t BGSNote_vftable_TESModel[];
extern "C" uint8_t BGSNote_vftable_TESFullName[];
extern "C" uint8_t BGSNote_vftable_TESIcon[];
extern "C" uint8_t BGSNote_vftable_BGSPickupPutdownSounds[];
extern "C" uint8_t BaseFormComponent_vftable[];

struct BGSNote {
    uint8_t unk00[0x68];
    uint8_t unk68[0x10];
    uint8_t unk78[0x10];
    uint8_t unk88[0x30];
    uint8_t unk_b8[0x8];
    uint8_t unk_c0[0x8];
    uint8_t unk_c8[0x10];
    uint8_t unk_d8[0x18];
    uint8_t unk_f0[0x8];
};

extern "C" void BGSNote_dtor(BGSNote* self)
{
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x00) = BGSNote_vftable_TESBoundObject;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x68) = BGSNote_vftable_TESWeightForm;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x78) = BGSNote_vftable_TESValueForm;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x88) = BGSNote_vftable_TESModel;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = BGSNote_vftable_TESFullName;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xc8) = BGSNote_vftable_TESIcon;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8) = BGSNote_vftable_BGSPickupPutdownSounds;
    TESForm_ClearData(self);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xf0);
    BGSPickupPutdownSounds_dtor(reinterpret_cast<uint8_t*>(self) + 0xd8);
    TESTexture_dtor(reinterpret_cast<uint8_t*>(self) + 0xc8);
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0xc0);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = BaseFormComponent_vftable;
    TESModel_dtor(reinterpret_cast<uint8_t*>(self) + 0x88);
    TESValueForm_dtor(reinterpret_cast<uint8_t*>(self) + 0x78);
    TESWeightForm_dtor(reinterpret_cast<uint8_t*>(self) + 0x68);
    TESBoundObject_dtor(self);
}
}   // namespace ns_BGSNote_dtor

// @f4 0x14056e540  shared/tesforms/character/BGSNote.cpp:83
namespace ns_BGSNote_InitializeData {
// Sets a note form's data to its defaults: no sound, type 1, not read.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;

// src: RTTI (BGSNote)
class BGSNote
{
public:
    void InitializeData();

    unsigned char unknown000[0xF8];
    union
    {
        BGSSoundDescriptorForm* noteSound;
        size_t noteFormID;
    };
    int8_t type;
    bool hasBeenRead;
};

void BGSNote::InitializeData()
{
    type = 1;
    hasBeenRead = false;
    noteSound = 0;
}
}   // namespace ns_BGSNote_InitializeData

// @f4 0x14056e9b0  shared/tesforms/character/BGSNote.cpp:198
namespace ns_BGSNote_InitItemImpl {
// src: RTTI .?AVBGSNote@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSNote {
public:
    virtual void InitItemImpl();  // vtable slot 22
};

// Does nothing in this class.
void BGSNote::InitItemImpl()
{
}
}   // namespace ns_BGSNote_InitItemImpl

// @f4 0x14056e9c0  shared/tesforms/character/BGSNote.cpp:231
namespace ns_BGSNote_SetNoteType {
// src: PC_PDB_2019 0x14056e9c0

enum NOTE_TYPE
{
    kNoteTypeSound = 0,
    kNoteTypeVoice = 1,
    kNoteTypeProgram = 2,
    kNoteTypeScene = 3
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    const char* m_pData;
};

extern const char str_empty;
extern __declspec(thread) unsigned int etMemContextS;

// Keeps the note-array state that the type change temporarily overwrites.
struct NoteArrayState
{
    unsigned int m_uiSaved;
};

class BGSNote
{
public:
    void SetNoteType(NOTE_TYPE aeVal);

    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    uint64_t m_unkC0;
    uint64_t m_unkC8;
    uint64_t m_unkD0;
    uint64_t m_unkD8;
    uint64_t m_unkE0;
    uint64_t m_unkE8;
    BSFixedString ProgramFile;
    uint64_t uiNoteFormID;
    char cType;
    bool bHasBeenRead;
};

void BGSNote::SetNoteType(NOTE_TYPE aeVal)
{
    NoteArrayState kState;
    kState.m_uiSaved = etMemContextS;
    etMemContextS = 0x62;

    if (aeVal != cType)
        cType = (char)aeVal;

    if (cType != kNoteTypeProgram)
        ProgramFile = &str_empty;

    etMemContextS = kState.m_uiSaved;
}
}   // namespace ns_BGSNote_SetNoteType

// @f4 0x14056ea70  shared/tesforms/character/BGSNote.cpp:262
namespace ns_BGSNote_GetNoteScene {
class BGSScene;
void* TESForm_GetFormByNumericID(uint32_t id); // looks an object up by id

// Reasoned: the object for the id at 0xf8 while the mode (0x100) is 1, else NULL.
struct BGSNote
{
    void* BGSNote_GetNoteScene() const;

    uint8_t  unk000[0xf8];
    uint32_t id;   // 0xf8
    uint32_t unkFC;
    uint8_t  cType; // 0x100
};

void* BGSNote::BGSNote_GetNoteScene() const
{
    if (cType == 1)
        return TESForm_GetFormByNumericID(id);
    return NULL;
}
}   // namespace ns_BGSNote_GetNoteScene

// @f4 0x14056ea90  shared/tesforms/character/BGSNote.cpp:279
namespace ns_BGSNote_GetNoteProgram {
struct BGSNote;

struct BGSNote
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0xf];
    unsigned char cType; // +0x100
    void* GetNoteProgram();
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BGSNote::GetNoteProgram()
{
    if (cType == 2)
    {
        return &mf0;
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_BGSNote_GetNoteProgram

// @f4 0x14056eb10  shared/tesforms/character/BGSNote.cpp:297
namespace ns_BGSNote_GetNoteTerminal {
class BGSTerminal;
void* TESForm_GetFormByNumericID(uint32_t id); // looks an object up by id

// Reasoned: the object for the id at 0xf8 while the mode (0x100) is 3, else NULL.
struct BGSNote
{
    void* BGSNote_GetNoteTerminal() const;

    uint8_t  unk000[0xf8];
    uint32_t id;   // 0xf8
    uint32_t unkFC;
    uint8_t  cType; // 0x100
};

void* BGSNote::BGSNote_GetNoteTerminal() const
{
    if (cType == 3)
        return TESForm_GetFormByNumericID(id);
    return NULL;
}
}   // namespace ns_BGSNote_GetNoteTerminal

// @f4 0x14056eb30  shared/tesforms/character/BGSNote.cpp:314
class DispatchInterface_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void BGSNote_SetHasBeenRead(uint64_t self, uint64_t abRead)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x101);
    if (!(value1 == static_cast<uint8_t>(abRead))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        *reinterpret_cast<uint8_t*>(self + 0x101) = static_cast<uint8_t>(abRead);
        if (!(static_cast<uint8_t>(abRead) == 0)) {
            reinterpret_cast<DispatchInterface_1a*>(self)->Invoke(0x80000000u);
            return;
        }
        reinterpret_cast<DispatchInterface_1e*>(self)->Invoke(0x80000000u);
        return;
    }
    return;
}

// @f4 0x14056eb60  shared/tesforms/character/BGSNote.cpp:331
extern void* pPlayer_2;

void PlayerCharacter_AddNote(void*);

bool BGSNote_Activate(void*, void*, void* value3)
{
    if (value3 == pPlayer_2) {
        PlayerCharacter_AddNote(pPlayer_2);
        return true;
    }
    return false;
}

// @f4 0x14056eb90  shared/tesforms/character/BGSNote.cpp:345
namespace ns_BGSNote_LoadGame {
// Loads the note as any form; when the read change was saved, the note has been read.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer); the two change-flag fields are named in our own words
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x40];
    uint32_t changeFlags;           // 040: the changes this load restores
    uint32_t revertedChangeFlags;   // 044: the changes a revert undoes
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void LoadGame(BGSLoadFormBuffer* buffer);   // TESForm's LoadGame (src: CommonLibF4 TESForms.h)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSNote; bases TESBoundObject ... BGSPickupPutdownSounds); hasBeenRead and the change type after
// CommonLibF4 TESBoundObjects.h and TESForms.h
class BGSNote : public TESForm
{
public:
    enum
    {
        kNoteRead = 1u << 31   // CHANGE_TYPE
    };

    void LoadGame(BGSLoadFormBuffer* buffer);   // LoadGame

    unsigned char unknown020[0xE1];
    bool hasBeenRead;   // 101
};

void BGSNote::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->changeFlags & kNoteRead)
        hasBeenRead = true;
}
}   // namespace ns_BGSNote_LoadGame

// @f4 0x14056ebd0  shared/tesforms/character/BGSNote.cpp:355
struct UpdateContext
{
    unsigned char state[0x44];
    uint32_t flags;
};

struct UpdateHandler
{
    unsigned char state[0x101];
    bool active;
};

void TESForm_Revert(UpdateHandler* handler, const UpdateContext& update);

void BGSNote_Revert(UpdateHandler* handler, const UpdateContext& update)
{
    TESForm_Revert(handler, update);
    if ((update.flags & 0x80000000u) != 0)
        handler->active = false;
}

// @f4 0x14056ec10  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSNote_lambda_dd51502d_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14056ec40  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSNote_lambda_dd51502d_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14056ec80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSNote_lambda_934dd06e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSNote_lambda_934dd06e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSNote_lambda_934dd06e_operator_call

// @f4 0x14056ed00  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSNote_lambda_de2156b0_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x14056ed90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSNote_lambda_e230392e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSNote_lambda_e230392e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSNote_lambda_e230392e_operator_call

// @f4 0x14056edb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSNote_lambda_e230392e_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14056ee00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSNote_lambda_77649cd6_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSNote_lambda_77649cd6_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSNote_lambda_77649cd6_operator_call

// @f4 0x14056ee50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSNote_lambda_77649cd6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSNote_lambda_77649cd6_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSNote_lambda_77649cd6_helper_func_cdecl

// @f4 0x14056eed0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSNote_50_ctor {
class BGSNote;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSNote, 50>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(50, this);
}
}   // namespace ns_ConcreteFormFactory_BGSNote_50_ctor

// @f4 0x14056ef40  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSNote_50_dtor {
class BGSNote;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSNote, 50>::~ConcreteFormFactory()
{
    UnregisterFormFactory(50);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSNote_50_dtor

// @f4 0x14056f050
namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSNote (form type 0x32).
struct BGSNoteFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSNote_50_vftable; // ConcreteFormFactory<BGSNote, 50> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSNoteFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSNote, 50, 54, 1> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSNoteFormFactory* ConcreteObjectFormFactory_BGSNote_ScalarDeletingDestructor(BGSNoteFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSNote_50_vftable;
    IFormFactory_UnregisterFormFactory(0x32);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_scalar_deleting_dtor

// @f4 0x14056f0c0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSNote_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSNote_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSNote_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14056f120  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSNote_50_Create {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}


// BGSNote: a form class (0x108 bytes).
class BGSNote {
public:
    // BGSNote::BGSNote  // src: modding community (Buffout 4 PDB)
    TESForm* BGSNote_ctor();
};

// ConcreteFormFactory<BGSNote, 50>: makes the forms of type 50.
class BGSNoteFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSNote.
TESForm* BGSNoteFormFactory::Create()
{
    void* memory = GetMemoryManager().Allocate(0x108, 0, false);  // sizeof(BGSNote)
    if (memory) {
        return static_cast<BGSNote*>(memory)->BGSNote_ctor();
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSNote_50_Create

// @f4 0x14056f170  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSNote_50_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSNote;

const ENUM_FORM_ID kNOTE = static_cast<ENUM_FORM_ID>(0x32);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSNote, kNOTE>*)
{
    return kNOTE;
}
}   // namespace ns_ConcreteFormFactory_BGSNote_50_GetFormID

// @f4 0x14056f180  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSNote_50_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSNote_50_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSNote_50_GetFormName

// @f4 0x14056f190  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSNote;

const OBJECT_CATEGORY_TYPE kBGSNoteObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(1);
typedef ConcreteObjectFormFactory<
    BGSNote, static_cast<ENUM_FORM_ID>(0x32),
    static_cast<OBJECT_TYPE>(54), kBGSNoteObjectCategory> BGSNoteObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSNoteObjectFactory*)
{
    return kBGSNoteObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_GetObjectCategory

// @f4 0x14056f1a0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSNote_50_54_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_GetObjectName

// @f4 0x14056f1b0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSNote;

const OBJECT_TYPE kBGSNoteObjectType = static_cast<OBJECT_TYPE>(54);
typedef ConcreteObjectFormFactory<
    BGSNote, static_cast<ENUM_FORM_ID>(0x32),
    kBGSNoteObjectType, static_cast<OBJECT_CATEGORY_TYPE>(1)> BGSNoteObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSNoteObjectFactory*)
{
    return kBGSNoteObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSNote_50_54_1_GetObjectType

// @f4 0x1429d3e50  bscore/bscoremath.h:47
extern float DEG_1_BGSNote;
extern float real_41700000;
extern float DEG_15_BGSNote;

void init_DEG_15_BGSNote()
{
	DEG_15_BGSNote = real_41700000 * DEG_1_BGSNote;
}

// @f4 0x1429d3e70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSNote {
extern float DEG_TO_RAD_BGSNote;
extern float DEG_1_BGSNote;

void init_DEG_1_BGSNote()
{
    DEG_1_BGSNote = DEG_TO_RAD_BGSNote;
}
}   // namespace ns_init_DEG_1_BGSNote

// @f4 0x1429d3e90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSNote[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSNote()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSNote, 0);
}

// @f4 0x1429d3ea0  shared/tesforms/character/BGSNote.cpp:59
namespace ns_init_FutureRetroHolotapes_DO {
extern unsigned char FutureRetroHolotapes_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FutureRetroHolotapes_DO();

void init_FutureRetroHolotapes_DO()
{
    BGSDefaultObject_ctor(FutureRetroHolotapes_DO, "FutureRetroHolotapes_DO", 0x5e, "A list of holotapes that satisfy the future retro achievement.");
    atexit_atonexit(atexit_FutureRetroHolotapes_DO);
}
}   // namespace ns_init_FutureRetroHolotapes_DO

// @f4 0x1429d3ee0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSNote;
extern float fBS2HkScaleSC_BGSNote;

float init_bhkConvert_fBS2HkScaleSC_BGSNote()
{
    fBS2HkScaleSC_BGSNote = 1.0f / fHk2BSScaleSC_BGSNote;
    return 1.0f / fHk2BSScaleSC_BGSNote;
}

// @f4 0x1429d3f00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSNote {
extern float DEG_15_BGSNote;
extern float fMaxAngleToConsiderForwardC_BGSNote;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSNote()
{
    fMaxAngleToConsiderForwardC_BGSNote = DEG_15_BGSNote;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSNote

// @f4 0x1429d3f20  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSNote;
extern float fSmallAngleS_BGSNote;

void init_Movement_Constants_fSmallAngleS_BGSNote()
{
    fSmallAngleS_BGSNote = DEG_1_BGSNote;
}

// @f4 0x1429d3f40  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSNote {
extern float DEG_1_BGSNote;
extern float fSmallAngleSpeedS_BGSNote;

void init_Movement_Constants_fSmallAngleSpeedS_BGSNote()
{
    fSmallAngleSpeedS_BGSNote = DEG_1_BGSNote;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSNote

// @f4 0x1429d3f60  shared/tesforms/character/BGSNote.cpp:63
extern void* sNoteFactory;
extern void* ConcreteObjectFormFactory_BGSNote_50_54_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sNoteFactory();
int atexit_atonexit(void (*apFunc)());

void init_sNoteFactory()
{
	IFormFactory_RegisterFormFactory(0x32, &sNoteFactory);
	sNoteFactory = ConcreteObjectFormFactory_BGSNote_50_54_1_vftable;
	atexit_atonexit(atexit_sNoteFactory);
}

// @f4 0x1429d3f90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSNote {
extern float fBS2HkScaleSC_BGSNote;
extern float vBS2HkScaleSC_BGSNote;
extern float vBS2HkScaleSC_m128_f32_1_BGSNote;
extern float vBS2HkScaleSC_m128_f32_2_BGSNote;

void init_bhkConvert_vBS2HkScaleSC_BGSNote()
{
	vBS2HkScaleSC_BGSNote = fBS2HkScaleSC_BGSNote;
	vBS2HkScaleSC_m128_f32_1_BGSNote = fBS2HkScaleSC_BGSNote;
	vBS2HkScaleSC_m128_f32_2_BGSNote = fBS2HkScaleSC_BGSNote;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSNote

// @f4 0x1429d3fc0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BGSNote;
extern float vHk2BSScaleSC_BGSNote;
extern float vHk2BSScaleSC_m128_f32_1_BGSNote;
extern float vHk2BSScaleSC_m128_f32_2_BGSNote;

void init_bhkConvert_vHk2BSScaleSC_BGSNote()
{
	vHk2BSScaleSC_BGSNote = fHk2BSScaleSC_BGSNote;
	vHk2BSScaleSC_m128_f32_1_BGSNote = fHk2BSScaleSC_BGSNote;
	vHk2BSScaleSC_m128_f32_2_BGSNote = fHk2BSScaleSC_BGSNote;
}

// @f4 0x142b6d4b0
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

// @f4 0x142b6d550
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FutureRetroHolotapes_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FutureRetroHolotapes_DO() { BGSDefaultObject_dtor(&FutureRetroHolotapes_DO); }
