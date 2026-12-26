// src/f4staging/f4blk_1402f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1402fa050
namespace f4m_1402fa050 {
struct BSResource_ID;

struct BaseFormComponent {
    void *__vftable;
};

struct TESModel {
    void *__vftable;
    BSFixedString cModel;           // +0x08
    BSResource_ID *pTexturesA;       // +0x10
    BSResource_ID *pMaterialsA;      // +0x18
    unsigned int *pAddonsA;          // +0x20
    unsigned __int8 uiNumTextures;   // +0x28
    unsigned __int8 uiNumTexturesSRGB;
    unsigned __int8 uiNumAddons;
    unsigned __int8 NumMaterials;
    unsigned __int8 cFlags;          // +0x2C
};

typedef void (__fastcall *InitializeDataComponentFunc)(TESModel *);

struct TESModel_vtable {
    void *reserved1;
    void *reserved2;
    InitializeDataComponentFunc InitializeDataComponent;
};

struct BGSProjectileData {
    unsigned int iFlags;             // +0x00
    float fGravity;                  // +0x04
    float fSpeed;                    // +0x08
    float fRange;                    // +0x0C
    void *pLight;                    // +0x10
    void *pMuzzleFlashLight;         // +0x18
    float fExplosionProximity;       // +0x20
    float fExplosionTimer;           // +0x24
    void *pExplosionType;            // +0x28
    void *pActiveSoundLoop;          // +0x30
    float fMuzzleFlashDuration;      // +0x38
    float fFadeOutTime;              // +0x3C
    float fForce;                    // +0x40
    void *pCountdownSound;           // +0x48
    void *pDeactivateSound;          // +0x50
    void *pDefaultWeaponSource;      // +0x58
    float fConeSpread;               // +0x60
    float fCollisionRadius;          // +0x64
    float fLifetime;                 // +0x68
    float fRelaunchInterval;         // +0x6C
    void *pDecalData;                // +0x70
    void *pCollisionLayer;           // +0x78
    void *pVATSProjectile;           // +0x80
    unsigned __int8 ucTracerFrequency; // +0x88
};

enum SOUND_LEVEL : int {
    SOUND_LEVEL_NORMAL = 1,
};

class BGSProjectile {
public:
    char _pad[0xC0];                 // base classes
    BGSProjectileData Data;          // +0xC0
    TESModel MuzzleFlashModel;       // +0x150
    SOUND_LEVEL eSoundLevel;         // +0x180
};

extern "C" float DAT_1436e2448;

void __fastcall FUN_1402fa050(BGSProjectile *aThis)  // src: PC_PDB_2019 0x1402fa050
{
    *(uint64_t *)&aThis->Data.iFlags = 0x10000;
    aThis->Data.fSpeed = 1000.0f;
    aThis->Data.fRange = 4000.0f;
    *(uint64_t *)&aThis->Data.fCollisionRadius = 0x41200000;
    *(uint64_t *)&aThis->Data.fExplosionProximity = 0;
    aThis->Data.pLight = nullptr;
    aThis->Data.pMuzzleFlashLight = nullptr;
    aThis->Data.pExplosionType = nullptr;
    aThis->Data.pActiveSoundLoop = nullptr;
    *(uint64_t *)&aThis->Data.fMuzzleFlashDuration = 0;
    aThis->Data.fForce = 0.0f;
    aThis->Data.pCountdownSound = nullptr;
    aThis->Data.pDeactivateSound = nullptr;
    aThis->Data.pDefaultWeaponSource = nullptr;
    aThis->Data.fConeSpread = 0.0f;
    TESModel *p_MuzzleFlashModel = &aThis->MuzzleFlashModel;
    float relaunchInterval = DAT_1436e2448;
    *(void **)((char *)p_MuzzleFlashModel - 0x20) = nullptr;
    *(void **)((char *)p_MuzzleFlashModel - 0x18) = nullptr;
    *(float *)((char *)p_MuzzleFlashModel - 0x24) = relaunchInterval;
    *(void **)((char *)p_MuzzleFlashModel - 0x10) = nullptr;
    *(unsigned __int8 *)((char *)p_MuzzleFlashModel - 8) = 0;
    ((TESModel_vtable *)p_MuzzleFlashModel->__vftable)->InitializeDataComponent(p_MuzzleFlashModel);
    aThis->eSoundLevel = SOUND_LEVEL_NORMAL;
}
}   // namespace f4m_1402fa050

// @f4 0x1402fa110
namespace f4m_1402fa110 {
// src: RTTI (BGSProjectile). Loads a projectile record from the plugin file:
// reads every chunk and converts the old DATA layout.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

struct ChunkStream
{
    char*    data;               // +0x00
    uint32_t size;               // +0x08
    uint32_t pad0c;
    char*    cursor;             // +0x10
    uint16_t version;            // +0x18
};

// Old (version < 0x2f) DATA layout.
struct ProjectileDataOld
{
    uint32_t flags;
    float    f04;
    float    f08;
    float    f0c;
    uint64_t q10;
    uint64_t q18;
    float    rate;               // +0x20
    float    f24;
    float    f28;
    uint64_t q30;
    uint64_t q38;
    float    f40;
    float    f44;
    float    f48;
    uint64_t q50;
    uint64_t q58;
    uint64_t q60;
    float    f68;
    float    f6c;
    float    f70;
    float    f74;
    uint64_t q78;
    uint64_t q80;
};

struct ProjectileData
{
    uint32_t flags;              // +0x00
    float    f04;
    float    f08;
    float    f0c;
    uint64_t q10;
    uint64_t q18;
    float    f20;
    float    f24;
    uint64_t q28;
    uint64_t q30;
    float    f38;
    float    f3c;
    float    f40;
    uint64_t q48;
    uint64_t q50;
    uint64_t q58;
    float    f60;
    float    f64;
    float    f68;
    float    f6c;
    uint64_t q70;
    uint64_t q78;
    uint64_t q80;
    uint8_t  count;              // +0x88
};

class ProjectileModel
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void SetModel(const char* path);
};

class BGSProjectile
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void InitDefaults(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    bool FUN_1402fa110(TESFile* file);

    uint64_t unk08[12];
    uint8_t  fullName[0x10];     // +0x68
    uint8_t  model[0x38];        // +0x78
    uint8_t  destructible[0x10]; // +0xb0
    ProjectileData data;         // +0xc0
    ProjectileModel muzzleFlash; // +0x150
    uint64_t unk158[5];
    uint32_t soundLevel;         // +0x180
};

uint8_t FUN_1401312a0(TESFile* file);
void    FUN_140154520(BGSProjectile* form, TESFile* file);
void    FUN_140153d70(BGSProjectile* form, uint32_t value);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_140131a50(TESFile* file, char* buffer);
void    FUN_1401523a0(BGSProjectile* form, TESFile* file, void* buffer, uint32_t size);
void    FUN_140154230(BGSProjectile* form, TESFile* file);
void    FUN_1401544d0(BGSProjectile* form, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint64_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140159870(void* fullName, TESFile* file);
void    FUN_1401600f0(void* model, TESFile* file);
void    FUN_1401601e0(ProjectileModel* model, TESFile* file);
void    FUN_140139650(void* destructible, TESFile* file);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_141b47f50(ChunkStream* stream);
void    FUN_141b47fb0(ChunkStream* stream);
void    FUN_1402f9850(ProjectileData* data, ChunkStream* stream);

bool BGSProjectile::FUN_1402fa110(TESFile* file)
{
    if (FUN_1401312a0(file) != 0x33)
        return false;
    InitDefaults();
    FUN_140154520(this, file);
    FUN_140153d70(this, 0);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        {
            switch (chunk) {
            case 'ATAD':
                if (file->version < 0x2f) {
                    ProjectileDataOld old;
                    FUN_1401523a0(this, file, &old, 0x88);
                    data.flags = old.flags;
                    data.f04 = old.f04;
                    data.f08 = old.f08;
                    data.f0c = old.f0c;
                    data.q10 = old.q10;
                    data.q18 = old.q18;
                    data.f20 = old.f24;
                    data.f24 = old.f28;
                    data.q28 = old.q30;
                    data.q30 = old.q38;
                    data.f38 = old.f40;
                    data.f3c = old.f44;
                    data.f40 = old.f48;
                    data.q48 = old.q50;
                    data.q50 = old.q58;
                    data.q58 = old.q60;
                    data.f60 = old.f68;
                    data.f64 = old.f6c;
                    data.f68 = old.f70;
                    data.f6c = old.f74;
                    data.q70 = old.q78;
                    data.q78 = old.q80;
                    data.count = old.rate > 0.0f ? (uint8_t)(1.0f / old.rate) : 0;
                } else if (file->version < 0x3e) {
                    FUN_1401523a0(this, file, &data, 0x90);
                } else {
                    FUN_1401523a0(this, file, 0, 0);
                }
                break;
            case '2MAN':
                if (file->chunkSize)
                    FUN_1401601e0(&muzzleFlash, file);
                break;
            case '1MAN':
                {
                    uint32_t size = file->chunkSize;
                    if (size) {
                        ScrapBuffer buffer;
                        FUN_141b0ecc0(&buffer, size, 8);
                        char* text = buffer.data;
                        FUN_140131a50(file, text);
                        muzzleFlash.SetModel(text);
                        FUN_141b0ed40(&buffer);
                    }
                }
                break;
            case 'DAMV':
                FUN_140154230(this, file);
                break;
            case 'DIDE':
                {
                    ContextSave context(0x62);
                    ScrapBuffer buffer;
                    FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                    char* text = buffer.data;
                    FUN_1401317f0(file, text, file->chunkSize);
                    SetFormEditorID(text);
                    FUN_141b0ed40(&buffer);
                    context.Restore();
                }
                break;
            case 'DNBO':
                LoadBounds(file);
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        FUN_140051400(objectTemplate, file);
                }
                break;
            case 'MANV':
                {
                    uint32_t value;
                    FUN_1401317f0(file, &value, 4);
                    soundLevel = value > 5 ? 1 : value;
                }
                break;
            case 'MAND':
                {
                    ChunkStream stream;
                    stream.size = file->chunkSize;
                    FUN_141b47f50(&stream);
                    stream.cursor = stream.data;
                    stream.version = file->version;
                    if (FUN_1401317f0(file, stream.data, stream.size))
                        FUN_1402f9850(&data, &stream);
                    FUN_141b47fb0(&stream);
                }
                break;
            case 'LLUF':
                FUN_140159870(fullName, file);
                break;
            case 'NRTP':
                LoadPattern(file);
                break;
            case 'TSED':
            case 'DTSD':
            case 'CMAD':
                FUN_140139650(destructible, file);
                break;
            case 'LDOM':
            case 'TDOM':
                FUN_1401600f0(model, file);
                break;
            case 'PCTS':
                FUN_1401544d0(this, file);
                break;
            }
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_1402fa110

// @f4 0x1402fa6c0
namespace f4m_1402fa6c0 {
class TESFile;
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((formFlags >> 3) & 1) != 0; }
};
class TESObjectLIGH : public TESForm {};
class BGSExplosion : public TESForm {};
class TESObjectWEAP : public TESForm {};
class BGSTextureSet : public TESForm {};
class BGSCollisionLayer : public TESForm {};
class BGSSoundDescriptorForm;
extern TESFile *FUN_140153690(TESForm *, int);
extern void FUN_1401549f0(unsigned &, TESFile *);
extern TESForm *FUN_140152c90(unsigned);
extern BGSSoundDescriptorForm *FUN_14082f6b0(unsigned);
extern void FUN_140153d70(TESForm *, bool);

class BGSProjectile;
struct BGSProjectileData {
  unsigned flags;
  float gravity, speed, range;
  TESObjectLIGH *light, *muzzleFlashLight;
  float explosionProximity, explosionTimer;
  BGSExplosion *explosionType;
  BGSSoundDescriptorForm *activeSoundLoop;
  float muzzleFlashDuration, fadeOutTime, force;
  BGSSoundDescriptorForm *countdownSound, *deactivateSound;
  TESObjectWEAP *defaultWeaponSource;
  float coneSpread, collisionRadius, lifetime, relaunchInterval;
  BGSTextureSet *decalData;
  BGSCollisionLayer *collisionLayer;
  BGSProjectile *vatsProjectile;
  bool hasExplosion() const { return ((flags >> 1) & 1) != 0; }
};
template<class T> inline T *lookupForm(unsigned id) {
  return dynamic_cast<T *>(FUN_140152c90(id));
}
template<> inline BGSSoundDescriptorForm *lookupForm(unsigned id) {
  return FUN_14082f6b0(id);
}
template<class T> inline void linkForm(T *&field, TESForm *owner) {
  unsigned id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(field));
  if (id) {
    FUN_1401549f0(id, FUN_140153690(owner, -1));
    field = lookupForm<T>(id);
  }
}
class BGSProjectile : public TESForm {
public:
  char boundObjectAndComponents[0xa0];
  BGSProjectileData data;
  void InitItemImpl();
};
// src: RTTI and public projectile property layout
void BGSProjectile::InitItemImpl() {
  if (!initialized()) {
    linkForm(data.light, this);
    linkForm(data.muzzleFlashLight, this);
    linkForm(data.explosionType, this);
    linkForm(data.activeSoundLoop, this);
    linkForm(data.countdownSound, this);
    linkForm(data.deactivateSound, this);
    linkForm(data.defaultWeaponSource, this);
    linkForm(data.decalData, this);
    linkForm(data.collisionLayer, this);
    linkForm(data.vatsProjectile, this);
    if (!data.hasExplosion())
      data.explosionType = 0;
    unsigned type = data.flags & 0x7f0000;
    if (type != 0x100000 && type != 0x20000 && type != 0x10000 && type != 0x400000)
      data.collisionRadius = 0;
    FUN_140153d70(this, true);
  }
}
}   // namespace f4m_1402fa6c0

// @f4 0x1402faa10
namespace f4m_1402faa10 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x150];
    Base m_base;
};

void FUN_1402faa10(Obj* self) { self->m_base.target(); }
}   // namespace f4m_1402faa10

// @f4 0x1402faa30
namespace f4m_1402faa30 {
struct Object;
struct Object2;
struct BGSProjectile;
struct TESObjectREFR;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(void*, Object*, unsigned char);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual Object6* vf6();
    int m8; // +0x8
    uint8_t padc[0xfc];
    int m108; // +0x108
};

struct BGSProjectile
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void* vf85(void*);
};

struct TESObjectREFR
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual unsigned char vf198(unsigned int);
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x1b0];
    void* m1c8; // +0x1c8
    uint8_t pad1d0[0x40];
    void* m210; // +0x210
};

struct Object5
{
    uint8_t pad0[0x360];
    int m360; // +0x360
};

struct Object6
{
    uint8_t pad0[0x108];
    __int64 m108; // +0x108
    uint8_t pad110[0x90];
    int m1a0; // +0x1a0
};


extern Object5* DAT_145a73360;
extern void* DAT_1458cf080;
extern void* DAT_1458d4bf0;
unsigned char FUN_14011b060(void*, int);
void* FUN_1401ca600(void*, void*, Object*);
void* FUN_140325920(void*, void*, void*, Object*, unsigned char);

void FUN_1402faa30(BGSProjectile* apThis, TESObjectREFR* apRequester, Object* arsp3d, unsigned char aDeepCopy)
{
    Object2* value;
    void* result;
    void* result2;
    unsigned char result3;
    unsigned char result4;
    void* result5;
    void* result6;
    Object6* result7;
    if (arsp3d->m0 != 0)
    {
        value = arsp3d->m0;
        arsp3d->m0 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            result = value->vf1(apRequester, arsp3d, aDeepCopy);
        }
    }
    if (apRequester != 0)
    {
        result2 = apThis->vf85(apRequester);
        if (result2 != 0)
        {
            result3 = FUN_14011b060(DAT_1458cf080, apRequester->m14);
            if (result3 != 0)
            {
                if ((((unsigned int)DAT_145a73360->m360 >> 1) & 1) == 0 && apRequester->m1c8 == 0)
                {
                    result4 = apRequester->vf198((unsigned int)DAT_145a73360->m360 >> 1);
                    if (result4 == 0)
                    {
                        result5 = FUN_1401ca600(DAT_1458d4bf0, result2, arsp3d);
                        if (arsp3d->m0 == 0)
                        {
                            goto L_c2;
                        }
                        apRequester->m210 = result2;
                    }
                }
            }
        }
        if (arsp3d->m0 != 0)
        {
            goto L_e0;
        }
        L_c2: ;
        result6 = FUN_140325920(apThis, apRequester, result2, arsp3d, aDeepCopy);
    }
    if (arsp3d->m0 != 0)
    {
        L_e0: ;
        if ((((uint8_t)(((unsigned __int64)arsp3d->m0->m108) >> 14) & 1)) != 0)
        {
            result7 = (Object6*)arsp3d->m0->vf6();
            if (result7 != 0)
            {
                result7->m108 |= 0x8000;
                result7->m1a0 = 0x3f800000;
            }
        }
    }
}
}   // namespace f4m_1402faa30

// @f4 0x1402fab60
namespace f4m_1402fab60 {
void FUN_1403235d0(void*, void*);
void FUN_140323630(void*, void*);

void FUN_1402fab60(void* apArg1, void* apArg2)
{
    FUN_140323630(apArg1, apArg2);
    if (apArg2 != 0)
    {
        FUN_1403235d0(apArg1, apArg2);
    }
}
}   // namespace f4m_1402fab60

// @f4 0x1402faba0
namespace f4m_1402faba0 {
extern void* DAT_1458e30d0;

void* FUN_1402faba0()
{
    return DAT_1458e30d0;
}
}   // namespace f4m_1402faba0

// @f4 0x1402fabb0
namespace f4m_1402fabb0 {
extern float DAT_1436e2448; // the default value

struct FUN_1402fabb0_Object
{
    uint8_t unk000[0x12c];
    float   value; // 0x12c
};

// Reasoned: the object's value, or the default without an object.
float FUN_1402fabb0(const FUN_1402fabb0_Object* object)
{
    if (object)
        return object->value;
    return DAT_1436e2448;
}
}   // namespace f4m_1402fabb0

// @f4 0x1402fabd0
namespace f4m_1402fabd0 {
struct FUN_1402fabd0_Data
{
    uint8_t  unk00[0x38];
    uint32_t value; // 0x38
};

// Reasoned: the value of the data at 0x138, or 6 without data.
struct FUN_1402fabd0_Object
{
    uint32_t FUN_1402fabd0() const;

    uint8_t             unk000[0x138];
    FUN_1402fabd0_Data* data; // 0x138
};

uint32_t FUN_1402fabd0_Object::FUN_1402fabd0() const
{
    if (data)
        return data->value;
    return 6;
}
}   // namespace f4m_1402fabd0

// @f4 0x1402fabf0
namespace f4m_1402fabf0 {
// FUN_1402fabf0: returns the constant 6.
// src: reasoned â€” immediate-return shape.
int FUN_1402fabf0(void* self) { return 6; }
}   // namespace f4m_1402fabf0

// @f4 0x1402fac00
namespace f4m_1402fac00 {
struct BGSProjectileData {
    enum { TypeMask = 0x7f0000, Missile = 1 << 16, Grenade = 2 << 16, Hitscan = 1 };
    uint32_t flags;
    uint32_t type() const { return flags & TypeMask; }
    bool hitscan() const { return (flags & Hitscan) != 0; }
    bool passesSmallTransparent() const { return (flags >> 9) & 1; }
};
class BGSProjectile {
    const BGSProjectileData& data() const {
        return *reinterpret_cast<const BGSProjectileData*>(reinterpret_cast<const char*>(this) + 0xc0);
    }
public:
    bool CollidesWithSmallTransparentLayer() const;
};

// src: PC_PDB_2019 0x1402fac00
bool BGSProjectile::CollidesWithSmallTransparentLayer() const {
    const BGSProjectileData& projectile = data();
    bool collides = true;
    if (projectile.type() != BGSProjectileData::Grenade && (projectile.type() != BGSProjectileData::Missile || projectile.hitscan() || projectile.passesSmallTransparent())) collides = false;
    return collides;
}
}   // namespace f4m_1402fac00

// @f4 0x1402fac40
namespace f4m_1402fac40 {
// Reasoned: sets or clears flag bits in the word at 0xc0.
struct FUN_1402fac40_Object
{
    void FUN_1402fac40(uint32_t mask, bool on);

    uint8_t  unk00[0xc0];
    uint32_t flags; // 0xc0
};

void FUN_1402fac40_Object::FUN_1402fac40(uint32_t mask, bool on)
{
    if (on)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1402fac40

// @f4 0x1402fac60
namespace f4m_1402fac60 {
struct Object_1402fac60
{
    uint8_t unk00[0xc0];   
    uint32_t flags;        
};

int FUN_1402fac60(Object_1402fac60* object)
{
    int value = object->flags & 0x7f0000;
    int result;

    switch (value)
    {
    case 0x10000:
        result = 0x42;
        break;
    case 0x20000:
        result = 0x44;
        break;
    case 0x40000:
        result = 0x45;
        break;
    case 0x80000:
        result = 0x46;
        break;
    case 0x100000:
        result = 0x47;
        break;
    case 0x200000:
        result = 0x48;
        break;
    case 0x400000:
        result = 0x43;
        break;
    default:
        result = 0;
        break;
    }

    return result;
}
}   // namespace f4m_1402fac60

// @f4 0x1402face0
namespace f4m_1402face0 {
unsigned char FUN_1402face0(unsigned int auiArg0)
{
	if ((unsigned int)auiArg0 != 0x10000)
	{
	if ((unsigned int)auiArg0 != 0x20000)
	{
	if ((unsigned int)auiArg0 != 0x100000)
	{
	if ((unsigned int)auiArg0 != 0x400000)
	{
	return 0;
	}
	}
	}
	}
	return 1;
}
}   // namespace f4m_1402face0

// @f4 0x1402fad10
namespace f4m_1402fad10 {
struct Object;

struct Object
{
	char pad00[0x180];
	unsigned int u180;
};

void FUN_14065cb60(unsigned int, float);

void FUN_1402fad10(Object* apThis)
{
	FUN_14065cb60(apThis->u180, 1.0f);
}
}   // namespace f4m_1402fad10
