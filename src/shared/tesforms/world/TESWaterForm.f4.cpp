// Functions of shared/tesforms/world/TESWaterForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"
#include "shared/TESMagicTargetForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSMaterialType.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BSWaterShaderMaterial.h"
#include "types/DestructibleObjectData.h"

// @f4 0x140489ba0  shared/tesforms/world/TESWaterForm.cpp:173
namespace ns_TESWaterForm_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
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

// A form's texture.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESTexture : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESTexture();
    virtual ~TESTexture();
    uint8_t pad08[0x8];
};

// A colour with alpha.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct NiColorA {
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

// The settings of the water shader.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
struct WaterShaderData {
    WaterShaderData() { Initialize(); }
    // src: PC_PDB_2019 (bound name)
    void Initialize();
    uint8_t pad00[0xD0];
};

class SpellItem;
class NiTexture;
class TESObjectACTI;
class TESImageSpace;
// A kind of water.  src: PC_PDB_2019 (class name, bases and layout)
class TESWaterForm : public TESForm, public TESFullName {
public:
    // src: PC_PDB_2019 (bound name)
    TESWaterForm();
    virtual ~TESWaterForm();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    bool bNeedUpdate;                             // +30
    NiColorA fTexScroll0;                         // +34
    NiColorA fTexScroll1;                         // +44
    NiColorA fTexScroll2;                         // +54
    TESTexture NoiseTexture0;                     // +68
    TESTexture NoiseTexture1;                     // +78
    TESTexture NoiseTexture2;                     // +88
    uint8_t cAlpha;                               // +98
    uint8_t cFlags;                               // +99
    BGSMaterialType* pMaterialType;               // +A0
    BGSSoundDescriptorForm* pWaterSound;          // +A8
    WaterShaderData Data;                         // +B0
    TESWaterForm* pWaterWeatherControl[3];        // +180
    int32_t iCurrentTextureSelect01;              // +198
    int32_t iCurrentTextureSelect02;              // +19C
    uint32_t fFrequencyX;                         // +1A0
    uint32_t fFrequencyY;                         // +1A4
    int32_t iOctaves;                             // +1A8
    float fAmplitude;                             // +1AC
    float fLacunarity;                            // +1B0
    float fBias;                                  // +1B4
    float fGain;                                  // +1B8
    SpellItem* pConsumeSpell;                     // +1C0
    SpellItem* pContactSpell;                     // +1C8
    NiPointer<NiTexture> spNoiseTexture0;         // +1D0
    NiPointer<NiTexture> spNoiseTexture1;         // +1D8
    NiPointer<NiTexture> spNoiseTexture2;         // +1E0
    TESObjectACTI* pPlaceableAutoWater;           // +1E8
    TESObjectACTI* pPlaceableLODWater;            // +1F0
    BSWaterShaderMaterial* pWaterShaderMaterial;  // +1F8
    bool bResetNoiseTextures;                     // +200
    TESImageSpace* pImageSpace;                   // +208
    NiPoint3 kLinearVelocity;                     // +210
    NiPoint3 kAngularVelocity;                    // +21C
};

// Builds an empty kind of water, then sets the data and noise defaults.
// src: PC_PDB_2019 0x140489ba0
TESWaterForm::TESWaterForm()
{
    formType = 0x57;
    // The reduced class declaration omits virtual slots before InitializeData.
    TESWaterForm::InitializeData();
    iCurrentTextureSelect01 = 0;
    iCurrentTextureSelect02 = 0;
    fFrequencyX = 9;
    fFrequencyY = 9;
    iOctaves = 4;
    fAmplitude = 0.5f;
    fLacunarity = 2.0f;
    fBias = 0.5f;
    fGain = 0.5f;
    pContactSpell = 0;
    pConsumeSpell = 0;
    bNeedUpdate = true;
    bResetNoiseTextures = false;
    pPlaceableAutoWater = 0;
    pPlaceableLODWater = 0;
    pWaterShaderMaterial = 0;
}
}   // namespace ns_TESWaterForm_ctor

// @f4 0x14048b500  shared/fileio/TESFile.h:638
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void WaterShaderData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_WaterShaderData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        WaterShaderData_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x14048b710  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_ctor {
// The constructor of ConcreteObjectFormFactory<TESWaterForm, 87, 29, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 87 (0x57); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESWaterForm;  // src: RTTI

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

template ConcreteObjectFormFactory<TESWaterForm, 87, 29, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_ctor

// @f4 0x14048b780
namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor {
// The destructor of ConcreteFormFactory<TESWaterForm, 87>: clears the factory slot of form type 87 (0x57), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESWaterForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESWaterForm, 87>::ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_dtor

// @f4 0x142b6acc0
namespace ns_atexit_sWaterTypeFactory {
// Destroys the global ConcreteFormFactory<TESWaterForm, 87>: clears the factory slot of form type 87 (0x57), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESWaterForm;  // src: RTTI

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

// The global factory for TESWaterForm (form type 87).
extern ConcreteFormFactory<TESWaterForm, 87> sWaterTypeFactory;

// Destroys the global factory at shutdown.
void atexit_sWaterTypeFactory()
{
    sWaterTypeFactory.ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sWaterTypeFactory
