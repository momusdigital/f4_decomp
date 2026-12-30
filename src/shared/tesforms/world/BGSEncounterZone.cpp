// Functions of shared/tesforms/world/BGSEncounterZone in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"
#include <new>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "MemoryManager.h"
#include "TESFileContainer.h"
#include "fields/BGSLocation.h"
#include "Actor.h"
#include "types/ENCOUNTER_ZONE_GAME_DATA.h"
#include "types/BGSLocation.h"

// @f4 0x1403726a0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSEncounterZone_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1403726c0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSEncounterZone_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSEncounterZone_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140372700  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSEncounterZone_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140372710  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEncounterZone_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSEncounterZone_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSEncounterZone_lambda_3917b636_operator_call

// @f4 0x140372760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEncounterZone_lambda_4b841932_operator_call {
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

bool BGSEncounterZone_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSEncounterZone_lambda_4b841932_operator_call

// @f4 0x1403727d0  bsmain/Setting.h:704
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

int BGSEncounterZone_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x140372830  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int BGSEncounterZone_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x140372950  shared/tesforms/world/BGSEncounterZone.cpp:55
namespace ns_BGSEncounterZone_ctor {
struct BGSEncounterZone
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	volatile unsigned __int64 u20;
	volatile unsigned __int64 u28;
	volatile unsigned __int64 u30;
	volatile unsigned __int64 u38;
	volatile unsigned __int64 u40;
};
void TESForm_ctor(BGSEncounterZone* apThis);
extern void* BGSEncounterZone_vftable[];

BGSEncounterZone* BGSEncounterZone_ctor(BGSEncounterZone* apThis)
{
	TESForm_ctor(apThis);
	apThis->u1a = 0x6a;
	apThis->pVtable = BGSEncounterZone_vftable;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace ns_BGSEncounterZone_ctor

// @f4 0x1403729c0  shared/tesforms/world/BGSEncounterZone.cpp:72
namespace ns_BGSEncounterZone_InitializeData {
// Gives a new encounter zone its default data: its zone data and its game data zeroed.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TESForm;
class BGSLocation;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
struct ENCOUNTER_ZONE_DATA
{
    TESForm* zoneOwner;
    BGSLocation* location;
    int8_t ownerRank;
    int8_t minLevel;
    uint8_t flags;
    int8_t maxLevel;
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t detachTime;
    uint32_t attachTime;
    uint32_t resetTime;
    uint16_t zoneLevel;
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone
{
public:
    virtual ~BGSEncounterZone();
    void InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x18];
    ENCOUNTER_ZONE_DATA data;
    ENCOUNTER_ZONE_GAME_DATA gameData;
};

void BGSEncounterZone::InitializeData()
{
    memset(&data, 0, sizeof(data));
    memset(&gameData, 0, sizeof(gameData));
}
}   // namespace ns_BGSEncounterZone_InitializeData

// @f4 0x1403729e0  shared/tesforms/world/BGSEncounterZone.cpp:83
namespace ns_BGSEncounterZone_Load {
class BSFile;
class TESObjectCELL;
struct TESFile
{
    int32_t m_lastError;
    TESFile* pThreadSafeParent;
    unsigned long long map00,map08,map10,map18,map20,map28;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char filename[260];
    char directory[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    uint32_t m_currentform_form;
    uint32_t m_currentform_length;
    uint32_t m_currentform_flags;
    uint32_t m_currentform_iFormID;
    uint32_t m_currentform_iVersionControl;
    uint16_t m_currentform_sFormVersion;
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};


extern __declspec(thread) int etMemContextS;
struct AllocationContext{int previous;void Enter(int n){previous=etMemContextS;etMemContextS=n;}void Leave(){etMemContextS=previous;}};
struct ScratchChunk{void* data;};void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchChunk*,uint64_t,uint64_t);void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
struct ZoneData{void* owner;void* location;unsigned char rank,minimum,flags,maximum;};
struct BGSEncounterZone{void** dispatch;unsigned long long unk08,unk10,unk18;ZoneData data;bool BGSEncounterZone_Load(TESFile*);};
unsigned char TESFile_GetTESForm(TESFile*);void TESForm_LoadForm(BGSEncounterZone*,TESFile*);void TESForm_SetInitialized(BGSEncounterZone*,bool);int TESFile_GetTESChunk(TESFile*);bool TESFile_NextChunk(TESFile*);bool TESFile_GetChunkData_uint(TESFile*,void*,unsigned);void TESForm_LoadVMData(BGSEncounterZone*,TESFile*);void TESForm_LoadSoundTagComponent(BGSEncounterZone*,TESFile*);void TESFile_GetChunkDataStructStream_ENCOUNTER_ZONE_DATA(TESFile*,ZoneData*);void BGSMod_Template_Items_Load(void*,TESFile*);
// src: PC_PDB_2019 0x1403729e0
bool BGSEncounterZone::BGSEncounterZone_Load(TESFile* apFile){
 if(TESFile_GetTESForm(apFile)!=0x6a)return false;TESForm_LoadForm(this,apFile);TESForm_SetInitialized(this,false);int chunk=TESFile_GetTESChunk(apFile);
 typedef void(*Read)(BGSEncounterZone*,TESFile*);typedef void(*Name)(BGSEncounterZone*,const char*);typedef void*(*Template)(BGSEncounterZone*);
 while(chunk){switch(chunk){
 case 0x44414d56:TESForm_LoadVMData(this,apFile);break;
 case 0x444e424f:reinterpret_cast<Read>(dispatch[43])(this,apFile);break;
 case 0x44494445:{AllocationContext context;context.Enter(98);ScratchChunk buffer;MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer,apFile->m_actualChunkSize,8);char* name=(char*)buffer.data;TESFile_GetChunkData_uint(apFile,name,apFile->m_actualChunkSize);reinterpret_cast<TESForm*>(this)->SetFormEditorID(name);MemoryManager_AutoScrapBuffer_dtor(&buffer);context.Leave();break;}
 case 0x41544144:TESFile_GetChunkDataStructStream_ENCOUNTER_ZONE_DATA(apFile,&data);if(apFile->m_currentform_sFormVersion<39)data.maximum=0;break;
 case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void* t=reinterpret_cast<TESForm*>(this)->GetObjectTemplate();if(t)BGSMod_Template_Items_Load(t,apFile);break;}
 case 0x50435453:TESForm_LoadSoundTagComponent(this,apFile);break;
 case 0x4e525450:reinterpret_cast<Read>(dispatch[45])(this,apFile);break;
 }if(!TESFile_NextChunk(apFile))break;chunk=TESFile_GetTESChunk(apFile);}return true;
}
}   // namespace ns_BGSEncounterZone_Load

// @f4 0x140372bd0  shared/tesforms/world/BGSEncounterZone.cpp:120
namespace ns_BGSEncounterZone_InitItemImpl {
// Finishes initializing an encounter zone the first time: unless form flag bit 3 is already set, turns the form
// IDs stored in its owner and location slots into the forms they name, points the location back at this zone, then
// calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    TESFile* GetFile(int index);                                    // name from the shared symbol map
    static void AddCompileIndex(unsigned int& formID, TESFile* file);   // name from the shared symbol map
    static TESForm* GetFormByNumericID(uint32_t formID);
    void TESForm_SetInitialized(bool value);

    unsigned char unknown008[0x8];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

class BGSEncounterZone;

// src: RTTI (BGSLocation); zone after CommonLibF4 TESForms.h.
class BGSLocation : public TESForm
{
public:
    unsigned char unknown020[0x48];
    BGSEncounterZone* zone;
};

// src: CommonLibF4 TESForms.h
struct ENCOUNTER_ZONE_DATA
{
    TESForm* zoneOwner;
    BGSLocation* location;
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone : public TESForm
{
public:
    void InitItemImpl();

    ENCOUNTER_ZONE_DATA data;
};

void BGSEncounterZone::InitItemImpl()
{
    if (!TestFlag(3))
    {
        uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data.zoneOwner));
        if (uitempint)
        {
            TESForm::AddCompileIndex(uitempint, GetFile(-1));
            data.zoneOwner = TESForm::GetFormByNumericID(uitempint);
        }
        uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data.location));
        if (uitempint)
        {
            TESForm::AddCompileIndex(uitempint, GetFile(-1));
            data.location = dynamic_cast<BGSLocation*>(TESForm::GetFormByNumericID(uitempint));
        }
        if (data.location)
            data.location->zone = this;
        TESForm_SetInitialized(true);
    }
}
}   // namespace ns_BGSEncounterZone_InitItemImpl

// @f4 0x140372c90  shared/tesforms/world/BGSEncounterZone.cpp:160
namespace ns_BGSEncounterZone_SetDetachTime {
class BGSEncounterZone;

class BGSEncounterZone
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0x30];
	unsigned int GameData_iDetachTime;
public:
    void SetDetachTime(unsigned int auiArg1);
};

void BGSEncounterZone::SetDetachTime(unsigned int aiVal)
{
	GameData_iDetachTime = (unsigned int)aiVal;
	AddChange(0x80000000);
}
}   // namespace ns_BGSEncounterZone_SetDetachTime

// @f4 0x140372cb0  shared/tesforms/world/BGSEncounterZone.cpp:165
namespace ns_BGSEncounterZone_SetAttachTime {
struct BGSEncounterZone;

struct DisplayStateVTable
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    void (*refresh)(BGSEncounterZone* display, uint32_t changes);
};

struct BGSLocation
{
    uint64_t unidentified00;
    uint64_t SourceFiles;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t strFullName;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t pKeywordsA;
    uint64_t unidentified48;
    uint64_t pParentLoc;
    uint64_t pUnreportedCrimeFaction;
    uint64_t pMusicType;
    uint64_t pZone;
    uint64_t unidentified70;
    uint64_t unidentified78;
    uint64_t SpecialRefsA_pBuffer;
    uint64_t unidentified88;
    uint64_t unidentified90;
    uint64_t UniqueNPCsA_pBuffer;
    uint64_t unidentifieda0;
    uint64_t unidentifieda8;
    uint64_t pOverrideData;
    uint64_t NewUnloadedRefsA_pBuffer;
    uint64_t unidentifiedc0;
    uint64_t unidentifiedc8;
    uint64_t NewSpecialRefsA_pBuffer;
    uint64_t unidentifiedd8;
    uint64_t unidentifiede0;
    uint64_t spPromoteRefsTask;
    uint64_t PromotedRefsArray_pBuffer;
    uint64_t unidentifiedf8;
    uint64_t unidentified100;
    uint64_t unidentified108;
    uint64_t KeywordDataA_pBuffer;
    uint64_t unidentified118;
    uint64_t unidentified120;
    uint64_t LocLoadedLock;
    uint32_t uiLastChecked;
    uint8_t bCleared;
};

struct BGSEncounterZone
{
    DisplayStateVTable* vtable;
    uint64_t SourceFiles;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t Data_pZoneOwner;
    BGSLocation* Data_pLocation;
    uint64_t unidentified30;
    uint32_t GameData_iDetachTime;
    uint32_t GameData_iAttachTime;
    uint32_t GameData_iResetTime;
    void SetAttachTime(uint32_t value);
};


bool TESObjectCELL_CheckShouldReset(uint32_t requested, uint32_t previous, uint32_t mode);

void BGSEncounterZone::SetAttachTime(uint32_t aiVal)
{
    BGSLocation* source = Data_pLocation;
    GameData_iAttachTime = aiVal;
    if (TESObjectCELL_CheckShouldReset(aiVal, GameData_iDetachTime, source ? source->bCleared : 0))
    {
        GameData_iResetTime = aiVal;
    }
    return vtable->refresh(this, 0x80000000u);
}
}   // namespace ns_BGSEncounterZone_SetAttachTime

// @f4 0x140372d10  shared/tesforms/world/BGSEncounterZone.cpp:177
uint64_t TESObjectCELL_GetDetachTime(uint64_t);

bool BGSEncounterZone_ShouldCellRecalc(uint64_t self, uint64_t apCell)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x40);
    if (!(value1 != 0)) {
        return static_cast<bool>(0);
    }
    const uint64_t callResult1 = TESObjectCELL_GetDetachTime(apCell);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x40);
    return static_cast<uint32_t>(callResult1) < value3;
}

// @f4 0x140372d50  shared/tesforms/world/BGSEncounterZone.cpp:196
namespace ns_BGSEncounterZone_SetZoneLevel {
class BGSEncounterZone;

class BGSEncounterZone
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0x3c];
	unsigned short GameData_sZoneLevel;
public:
    void SetZoneLevel(unsigned short auiArg1);
};

void BGSEncounterZone::SetZoneLevel(unsigned short aiVal)
{
	GameData_sZoneLevel = (unsigned short)aiVal;
	AddChange(0x80000000);
}
}   // namespace ns_BGSEncounterZone_SetZoneLevel

// @f4 0x140372d70  shared/tesforms/world/BGSEncounterZone.cpp:205
namespace ns_BGSEncounterZone_GetCalcedZoneLevel {

extern Actor* pPlayer_2;
extern float fLevelScalingMult_uValue_str;


struct ENCOUNTER_ZONE_DATA {
    TESForm* owner;
    TESForm* location;
    int8_t rank;
    uint8_t minLevel;
    int8_t flags;
    uint8_t maxLevel;

    bool MatchesPlayerBelowMinimum() const { return (flags & 2) != 0; }
};


class BGSEncounterZone : public TESForm {
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;
public:
    uint16_t GetCalcedZoneLevel();
};

// src: PC_PDB_2019 0x140372d70
uint16_t BGSEncounterZone::GetCalcedZoneLevel() {
    uint16_t level = pPlayer_2->GetLevel();
    const uint16_t minimum = Data.minLevel;
    if (level < minimum) {
        if (!Data.MatchesPlayerBelowMinimum())
            level = minimum;
    } else {
        level = static_cast<uint16_t>(minimum + (level - minimum) * fLevelScalingMult_uValue_str);
    }
    if (Data.maxLevel) {
        const uint16_t maximum = Data.maxLevel;
        level = maximum < level ? maximum : level;
    }
    return level;
}
}   // namespace ns_BGSEncounterZone_GetCalcedZoneLevel

// @f4 0x140372df0  shared/tesforms/world/BGSEncounterZone.cpp:226
extern "C" uint16_t BGSEncounterZone_GetCalcedZoneLevel(void* self);

extern "C" void BGSEncounterZone_DetermineLevel(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<uint16_t*>(p + 0x44) == 0) {
        uint16_t value = BGSEncounterZone_GetCalcedZoneLevel(self);
        *reinterpret_cast<uint16_t*>(p + 0x44) = value;
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*Func)(void*, uint32_t);
        Func func = reinterpret_cast<Func>(vtable[0x68 / 8]);
        func(self, 0x80000000U);
    }
}

// @f4 0x140372e30  shared/tesforms/world/BGSEncounterZone.cpp:233
namespace ns_BGSEncounterZone_ShouldReset {
struct BGSLocation
{
    uint8_t unk000[0x134];
    uint8_t bCleared;
};

struct BGSEncounterZone
{
    uint8_t unk00[0x28];
    BGSLocation* Data_pLocation;
    uint8_t unk30[2];
    uint8_t Data_cFlags;
    uint8_t unk33[5];
    uint32_t GameData_iDetachTime;
    uint8_t unk3C[8];
    uint16_t GameData_sZoneLevel;
    bool ShouldReset();
};

struct EntryContext;

extern BGSEncounterZone* BGSEncounterZone_pNoZone;
extern EntryContext* BSTSingletonSDMBase_pinstanceS_Calendar;

uint32_t Calendar_GetHoursPassed(EntryContext* context);
bool TESObjectCELL_CheckShouldReset(uint32_t key, uint32_t value, uint8_t ownerValue);

bool BGSEncounterZone::ShouldReset()
{
    if (this != BGSEncounterZone_pNoZone)
    {
        if (Data_cFlags & 1)
            return false;
        if (GameData_sZoneLevel != 0)
        {
            uint32_t ownerValue = Data_pLocation ? Data_pLocation->bCleared : 0;
            uint32_t value = GameData_iDetachTime;
            return TESObjectCELL_CheckShouldReset(Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_Calendar), value, static_cast<uint8_t>(ownerValue));
        }
    }
    return true;
}
}   // namespace ns_BGSEncounterZone_ShouldReset

// @f4 0x140372ed0  shared/tesforms/world/BGSEncounterZone.cpp:282
namespace ns_BGSEncounterZone_SaveGame {
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint8_t* pBuffer;
    uint32_t uiSize;
    uint32_t uiPosition;

    void SaveDataEndian(const void* apData, uint32_t auiBytes, uint32_t auiCount, uint32_t auiOffset);

    template <typename T>
    void SaveData(T aValue)
    {
        uint32_t uiNewPos = uiPosition + sizeof(T);
        if (uiNewPos > uiSize)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiBytes)
    {
        if (auiBytes == 1)
            SaveData(*reinterpret_cast<const uint8_t*>(apData));
        else
            SaveDataEndian(apData, auiBytes, 1, 0);
    }

protected:
    void ExpandBuffer(uint32_t auiMinSize);
};

class TESForm;

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t unk18[3];
    uint8_t changeFlagsBytes[4];
    uint8_t unk1F[9];
    TESForm* pForm;

    uint32_t GetChangeFlags() const
    {
        return *reinterpret_cast<const uint32_t*>(changeFlagsBytes);
    }

    bool HasFlagBit1() const { return ((GetChangeFlags() >> 1) & 1) != 0; }
};

class TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    uint8_t unk08[0x18];
};

struct ENCOUNTER_ZONE_DATA
{
    uint8_t unk00[0x12];
    uint8_t cFlags;
    uint8_t unk13[5];
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t uiDetachTime;
    uint32_t uiAttachTime;
    uint32_t uiResetTime;
    uint16_t usZoneLevel;
    uint16_t usPad0E;
};

class BGSEncounterZone : public TESForm
{
public:
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140372ed0
void BGSEncounterZone::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESForm::SaveGame(apSaveGameBuffer);

    uint8_t ctempFlags;
    if (apSaveGameBuffer->HasFlagBit1())
    {
        ctempFlags = Data.cFlags & 1;
        apSaveGameBuffer->SaveData(&ctempFlags, sizeof(ctempFlags));
    }

    if (apSaveGameBuffer->GetChangeFlags() & 0x80000000)
    {
        apSaveGameBuffer->SaveDataEndian(&GameData, sizeof(GameData), 1, 0);
    }
}
}   // namespace ns_BGSEncounterZone_SaveGame

// @f4 0x140372f70  shared/tesforms/world/BGSEncounterZone.cpp:298
namespace ns_BGSEncounterZone_LoadGame {
// Loads an encounter zone from a save game: the form's own data; then, when changed, the zone flags (read and
// dropped) and the zone's game data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the change flags after CommonLibF4 TESForms.h (CHANGE_TYPE), the
// game data after CommonLibF4 TESForms.h.
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);   // reads data from the save game

    bool IsChangeBitSet(uint32_t bit) const { return ((changeFlags >> bit) & 1) != 0; }

    unsigned char unknown000[0x40];
    uint32_t changeFlags;   // the form's change flags in this save
};


// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void LoadGame(BGSLoadFormBuffer* buffer);   // TESForm::LoadGame (src: CommonLibF4 TESForms.h, slot 0x12)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone : public TESForm
{
public:
    enum
    {
        kEncounterZoneFlags = 1u << 1,
        kEncounterZoneGameData = 1u << 31
    };

    void LoadGame(BGSLoadFormBuffer* buffer);   // LoadGame (src: CommonLibF4 TESForms.h, slot 0x12)

    unsigned char unknown020[0x18];
    ENCOUNTER_ZONE_GAME_DATA gameData;
};

void BGSEncounterZone::LoadGame(BGSLoadFormBuffer* buffer)
{
    TESForm::LoadGame(buffer);
    if (buffer->IsChangeBitSet(1))   // kEncounterZoneFlags
    {
        uint8_t zoneFlags = 0;
        buffer->BGSLoadGameBuffer_LoadDataEndian(&zoneFlags, sizeof(zoneFlags), 1);
    }
    if (buffer->changeFlags & kEncounterZoneGameData)
        buffer->BGSLoadGameBuffer_LoadDataEndian(&gameData, sizeof(gameData), 1);
}
}   // namespace ns_BGSEncounterZone_LoadGame

// @f4 0x140372fe0  shared/tesforms/world/BGSEncounterZone.cpp:316
namespace ns_BGSEncounterZone_Revert {
// Reverts the form: the base form's revert; when the game-data change is among the changes reverted, the game
// data goes back to zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the change type and the game data after CommonLibF4 TESForms.h.
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x44];
    uint32_t revertedChangeFlags;   // the change flags this revert undoes
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t detachTime;
    uint32_t attachTime;
    uint32_t resetTime;
    uint16_t zoneLevel;
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void Revert(BGSLoadFormBuffer* buffer);   // TESForm::Revert (src: CommonLibF4 TESForms.h, slot 0x15)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone : public TESForm
{
public:
    enum
    {
        kEncounterZoneGameData = 1u << 31   // CHANGE_TYPE
    };

    void Revert(BGSLoadFormBuffer* buffer);   // Revert (src: CommonLibF4 TESForms.h, slot 0x15)

    unsigned char unknown020[0x18];
    ENCOUNTER_ZONE_GAME_DATA gameData;
};

void BGSEncounterZone::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::Revert(apLoadGameBuffer);
    if (apLoadGameBuffer->revertedChangeFlags & kEncounterZoneGameData)
        memset(&gameData, 0, sizeof(gameData));
}
}   // namespace ns_BGSEncounterZone_Revert

// @f4 0x140373130  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEncounterZone_lambda_3daa95ec_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSEncounterZone_lambda_3daa95ec_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSEncounterZone_lambda_3daa95ec_operator_call

// @f4 0x1403731b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEncounterZone_lambda_7a72c3aa_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSEncounterZone_lambda_7a72c3aa_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSEncounterZone_lambda_7a72c3aa_operator_call

// @f4 0x140373280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEncounterZone_lambda_1ba51813_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSEncounterZone_lambda_1ba51813_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSEncounterZone_lambda_1ba51813_operator_call

// @f4 0x1403732a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEncounterZone_lambda_1ba51813_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSEncounterZone_lambda_1ba51813_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSEncounterZone_lambda_1ba51813_helper_func_cdecl

// @f4 0x1403732f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEncounterZone_lambda_a3d59ce8_operator_call {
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

bool BGSEncounterZone_lambda_a3d59ce8_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSEncounterZone_lambda_a3d59ce8_operator_call

// @f4 0x140373340  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEncounterZone_lambda_a3d59ce8_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140373520  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLocation_DEFINED")
namespace ns_TESForm_InitItemTT_BGSLocation_TESForm_DefaultFormIDResolver_BGSLocation {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLocation_DEFINED
#define F4_FORM_REFERENCE_BGSLocation_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSLocation_TESForm_DefaultFormIDResolver_BGSLocation(FormReference<BGSLocation>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSLocation*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSLocation_TESForm_DefaultFormIDResolver_BGSLocation
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLocation_DEFINED")

// @f4 0x1403735a0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSEncounterZone_106_ctor {
class BGSEncounterZone;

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
ConcreteFormFactory<BGSEncounterZone, 106>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(106, this);
}
}   // namespace ns_ConcreteFormFactory_BGSEncounterZone_106_ctor

// @f4 0x140373680  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSLocation_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSLocation.
BGSLocation* TESForm_DefaultFormIDResolver_BGSLocation_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSLocation*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSLocation_operator_call

// @f4 0x1403736b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSEncounterZone_106_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSEncounterZone;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSEncounterZone, 106>* ConcreteFormFactory_BGSEncounterZone_106_scalar_deleting_dtor(ConcreteFormFactory<BGSEncounterZone, 106>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSEncounterZone_106_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140373720
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSEncounterZone;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSEncounterZone, 106>* ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_scalar_deleting_dtor(ConcreteFormFactory<BGSEncounterZone, 106>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140373790
namespace ns_BGSEncounterZone_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSEncounterZone, vtable slot 0 is its scalar deleting destructor)
class BGSEncounterZone
{
public:
	virtual ~BGSEncounterZone() { TESForm_dtor(this); }

	void* BGSEncounterZone_scalar_deleting_dtor(unsigned int flags);
};

void* BGSEncounterZone::BGSEncounterZone_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSEncounterZone::~BGSEncounterZone();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSEncounterZone_scalar_deleting_dtor

// @f4 0x140373800  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSEncounterZone_106_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool) throw();
class TESForm;
extern void TESForm_ctor(TESForm*) throw();
class TESFileArray;
class __declspec(novtable) TESForm {
public:
    virtual ~TESForm() throw();
    TESFileContainer SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    TESForm() { TESForm_ctor(this); }
};

struct ENCOUNTER_ZONE_DATA {
    TESForm* zoneOwner;
    BGSLocation* location;
    signed char ownerRank, minLevel;
    unsigned char flags;
    signed char maxLevel;
    ENCOUNTER_ZONE_DATA() : zoneOwner(0), location(0), ownerRank(0), minLevel(0), flags(0), maxLevel(0) {}
};
class BGSEncounterZone : public TESForm {
public:
    virtual ~BGSEncounterZone() throw();
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;
    BGSEncounterZone() {
        cFormType = 106;
        memset(&Data, 0, sizeof(Data));
        memset(&GameData, 0, sizeof(GameData));
    }
};
class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};
template<>
// src: PC_PDB_2019 0x140373800
TESForm* ConcreteFormFactory<BGSEncounterZone, 106>::Create() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSEncounterZone), 0, false);
    return new (storage) BGSEncounterZone;
}
}   // namespace ns_ConcreteFormFactory_BGSEncounterZone_106_Create

// @f4 0x1403738a0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSEncounterZone_106_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSEncounterZone factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSEncounterZoneFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6a);
}
}   // namespace ns_ConcreteFormFactory_BGSEncounterZone_106_GetFormID

// @f4 0x1403738b0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSEncounterZone_106_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSEncounterZone_106_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSEncounterZone_106_GetFormName

// @f4 0x1403738c0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSEncounterZone factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSEncounterZoneFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_GetObjectCategory

// @f4 0x1403738d0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_GetObjectName

// @f4 0x1403738e0  shared/formcomponents/TESForm.h:234
class EncounterZoneFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_GetObjectType() const;
};

// The factory's registered object type for BGSEncounterZone.
unsigned int EncounterZoneFormFactory::ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_GetObjectType() const
{
    return 61;
}

// @f4 0x1403738f0  shared/tesforms/world/BGSEncounterZone.h:121
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BGSEncounterZone_QDetachTime(Owner* p) { return p->value; }

// @f4 0x140373900  shared/tesforms/world/BGSLocation.h:282
// movzx eax, byte ptr [rcx + 0x134]. // src: reasoned name

unsigned char BGSLocation_QLocationCleared(void* self, void* a2)
{
    return *(unsigned char *)&((fields::BGSLocation *)self)->bCleared;
}

// @f4 0x140373910  shared/tesforms/world/BGSEncounterZone.h:115
namespace ns_BGSEncounterZone_QMatchPCBelowMin {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    unsigned short field30;
    signed char flags;
};

// src: reasoned - extracts the second bit of the signed flag byte.
unsigned char GetSecondFlagBit(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(static_cast<unsigned int>(record->flags) >> 1);
    return static_cast<unsigned char>(bits & 1ULL);
}
}   // namespace ns_BGSEncounterZone_QMatchPCBelowMin

// @f4 0x140373920  shared/tesforms/world/BGSEncounterZone.h:109
namespace ns_BGSEncounterZone_QMaxLevel {
struct BGSEncounterZone {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Data_pZoneOwner;
    uint64_t Data_pLocation;
    uint16_t unk30;
    uint8_t Data_cFlags;
    uint8_t Data_cMaxLevel;
    unsigned int QMaxLevel();
};

unsigned int BGSEncounterZone::QMaxLevel() {
    return Data_cMaxLevel;
}
}   // namespace ns_BGSEncounterZone_QMaxLevel

// @f4 0x140373930  shared/tesforms/world/BGSEncounterZone.h:107
namespace ns_BGSEncounterZone_QMinLevel {
struct BGSEncounterZone {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Data_pZoneOwner;
    uint64_t Data_pLocation;
    uint8_t Data_iOwnerRank;
    uint8_t Data_cMinLevel;
    unsigned int QMinLevel();
};

unsigned int BGSEncounterZone::QMinLevel() {
    return Data_cMinLevel;
}
}   // namespace ns_BGSEncounterZone_QMinLevel

// @f4 0x140373940  shared/tesforms/world/BGSEncounterZone.h:113
namespace ns_BGSEncounterZone_QNeverReset {
struct BGSEncounterZone
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char cFormType;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char Data_iOwnerRank;
    unsigned char Data_cMinLevel;
    bool flag : 1;
    bool QNeverReset() const;
};
bool BGSEncounterZone::QNeverReset() const
{
    return flag;
}
}   // namespace ns_BGSEncounterZone_QNeverReset

// @f4 0x140373950  shared/tesforms/world/BGSLocation.h:278
namespace ns_BGSLocation_SetEncounterZone {
class BGSEncounterZone;
struct BGSLocation {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pKeywordsA;
    uint64_t unk48;
    uint64_t pParentLoc;
    uint64_t pUnreportedCrimeFaction;
    uint64_t pMusicType;
    void* pZone;
    void SetEncounterZone(BGSEncounterZone* value);
};

void BGSLocation::SetEncounterZone(BGSEncounterZone* apZone) {
    pZone = apZone;
}
}   // namespace ns_BGSLocation_SetEncounterZone

// @f4 0x1429ca8b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEncounterZone {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEncounterZone();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEncounterZone() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEncounterZone);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEncounterZone

// @f4 0x1429ca8e0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSEncounterZone()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ca8f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEncounterZone {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEncounterZone();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEncounterZone()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEncounterZone);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEncounterZone

// @f4 0x1429ca900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSEncounterZone {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSEncounterZone();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSEncounterZone()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSEncounterZone);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSEncounterZone

// @f4 0x1429ca910  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEncounterZone();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEncounterZone()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEncounterZone);
}

// @f4 0x1429ca920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSEncounterZone {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSEncounterZone();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSEncounterZone()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSEncounterZone);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSEncounterZone

// @f4 0x1429ca930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEncounterZone {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEncounterZone();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEncounterZone()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEncounterZone);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEncounterZone

// @f4 0x1429ca940  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSEncounterZone {
extern float DEG_1_BGSEncounterZone;
extern float real_41700000;
extern float DEG_15_BGSEncounterZone;

void init_DEG_15_BGSEncounterZone()
{
	DEG_15_BGSEncounterZone = real_41700000 * DEG_1_BGSEncounterZone;
}
}   // namespace ns_init_DEG_15_BGSEncounterZone

// @f4 0x1429ca960  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSEncounterZone {
extern float DEG_TO_RAD_BGSEncounterZone;
extern float DEG_1_BGSEncounterZone;

void init_DEG_1_BGSEncounterZone()
{
    DEG_1_BGSEncounterZone = DEG_TO_RAD_BGSEncounterZone;
}
}   // namespace ns_init_DEG_1_BGSEncounterZone

// @f4 0x1429ca980  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSEncounterZone[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSEncounterZone()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSEncounterZone, 0);
}

// @f4 0x1429ca990  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSEncounterZone {
extern float real_3f800000;
extern float fHk2BSScaleSC_BGSEncounterZone;
extern float fBS2HkScaleSC_BGSEncounterZone;

// Splits the stored amount by the divisor constant.
void init_bhkConvert_fBS2HkScaleSC_BGSEncounterZone()
{
    fBS2HkScaleSC_BGSEncounterZone = real_3f800000 / fHk2BSScaleSC_BGSEncounterZone;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSEncounterZone

// @f4 0x1429caa20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSEncounterZone {
extern float DEG_15_BGSEncounterZone;
extern float fMaxAngleToConsiderForwardC_BGSEncounterZone;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSEncounterZone()
{
    fMaxAngleToConsiderForwardC_BGSEncounterZone = DEG_15_BGSEncounterZone;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSEncounterZone

// @f4 0x1429caa40  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSEncounterZone;
extern float fSmallAngleS_BGSEncounterZone;

void init_Movement_Constants_fSmallAngleS_BGSEncounterZone()
{
    fSmallAngleS_BGSEncounterZone = DEG_1_BGSEncounterZone;
}

// @f4 0x1429caa60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSEncounterZone {
extern float DEG_1_BGSEncounterZone;
extern float fSmallAngleSpeedS_BGSEncounterZone;

void init_Movement_Constants_fSmallAngleSpeedS_BGSEncounterZone()
{
    fSmallAngleSpeedS_BGSEncounterZone = DEG_1_BGSEncounterZone;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSEncounterZone

// @f4 0x1429caa80  shared/tesforms/world/BGSEncounterZone.cpp:30
namespace ns_init_sEncounterZoneFactory {
extern void* sEncounterZoneFactory;
extern void* ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sEncounterZoneFactory();
int atexit_atonexit(void (*apFunc)());

void init_sEncounterZoneFactory()
{
	IFormFactory_RegisterFormFactory(0x6a, &sEncounterZoneFactory);
	sEncounterZoneFactory = ConcreteObjectFormFactory_BGSEncounterZone_106_61_7_vftable;
	atexit_atonexit(atexit_sEncounterZoneFactory);
}
}   // namespace ns_init_sEncounterZoneFactory

// @f4 0x1429caab0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSEncounterZone {
extern "C" float fBS2HkScaleSC_BGSEncounterZone;
extern "C" float vBS2HkScaleSC_BGSEncounterZone;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSEncounterZone;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSEncounterZone;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSEncounterZone()
{
    float v = fBS2HkScaleSC_BGSEncounterZone;
    vBS2HkScaleSC_BGSEncounterZone = v;
    vBS2HkScaleSC_m128_f32_1_BGSEncounterZone = v;
    vBS2HkScaleSC_m128_f32_2_BGSEncounterZone = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSEncounterZone

// @f4 0x1429caae0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSEncounterZone {
extern "C" float fHk2BSScaleSC_BGSEncounterZone;
extern "C" float vHk2BSScaleSC_BGSEncounterZone;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSEncounterZone;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSEncounterZone;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSEncounterZone()
{
    float v = fHk2BSScaleSC_BGSEncounterZone;
    vHk2BSScaleSC_BGSEncounterZone = v;
    vHk2BSScaleSC_m128_f32_1_BGSEncounterZone = v;
    vHk2BSScaleSC_m128_f32_2_BGSEncounterZone = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSEncounterZone

// @f4 0x142b67ee0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEncounterZone {
// atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEncounterZone: exit-time teardown of the global handle table. Walks the 0x200000 entries from
// last to first and drops each entry's reference.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

struct HandleEntry
{
    ~HandleEntry()
    {
        NiRefObject* counted = object;
        if (counted && (_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }

    NiRefObject* object;
    unsigned __int64 uiTimestamp;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEncounterZone()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSEncounterZone

// @f4 0x142b67f40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEncounterZone {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEncounterZone()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEncounterZone

// @f4 0x142b67f50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSEncounterZone {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSEncounterZone()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSEncounterZone

// @f4 0x142b67f60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEncounterZone {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEncounterZone()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSEncounterZone

// @f4 0x142b67f70
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSEncounterZone()
{
}

// @f4 0x142b67f80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEncounterZone {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEncounterZone()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEncounterZone
