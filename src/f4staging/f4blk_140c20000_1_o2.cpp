// src/f4staging/f4blk_140c20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140c211f0
namespace f4m_140c211f0 {
char* FUN_14204bd30();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c211f0(char* arg0, char* arg1)
{
    char* result1 = FUN_14204bd30();
    char* value2 = *reinterpret_cast<char**>(result1);
    char* value3 = *reinterpret_cast<char**>(arg1);
    bool value4 = value3 == value2;
    return value4;
}
}   // namespace f4m_140c211f0

// @f4 0x140c21220
namespace f4m_140c21220 {
extern void* DAT_145aa4388;

uint8_t FUN_1409cc980(void*);

bool FUN_140c21220()
{
    return FUN_1409cc980(DAT_145aa4388) == 0;
}
}   // namespace f4m_140c21220

// @f4 0x140c21240
namespace f4m_140c21240 {
struct NiAVObject { // src: PDB 1.10.155
    void* vtable; // +0x00
    char pad08[0x100]; // +0x08 to +0x108
    unsigned __int64 Flags; // +0x108

    bool IsFadeCandidate() const {
        unsigned __int64 flags = Flags;
        return ((flags >> 14) & 1) != 0;
    }
};

struct NiPointerNode { // src: PDB 1.10.155
    NiAVObject* m_pObject; // +0x00
};

struct PlayerCharacter { // src: PDB 1.10.155
    void* vtable; // +0x00
};

struct PowerArmorGeometry { // src: PDB 1.10.155
    char pad0[1];
};

struct EffectControl { // src: PDB 1.10.155
    char pad0[0x40];
    bool bDoScanlines; // +0x40
};

struct Renderer { // src: PDB 1.10.155
    char pad0[0x4E];
    bool bHideScreenWhenDisabled; // +0x4E
    char pad4F[5];
    bool bUseFullPremultAlpha; // +0x54
    char pad55[0x1A3];
    float fMenuDiffuseIntensityPA; // +0x1F8
    float fMenuEmitIntensityPA; // +0x1FC
    float fMenuDiffuseIntensityWA; // +0x200
    float fMenuEmitIntensityWA; // +0x204
};

struct Inventory3DManager { // src: PDB 1.10.155
    char pad0[0xC0];
    BSFixedString str3DRendererName; // +0xC0 (absolute 0x100)
};

class PipboyManager { // src: PC_PDB_2019 0x140c21240
    char pad0[0x40];
    Inventory3DManager _3DModelManager; // +0x40
protected:
    void EnablePipboyShader(); // src: PC_PDB_2019 0x140c21240
};

extern "C" {
extern float DAT_143784898;
extern float DAT_1437848b0;
extern float DAT_1437848c8;
extern float DAT_1437848e0;
extern float DAT_146721be0;
extern PowerArmorGeometry* DAT_145a601b0; // PowerArmorGeometry singleton instance
extern BSFixedString DAT_145a69588; // standardScreenGeomName
extern PlayerCharacter* DAT_145aa4388; // player reference handle

bool FUN_1409cc980(PlayerCharacter* player); // PowerArmor::QActorInPowerArmor
Renderer* FUN_140ae59b0(const BSFixedString* name, int uidp, double depth, bool enabled); // Renderer::Create
void FUN_140ae5bc0(Renderer* renderer, bool enable); // Renderer::Enable
Renderer* FUN_140ae5ca0(const BSFixedString* name); // Renderer::GetByName
void FUN_140ae5eb0(Renderer* renderer, int mode); // Renderer::MainScreen_SetBackgroundMode
void FUN_140ae5ec0(Renderer* renderer, NiAVObject* node); // Renderer::MainScreen_SetScreenAttached3D
void FUN_140ae5f30(Renderer* renderer, NiAVObject* node); // Renderer::MainScreen_SetWorldAttached3D
void FUN_140ae63d0(Renderer* renderer, int mode); // Renderer::Offscreen_SetRenderTargetSize
void FUN_140ae6420(Renderer* renderer, int mode, const BSFixedString* name, void* unused); // Renderer::Offscreen_SetDisplayMode
void FUN_140ae6470(Renderer* renderer, int effect); // Renderer::Offscreen_SetPostEffect
EffectControl* FUN_140ae6a40(Renderer* renderer); // Renderer::Offscreen_QPipboyEffectControl
void FUN_140c20a20(PipboyManager* self); // PipboyManager::RefreshPipboyRenderSurface
void FUN_14127aae0(PowerArmorGeometry* geometry); // PowerArmorGeometry::ShowPipboyPAGeometry
void FUN_14127abb0(PowerArmorGeometry* geometry); // PowerArmorGeometry::HidePipboyPAGeometry
NiPointerNode* FUN_14127ac70(PowerArmorGeometry* geometry); // PowerArmorGeometry::GetPipboyPAGeometry
void FUN_141b41ed0(BSFixedString* destination, const BSFixedString* source); // BSFixedString::operator=
const BSFixedString* FUN_141b41fe0(const BSFixedString* source); // BSFixedString::QString
const BSFixedString* FUN_14204bd30(); // InterfaceStrings::QPipboyMenu
}

void PipboyManager::EnablePipboyShader() // src: PC_PDB_2019 0x140c21240
{
    bool inPowerArmor = FUN_1409cc980(DAT_145aa4388);
    const BSFixedString* menuName = FUN_14204bd30();
    Renderer* renderer = FUN_140ae5ca0(menuName);
    if (renderer == nullptr) {
        menuName = FUN_14204bd30();
        renderer = FUN_140ae59b0(menuName, 6, 0.0, false);
    }
    FUN_141b41ed0(&this->_3DModelManager.str3DRendererName, FUN_14204bd30());
    FUN_140ae5bc0(renderer, false);
    FUN_140ae5eb0(renderer, 0);
    if (inPowerArmor) {
        PowerArmorGeometry* geometry = DAT_145a601b0;
        if (geometry != nullptr) {
            FUN_14127aae0(geometry);
            geometry = DAT_145a601b0;
        }
        NiPointerNode* geometryHandle = FUN_14127ac70(geometry);
        if (geometryHandle->m_pObject != nullptr) {
            NiAVObject* node = FUN_14127ac70(DAT_145a601b0)->m_pObject;
            NiAVObject* attached;
            if (node->IsFadeCandidate()) {
                attached = ((NiAVObject* (__fastcall*)(NiAVObject*))((void**)node->vtable)[0x30 / 8])(node); // IsFadeNode // src: PDB 1.10.155
            } else {
                attached = nullptr;
            }
            FUN_140ae5ec0(renderer, attached);
        }
        renderer->bUseFullPremultAlpha = true;
        FUN_140ae6420(renderer, 2, FUN_141b41fe0(&DAT_145a69588), nullptr);
    } else {
        FUN_140c20a20(this);
        PlayerCharacter* player = DAT_145aa4388;
        NiAVObject* player3D = ((NiAVObject* (__fastcall*)(PlayerCharacter*))((void**)player->vtable)[0x460 / 8])(player); // Get3D // src: PDB 1.10.155
        FUN_140ae5f30(renderer, player3D);
        PowerArmorGeometry* geometry = DAT_145a601b0;
        if (geometry != nullptr) {
            FUN_14127abb0(geometry);
        }
    }
    EffectControl* effect = FUN_140ae6a40(renderer);
    effect->bDoScanlines = !inPowerArmor;
    FUN_140ae63d0(renderer, 0);
    FUN_140ae6470(renderer, 1);
    renderer->bHideScreenWhenDisabled = inPowerArmor;
    FUN_140ae5bc0(renderer, false);
    if (inPowerArmor) {
        float emitIntensity = DAT_1437848e0;
        renderer->fMenuDiffuseIntensityPA = DAT_1437848b0;
        renderer->fMenuEmitIntensityPA = emitIntensity;
        DAT_146721be0 = DAT_1437848e0;
    } else {
        float emitIntensity = DAT_1437848c8;
        renderer->fMenuDiffuseIntensityWA = DAT_143784898;
        renderer->fMenuEmitIntensityWA = emitIntensity;
    }
}
}   // namespace f4m_140c21240

// @f4 0x140c21420
namespace f4m_140c21420 {
char* FUN_14204bd30();
char* FUN_140ae5ca0(char*);
void FUN_140ae5c10(char*);
void FUN_140ae5ad0(char*);
void FUN_141b41d40(char*, char*);
void FUN_142936bcc(char*);
void FUN_141b41ed0(char*, char*);
void FUN_14127abb0(char*);
extern char DAT_142b57d10[];
extern char DAT_142c4bb83[];
extern char DAT_1458d4170[];
extern char* DAT_145a601b0;
extern uint32_t DAT_1458d4178;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c21420(char* arg0)
{
    char* result1 = FUN_14204bd30();
    char* result2 = FUN_140ae5ca0(result1);
    if (result2 != 0) {
        FUN_140ae5c10(result2);
        FUN_140ae5ad0(result2);
    }
    uint32_t value6 = DAT_1458d4178;
    if ((value6 & 1) == 0) {
        uint32_t value7 = value6 | 1;
        DAT_1458d4178 = value7;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    FUN_141b41ed0((arg0 + 0x100), DAT_1458d4170);
    char* value12 = DAT_145a601b0;
    if (value12 != 0) {
        FUN_14127abb0(value12);
    }
}
}   // namespace f4m_140c21420

// @f4 0x140c214c0
namespace f4m_140c214c0 {
extern void* DAT_145aa4388;
extern void* DAT_1458d0ac8;

bool FUN_1409cc980(void* value);
void* FUN_14204bd30();
void* FUN_140ae5ca0(void* value);
void FUN_140ae5c10(void* value);
void* FUN_14204a890();
void FUN_140b3a610(bool flag);
void FUN_14204cb90(void* manager, void* data, int count);

struct State_140c214c0
{
    uint8_t unk00[0x1a8]; 
    uint32_t state;       
};

void FUN_140c214c0(State_140c214c0* obj)
{
    if ((obj->state != 2 && !FUN_1409cc980(DAT_145aa4388)) || FUN_1409cc980(DAT_145aa4388))
    {
        void* created = FUN_14204bd30();
        void* entry = FUN_140ae5ca0(created);
        if (entry)
            FUN_140ae5c10(entry);
    }

    switch (obj->state)
    {
    case 1:
    {
        void* manager = DAT_1458d0ac8;
        void* data = FUN_14204a890();
        FUN_14204cb90(manager, data, 1);
        break;
    }
    case 2:
        FUN_140b3a610(true);
        break;
    default:
        break;
    }
}
}   // namespace f4m_140c214c0

// @f4 0x140c21630
namespace f4m_140c21630 {
extern unsigned __int64 DAT_145a5f668;
extern unsigned __int64 DAT_145aa4388;
extern unsigned __int64 DAT_145a67210;
extern unsigned int DAT_143784bf8;
extern unsigned int DAT_143784be0;
extern unsigned int DAT_143784bc8;
extern unsigned int DAT_143784bb0;
extern unsigned int DAT_143784b98;
extern unsigned int DAT_143784b80;
extern unsigned int DAT_143784b68;
extern unsigned int DAT_143784b50;
unsigned char FUN_141b2bf40(unsigned __int64);
unsigned char FUN_1409cc980(unsigned __int64);
void FUN_142113d70(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int);
void FUN_142113e30(unsigned __int64);

void FUN_140c21630(void*, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	unsigned char r0 = FUN_141b2bf40(DAT_145a5f668);
	if ((unsigned char)r0)
	{
	unsigned __int64 v0 = r0;
	unsigned char r1 = FUN_1409cc980(DAT_145aa4388);
	unsigned __int64 v1 = DAT_145a67210;
	if ((unsigned char)r1)
	{
	unsigned int v2 = DAT_143784bf8;
	FUN_142113d70(v1, DAT_143784bb0, DAT_143784bc8, DAT_143784be0, DAT_143784bf8);
	return;
	}
	unsigned int v3 = DAT_143784b98;
	FUN_142113d70(v1, DAT_143784b50, DAT_143784b68, DAT_143784b80, DAT_143784b98);
	return;
	}
	}
	FUN_142113e30(DAT_145a67210);
}
}   // namespace f4m_140c21630

// @f4 0x140c216d0
namespace f4m_140c216d0 {
struct Object;

struct Object
{
	char pad00[0x1a8];
	unsigned int u1a8;
};

extern unsigned __int64 DAT_145aa4388;
unsigned char FUN_1409cc980(unsigned __int64);

unsigned char FUN_140c216d0(Object* apThis)
{
	if (apThis->u1a8 != 2)
	{
	unsigned char r0 = FUN_1409cc980(DAT_145aa4388);
	unsigned __int64 v0 = r0;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140c216d0

// @f4 0x140c21710
namespace f4m_140c21710 {
// addr: 0x140c21710
// src: twin of the stop listening routine; PC_PDB_2019 0x140c21710 (PipboyManager::StartAnimationGraphListening)

class PipboyManager_140c21710;

struct ListeningFunctor_140c21710
{
    PipboyManager_140c21710* pManager;
    bool bListen;
    bool bFlag;
};

struct BSAnimationGraphManager_140c21710
{
    virtual void DeleteThis(int flags);
    void FUN_140c220c0(ListeningFunctor_140c21710& arFunctor);

    volatile long refCount;
};

class IAnimationGraphManagerHolder_140c21710
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager_140c21710*& aspOut);
};

struct TESObjectREFR_140c21710
{
    virtual void R00();
    char pad08[0x40];
};

struct PlayerCharacter_140c21710 : public TESObjectREFR_140c21710, public IAnimationGraphManagerHolder_140c21710
{
};

extern PlayerCharacter_140c21710* DAT_145aa4388;

inline void Listen_140c21710(PipboyManager_140c21710* apManager, bool abListen, PlayerCharacter_140c21710* apPlayer, BSAnimationGraphManager_140c21710*& spmanager)
{
    ListeningFunctor_140c21710 hookupFunctor = { apManager, abListen, true };
    if (apPlayer->GetAnimationGraphManagerImpl(spmanager))
        spmanager->FUN_140c220c0(hookupFunctor);
}

class PipboyManager_140c21710
{
public:
    void FUN_140c21710();
};

void PipboyManager_140c21710::FUN_140c21710()
{
    BSAnimationGraphManager_140c21710* spmanager = 0;
    Listen_140c21710(this, true, DAT_145aa4388, spmanager);
    if (BSAnimationGraphManager_140c21710* p = spmanager)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
}
}   // namespace f4m_140c21710

// @f4 0x140c21780
namespace f4m_140c21780 {
// addr: 0x140c21780
// src: reasoned; PC_PDB_2019 0x140c21780 (PipboyManager::StopAnimationGraphListening)

class PipboyManager_140c21780;

struct ListeningFunctor_140c21780
{
    PipboyManager_140c21780* pManager;
    bool bListen;
    bool bFlag;
};

struct BSAnimationGraphManager_140c21780
{
    virtual void DeleteThis(int flags);
    void FUN_140c220c0(ListeningFunctor_140c21780& arFunctor);

    volatile long refCount;
};

class IAnimationGraphManagerHolder_140c21780
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager_140c21780*& aspOut);
};

struct TESObjectREFR_140c21780
{
    virtual void R00();
    char pad08[0x40];
};

struct PlayerCharacter_140c21780 : public TESObjectREFR_140c21780, public IAnimationGraphManagerHolder_140c21780
{
};

extern PlayerCharacter_140c21780* DAT_145aa4388;

inline void Listen_140c21780(PipboyManager_140c21780* apManager, bool abListen, PlayerCharacter_140c21780* apPlayer, BSAnimationGraphManager_140c21780*& spmanager)
{
    ListeningFunctor_140c21780 hookupFunctor = { apManager, abListen, true };
    if (apPlayer->GetAnimationGraphManagerImpl(spmanager))
        spmanager->FUN_140c220c0(hookupFunctor);
}

class PipboyManager_140c21780
{
public:
    void FUN_140c21780();
};

void PipboyManager_140c21780::FUN_140c21780()
{
    BSAnimationGraphManager_140c21780* spmanager = 0;
    Listen_140c21780(this, false, DAT_145aa4388, spmanager);
    if (BSAnimationGraphManager_140c21780* p = spmanager)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
}
}   // namespace f4m_140c21780

// @f4 0x140c217f0
namespace f4m_140c217f0 {
struct ByteValueList
{
	void FUN_140c23040(const uint8_t& a_value);
};

// src: reasoned - forwards a byte value to the list member at +0x1C8.
struct ByteValueOwner
{
	void FUN_140c217f0(uint8_t a_value);

	uint64_t      unk000;   // 000
	uint64_t      unk008;   // 008
	uint64_t      unk010;   // 010
	uint64_t      unk018;   // 018
	uint64_t      unk020;   // 020
	uint64_t      unk028;   // 028
	uint64_t      unk030;   // 030
	uint64_t      unk038;   // 038
	uint64_t      unk040;   // 040
	uint64_t      unk048;   // 048
	uint64_t      unk050;   // 050
	uint64_t      unk058;   // 058
	uint64_t      unk060;   // 060
	uint64_t      unk068;   // 068
	uint64_t      unk070;   // 070
	uint64_t      unk078;   // 078
	uint64_t      unk080;   // 080
	uint64_t      unk088;   // 088
	uint64_t      unk090;   // 090
	uint64_t      unk098;   // 098
	uint64_t      unk0A0;   // 0A0
	uint64_t      unk0A8;   // 0A8
	uint64_t      unk0B0;   // 0B0
	uint64_t      unk0B8;   // 0B8
	uint64_t      unk0C0;   // 0C0
	uint64_t      unk0C8;   // 0C8
	uint64_t      unk0D0;   // 0D0
	uint64_t      unk0D8;   // 0D8
	uint64_t      unk0E0;   // 0E0
	uint64_t      unk0E8;   // 0E8
	uint64_t      unk0F0;   // 0F0
	uint64_t      unk0F8;   // 0F8
	uint64_t      unk100;   // 100
	uint64_t      unk108;   // 108
	uint64_t      unk110;   // 110
	uint64_t      unk118;   // 118
	uint64_t      unk120;   // 120
	uint64_t      unk128;   // 128
	uint64_t      unk130;   // 130
	uint64_t      unk138;   // 138
	uint64_t      unk140;   // 140
	uint64_t      unk148;   // 148
	uint64_t      unk150;   // 150
	uint64_t      unk158;   // 158
	uint64_t      unk160;   // 160
	uint64_t      unk168;   // 168
	uint64_t      unk170;   // 170
	uint64_t      unk178;   // 178
	uint64_t      unk180;   // 180
	uint64_t      unk188;   // 188
	uint64_t      unk190;   // 190
	uint64_t      unk198;   // 198
	uint64_t      unk1A0;   // 1A0
	uint64_t      unk1A8;   // 1A8
	uint64_t      unk1B0;   // 1B0
	uint64_t      unk1B8;   // 1B8
	uint64_t      unk1C0;   // 1C0
	ByteValueList values;   // 1C8
};

void ByteValueOwner::FUN_140c217f0(uint8_t a_value)
{
	values.FUN_140c23040(a_value);
}
}   // namespace f4m_140c217f0

// @f4 0x140c21820
namespace f4m_140c21820 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x198];
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    int m1a8; // +0x1a8
    uint8_t pad1ac[0x1a];
    unsigned char m1c6; // +0x1c6
    uint8_t pad1c7[0x1c];
    unsigned char m1e3; // +0x1e3
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_145a69638;
extern void* DAT_145a69630;
void* FUN_140c1f590(void*);
void* FUN_140c1fd20(void*);
void* FUN_140c214c0(void*);
void* FUN_141b41d40(void*, const char*);
unsigned char FUN_141b42020(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bd3560();

int FUN_140c21820(Object* apArg1, Object2* apArg2)
{
    if ((DAT_145a69638 & 1) == 0)
    {
        DAT_145a69638 = DAT_145a69638 | 1;
        FUN_141b41d40(&DAT_145a69630, "pipboyLowered");
        FUN_142936bcc(FUN_142bd3560);
    }
    if (apArg1->m1c6 != 0 && (void*)apArg2->m8 == (void*)apArg1->m198)
    {
        FUN_140c1f590(apArg1);
        return 0;
    }
    if ((void*)apArg2->m8 == (void*)apArg1->m1a0)
    {
        FUN_140c1fd20(apArg1);
        return 0;
    }
    if (apArg1->m1a8 != 0 && (void*)apArg2->m8 == (void*)DAT_145a69630)
    {
        FUN_140c214c0(apArg1);
        return 0;
    }
    if (apArg1->m1e3 != 0)
    {
        unsigned char result6 = FUN_141b42020(&apArg2->m8, "pipboyExamineStop");
        if (result6 != 0)
        {
            apArg1->m1a8 = 0;
            apArg1->m1e3 = 0;
        }
    }
    return 0;
}
}   // namespace f4m_140c21820

// @f4 0x140c21930
namespace f4m_140c21930 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c21930(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140c21930

// @f4 0x140c21960
namespace f4m_140c21960 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c21960(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140c21960

// @f4 0x140c219a0
namespace f4m_140c219a0 {
const char* FUN_141b41fe0(const BSFixedString* str);

extern BSFixedString DAT_145a69588;
extern BSFixedString DAT_145a69590;
extern BSFixedString DAT_145a69598;

struct BSShaderProperty {
    void SetFlag(uint32_t flag, bool enable);
};

struct Geometry_140c219a0;

struct GeometryVtable_140c219a0 {
    void* unk00;                               
    void* unk08;                               
    void* unk10;                               
    void* unk18;                               
    void* unk20;                               
    void* unk28;                               
    void* unk30;                               
    void* unk38;                               
    void* unk40;                               
    void* unk48;                               
    void* unk50;                               
    void* unk58;                               
    void* unk60;                               
    void* unk68;                               
    void* unk70;                               
    void* unk78;                               
    void* unk80;                               
    void* unk88;                               
    void* unk90;                               
    void* unk98;                               
    void* unka0;                               
    void* unka8;                               
    void* unkb0;                               
    void* unkb8;                               
    void* unkc0;                               
    void* unkc8;                               
    void* unkd0;                               
    void* unkd8;                               
    void* unke0;                               
    void* unke8;                               
    void* unkf0;                               
    void* unkf8;                               
    void* unk100;                              
    void* unk108;                              
    void* unk110;                              
    void* unk118;                              
    void* unk120;                              
    void* unk128;                              
    void* unk130;                              
    void* unk138;                              
    void* unk140;                              
    void* unk148;                              
    void* unk150;                              
    void* unk158;                              
    void* unk160;                              
    void (*unk168)(Geometry_140c219a0*, bool); 
};

struct Geometry_140c219a0 {
    GeometryVtable_140c219a0* vtable;          
    void* unk08;                               
    BSFixedString name;                        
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
    uint64_t unk78;                            
    uint64_t unk80;                            
    uint64_t unk88;                            
    uint64_t unk90;                            
    uint64_t unk98;                            
    uint64_t unka0;                            
    uint64_t unka8;                            
    uint64_t unkb0;                            
    uint64_t unkb8;                            
    uint64_t unkc0;                            
    uint64_t unkc8;                            
    uint64_t unkd0;                            
    uint64_t unkd8;                            
    uint64_t unke0;                            
    uint64_t unke8;                            
    uint64_t unkf0;                            
    uint64_t unkf8;                            
    uint64_t unk100;                           
    uint64_t unk108;                           
    uint64_t unk110;                           
    uint64_t unk118;                           
    uint64_t unk120;                           
    uint64_t unk128;                           
    uint64_t unk130;                           
    BSShaderProperty* property;                
};

struct Context_140c219a0 {
    const bool* source;                        
    bool* output;                              
};

uint32_t FUN_140c219a0(Context_140c219a0* context, Geometry_140c219a0* geometry)
{
    {
        const char* name = FUN_141b41fe0(&geometry->name);
        const char* match = FUN_141b41fe0(&DAT_145a69588);
        if (strcmp(name, match) == 0)
            geometry->vtable->unk168(geometry, *context->source);
    }
    {
        const char* name = FUN_141b41fe0(&geometry->name);
        const char* match = FUN_141b41fe0(&DAT_145a69590);
        if (strcmp(name, match) == 0) {
            geometry->vtable->unk168(geometry, *context->source == 0);
            *context->output = true;
        }
    }
    {
        const char* match = FUN_141b41fe0(&DAT_145a69598);
        const char* name = FUN_141b41fe0(&geometry->name);
        if (strcmp(name, match) == 0)
            geometry->property->SetFlag(0x3f, true);
    }
    return 0;
}
}   // namespace f4m_140c219a0

// @f4 0x140c21ad0
namespace f4m_140c21ad0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140c21ad0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c21ad0

// @f4 0x140c21b50
namespace f4m_140c21b50 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c21b50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c21b50

// @f4 0x140c21bd0
namespace f4m_140c21bd0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c21bd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c21bd0

// @f4 0x140c21c50
namespace f4m_140c21c50 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c21c50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c21c50

// @f4 0x140c21cd0
namespace f4m_140c21cd0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c21cd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c21cd0

// @f4 0x140c21d40
namespace f4m_140c21d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c21d40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c21d40

// @f4 0x140c21d90
namespace f4m_140c21d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c21d90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c21d90

// @f4 0x140c21df0
namespace f4m_140c21df0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140c21df0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140c21df0

// @f4 0x140c21e10
namespace f4m_140c21e10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c21e10(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140c21e10

// @f4 0x140c21e40
namespace f4m_140c21e40 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140c21e40(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140c21e40

// @f4 0x140c21e60
namespace f4m_140c21e60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c21e60(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140c21e60

// @f4 0x140c21eb0
namespace f4m_140c21eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c21eb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c21eb0

// @f4 0x140c21f00
namespace f4m_140c21f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c21f00(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c21f00

// @f4 0x140c21f80
namespace f4m_140c21f80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c21f80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c21f80

// @f4 0x140c21fa0
namespace f4m_140c21fa0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c21fa0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c21fa0
