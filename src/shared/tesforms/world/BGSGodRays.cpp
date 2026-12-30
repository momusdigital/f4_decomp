// Functions of shared/tesforms/world/BGSGodRays in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"
#include "shared/NiColor.h"

// @f4 0x140373960  shared/tesforms/world/BGSGodRays.cpp:32
namespace ns_BGSGodRays_ctor {
// BGSGodRays_ctor: BGSGodRays constructor: builds the form base, then sets the default ray
// colours and parameters and the form type, and initialises the form.

class BGSGodRays
{
public:
    virtual ~BGSGodRays() {}

    BGSGodRays* BGSGodRays_ctor();
    void TESForm_ctor();
    void TESForm_InitializeData();

    unsigned char pad08[0x12];
    unsigned char formType;
    unsigned char pad1b[0x5];
    float params[15];
};

BGSGodRays* BGSGodRays::BGSGodRays_ctor()
{
    TESForm_ctor();
    this->BGSGodRays::~BGSGodRays();
    params[0] = 0.18f;
    params[1] = 0.46f;
    params[2] = 1.0f;
    params[3] = 1.0f;
    params[4] = 1.0f;
    params[5] = 1.0f;
    params[6] = 1.0f;
    params[7] = 0.5f;
    params[8] = 0.25f;
    params[9] = 1.0f;
    params[10] = 3.0f;
    params[11] = 2.0f;
    params[12] = 4.0f;
    params[13] = 0.0f;
    params[14] = 0.75f;
    formType = 0x9d;
    TESForm_InitializeData();
    return this;
}
}   // namespace ns_BGSGodRays_ctor

// @f4 0x140373a00  shared/tesforms/world/BGSGodRays.cpp:41
namespace ns_BGSGodRays_dtor {
struct GodRaysData
{
	char data[0x8];
};

struct BGSGodRays
{
	void** pVtable;
	char pad08[0x18];
	GodRaysData Data;
};
extern void* BGSGodRays_vftable[];
void BGSGodRays_GodRaysData_Clear(void* apThis);
void TESForm_dtor(BGSGodRays* apThis);

void BGSGodRays_dtor(BGSGodRays* apThis)
{
	apThis->pVtable = BGSGodRays_vftable;
	BGSGodRays_GodRaysData_Clear(&apThis->Data);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSGodRays_dtor

// @f4 0x140373a30  shared/tesforms/world/BGSGodRays.cpp:54
namespace ns_BGSGodRays_Load {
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
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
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

// src: PC_PDB_2019
class BGSGodRays : public TESForm
{
public:
    // src: PC_PDB_2019 (size only)
    struct GodRaysData
    {
        uint8_t pad[0x40];
    };

    virtual bool Load(TESFile* file);

    GodRaysData Data;                       // 20 DATA
};

// src: PC_PDB_2019 (BGSGodRays::Load)
bool BGSGodRays::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() == 0x9d) {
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
                apFile->GetChunkData(editorID, apFile->m_chunkSize);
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
    return false;
}
}   // namespace ns_BGSGodRays_Load

// @f4 0x140373c10  shared/tesforms/world/BGSGodRays.cpp:47
namespace ns_BGSGodRays_ClearData {
struct BGSGodRays;

struct BGSGodRays
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void BGSGodRays_GodRaysData_Clear(void*);

void BGSGodRays_ClearData(BGSGodRays* apArg1)
{
    BGSGodRays_GodRaysData_Clear(&apArg1->m20);
}
}   // namespace ns_BGSGodRays_ClearData

// @f4 0x140373c20  shared/tesforms/world/BGSGodRays.cpp:89
namespace ns_BGSGodRays_GodRaysData_LoadFrom {
struct RayColor {
    float red, green, blue;
};

struct GodRaysData {
    RayColor colorAir, colorBack, colorFwd;
    float intensity, scatterAir, scatterBack, scatterFwd, phaseBack, phaseFwd;
};

struct FormDataReader {
    unsigned char* buffer;
    unsigned size;
    const unsigned char* cursor;

    void Read(float& value) {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        for (unsigned i = 0; i < sizeof(value); ++i) {
            bytes[i] = *cursor;
            ++cursor;
        }
    }

};

// src: RTTI BGSGodRays and the DATA subrecord layout
void ReadGodRaysData(GodRaysData* data, FormDataReader* arStreamer)
{
    arStreamer->Read(data->colorBack.red);
    arStreamer->Read(data->colorBack.green);
    arStreamer->Read(data->colorBack.blue);
    arStreamer->Read(data->colorFwd.red);
    arStreamer->Read(data->colorFwd.green);
    arStreamer->Read(data->colorFwd.blue);
    arStreamer->Read(data->intensity);
    arStreamer->Read(data->scatterAir);
    arStreamer->Read(data->scatterBack);
    arStreamer->Read(data->scatterFwd);
    arStreamer->Read(data->phaseBack);
    if (arStreamer->size >= 56) {
        arStreamer->Read(data->colorAir.red);
        arStreamer->Read(data->colorAir.green);
        arStreamer->Read(data->colorAir.blue);
    }
    if (arStreamer->size >= 60)
        arStreamer->Read(data->phaseFwd);
}
}   // namespace ns_BGSGodRays_GodRaysData_LoadFrom

// @f4 0x140374040  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSGodRays_157_ctor {
class BGSGodRays;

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
ConcreteFormFactory<BGSGodRays, 157>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(157, this);
}
}   // namespace ns_ConcreteFormFactory_BGSGodRays_157_ctor

// @f4 0x140374120  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSGodRays_157_dtor {
class BGSGodRays;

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
ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(157);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSGodRays_157_dtor

// @f4 0x140374180
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSGodRays_157_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSGodRays;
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

ConcreteFormFactory<BGSGodRays, 157>* ConcreteFormFactory_BGSGodRays_157_scalar_deleting_dtor(ConcreteFormFactory<BGSGodRays, 157>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSGodRays_157_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403741f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSGodRays_157_125_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSGodRays;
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

ConcreteFormFactory<BGSGodRays, 157>* ConcreteObjectFormFactory_BGSGodRays_157_125_6_scalar_deleting_dtor(ConcreteFormFactory<BGSGodRays, 157>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSGodRays_157_125_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140374260
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BGSGodRays_vftable[];
void BGSGodRays_GodRaysData_Clear(void* ptr);
void TESForm_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BGSGodRays_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = BGSGodRays_vftable;
    BGSGodRays_GodRaysData_Clear(reinterpret_cast<uint8_t*>(self) + 32);
    TESForm_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1403742d0  shared/tesforms/world/BGSGodRays.h:100
namespace ns_BGSGodRays_GodRaysData_Clear {
extern "C" __declspec(dllimport) int memcpy_s(void* dest, size_t destSize, const void* src, size_t count);


class BGSGodRays
{
public:
    struct GodRaysData
    {
        NiColor ColorAir;       // 0x00
        NiColor ColorBack;      // 0x0c
        NiColor ColorFwd;       // 0x18
        float Intensity;        // 0x24
        float ScatterAir;       // 0x28
        float ScatterBack;      // 0x2c
        float ScatterFwd;       // 0x30
        float PhaseBack;        // 0x34
        float PhaseFwd;         // 0x38

        void Clear();
    };
};

// src: PC_PDB_2019 0x1403742d0
void BGSGodRays::GodRaysData::Clear()
{
    GodRaysData defaults;
    defaults.ColorAir.r = 0.18f;
    defaults.ColorAir.g = 0.46f;
    defaults.ColorAir.b = 1.0f;
    defaults.ColorBack.r = 1.0f;
    defaults.ColorBack.g = 1.0f;
    defaults.ColorBack.b = 1.0f;
    defaults.ColorFwd.r = 1.0f;
    defaults.ColorFwd.g = 0.5f;
    defaults.ColorFwd.b = 0.25f;
    defaults.Intensity = 1.0f;
    defaults.ScatterAir = 3.0f;
    defaults.ScatterBack = 2.0f;
    defaults.ScatterFwd = 4.0f;
    defaults.PhaseBack = 0.0f;
    defaults.PhaseFwd = 0.75f;
    memcpy_s(this, sizeof(GodRaysData), &defaults, sizeof(GodRaysData));
}
}   // namespace ns_BGSGodRays_GodRaysData_Clear

// @f4 0x140374390  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSGodRays_157_Create {
struct MemoryManager;
struct BGSGodRays;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BGSGodRays* BGSGodRays_ctor(void* storage);

struct GodRaysFactory
{
    BGSGodRays* ConcreteFormFactory_BGSGodRays_157_Create() const;
};

BGSGodRays* GodRaysFactory::ConcreteFormFactory_BGSGodRays_157_Create() const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t godRaysSize = 0x60;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, godRaysSize, 0, false);
    return storage ? BGSGodRays_ctor(storage) : 0;
}
}   // namespace ns_ConcreteFormFactory_BGSGodRays_157_Create

// @f4 0x1403743e0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSGodRays_157_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSGodRays factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSGodRaysFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x9d);
}
}   // namespace ns_ConcreteFormFactory_BGSGodRays_157_GetFormID

// @f4 0x1403743f0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSGodRays_157_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSGodRays_157_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSGodRays_157_GetFormName

// @f4 0x140374400  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSGodRays_157_125_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSGodRays factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSGodRaysFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSGodRays_157_125_6_GetObjectCategory

// @f4 0x140374410  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSGodRays_157_125_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSGodRays_157_125_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSGodRays_157_125_6_GetObjectName

// @f4 0x140374420  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSGodRays factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSGodRays_157_125_6_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(125);
}

// @f4 0x1429cab10  shared/tesforms/world/BGSGodRays.cpp:27
extern void* sGodRaysFactory;
extern void* ConcreteObjectFormFactory_BGSGodRays_157_125_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sGodRaysFactory();
int atexit_atonexit(void (*apFunc)());

void init_sGodRaysFactory()
{
	IFormFactory_RegisterFormFactory(0x9d, &sGodRaysFactory);
	sGodRaysFactory = ConcreteObjectFormFactory_BGSGodRays_157_125_6_vftable;
	atexit_atonexit(atexit_sGodRaysFactory);
}
