// src/f4staging/f4blk_1404a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include <DirectXMath.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x1404ac130
namespace f4m_1404ac130 {
extern "C" {
    extern float DAT_142c48d60;
}

extern "C" void FUN_14065cb60(uint32_t ecx, float xmm1);

void FUN_1404ac130(uint64_t* rcx) {
    uint32_t val = (uint32_t)rcx[0x60 / 8];
    float f_val = DAT_142c48d60;

    FUN_14065cb60(val, f_val);
}
}   // namespace f4m_1404ac130

// @f4 0x1404ac150
namespace f4m_1404ac150 {
extern "C" float DAT_1436eefe0;

struct Target_1404ac150 {
    uint8_t unk00[0xbc];
    float val;
};

extern "C" float FUN_1404ac150(Target_1404ac150* self)
{
    float a = self->val;
    float b = 0.0f;
    if (!(a > b))
    {
        a = DAT_1436eefe0;
    }
    return a;
}
}   // namespace f4m_1404ac150

// @f4 0x1404ac180
namespace f4m_1404ac180 {
// src: PC_PDB_2019 0x1404ac180 (function name, parameter names)
// src: PDB 1.10.155 (class, members, methods, parameter names and layouts of the stand-in types; untouched
// ranges are gaps named by their offset)

// The infinity vector the normalized length compares against: DirectX::g_XMInfinity (src: PDB 1.10.155, the global
// XMVECTORI32 in the game's read-only data), which has no name in the shared map.
extern const __m128 DAT_142c4a520;

class NiPoint3A;
class BGSExplosion;
class BGSHazard;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class BGSModelMaterialSwap;
enum SOUND_LEVEL;

// src: PDB 1.10.155 (the destructor, the constructor, virtual slots 7 to 9 (overload groups in descending slot order), the overrides declared, static members, the size, 0x30, gaps named by their offset)
class TESModel : public BaseFormComponent
{
public:
    TESModel();

    virtual ~TESModel();
    virtual const char* GetModel() const;
    virtual void SetModel(const char* apModel);
    virtual BGSModelMaterialSwap* GetAsModelMaterialSwap();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static const unsigned int uiComponentType;

    unsigned char unknown008[0x28];
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x24)
struct DECAL_DATA_DATA
{
    float fDecalMinWidth;
    float fDecalMaxWidth;
    float fDecalMinHeight;
    float fDecalMaxHeight;
    float fDepth;
    float fShininess;
    float fParallaxScale;
    unsigned char cParallaxPasses;
    unsigned char cFlags;
    unsigned int iColor;
};

// src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, static members, the size, 0x24)
class DecalData
{
public:
    DecalData();
    ~DecalData();

    static DecalData DefaultDecalData;

    DECAL_DATA_DATA Data;
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, parameter names, members at their offsets, the size, 0xc0)
class BGSImpactData : public TESForm, public TESModel
{
public:
    // src: PDB 1.10.155 (enumeration names and values)
    enum ORIENTATION
    {
        ORIENT_SURFACE_NORMAL = 0,
        ORIENT_PROJ_VECTOR = 1,
        ORIENT_PROJ_REFLECT = 2,
        ORIENT_COUNT = 3
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x18)
    struct IMPACT_DATA_DATA
    {
        float fEffectDuration;
        BGSImpactData::ORIENTATION eOrient;
        float fAngleThreshold;
        float fPlacementRadius;
        SOUND_LEVEL eSoundLevel;
        unsigned char cFlags;
        unsigned char cResultOverride;
    };

    BGSImpactData();

    virtual ~BGSImpactData();

    static void CalculateOrientationVector(BGSImpactData::ORIENTATION aeOrientation, const NiPoint3A& arProjectileMovement, const NiPoint3A& arSurfaceNormal, bool abBackface, NiPoint3A& arOrientationVec);

    BGSImpactData::IMPACT_DATA_DATA Data;
    BGSTextureSet* pDecalTextureSet;
    BGSTextureSet* pDecalTextureSet2;
    BGSSoundDescriptorForm* pSound1;
    BGSSoundDescriptorForm* pSound2;
    BGSExplosion* pExplosion;
    BGSHazard* pHazard;
    DecalData DData;
    float MaxFootstepParticleDist;
};

// src: PDB 1.10.155 (base, members, the conversion to __m128, the constructors, the assignments, the
// operators, NormalizeXM, Unitize and Dot with their parameters; the size, 0x10; the kit's NiPoint3A.h
// carries no members, so this private stand-in carries the ones the function uses)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; }
    NiPoint3A(const NiPoint3A& arRhs) { _mm_store_ps(reinterpret_cast<float*>(this), arRhs); }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(reinterpret_cast<float*>(this), aRhs); }
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }

    operator __m128() const { return _mm_load_ps(reinterpret_cast<const float*>(this)); }

    const NiPoint3A& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    const NiPoint3A& operator=(const __m128& aXM) { _mm_store_ps(reinterpret_cast<float*>(this), aXM); return *this; }
    const NiPoint3A& operator=(const NiPoint3A& arRhs) { _mm_store_ps(reinterpret_cast<float*>(this), arRhs); return *this; }

    NiPoint3A operator+(const NiPoint3A& pt) const;
    NiPoint3A operator-(void) const { return NiPoint3A(_mm_sub_ps(DirectX::XMVectorZero(), *this)); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    float operator*(const NiPoint3A& pt) const;
    NiPoint3A operator/(float fScalar) const;
    NiPoint3A& operator+=(const NiPoint3A& pt);
    NiPoint3A& operator-=(const NiPoint3A& pt);
    NiPoint3A& operator*=(float fScalar);
    NiPoint3A& operator/=(float fScalar);

    static __m128 NormalizeXM(const __m128& aXM)
    {
        __m128 vLengthSq = DirectX::XMVector3Dot(aXM, aXM);
        __m128 vLength = _mm_sqrt_ps(_mm_shuffle_ps(vLengthSq, vLengthSq, 0));
        __m128 vResult = _mm_div_ps(aXM, vLength);
        __m128 vNotInfinity = _mm_cmpneq_ps(vLength, DAT_142c4a520);
        __m128 vNotZero = DirectX::XMVectorNotEqual(vLength, DirectX::XMVectorZero());
        return DirectX::XMVectorAndInt(DirectX::XMVectorAndInt(vResult, vNotZero), vNotInfinity);
    }

    void Unitize() { *this = NormalizeXM(*this); }
    float UnitizeGetLength();
    NiPoint3A Cross(const NiPoint3A& pt) const;
    NiPoint3A UnitCross(const NiPoint3A& pt) const;
    float Length() const;
    float SqrLength() const;
    float Dot(const NiPoint3A& pt) const { return _mm_cvtss_f32(DirectX::XMVector3Dot(*this, pt)); }
    bool CloseEnough(const NiPoint3A& aptOther, float afDelta) const;

    uint8_t unknown00c[0x4];
};

// src: PC_PDB_2019 0x1404ac180
void BGSImpactData::CalculateOrientationVector(BGSImpactData::ORIENTATION aeOrientation, const NiPoint3A& arProjectileMovement, const NiPoint3A& arSurfaceNormal, bool abBackface, NiPoint3A& arOrientationVec)
{
    switch (aeOrientation)
    {
    case ORIENT_SURFACE_NORMAL:
        arOrientationVec = arSurfaceNormal;
        break;
    case ORIENT_PROJ_VECTOR:
        arOrientationVec = abBackface ? arProjectileMovement : -arProjectileMovement;
        break;
    case ORIENT_PROJ_REFLECT:
        if (abBackface)
        {
            arOrientationVec = arProjectileMovement;
        }
        else
        {
            NiPoint3A kSurfaceNormal = arSurfaceNormal;
            kSurfaceNormal.Unitize();
            arOrientationVec = arProjectileMovement - kSurfaceNormal * (arProjectileMovement.Dot(kSurfaceNormal) * 2.0f);
        }
        break;
    default:
        arOrientationVec = arSurfaceNormal;
        break;
    }
    arOrientationVec.Unitize();
}
}   // namespace f4m_1404ac180

// @f4 0x1404ac2d0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSHazard_DEFINED")
namespace f4m_1404ac2d0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSHazard_DEFINED
#define F4_FORM_REFERENCE_BGSHazard_DEFINED
class BGSHazard : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1404ac2d0(FormReference<BGSHazard>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSHazard*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1404ac2d0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSHazard_DEFINED")

// @f4 0x1404ac350
namespace f4m_1404ac350 {
class TESForm;
class BGSImpactData;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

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
ConcreteFormFactory<BGSImpactData, 103>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(103, this);
}
}   // namespace f4m_1404ac350

// @f4 0x1404ac3c0
namespace f4m_1404ac3c0 {
class TESForm;
class BGSImpactData;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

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
ConcreteFormFactory<BGSImpactData, 103>::~ConcreteFormFactory()
{
    FUN_140151c30(103);
    FUN_140151af0(this);
}
}   // namespace f4m_1404ac3c0

// @f4 0x1404ac420
namespace f4m_1404ac420 {
// src: RTTI
class BGSHazard : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSHazard.
BGSHazard* FUN_1404ac420(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSHazard*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1404ac420

// @f4 0x1404ac460
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404ac460 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSImpactData;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSImpactData, 103>* FUN_1404ac460(ConcreteFormFactory<BGSImpactData, 103>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSImpactData, 103>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404ac460
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404ac4d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404ac4d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSImpactData;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSImpactData, 103>* FUN_1404ac4d0(ConcreteFormFactory<BGSImpactData, 103>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSImpactData, 103>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404ac4d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404ac540
namespace f4m_1404ac540 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

void FUN_1404c4910(void* member);

// The form base of BGSImpactData; its destructor runs out of line.  src: RTTI
class TESForm {
public:
    virtual void Unk00();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// The model base of BGSImpactData; its destructor runs out of line.  src: RTTI
class TESModel {
public:
    virtual void Unk00();
};

class BGSImpactData;
void FUN_14015fd60(TESModel* model);
void FUN_140152030(BGSImpactData* form);

// Impact data: what a hit on a material looks and sounds like.  src: RTTI
class BGSImpactData : public TESForm, public TESModel {
public:
    ~BGSImpactData() {
        FUN_1404c4910(reinterpret_cast<char*>(this) + 0x98);
        FUN_14015fd60(this);
        FUN_140152030(this);
    }
    virtual void Unk00();
};

// Deleting destructor: destroys the impact data, then frees it when bit 0 of flags is set.
BGSImpactData* FUN_1404ac540(BGSImpactData* data, uint32_t flags) {
    data->~BGSImpactData();
    if (flags & 1) {
        GetMemoryManager().Deallocate(data, false);
    }
    return data;
}
}   // namespace f4m_1404ac540

// @f4 0x1404ac5e0
namespace f4m_1404ac5e0 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void* FUN_141b0efd0(Cache* cache, int size, int a3, int a4);
void FUN_1404ab8c0(void* entry);

// Allocates a 0xC0-byte cache entry and hands it to the initializer.
void FUN_1404ac5e0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* entry = FUN_141b0efd0(&DAT_1438cc980, 0xc0, 0, 0);
    if (entry)
        FUN_1404ab8c0(entry);
}
}   // namespace f4m_1404ac5e0

// @f4 0x1404ac640
namespace f4m_1404ac640 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSImpactData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSImpactDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x67);
}
}   // namespace f4m_1404ac640

// @f4 0x1404ac650
namespace f4m_1404ac650 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404ac650(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404ac650

// @f4 0x1404ac660
namespace f4m_1404ac660 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSImpactData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSImpactDataFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404ac660

// @f4 0x1404ac670
namespace f4m_1404ac670 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404ac670(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404ac670

// @f4 0x1404ac680
namespace f4m_1404ac680 {
class ImpactDataFormFactory
{
public:
    unsigned int FUN_1404ac680() const;
};

// The factory's registered object type for BGSImpactData.
unsigned int ImpactDataFormFactory::FUN_1404ac680() const
{
    return 44;
}
}   // namespace f4m_1404ac680

// @f4 0x1404ac690
namespace f4m_1404ac690 {
struct Record_1404ac690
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
    unsigned char unk1a;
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
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    bool flag : 1;
};
bool FUN_1404ac690(const Record_1404ac690* record)
{
    return record->flag;
}
}   // namespace f4m_1404ac690

// @f4 0x1404ac6a0
namespace f4m_1404ac6a0 {
struct UnkObject {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void FUN_1404ac6a0(UnkObject* self, void* value) {
    self->unk68 = value;
}
}   // namespace f4m_1404ac6a0

// @f4 0x1404ac6b0
namespace f4m_1404ac6b0 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void FUN_1404ac6b0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1404ac6b0

// @f4 0x1404ac6c0
namespace f4m_1404ac6c0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void FUN_1404ac6c0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1404ac6c0

// @f4 0x1404ac6d0
namespace f4m_1404ac6d0 {
struct UnkObject {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void FUN_1404ac6d0(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_1404ac6d0

// @f4 0x1404ac6e0
namespace f4m_1404ac6e0 {
struct UnkObject {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void FUN_1404ac6e0(UnkObject* self, void* value) {
    self->unk78 = value;
}
}   // namespace f4m_1404ac6e0

// @f4 0x1404ac6f0
namespace f4m_1404ac6f0 {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void FUN_1404ac6f0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1404ac6f0

// @f4 0x1404ac700
namespace f4m_1404ac700 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1404ac700(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1404ac700

// @f4 0x1404ac710
namespace f4m_1404ac710 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404ac710(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404ac710

// @f4 0x1404ac760
namespace f4m_1404ac760 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404ac760(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404ac760

// @f4 0x1404ac7b0
namespace f4m_1404ac7b0 {
extern void* DAT_142c8f808;
extern void* DAT_142c8fa68;
extern unsigned char DAT_1436ef0d8;
void FUN_140151e30(void* form);
void FUN_140152130(void* form);

// Material-to-impact hash map (scatter table) embedded at +0x28.
struct ImpactMap {
    void Init() { capacity = 0; free = 0; good = 0; sentinel = &DAT_1436ef0d8; entries = 0; }
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    uint64_t unk20;
    void* entries;
};

// src: RTTI BGSImpactDataSet (TESForm at +0, BGSPreloadable at +0x20)
struct BGSImpactDataSet {
    void* vtblForm;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    void* vtblPreloadable;
    ImpactMap impactMap;
};

BGSImpactDataSet* FUN_1404ac7b0(BGSImpactDataSet* self)
{
    FUN_140151e30(self);
    self->vtblForm = &DAT_142c8f808;
    self->vtblPreloadable = &DAT_142c8fa68;
    self->impactMap.Init();
    self->formType = 0x68;
    FUN_140152130(self);
    return self;
}
}   // namespace f4m_1404ac7b0

// @f4 0x1404ac810
namespace f4m_1404ac810 {
struct TESFileArray;
struct BGSImpactData;
struct BGSMaterialType;

struct TESForm {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct BGSPreloadable {
    const void* dispatch;
};

struct ImpactMapEntry {
    const BGSMaterialType* material;
    BGSImpactData* impact;
    ImpactMapEntry* next;
};

struct ImpactTableState {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ImpactMapEntry* sentinel;
    uint64_t allocatorReserved;
    ImpactMapEntry* entries;
};

struct ImpactMap {
    uint64_t reserved;
    ImpactTableState table;
};

struct BGSImpactDataSet : TESForm, BGSPreloadable {
    ImpactMap impactMap;
};

extern const void* const DAT_142c8f808[];
extern const void* const DAT_142c8fa68[];
extern const void* const DAT_142c4bf38[];
void FUN_1404ae9c0(ImpactTableState* table);
void FUN_140152030(TESForm* form);

// RTTI: BGSImpactDataSet and BaseFormComponent.
extern "C" void FUN_1404ac810(BGSImpactDataSet* data)
{
    data->TESForm::dispatch = DAT_142c8f808;
    data->BGSPreloadable::dispatch = DAT_142c8fa68;
    FUN_1404ae9c0(&data->impactMap.table);
    data->BGSPreloadable::dispatch = DAT_142c4bf38;
    FUN_140152030(data);
}
}   // namespace f4m_1404ac810

// @f4 0x1404aca30
namespace f4m_1404aca30 {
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
    CHUNK_PNAM = 0x4D414E50,
};

// The header of the record being read.  src: modding community (TES4 record header)
struct FORM
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControl2;
};

// A file-ID hash map of TESFile (0x30 bytes); this function does not use it.
struct FileMap
{
    uint64_t m_header;      // 00
    uint32_t m_unused;      // 08
    uint32_t m_size;        // 0c
    uint32_t m_free;        // 10
    uint32_t m_lastFree;    // 14
    void* m_end;            // 18
    uint64_t m_allocator;   // 20
    void* m_entries;        // 28
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    int m_lastError;                    // 000
    TESFile* pThreadSafeParent;         // 008
    FileMap ThreadSafeFileMap;          // 010
    void* spPageCache;                  // 040
    void* m_pLockedFile;                // 048
    void* m_pFile;                      // 050
    void* pFormUserDataBitArray;        // 058
    void* pFormVersionBitArray;         // 060
    void* pFormIDBitArray;              // 068
    char m_Filename[260];               // 070
    char m_Path[260];                   // 174
    char* m_pBuffer;                    // 278
    uint32_t m_uiBufferAllocSize;       // 280
    uint32_t m_firstCellOffset;         // 284
    uint32_t m_currCellOffset;          // 288
    void* m_pCurrCell;                  // 290
    uint32_t m_currRefOffset;           // 298
    FORM m_currentform;                 // 29c
    uint32_t m_currentchunkID;          // 2b4
    uint32_t m_chunkSize;               // 2b8 (m_actualChunkSize)
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    void* SourceFiles;          // 08
    uint32_t iFormFlags;        // 10
    uint32_t m_formID;          // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t m_formType;         // 1a
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class BGSMaterialType : public TESForm
{
};

class BGSImpactData : public TESForm
{
};

class BGSPreloadable
{
public:
    virtual ~BGSPreloadable();
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);   // CRC32 of a 64-bit key

inline uint32_t CalcHash(const BGSMaterialType* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, (uint64_t)key, 0);
    return hash;
}

// stand-in: BSTHashMap<const BGSMaterialType*, BGSImpactData*>  src: modding community (BGSImpactDataSet::impactMap)
class ImpactDataMap
{
public:
    // One slot of the table: the key, the value and the next entry of its chain.
    struct Entry
    {
        BGSMaterialType* m_key;
        BGSImpactData* m_value;
        Entry* m_next;
    };

    Entry* FUN_1404af700(Entry* entries);       // takes a free entry, or 0 when the table is full
    void FUN_1404afae0();                       // grows the table

    // Stores the pair; false when the table has no free entry left.
    bool FUN_1404ae0d0(Entry* entries, uint32_t hash, BGSMaterialType* const& key, BGSImpactData* const& value, bool& replaced)
    {
        if (!entries)
            return false;
        Entry* entry = &entries[hash & (m_size - 1)];
        if (!entry->m_next) {
            entry->m_key = key;
            entry->m_next = m_end;
            entry->m_value = value;
            --m_free;
            return true;
        }
        for (Entry* it = entry; it != m_end; it = it->m_next) {
            if (it->m_key == key) {
                it->m_value = value;
                return true;
            }
        }
        Entry* freeEntry = FUN_1404af700(entries);
        if (!freeEntry)
            return false;
        Entry* home = &entries[CalcHash(entry->m_key) & (m_size - 1)];
        if (home == entry) {
            freeEntry->m_key = key;
            freeEntry->m_next = entry->m_next;
            freeEntry->m_value = value;
            entry->m_next = freeEntry;
        } else {
            while (home->m_next != entry)
                home = home->m_next;
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            home->m_next = freeEntry;
            entry->m_key = key;
            entry->m_next = m_end;
            entry->m_value = value;
        }
        return true;
    }

    __forceinline void Insert(BGSMaterialType* const& key, BGSImpactData* const& value)
    {
        const uint32_t hash = CalcHash(key);
        bool replaced;
        while (!FUN_1404ae0d0(m_entries, hash, key, value, replaced))
            FUN_1404afae0();
    }

    uint32_t m_unused;  // 00
    uint32_t m_size;    // 04
    uint32_t m_free;    // 08
    uint32_t m_lastFree;// 0c
    Entry* m_end;       // 10
    uint64_t m_allocator; // 18
    Entry* m_entries;   // 20
};

class BGSImpactDataSet : public TESForm, public BGSPreloadable
{
public:
    bool Load(TESFile* file);

    uint64_t m_impactMapHeader; // 28
    ImpactDataMap m_impactMap;  // 30
};

// One PNAM entry: a material and the impact used on it.  src: reasoned name
struct ImpactDataPair
{
    uint32_t m_material;
    uint32_t m_impact;
};

// src: PC_PDB_2019 0x1404aca30
bool BGSImpactDataSet::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    if (file->FUN_1401312a0() != 0x68) {
        outer.Restore();
        return false;
    }
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_PNAM: {
            ImpactDataPair pair;
            file->FUN_1401317f0(&pair, sizeof(pair));
            BGSMaterialType* material = 0;
            BGSImpactData* impact = 0;
            AddCompileIndex(pair.m_material, file);
            TESForm* form = FUN_140152c90(pair.m_material);
            if (form)
                material = form->m_formType == 0x66 ? (BGSMaterialType*)form : 0;
            AddCompileIndex(pair.m_impact, file);
            form = FUN_140152c90(pair.m_impact);
            if (form)
                impact = form->m_formType == 0x67 ? (BGSImpactData*)form : 0;
            if (material && impact)
                m_impactMap.Insert(material, impact);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    outer.Restore();
    return true;
}
}   // namespace f4m_1404aca30

// @f4 0x1404acd20
namespace f4m_1404acd20 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
    private:
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    __forceinline void ForEach(F arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class BGSMaterialType;

// src: reasoned (the data handler: the material types at 0x9f8)
class TESDataHandler
{
public:
    char cData[0x9f8];
    BSTArray<BGSMaterialType*> kMaterialTypes;   // 0x9f8
};

extern TESDataHandler* DAT_1458cf080;   // the data handler

void SetDwordBitAt10Mask8(unsigned int* apFlags, bool abSet) throw();   // marks the form initialized

// The impacts of a set by material type.
class ImpactMap
{
};

// src: PC_PDB_2019 (BGSImpactDataSet: its impacts at 0x28)
class BGSImpactDataSet : public TESForm
{
public:
    virtual void InitItemImpl();

    enum
    {
        kInitialized = 8,
    };

    char cData20[0x28 - 0x20];
    ImpactMap kImpacts;   // 0x28
};

// Visits the material types for an impact set.
struct ImpactMaterialVisitor
{
    __forceinline BSContainer::ForEachResult operator()(BGSMaterialType* apMaterial) { return FUN_1404aec70(apMaterial); }

    BSContainer::ForEachResult FUN_1404aec70(BGSMaterialType* apMaterial) throw();   // checks the set's impact for one material

    ImpactMap* pImpacts;
};

// Checks the set's impacts against every material type once.
// src: PC_PDB_2019 0x1404acd20
void BGSImpactDataSet::InitItemImpl()
{
    ScopedMemoryContext kContext(0x62);
    const bool bInitialized = (iFormFlags >> 3) & 1;   // kInitialized
    if (bInitialized)
        return;
    TESDataHandler* pDataHandler = DAT_1458cf080;
    ImpactMaterialVisitor kVisitor = { &kImpacts };
    pDataHandler->kMaterialTypes.ForEach(kVisitor);
    SetDwordBitAt10Mask8(reinterpret_cast<unsigned int*>(this), true);
}
}   // namespace f4m_1404acd20

// @f4 0x1404acde0
namespace f4m_1404acde0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1404acde0 { uint64_t key; void* value; Entry_1404acde0* next; };

struct Table_1404acde0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1404acde0* sentinel;
    uint8_t pad18[0x8];
    Entry_1404acde0* entries;

    __forceinline Entry_1404acde0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1404acde0* result = 0;
        if (entries) {
            Entry_1404acde0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1404acde0 {
    uint8_t pad0[0x30];
    Table_1404acde0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1404acde0(Owner_1404acde0* table, uint64_t key)
{
    void* value = 0;
    Entry_1404acde0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1404acde0

// @f4 0x1404ace70
namespace f4m_1404ace70 {
extern "C" {
    void* FUN_1404b3580(int32_t param_ecx, int32_t param_edx);
    void FUN_1404acde0(void* param_rcx, void* param_rdx);
}

void FUN_1404ace70(void* param_rcx, int32_t param_edx) {
    void* result = FUN_1404b3580(param_edx, param_edx);
    FUN_1404acde0(param_rcx, result);
}
}   // namespace f4m_1404ace70

// @f4 0x1404acea0
namespace f4m_1404acea0 {
// src: PC_PDB_2019 0x1404acea0

class TESModel
{
public:
	virtual void VFunc00();
	virtual void VFunc01();
	virtual void VFunc02();
	virtual void VFunc03();
	virtual void VFunc04();
	virtual void VFunc05();
	virtual void VFunc06();
	virtual const char* GetModel();   // 38

	BSFixedString cModel;             // 08
};

class BGSImpactData
{
public:
	unsigned char pad00[0x20];
	TESModel Model;                   // 20
};

class BGSDebris
{
public:
	static void TestHavokLayer(const char* apModel);
};

struct ImpactEntry
{
	void* pMaterial;                  // 00
	BGSImpactData* pImpactData;       // 08
	ImpactEntry* pNext;               // 10
};

struct ImpactTable
{
	unsigned long long uiPad00;
	unsigned int uiFree;              // 08
	unsigned int uiCapacity;          // 0C
	unsigned long long uiPad10;
	ImpactEntry* pSentinel;           // 18
	unsigned long long uiPad20;
	ImpactEntry* pEntries;            // 28

	struct Iterator
	{
		ImpactEntry* pCurrent;
		ImpactEntry* pEnd;
		Iterator() : pCurrent(0), pEnd(0) {}
		void Start(ImpactEntry* apFirst, ImpactEntry* apLast)
		{
			pCurrent = apFirst;
			pEnd = apLast;
			bool bFound = false;
			while (!bFound && pCurrent < pEnd)
			{
				if (pCurrent->pNext)
					bFound = true;
				else
					++pCurrent;
			}
		}
		void Advance()
		{
			do
				++pCurrent;
			while (pCurrent < pEnd && !pCurrent->pNext);
		}
	};
};

class BGSImpactDataSet
{
public:
	unsigned char pad00[0x28];
	ImpactTable ImpactMap;            // 28

	void FUN_1404acea0();
};

void BGSImpactDataSet::FUN_1404acea0()
{
	ImpactTable::Iterator it;
	if (ImpactMap.pEntries)
		it.Start(ImpactMap.pEntries, ImpactMap.pEntries + ImpactMap.uiCapacity);
	ImpactEntry* pStop = ImpactMap.pEntries ? ImpactMap.pEntries + ImpactMap.uiCapacity : 0;
	while (it.pCurrent != pStop)
	{
		BGSImpactData* pData = 0;
		if (it.pCurrent)
			pData = it.pCurrent->pImpactData;
		it.Advance();
		if (pData && pData->Model.cModel.QLength())
			BGSDebris::TestHavokLayer(pData->Model.GetModel());
	}
}
}   // namespace f4m_1404acea0
