// Functions of game/savegame/BGSSaveLoadStructs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <atomic>
#include <windows.h>
#include <new>
#include <stddef.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <stdint.h>
#include "BSSimpleList.h"
#include <intrin.h>
#include "shared/ArrayCount.h"
#include "shared/CountedList.h"
#include "shared/DatabaseHandles.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/InitObject.h"
#include "shared/KeyReference.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterTable.h"
#include "shared/SortList.h"
#include "shared/SortedRange.h"
#include "shared/Sorter.h"
#include "shared/ValueChainNode.h"
#include "shared/BGSChangeFlags.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "shared/Less.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "types/TESObjectCELL.h"
#include "types/ExtraDataList.h"
#include "types/ScrapHeap.h"
#include "types/internal_state.h"
#include "types/z_stream_s.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/BGSFormChanges.h"
#include "types/BGSSaveLoadBaseObjectStats.h"
#include "TESObjectREFR.h"
#include "types/BGSChangeFlagStats.h"

// @f4 0x140cff3f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadStructs_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadStructs_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadStructs_lambda_3917b636_operator_call

// @f4 0x140cff440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadStructs_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadStructs_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSaveLoadStructs_lambda_4b841932_operator_call

// @f4 0x140cff490  game/savegame/BGSSaveLoadStructs.cpp:49
namespace ns_BGSNumericIDIndex_GetNumericID {
class ColorTable;
extern uint8_t* pSaveLoadGame;
uint32_t BGSSaveLoadFormIDMap_GetFormID(void* table, uint32_t index);

// Decodes a packed colour: bits 22-23 mark a literal (bit 22 keeps the alpha clear); otherwise uses the default colour.
uint32_t BGSNumericIDIndex_GetNumericID(const uint8_t* color) {
    uint32_t value = (color[1] << 8) + (color[0] << 16) + color[2];
    if (value & 0xc00000) {
        return ((value & 0x400000) ? 0 : 0xff000000) | (value & 0xff3fffff);
    }
    return BGSSaveLoadFormIDMap_GetFormID(pSaveLoadGame + 0x2b8, value);
}
}   // namespace ns_BGSNumericIDIndex_GetNumericID

// @f4 0x140cff4e0  game/savegame/BGSSaveLoadStructs.cpp:65
namespace ns_BGSNumericIDIndex_SetNumericID {
struct GlobalObject
{
    uint8_t unknown000[0x2b8];
    uint32_t unknown2b8;
};

extern "C" GlobalObject* pSaveLoadGame;

extern "C" uint32_t BGSSaveLoadFormIDMap_AddFormID(uint32_t* state);

uint32_t BGSNumericIDIndex_SetNumericID(uint8_t* output, uint32_t aiNumericID)
{
    uint32_t highByte = aiNumericID >> 24;
    uint32_t result;
    if (aiNumericID == 0 || (highByte != 0 && highByte != 0xff))
        result = BGSSaveLoadFormIDMap_AddFormID(&pSaveLoadGame->unknown2b8);
    else
        result = (highByte == 0 ? 0x400000 : 0x800000) | aiNumericID;
    output[2] = (uint8_t)result;
    output[0] = (uint8_t)(result >> 16);
    output[1] = (uint8_t)(result >> 8);
    return result;
}
}   // namespace ns_BGSNumericIDIndex_SetNumericID

// @f4 0x140cff550  game/savegame/BGSSaveLoadStructs.cpp:156
namespace ns_BGSSaveLoadFormInfo_GetFormType {
extern char cSaveGameFormTypes[];
extern uint32_t iSaveGameFormTypeCount;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadFormInfo_GetFormType(char* self)
{
    uint8_t value1 = *self;
    uint8_t value2 = value1 & 0x3f;
    uint32_t value3 = iSaveGameFormTypeCount;
    if (value2 < value3) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((cSaveGameFormTypes + value2 * 4));
        return value4;
    }
    return NO_FORM;
}
}   // namespace ns_BGSSaveLoadFormInfo_GetFormType

// @f4 0x140cff580  game/savegame/BGSSaveLoadStructs.cpp:164
namespace ns_BGSSaveLoadFormInfo_SetFormType {
extern "C" {
extern unsigned char lambda_1472f570_operator_call_helper[];
extern uint32_t iSaveGameFormTypeCount;
extern char str_empty[];
extern unsigned char str_Unknown_form_type_i_s_in_BGSSaveLoadForm[];
void SaveGameWarning_char(void* object, int32_t index, const char* text);
}

void BGSSaveLoadFormInfo_SetFormType(uint8_t* object, int32_t aeFormType)
{
    uint8_t value = lambda_1472f570_operator_call_helper[0x5a736e0 + (uint64_t)aeFormType];
    if (value >= iSaveGameFormTypeCount)
    {
        const char* text;
        if (aeFormType < FORM_ID_COUNT)
        {
            text = *(const char**)&lambda_1472f570_operator_call_helper[0x36d67d8 + (uint64_t)aeFormType * 24];
        }
        else
        {
            text = str_empty;
        }
        SaveGameWarning_char(str_Unknown_form_type_i_s_in_BGSSaveLoadForm, aeFormType, text);
    }
    *object &= 0xc0;
    *object |= value;
}
}   // namespace ns_BGSSaveLoadFormInfo_SetFormType

// @f4 0x140cff5f0  game/savegame/BGSSaveLoadStructs.cpp:140
class BGSSaveLoadFormInfo {
public:
    static void InitSaveGameFormTypes();
};


enum { kFormTypeCount = 159, kSaveFormTypeCount = 50, kUnsupportedFormType = 0xFF };

extern const ENUM_FORM_ID cSaveGameFormTypes[kSaveFormTypeCount];  // Compact save index to form type.
extern uint8_t cSaveGameFormTypeArray[kFormTypeCount];                 // Form type to compact save index.
extern unsigned int iSaveGameFormTypeCount;                           // Number of supported save form types.

// src: PC_PDB_2019 0x140cff5f0
void BGSSaveLoadFormInfo::InitSaveGameFormTypes()
{
    memset(cSaveGameFormTypeArray, kUnsupportedFormType, sizeof(cSaveGameFormTypeArray));
    iSaveGameFormTypeCount = kSaveFormTypeCount;
    for (uint8_t index = 0; index < iSaveGameFormTypeCount; ++index)
        cSaveGameFormTypeArray[cSaveGameFormTypes[index]] = index;
}

// @f4 0x140cff640  game/savegame/BGSSaveLoadStructs.cpp:208
namespace ns_BGSSaveLoadUtilities_CompressBuffer {

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct z_stream {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned int total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned int total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned int adler;
    unsigned int reserved;
};

extern "C" int deflate(z_stream* strm, int flush);
extern "C" int deflateEnd(z_stream* strm);
int deflateInit_2(z_stream* strm, int level, const char* version, int size);
void* BGSSaveLoadUtilities_ZLibAllocator_Allocate(void*, unsigned int, unsigned int);
void BGSSaveLoadUtilities_ZLibAllocator_Free(void*, void*);

struct ZAllocator {
    void* memory;
    unsigned long long size;
};

class BGSSaveLoadUtilities {
public:
    static unsigned int CompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize);
};

unsigned int BGSSaveLoadUtilities::CompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize)
{
    unsigned int result = 0;
    if (auiInputBufferSize >= 0x20) {
        unsigned int cap = auiInputBufferSize - 1;
        if (auiOutputBufferSize < cap) {
            cap = auiOutputBufferSize;
        }
        ZAllocator allocator;
        allocator.memory = GetMemoryManager().GetThreadScrapHeap()->Allocate(0x41720, 8);
        allocator.size = 0x41720;
        z_stream zstream;
        zstream.zalloc = BGSSaveLoadUtilities_ZLibAllocator_Allocate;
        zstream.zfree = BGSSaveLoadUtilities_ZLibAllocator_Free;
        zstream.opaque = &allocator;
        zstream.state = 0;
        if (deflateInit_2(&zstream, -1, "1.2.7", 0x58) == 0) {
            zstream.avail_in = auiInputBufferSize;
            zstream.next_in = (unsigned char*)apInputBuffer;
            zstream.avail_out = cap;
            zstream.next_out = (unsigned char*)apOutputBuffer;
            if (deflate(&zstream, 4) == 1) {
                result = cap - zstream.avail_out;
            }
        }
        deflateEnd(&zstream);
        GetMemoryManager().GetThreadScrapHeap()->Deallocate(allocator.memory);
    }
    return result;
}
}   // namespace ns_BGSSaveLoadUtilities_CompressBuffer

// @f4 0x140cff7a0  game/savegame/BGSSaveLoadStructs.cpp:253
namespace ns_BGSSaveLoadUtilities_DecompressBuffer {


extern "C" {
    int inflateInit_(z_stream_s*, const char*, int);
    int inflate(z_stream_s*, int);
    int inflateEnd(z_stream_s*);
    void* ScrapHeap_Allocate(void*, uint64_t, uint64_t);
    void ScrapHeap_Deallocate(void*, void*);
}

void* BGSSaveLoadUtilities_ZLibAllocator_Allocate(void*, unsigned int, unsigned int);
void BGSSaveLoadUtilities_ZLibAllocator_Free(void*, void*);

struct ZLibAllocator {
    char* pBuffer;
    unsigned int uiSize;
    unsigned int uiPosition;

    ZLibAllocator(unsigned int size) {
        pBuffer = (char*)ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(), size, 8);
        uiSize = size;
        uiPosition = 0;
    }

    ~ZLibAllocator() {
        ScrapHeap_Deallocate(MemoryManager::Instance().GetThreadScrapHeap(), pBuffer);
    }
};

bool BGSSaveLoadUtilities_DecompressBuffer(void* apInputBuffer, unsigned int auiInputBufferSize, void* apOutputBuffer, unsigned int auiOutputBufferSize, bool abPartial)
{
    ZLibAllocator allocator(0x9be8);
    z_stream_s zstream;
    zstream.zalloc = BGSSaveLoadUtilities_ZLibAllocator_Allocate;
    zstream.zfree = BGSSaveLoadUtilities_ZLibAllocator_Free;
    zstream.opaque = &allocator;
    zstream.state = 0;

    int result = inflateInit_(&zstream, "1.2.7", sizeof(zstream));
    if (result == 0) {
        zstream.avail_in = auiInputBufferSize;
        zstream.next_in = (unsigned char*)apInputBuffer;
        zstream.avail_out = auiOutputBufferSize;
        zstream.next_out = (unsigned char*)apOutputBuffer;
        result = inflate(&zstream, abPartial ? 2 : 4);
    }
    inflateEnd(&zstream);
    return result >= 0;
}
}   // namespace ns_BGSSaveLoadUtilities_DecompressBuffer

// @f4 0x140cff900  game/savegame/BGSSaveLoadStructs.cpp:291
namespace ns_SavedFormData_GetFormName {
// SavedFormData::GetFormName: copies a display name for the saved form into a buffer, falling back to the editor ID,
// and marks forms that are not loaded.


// src: RTTI (class key)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: RTTI (class key)
class TESForm : public BaseFormComponent {
public:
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
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual TESObjectREFR* AsReference();  // src: reasoned name
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;  // src: modding community

    uint64_t SourceFiles_pArray;
    uint32_t formFlags;  // 10  src: modding community
    uint32_t formID;     // 14  src: modding community
    uint16_t sInGameFormFlags;
    uint8_t formType;    // 1A  src: modding community
};

// src: modding community (form type values)
enum ENUM_FORM_ID {
    kFormType_INFO = 0x4F  // src: modding community
};

// src: RTTI (class key)
class TESFullName : public BaseFormComponent {
public:
    // src: PC_PDB_2019 0x140052980
    virtual const char* GetFullName() const;

    // src: PC_PDB_2019 0x1401599b0
    static const char* GetFullName(const TESForm* apForm);

    uint64_t strFullName_StringData_pData;
};



// src: RTTI (class key)
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
};

// src: RTTI (class key)
class TESTopic : public TESForm, public TESFullName {
public:
    uint64_t unk30;
    uint64_t pOwnerBranch;
    TESQuest* ownerQuest;  // 40  src: modding community
};

// src: RTTI (class key)
class TESTopicInfo : public TESForm {
public:
    TESTopic* parentTopic;  // 20  src: modding community
};

// src: PC_PDB_2019 (class key)
struct SavedFormData {
    // src: PC_PDB_2019 0x140cff900
    void GetFormName(char* apBuffer, uint32_t auiBufferSize);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESForm* form;  // 18  src: reasoned name
    uint8_t cVersion;
    bool unloaded;  // 21  src: reasoned name
};

// src: PC_PDB_2019 0x140cff900
void SavedFormData::GetFormName(char* apName, uint32_t aiNameSize)
{
    if (!form) {
        strcpy_s(apName, aiNameSize, "UNLOADED");
        return;
    }
    TESObjectREFR* ref = form->AsReference();
    strcpy_s(apName, aiNameSize,
             ref && ref->GetBaseFullName() ? ref->GetBaseFullName() : TESFullName::GetFullName(form));
    if (!strlen(apName)) {
        strcpy_s(apName, aiNameSize, form->GetFormEditorID());
    }
    if (!strlen(apName) && form->formType == kFormType_INFO) {
        strcpy_s(apName, aiNameSize, static_cast<TESTopicInfo*>(form)->parentTopic->ownerQuest->GetFormEditorID());
    }
    if (unloaded) {
        char ptemp[260] = "UNLOADED - ";
        strcat_s(ptemp, sizeof(ptemp), apName);
        strcpy_s(apName, aiNameSize, ptemp);
    }
}
}   // namespace ns_SavedFormData_GetFormName

// @f4 0x140cffa60  game/savegame/BGSSaveLoadStructs.cpp:368
namespace ns_BGSSaveLoadStatsMap_ctor {
extern "C" void* NiMalloc_uint64(uint64_t size);
extern "C" void* memset_2(void* dest, int value, uint64_t count);
extern "C" void* NiTMapBase_vftable_ENUM_FORM_ID;
extern "C" void* BGSSaveLoadStatsMap_vftable;

class MiscSaveStat;
class BSFile;
struct BGSSaveLoadStatsMap {
    void* vtable;
    uint32_t m_uiHashSize;
    uint32_t unk0c;
    void* m_ppkHashTable;
    uint32_t m_kAllocator;
    uint8_t unk1c[4];
    MiscSaveStat* MiscSaveStats_m_item;
    void* MiscSaveStats_m_pkNext;
    BSFile* pFile;
    uint32_t uiOutputStats;
};

extern "C" BGSSaveLoadStatsMap* BGSSaveLoadStatsMap_ctor(BGSSaveLoadStatsMap* self, uint32_t auiOutputStats)
{
    void* vtbl1 = &NiTMapBase_vftable_ENUM_FORM_ID;
    void* vtbl2 = &BGSSaveLoadStatsMap_vftable;
    self->vtable = vtbl1;
    self->m_uiHashSize = 0x25;
    self->m_kAllocator = 0;
    void* mem = NiMalloc_uint64(0x128);
    uint64_t size = static_cast<uint64_t>(self->m_uiHashSize) << 3;
    self->m_ppkHashTable = mem;
    memset_2(mem, 0, size);
    self->vtable = vtbl2;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->MiscSaveStats_m_item = nullptr;
    self->MiscSaveStats_m_pkNext = nullptr;
    self->pFile = nullptr;
    self->uiOutputStats = auiOutputStats;
    return self;
}
}   // namespace ns_BGSSaveLoadStatsMap_ctor

// @f4 0x140cffae0  game/savegame/BGSSaveLoadStructs.cpp:373
namespace ns_BGSSaveLoadStatsMap_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}void NiFree_NiMemoryDefines(void*);extern void* BGSSaveLoadStatsMap_vftable[];extern void* NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable[];extern void* NiTMapBase_vftable_ENUM_FORM_ID[];struct List{void* data;List* next;void FreeData(){for(List* p=this;p;p=p->next)Free(p->data);}void BSSimpleList_MiscSaveStat_dtor();};struct Item{Item* next;unsigned key;List* value;};struct BSFile{virtual ~BSFile();};struct BGSSaveLoadStatsMap;struct MapVtable{void* slot0;unsigned (*Hash)(const BGSSaveLoadStatsMap*,unsigned);};struct BGSSaveLoadStatsMap{MapVtable* vtable;unsigned count,field0c;Item** buckets;void* field18;List list;BSFile* owned;Item* First()const{for(unsigned i=0;i<count;++i)if(buckets[i])return buckets[i];return 0;}void Next(Item*& pos,unsigned& key,List*& value)const{Item* item=pos;key=item->key;value=item->value;if(item->next){pos=item->next;return;}unsigned i=vtable->Hash(this,item->key);for(++i;i<count;++i){item=buckets[i];if(item){pos=item;return;}}pos=0;}void NiTMapBase_RemoveAll_ENUM_FORM_ID();void BGSSaveLoadStatsMap_dtor();};void BGSSaveLoadStatsMap::BGSSaveLoadStatsMap_dtor(){vtable=(MapVtable*)BGSSaveLoadStatsMap_vftable;delete owned;Item* pos=First();while(pos){unsigned key;List* value;Next(pos,key,value);if(value)value->FreeData();}list.FreeData();list.BSSimpleList_MiscSaveStat_dtor();vtable=(MapVtable*)NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;NiTMapBase_RemoveAll_ENUM_FORM_ID();vtable=(MapVtable*)NiTMapBase_vftable_ENUM_FORM_ID;NiTMapBase_RemoveAll_ENUM_FORM_ID();NiFree_NiMemoryDefines(buckets);}
}   // namespace ns_BGSSaveLoadStatsMap_dtor

// @f4 0x140cffc70  game/savegame/BGSSaveLoadStructs.cpp:411
namespace ns_BGSSaveLoadStatsMap_OutputSaveLoadStats {
struct Map;
struct BSFile;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

extern "C" void* NiTMapBase_vftable_ENUM_FORM_ID;
extern "C" void* BGSSaveLoadStatsMap_vftable;
extern "C" const char str_txt[];
extern "C" const char str_open[];

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
extern "C" void* NiMalloc_uint64(size_t size);
extern "C" void* memset_2(void* destination, int value, size_t count);
extern "C" BSFile* BSFile_ctor_char(void* memory, const char* path, uint32_t mode, uint32_t flags, bool flag);
extern "C" void BGSSaveLoadStatsMap_BuildStatsMap(Map* map);
extern "C" void BGSSaveLoadStatsMap_OutputStats(Map* map);
extern "C" void BGSSaveLoadStatsMap_dtor(Map* map);

extern "C" int (*imp_strcpy_s)(char* destination, size_t size, const char* source);
extern "C" int (*imp_strcat_s)(char* destination, size_t size, const char* source);
extern "C" int (*imp_access)(const char* path, int mode);
extern "C" int (*imp_DeleteFileA)(const char* path);
extern "C" void* (*imp_ShellExecuteA)(void* hwnd, const char* verb, const char* file, const char* parameters, const char* directory, int showCmd);

struct Map
{
    void* vtable;
    uint32_t bucketCount;
    uint32_t unk0c;
    void* buckets;
    uint32_t count;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    BSFile* stats;
    uint32_t arg2;
    uint32_t unk3c;
};

struct BSFile
{
    virtual void unk00(uint32_t flags) = 0;
};

// src: PC_PDB_2019 0x140cffc70
void BGSSaveLoadStatsMap_OutputSaveLoadStats(const char* apSaveFileName, uint32_t auiOutputStats)
{
    Map statsMap;
    char pfileName[0x104];

    statsMap.bucketCount = 0x25;
    statsMap.vtable = &NiTMapBase_vftable_ENUM_FORM_ID;
    statsMap.count = 0;
    statsMap.buckets = NiMalloc_uint64(0x128);
    memset_2(statsMap.buckets, 0, (size_t)statsMap.bucketCount << 3);

    statsMap.vtable = &BGSSaveLoadStatsMap_vftable;
    statsMap.unk20 = 0;
    statsMap.unk28 = 0;
    statsMap.stats = 0;
    statsMap.arg2 = auiOutputStats;

    imp_strcpy_s(pfileName, 0x104, apSaveFileName);
    imp_strcat_s(pfileName, 0x104, str_txt);

    if (imp_access(pfileName, 0) != -1)
        imp_DeleteFileA(pfileName);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1b0, 0, false);
    BSFile* stats = 0;
    if (memory)
    {
        stats = BSFile_ctor_char(memory, pfileName, 1, 0x2800, false);
    }
    else
    {
        stats = 0;
    }
    statsMap.stats = stats;

    BGSSaveLoadStatsMap_BuildStatsMap(&statsMap);
    BGSSaveLoadStatsMap_OutputStats(&statsMap);

    BSFile* released = statsMap.stats;
    if (released)
        released->unk00(1);

    statsMap.stats = 0;
    imp_ShellExecuteA(0, str_open, pfileName, 0, 0, 5);
    BGSSaveLoadStatsMap_dtor(&statsMap);
}
}   // namespace ns_BGSSaveLoadStatsMap_OutputSaveLoadStats

// @f4 0x140cffe00  game/savegame/BGSSaveLoadStructs.cpp:398
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadStatsMap_CloseFile(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x30));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
    *reinterpret_cast<char**>((self + 0x30)) = 0;
}

// @f4 0x140cffe30  game/savegame/BGSSaveLoadStructs.cpp:840
namespace ns_BGSSaveLoadStatsMap_AddForm {
struct TESForm;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

static inline void *allocateRecord(size_t bytes) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}

template <class T> struct PackedField {
  unsigned char storage[sizeof(T)];
  operator T() const {
    T value;
    memcpy(&value, storage, sizeof(T));
    return value;
  }
  PackedField &operator=(T value) {
    memcpy(storage, &value, sizeof(T));
    return *this;
  }
};
struct BGSChangeFlags {
  unsigned iFlags;
  operator unsigned() const { return iFlags; }
};
struct SavedFormData {
  PackedField<unsigned> id, changeFlags, length, source, offset, extra;
  PackedField<TESForm *> data;
  unsigned char version, flags;
  SavedFormData() { changeFlags = 0; }
  static void *operator new(size_t n) throw() { return allocateRecord(n); }
  // Compare the combined size of the three saved-data sections.
  int compare(const SavedFormData &other) const {
    unsigned lhs = length + offset + extra,
             rhs = other.length + other.offset + other.extra;
    return lhs > rhs ? -1 : lhs < rhs ? 1 : 0;
  }
};

static_assert(sizeof(SavedFormData) == 34, "Unexpected saved record layout");
struct SavedFormList {
  SavedFormData *item;
  SavedFormList *next;
  SavedFormList(SavedFormData *item = 0) : item(item), next(0) {}
  static void *operator new(size_t n) throw() { return allocateRecord(n); }
};
struct BGSSaveLoadStatsMap;
extern void NiTMapBase_SetAt_ENUM_FORM_ID(BGSSaveLoadStatsMap *, unsigned, SavedFormList *);
struct BGSSaveLoadStatsMap {
  struct Entry {
    Entry *next;
    unsigned formType;
    SavedFormList *value;
  };
  virtual ~BGSSaveLoadStatsMap();
  virtual unsigned bucket(unsigned) const;
  virtual bool equal(unsigned, unsigned) const;
  unsigned m_uiHashSize;
  Entry **m_ppkHashTable;
  void BGSSaveLoadStatsMap_AddForm(unsigned id, struct TESForm *data, unsigned formType,
                     BGSChangeFlags changes, unsigned length, unsigned source,
                     unsigned offset, unsigned extra, unsigned char version,
                     bool flags);
};

void BGSSaveLoadStatsMap::BGSSaveLoadStatsMap_AddForm(unsigned aiFormID, struct TESForm *apForm,
                                 unsigned aeFormType, BGSChangeFlags aiChangeFlags,
                                 unsigned aiSize, unsigned auiCompressedSize,
                                 unsigned aiOverhead, unsigned aiDebugOverhead,
                                 unsigned char acVersion, bool abUnloaded) {
  SavedFormData *record = new SavedFormData;
  record->id = aiFormID;
  record->data = apForm;
  record->changeFlags = aiChangeFlags;
  record->length = aiSize;
  record->source = auiCompressedSize;
  record->offset = aiOverhead;
  record->extra = aiDebugOverhead;
  record->version = acVersion;
  record->flags = abUnloaded;

  Entry *entry = m_ppkHashTable[bucket(aeFormType)];
  while (entry && !equal(aeFormType, entry->formType))
    entry = entry->next;
  SavedFormList *list;
  if (entry)
    list = entry->value;
  else {
    list = new SavedFormList;
    NiTMapBase_SetAt_ENUM_FORM_ID(this, aeFormType, list);
  }
  SavedFormList *node = list;
  SavedFormList *prev = 0;
  bool inserted = false;
  for (; node && !inserted; prev = node, node = node->next) {
    if (!node->item) {
      node->item = record;
      inserted = true;
    } else if (record->compare(*node->item) > 0) {
      if (!node->next) {
        node->next = new SavedFormList(record);
        inserted = true;
      }
    } else {
      if (!prev) {
        if (list->item) {
          SavedFormList *old = new SavedFormList(list->item);
          old->next = list->next;
          list->next = old;
        }
        list->item = record;
      } else {
        prev->next = new SavedFormList(record);
        prev->next->next = node;
      }
      inserted = true;
    }
  }
}
}   // namespace ns_BGSSaveLoadStatsMap_AddForm

// @f4 0x140d01d70  game/savegame/BGSSaveLoadStructs.cpp:894
namespace ns_BGSSaveLoadStatsMap_SaveForm {
// addr: 0x140d01d70
// src: reasoned; PC_PDB_2019 0x140d01d70 (BGSSaveLoadStatsMap::SaveForm; apForm, aiChangeFlags, apSaveFormBuffer)

class BGSSaveFormBuffer;


class TESFileArray;
class TESForm {
public:
    virtual void V00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V05();
    virtual void V06();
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
    virtual void SaveGame(BGSSaveFormBuffer* apSaveFormBuffer);
    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};


class BGSSaveFormBuffer {
public:
    char pad00[0x14];
    uint32_t iBufferPosition;
    char pad18[0x10];
    TESForm* pForm;
};

class LocalBGSSaveLoadManager;
class LocalBGSSaveLoadStatsMap;

extern LocalBGSSaveLoadManager* pSaveLoadManager;

// BGSSaveLoadManager::GetMinorVersion
uint8_t BGSSaveLoadManager_GetMinorVersion(LocalBGSSaveLoadManager* apThis);
// BGSSaveFormBuffer::SetHeader
void BGSSaveFormBuffer_SetHeader(BGSSaveFormBuffer* apThis, uint32_t aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, uint8_t acVersion);
// BGSSaveLoadInitialData::SaveInitialData
int BGSSaveLoadInitialData_SaveInitialData(BGSSaveFormBuffer* apSaveFormBuffer, TESForm* apForm, BGSChangeFlags aiChangeFlags);

void BGSSaveLoadStatsMap_SaveForm(LocalBGSSaveLoadStatsMap* apThis, TESForm* apForm, BGSChangeFlags aiChangeFlags, BGSSaveFormBuffer* apSaveFormBuffer)
{
    apSaveFormBuffer->iBufferPosition = 0;
    ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(apForm->cFormType);
    uint32_t iFormID = apForm->iFormID;
    BGSSaveFormBuffer_SetHeader(apSaveFormBuffer, iFormID, aiChangeFlags, eFormType, BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager));
    apSaveFormBuffer->pForm = apForm;
    BGSSaveLoadInitialData_SaveInitialData(apSaveFormBuffer, apForm, aiChangeFlags);
    apForm->SaveGame(apSaveFormBuffer);
}
}   // namespace ns_BGSSaveLoadStatsMap_SaveForm

// @f4 0x140d01f10  game/savegame/BGSSaveLoadStructs.cpp:921
namespace ns_BGSSaveLoadStatsMap_WriteFile {
struct BSFile
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(const char* source, uint32_t length);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct BGSSaveLoadStatsMap
{
    uint8_t unknown000[0x30];
    BSFile* pFile;
    void WriteFile(const char* source);
};

void BGSSaveLoadStatsMap::WriteFile(const char* apString)
{
    BSFile* stream = pFile;
    if (stream == NULL)
        return;
    size_t length = strlen(apString);
    uint64_t written = stream->DoWrite(apString, (uint32_t)length);
    stream->m_uiAbsoluteCurrentPos += written;
}
}   // namespace ns_BGSSaveLoadStatsMap_WriteFile

// @f4 0x140d01f50  game/savegame/BGSSaveLoadStructs.cpp:937
namespace ns_BGSSaveLoadStatsMap_AddMiscSaveStat {
struct Heap {};
extern Heap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(Heap*, unsigned*);
void* MemoryManager_Allocate(Heap*, size_t, unsigned, bool);

static inline void* allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct MiscSaveStat {
    char path[260];
    unsigned first, second;
    unsigned total() const { return first + second; }
    static int compare(const MiscSaveStat& a, const MiscSaveStat& b) {
        const unsigned left = a.total();
        const unsigned right = b.total();
        if (left > right)
            return -1;
        return left < right;
    }
};

struct EntryNode {
    MiscSaveStat* entry;
    EntryNode* next;
    static void* operator new(size_t size) { return allocate(size); }
    explicit EntryNode(MiscSaveStat* value) : entry(value), next(0) {}
};

struct BGSSaveLoadStatsMap {
    char header[32];
    EntryNode MiscSaveStats;
    void AddMiscSaveStat(const char* name, unsigned first, unsigned second);
};

void BGSSaveLoadStatsMap::AddMiscSaveStat(const char* apName, unsigned aiSize, unsigned aiDebugOverhead) {
    MiscSaveStat* entry = static_cast<MiscSaveStat*>(allocate(sizeof(MiscSaveStat)));
    strcpy_s(entry->path, sizeof(entry->path), apName);
    entry->first = aiSize;
    entry->second = aiDebugOverhead;
    EntryNode* firstNode = &MiscSaveStats;
    bool inserted = false;
    EntryNode* node = firstNode;
    EntryNode* previous = 0;
    for (; node && !inserted; previous = node, node = node->next) {
        if (!node->entry) {
            node->entry = entry;
            inserted = true;
        } else if (MiscSaveStat::compare(*entry, *node->entry) > 0) {
            if (!node->next) {
                node->next = new EntryNode(entry);
                inserted = true;
            }
        } else {
            if (!previous) {
                EntryNode& head = *firstNode;
                if (head.entry) {
                    EntryNode* copy = new EntryNode(head.entry);
                    copy->next = head.next;
                    head.next = copy;
                }
                head.entry = entry;
            } else {
                previous->next = new EntryNode(entry);
                previous->next->next = node;
            }
            inserted = true;
        }
    }
}
}   // namespace ns_BGSSaveLoadStatsMap_AddMiscSaveStat

// @f4 0x140d02170  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSSaveLoadStructs_lambda_9072a7e4_operator_call: notify the optional object, then report success.
int BGSSaveLoadStructs_lambda_9072a7e4_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140d021a0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSSaveLoadStructs_lambda_9072a7e4_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140d02250  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadStructs_lambda_6cfb874f_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSSaveLoadStructs_lambda_6cfb874f_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSSaveLoadStructs_lambda_6cfb874f_operator_call

// @f4 0x140d022d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadStructs_lambda_0619db32_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadStructs_lambda_0619db32_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadStructs_lambda_0619db32_operator_call

// @f4 0x140d02360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadStructs_lambda_d66d8a00_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadStructs_lambda_d66d8a00_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadStructs_lambda_d66d8a00_operator_call

// @f4 0x140d02380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadStructs_lambda_d66d8a00_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadStructs_lambda_d66d8a00_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadStructs_lambda_d66d8a00_helper_func_cdecl

// @f4 0x140d023d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadStructs_lambda_014cfa1b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadStructs_lambda_014cfa1b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSaveLoadStructs_lambda_014cfa1b_operator_call

// @f4 0x140d02420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadStructs_lambda_014cfa1b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadStructs_lambda_014cfa1b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSSaveLoadStructs_lambda_014cfa1b_helper_func_cdecl

// @f4 0x140d024c0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BGSChangeFlagStats {
struct BGSChangeFlagStats {
    unsigned changeFlag;
    unsigned count;
    unsigned size;
};

template <class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& item, const T& pivot) const {
        return pivot.size > item.size;
    }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x140d024c0
unsigned ArrayPartitionRecursive(BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>& arArray,
                                 const ArrayQuickSortFunctor<BGSChangeFlagStats>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const BGSChangeFlagStats& pivot = arArray[aiLowIndex];
    BGSChangeFlagStats temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], &temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BGSChangeFlagStats

// @f4 0x140d025b0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BGSSaveLoadBaseObjectStats {
struct BGSSaveLoadBaseObjectStats {
    unsigned statsBeforeSortKey[3];
    unsigned sortKey;
    unsigned remainingStats[2];
};

template <class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& item, const T& pivot) const {
        return pivot.sortKey > item.sortKey;
    }
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    unsigned char* QBuffer() { return static_cast<unsigned char*>(this->data); }
    T& operator[](unsigned index) { return reinterpret_cast<T*>(QBuffer())[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x140d025b0
unsigned ArrayPartitionRecursive(BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>& arArray,
                                 const ArrayQuickSortFunctor<BGSSaveLoadBaseObjectStats>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const size_t firstOffset = aiLowIndex * sizeof(BGSSaveLoadBaseObjectStats);
    const BGSSaveLoadBaseObjectStats& pivot = arArray[aiLowIndex];
    BGSSaveLoadBaseObjectStats temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    unsigned char* storage = arArray.QBuffer();
    BSTArrayInternal_SwapElements(storage + firstOffset, reinterpret_cast<BGSSaveLoadBaseObjectStats*>(storage) + last, &temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BGSSaveLoadBaseObjectStats

// @f4 0x140d026a0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BGSChangeFlagStats {
unsigned int ArrayPartitionRecursive_BGSChangeFlagStats(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BGSChangeFlagStats(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_BGSChangeFlagStats(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_BGSChangeFlagStats(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSChangeFlagStats

// @f4 0x140d02730  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats {
uint32_t ArrayPartitionRecursive_BGSSaveLoadBaseObjectStats(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_BGSSaveLoadBaseObjectStats(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats

// @f4 0x140d027c0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_BSTScatterTableScrapAllocator {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_BSTScatterTableScrapAllocator

// @f4 0x140d028e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BuildStatsFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}



// A hash table: form ids to their saved changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BGSSaveLoadGameUtil::BuildStatsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BuildStatsFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BGSSaveLoadGameUtil {
// Counts the saved changes of each form.  src: modding community (Buffout 4 PDB, name)
struct BuildStatsFunctor {
    // BGSSaveLoadGameUtil::BuildStatsFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSSaveLoadGameUtil_BuildStatsFunctor_operator_call(uint32_t formID, BGSFormChanges& changes);

    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes) { return BGSSaveLoadGameUtil_BuildStatsFunctor_operator_call(formID, changes); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::BSTScatterTableBase_ForEachImpl_BuildStatsFunctor<BGSSaveLoadGameUtil::BuildStatsFunctor>(BGSSaveLoadGameUtil::BuildStatsFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BuildStatsFunctor

// @f4 0x140d02980  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_GatherUnloadedFormsFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}



// A hash table: form ids to their saved changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_GatherUnloadedFormsFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BGSSaveLoadGameUtil {
// Gathers the forms whose changes are saved but that are not loaded.  src: modding community (Buffout 4 PDB, name)
struct GatherUnloadedFormsFunctor {
    // BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call(uint32_t formID, BGSFormChanges& changes);

    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes) { return BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call(formID, changes); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::BSTScatterTableBase_ForEachImpl_GatherUnloadedFormsFunctor<BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor>(BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_GatherUnloadedFormsFunctor

// @f4 0x140d02a20  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadStructs {
// src: PC_PDB_2019 0x140d02a20




struct BSTScatterTableEntry {
    TESForm* key;                       // +0x00
    BGSSaveLoadBaseObjectStats value;   // +0x08
    BSTScatterTableEntry* next;         // +0x20
};

struct BSTScatterTableKernel {
    unsigned char pad0[4];              // +0x00
    unsigned int mask;                  // +0x04
    unsigned char pad8[8];              // +0x08
    BSTScatterTableEntry* end;          // +0x10
};

bool BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(const BSTScatterTableKernel* self, const BSTScatterTableEntry* apTable,
                   unsigned int auiHashValue, TESForm** aKey, BGSSaveLoadBaseObjectStats& aValue)
{
    const BSTScatterTableEntry* found = nullptr;
    if (apTable) {
        const BSTScatterTableEntry* entry = &apTable[auiHashValue & (self->mask - 1)];
        if (entry && entry->next) {
            TESForm* key = *aKey;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != self->end);
        }
    }
    const bool result = (found != nullptr);
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadStructs

// @f4 0x140d02b00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSFormChanges_BSTScatterTableScrapAllocator {
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Node {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_BGSFormChanges_BSTScatterTableScrapAllocator(Cls* self, void (*aFunctor)(void*, void*), uint8_t abFreeMemory)
{
    Node* node = static_cast<Node*>(self->unk20);
    uint32_t result = 0;
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk18 != nullptr) {
                    aFunctor(node, &node->unk08);
                    node->unk18 = nullptr;
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x20);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSFormChanges_BSTScatterTableScrapAllocator

// @f4 0x140d02ba0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSSaveLoadBaseObjectStats {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_BGSSaveLoadBaseObjectStats(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 32) != nullptr) {
                aFunctor(table, table + 8);
                *reinterpret_cast<void**>(table + 32) = nullptr;
            }
            table += 40;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSaveLoadBaseObjectStats

// @f4 0x140d02c60  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSChangeFlagStats {
uint32_t ArrayPartitionRecursive_BGSChangeFlagStats(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BGSChangeFlagStats(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BGSChangeFlagStats(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BGSChangeFlagStats(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BGSChangeFlagStats(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_BGSChangeFlagStats(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BGSChangeFlagStats

// @f4 0x140d02ce0  bscore/bstarrayalg.inl:107
namespace ns_QuickSort_BGSChangeFlagStats_BSTArrayHeapAllocator {

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void QuickSort_BGSChangeFlagStats_BSTArrayHeapAllocator();
};

uint32_t ArrayPartitionRecursive_BGSChangeFlagStats(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSChangeFlagStats(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_BGSChangeFlagStats(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_BGSChangeFlagStats(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_BGSChangeFlagStats(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_BGSChangeFlagStats_BSTArrayHeapAllocator()
{
    SortAll(this, &Less());
}
}   // namespace ns_QuickSort_BGSChangeFlagStats_BSTArrayHeapAllocator

// @f4 0x140d02d60  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSSaveLoadBaseObjectStats {
uint32_t ArrayPartitionRecursive_BGSSaveLoadBaseObjectStats(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BGSSaveLoadBaseObjectStats(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_BGSSaveLoadBaseObjectStats(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BGSSaveLoadBaseObjectStats

// @f4 0x140d02de0  bscore/bstarrayalg.inl:107
namespace ns_QuickSort_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator {

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void QuickSort_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator();
};

uint32_t ArrayPartitionRecursive_BGSSaveLoadBaseObjectStats(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_BGSSaveLoadBaseObjectStats(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_BGSSaveLoadBaseObjectStats(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator()
{
    SortAll(this, &Less());
}
}   // namespace ns_QuickSort_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator

// @f4 0x140d031c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSFormChanges_BGSSaveLoadStructs {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSFormChanges_BSTScatterTableScrapAllocator(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSFormChanges_BGSSaveLoadStructs(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSFormChanges_BSTScatterTableScrapAllocator(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSFormChanges_BGSSaveLoadStructs

// @f4 0x140d03250  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableKernel

// @f4 0x140d032f0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BGSSaveLoadBaseObjectStats_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSSaveLoadBaseObjectStats>: a BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>.
class BGSSaveLoadBaseObjectStatsScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSSaveLoadBaseObjectStatsScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSSaveLoadBaseObjectStatsScrapArray* BGSSaveLoadBaseObjectStatsScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
    return this;
}
}   // namespace ns_BSScrapArray_BGSSaveLoadBaseObjectStats_ctor

// @f4 0x140d033c0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayForCByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0xc);
    return fields;
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_ctor

// @f4 0x140d03420  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
class BGSSaveLoadBaseObjectStatsScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSSaveLoadBaseObjectStatsScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSSaveLoadBaseObjectStatsScrapBSTArray* BGSSaveLoadBaseObjectStatsScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
    return this;
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_ctor

// @f4 0x140d034b0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_unsigned_int_BGSFormChanges_ctor {
extern const char BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_unsigned_int_BGSFormChanges_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_unsigned_int_BGSFormChanges_ctor

// @f4 0x140d03530  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BGSFormChanges {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BGSFormChanges(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSFormChanges

// @f4 0x140d035d0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BGSFormChanges {
extern const char BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BGSFormChanges(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSFormChanges

// @f4 0x140d03710  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BGSFormChanges {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BGSFormChanges(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BGSFormChanges

// @f4 0x140d03750  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_unsigned_int_BGSFormChanges_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_unsigned_int_BGSFormChanges_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_unsigned_int_BGSFormChanges_ctor

// @f4 0x140d037b0  gamebryo/corelibs/nimain/nitmap.h:66
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_ctor {
// NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> constructor.  The two vtables below are the
// NiTMapBase and NiTMap vtables of this instantiation (src: RTTI / vtable names).
extern void* NiTMapBase_vftable_ENUM_FORM_ID;
extern void* NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;

void* NiMalloc_uint64(uint32_t size);

struct NiTMapImpl {
    void* vtable;
    uint32_t bucketCount;
    uint32_t padding;
    void* buckets;
    uint32_t itemCount;
};

// src: RTTI vtable symbols of NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>.
NiTMapImpl* NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_ctor(NiTMapImpl* self, uint32_t uiHashSize) {
    self->vtable = &NiTMapBase_vftable_ENUM_FORM_ID;
    self->bucketCount = uiHashSize;
    self->itemCount = 0;
    self->buckets = NiMalloc_uint64(uiHashSize * 8);
    memset(self->buckets, 0, (size_t)self->bucketCount * 8);
    self->vtable = &NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;
    return self;
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_ctor

// @f4 0x140d03810  gamebryo/corelibs/nimain/nitmapbase.inl:21
namespace ns_NiTMapBase_ctor_ENUM_FORM_ID {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_ENUM_FORM_ID;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_ENUM_FORM_ID(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_ENUM_FORM_ID(unsigned int uiHashSize)
{
    this->bucketCount = uiHashSize;
    this->vtable = &NiTMapBase_vftable_ENUM_FORM_ID;
    this->size = 0;

    void *table = NiMalloc_uint64(uiHashSize * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_ENUM_FORM_ID

// @f4 0x140d038f0
namespace ns_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_ctor

// @f4 0x140d039a0  game/savegame/BGSSaveLoadStructs.cpp:183
namespace ns_BGSSaveLoadUtilities_ZLibAllocator_ctor {
class ScrapHeap {
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ScrapBuffer {
    __forceinline explicit ScrapBuffer(uint32_t capacity)
        : data(GetMemoryManager()->GetThreadScrapHeap()->ScrapHeap_Allocate(capacity, 8)), capacity(capacity), size(0) {}

    ScrapBuffer* BGSSaveLoadUtilities_ZLibAllocator_ctor(uint32_t capacity);

    void* data;
    uint32_t capacity;
    uint32_t size;
};

// Constructs the buffer in place on the thread's scrap heap.
ScrapBuffer* ScrapBuffer::BGSSaveLoadUtilities_ZLibAllocator_ctor(uint32_t auiSize) {
    this->ScrapBuffer::ScrapBuffer(auiSize);
    return this;
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibAllocator_ctor

// @f4 0x140d03a10  game/savegame/BGSSaveLoadStructs.cpp:197
namespace ns_BGSSaveLoadUtilities_ZLibDeflateAllocator_ctor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t count, uint32_t size);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct ZLibDeflateAllocator {
    void* pBuffer;
    uint64_t count;
};

extern "C" ZLibDeflateAllocator* BGSSaveLoadUtilities_ZLibDeflateAllocator_ctor(ZLibDeflateAllocator* self)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* alloc = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* mem = ScrapHeap_Allocate(alloc, 0x41720, 8);
    self->count = 0x41720;
    self->pBuffer = mem;
    return self;
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibDeflateAllocator_ctor

// @f4 0x140d03a70  game/savegame/BGSSaveLoadStructs.cpp:198
namespace ns_BGSSaveLoadUtilities_ZLibInflateAllocator_ctor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t count, uint32_t size);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct ZLibInflateAllocator {
    void* pBuffer;
    uint64_t count;
};

extern "C" ZLibInflateAllocator* BGSSaveLoadUtilities_ZLibInflateAllocator_ctor(ZLibInflateAllocator* self)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, 0x9be8, 8);
    self->count = 0x9be8;
    self->pBuffer = result;
    return self;
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibInflateAllocator_ctor

// @f4 0x140d03ad0
namespace ns_BSScrapArray_BGSSaveLoadBaseObjectStats_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BGSSaveLoadBaseObjectStats_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BGSSaveLoadBaseObjectStats_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BGSSaveLoadBaseObjectStats_dtor

// @f4 0x140d03b00  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_MiscSaveStat_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_MiscSaveStat_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_MiscSaveStat_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_MiscSaveStat_dtor

// @f4 0x140d03ba0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_dtor {
struct BGSChangeFlagStats;  // BGSChangeFlagStats
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSChangeFlagStatsArray::BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_dtor

// @f4 0x140d03be0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_dtor

// @f4 0x140d03c70  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSFormChanges_BSTScatterTableScrapAllocator {
struct Object
{
    uint64_t key;
    uint64_t value;
    uint64_t unk10;
    Object* next;
};

struct Owner
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* allocator;
    Object* buckets;
};

void BSTScatterTableKernel_NoOpFunctor_BGSFormChanges_BSTScatterTableScrapAllocator(Object* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* allocator, void* block);

void BSTScatterTableBase_dtor_BGSFormChanges_BSTScatterTableScrapAllocator(Owner* owner)
{
    Object* entry = owner->buckets;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BGSFormChanges_BSTScatterTableScrapAllocator(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(owner->allocator, owner->buckets);
        owner->count = 0;
        owner->unk08 = 0;
        owner->buckets = 0;
        owner->unk0c = 0;
    } else {
        owner->count = 0;
        owner->unk08 = 0;
        owner->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSFormChanges_BSTScatterTableScrapAllocator

// @f4 0x140d03d10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSSaveLoadBaseObjectStats {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadBaseObjectStats(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BGSSaveLoadBaseObjectStats(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadBaseObjectStats(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSaveLoadBaseObjectStats

// @f4 0x140d03e40  gamebryo/corelibs/nimain/nitmap.inl:17
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_dtor {
// NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable[];
extern const void* const NiTMapBase_vftable_ENUM_FORM_ID[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_ENUM_FORM_ID(NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*> (NiTMapBase destructor inlined)
void DestroyNiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData(NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData* map)
{
    map->vtable = NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;
    NiTMapBase_RemoveAll_ENUM_FORM_ID(map);
    map->vtable = NiTMapBase_vftable_ENUM_FORM_ID;
    NiTMapBase_RemoveAll_ENUM_FORM_ID(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_dtor

// @f4 0x140d03e80  gamebryo/corelibs/nimain/nitmapbase.inl:34
namespace ns_NiTMapBase_dtor_ENUM_FORM_ID {
void NiTMapBase_RemoveAll_ENUM_FORM_ID(char*);
void NiFree_NiMemoryDefines(char*);
extern char NiTMapBase_vftable_ENUM_FORM_ID[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void NiTMapBase_dtor_ENUM_FORM_ID(char* self)
{
    *reinterpret_cast<char**>(self) = NiTMapBase_vftable_ENUM_FORM_ID;
    NiTMapBase_RemoveAll_ENUM_FORM_ID(self);
    char* value2 = *reinterpret_cast<char**>((self + 0x10));
    NiFree_NiMemoryDefines(value2);
}
}   // namespace ns_NiTMapBase_dtor_ENUM_FORM_ID

// @f4 0x140d03f10  game/savegame/BGSSaveLoadStructs.cpp:184
namespace ns_BGSSaveLoadUtilities_ZLibAllocator_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BGSSaveLoadUtilities_ZLibAllocator_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibAllocator_dtor

// @f4 0x140d03f60
namespace ns_BGSSaveLoadUtilities_ZLibDeflateAllocator_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BGSSaveLoadUtilities_ZLibDeflateAllocator_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibDeflateAllocator_dtor

// @f4 0x140d03fb0
namespace ns_BGSSaveLoadUtilities_ZLibInflateAllocator_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BGSSaveLoadUtilities_ZLibInflateAllocator_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibInflateAllocator_dtor

// @f4 0x140d04270  game/savegame/BGSSaveLoadStructs.cpp:470
namespace ns_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call {
// addr: 0x140d04270
// src: public symbol PC_PDB_2019 0x140d04270 (BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::operator())

void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

class BGSFormChanges
{
public:
    char pad0[8];
    void* pData;   // 0x08
};

struct Entry;


struct Kernel
{
    char pad0[0x20];
    Entry* entries;   // 0x20

    bool BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(Entry* apEntries, uint32_t auiHash, const uint32_t& akKey, const BGSFormChanges& akValue, NoOpPreviousValueFunctor& arFunctor) throw();   // SetAt
    void BSTScatterTableBase_Rehash_BGSFormChanges_BSTScatterTableScrapAllocator() throw();   // Rehash

    static __forceinline uint32_t CalcHash(const uint32_t& akKey)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, akKey, 0);
        return hash;
    }

    __forceinline void Insert(const uint32_t& akKey, const BGSFormChanges& akValue)
    {
        const uint32_t hash = CalcHash(akKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(entries, hash, akKey, akValue, functor))
            BSTScatterTableBase_Rehash_BGSFormChanges_BSTScatterTableScrapAllocator();
    }
};

enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};

class LocalGatherUnloadedFormsFunctor
{
public:
    char pad0[8];
    Kernel kUnloadedForms;   // 0x08

    ForEachResult BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call(unsigned int aiFormID, const BGSFormChanges& arChanges);
};

ForEachResult LocalGatherUnloadedFormsFunctor::BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call(unsigned int aiFormID, const BGSFormChanges& arChanges)
{
    if (arChanges.pData)
        kUnloadedForms.Insert(aiFormID, arChanges);
    return FER_CONTINUE;
}
}   // namespace ns_BGSSaveLoadGameUtil_GatherUnloadedFormsFunctor_operator_call

// @f4 0x140d04320
namespace ns_BSSimpleList_MiscSaveStat_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_MiscSaveStat_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_MiscSaveStat_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSimpleList_MiscSaveStat_RemoveAll(apArg1, 0, 0);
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
}   // namespace ns_BSSimpleList_MiscSaveStat_scalar_deleting_dtor

// @f4 0x140d04380
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadBaseObjectStats {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadBaseObjectStats(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadBaseObjectStats

// @f4 0x140d043d0
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_scalar_deleting_dtor {
void NiTMapBase_RemoveAll_ENUM_FORM_ID(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable[];
extern const void* const NiTMapBase_vftable_ENUM_FORM_ID[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapENUM_FORM_IDBSSimpleListSavedFormData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapENUM_FORM_IDBSSimpleListSavedFormData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_vftable;
    NiTMapBase_RemoveAll_ENUM_FORM_ID(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_ENUM_FORM_ID;
    NiTMapBase_RemoveAll_ENUM_FORM_ID(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_scalar_deleting_dtor

// @f4 0x140d04450
namespace ns_NiTMapBase_scalar_deleting_dtor_ENUM_FORM_ID {
void NiTMapBase_RemoveAll_ENUM_FORM_ID(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMapBase_vftable_ENUM_FORM_ID[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemENUM_FORM_IDBSSimpleListSavedFormDataENUM_FORM_IDBSSimpleListSavedFormData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemENUM_FORM_IDBSSimpleListSavedFormDataENUM_FORM_IDBSSimpleListSavedFormData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_ENUM_FORM_ID;
    NiTMapBase_RemoveAll_ENUM_FORM_ID(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_ENUM_FORM_ID

// @f4 0x140d044c0
namespace ns_BGSSaveLoadStatsMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSaveLoadStatsMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveLoadStatsMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSaveLoadStatsMap_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSSaveLoadStatsMap_scalar_deleting_dtor

// @f4 0x140d04520  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Add {
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;


struct Array {
    BGSChangeFlagStats* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" uint32_t BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Add(Array* self, BGSChangeFlagStats* amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, functor, self->capacity, 0xc);
    BGSChangeFlagStats* dest = reinterpret_cast<BGSChangeFlagStats*>(
        reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0xc);
    if (dest != nullptr) {
        dest->uiFlag = amValue->uiFlag;
        dest->uiCount = amValue->uiCount;
        dest->uiSize = amValue->uiSize;
    }
    return index;
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Add

// @f4 0x140d04590  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Add {

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
struct BGSSaveLoadBaseObjectStatsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BGSSaveLoadBaseObjectStats& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSSaveLoadBaseObjectStatsArrayScrap::Add(const BGSSaveLoadBaseObjectStats& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSSaveLoadBaseObjectStats));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSSaveLoadBaseObjectStats*>(data)[index]) BGSSaveLoadBaseObjectStats(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Add

// @f4 0x140d04610  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_MiscSaveStat_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_MiscSaveStat_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_MiscSaveStat_AddHead

// @f4 0x140d046b0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_SavedFormData_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_SavedFormData_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_SavedFormData_AddHead

// @f4 0x140d04780  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_AddUninitialized {
struct BGSChangeFlagStats;  // BGSChangeFlagStats

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSChangeFlagStatsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BGSChangeFlagStats) */);
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140d047c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSSaveLoadBaseObjectStats {
struct BGSSaveLoadBaseObjectStats;  // BGSSaveLoadBaseObjectStats
class ScrapHeap;

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
struct BGSSaveLoadBaseObjectStatsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSSaveLoadBaseObjectStatsArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSaveLoadBaseObjectStats

// @f4 0x140d04800  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadBaseObjectStats {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadBaseObjectStats(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 40;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadBaseObjectStats

// @f4 0x140d04870  gamebryo/corelibs/nimain/nitdefaultallocator.h:30
namespace ns_DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Allocate

// @f4 0x140d048d0  game/savegame/BGSSaveLoadStructs.cpp:186
namespace ns_BGSSaveLoadUtilities_ZLibAllocator_Allocate {
struct ZlibWorkBuffer
{
    char* memory;           // 0x00
    unsigned int capacity;  // 0x08
    unsigned int used;      // 0x0c
};

// Allocation callback given to zlib: takes the next piece of the work buffer.
void* BGSSaveLoadUtilities_ZLibAllocator_Allocate(void* apAllocator, unsigned int auiNumItems, unsigned int aSize)
{
    ZlibWorkBuffer* buffer = static_cast<ZlibWorkBuffer*>(apAllocator);
    void* piece = buffer->memory + buffer->used;
    buffer->used += auiNumItems * aSize;
    return piece;
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibAllocator_Allocate

// @f4 0x140d04a10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Clear {
struct BGSChangeFlagStats;  // BGSChangeFlagStats

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSChangeFlagStatsArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Clear

// @f4 0x140d04a40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Clear

// @f4 0x140d04a70  gamebryo/corelibs/nimain/nitmapbase.inl:197
namespace ns_NiTMapBase_ClearValue_ENUM_FORM_ID {
enum ENUM_FORM_ID : int;

struct SavedFormData;

template <class T> class BSSimpleList;

template <class T> class DFALL;

template <class T0, class T1, class T2> class NiTMapBase;

template <class T0, class T1> class NiTMapItem;

// src: RTTI (slot 4 of NiTMapBase<DFALL<NiTMapItem<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>>, ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>'s vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiTMapBase_ClearValue_ENUM_FORM_ID(NiTMapBase<DFALL<NiTMapItem<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>>, ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>* object)
{
}
}   // namespace ns_NiTMapBase_ClearValue_ENUM_FORM_ID

// @f4 0x140d04a80  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_BGSFormChanges(uint32_t *apEntry,uint64_t apNext,uint32_t *aKey,uint32_t *aValue)

{

  if (apEntry != (uint32_t *)0x0) {

    *apEntry = *aKey;

    apEntry[2] = *aValue;

    *(uint64_t *)(apEntry + 4) = 0;

    *(uint64_t *)(apEntry + 4) = *(uint64_t *)(aValue + 2);

    *(uint64_t *)(apEntry + 6) = apNext;

  }

  return;

}

// @f4 0x140d04ab0  bscore/BSTScatterTable.h:209
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_BGSSaveLoadBaseObjectStats(char* apEntry, char* apNext, char* aKey, char* aValue)
{
    if (apEntry != 0) {
        char* value1 = *reinterpret_cast<char**>(aKey);
        *reinterpret_cast<char**>(apEntry) = value1;
        char* value2 = *reinterpret_cast<char**>(aValue);
        *reinterpret_cast<char**>((apEntry + 0x8)) = value2;
        char* value3 = *reinterpret_cast<char**>((aValue + 0x8));
        *reinterpret_cast<char**>((apEntry + 0x10)) = value3;
        char* value4 = *reinterpret_cast<char**>((aValue + 0x10));
        *reinterpret_cast<char**>((apEntry + 0x20)) = apNext;
        *reinterpret_cast<char**>((apEntry + 0x18)) = value4;
    }
}

// @f4 0x140d04ae0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadBaseObjectStats {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadBaseObjectStats(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSaveLoadBaseObjectStats

// @f4 0x140d04b30  gamebryo/corelibs/nimain/nitdefaultallocator.h:34
namespace ns_DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Deallocate(void*, void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_DFALL_NiTMapItem_ENUM_FORM_ID_BSSimpleList_SavedFormData_Deallocate

// @f4 0x140d04b70  gamebryo/corelibs/nimain/nitmap.inl:33
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_DeleteItem {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_DeleteItem(void* self, NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct* pkItem)
{
    pkItem->unk10 = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkItem, false);
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_DeleteItem

// @f4 0x140d04cc0  game/savegame/BGSSaveLoadStructs.cpp:187
namespace ns_BGSSaveLoadUtilities_ZLibAllocator_Free {
// Same code as 0x140043a30 (matched). Original name unknown.

void BGSSaveLoadUtilities_ZLibAllocator_Free()
{
}
}   // namespace ns_BGSSaveLoadUtilities_ZLibAllocator_Free

// @f4 0x140d04d10  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSSaveLoadBaseObjectStats {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BGSSaveLoadBaseObjectStats(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSSaveLoadBaseObjectStats

// @f4 0x140d04dc0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadStructs_2 {
struct Entry
{
    void* key;
    uint8_t unknown008[0x18];
    Entry* next;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    void* endMarker;
};

Entry* BSTScatterTableKernel_GetAt_BGSSaveLoadStructs_2(Table* table, Entry* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    Entry* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        Entry* entry = &apTable[bucket];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (entry->key == target)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != table->endMarker);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadStructs_2

// @f4 0x140d04e20  gamebryo/corelibs/nimain/nitmapbase.inl:148
namespace ns_NiTMapBase_GetAt_ENUM_FORM_ID {
// src: New Vegas Hash-map lookup by key reference.

struct CombatThreatRecord
{
    void* m_pThreatActor;
    float fRadius;
    void* m_fStartTime;
};

struct NiTMapItem
{
    NiTMapItem* pkNext;
    unsigned int uiHash;
    CombatThreatRecord* pkData;
};

struct NiTMapBase
{
    int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    virtual ~NiTMapBase();
    virtual unsigned int __thiscall GetHash(unsigned int key);
    virtual bool __thiscall Matches(unsigned int key, unsigned int uiHash);
    bool __thiscall GetAt(unsigned int key, CombatThreatRecord*& value);
};


bool __thiscall NiTMapBase::GetAt(unsigned int key, CombatThreatRecord*& val)
{
    NiTMapItem* item;
    unsigned int index = GetHash(key);
    item = m_ppkHashTable[index];
    while (item)
    {
        if (Matches(key, item->uiHash))
        {
            val = item->pkData;
            return true;
        }
        item = item->pkNext;
    }
    return false;
}
}   // namespace ns_NiTMapBase_GetAt_ENUM_FORM_ID

// @f4 0x140d04ed0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSFormChanges_BSTScatterTableScrapAllocator {
// Hash helper: writes the CRC32 of a key into a_crc.
void BSCRC32_GenerateCRC_2(uint32_t* a_crc, uint32_t a_key, uint32_t a_initial);


// src: PDB 1.10.155
struct BSTScatterTableEntry
{
	uint32_t Key;
	BGSFormChanges Value;
	BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	void* unk08;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
    bool GetAtImpl(const uint32_t& a_key, BGSFormChanges& a_value);
};

bool BSTScatterTableBase::GetAtImpl(const uint32_t& aKey, BGSFormChanges& aValue)
{
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);

	BSTScatterTableEntry* found = nullptr;
	if (pTable != nullptr)
	{
		BSTScatterTableEntry* entry = &pTable[hash & (uiSize - 1)];
		if (entry != nullptr && entry->pNext != nullptr)
		{
		scan:
			if (entry->Key == aKey)
			{
				found = entry;
			}
			else
			{
				entry = entry->pNext;
				if (entry != nullptr && entry != pTerminator)
				{
					goto scan;
				}
			}
		}
	}

	const bool result = found != nullptr;
	if (result)
	{
		aValue = found->Value;
	}
	return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSFormChanges_BSTScatterTableScrapAllocator

// @f4 0x140d04f70  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSaveLoadBaseObjectStats {
// BSTScatterTableBase_GetAtImpl_BGSSaveLoadBaseObjectStats: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BGSSaveLoadBaseObjectStats(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BGSSaveLoadBaseObjectStats(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BGSSaveLoadStructs(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSaveLoadBaseObjectStats

// @f4 0x140d050b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSFormChanges_BSTScatterTableScrapAllocator {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_BGSFormChanges_BSTScatterTableScrapAllocator(Table* t, Entry* apTable) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &apTable[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSFormChanges_BSTScatterTableScrapAllocator

// @f4 0x140d05100  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats

// @f4 0x140d05180  gamebryo/corelibs/nimain/nitmapbase.inl:214
namespace ns_NiTMapBase_GetNext_ENUM_FORM_ID {
// src: New Vegas Hash-map iterator advance and key/value output reference.
struct MapEntry
{
    MapEntry* next;
    unsigned int key;
    void* value;
};
struct PointerMap
{
    virtual void unknownVirtual();
    virtual unsigned int GetBucket(unsigned int key);
    unsigned int bucketCount;
    MapEntry** buckets;
    void __thiscall NiTMapBase_GetNext_ENUM_FORM_ID(MapEntry** position, unsigned int* outKey, void** outValue);
};
void PointerMap::NiTMapBase_GetNext_ENUM_FORM_ID(MapEntry** pos, unsigned int* outKey, void** val)
{
    unsigned int bucket;
    {
        MapEntry* current = *pos;
        *outKey = current->key;
        *val = current->value;
        if (current->next != 0)
        {
            *pos = current->next;
        }
        else
        {
            bucket = GetBucket(current->key);
            ++bucket;
            for (; bucket < bucketCount; ++bucket)
            {
                current = buckets[bucket];
                if (current != 0)
                {
                    *pos = current;
                    return;
                }
            }
            *pos = 0;
        }
    }
}
}   // namespace ns_NiTMapBase_GetNext_ENUM_FORM_ID

// @f4 0x140d053a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 12);
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140d053e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_InitialReserve

// @f4 0x140d05460  bscore/BSSimpleList.inl:478
namespace ns_BSSimpleList_MiscSaveStat_Insert {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn)(void* item, void* userData);

extern "C" void BSSimpleList_MiscSaveStat_AddHead(BSSimpleList<void*>* self, void* const* item, AllocFn alloc, void* userData);

namespace LocalSl {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

} // namespace LocalSl

extern "C" void BSSimpleList_MiscSaveStat_Insert(BSSimpleList<void*>* self, void* const apNewItem, CmpFn apCompareFn, AllocFn apAllocateFn, void* apArg) {
    if (!apNewItem) {
        return;
    }
    void* val = apNewItem;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (apCompareFn(val, cur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_MiscSaveStat_AddHead(self, &apNewItem, apAllocateFn, apArg);
            } else {
                BSSimpleList<void*>* n = apAllocateFn ? apAllocateFn(val, apArg) : static_cast<BSSimpleList<void*>*>(new LocalSl::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = apAllocateFn ? apAllocateFn(val, apArg) : static_cast<BSSimpleList<void*>*>(new LocalSl::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace ns_BSSimpleList_MiscSaveStat_Insert

// @f4 0x140d05600  bscore/BSSimpleList.inl:478
namespace ns_BSSimpleList_SavedFormData_Insert {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn)(void* item, void* userData);

extern "C" void BSSimpleList_SavedFormData_AddHead(BSSimpleList<void*>* self, void* const* item, AllocFn alloc, void* userData);

namespace LocalSl {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

} // namespace LocalSl

extern "C" void BSSimpleList_SavedFormData_Insert(BSSimpleList<void*>* self, void* const apNewItem, CmpFn apCompareFn, AllocFn apAllocateFn, void* apArg) {
    if (!apNewItem) {
        return;
    }
    void* val = apNewItem;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (apCompareFn(val, cur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_SavedFormData_AddHead(self, &apNewItem, apAllocateFn, apArg);
            } else {
                BSSimpleList<void*>* n = apAllocateFn ? apAllocateFn(val, apArg) : static_cast<BSSimpleList<void*>*>(new LocalSl::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = apAllocateFn ? apAllocateFn(val, apArg) : static_cast<BSSimpleList<void*>*>(new LocalSl::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace ns_BSSimpleList_SavedFormData_Insert

// @f4 0x140d057a0  gamebryo/corelibs/nimain/nitmapbase.inl:181
namespace ns_NiTMapBase_IsKeysEqual_ENUM_FORM_ID {
// NiTMapBase_IsKeysEqual_ENUM_FORM_ID: whether the two 32-bit values passed in are equal (the object itself is not used).
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00

    bool NiTMapBase_IsKeysEqual_ENUM_FORM_ID(uint32_t a_lhs, uint32_t a_rhs);
};

bool Object::NiTMapBase_IsKeysEqual_ENUM_FORM_ID(uint32_t key1, uint32_t key2)
{
    return key1 == key2;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_ENUM_FORM_ID

// @f4 0x140d057b0  gamebryo/corelibs/nimain/nitmapbase.inl:171
// Reasoned: the bucket of a signed key (key modulo the bucket count at 0x08).
struct NiTMapBase_KeyToHashIndex_ENUM_FORM_ID_Table
{
    uint32_t NiTMapBase_KeyToHashIndex_ENUM_FORM_ID(int32_t key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t NiTMapBase_KeyToHashIndex_ENUM_FORM_ID_Table::NiTMapBase_KeyToHashIndex_ENUM_FORM_ID(int32_t key) const
{
    return (uint32_t)((uint64_t)(int64_t)key % (uint64_t)bucketCount);
}

// @f4 0x140d057c0  gamebryo/corelibs/nimain/nitmap.inl:26
namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_NewItem()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_NiTMap_ENUM_FORM_ID_BSSimpleList_SavedFormData_NewItem

// @f4 0x140d05800  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSFormChanges_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSFormChanges_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSFormChanges_BSTScatterTableScrapAllocator

// @f4 0x140d05810  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadBaseObjectStats {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadBaseObjectStats()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSaveLoadBaseObjectStats

// @f4 0x140d05820  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSSaveLoadBaseObjectStats_QKey {
void* BSTScatterTableDefaultKVStorage_TESForm_BGSSaveLoadBaseObjectStats_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSSaveLoadBaseObjectStats_QKey

// @f4 0x140d05830  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BGSSaveLoadBaseObjectStats(void* value)
{
    return value;
}

// @f4 0x140d05840  bscore/bsthashmap.h:309
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_TESForm(Obj* self) { return self->m_a - self->m_b; }

// @f4 0x140d05850  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_TESForm(const Record* record)
{
    return record->unk04 - record->unk08;
}

// @f4 0x140d05860  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSFormChanges {
extern char BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSFormChanges() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSFormChanges() const
{
    return &BSTScatterTableKernel_deadbeef_BGSFormChanges_BSTScatterTableScrapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSFormChanges

// @f4 0x140d05870  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadBaseObjectStats {
extern char BSTScatterTableKernel_deadbeef_BGSSaveLoadBaseObjectStats;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadBaseObjectStats() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadBaseObjectStats() const
{
    return &BSTScatterTableKernel_deadbeef_BGSSaveLoadBaseObjectStats;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSaveLoadBaseObjectStats

// @f4 0x140d05880  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESForm {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_TESForm(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESForm

// @f4 0x140d05890  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSSaveLoadBaseObjectStats {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSSaveLoadBaseObjectStats(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSSaveLoadBaseObjectStats

// @f4 0x140d058a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSFormChanges_BSTScatterTableScrapAllocator {
// Table implementation of the form-change map held while a save is loaded.
// Real name: BSTScatterTableBase<...unsigned int,BGSFormChanges...>::Rehash  // src: PDB 1.10.155



struct BSTScatterTableEntry
{
    unsigned int uiKey;
    BGSFormChanges Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    unsigned char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry* pTable;

    void Rehash();
};

void* ScrapHeap_Allocate(ScrapHeap* pThreadScrapHeap, uint64_t uiSize, unsigned int uiAlignment);
void ScrapHeap_Deallocate(ScrapHeap* pThreadScrapHeap, void* pMemory);
void BSCRC32_GenerateCRC_2(unsigned int* pOut, unsigned int uiKey, unsigned int uiInitial);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSFormChanges(BSTScatterTableBase* pOwner, BSTScatterTableEntry* pEntries, unsigned int uiHash,
                   BSTScatterTableEntry* pEntry);

void BSTScatterTableBase::Rehash()
{
    unsigned int uiSize = this->uiSize;
    BSTScatterTableEntry* pOldTable = this->pTable;
    unsigned int uiNewSize = uiSize ? 2 * uiSize : 8;
    BSTScatterTableEntry* pNewTable =
        (BSTScatterTableEntry*)ScrapHeap_Allocate(this->pThreadScrapHeap, 32LL * uiNewSize, 0x10u);
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->pTable = pNewTable;
    this->uiLastFree = uiNewSize;
    if (pNewTable != nullptr && uiNewSize != 0)
    {
        BSTScatterTableEntry** ppNext = &pNewTable->pNext;
        do
        {
            *ppNext = nullptr;
            ppNext += 4;
            --uiNewSize;
        } while (uiNewSize != 0);
    }
    if (pOldTable != nullptr)
    {
        unsigned int uiHash;
        BSTScatterTableEntry* pEntry = pOldTable;
        for (; uiSize != 0; ++pEntry)
        {
            --uiSize;
            if (pEntry->pNext != nullptr)
            {
                BSCRC32_GenerateCRC_2(&uiHash, pEntry->uiKey, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSFormChanges(this, this->pTable, uiHash, pEntry);
            }
        }
        ScrapHeap_Deallocate(this->pThreadScrapHeap, pOldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSFormChanges_BSTScatterTableScrapAllocator

// @f4 0x140d05970  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats
{
    unsigned __int64 key;
    void* value[3];
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats* entries;
};

void BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats* table, Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats* source);

void BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats(Table_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats* entries = (Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats

// @f4 0x140d05a80  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSFormChanges_BSTDefaultScrapScatterTable {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_BSTScatterTableScrapAllocator(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BGSFormChanges_BSTDefaultScrapScatterTable(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_BSTScatterTableScrapAllocator(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSFormChanges_BSTDefaultScrapScatterTable

// @f4 0x140d05ad0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSFormChanges_BSTScatterTableScrapAllocator {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_BSTScatterTableScrapAllocator(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSFormChanges_BSTScatterTableScrapAllocator(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_BSTScatterTableScrapAllocator(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSFormChanges_BSTScatterTableScrapAllocator

// @f4 0x140d05af0  bscore/BSSimpleList.inl:19
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_MiscSaveStat_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_MiscSaveStat_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}

// @f4 0x140d05bc0  gamebryo/corelibs/nimain/nitmapbase.inl:130
namespace ns_NiTMapBase_RemoveAll_ENUM_FORM_ID {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void KeyToHashIndex();
    virtual void IsKeysEqual();
    virtual void SetValue();
    virtual void ClearValue(MapEntry*);
    virtual void NewItem();
    virtual void DeleteItem(MapEntry*);

    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    int m_kAllocator_m_uiCount;

    void __thiscall NiTMapBase_RemoveAll_ENUM_FORM_ID();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll_ENUM_FORM_ID()
{
    unsigned int index;

    for (index = 0; index < this->m_uiHashSize; ++index)
    {
        while (this->m_ppkHashTable[index] != 0)
        {
            MapEntry* item = this->m_ppkHashTable[index];
            this->m_ppkHashTable[index] = this->m_ppkHashTable[index]->next;
            this->ClearValue(item);
            this->DeleteItem(item);
        }
    }

    this->m_kAllocator_m_uiCount = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_ENUM_FORM_ID

// @f4 0x140d05c70  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSFormChanges_BSTScatterTableScrapAllocator {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_BSTScatterTableScrapAllocator(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BGSFormChanges_BSTScatterTableScrapAllocator(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_BSTScatterTableScrapAllocator(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSFormChanges_BSTScatterTableScrapAllocator

// @f4 0x140d05ce0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSFormChanges {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSFormChanges(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSFormChanges

// @f4 0x140d05e70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSaveLoadBaseObjectStats(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableHeapAllocator

// @f4 0x140d05fc0  gamebryo/corelibs/nimain/nitmapbase.inl:53
namespace ns_NiTMapBase_SetAt_ENUM_FORM_ID {
// src: New Vegas Hash-map insert or update; second address reference.
struct AnimSequenceBase;
struct MapEntry
{
    MapEntry* m_pkNext;
    unsigned int m_uiKey;
    AnimSequenceBase* m_pkValue;
};

struct PointerMap
{
    virtual void Slot0();
    virtual unsigned int Hash(unsigned int key);
    virtual bool Equal(unsigned int key, unsigned int usKey);
    virtual void SetValue(MapEntry* node, unsigned int key, AnimSequenceBase* value);
    virtual void ClearValue();
    virtual MapEntry* NewItem();
    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    unsigned int m_uiCount;
    void NiTMapBase_SetAt_ENUM_FORM_ID(unsigned int key, AnimSequenceBase* value);
};


void PointerMap::NiTMapBase_SetAt_ENUM_FORM_ID(unsigned int key, AnimSequenceBase* val)
{
    unsigned int index = Hash(key);
    MapEntry* item = m_ppkHashTable[index];
    unsigned int n = 0;
    while (item != 0)
    {
        n++;
        if (Equal(key, item->m_uiKey))
        {
            item->m_pkValue = val;
            return;
        }
        item = item->m_pkNext;
    }
    item = NewItem();
    SetValue(item, key, val);
    item->m_pkNext = m_ppkHashTable[index];
    m_ppkHashTable[index] = item;
    m_uiCount++;
}
}   // namespace ns_NiTMapBase_SetAt_ENUM_FORM_ID

// @f4 0x140d06080  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSFormChanges_BGSSaveLoadStructs_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSFormChanges_BSTScatterTableScrapAllocator(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSFormChanges_BGSSaveLoadStructs_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSFormChanges_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BGSFormChanges_BSTScatterTableScrapAllocator(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BGSFormChanges_BGSSaveLoadStructs_2

// @f4 0x140d06110  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_BGSSaveLoadBaseObjectStats_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSSaveLoadBaseObjectStats(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSSaveLoadBaseObjectStats_BSTScatterTableHeapAllocator

// @f4 0x140d06210  gamebryo/corelibs/nimain/nitmapbase.inl:189
namespace ns_NiTMapBase_SetValue_ENUM_FORM_ID {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void NiTMapBase_SetValue_ENUM_FORM_ID(void* self, char* pkItem, uint32_t key, char* val)
{
    *reinterpret_cast<uint32_t*>((pkItem + 0x8)) = key;
    *reinterpret_cast<char**>((pkItem + 0x10)) = val;
}
}   // namespace ns_NiTMapBase_SetValue_ENUM_FORM_ID

// @f4 0x140d06220  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Swap {
// src: reasoned name. One 0xc-byte item of the array.
struct SwappedItemC {
    char unk[0xc];
};

// src: reasoned name. The array's block of 0xc-byte items.
struct SwappedItemArrayC {
    SwappedItemC* items;  // 00
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);  // swaps two blocks of the size

// src: reasoned name (one instance of a swap template). Swaps the items at the two indices through a scratch item.
void BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Swap(SwappedItemArrayC* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    SwappedItemC scratch;
    BSTArrayInternal_SwapElements(&array->items[aiIndex1], &array->items[aiIndex2], &scratch, sizeof(SwappedItemC));
}
}   // namespace ns_BSTArray_BGSChangeFlagStats_BSTArrayHeapAllocator_Swap

// @f4 0x140d06260  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Swap(Container* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[aiIndex1], &object->entries[aiIndex2], result, 0x18);
}
}   // namespace ns_BSTArray_BGSSaveLoadBaseObjectStats_BSScrapArrayAllocator_Swap

// @f4 0x140d062a0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BGSChangeFlagStats_12_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_BGSChangeFlagStats_12_Swap(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 12);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BGSChangeFlagStats_12_Swap

// @f4 0x140d062c0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BGSSaveLoadBaseObjectStats_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_BGSSaveLoadBaseObjectStats_24_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[24];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BGSSaveLoadBaseObjectStats_24_Swap

// @f4 0x142a9d8c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs

// @f4 0x142a9d8f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadStructs()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9d900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadStructs {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadStructs();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadStructs()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadStructs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadStructs

// @f4 0x142a9d910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadStructs {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadStructs();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadStructs()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadStructs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadStructs

// @f4 0x142a9d920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadStructs {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadStructs();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadStructs()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadStructs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadStructs

// @f4 0x142a9d930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadStructs {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadStructs();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadStructs()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadStructs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadStructs

// @f4 0x142a9d940  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadStructs {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadStructs();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadStructs()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadStructs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadStructs

// @f4 0x142a9d950  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSaveLoadStructs {
extern float DEG_1_BGSSaveLoadStructs;
extern float real_41700000;
extern float DEG_15_BGSSaveLoadStructs;

void init_DEG_15_BGSSaveLoadStructs()
{
	DEG_15_BGSSaveLoadStructs = real_41700000 * DEG_1_BGSSaveLoadStructs;
}
}   // namespace ns_init_DEG_15_BGSSaveLoadStructs

// @f4 0x142a9d970  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSaveLoadStructs {
extern float DEG_TO_RAD_BGSSaveLoadStructs;
extern float DEG_1_BGSSaveLoadStructs;

void init_DEG_1_BGSSaveLoadStructs()
{
    DEG_1_BGSSaveLoadStructs = DEG_TO_RAD_BGSSaveLoadStructs;
}
}   // namespace ns_init_DEG_1_BGSSaveLoadStructs

// @f4 0x142a9d990  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSaveLoadStructs[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadStructs()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSaveLoadStructs, 0);
}

// @f4 0x142a9d9a0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadStructs {
extern float fHk2BSScaleSC_BGSSaveLoadStructs;
extern float fBS2HkScaleSC_BGSSaveLoadStructs;

float init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadStructs()
{
    fBS2HkScaleSC_BGSSaveLoadStructs = 1.0f / fHk2BSScaleSC_BGSSaveLoadStructs;
    return 1.0f / fHk2BSScaleSC_BGSSaveLoadStructs;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadStructs

// @f4 0x142a9d9c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadStructs {
extern float DEG_15_BGSSaveLoadStructs;
extern float fMaxAngleToConsiderForwardC_BGSSaveLoadStructs;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadStructs()
{
    fMaxAngleToConsiderForwardC_BGSSaveLoadStructs = DEG_15_BGSSaveLoadStructs;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadStructs

// @f4 0x142a9d9e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadStructs {
extern float DEG_1_BGSSaveLoadStructs;
extern float fSmallAngleS_BGSSaveLoadStructs;

void init_Movement_Constants_fSmallAngleS_BGSSaveLoadStructs()
{
    fSmallAngleS_BGSSaveLoadStructs = DEG_1_BGSSaveLoadStructs;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadStructs

// @f4 0x142a9da00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadStructs {
extern float DEG_1_BGSSaveLoadStructs;
extern float fSmallAngleSpeedS_BGSSaveLoadStructs;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadStructs()
{
    fSmallAngleSpeedS_BGSSaveLoadStructs = DEG_1_BGSSaveLoadStructs;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadStructs

// @f4 0x142a9da20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadStructs {
extern float fBS2HkScaleSC_BGSSaveLoadStructs;
extern float vBS2HkScaleSC_BGSSaveLoadStructs;
extern float vBS2HkScaleSC_m128_f32_1_BGSSaveLoadStructs;
extern float vBS2HkScaleSC_m128_f32_2_BGSSaveLoadStructs;

void init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadStructs()
{
	vBS2HkScaleSC_BGSSaveLoadStructs = fBS2HkScaleSC_BGSSaveLoadStructs;
	vBS2HkScaleSC_m128_f32_1_BGSSaveLoadStructs = fBS2HkScaleSC_BGSSaveLoadStructs;
	vBS2HkScaleSC_m128_f32_2_BGSSaveLoadStructs = fBS2HkScaleSC_BGSSaveLoadStructs;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadStructs

// @f4 0x142a9da50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadStructs {
extern float fHk2BSScaleSC_BGSSaveLoadStructs;
extern float vHk2BSScaleSC_BGSSaveLoadStructs;
extern float vHk2BSScaleSC_m128_f32_1_BGSSaveLoadStructs;
extern float vHk2BSScaleSC_m128_f32_2_BGSSaveLoadStructs;

void init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadStructs()
{
	vHk2BSScaleSC_BGSSaveLoadStructs = fHk2BSScaleSC_BGSSaveLoadStructs;
	vHk2BSScaleSC_m128_f32_1_BGSSaveLoadStructs = fHk2BSScaleSC_BGSSaveLoadStructs;
	vHk2BSScaleSC_m128_f32_2_BGSSaveLoadStructs = fHk2BSScaleSC_BGSSaveLoadStructs;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadStructs

// @f4 0x142bd8990
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadStructs

// @f4 0x142bd89f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadStructs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadStructs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadStructs

// @f4 0x142bd8a00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadStructs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadStructs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadStructs

// @f4 0x142bd8a10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadStructs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadStructs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadStructs

// @f4 0x142bd8a20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadStructs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadStructs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadStructs

// @f4 0x142bd8a30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadStructs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadStructs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadStructs

// @f4 0x140d00110  game/savegame/BGSSaveLoadStructs.cpp:866
namespace ns_BGSSaveLoadStatsMap_AddUnloadedForm {
enum INITIAL_DATA_TYPE { kInitialDataNone = 0 };


class BGSFormChanges {
public:
    BGSChangeFlags ChangeFlags;
};

class TESObjectREFR;
class BGSSaveFormBuffer;

class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void vfunc05();
    virtual void vfunc06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) throw();
    virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl();
    virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate();
    virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound();
    virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vfunc32();
    virtual TESObjectREFR* IsReference() throw();
    void SaveGameNoThrow(BGSSaveFormBuffer* apSaveGameBuffer) throw() { SaveGame(apSaveGameBuffer); }

    unsigned int GetFormID() const { return formID; }
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }

    char pad08[0xc];
    unsigned int formID;
    unsigned short pad18;
    unsigned char formType;
    unsigned char pad1b;
};

extern void TESForm_SetPersistentFlag(TESForm* self, bool abValue) throw();


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static void Destroy(const BSPointerHandle<T>& aHandle) throw();
};


template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    char pad30[0xd0];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetPersistentCell() const throw();
};

class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char aeType, unsigned int uiIndex) throw();
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* apForm) throw();
    void InitForms(bool abLoadModels) throw();
};
extern BGSSaveLoadGame* pSaveLoadGame;

class BGSSaveLoadManager {
public:
    unsigned char GetMinorVersion() throw();
};
extern BGSSaveLoadManager* pSaveLoadManager;

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer() throw();
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer() throw();
    void SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion) throw();
    unsigned int GetOverhead() throw();
    unsigned int GetBufferSize() const { return uiBufferPosition; }
    unsigned int uiFormID;
    BGSChangeFlags ChangeFlags;
    unsigned char cVersion;
    char pad21[7];
    TESForm* pForm;
};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apSaveGameBuffer, TESForm* apForm, BGSChangeFlags aiChangeFlags) throw();
};

class BGSSaveLoadStatsMap {
protected:
    void AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges);
    unsigned int GetCompressedSize(const BGSSaveFormBuffer& arSaveFormBuffer) throw();
    void AddForm(unsigned int aiFormID, TESForm* apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags, unsigned int aiSize,
                 unsigned int auiCompressedSize, unsigned int aiOverhead, unsigned int aiDebugOverhead, unsigned char acVersion, bool abUnloaded) throw();
};

// src: PC_PDB_2019 0x140d00110
void BGSSaveLoadStatsMap::AddUnloadedForm(TESForm* apForm, const BGSFormChanges& arChanges) {
    TESObjectREFR* pRef = apForm->IsReference();
    if (pRef) {
        TESForm_SetPersistentFlag(pRef, true);
        pRef->spExtraList->SetPersistentCell(static_cast<TESWorldSpace*>(BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetFormOfTypeAtIndex(0x4a, 0))->GetPersistentCell());
    }
    pSaveLoadGame->LoadForm(apForm);
    pSaveLoadGame->InitForms(false);
    BGSSaveFormBuffer saveFormBuffer;
    BGSChangeFlags changeFlags = arChanges.ChangeFlags;
    saveFormBuffer.uiBufferPosition = 0;
    saveFormBuffer.SetHeader(apForm->GetFormID(), changeFlags, apForm->GetFormType(), pSaveLoadManager->GetMinorVersion());
    saveFormBuffer.pForm = apForm;
    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, apForm, changeFlags);
    apForm->SaveGameNoThrow(&saveFormBuffer);
    unsigned int uiCompressedSize = GetCompressedSize(saveFormBuffer);
    AddForm(apForm->GetFormID(), apForm, apForm->GetFormType(), arChanges.ChangeFlags, saveFormBuffer.GetBufferSize(), uiCompressedSize,
            saveFormBuffer.GetOverhead(), 0, saveFormBuffer.cVersion, true);
    if (pRef) {
        pRef->IncRefCount();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pRef->GetHandle());
    }
}
}   // namespace ns_BGSSaveLoadStatsMap_AddUnloadedForm

// @f4 0x140d04110  game/savegame/BGSSaveLoadStructs.cpp:442
namespace ns_BGSSaveLoadGameUtil_BuildStatsFunctor_operator_call {
class TESForm {
public:
	static TESForm* GetFormByNumericID(uint32_t aiID);
	uint8_t pad[0x1A];
	uint8_t cFormType;
};


class BGSSaveFormBuffer {
public:
	uint32_t GetOverhead();
	uint8_t pad[0x14];
	uint32_t uiUncompressedSize;
	uint8_t pad2[0x20 - 0x18];
	uint8_t ucVersion;
};

class BGSUnloadedFormBuffer {
public:
	uint32_t GetOverhead() const;
	uint32_t GetDataSize() const;
	uint32_t GetUncompressedSize() const;
	const uint8_t* pData;
};

class BGSFormChanges {
public:
	BGSChangeFlags iChangeFlags;
	BGSUnloadedFormBuffer UnloadedFormBuffer;
};


namespace BGSSaveLoadGameUtil { struct BuildStatsFunctor; }

class BGSSaveLoadStatsMap {
public:
	friend struct BGSSaveLoadGameUtil::BuildStatsFunctor;
protected:
	void AddForm(uint32_t aiFormID, TESForm* apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aChangeFlags, uint32_t auiUncompressedSize, uint32_t auiDataSize, uint32_t auiOverhead, uint32_t auiExtra, uint8_t aucVersion, bool abFlag);
	void SaveForm(TESForm* apForm, BGSChangeFlags aChangeFlags, BGSSaveFormBuffer* apBuffer);
	uint32_t GetCompressedSize(const BGSSaveFormBuffer& arBuffer);
public:
	uint8_t pad[0x38];
	uint32_t uiFlags;
};

extern uint32_t iSaveGameFormTypeCount;
extern uint32_t cSaveGameFormTypes[];

namespace BSContainer {
	enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BGSSaveLoadGameUtil {
	struct BuildStatsFunctor {
		BSContainer::ForEachResult operator()(uint32_t aiFormID, const BGSFormChanges& arChanges) const;
		BGSSaveLoadStatsMap* pMap;
		BGSSaveFormBuffer* pBuffer;
	};
}

// src: PC_PDB_2019 0x140d04110
BSContainer::ForEachResult BGSSaveLoadGameUtil::BuildStatsFunctor::operator()(uint32_t aiFormID, const BGSFormChanges& arChanges) const
{
	const uint8_t* pData = arChanges.UnloadedFormBuffer.pData;
	if (pData && ((uint8_t)(pMap->uiFlags >> 1) & 1) == 0) {
		uint8_t ucType = pData[0];
		ucType &= 0x3F;
		uint8_t ucVersion = pData[1];
		ENUM_FORM_ID eFormType = (ENUM_FORM_ID)(ucType < iSaveGameFormTypeCount ? cSaveGameFormTypes[ucType] : 0);
		uint32_t uiOverhead = arChanges.UnloadedFormBuffer.GetOverhead();
		uint32_t uiDataSize = arChanges.UnloadedFormBuffer.GetDataSize();
		uint32_t uiUncompressed = arChanges.UnloadedFormBuffer.GetUncompressedSize();
		pMap->AddForm(aiFormID, 0, eFormType, arChanges.iChangeFlags, uiUncompressed, uiDataSize, uiOverhead, 0, ucVersion, false);
	} else if (!arChanges.UnloadedFormBuffer.pData) {
		TESForm* pForm = TESForm::GetFormByNumericID(aiFormID);
		if (pForm) {
			pMap->SaveForm(pForm, arChanges.iChangeFlags, pBuffer);
			uint32_t uiCompressed = pMap->GetCompressedSize(*pBuffer);
			ENUM_FORM_ID eFormType = (ENUM_FORM_ID)pForm->cFormType;
			uint8_t ucVersion = pBuffer->ucVersion;
			uint32_t uiUncompressed = pBuffer->uiUncompressedSize;
			uint32_t uiOverhead = pBuffer->GetOverhead();
			pMap->AddForm(aiFormID, pForm, eFormType, arChanges.iChangeFlags, uiUncompressed, uiCompressed, uiOverhead, 0, ucVersion, false);
		}
	}
	return BSContainer::kContinue;
}
}   // namespace ns_BGSSaveLoadGameUtil_BuildStatsFunctor_operator_call
