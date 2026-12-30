// Functions of shared/tesforms/objects/BGSProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"
#include "shared/TESMagicTargetForm.h"
#include "shared/BGSPreloadable.h"
#include "shared/TESObjectWEAP.h"
#include "types/BGSCollisionLayer.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"

// @f4 0x1402f9e20  shared/tesforms/objects/BGSProjectile.cpp:223
namespace ns_BGSProjectile_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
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
class DestructibleObjectData;
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    DestructibleObjectData* data;
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A form's model.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    virtual ~TESModel();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    uint8_t pad08[0x28];
};

class TESObjectLIGH;
class BGSExplosion;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class BGSProjectile;
// A projectile's data record.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
// The default relaunch interval, 0.25.  src: reasoned (a constant the game reads from memory)
extern const float fDefaultRelaunchInterval_uValue_str;
struct BGSProjectileData {
    BGSProjectileData()
    {
        explosionProximity = 0.0f;
        explosionTimer = 0.0f;
        flags = 0x10000;
        gravity = 0.0f;
        speed = 1000.0f;
        range = 4000.0f;
        light = 0;
        muzzleFlashLight = 0;
        explosionType = 0;
        activeSoundLoop = 0;
        muzzleFlashDuration = 0.0f;
        fadeOutTime = 0.0f;
        force = 0.0f;
        countdownSound = 0;
        deactivateSound = 0;
        defaultWeaponSource = 0;
        coneSpread = 0.0f;
        collisionRadius = 10.0f;
        lifetime = 0.0f;
        relaunchInterval = fDefaultRelaunchInterval_uValue_str;
        decalData = 0;
        collisionLayer = 0;
        vatsProjectile = 0;
        tracerFrequency = 0;
    }
    uint32_t flags;                          // +00
    float gravity;                           // +04
    float speed;                             // +08
    float range;                             // +0C
    TESObjectLIGH* light;                    // +10
    TESObjectLIGH* muzzleFlashLight;         // +18
    float explosionProximity;                // +20
    float explosionTimer;                    // +24
    BGSExplosion* explosionType;             // +28
    BGSSoundDescriptorForm* activeSoundLoop; // +30
    float muzzleFlashDuration;               // +38
    float fadeOutTime;                       // +3C
    float force;                             // +40
    BGSSoundDescriptorForm* countdownSound;  // +48
    BGSSoundDescriptorForm* deactivateSound; // +50
    TESObjectWEAP* defaultWeaponSource;      // +58
    float coneSpread;                        // +60
    float collisionRadius;                   // +64
    float lifetime;                          // +68
    float relaunchInterval;                  // +6C
    BGSTextureSet* decalData;                // +70
    BGSCollisionLayer* collisionLayer;       // +78
    BGSProjectile* vatsProjectile;           // +80
    int8_t tracerFrequency;                  // +88
};

// A projectile.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProjectile();
    virtual ~BGSProjectile();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    BGSProjectileData Data;     // +C0  src: PC_PDB_2019 (layout)
    TESModel MuzzleFlashModel;  // +150  src: PC_PDB_2019 (layout)
    uint32_t eSoundLevel;       // +180  src: PC_PDB_2019 (layout; a SOUND_LEVEL)
};

// Builds a projectile with the default data, then sets the form type and the data defaults.
// src: PC_PDB_2019 0x1402f9e20
BGSProjectile::BGSProjectile()
{
    formType = 0x33;
    // The reduced class declaration omits virtual slots before InitializeData.
    BGSProjectile::InitializeData();
}
}   // namespace ns_BGSProjectile_ctor

// @f4 0x1402fb590  shared/fileio/TESFile.h:638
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
void BGSProjectileData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_BGSProjectileData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        BGSProjectileData_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x1402fb7a0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSProjectile, 51, 32, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 51 (0x33); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSProjectile;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSProjectile, 51, 32, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_ctor

// @f4 0x1402fb810
namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor {
// The destructor of ConcreteFormFactory<BGSProjectile, 51>: clears the factory slot of form type 51 (0x33), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSProjectile;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSProjectile, 51>::ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_dtor

// @f4 0x1429c23e0  shared/tesforms/objects/BGSProjectile.cpp:153
namespace ns_init_fArrowWobbleCurve {
// src: PC_PDB_2019 0x1429c23e0: fArrowWobbleCurve. One definition, two functions: its dynamic initializer 0x1429c23e0 and its atexit
// destructor 0x142b634e0.
SettingT<GameSettingCollection> fArrowWobbleCurve("fArrowWobbleCurve", 1.0f);
}   // namespace ns_init_fArrowWobbleCurve

// @f4 0x1429c2450  shared/tesforms/objects/BGSProjectile.cpp:154
// src: PC_PDB_2019 0x1429c2450: fArrowWobbleDuration. One definition, two functions: its dynamic initializer 0x1429c2450 and its atexit
// destructor 0x142b63520.
SettingT<GameSettingCollection> fArrowWobbleDuration("fArrowWobbleDuration", 1.0f);

// @f4 0x1429c24c0  shared/tesforms/objects/BGSProjectile.cpp:156
namespace ns_init_fArrowWobblePeriod {
// src: PC_PDB_2019 0x1429c24c0: fArrowWobblePeriod. One definition, two functions: its dynamic initializer 0x1429c24c0 and its atexit
// destructor 0x142b63560.
SettingT<GameSettingCollection> fArrowWobblePeriod("fArrowWobblePeriod", 0.05f);
}   // namespace ns_init_fArrowWobblePeriod

// @f4 0x1429c2550  shared/tesforms/objects/BGSProjectile.cpp:152
// src: PC_PDB_2019 0x1429c2550: fDefaultRelaunchInterval. One definition, two functions: its dynamic initializer 0x1429c2550 and its atexit
// destructor 0x142b635a0.
SettingT<GameSettingCollection> fDefaultRelaunchInterval("fDefaultRelaunchInterval", 0.25f);

// @f4 0x142b634a0
// src: PC_PDB_2019 0x1429c2370: fArrowWobbleAmplitude. One definition, two functions: its dynamic initializer 0x1429c2370 and its atexit
// destructor 0x142b634a0.
SettingT<GameSettingCollection> fArrowWobbleAmplitude("fArrowWobbleAmplitude", 0.1f);

// @f4 0x142b634e0
// src: PC_PDB_2019 0x1429c23e0: fArrowWobbleCurve. One definition, two functions: its dynamic initializer 0x1429c23e0 and its atexit
// destructor 0x142b634e0.
SettingT<GameSettingCollection> fArrowWobbleCurve("fArrowWobbleCurve", 1.0f);

// @f4 0x142b63520
namespace ns_atexit_fArrowWobbleDuration {
// src: PC_PDB_2019 0x1429c2450: fArrowWobbleDuration. One definition, two functions: its dynamic initializer 0x1429c2450 and its atexit
// destructor 0x142b63520.
SettingT<GameSettingCollection> fArrowWobbleDuration("fArrowWobbleDuration", 1.0f);
}   // namespace ns_atexit_fArrowWobbleDuration

// @f4 0x142b63560
// src: PC_PDB_2019 0x1429c24c0: fArrowWobblePeriod. One definition, two functions: its dynamic initializer 0x1429c24c0 and its atexit
// destructor 0x142b63560.
SettingT<GameSettingCollection> fArrowWobblePeriod("fArrowWobblePeriod", 0.05f);

// @f4 0x142b635a0
namespace ns_atexit_fDefaultRelaunchInterval {
// src: PC_PDB_2019 0x1429c2550: fDefaultRelaunchInterval. One definition, two functions: its dynamic initializer 0x1429c2550 and its atexit
// destructor 0x142b635a0.
SettingT<GameSettingCollection> fDefaultRelaunchInterval("fDefaultRelaunchInterval", 0.25f);
}   // namespace ns_atexit_fDefaultRelaunchInterval

// @f4 0x142b635e0
namespace ns_atexit_sProjectileFactory {
// Destroys the global ConcreteFormFactory<BGSProjectile, 51>: clears the factory slot of form type 51 (0x33), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSProjectile;  // src: RTTI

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

// The global factory for BGSProjectile (form type 51).
extern ConcreteFormFactory<BGSProjectile, 51> sProjectileFactory;

// Destroys the global factory at shutdown.
void atexit_sProjectileFactory()
{
    sProjectileFactory.ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sProjectileFactory
