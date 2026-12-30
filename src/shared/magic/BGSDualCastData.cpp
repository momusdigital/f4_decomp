// Functions of shared/magic/BGSDualCastData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "TESForm.h"
#include <stdint.h>
#include <cstring>
#include "shared/ManagedObject.h"
#include "shared/ScrapBuffer.h"
#include "fields/TESFile.h"
#include "types/BGSDualCastDataDEF.h"
#include "types/BGSImpactDataSet.h"
#include "types/TESEffectShader.h"

// @f4 0x14006b480  shared/magic/BGSDualCastData.cpp:48
namespace ns_BGSDualCastDataDEF_LoadFrom {
// src: PC_PDB_2019 0x14006b480
// src: PC_PDB_2019 0x14006b480

struct ScrapStreamer {
    uint64_t BufferA;
    uint64_t f8;
    uint8_t* pLoc;

    void Read(void* dst, uint32_t size) {
        for (uint32_t i = 0; i < size; ++i) {
            ((uint8_t*)dst)[i] = *pLoc++;
        }
    }
};

struct BGSDualCastDataDEF {
    uint64_t pProjectile;
    uint64_t pExplosion;
    uint64_t pEffectShader;
    uint64_t pHitEffectArt;
    uint64_t pImpactDataSet;
    uint32_t uiFlags;

    void LoadFrom(ScrapStreamer* buf);
};

void BGSDualCastDataDEF::LoadFrom(ScrapStreamer* arStreamer) {
    uint32_t uiprojectile = 0;
    uint32_t uiexplosion = 0;
    uint32_t uieffectShader = 0;
    uint32_t uihitEffectArt = 0;
    uint32_t uiimpactDataSet = 0;
    arStreamer->Read(&uiprojectile, 4);
    arStreamer->Read(&uiexplosion, 4);
    arStreamer->Read(&uieffectShader, 4);
    arStreamer->Read(&uihitEffectArt, 4);
    arStreamer->Read(&uiimpactDataSet, 4);
    arStreamer->Read((uint8_t*)&uiFlags + 0, 1);
    arStreamer->Read((uint8_t*)&uiFlags + 1, 1);
    arStreamer->Read((uint8_t*)&uiFlags + 2, 1);
    arStreamer->Read((uint8_t*)&uiFlags + 3, 1);
    pProjectile = uiprojectile;
    pExplosion = uiexplosion;
    pEffectShader = uieffectShader;
    pHitEffectArt = uihitEffectArt;
    pImpactDataSet = uiimpactDataSet;
}
}   // namespace ns_BGSDualCastDataDEF_LoadFrom

// @f4 0x14006b620  shared/magic/BGSDualCastData.cpp:64
namespace ns_BGSDualCastData_ctor {
struct BGSDualCastData
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x4d];
	volatile unsigned __int64 u68;
	volatile unsigned __int64 u70;
	volatile unsigned __int64 u78;
	volatile unsigned __int64 u80;
	volatile unsigned __int64 u88;
	volatile unsigned int u90;
};
extern void* BGSDualCastData_vftable[];
void TESBoundObject_ctor(BGSDualCastData* apThis);

BGSDualCastData* BGSDualCastData_ctor(BGSDualCastData* apThis)
{
	TESBoundObject_ctor(apThis);
	apThis->pVtable = BGSDualCastData_vftable;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u1a = 0x85;
	return apThis;
}
}   // namespace ns_BGSDualCastData_ctor

// @f4 0x14006b670  shared/magic/BGSDualCastData.cpp:70
namespace ns_BGSDualCastData_dtor {
extern "C" {
    void TESForm_ClearData(void*);
    void* TESBoundObject_dtor(void*);
}

class BGSDualCastData {
public:
    virtual ~BGSDualCastData() {}
};

void* BGSDualCastData_dtor(BGSDualCastData* self)
{
    self->BGSDualCastData::BGSDualCastData();
    TESForm_ClearData(self);
    return TESBoundObject_dtor(self);
}
}   // namespace ns_BGSDualCastData_dtor

// @f4 0x14006b6a0  shared/magic/BGSDualCastData.cpp:78
namespace ns_BGSDualCastData_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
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
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

// src: PC_PDB_2019 (layout only)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};


// src: PC_PDB_2019
class BGSDualCastData : public TESBoundObject
{
public:
    virtual bool Load(TESFile* file);

    BGSDualCastDataDEF Data;                // 68 DATA
};

// src: PC_PDB_2019 (BGSDualCastData::Load)
bool BGSDualCastData::Load(TESFile* apFile)
{
    LoadForm(apFile);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->TESFile_GetChunkData_uint(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_DATA:
            apFile->GetChunkDataStructStream(Data);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSDualCastData_Load

// @f4 0x14006b870  shared/magic/BGSDualCastData.cpp:108
namespace ns_BGSDualCastData_InitItemImpl {
struct TESFile;

struct TESFile
{
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char BGSProjectile_RTTI_Type_Descriptor[];
extern unsigned char BGSExplosion_RTTI_Type_Descriptor[];
extern unsigned char TESEffectShader_RTTI_Type_Descriptor[];
extern unsigned char BGSArtObject_RTTI_Type_Descriptor[];
extern unsigned char BGSImpactDataSet_RTTI_Type_Descriptor[];
void* TESForm_GetFormByNumericID(int);
void TESForm_AddCompileIndex(unsigned int& uiID, TESFile* apFile);
void TESForm_SetInitialized(void*, unsigned char);
extern "C" TESFile* TESForm_GetFile(void* apForm, int aiIndex);
extern "C" void* __RTDynamicCast(void*, long, void*, void*, int);

struct BGSDualCastData
{
    uint8_t pad0[0x10];
    uint32_t flags;
    uint8_t pad14[0x54];
    uint32_t m68;
    uint8_t pad6c[0x4];
    uint32_t m70;
    uint8_t pad74[0x4];
    uint32_t m78;
    uint8_t pad7c[0x4];
    uint32_t m80;
    uint8_t pad84[0x4];
    uint32_t m88;
};

void BGSDualCastData_InitItemImpl(BGSDualCastData* apThis)
{
    unsigned int uiID;
    uint8_t bFlag;
    uiID = apThis->flags;
    bFlag = (uint8_t)(uiID >> 3);
    if ((bFlag & 1) == 0)
    {
        uiID = apThis->m68;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, TESForm_RTTI_Type_Descriptor, BGSProjectile_RTTI_Type_Descriptor, 0);
            (*(void**)&apThis->m68) = pkCast;
        }
        uiID = apThis->m70;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, TESForm_RTTI_Type_Descriptor, BGSExplosion_RTTI_Type_Descriptor, 0);
            (*(void**)&apThis->m70) = pkCast;
        }
        uiID = apThis->m78;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, TESForm_RTTI_Type_Descriptor, TESEffectShader_RTTI_Type_Descriptor, 0);
            (*(void**)&apThis->m78) = pkCast;
        }
        uiID = apThis->m80;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, TESForm_RTTI_Type_Descriptor, BGSArtObject_RTTI_Type_Descriptor, 0);
            (*(void**)&apThis->m80) = pkCast;
        }
        uiID = apThis->m88;
        if (uiID != 0)
        {
            TESFile* pkFile = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(uiID, pkFile);
            void* pkForm = TESForm_GetFormByNumericID(uiID);
            void* pkCast = __RTDynamicCast(pkForm, 0, TESForm_RTTI_Type_Descriptor, BGSImpactDataSet_RTTI_Type_Descriptor, 0);
            (*(void**)&apThis->m88) = pkCast;
        }
        TESForm_SetInitialized(apThis, 1);
    }
}
}   // namespace ns_BGSDualCastData_InitItemImpl

// @f4 0x14006ba40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDualCastData_lambda_470534c6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDualCastData_lambda_470534c6_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDualCastData_lambda_470534c6_operator_call

// @f4 0x14006bab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDualCastData_lambda_9ee78ffb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDualCastData_lambda_9ee78ffb_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSDualCastData_lambda_9ee78ffb_operator_call

// @f4 0x14006bb00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDualCastData_lambda_9ee78ffb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDualCastData_lambda_9ee78ffb_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSDualCastData_lambda_9ee78ffb_helper_func_cdecl

// @f4 0x14006bb60  shared/fileio/TESFile.h:638
extern "C" {
    void BSStreamer_ScrapAllocator_Allocate(void*);
    uint8_t TESFile_GetChunkData_uint(void*, void*, uint32_t);
    void BGSDualCastDataDEF_LoadFrom(void*, void*);
    void BSStreamer_ScrapAllocator_Free(void*);
}

struct Local {
    void* f0;
    uint32_t f8;
    void* f10;
    uint16_t f18;
    char pad[6];
};

uint8_t TESFile_GetChunkDataStructStream_BGSDualCastDataDEF(void* self, void* arg)
{
    Local loc;
    loc.f8 = ((fields::TESFile *)self)->m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&loc);
    uint16_t w = ((fields::TESFile *)self)->m_currentform_sFormVersion;
    loc.f10 = loc.f0;
    loc.f18 = w;
    uint8_t r = TESFile_GetChunkData_uint(self, loc.f0, loc.f8);
    if (r)
        BGSDualCastDataDEF_LoadFrom(arg, &loc);
    BSStreamer_ScrapAllocator_Free(&loc);
    return r;
}

// @f4 0x14006bcd0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSArtObject_DEFINED")
namespace ns_TESForm_InitItemTT_BGSArtObject {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSArtObject_DEFINED
#define F4_FORM_REFERENCE_BGSArtObject_DEFINED
class BGSArtObject : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSArtObject(FormReference<BGSArtObject>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSArtObject*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSArtObject
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSArtObject_DEFINED")

// @f4 0x14006bd50  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSExplosion_DEFINED")
namespace ns_TESForm_InitItemTT_BGSExplosion {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSExplosion_DEFINED
#define F4_FORM_REFERENCE_BGSExplosion_DEFINED
class BGSExplosion : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSExplosion(FormReference<BGSExplosion>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSExplosion*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSExplosion
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSExplosion_DEFINED")

// @f4 0x14006bdd0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSImpactDataSet_DEFINED")
namespace ns_TESForm_InitItemTT_BGSImpactDataSet {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSImpactDataSet_DEFINED
#define F4_FORM_REFERENCE_BGSImpactDataSet_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSImpactDataSet(FormReference<BGSImpactDataSet>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSImpactDataSet*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSImpactDataSet
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSImpactDataSet_DEFINED")

// @f4 0x14006be50  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSProjectile_DEFINED")
namespace ns_TESForm_InitItemTT_BGSProjectile {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSProjectile_DEFINED
#define F4_FORM_REFERENCE_BGSProjectile_DEFINED
class BGSProjectile : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSProjectile(FormReference<BGSProjectile>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSProjectile*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSProjectile
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSProjectile_DEFINED")

// @f4 0x14006bed0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESEffectShader_DEFINED")
namespace ns_TESForm_InitItemTT_TESEffectShader {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESEffectShader_DEFINED
#define F4_FORM_REFERENCE_TESEffectShader_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESEffectShader(FormReference<TESEffectShader>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESEffectShader*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESEffectShader
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESEffectShader_DEFINED")

// @f4 0x14006bf50  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSDualCastData_133_ctor {
class BGSDualCastData;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<BGSDualCastData, 133>; registers the named form factory.
template <>
ConcreteFormFactory<BGSDualCastData, 133>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(133, this);
}
}   // namespace ns_ConcreteFormFactory_BGSDualCastData_133_ctor

// @f4 0x14006bf80  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSDualCastData_133_95_2_ctor {
class BGSDualCastData;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the alchemy-item object factory specialization.
template <>
ConcreteObjectFormFactory<BGSDualCastData, 133, 95, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<BGSDualCastData, 133>(name)
{}
}   // namespace ns_ConcreteObjectFormFactory_BGSDualCastData_133_95_2_ctor

// @f4 0x14006bfe0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSDualCastData_133_dtor {
class BGSDualCastData;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<BGSDualCastData, 133>; unregisters the form factory.
template <>
ConcreteFormFactory<BGSDualCastData, 133>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(133);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSDualCastData_133_dtor

// @f4 0x14006c010
namespace ns_ConcreteObjectFormFactory_BGSDualCastData_133_95_2_dtor {
class BGSDualCastData;
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the alchemy-item object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<BGSDualCastData, 133, 95, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace ns_ConcreteObjectFormFactory_BGSDualCastData_133_95_2_dtor

// @f4 0x14006c040  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSArtObject_operator_call {
class BGSArtObject : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSArtObject; looks up a form and checks the requested type.
BGSArtObject* LookupArtObject(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<BGSArtObject*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSArtObject_operator_call

// @f4 0x14006c070  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSExplosion_operator_call {
class BGSExplosion : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSExplosion; looks up a form and checks the requested type.
BGSExplosion* LookupExplosionForm(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<BGSExplosion*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSExplosion_operator_call

// @f4 0x14006c0a0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSImpactDataSet_operator_call {
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSImpactDataSet; looks up a form and checks the requested type.
BGSImpactDataSet* LookupImpactDataSet(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<BGSImpactDataSet*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSImpactDataSet_operator_call

// @f4 0x14006c0d0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSProjectile_operator_call {
class BGSProjectile : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSProjectile; looks up a form and checks the requested type.
BGSProjectile* LookupProjectileForm(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<BGSProjectile*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSProjectile_operator_call

// @f4 0x14006c100  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESEffectShader_operator_call {
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESEffectShader; looks up a form and checks the requested type.
TESEffectShader* LookupEffectShader(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<TESEffectShader*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESEffectShader_operator_call

// @f4 0x14006c130
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSDualCastData_133_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSDualCastData;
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

ConcreteFormFactory<BGSDualCastData, 133>* ConcreteFormFactory_BGSDualCastData_133_scalar_deleting_dtor(ConcreteFormFactory<BGSDualCastData, 133>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDualCastData, 133>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSDualCastData_133_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14006c1a0
extern void IFormFactory_UnregisterFormFactory(unsigned char formType);  // IFormFactory::UnregisterFormFactory
extern void IFormFactory_dtor(void *thisPtr);  // IFormFactory::~IFormFactory
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);  // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int zero);  // MemoryManager::Deallocate

extern void *ConcreteFormFactory_BGSDualCastData_133_vftable;  // ConcreteFormFactory vtable
extern void *MemoryManager_Instance_cbuffer;  // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // MemoryManager initFence

// Deleting destructor for ConcreteObjectFormFactory<BGSDualCastData,133,95,2>
// src: PDB 1.10.155
void *ConcreteObjectFormFactory_BGSDualCastData_133_95_2_scalar_deleting_dtor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &ConcreteFormFactory_BGSDualCastData_133_vftable;

    IFormFactory_UnregisterFormFactory(0x85);

    IFormFactory_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, thisPtr, 0);
    }

    return thisPtr;
}

// @f4 0x14006c210
namespace ns_BGSDualCastData_scalar_deleting_dtor {
extern "C" char BGSDualCastData_vftable[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void TESForm_ClearData(void*);
extern "C" void TESBoundObject_dtor(void*);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct BGSDualCastData { void* vtbl; };
BGSDualCastData* BGSDualCastData_scalar_deleting_dtor(BGSDualCastData* self, uint32_t flags)
{
    self->vtbl = BGSDualCastData_vftable;
    TESForm_ClearData(self);
    TESBoundObject_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, nullptr);
    }
    return self;
}
}   // namespace ns_BGSDualCastData_scalar_deleting_dtor

// @f4 0x14006c310  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSDualCastData_133_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSDualCastData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSDualCastDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x85);
}
}   // namespace ns_ConcreteFormFactory_BGSDualCastData_133_GetFormID

// @f4 0x14006c320  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSDualCastData_133_GetFormName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_BGSDualCastData_133_GetFormName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteFormFactory_BGSDualCastData_133_GetFormName

// @f4 0x14006c330  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSDualCastData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSDualCastDataFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}

// @f4 0x14006c340  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSDualCastData_133_95_2_GetObjectName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_BGSDualCastData_133_95_2_GetObjectName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSDualCastData_133_95_2_GetObjectName

// @f4 0x14006c350  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSDualCastData_133_95_2_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSDualCastData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSDualCastDataFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x5f);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSDualCastData_133_95_2_GetObjectType

// @f4 0x14006c360  shared/tesforms/objects/TESObject.h:100
// Always false (a trivial override).
bool TESObject_IsAutoCalc()
{
    return false;
}

// @f4 0x14006c370  shared/formcomponents/TESForm.h:655
// Always false (a trivial override).
bool TESForm_IsMagicItem()
{
    return false;
}

// @f4 0x1429a3010  shared/magic/BGSDualCastData.cpp:42
extern void* sDualCastDataFactory;
extern void* ConcreteObjectFormFactory_BGSDualCastData_133_95_2_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sDualCastDataFactory();
int atexit_atonexit(void (*apFunc)());

void init_sDualCastDataFactory()
{
	IFormFactory_RegisterFormFactory(0x85, &sDualCastDataFactory);
	sDualCastDataFactory = ConcreteObjectFormFactory_BGSDualCastData_133_95_2_vftable;
	atexit_atonexit(atexit_sDualCastDataFactory);
}

// @f4 0x142b52ae0
namespace ns_atexit_sDualCastDataFactory {
class BGSDualCastData;

// Creates forms of one type.  src: RTTI
class IFormFactory
{
public:
    virtual void* Create();
};

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(IFormFactory* factory);

// The factory for one form class and form type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

extern ConcreteFormFactory<BGSDualCastData, 0x85> sDualCastDataFactory;

// At-exit destructor of the dual cast data factory: unregisters form type 0x85.
void atexit_sDualCastDataFactory()
{
    sDualCastDataFactory.ConcreteFormFactory<BGSDualCastData, 0x85>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sDualCastDataFactory
