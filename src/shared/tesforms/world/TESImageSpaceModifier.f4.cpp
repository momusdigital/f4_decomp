// Functions of shared/tesforms/world/TESImageSpaceModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/FormFactoryBase.h"
#include "shared/TESMagicTargetForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/DestructibleObjectData.h"
#include "types/NiColorInterpolator.h"

// @f4 0x14039a090  shared/tesforms/world/TESImageSpaceModifier.cpp:118
namespace ns_TESImageSpaceModifier_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    // src: PC_PDB_2019 (bound name)
    void SetTemporary();
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};
// A point on a plane.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct NiPoint2 {
    NiPoint2() {}
    NiPoint2(float x, float y) : x(x), y(y) {}
    float x, y;
};
class NiFloatInterpolator;
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* m_pObject;
};
// A string with its own buffer.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class CharT, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    ~BSStringT();
    CharT* pString;
    uint16_t sLength;
    uint16_t sMaxLength;
};

// A timed change to the image space.  src: PC_PDB_2019 (class name and layout)
class TESImageSpaceModifier : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESImageSpaceModifier();
    virtual ~TESImageSpaceModifier();

    // The modifier's data record.  src: PC_PDB_2019 (struct name); size src: PC_PDB_2019 (field offsets); fields src:
    // reasoned
    struct ImageSpaceModifierData {
        bool animatable;          // +00
        uint8_t pad01[3];
        float duration;           // +04
        uint8_t pad08[0xC0];      // +08
        bool useTarget;           // +C8
        uint8_t padC9[3];
        NiPoint2 radialBlurCenter; // +CC
        uint8_t padD4[0xC];       // +D4
        bool dataE0;              // +E0
        bool dataE1;              // +E1
        uint8_t padE2[0x1A];      // +E2
    };

    ImageSpaceModifierData Data;                                  // +20
    NiPointer<NiFloatInterpolator> ppInterpolator[21][2];         // +120
    NiPointer<NiFloatInterpolator> BlurInterpolator; // +270
    NiPointer<NiFloatInterpolator> DoubleInterpolator; // +278
    NiPointer<NiColorInterpolator> TintColorInterpolator; // +280
    NiPointer<NiColorInterpolator> FadeColorInterpolator; // +288
    NiPointer<NiFloatInterpolator> RadialBlurStrengthInterpolator; // +290
    NiPointer<NiFloatInterpolator> RadialBlurRampupInterpolator; // +298
    NiPointer<NiFloatInterpolator> RadialBlurStartInterpolator; // +2A0
    NiPointer<NiFloatInterpolator> RadialBlurRampDownInterpolator; // +2A8
    NiPointer<NiFloatInterpolator> RadialBlurDownStartInterpolator; // +2B0
    NiPointer<NiFloatInterpolator> DepthOfFieldStrengthInterpolator; // +2B8
    NiPointer<NiFloatInterpolator> DepthOfFieldDistanceInterpolator; // +2C0
    NiPointer<NiFloatInterpolator> DepthOfFieldRangeInterpolator; // +2C8
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteRadiusInterpolator; // +2D0
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteStrengthInterpolator; // +2D8
    NiPointer<NiFloatInterpolator> MotionBlurStrengthInterpolator; // +2E0
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;   // +2E8
};
// The modifier the game builds for temporary use.  src: reasoned
extern TESImageSpaceModifier TESImageSpaceModifier_sDefault;

// Builds an empty modifier: no interpolators, a one-second duration and a centred radial blur.
// src: PC_PDB_2019 0x14039a090
TESImageSpaceModifier::TESImageSpaceModifier()
{
    MemoryContextScope scope(0x1f);
    formType = 0x5d;
    memset(&Data, 0, sizeof(Data));
    Data.animatable = false;
    Data.duration = 1.0f;
    Data.radialBlurCenter = NiPoint2(0.5f, 0.5f);
    Data.useTarget = false;
    Data.dataE0 = false;
    Data.dataE1 = false;
    if (this == &TESImageSpaceModifier_sDefault)
        SetTemporary();
}
}   // namespace ns_TESImageSpaceModifier_ctor

// @f4 0x14039abe0  shared/tesforms/world/TESImageSpaceModifier.cpp:339
namespace ns_TESImageSpaceModifier_Load {
// Loads an image space modifier form from the plugin file: reads every chunk,
// resolving each animated value into a shared interpolator pointer.

class TESFile
{
public:
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { MEM_CONTEXT_FORMS = 0x62 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t align);
        ~AutoScrapBuffer();
        char* data;
    };
};
typedef MemoryManager::AutoScrapBuffer ScrapBuffer;

class NiRefObject
{
public:
    virtual void V0();
    virtual void DeleteThis();
    volatile long refCount;      // +0x08

    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
};

struct TexturePtr
{
    void Set(NiRefObject* object)
    {
        NiRefObject* old = ptr;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old)
                old->DecRefCount();
        }
    }
    NiRefObject* ptr;
};

struct MaterialPtr
{
    void Set(NiRefObject* object)
    {
        NiRefObject* old = ptr;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old)
                old->DecRefCount();
        }
    }
    NiRefObject* ptr;
};

struct TextureRef
{
    NiRefObject* ptr;
};

struct ColorRef
{
    NiRefObject* ptr;
};

struct NiColorA
{
    NiColorA(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    float r;
    float g;
    float b;
    float a;
};

class FormPart
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};

class TESImageSpaceModifier : public FormPart
{
public:
    virtual bool Load(TESFile* apFile);

    uint8_t  flags;              // +0x20
    uint8_t  unk21[7];
    uint32_t slotIds[21][2];     // +0x28
    uint32_t tintId;             // +0xd0  TNAM
    uint32_t baseId;             // +0xd4  BNAM
    uint32_t vId;                // +0xd8  VNAM
    uint32_t rId;                // +0xdc  RNAM
    uint32_t sId;                // +0xe0  SNAM
    uint32_t uId;                // +0xe4  UNAM
    uint32_t unke8[3];
    uint32_t wId;                // +0xf4  WNAM
    uint32_t xId;                // +0xf8  XNAM
    uint32_t yId;                // +0xfc  YNAM
    uint32_t unk100;
    uint32_t name1Id;            // +0x104
    uint32_t name2Id;            // +0x108
    uint32_t name3Id;            // +0x10c
    uint32_t name4Id;            // +0x110
    uint32_t name5Id;            // +0x114
    uint32_t name6Id;            // +0x118
    uint32_t unk11c;
    TexturePtr slots[21][2];     // +0x120
    TexturePtr base;             // +0x270
    TextureRef v;                // +0x278
    ColorRef tint;               // +0x280
    ColorRef name3;              // +0x288
    TexturePtr r;                // +0x290
    TextureRef s;                // +0x298
    TextureRef u;                // +0x2a0
    MaterialPtr name1;            // +0x2a8
    TextureRef name2;            // +0x2b0
    TextureRef w;                // +0x2b8
    TextureRef x;                // +0x2c0
    TextureRef y;                // +0x2c8
    TextureRef name5;            // +0x2d0
    MaterialPtr name6;            // +0x2d8
    TextureRef name4;            // +0x2e0
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(TESImageSpaceModifier* form, TESFile* file);
void    TESForm_SetInitialized(TESImageSpaceModifier* form, bool done);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(TESImageSpaceModifier* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESImageSpaceModifier* form, TESFile* file);
NiRefObject* LoadChunk(TESFile* file, uint32_t* id, uint8_t flags, float scale);
NiRefObject* LoadChunkColor(TESFile* file, uint32_t* id, uint8_t flags, const NiColorA& color);
void    NiPointer_NiFloatInterpolator_operator_assign(TextureRef* ref, NiRefObject* object);
void    NiPointer_NiColorInterpolator_operator_assign(ColorRef* ref, NiRefObject* object);
extern "C" const float TESImageSpaceModifier_fOpDefault[];

// src: PC_PDB_2019 0x14039abe0
bool TESImageSpaceModifier::Load(TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x5d)
        return false;
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        {
            switch (chunk) {
            case 'MANB':
                base.Set(LoadChunk(apFile, &baseId, flags, 0.0f));
                break;
            case '5MAN':
                NiPointer_NiFloatInterpolator_operator_assign(&name5, LoadChunk(apFile, &name5Id, flags, 0.0f));
                break;
            case '4MAN':
                NiPointer_NiFloatInterpolator_operator_assign(&name4, LoadChunk(apFile, &name4Id, flags, 0.0f));
                break;
            case '3MAN':
                NiPointer_NiColorInterpolator_operator_assign(&name3, LoadChunkColor(apFile, &name3Id, flags, NiColorA(1.0f, 1.0f, 1.0f, 0.0f)));
                break;
            case '2MAN':
                NiPointer_NiFloatInterpolator_operator_assign(&name2, LoadChunk(apFile, &name2Id, flags, 0.0f));
                break;
            case '1MAN':
                name1.Set(LoadChunk(apFile, &name1Id, flags, 0.0f));
                break;
            case '6MAN':
                name6.Set(LoadChunk(apFile, &name6Id, flags, 0.0f));
                break;
            case 'DNBO':
                LoadBounds(apFile);
                break;
            case 'DIDE':
                {
                    AutoMemContext context(MEM_CONTEXT_FORMS, false, 0, 0);
                    ScrapBuffer buffer(apFile->chunkSize, 8);
                    char* text = buffer.data;
                    TESFile_GetChunkData_uint(apFile, text, apFile->chunkSize);
                    SetFormEditorID(text);
                }
                break;
            case 'DAMV':
                TESForm_LoadVMData(this, apFile);
                break;
            case 'MAND':
                TESFile_GetChunkData_uint(apFile, &flags, 0xfc);
                break;
            case 'MANR':
                r.Set(LoadChunk(apFile, &rId, flags, 0.0f));
                break;
            case 'MANV':
                NiPointer_NiFloatInterpolator_operator_assign(&v, LoadChunk(apFile, &vId, flags, 0.0f));
                break;
            case 'MANS':
                NiPointer_NiFloatInterpolator_operator_assign(&s, LoadChunk(apFile, &sId, flags, 0.0f));
                break;
            case 'MANU':
                NiPointer_NiFloatInterpolator_operator_assign(&u, LoadChunk(apFile, &uId, flags, 0.0f));
                break;
            case 'MANT':
                NiPointer_NiColorInterpolator_operator_assign(&tint, LoadChunkColor(apFile, &tintId, flags, NiColorA(1.0f, 1.0f, 1.0f, 0.0f)));
                break;
            case 'MANW':
                NiPointer_NiFloatInterpolator_operator_assign(&w, LoadChunk(apFile, &wId, flags, 0.0f));
                break;
            case 'MANX':
                NiPointer_NiFloatInterpolator_operator_assign(&x, LoadChunk(apFile, &xId, flags, 0.0f));
                break;
            case 'MANY':
                NiPointer_NiFloatInterpolator_operator_assign(&y, LoadChunk(apFile, &yId, flags, 0.0f));
                break;
            case 'NRTP':
                LoadPattern(apFile);
                break;
            default:
                if ((uint32_t)(chunk - 0x44414900) <= 0xff) {
                    int32_t slot = chunk & 0x3f;
                    int32_t layer = (chunk >> 6) & 3;
                    slots[slot][layer].Set(LoadChunk(apFile, &slotIds[slot][layer], flags, TESImageSpaceModifier_fOpDefault[layer]));
                }
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        BGSMod_Template_Items_Load(objectTemplate, apFile);
                }
                break;
            case 'PCTS':
                TESForm_LoadSoundTagComponent(this, apFile);
                break;
            }
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    TESForm_SetInitialized(this, true);
    return true;
}
}   // namespace ns_TESImageSpaceModifier_Load

// @f4 0x14039bb70  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_ctor {
// The constructor of ConcreteObjectFormFactory<TESImageSpaceModifier, 93, 60, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 93 (0x5d); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESImageSpaceModifier;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESImageSpaceModifier, 93, 60, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_ctor

// @f4 0x14039bce0
namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor {
// The destructor of ConcreteFormFactory<TESImageSpaceModifier, 93>: clears the factory slot of form type 93 (0x5d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESImageSpaceModifier;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESImageSpaceModifier, 93>::ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_dtor

// @f4 0x1429cb4a0  shared/tesforms/world/TESImageSpaceModifier.cpp:42
namespace ns_init_bShouldUseDialogueImageSpace {
// src: PC_PDB_2019 0x1429cb4a0: bShouldUseDialogueImageSpace. One definition, two functions: its dynamic initializer 0x1429cb4a0 and its atexit
// destructor 0x142b688f0.
SettingT<INISettingCollection> bShouldUseDialogueImageSpace("bShouldUseDialogueImageSpace:Imagespace", true);
}   // namespace ns_init_bShouldUseDialogueImageSpace

// @f4 0x142b688f0
// src: PC_PDB_2019 0x1429cb4a0: bShouldUseDialogueImageSpace. One definition, two functions: its dynamic initializer 0x1429cb4a0 and its atexit
// destructor 0x142b688f0.
SettingT<INISettingCollection> bShouldUseDialogueImageSpace("bShouldUseDialogueImageSpace:Imagespace", true);

// @f4 0x142b68930
namespace ns_atexit_sImageSpaceModFactory {
// Destroys the global ConcreteFormFactory<TESImageSpaceModifier, 93>: clears the factory slot of form type 93 (0x5d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESImageSpaceModifier;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESImageSpaceModifier (form type 93).
extern ConcreteFormFactory<TESImageSpaceModifier, 93> sImageSpaceModFactory;

// Destroys the global factory at shutdown.
void atexit_sImageSpaceModFactory()
{
    sImageSpaceModFactory.ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sImageSpaceModFactory
