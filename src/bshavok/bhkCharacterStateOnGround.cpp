// Functions of bshavok/bhkCharacterStateOnGround in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x141e15860  bshavok/bhkCharacterStateOnGround.cpp:21
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned char u10;
};
extern void* bhkCharacterStateOnGround_vftable[];

Object* bhkCharacterStateOnGround_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 1;
	apThis->pVtable = bhkCharacterStateOnGround_vftable;
	return apThis;
}

// @f4 0x141e15880  bshavok/bhkCharacterStateOnGround.cpp:25
class bhkCharacterStateOnGround;

int bhkCharacterStateOnGround_getType(const bhkCharacterStateOnGround*)
{
    return 0;
}

// @f4 0x141e160c0
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateOnGround; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateOnGround(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}

// @f4 0x142b14800  bshavok/bhkCharacterStateOnGround.cpp:32
namespace ns_init_bUseUnsupportedCastS {
extern __declspec(thread) uint32_t etMemContextS;

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* SettingT_INISettingCollection_pCollection;
extern char bUseUnsupportedCastS[];
void SettingT_INISettingCollection_InitCollection();
void atexit_bUseUnsupportedCastS();
int atexit_atonexit(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
void RegisterStaticEntry()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(bUseUnsupportedCastS);
    etMemContextS = savedContext;
    atexit_atonexit(atexit_bUseUnsupportedCastS);
}
}   // namespace ns_init_bUseUnsupportedCastS

// @f4 0x142b14860  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_bhkCharacterStateOnGround;
extern float fBS2HkScaleSC_bhkCharacterStateOnGround;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateOnGround()
{
    fBS2HkScaleSC_bhkCharacterStateOnGround = 1.0f / fHk2BSScaleSC_bhkCharacterStateOnGround;
}

// @f4 0x142b14960  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_bhkCharacterStateOnGround;
extern float vBS2HkScaleSC_bhkCharacterStateOnGround; // three consecutive floats (a vector)
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterStateOnGround;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterStateOnGround;

// Start-up initialiser: fills a three-component vector with one value.
void init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateOnGround()
{
    float value = fBS2HkScaleSC_bhkCharacterStateOnGround;
    vBS2HkScaleSC_bhkCharacterStateOnGround = value;
    vBS2HkScaleSC_m128_f32_1_bhkCharacterStateOnGround = value;
    vBS2HkScaleSC_m128_f32_2_bhkCharacterStateOnGround = value;
}

// @f4 0x142c00960


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseUnsupportedCastS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseUnsupportedCast:HAVOK" (the key of the setting at bUseUnsupportedCastS)
void DestroyINISetting_bUseUnsupportedCast_HAVOK()
{
	bUseUnsupportedCastS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseUnsupportedCastS));
	Setting_dtor(&bUseUnsupportedCastS);
}

// @f4 0x142c009a0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fUnsupportCastLengthS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fUnsupportCastLength:HAVOK" (the key of the setting at fUnsupportCastLengthS)
void DestroyINISetting_fUnsupportCastLength_HAVOK()
{
	fUnsupportCastLengthS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fUnsupportCastLengthS));
	Setting_dtor(&fUnsupportCastLengthS);
}

// @f4 0x142c009e0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fUnsupportedGravMultS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fUnsupportedGravMult:HAVOK" (the key of the setting at fUnsupportedGravMultS)
void DestroyINISetting_fUnsupportedGravMult_HAVOK()
{
	fUnsupportedGravMultS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fUnsupportedGravMultS));
	Setting_dtor(&fUnsupportedGravMultS);
}
