// Functions of shared/tesforms/objects/TESKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/IFormFactory.h"

// @f4 0x14031b1a0  shared/tesforms/objects/TESKey.cpp:22
namespace ns_TESKey_ctor {
uint64_t TESObjectMISC_ctor();
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);

extern unsigned char TESKey_vftable_TESBoundObject[];
extern unsigned char TESKey_vftable_TESFullName[];
extern unsigned char TESKey_vftable_BGSModelMaterialSwap[];
extern unsigned char TESKey_vftable_TESIcon[];
extern unsigned char TESKey_vftable_TESValueForm[];
extern unsigned char TESKey_vftable_TESWeightForm[];
extern unsigned char TESKey_vftable_BGSDestructibleObjectForm[];
extern unsigned char TESKey_vftable_BGSMessageIcon[];
extern unsigned char TESKey_vftable_BGSPickupPutdownSounds[];
extern unsigned char TESKey_vftable_BaseFormComponent[];
extern unsigned char TESKey_vftable_IKeywordFormBase[];
extern unsigned char TESKey_vftable_BGSFeaturedItemMessage[];

uint64_t TESKey_ctor(uint64_t self)
{
    TESObjectMISC_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESKey_vftable_TESBoundObject);
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(TESKey_vftable_TESFullName);
    *reinterpret_cast<uint64_t*>(self + 0x78) = reinterpret_cast<uintptr_t>(TESKey_vftable_BGSModelMaterialSwap);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x2f;
    *reinterpret_cast<uint64_t*>(self + 0xb8) = reinterpret_cast<uintptr_t>(TESKey_vftable_TESIcon);
    *reinterpret_cast<uint64_t*>(self + 0xc8) = reinterpret_cast<uintptr_t>(TESKey_vftable_TESValueForm);
    *reinterpret_cast<uint64_t*>(self + 0xd8) = reinterpret_cast<uintptr_t>(TESKey_vftable_TESWeightForm);
    *reinterpret_cast<uint64_t*>(self + 0xe8) = reinterpret_cast<uintptr_t>(TESKey_vftable_BGSDestructibleObjectForm);
    *reinterpret_cast<uint64_t*>(self + 0xf8) = reinterpret_cast<uintptr_t>(TESKey_vftable_BGSMessageIcon);
    *reinterpret_cast<uint64_t*>(self + 0x110) = reinterpret_cast<uintptr_t>(TESKey_vftable_BGSPickupPutdownSounds);
    *reinterpret_cast<uint64_t*>(self + 0x128) = reinterpret_cast<uintptr_t>(TESKey_vftable_BaseFormComponent);
    *reinterpret_cast<uint64_t*>(self + 0x130) = reinterpret_cast<uintptr_t>(TESKey_vftable_IKeywordFormBase);
    *reinterpret_cast<uint64_t*>(self + 0x148) = reinterpret_cast<uintptr_t>(TESKey_vftable_BGSFeaturedItemMessage);
    TESForm_SetInitialized(self, 1);
    return self;
}
}   // namespace ns_TESKey_ctor

// @f4 0x14031b270  shared/tesforms/objects/TESKey.cpp:29
namespace ns_TESKey_dtor {
// src: RTTI and vtables from the target identify TESKey.
// Reference: FNV teskey.cpp lifecycle ordering. Explicit ABI storage view; complete polymorphic headers remain pending.
extern const unsigned char TESKey_vftable_TESBoundObject[];
extern const unsigned char TESKey_vftable_TESFullName[];
extern const unsigned char TESKey_vftable_BGSModelMaterialSwap[];
extern const unsigned char TESKey_vftable_TESIcon[];
extern const unsigned char TESKey_vftable_TESValueForm[];
extern const unsigned char TESKey_vftable_TESWeightForm[];
extern const unsigned char TESKey_vftable_BGSDestructibleObjectForm[];
extern const unsigned char TESKey_vftable_BGSMessageIcon[];
extern const unsigned char TESKey_vftable_BGSPickupPutdownSounds[];
extern const unsigned char TESKey_vftable_BaseFormComponent[];
extern const unsigned char TESKey_vftable_IKeywordFormBase[];
extern const unsigned char TESKey_vftable_BGSFeaturedItemMessage[];
struct TESKey;void TESObjectMISC_dtor(TESKey*);
struct TESKey {
const void* vtable0;
unsigned __int64 SourceFiles_pArray;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 ObjectTemplate_ItemA_pBuffer;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 PreviewTransform_pTransform;
unsigned __int64 SoundTagComponent;
const void* vtable68;
unsigned __int64 strFullName_StringData_pData;
const void* vtable78;
unsigned __int64 cModel_pData;
unsigned __int64 pTexturesA;
unsigned __int64 pMaterialsA;
unsigned __int64 pAddonsA;
unsigned __int64 fielda0;
unsigned __int64 pSwapForm;
unsigned __int64 fieldb0;
const void* vtableb8;
unsigned __int64 TextureName_pData;
const void* vtablec8;
unsigned __int64 fieldd0;
const void* vtabled8;
unsigned __int64 fielde0;
const void* vtablee8;
unsigned __int64 pData;
const void* vtablef8;
unsigned __int64 field100;
unsigned __int64 Icon_TextureName_pData;
const void* vtable110;
unsigned __int64 pPickupSound;
unsigned __int64 pPutdownSound;
const void* vtable128;
const void* vtable130;
unsigned __int64 pKeywordsA;
unsigned __int64 field140;
const void* vtable148;
void TESObjectMISC_ClearData();~TESKey();};
TESKey::~TESKey(){
vtable0=TESKey_vftable_TESBoundObject;
vtable68=TESKey_vftable_TESFullName;
vtable78=TESKey_vftable_BGSModelMaterialSwap;
vtableb8=TESKey_vftable_TESIcon;
vtablec8=TESKey_vftable_TESValueForm;
vtabled8=TESKey_vftable_TESWeightForm;
vtablee8=TESKey_vftable_BGSDestructibleObjectForm;
vtablef8=TESKey_vftable_BGSMessageIcon;
vtable110=TESKey_vftable_BGSPickupPutdownSounds;
vtable128=TESKey_vftable_BaseFormComponent;
vtable130=TESKey_vftable_IKeywordFormBase;
vtable148=TESKey_vftable_BGSFeaturedItemMessage;
TESObjectMISC_ClearData();TESObjectMISC_dtor(this);}
}   // namespace ns_TESKey_dtor

// @f4 0x14031b330  shared/tesforms/objects/TESKey.cpp:37
// TESKey_GetDefaultKeyword: the pointer at +0x770 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    void*    value;  // 770
};

Inner* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void* TESKey_GetDefaultKeyword()
{
    return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
}

// @f4 0x14031b350  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESKey_47_ctor {
class TESKey;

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
ConcreteFormFactory<TESKey, 47>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(47, this);
}
}   // namespace ns_ConcreteFormFactory_TESKey_47_ctor

// @f4 0x14031b3c0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESKey_47_dtor {
class TESKey;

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
ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(47);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESKey_47_dtor

// @f4 0x14031b4a0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESKey_47_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESKey;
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

ConcreteFormFactory<TESKey, 47>* ConcreteFormFactory_TESKey_47_scalar_deleting_dtor(ConcreteFormFactory<TESKey, 47>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESKey_47_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031b510
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESKey_47_19_1_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESKey;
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

ConcreteFormFactory<TESKey, 47>* ConcreteObjectFormFactory_TESKey_47_19_1_scalar_deleting_dtor(ConcreteFormFactory<TESKey, 47>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESKey_47_19_1_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031b580
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESKey_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESKey_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESKey_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14031b5e0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESKey_47_Create {
class MemoryManager;
class TESKey;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESKey* TESKey_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESKey, static_cast<ENUM_FORM_ID>(47)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESKey* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESKey* ConcreteFormFactory<TESKey, static_cast<ENUM_FORM_ID>(47)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x168;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESKey_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESKey_47_Create

// @f4 0x14031b630  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESKey factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESKeyFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2f);
}

// @f4 0x14031b640  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESKey_47_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESKey_47_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESKey_47_GetFormName

// @f4 0x14031b650  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESKey_47_19_1_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESKey factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESKeyFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_TESKey_47_19_1_GetObjectCategory

// @f4 0x14031b660  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESKey_47_19_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESKey_47_19_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESKey_47_19_1_GetObjectName

// @f4 0x14031b670  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESKey factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESKeyFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x13);
}

// @f4 0x14031b680  shared/tesforms/objects/TESObjectMISC.h:166
// Does nothing (an empty override or callback).
void TESObjectMISC_LoadImpl()
{
}

// @f4 0x14031b690  shared/tesforms/objects/TESObjectMISC.h:165
class TESObjectMISC;

// src: RTTI and CommonLibF4, TESObjectMISC::SaveImpl, slot 0x67.
extern "C" void TESObjectMISC_SaveImpl(TESObjectMISC*)
{
}

// @f4 0x1429c3e00  shared/tesforms/objects/TESKey.cpp:17
extern void* sKeyFactory;
extern void* ConcreteObjectFormFactory_TESKey_47_19_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sKeyFactory();
int atexit_atonexit(void (*apFunc)());

void init_sKeyFactory()
{
	IFormFactory_RegisterFormFactory(0x2f, &sKeyFactory);
	sKeyFactory = ConcreteObjectFormFactory_TESKey_47_19_1_vftable;
	atexit_atonexit(atexit_sKeyFactory);
}
