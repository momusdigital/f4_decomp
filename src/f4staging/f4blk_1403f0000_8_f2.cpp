// src/f4staging/f4blk_1403f0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1403f8480
namespace f4m_1403f8480 {
class ExtraDataList;

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);

// Handle of a playing sound.
struct SoundHandle
{
    uint32_t soundID;
    uint8_t assumeSuccess;
    uint8_t state;
};

bool FUN_141ac81f0(SoundHandle* handle);
void FUN_141ac80d0(SoundHandle* handle);

// Extra data of a reference saying a topic.
struct ExtraSayToTopicInfo
{
    uint8_t pad00[0x30];
    SoundHandle sound;  // 0x30
    uint8_t pad38[0x10];
    float timer;        // 0x48
    uint8_t pad4c[4];
    bool stopped;       // 0x50
};

class TESObjectREFR
{
public:
    void FUN_1403f8480();

    uint8_t pad00[0x100];
    ExtraDataList* extraList;  // 0x100
};

// Stops the topic the reference is saying, if any: halts its sound when it is playing or its timer is running.
void TESObjectREFR::FUN_1403f8480()
{
    ExtraSayToTopicInfo* info = (ExtraSayToTopicInfo*)GetSayToTopicInfoExtraData(extraList);
    if (info)
    {
        SoundHandle sound = info->sound;
        if (FUN_141ac81f0(&sound) || info->timer > 0.0f)
            FUN_141ac80d0(&sound);
        info->stopped = true;
    }
}
}   // namespace f4m_1403f8480

// @f4 0x1403f84e0
namespace f4m_1403f84e0 {
class ExtraDataList;

BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);

// A handle to the topic's sound.
struct SoundHandle_1403f84e0
{
    bool FUN_141ac81f0(); // whether it is playing
    void FUN_141ac8040(); // stops it

    uint64_t value;
};

// src: RTTI
class ExtraSayToTopicInfo : public BSExtraData
{
public:
    uint8_t  unk18[0x18];
    uint64_t sound;    // 0x30
    uint8_t  unk38[0x10];
    float    duration; // 0x48
    uint32_t unk4C;
    bool     active;   // 0x50
};

struct Reference_1403f84e0
{
    void FUN_1403f84e0();

    uint8_t        unk000[0x100];
    ExtraDataList* extraList; // 0x100
};

// Stops the topic's sound when it is playing or has time left, and marks the topic inactive.
void Reference_1403f84e0::FUN_1403f84e0()
{
    ExtraSayToTopicInfo* info = static_cast<ExtraSayToTopicInfo*>(GetSayToTopicInfoExtraData(extraList));
    if (info)
    {
        SoundHandle_1403f84e0 handle;
        handle.value = info->sound;
        if (handle.FUN_141ac81f0() || info->duration > 0.0f)
        {
            handle.FUN_141ac8040();
        }
        info->active = false;
    }
}
}   // namespace f4m_1403f84e0

// @f4 0x1403f85b0
namespace f4m_1403f85b0 {
class NiAVObject;
class TESObjectREFR;
class TESForm;

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f, uint32_t auiFlags = 0) throw()
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;
    void* pCamera;
    uint32_t uiFlags;
    uint32_t uiRenderObjects;
    uint32_t uiFadeNodeDepth;
};

extern float FUN_1403f8540(TESObjectREFR const* self) throw();                  // TESObjectREFR::GetScale
extern void FUN_141ba3c40(NiAVObject* self, NiUpdateData& arData) throw();     // NiAVObject::UpdateSelected
extern void FUN_141ba3be0(NiAVObject* self, NiUpdateData& arData) throw();     // NiAVObject::Update

class NiAVObject
{
public:
    void* vfptr;
    char pad08[0x64];
    float fLocalScale;   // 0x6c
};

class TESForm
{
public:
    struct Methods
    {
        void* formMethods[80];
        bool (*IsBoundObject)(const TESForm*) throw();
    } *methods;
    char pad08[0x12];
    unsigned char cFormType;   // 0x1a
};

extern TESForm* DAT_1459d6f98;
extern TESForm* DAT_1459d6fa0;
extern TESObjectREFR* DAT_145aa4388;   // player

class TESObjectREFR
{
public:
    struct Methods
    {
        void* refMethods[13];
        void (*AddChange)(TESObjectREFR*, uint32_t) throw();
        void* moreMethods[125];
        NiAVObject* (*GetCurrent3D)(TESObjectREFR*, bool) throw();   // 0x458
        NiAVObject* (*Get3D)(TESObjectREFR*) throw();                // 0x460
        void* actorMethods[148];
        void (*UpdateScale)(TESObjectREFR*) throw();                 // 0x908
    } *methods;
    char pad08[0x12];
    unsigned char cFormType;   // 0x1a
    char pad1b[0xe0 - 0x1b];
    TESForm* objectReference;  // 0xe0
    char pade8[0x108 - 0xe8];
    uint16_t usRefScale;       // 0x108

    void SetScale(float afNewscale);
};

// src: PC_PDB_2019 0x1403f85b0
void TESObjectREFR::SetScale(float afNewscale)
{
    if (!objectReference || !objectReference->methods->IsBoundObject(objectReference) || objectReference->cFormType == 9 ||
        objectReference == DAT_1459d6f98 || objectReference == DAT_1459d6fa0)
    {
        float fScale = afNewscale * 100.0f;
        int iScale = (int)fScale;
        uint16_t usScale = (uint16_t)iScale + (fScale - (float)iScale >= 0.5f);
        if (usScale > 1000)
            usScale = 1000;
        else if (usScale < 1)
            usScale = 1;
        bool bChanged = usScale != usRefScale;
        if (bChanged)
            methods->AddChange(this, 0x10);
        usRefScale = usScale;
        float fNewScale = FUN_1403f8540(this);
        NiAVObject* p3D;
        if (this == DAT_145aa4388)
        {
            NiAVObject* p1st3D = DAT_145aa4388->methods->GetCurrent3D(DAT_145aa4388, true);
            if (p1st3D)
            {
                p1st3D->fLocalScale = fabsf(fNewScale);
                NiUpdateData UpdateData(0.0f, 2);
                FUN_141ba3c40(p1st3D, UpdateData);
            }
            p3D = DAT_145aa4388->methods->GetCurrent3D(DAT_145aa4388, false);
        }
        else
            p3D = methods->Get3D(this);
        if (p3D)
        {
            p3D->fLocalScale = fabsf(fNewScale);
            if (bChanged)
            {
                TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
                if (pActor)
                    pActor->methods->UpdateScale(pActor);
                else
                {
                    NiUpdateData UpdateData1;
                    FUN_141ba3be0(p3D, UpdateData1);
                }
            }
        }
    }
}
}   // namespace f4m_1403f85b0

// @f4 0x1403f87c0
namespace f4m_1403f87c0 {
struct BGSLocation;
struct ExtraDataList;
struct PlayerCharacter;
struct TESBoundObject;
struct TESObjectCELL;
struct TESWorldSpace;

// Current extra-data type being authored on this thread (.tls + 0x9C0).
extern "C" __declspec(thread) int DAT_146a8c9c0;

// Player character pointer.
extern PlayerCharacter* DAT_145aa4388;

// NiPoint3::ZERO, one float per component.
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: PDB 1.10.155
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// src: PDB 1.10.155
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;                   // 0x00
    NiPoint3A Location;                // 0x10
    TESBoundObject* pObjectReference;  // 0x20
};

// src: PDB 1.10.155
struct PlayerCharacter
{
    unsigned char pad_0000[0xCC8];
    BGSLocation* currentLocation;  // 0xCC8
};

// src: PDB 1.10.155
struct TESObjectCELL
{
    unsigned char pad_0000[0x40];
    unsigned short sCellFlags;         // 0x40
    unsigned char pad_0042[0x86];
    TESWorldSpace* pWorldSpace;        // 0xC8
};

// src: PDB 1.10.155: TESObjectREFR, with the vtable slots this file needs.
class __declspec(novtable) TESObjectREFR
{
public:
    virtual void slot000();
    virtual void slot001();
    virtual void slot002();
    virtual void slot003();
    virtual void slot004();
    virtual void slot005();
    virtual void slot006();
    virtual void slot007();
    virtual void slot008();
    virtual void slot009();
    virtual void slot010();
    virtual void slot011();
    virtual void slot012();
    virtual void slot013();
    virtual void slot014();
    virtual void slot015();
    virtual void slot016();
    virtual void slot017();
    virtual void slot018();
    virtual void slot019();
    virtual void slot020();
    virtual void slot021();
    virtual void slot022();
    virtual void slot023();
    virtual void slot024();
    virtual void slot025();
    virtual void slot026();
    virtual void slot027();
    virtual void slot028();
    virtual void slot029();
    virtual void slot030();
    virtual void slot031();
    virtual void slot032();
    virtual void slot033();
    virtual void slot034();
    virtual void slot035();
    virtual void slot036();
    virtual void slot037();
    virtual void slot038();
    virtual void slot039();
    virtual void slot040();
    virtual void slot041();
    virtual void slot042();
    virtual void slot043();
    virtual void slot044();
    virtual void slot045();
    virtual void slot046();
    virtual void slot047();
    virtual void slot048();
    virtual void slot049();
    virtual void slot050();
    virtual void slot051();
    virtual void slot052();
    virtual void slot053();
    virtual void slot054();
    virtual void slot055();
    virtual void slot056();
    virtual void slot057();
    virtual void slot058();
    virtual void slot059();
    virtual void slot060();
    virtual void slot061();
    virtual void slot062();
    virtual void slot063();
    virtual void slot064();
    virtual void slot065();
    virtual void slot066();
    virtual void slot067();
    virtual void slot068();
    virtual void slot069();
    virtual void slot070();
    virtual void slot071();
    virtual void slot072();
    virtual void slot073();
    virtual void slot074();
    virtual void slot075();
    virtual void slot076();
    virtual void slot077();
    virtual void slot078();
    virtual void slot079();
    virtual void slot080();
    virtual void slot081();
    virtual void slot082();
    virtual void slot083();
    virtual void slot084();
    virtual void slot085();
    virtual void slot086();
    virtual void slot087();
    virtual void slot088();
    virtual void slot089();
    virtual void slot090();
    virtual void slot091();
    virtual void slot092();
    virtual void slot093();
    virtual void slot094();
    virtual void slot095();
    virtual void slot096();
    virtual void slot097();
    virtual void slot098();
    virtual void slot099();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void SetStartingPosition(const NiPoint3& aposition);  // slot 107 (0x358)
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void slot172();
    virtual void slot173();
    virtual void slot174();
    virtual void slot175();
    virtual void slot176();
    virtual void slot177();
    virtual void slot178();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
    virtual void slot183();
    virtual void slot184();
    virtual void slot185();
    virtual void slot186();
    virtual void slot187();
    virtual void slot188();
    virtual void slot189();
    virtual TESObjectCELL* GetSaveParentCell() const;  // slot 190 (0x5F0)

    unsigned char pad_0008[0xC];
    unsigned int iFormID;           // 0x14
    unsigned char pad_0018[0xA0];
    TESObjectCELL* pParentCell;     // 0xB8
    OBJ_REFR data;                  // 0xC0
    unsigned char pad_00F0[0x10];
    ExtraDataList* spExtraList;     // 0x100
};

// ExtraDataList::GetLocation  // src: PDB 1.10.155
BGSLocation* FUN_140090360(ExtraDataList* apList);
// ExtraDataList::SetStartingLocation  // src: PDB 1.10.155
const NiPoint3* FUN_1400961b0(ExtraDataList* apList, TESObjectREFR* apObject, const NiPoint3* arNewLocation,
                              const NiPoint3* arNewAngle, BGSLocation* apLocation);
// TESObjectCELL::GetLocation  // src: PDB 1.10.155
BGSLocation* FUN_1403af4d0(TESObjectCELL* apCell);
// TESWorldSpace::GetLocationForWorldCoord  // src: PDB 1.10.155
BGSLocation* FUN_140496360(TESWorldSpace* apWorldSpace, const NiPoint3* aCoord);

// Saves the thread-local extra-data type on construction; the caller restores it when done.
struct StartLocationScope
{
    int saved;
    StartLocationScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x64; }
};

// TESObjectREFR::SetStartingPosition  // src: PC_PDB_2019 0x1403f87c0
void TESObjectREFR::SetStartingPosition(const NiPoint3& aposition)
{
    StartLocationScope scope;

    const NiPoint3* pLocation = &aposition;
    if (DAT_145c08da0 == aposition.x && DAT_145c08da4 == aposition.y && DAT_145c08da8 == aposition.z)
    {
        pLocation = &data.Location;
    }

    BGSLocation* apLocation;
    if (iFormID == 0x14)
    {
        apLocation = DAT_145aa4388->currentLocation;
    }
    else if (pParentCell != nullptr)
    {
        apLocation = FUN_1403af4d0(pParentCell);
    }
    else
    {
        TESObjectCELL* pCell = GetSaveParentCell();
        if (pCell != nullptr && (pCell->sCellFlags & 1) == 0 && pCell->pWorldSpace != nullptr)
        {
            apLocation = FUN_140496360(pCell->pWorldSpace, &data.Location);
        }
        else
        {
            apLocation = FUN_140090360(spExtraList);
        }
    }

    FUN_1400961b0(spExtraList, this, pLocation, &data.Angle, apLocation);

    DAT_146a8c9c0 = scope.saved;
}
}   // namespace f4m_1403f87c0
