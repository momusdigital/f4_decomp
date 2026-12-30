// Functions of shared/tesforms/gameplay/TESSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include <intrin.h>
#include <new>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/ScrapBuffer.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTEventSource.h"
#include "shared/TESModel.h"
#include "BSFixedString.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"

// @f4 0x1405597f0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESSound_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140559810  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESSound_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESSound_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140559850  shared/tesforms/gameplay/TESSound.cpp:183
namespace ns_TESSoundDefs_RepeaterData_LoadFrom {
namespace BSStreamer
{
    class ScrapAllocator
    {
    };

    // Read cursor over a byte buffer; the cursor advances even through a const streamer.
    template <class Allocator>
    class BaseT
    {
    public:
        template <class T>
        void Read(T& arValue) const
        {
            uint8_t* pDest = reinterpret_cast<uint8_t*>(&arValue);
            for (uint32_t i = 0; i < sizeof(T); ++i)
            {
                pDest[i] = *pCurrent;
                ++pCurrent;
            }
        }

        uint16_t GetVersion() const { return usVersion; }

        void* pAllocator;                  // 0x00
        uint8_t* pBuffer;                  // 0x08
        mutable const uint8_t* pCurrent;   // 0x10
        uint16_t usVersion;                // 0x18
    };

    class ScrapStreamer : public BaseT<ScrapAllocator>
    {
    };
}

namespace TESSoundDefs
{
    struct RepeaterData
    {
        void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

        float MinDelay;    // 0x00
        float MaxDelay;    // 0x04
        bool Stackable;    // 0x08
    };

    // Reads the repeat delays and, from version 0x71 on, the stackable flag.
    // src: PC_PDB_2019 0x140559850
    void RepeaterData::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
    {
        arStreamer.Read(MinDelay);
        arStreamer.Read(MaxDelay);
        if (arStreamer.GetVersion() >= 0x71)
            arStreamer.Read(Stackable);
    }
}
}   // namespace ns_TESSoundDefs_RepeaterData_LoadFrom

// @f4 0x1405598f0  shared/tesforms/gameplay/TESSound.cpp:37
namespace ns_TESSound_CalcBeamData {
// src: PC_PDB_2019 (NiPoint3A base and alignment)
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    explicit NiPoint3A(__m128 value) { Store(value); }

    NiPoint3A& operator=(const NiPoint3A& point) {
        Store(point.Load());
        return *this;
    }

    NiPoint3A& operator+=(const NiPoint3A& point) {
        Store(_mm_add_ps(point.Load(), Load()));
        return *this;
    }

    NiPoint3A& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    __m128 Load() const { return _mm_load_ps(&x); }
    void Store(__m128 value) { _mm_store_ps(&x, value); }
};

extern const __m128 DirectX_g_XMIdentityR3;

// src: PC_PDB_2019 (GetOrientation signature)
class NiMatrix3 {
public:
    NiPoint3A operator*(const NiPoint3A& point) const {
        const __m128 value = point.Load();
        const NiMatrix3 columns = Transpose();
        const __m128 columnX = _mm_load_ps(columns.entries[0]);
        const __m128 columnY = _mm_load_ps(columns.entries[1]);
        const __m128 columnZ = _mm_load_ps(columns.entries[2]);
        const __m128 x = _mm_shuffle_ps(value, value, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2));
        return NiPoint3A(_mm_add_ps(_mm_add_ps(_mm_mul_ps(y, columnY), _mm_mul_ps(x, columnX)),
                                     _mm_mul_ps(z, columnZ)));
    }

private:
    NiMatrix3 Transpose() const {
        const __m128 rowX = _mm_load_ps(entries[0]);
        const __m128 rowY = _mm_load_ps(entries[1]);
        const __m128 rowZ = _mm_load_ps(entries[2]);
        const __m128 firstPairXY = _mm_shuffle_ps(rowX, rowY, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 lastPairXY = _mm_shuffle_ps(rowZ, DirectX_g_XMIdentityR3, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 firstPairZ = _mm_shuffle_ps(rowX, rowY, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 lastPairZ = _mm_shuffle_ps(rowZ, DirectX_g_XMIdentityR3, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 columnX = _mm_shuffle_ps(firstPairXY, lastPairXY, _MM_SHUFFLE(2, 0, 2, 0));
        const __m128 columnY = _mm_shuffle_ps(firstPairXY, lastPairXY, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 columnZ = _mm_shuffle_ps(firstPairZ, lastPairZ, _MM_SHUFFLE(2, 0, 2, 0));
        NiMatrix3 transposed;
        _mm_store_ps(transposed.entries[0], columnX);
        _mm_store_ps(transposed.entries[1], columnY);
        _mm_store_ps(transposed.entries[2], columnZ);
        return transposed;
    }

    __declspec(align(16)) float entries[3][4];
};

class TESFile;
class TESObjectCELL;
class BGSInventoryList;

// src: modding community (form type and common form fields)
enum FormType : uint8_t {
    kFormType_Sound = 0x12
};

class TESForm {
public:
    virtual ~TESForm();

    const TESFile* const* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESBoundObject : public TESForm {};







struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: PC_PDB_2019 (reference data), reasoned field names from its position and base object
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* baseObject;
};

// src: RTTI (BGSPrimitive), reasoned name for its dimensions
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();

    uint32_t primitiveType;
    NiPoint3 bounds;
};

// src: PC_PDB_2019 (CalcBeamData callees)
class ExtraDataList {
public:
    BGSPrimitive* GetPrimitive() const;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    NiMatrix3& GetOrientation(NiMatrix3& rotation) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

class TESSound {
public:
    static bool CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arBeamLoc, NiPoint3A& arOffset);
};

// src: PC_PDB_2019 0x1405598f0
bool TESSound::CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arBeamLoc, NiPoint3A& arOffset) {
    if (!arRef.data.baseObject || arRef.data.baseObject->formType != kFormType_Sound) {
        return false;
    }

    const BGSPrimitive* primitive = arRef.spExtraList->GetPrimitive();
    if (primitive) {
        NiMatrix3 rot;
        arRef.GetOrientation(rot);

        arOffset = primitive->bounds * -1.0f;
        arOffset = rot * arOffset;
        arOffset += arRef.data.location;

        arBeamLoc = primitive->bounds;
        arBeamLoc = rot * arBeamLoc;
        arBeamLoc += arRef.data.location;

        const float offsetY = arOffset.y;
        arOffset.y = arBeamLoc.y;
        arBeamLoc.y = offsetY;
        return true;
    }
    return false;
}
}   // namespace ns_TESSound_CalcBeamData

// @f4 0x140559ae0  shared/tesforms/gameplay/TESSound.cpp:63
namespace ns_TESSound_ctor {
struct TESSound
{
	void** pVtable;
	char pad08[0x12];
	unsigned char cFormType;
	char pad1b[0x4d];
	unsigned __int64 pDescriptor;
	unsigned __int64 u70;
	unsigned char RepeatData_Stackable;
};
extern void* TESSound_vftable[];
void TESBoundAnimObject_ctor(TESSound* apThis);

TESSound* TESSound_ctor(TESSound* apThis)
{
	TESBoundAnimObject_ctor(apThis);
	apThis->pVtable = TESSound_vftable;
	apThis->cFormType = 0x12;
	apThis->pDescriptor = 0;
	apThis->u70 = 0;
	apThis->RepeatData_Stackable = 0;
	return apThis;
}
}   // namespace ns_TESSound_ctor

// @f4 0x140559b40  shared/tesforms/gameplay/TESSound.cpp:84
namespace ns_TESSound_Load {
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
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_SDSC = 0x43534453,
    CHUNK_REPT = 0x54504552,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);    // reads a versioned struct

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



class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSSoundDescriptorForm;

// src: symbol map (TESSoundDefs::RepeaterData, read with TESFile::GetChunkDataStructStream)
namespace TESSoundDefs
{
    struct RepeaterData
    {
        float m_minDelay;       // 00
        float m_maxDelay;       // 04
        bool m_stackable;       // 08
    };
}

// src: RTTI (TESSound)
class TESSound : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    uint8_t pad20[0x68 - 0x20];
    BGSSoundDescriptorForm* m_descriptor;   // 68 SDSC
    TESSoundDefs::RepeaterData m_repeater;  // 70 REPT
};

// src: symbol map (TESSound::Load)
bool TESSound::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x12)
        return false;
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
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_SDSC: {
            uint32_t uiID = 0;
            if (apFile->TESFile_GetChunkData_uint(&uiID, sizeof(uiID)))
                m_descriptor = (BGSSoundDescriptorForm*)(uintptr_t)uiID;
            break;
        }
        case CHUNK_REPT:
            apFile->GetChunkDataStructStream(m_repeater);
            break;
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
}   // namespace ns_TESSound_Load

// @f4 0x140559d60  shared/tesforms/gameplay/TESSound.cpp:124
namespace ns_TESSound_InitItemImpl {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSSoundDescriptorForm_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void TESSound_InitItemImpl(uint64_t self, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(self + 0x68);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            const uint64_t callResult331 = TESForm_GetFile(self, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult331);
            const uint32_t value511 = outputValue1;
            const uint64_t callResult551 = TESForm_GetFormByNumericID(value511);
            const uint64_t callResult871 = RTDynamicCast(callResult551, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSSoundDescriptorForm_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(self + 0x68) = callResult871;
        }
        TESForm_SetInitialized(self, 1);
    }
}
}   // namespace ns_TESSound_InitItemImpl

// @f4 0x140559de0  shared/tesforms/gameplay/TESSound.cpp:75
namespace ns_TESSound_InitializeData {
// src: RTTI .?AVTESSound@@; slot 7 of its vtable resets the sound's runtime state. Its real name is not known yet.
class BGSSoundDescriptorForm;
class TESSound {
public:
    virtual void InitializeData();  // vtable slot 7

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    BGSSoundDescriptorForm* pDescriptor;  // 68
    void* unk70;  // 70
    bool RepeatData_Stackable;   // 78
};

// Clears the two pointers and the flag that hold the sound's runtime state.
void TESSound::InitializeData()
{
    pDescriptor = NULL;
    unk70 = NULL;
    RepeatData_Stackable = false;
}
}   // namespace ns_TESSound_InitializeData

// @f4 0x140559e00  shared/tesforms/gameplay/TESSound.cpp:172
// src: reasoned name

void BGSAudio_RegisterSoundForm(void*, void*);

bool TESSound_SetFormEditorID(char* rcx, char* rdx)
{
    BGSAudio_RegisterSoundForm(rdx, rcx);
    return 1;
}

// @f4 0x140559e20  shared/tesforms/gameplay/TESSound.cpp:141
namespace ns_TESSound_Clone3D {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void DeleteThis();
};
struct NiPointer {
    __int64 ptr;
};
typedef __int64 (*Callback)(void*);

extern float real_3f800000;
extern unsigned char bLoadMarkers_uValue_str;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern "C" void TESBoundObject_Clone3DMarker(void*, TESObjectREFR*, NiPointer&, __int64, __int64, float);
float TESObjectREFR_GetScale(TESObjectREFR*);
__int64 MemoryManager_Allocate(__int64, unsigned int, unsigned int, bool);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 BSFixedString_ctor_char(__int64, __int64);
unsigned int BSFixedString_dtor(__int64);
extern "C" void NiObjectNET_SetName_2(__int64, __int64);
__int64 BSFadeNode_ctor(__int64);

class TESSound {
public:
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer& arsp3d);
};

void TESSound::Clone3D(TESObjectREFR* apRequester, NiPointer& arsp3d)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    float f;
    __int64 ptr = arsp3d.ptr;
    if (ptr != 0) {
        arsp3d.ptr = 0;
        long count0 = _InterlockedDecrement((long*)((unsigned char*)ptr + 8));
        if (count0 == 0) {
            *(__int64*)ptr;
            ((NiRefObject*)ptr)->DeleteThis();
        }
    }
    if (bLoadMarkers_uValue_str != 0) {
        __int64 value3;
        f = (float)((apRequester != 0 ? TESObjectREFR_GetScale(apRequester) : real_3f800000));
        TESBoundObject_Clone3DMarker(this, apRequester, arsp3d, BSFixedString_ctor_char((__int64)&value3, (__int64)"Sound Marker"), (__int64)"marker_soundtint.nif", f);
        BSFixedString_dtor((__int64)&value3);
        return;
    }
    if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
    }
    __int64 allocate = (__int64)(MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, 448, 16, 1));
    __int64 ptr2 = 0;
    if (allocate != 0) {
        ptr2 = BSFadeNode_ctor(allocate);
    }
    __int64 ptr3 = arsp3d.ptr;
    if (ptr3 != ptr2) {
        if (ptr2 != 0) {
            _InterlockedIncrement((long*)((signed char*)ptr2 + 8u));
        }
        arsp3d.ptr = ptr2;
        if (ptr3 != 0) {
            long count1 = _InterlockedDecrement((long*)(ptr3 + 8));
            if (count1 == 0) {
                *(__int64*)ptr3;
                ((VObject2*)ptr3)->DeleteThis();
            }
        }
    }
    auto t2 = *(__int64*)this;
    auto t4 = arsp3d.ptr;
    __int64 name = ((Callback)*(__int64*)((char*)t2 + 464))(this);
    __int64 s = BSFixedString_ctor_char((__int64)&locals, name);
    NiObjectNET_SetName_2(t4, s);
    BSFixedString_dtor((__int64)&locals);
}
}   // namespace ns_TESSound_Clone3D

// @f4 0x140559f80  shared/tesforms/gameplay/TESSound.cpp:164
void TESObject_ClearRequesterHandle();

void TESSound_UnClone3D(void)
{
    TESObject_ClearRequesterHandle();
    return;
}

// @f4 0x140559f90  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESSound_lambda_69ec7c03_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140559fa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESSound_lambda_69ec7c03_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESSound_lambda_69ec7c03_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESSound_lambda_69ec7c03_operator_call

// @f4 0x14055a020  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESSound_lambda_f86b5dd7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESSound_lambda_f86b5dd7_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESSound_lambda_f86b5dd7_operator_call

// @f4 0x14055a0b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESSound_lambda_e8e9046b_operator_call {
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

bool TESSound_lambda_e8e9046b_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESSound_lambda_e8e9046b_operator_call

// @f4 0x14055a100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESSound_lambda_e8e9046b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESSound_lambda_e8e9046b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESSound_lambda_e8e9046b_helper_func_cdecl

// @f4 0x14055a180  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESSound_lambda_133e8229_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14055a1a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESSound_lambda_133e8229_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESSound_lambda_133e8229_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESSound_lambda_133e8229_helper_func_cdecl

// @f4 0x14055a1e0  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_TESSoundDefs_RepeaterData {
namespace BSStreamer {
class ScrapAllocator {
public:
    void* data;
    uint32_t size;
protected:
    void Allocate();
    void Free();
};
}

struct ThreadSafeFileMapStandIn {
    uint64_t table[6];
};

struct FORM {
    uint32_t type;
    uint32_t size;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t unknown;
};

namespace TESSoundDefs {
struct RepeaterData {
    float MinDelay;
    float MaxDelay;
    bool Stackable;
};
}

struct StructStreamBuffer : BSStreamer::ScrapAllocator {
    void Acquire() { Allocate(); }
    void Release() { Free(); }
    const uint8_t* cursor;
    uint16_t formVersion;
    template <typename T> void Read(T& value)
    {
        uint8_t* dest = reinterpret_cast<uint8_t*>(&value);
        for (size_t i = 0; i < sizeof(T); i++)
            dest[i] = *cursor++;
    }
};

class BSFile;
class TESFile {
public:
    template <typename T> bool GetChunkDataStructStream(T& aStruct);
    bool GetChunkData(void* buffer, uint32_t size);

    int m_lastError;
    TESFile* pThreadSafeParent;
    ThreadSafeFileMapStandIn ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: PC_PDB_2019 0x14055a1e0
template <>
bool TESFile::GetChunkDataStructStream<TESSoundDefs::RepeaterData>(TESSoundDefs::RepeaterData& aStruct)
{
    StructStreamBuffer buffer;
    buffer.size = m_actualChunkSize;
    buffer.Acquire();
    buffer.cursor = static_cast<const uint8_t*>(buffer.data);
    buffer.formVersion = m_currentform.formVersion;
    bool ok = GetChunkData(buffer.data, buffer.size);
    if (ok) {
        buffer.Read(aStruct.MinDelay);
        buffer.Read(aStruct.MaxDelay);
        if (buffer.formVersion >= 0x71)
            buffer.Read(aStruct.Stackable);
    }
    buffer.Release();
    return ok;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_TESSoundDefs_RepeaterData

// @f4 0x14055a2f0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESSound_18_ctor {
class TESSound;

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
ConcreteFormFactory<TESSound, 18>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(18, this);
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_ctor

// @f4 0x14055a370  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESSound_18_dtor {
class TESSound;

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
ConcreteFormFactory<TESSound, 18>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(18);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_dtor

// @f4 0x14055a440
namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESSound (form type 0x12).
struct TESSoundFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESSound_18_vftable; // ConcreteFormFactory<TESSound, 18> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESSoundFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESSound, 18, 23, 8> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESSoundFormFactory* ConcreteObjectFormFactory_TESSound_ScalarDeletingDestructor(TESSoundFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESSound_18_vftable;
    IFormFactory_UnregisterFormFactory(0x12);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_scalar_deleting_dtor

// @f4 0x14055a4b0
namespace ns_TESSound_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESBoundAnimObject_dtor(void* object);

// src: RTTI (TESSound, vtable slot 0 is its scalar deleting destructor)
class TESSound
{
public:
	virtual ~TESSound() { TESBoundAnimObject_dtor(this); }

	void* TESSound_scalar_deleting_dtor(unsigned int flags);
};

void* TESSound::TESSound_scalar_deleting_dtor(unsigned int flags)
{
	this->TESSound::~TESSound();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_TESSound_scalar_deleting_dtor

// @f4 0x14055a510  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESSound_18_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x4d];
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned char u78;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* TESSound_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESBoundAnimObject_ctor(Result1*);

Result1* ConcreteFormFactory_TESSound_18_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x80, 0, false));
	if (r1)
	{
	TESBoundAnimObject_ctor(r1);
	r1->u1a = 0x12;
	r1->pVtable = TESSound_vftable;
	r1->u68 = 0;
	r1->u70 = 0;
	r1->u78 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_Create

// @f4 0x14055a590  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESSound_18_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESSound;

const ENUM_FORM_ID kSOUN = static_cast<ENUM_FORM_ID>(0x12);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESSound, kSOUN>*)
{
    return kSOUN;
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_GetFormID

// @f4 0x14055a5a0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESSound_18_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESSound_18_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_GetFormName

// @f4 0x14055a5b0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESSound;

const OBJECT_CATEGORY_TYPE kTESSoundObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(8);
typedef ConcreteObjectFormFactory<
    TESSound, static_cast<ENUM_FORM_ID>(0x12),
    static_cast<OBJECT_TYPE>(23), kTESSoundObjectCategory> TESSoundObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESSoundObjectFactory*)
{
    return kTESSoundObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectCategory

// @f4 0x14055a5c0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectName

// @f4 0x14055a5d0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESSound;

const OBJECT_TYPE kTESSoundObjectType = static_cast<OBJECT_TYPE>(23);
typedef ConcreteObjectFormFactory<
    TESSound, static_cast<ENUM_FORM_ID>(0x12),
    kTESSoundObjectType, static_cast<OBJECT_CATEGORY_TYPE>(8)> TESSoundObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESSoundObjectFactory*)
{
    return kTESSoundObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectType

// @f4 0x1429d2a00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESSound[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESSound()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESSound, 0);
}

// @f4 0x1429d2a10  shared/tesforms/gameplay/TESSound.cpp:28
extern void* sSoundFactory;
extern void* ConcreteObjectFormFactory_TESSound_18_23_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoundFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoundFactory()
{
	IFormFactory_RegisterFormFactory(0x12, &sSoundFactory);
	sSoundFactory = ConcreteObjectFormFactory_TESSound_18_23_8_vftable;
	atexit_atonexit(atexit_sSoundFactory);
}
