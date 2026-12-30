#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include <new>
#include "types/ActorMover.h"
#include "types/BGSSoundDescriptorForm.h"
extern BSFixedString fsjumpStateSC;
extern unsigned int S93_Actor;
extern void __cdecl atexit_Actor_InitiateDismountPackage_fsjumpStateSC();
extern "C" int __cdecl atexit(void (__cdecl*)());

class Actor;
class TESObjectREFR;
class TESPackage;
class hknpBSWorld;

// stand-in reference handle with its own copy constructor (returned and passed through an address, as the callees' decorated names show)
template <> class BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() { iBits = 0; }
    BSPointerHandle(const BSPointerHandle& aRhs) { iBits = aRhs.iBits; }
};

// thread-local physics state: whether this thread already holds the physics world, and the current memory context
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
extern __declspec(thread) unsigned int etMemContextS;

// hknpBSWorld access marks, named as in the shared map
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);   // hknpBSWorld::markForWrite
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);   // hknpBSWorld::unmarkForRead
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);   // hknpBSWorld::unmarkForWrite

// stand-in scope object for write access to the physics world (no access when this thread already holds it)
class BSWorldWriteScope
{
public:
    BSWorldWriteScope(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~BSWorldWriteScope()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

// stand-in scope object for the thread's memory context
class MemoryContextScope
{
public:
    MemoryContextScope(unsigned int auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiOldContext; }

    unsigned int uiOldContext;
};

// stand-in CFilter (the collision filter word; layer in the low seven bits, bit 15 the no-collision flag); helper names are ours
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    unsigned int GetLayer() const { return uiFilter & 0x7f; }
    bool QNoCollision() const { return ((uiFilter >> 15) & 1) != 0; }
    void SetNoCollision(bool abSet)
    {
        if (GetLayer() == 0x1e)
        {
            if (abSet)
                uiFilter |= 0x8000;
            else
                uiFilter &= ~0x8000u;
        }
    }

    unsigned int uiFilter;   // 0x0
};


class bhkCharacterController
{
public:
    // stand-in for bhkCharacterController::CheckGoodType (five flags; field names are ours)
    struct CheckGoodType
    {
        bool bCheckDangerous;     // 0x0
        bool bCheckActors;        // 0x1
        bool bCheckGround;        // 0x2
        bool bCheckEnvironment;   // 0x3
        bool bCheckHitTolerance;  // 0x4
    };

    virtual void vfunc000();   // slot 0
    virtual void DeleteThis();   // slot 1
    virtual void GetRTTI();   // slot 2
    virtual void vfunc018();   // slot 3
    virtual void vfunc020();   // slot 4
    virtual void IsSwitchNode();   // slot 5
    virtual void IsFadeNode();   // slot 6
    virtual void IsMultiBoundNode();   // slot 7
    virtual void IsGeometry();   // slot 8
    virtual void IsTriStrips();   // slot 9
    virtual void IsTriShape();   // slot 10
    virtual void IsDynamicTriShape();   // slot 11
    virtual void IsSegmentedTriShape();   // slot 12
    virtual void IsSubIndexTriShape();   // slot 13
    virtual void IsNiGeometry();   // slot 14
    virtual void IsNiTriBasedGeom();   // slot 15
    virtual void IsNiTriShape();   // slot 16
    virtual void IsParticlesGeom();   // slot 17
    virtual void IsParticleSystem();   // slot 18
    virtual void IsLinesGeom();   // slot 19
    virtual void IsLight();   // slot 20
    virtual void IsBhkNiCollisionObject();   // slot 21
    virtual void IsBhkBlendCollisionObject();   // slot 22
    virtual void IsBhkRigidBody();   // slot 23
    virtual void IsBhkLimitedHingeConstraint();   // slot 24
    virtual void IsbhkNPCollisionObject();   // slot 25
    virtual void CreateClone();   // slot 26
    virtual void LoadBinary();   // slot 27
    virtual void LinkObject();   // slot 28
    virtual void RegisterStreamables();   // slot 29
    virtual void SaveBinary();   // slot 30
    virtual void IsEqual();   // slot 31
    virtual void ProcessClone();   // slot 32
    virtual void PostLinkObject();   // slot 33
    virtual void StreamCanSkip();   // slot 34
    virtual void GetStreamableRTTI();   // slot 35
    virtual void GetBlockAllocationSize();   // slot 36
    virtual void GetGroup();   // slot 37
    virtual void SetGroup();   // slot 38
    virtual void IsNiControllerManager();   // slot 39
    virtual void SetSceneGraphObject();   // slot 40
    virtual void UpdateWorldData();   // slot 41
    virtual void Initialize();   // slot 42
    virtual void Convert();   // slot 43
    virtual void LockMotionImpl();   // slot 44
    virtual void CreateInstance();   // slot 45
    virtual void AddToWorld();   // slot 46
    virtual void RemoveFromWorld();   // slot 47
    virtual void SetCollisionFilterInfo(CFilter aFilter);   // slot 48 (+0x180)

    hknpBSWorld* bhkNPCollisionObject_GetWorld();   // bhkNPCollisionObject::AccessWorld
    CFilter bhkNPCollisionObject_GetCollisionFilterInfo() const;   // bhkNPCollisionObject::GetCollisionFilterInfo
    bool CheckGoodPos(const NiPoint3& arPos, const CheckGoodType& arCheck, bool abTolerant);
};

enum PTYPE { PTYPE_DISMOUNT = 0x2a };   // package procedure type (only the value used here is named)
enum PACK_TARG_TYPE { PACK_TARG_REFERENCE = 0 };   // package target type (only the value used here is named)

class PackageLocation
{
public:
    PackageLocation();
    virtual ~PackageLocation();
    void SetLocReference(TESObjectREFR* apRef);

    uint64_t unknown08;   // 0x8
    uint64_t unknown10;   // 0x10
    uint64_t unknown18;   // 0x18
    uint64_t unknown20;   // 0x20
};

class PackageTarget
{
public:
    PackageTarget();
    ~PackageTarget();
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    uint64_t unknown00;   // 0x0
    uint64_t unknown08;   // 0x8
    uint64_t unknown10;   // 0x10
};

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLoc);
    void SetPackageTarget(PackageTarget* apTarget);
    void CopyAllFlags(TESPackage* apPackage);

    uint64_t unknown00;   // 0x0
    uint64_t SourceFiles_pArray;   // 0x8
    uint64_t unknown10;   // 0x10
    uint64_t unknown18;   // 0x18
    unsigned int uiPackFlags;   // 0x20
    unsigned int unknown24;   // 0x24
    uint64_t unknown28;   // 0x28
    uint64_t pPackData;   // 0x30
    uint64_t pPackLoc;   // 0x38
    PackageTarget* pPackTarget;   // 0x40
    PackageTarget* GetPackTarget() const { return pPackTarget; }   // stand-in accessor (the target is read before the handle is built)
    uint64_t pIdleCollection;   // 0x48
    uint64_t unknown050;   // 0x50
    uint64_t unknown058;   // 0x58
    uint64_t packConditions_pHead;   // 0x60
    uint64_t pCombatStyle;   // 0x68
    uint64_t pOwnerQuest;   // 0x70
    uint64_t OnBegin_pIdle;   // 0x78
    uint64_t unknown080;   // 0x80
    uint64_t unknown088;   // 0x88
    uint64_t OnEnd_pIdle;   // 0x90
    uint64_t unknown098;   // 0x98
    uint64_t unknown0a0;   // 0xa0
    uint64_t OnChange_pIdle;   // 0xa8
    uint64_t unknown0b0;   // 0xb0
    uint64_t unknown0b8;   // 0xb8
    int eProcedureType;   // 0xc0
};

class TESRace
{
public:
    uint64_t unknown000;   // 0x0
    uint64_t SourceFiles_pArray;   // 0x8
    uint64_t unknown010;   // 0x10
    uint64_t unknown018;   // 0x18
    uint64_t unknown020;   // 0x20
    uint64_t strFullName_StringData_pData;   // 0x28
    uint64_t unknown030;   // 0x30
    uint64_t unknown038;   // 0x38
    uint64_t unknown040;   // 0x40
    uint64_t unknown048;   // 0x48
    uint64_t pSpellData;   // 0x50
    uint64_t unknown058;   // 0x58
    uint64_t pFormSkin;   // 0x60
    uint64_t unknown068;   // 0x68
    uint64_t unknown070;   // 0x70
    uint64_t unknown078;   // 0x78
    uint64_t unknown080;   // 0x80
    uint64_t pKeywordsA;   // 0x88
    uint64_t unknown090;   // 0x90
    uint64_t unknown098;   // 0x98
    uint64_t spAttackDataMap_m_pObject;   // 0xa0
    uint64_t unknown0a8;   // 0xa8
    uint64_t pProperties;   // 0xb0
    uint64_t unknown0b8;   // 0xb8
    uint64_t unknown0c0;   // 0xc0
    uint64_t unknown0c8;   // 0xc8
    uint64_t unknown0d0;   // 0xd0
    uint64_t unknown0d8;   // 0xd8
    uint64_t unknown0e0;   // 0xe0
    uint64_t unknown0e8;   // 0xe8
    uint64_t unknown0f0;   // 0xf0
    uint64_t unknown0f8;   // 0xf8
    uint64_t unknown100;   // 0x100
    uint64_t unknown108;   // 0x108
    uint64_t unknown110;   // 0x110
    uint64_t unknown118;   // 0x118
    uint64_t unknown120;   // 0x120
    uint64_t unknown128;   // 0x128
    uint64_t unknown130;   // 0x130
    uint64_t unknown138;   // 0x138
    uint64_t unknown140;   // 0x140
    uint64_t unknown148;   // 0x148
    uint64_t unknown150;   // 0x150
    uint64_t unknown158;   // 0x158
    uint64_t unknown160;   // 0x160
    uint64_t unknown168;   // 0x168
    uint64_t unknown170;   // 0x170
    uint64_t unknown178;   // 0x178
    uint64_t Data_fHeight;   // 0x180
    uint64_t unknown188;   // 0x188
    uint64_t unknown190;   // 0x190
    uint64_t unknown198;   // 0x198
    uint64_t unknown1a0;   // 0x1a0
    uint64_t unknown1a8;   // 0x1a8
    uint64_t unknown1b0;   // 0x1b0
    uint64_t unknown1b8;   // 0x1b8
    uint64_t unknown1c0;   // 0x1c0
    uint64_t unknown1c8;   // 0x1c8
    uint64_t unknown1d0;   // 0x1d0
    uint64_t unknown1d8;   // 0x1d8
    uint64_t unknown1e0;   // 0x1e0
    NiPoint3 kDismountOffset;   // 0x1e8
};

class AIProcess
{
public:
    bool CalculateMountPosition(Actor& arActor, Actor& arMount, float afX, float afY, float afZ);
    bhkCharacterController* GetCharController();
    const NiPoint3& GetActorMountEntryPosition();   // AIProcess::GetActorMountEntryPosition
    void ComputeLastTimeProcessed();
    void StartMountDismountTimer();
    int QProcessLevel() const { return ucProcessLevel; }

    uint64_t pMiddleLow;   // 0x0
    uint64_t pMiddleHigh;   // 0x8
    uint64_t pHigh;   // 0x10
    uint64_t unknown18;   // 0x18
    TESPackage* pCurrentPackage;   // 0x20
    uint64_t CurrentPackage_pData;   // 0x28
    uint64_t unknown030;   // 0x30
    uint64_t unknown038;   // 0x38
    uint64_t unknown040;   // 0x40
    uint64_t unknown048;   // 0x48
    uint64_t unknown050;   // 0x50
    uint64_t pCachedValues;   // 0x58
    uint64_t unknown060;   // 0x60
    uint64_t ObjectList_m_item;   // 0x68
    uint64_t ObjectList_m_pkNext;   // 0x70
    uint64_t GenericLocationsList_m_item;   // 0x78
    uint64_t GenericLocationsList_m_pkNext;   // 0x80
    uint64_t pAcquireObject;   // 0x88
    uint64_t pSavedAcquireObject;   // 0x90
    uint64_t unknown098;   // 0x98
    uint64_t unknown0a0;   // 0xa0
    uint64_t pItemBeingUsed;   // 0xa8
    uint64_t unknown0b0;   // 0xb0
    uint64_t unknown0b8;   // 0xb8
    uint64_t unknown0c0;   // 0xc0
    uint64_t pTargetFormList;   // 0xc8
    uint64_t unknown0d0;   // 0xd0
    unsigned int hIdleTarget_iBits;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
};

// stand-in for the animation graph holder base at +0x48
class IAnimationGraphManagerHolder
{
public:
    virtual void vfunc000();   // slot 0
    virtual void NotifyAnimationGraphImpl();   // slot 1
    virtual void EventSuccessfullyProcessed();   // slot 2
    virtual void ModifyInitialAnimationStateImpl();   // slot 3
    virtual void GetAnimationGraphManagerImpl();   // slot 4
    virtual void SetAnimationGraphManagerImpl();   // slot 5
    virtual void PopulateGraphNodesToTarget();   // slot 6
    virtual void ConstructAnimationGraph();   // slot 7
    virtual void InitializeAnimationGraphVariables();   // slot 8
    virtual void SetupAnimEventSinks();   // slot 9
    virtual void DoFailedToLoadGraph();   // slot 10
    virtual void CreateAnimationChannels();   // slot 11
    virtual void PostCreateAnimationGraphManager();   // slot 12
    virtual void PostChangeAnimationManager();   // slot 13
    virtual void ShouldUpdateAnimation();   // slot 14
    virtual void GetGraphVariableCacheSize();   // slot 15
    virtual void vfunc080();   // slot 16
    virtual void vfunc088();   // slot 17
    virtual void vfunc090();   // slot 18
    virtual void vfunc098();   // slot 19
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, int& ariOut) const;   // slot 20 (+0xa0)
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint64_t unknown030;   // 0x30
    uint64_t unknown038;   // 0x38
    uint64_t unknown040;   // 0x40
    IAnimationGraphManagerHolder kGraphHolder;   // 0x48
    uint64_t unknown050;   // 0x50
    uint64_t unknown058;   // 0x58
    uint64_t unknown060;   // 0x60
    uint64_t pSinksA_pBuffer;   // 0x68
    uint64_t unknown070;   // 0x70
    uint64_t unknown078;   // 0x78
    uint64_t pPendingRegistersA_pBuffer;   // 0x80
    uint64_t unknown088;   // 0x88
    uint64_t unknown090;   // 0x90
    uint64_t pPendingUnregistersA_pBuffer;   // 0x98
    uint64_t unknown0a0;   // 0xa0
    uint64_t unknown0a8;   // 0xa8
    uint64_t unknown0b0;   // 0xb0
    uint64_t pParentCell;   // 0xb8
    uint64_t unknown0c0;   // 0xc0
    uint64_t unknown0c8;   // 0xc8
    uint64_t unknown0d0;   // 0xd0
    uint64_t unknown0d8;   // 0xd8
    uint64_t data_pObjectReference;   // 0xe0
    uint64_t unknown0e8;   // 0xe8
    uint64_t pLoadedData;   // 0xf0
    uint64_t pInventoryList;   // 0xf8
    uint64_t spExtraList_pPtr;   // 0x100
    uint64_t unknown108;   // 0x108

private:
    friend class Actor;
    static TESObjectREFR* pPlayerRefr;
};

class Actor : public TESObjectREFR
{
public:
    virtual void vfunc250();   // slot 74
    virtual void vfunc258();   // slot 75
    virtual void vfunc260();   // slot 76
    virtual void vfunc268();   // slot 77
    virtual void vfunc270();   // slot 78
    virtual void vfunc278();   // slot 79
    virtual void vfunc280();   // slot 80
    virtual void vfunc288();   // slot 81
    virtual void vfunc290();   // slot 82
    virtual void vfunc298();   // slot 83
    virtual void vfunc2a0();   // slot 84
    virtual void vfunc2a8();   // slot 85
    virtual void vfunc2b0();   // slot 86
    virtual void vfunc2b8();   // slot 87
    virtual void vfunc2c0();   // slot 88
    virtual void vfunc2c8();   // slot 89
    virtual void vfunc2d0();   // slot 90
    virtual void vfunc2d8();   // slot 91
    virtual void vfunc2e0();   // slot 92
    virtual void vfunc2e8();   // slot 93
    virtual void vfunc2f0();   // slot 94
    virtual void vfunc2f8();   // slot 95
    virtual void vfunc300();   // slot 96
    virtual void vfunc308();   // slot 97
    virtual void vfunc310();   // slot 98
    virtual void vfunc318();   // slot 99
    virtual void vfunc320();   // slot 100
    virtual void vfunc328();   // slot 101
    virtual void vfunc330();   // slot 102
    virtual void vfunc338();   // slot 103
    virtual void vfunc340();   // slot 104
    virtual void vfunc348();   // slot 105
    virtual void vfunc350();   // slot 106
    virtual void vfunc358();   // slot 107
    virtual void vfunc360();   // slot 108
    virtual void vfunc368();   // slot 109
    virtual void vfunc370();   // slot 110
    virtual void vfunc378();   // slot 111
    virtual void vfunc380();   // slot 112
    virtual void vfunc388();   // slot 113
    virtual void vfunc390();   // slot 114
    virtual void vfunc398();   // slot 115
    virtual void vfunc3a0();   // slot 116
    virtual void vfunc3a8();   // slot 117
    virtual void vfunc3b0();   // slot 118
    virtual void vfunc3b8();   // slot 119
    virtual void vfunc3c0();   // slot 120
    virtual void vfunc3c8();   // slot 121
    virtual void vfunc3d0();   // slot 122
    virtual void vfunc3d8();   // slot 123
    virtual void vfunc3e0();   // slot 124
    virtual void vfunc3e8();   // slot 125
    virtual void vfunc3f0();   // slot 126
    virtual void vfunc3f8();   // slot 127
    virtual void vfunc400();   // slot 128
    virtual void vfunc408();   // slot 129
    virtual void vfunc410();   // slot 130
    virtual void vfunc418();   // slot 131
    virtual void vfunc420();   // slot 132
    virtual void vfunc428();   // slot 133
    virtual void vfunc430();   // slot 134
    virtual void vfunc438();   // slot 135
    virtual void vfunc440();   // slot 136
    virtual void vfunc448();   // slot 137
    virtual void vfunc450();   // slot 138
    virtual void vfunc458();   // slot 139
    virtual void vfunc460();   // slot 140
    virtual void vfunc468();   // slot 141
    virtual void vfunc470();   // slot 142
    virtual void vfunc478();   // slot 143
    virtual void vfunc480();   // slot 144
    virtual void vfunc488();   // slot 145
    virtual void vfunc490();   // slot 146
    virtual void vfunc498();   // slot 147
    virtual void vfunc4a0();   // slot 148
    virtual void vfunc4a8();   // slot 149
    virtual void vfunc4b0();   // slot 150
    virtual void vfunc4b8();   // slot 151
    virtual void vfunc4c0();   // slot 152
    virtual void vfunc4c8();   // slot 153
    virtual void vfunc4d0();   // slot 154
    virtual void vfunc4d8();   // slot 155
    virtual void vfunc4e0();   // slot 156
    virtual void vfunc4e8();   // slot 157
    virtual void vfunc4f0();   // slot 158
    virtual void vfunc4f8();   // slot 159
    virtual void vfunc500();   // slot 160
    virtual void vfunc508();   // slot 161
    virtual void vfunc510();   // slot 162
    virtual void vfunc518();   // slot 163
    virtual void vfunc520();   // slot 164
    virtual void vfunc528();   // slot 165
    virtual void vfunc530();   // slot 166
    virtual void vfunc538();   // slot 167
    virtual void vfunc540();   // slot 168
    virtual void vfunc548();   // slot 169
    virtual void vfunc550();   // slot 170
    virtual void vfunc558();   // slot 171
    virtual void vfunc560();   // slot 172
    virtual void vfunc568();   // slot 173
    virtual void vfunc570();   // slot 174
    virtual void vfunc578();   // slot 175
    virtual void vfunc580();   // slot 176
    virtual void vfunc588();   // slot 177
    virtual void vfunc590();   // slot 178
    virtual void vfunc598();   // slot 179
    virtual void vfunc5a0();   // slot 180
    virtual void vfunc5a8();   // slot 181
    virtual void vfunc5b0();   // slot 182
    virtual void vfunc5b8();   // slot 183
    virtual void vfunc5c0();   // slot 184
    virtual void vfunc5c8();   // slot 185
    virtual void vfunc5d0();   // slot 186
    virtual void vfunc5d8();   // slot 187
    virtual void vfunc5e0();   // slot 188
    virtual void vfunc5e8();   // slot 189
    virtual void vfunc5f0();   // slot 190
    virtual void vfunc5f8();   // slot 191
    virtual void vfunc600();   // slot 192
    virtual void vfunc608();   // slot 193
    virtual void vfunc610();   // slot 194
    virtual void vfunc618();   // slot 195
    virtual void vfunc620();   // slot 196
    virtual void vfunc628();   // slot 197
    virtual void vfunc630();   // slot 198
    virtual void vfunc638();   // slot 199
    virtual void vfunc640();   // slot 200
    virtual void vfunc648();   // slot 201
    virtual void vfunc650();   // slot 202
    virtual void vfunc658();   // slot 203
    virtual void vfunc660();   // slot 204
    virtual void vfunc668();   // slot 205
    virtual void vfunc670();   // slot 206
    virtual void vfunc678();   // slot 207
    virtual void vfunc680();   // slot 208
    virtual void vfunc688();   // slot 209
    virtual void vfunc690();   // slot 210
    virtual void vfunc698();   // slot 211
    virtual void vfunc6a0();   // slot 212
    virtual void vfunc6a8();   // slot 213
    virtual void vfunc6b0();   // slot 214
    virtual void vfunc6b8();   // slot 215
    virtual void vfunc6c0();   // slot 216
    virtual void vfunc6c8();   // slot 217
    virtual void vfunc6d0();   // slot 218
    virtual void vfunc6d8();   // slot 219
    virtual void vfunc6e0();   // slot 220
    virtual void vfunc6e8();   // slot 221
    virtual void vfunc6f0();   // slot 222
    virtual void vfunc6f8();   // slot 223
    virtual void vfunc700();   // slot 224
    virtual void vfunc708();   // slot 225
    virtual void vfunc710();   // slot 226
    virtual void vfunc718();   // slot 227
    virtual void vfunc720();   // slot 228
    virtual void vfunc728();   // slot 229
    virtual void vfunc730();   // slot 230
    virtual void vfunc738();   // slot 231
    virtual void vfunc740();   // slot 232
    virtual void vfunc748();   // slot 233
    virtual void vfunc750();   // slot 234
    virtual void vfunc758();   // slot 235
    virtual void vfunc760();   // slot 236
    virtual void vfunc768();   // slot 237
    virtual void vfunc770();   // slot 238
    virtual void vfunc778();   // slot 239
    virtual void vfunc780();   // slot 240
    virtual void vfunc788();   // slot 241
    virtual void vfunc790();   // slot 242
    virtual void vfunc798();   // slot 243
    virtual void vfunc7a0();   // slot 244
    virtual void vfunc7a8();   // slot 245
    virtual void vfunc7b0();   // slot 246
    virtual void vfunc7b8();   // slot 247
    virtual void vfunc7c0();   // slot 248
    virtual void vfunc7c8();   // slot 249
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abFirst, bool abSecond, bool abThird);   // slot 250 (+0x7d0)

    bool IsOnMount() const;
    bool GetMount(NiPointer<Actor>& arspMount) const;
    bool IsDismountable();
    bool IsPassengerOnMount() const;
    ActorMover* GetCurrentActorMover() const;
    bool InitiateDismountPackage();

    bool GetBit(unsigned int auiBitNumber) const { return ((uiFlags >> auiBitNumber) & 1) != 0; }   // stand-in flag accessor
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->QProcessLevel() : -1; }

    uint64_t unknown110;   // 0x110
    uint64_t pPostUpdateDispelList;   // 0x118
    uint64_t unknown120;   // 0x120
    uint64_t unknown128;   // 0x128
    uint64_t unknown130;   // 0x130
    uint64_t unknown138;   // 0x138
    uint64_t unknown140;   // 0x140
    uint64_t unknown148;   // 0x148
    uint64_t unknown150;   // 0x150
    uint64_t unknown158;   // 0x158
    uint64_t unknown160;   // 0x160
    uint64_t unknown168;   // 0x168
    uint64_t unknown170;   // 0x170
    uint64_t unknown178;   // 0x178
    uint64_t unknown180;   // 0x180
    uint64_t unknown188;   // 0x188
    uint64_t unknown190;   // 0x190
    uint64_t unknown198;   // 0x198
    uint64_t unknown1a0;   // 0x1a0
    uint64_t unknown1a8;   // 0x1a8
    uint64_t unknown1b0;   // 0x1b0
    uint64_t unknown1b8;   // 0x1b8
    uint64_t unknown1c0;   // 0x1c0
    uint64_t unknown1c8;   // 0x1c8
    uint64_t unknown1d0;   // 0x1d0
    uint64_t unknown1d8;   // 0x1d8
    uint64_t unknown1e0;   // 0x1e0
    uint64_t pPendingRegistersA_pBuffer;   // 0x1e8
    uint64_t unknown1f0;   // 0x1f0
    uint64_t unknown1f8;   // 0x1f8
    uint64_t unknown200;   // 0x200
    uint64_t unknown208;   // 0x208
    uint64_t unknown210;   // 0x210
    uint64_t unknown218;   // 0x218
    uint64_t unknown220;   // 0x220
    uint64_t pSinksA_pBuffer;   // 0x228
    uint64_t unknown230;   // 0x230
    uint64_t unknown238;   // 0x238
    uint64_t unknown240;   // 0x240
    uint64_t unknown248;   // 0x248
    uint64_t unknown250;   // 0x250
    uint64_t unknown258;   // 0x258
    uint64_t unknown260;   // 0x260
    uint64_t unknown268;   // 0x268
    uint64_t unknown270;   // 0x270
    uint64_t unknown278;   // 0x278
    uint64_t unknown280;   // 0x280
    uint64_t unknown288;   // 0x288
    uint64_t unknown290;   // 0x290
    uint64_t unknown298;   // 0x298
    uint64_t unknown2a0;   // 0x2a0
    uint64_t unknown2a8;   // 0x2a8
    uint64_t pPendingUnregistersA_pBuffer;   // 0x2b0
    uint64_t unknown2b8;   // 0x2b8
    uint64_t unknown2c0;   // 0x2c0
    uint64_t unknown2c8;   // 0x2c8
    uint64_t unknown2d0;   // 0x2d0
    uint64_t unknown2d8;   // 0x2d8
    uint64_t unknown2e0;   // 0x2e0
    uint64_t unknown2e8;   // 0x2e8
    uint64_t pEditorLocForm;   // 0x2f0
    uint64_t pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
    uint64_t pActorMover;   // 0x308
    uint64_t pSpeakingAnimArchType;   // 0x310
    uint64_t spMovementController_pPtr;   // 0x318
    uint64_t pInitialPackage;   // 0x320
    uint64_t pCombatController;   // 0x328
    uint64_t pVendorFaction;   // 0x330
    uint64_t AVStorage_BaseValuesA_pBuffer;   // 0x338
    uint64_t unknown340;   // 0x340
    uint64_t unknown348;   // 0x348
    uint64_t AVStorage_ModifiersA_pBuffer;   // 0x350
    uint64_t unknown358;   // 0x358
    uint64_t unknown360;   // 0x360
    uint64_t unknown368;   // 0x368
    uint64_t pExclusiveBranch;   // 0x370
    uint64_t unknown378;   // 0x378
    uint64_t unknown380;   // 0x380
    uint64_t unknown388;   // 0x388
    uint64_t unknown390;   // 0x390
    uint64_t unknown398;   // 0x398
    uint64_t unknown3a0;   // 0x3a0
    uint64_t unknown3a8;   // 0x3a8
    uint64_t unknown3b0;   // 0x3b0
    uint64_t unknown3b8;   // 0x3b8
    uint64_t unknown3c0;   // 0x3c0
    uint64_t unknown3c8;   // 0x3c8
    uint64_t unknown3d0;   // 0x3d0
    uint64_t unknown3d8;   // 0x3d8
    uint64_t unknown3e0;   // 0x3e0
    uint64_t unknown3e8;   // 0x3e8
    uint64_t unknown3f0;   // 0x3f0
    uint64_t unknown3f8;   // 0x3f8
    uint64_t unknown400;   // 0x400
    uint64_t pCastPowerItems;   // 0x408
    uint64_t pSelectedPower;   // 0x410
    TESRace* pRace;   // 0x418
    uint64_t pPerks;   // 0x420
    uint64_t spBiped_pPtr;   // 0x428
    uint64_t unknown430;   // 0x430
    unsigned int PerkArrayLock_uiLock;   // 0x438
    unsigned int uiFlags;   // 0x43c
    uint64_t unknown440;   // 0x440
    uint64_t unknown448;   // 0x448
    uint64_t unknown450;   // 0x450
    uint64_t unknown458;   // 0x458
    uint64_t unknown460;   // 0x460
    uint64_t unknown468;   // 0x468
    uint64_t unknown470;   // 0x470
    uint64_t unknown478;   // 0x478
    uint64_t unknown480;   // 0x480
    uint64_t unknown488;   // 0x488
};


class PlayerCharacter : public Actor
{
public:
    void SetAIControlledFromPosition(bool abControlled);
};

extern NiPointer<PlayerCharacter> pPlayer;

class RefrInteraction
{
public:
    static void ClearAllInteractions(TESObjectREFR& arRef);
};

namespace TESAudio
{
    BGSSoundDescriptorForm* GetNoActivationSound();
}

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abForce);
}

// src: PC_PDB_2019 0x140db5740
bool Actor::InitiateDismountPackage()
{
    bool bResult = false;
    if (IsOnMount() && !GetBit(3))
    {
        if (GetProcessLevel() > 1)
        {
            RefrInteraction::ClearAllInteractions(*this);
        }
        else
        {
            NiPointer<Actor> spmount;
            if (GetMount(spmount))
            {
                bResult = spmount->IsDismountable();
                if (bResult)
                {
                    if (!(S93_Actor & 1))
                    {
                        S93_Actor |= 1;
                        new (&fsjumpStateSC) BSFixedString("bInJumpState");
                        atexit(&atexit_Actor_InitiateDismountPackage_fsjumpStateSC);
                    }
                    int ijumpState = 0;
                    if (kGraphHolder.GetGraphVariableImpl(fsjumpStateSC, ijumpState))
                        bResult = ijumpState == 0;
                    if (bResult)
                    {
                        if (this == pPlayerRefr && !IsPassengerOnMount())
                        {
                            NiPoint3 offset = spmount->pRace->kDismountOffset;   // offset copied by value
                            pCurrentProcess->CalculateMountPosition(*this, *spmount, offset.x, offset.y, offset.z);
                            bhkCharacterController* pcontroller = pCurrentProcess->GetCharController();
                            if (pcontroller)
                            {
                                BSWorldWriteScope worldScope(pcontroller->bhkNPCollisionObject_GetWorld());
                                bhkCharacterController::CheckGoodType checkGoodType;
                                checkGoodType.bCheckDangerous = this != pPlayerRefr;
                                checkGoodType.bCheckActors = false;
                                checkGoodType.bCheckGround = true;
                                checkGoodType.bCheckEnvironment = true;
                                checkGoodType.bCheckHitTolerance = true;
                                CFilter filter = pcontroller->bhkNPCollisionObject_GetCollisionFilterInfo();
                                bool bRestoreNoCollision;   // assigned on each path
                                if (filter.GetLayer() == 0x1e)
                                    bRestoreNoCollision = filter.QNoCollision();
                                else
                                    bRestoreNoCollision = false;
                                filter.SetNoCollision(false);
                                pcontroller->SetCollisionFilterInfo(filter);
                                bResult = pcontroller->CheckGoodPos(pCurrentProcess->GetActorMountEntryPosition(), checkGoodType, true);
                                if (bRestoreNoCollision)
                                {
                                    filter.SetNoCollision(true);
                                    pcontroller->SetCollisionFilterInfo(filter);
                                }
                                if (!bResult && this == pPlayerRefr)
                                    UIUtils::PlayMenuSound(TESAudio::GetNoActivationSound(), true);
                            }
                        }
                        if (bResult)
                        {
                            MemoryContextScope contextScope(0x6d);
                            if (this == pPlayer)
                            {
                                pPlayer->GetCurrentActorMover()->IsPathingComplete();
                                pPlayer->SetAIControlledFromPosition(true);
                            }
                            TESPackage* ppackage = TESPackage::CreatePackage(PTYPE_DISMOUNT);
                            ppackage->uiPackFlags &= ~6u;
                            PackageLocation loc;
                            loc.SetLocReference(this);
                            ppackage->SetPackageLocation(&loc);
                            PackageTarget target;
                            ppackage->SetPackageTarget(&target);
                            ppackage->eProcedureType = 0x16;
                            ppackage->pPackTarget->SetTargType(PACK_TARG_REFERENCE);
                            ppackage->GetPackTarget()->SetTargReference(spmount->GetHandle());
                            if (pCurrentProcess->pCurrentPackage)
                                ppackage->CopyAllFlags(pCurrentProcess->pCurrentPackage);
                            pCurrentProcess->ComputeLastTimeProcessed();
                            PutCreatedPackage(ppackage, true, true, false);
                            uiFlags |= 8;
                            if (GetProcessLevel() <= 1 && GetProcessLevel() >= 0)
                                pCurrentProcess->StartMountDismountTimer();
                        }
                    }
                }
                bResult = true;
            }
        }
    }
    return bResult;
}
