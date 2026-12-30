// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>
#include "shared/DynamicMemoryManagementPol.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "types/InputEvent.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/ButtonHintBar.h"
#include "types/TESLoadScreen.h"
#include "types/BGSLocation.h"
#include "NiAVObject.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSMaterialSwap.h"

// @f4 0x141297770  game/interface/menus/LoadingMenu.cpp:807
namespace ns_LoadingMenu_HandleEvent_ButtonEvent {
// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

// One button of a device: the device, the id, its value and how long it has been held.
class ButtonEvent
{
public:
    virtual void Slot0();
    virtual void HasIDCode();
    virtual const BSFixedString* GetUserEvent() const;

    unsigned int device;            // 0x08
    unsigned int _DeviceID;             // 0x0C
    void* unk10;                    // 0x10
    InputEvent* pNext;                    // 0x18
    unsigned int uiTimeCode;             // 0x20
    unsigned int eHandled;             // 0x24
    void* strUserEvent_pData;                    // 0x28
    unsigned int id;                // 0x30
    unsigned int unk34;             // 0x34
    float fValue;                   // 0x38
    float fHeldDownSecs;            // 0x3C
};

// An entry of the model database: its state is in the top three bits of its flags.
struct ModelEntry
{
    enum
    {
        kStateMask = 0x70000000,
        kStateLoading = 0x30000000,
        kStateLoaded = 0x40000000
    };

    void* unk00;                    // 0x00
    unsigned int unk08;             // 0x08
    unsigned int uiFlags;           // 0x0C
    void* unk10;                    // 0x10
    void* unk18;                    // 0x18
    void* pObject;                  // 0x20

    bool IsLoadingOrLoaded() const
    {
        const unsigned int uiState = uiFlags & kStateMask;
        return uiState - kStateLoading == 0 || uiState - kStateLoading == kStateLoaded - kStateLoading;
    }
};

// The head of a menu, a class of its own so that the menu's base below does not start at offset 0.
class IMenu
{
public:
    virtual void Slot0();

    void* unk08;                    // 0x08
};

class LoadingMenu;

// The part of the menu that receives the input events.
class GameMenuBase
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    void* unk08;                    // 0x08
    void* unk10;                    // 0x10
    void* unk18;                    // 0x18
    void* MenuObj_pObjectInterface;                    // 0x20
    void* unk28;                    // 0x28
    void* MenuObj_mValue;                    // 0x30
    void* MenuObj_DataAux;                    // 0x38
    void* pUIMovie_pObject;                    // 0x40
    void* CustomRendererName_pData;                    // 0x48
    void* MenuName_pData;                    // 0x50
    void* unk58;                    // 0x58
    void* unk60;                    // 0x60
    void* unk68;                    // 0x68
    void* ShaderFXObjectsA_pBuffer;                    // 0x70
    void* unk78;                    // 0x78
    void* unk80;                    // 0x80
    BSGFxShaderFXTarget* pFilterHolder__Myptr;                    // 0x88
    ButtonHintBar* pButtonHintBar_mc__Myptr;                    // 0x90
    void* CachedColorFXInfosA_pBuffer;                    // 0x98
    void* unkA0;                    // 0xA0
    void* unkA8;                    // 0xA8
    void* CachedBackgroundFXInfosA_pBuffer;                    // 0xB0
    void* unkB8;                    // 0xB8
    void* unkC0;                    // 0xC0
    void* unkC8;                    // 0xC8
    void* MenuHUDMode_AlignedBuffer;                    // 0xD0
    void* unkD8;                    // 0xD8
    void* unkE0;                    // 0xE0
    void* unkE8;                    // 0xE8
    void* unkF0;                    // 0xF0
    void* unkF8;                    // 0xF8
    void* unk100;                   // 0x100
    ModelEntry* hForegroundModel;   // 0x108
};

class LoadingMenu : public IMenu, public GameMenuBase
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

protected:
    void ToggleHoloMode();
    void AdjustZoom(float a_delta);
};

extern unsigned int UserEvents_QXButton_local_static_guard;      // guard of XButtonStr
extern BSFixedString UserEvents_QXButton_XButtonStr;     // XButtonStr
extern void atexit_UserEvents_QXButton_XButtonStr();            // destructor of XButtonStr
extern unsigned int UserEvents_QLTrigger_local_static_guard;      // guard of LTriggerStr
extern BSFixedString UserEvents_QLTrigger_LTriggerStr;     // LTriggerStr
extern void atexit_UserEvents_QLTrigger_LTriggerStr();            // destructor of LTriggerStr
extern unsigned int UserEvents_QRTrigger_local_static_guard;      // guard of RTriggerStr
extern BSFixedString UserEvents_QRTrigger_RTriggerStr;     // RTriggerStr
extern void atexit_UserEvents_QRTrigger_RTriggerStr();            // destructor of RTriggerStr
extern bool LoadingMenu_bTestingLoadingMenu_S;
extern float fLoadingModel_TriggerZoomSpeed_uValue_str;

// src: PC_PDB_2019 0x141297770
void LoadingMenu::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->device == 2)
    {
        // Q14: initialisation of the local static XButtonStr, written out.
        unsigned int flags = UserEvents_QXButton_local_static_guard;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            UserEvents_QXButton_local_static_guard = flags;
            new (&UserEvents_QXButton_XButtonStr) BSFixedString("XButton");
            atexit(atexit_UserEvents_QXButton_XButtonStr);
        }
        if (apEvent->GetUserEvent()->pData == UserEvents_QXButton_XButtonStr.pData && apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
        {
            // Q14: the handle is read again through its address, as a resource handle does on every access.
            ModelEntry** ppEntry = &hForegroundModel;
            ModelEntry* pEntry = hForegroundModel;
            if (pEntry && pEntry->IsLoadingOrLoaded())
            {
                if ((*ppEntry)->pObject)
                    ToggleHoloMode();
            }
        }

        // Q14: initialisation of the local static LTriggerStr, written out.
        flags = UserEvents_QLTrigger_local_static_guard;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            UserEvents_QLTrigger_local_static_guard = flags;
            new (&UserEvents_QLTrigger_LTriggerStr) BSFixedString("LTrigger");
            atexit(atexit_UserEvents_QLTrigger_LTriggerStr);
        }
        if (apEvent->GetUserEvent()->pData == UserEvents_QLTrigger_LTriggerStr.pData && apEvent->fValue != 0.0f && apEvent->fHeldDownSecs >= 0.0f)
        {
            AdjustZoom(-fLoadingModel_TriggerZoomSpeed_uValue_str);
        }
        else
        {
            // Q14: initialisation of the local static RTriggerStr, written out.
            flags = UserEvents_QRTrigger_local_static_guard;
            if ((flags & 1) == 0)
            {
                flags |= 1;
                UserEvents_QRTrigger_local_static_guard = flags;
                new (&UserEvents_QRTrigger_RTriggerStr) BSFixedString("RTrigger");
                atexit(atexit_UserEvents_QRTrigger_RTriggerStr);
            }
            if (apEvent->GetUserEvent()->pData == UserEvents_QRTrigger_RTriggerStr.pData && apEvent->fValue != 0.0f && apEvent->fHeldDownSecs >= 0.0f)
                AdjustZoom(fLoadingModel_TriggerZoomSpeed_uValue_str);
        }
    }

    if (LoadingMenu_bTestingLoadingMenu_S && apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        if ((apEvent->device == 0 && apEvent->id == 9) || (apEvent->device == 2 && apEvent->id == 0x2000))
            LoadingMenu_bTestingLoadingMenu_S = false;
    }
    const_cast<ButtonEvent*>(apEvent)->eHandled = 2;
}
}   // namespace ns_LoadingMenu_HandleEvent_ButtonEvent

// @f4 0x1412985d0  game/interface/menus/LoadingMenu.cpp:521
namespace ns_LoadingMenu_SendLoadingText {

// The dynamic array on a heap block: the block (with the buffer and its capacity) first, then the number of items
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(uint32_t auiIndex, uint32_t auiCount);     // 0x14129bdd0

    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

// Source of random numbers.
namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);     // 0x141b12c80
}

// A value passed to a Flash movie: a type and, for objects, the interface that owns it.
namespace Scaleform { namespace GFx {
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Int = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10
    };

    // The part of the movie that owns the objects handed out to the game.
    struct ObjectInterface
    {
        bool Invoke(void* apObject, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs, bool abIsDisplayObject);
        void ObjectRelease(Value* apValue, void* apObject);
    };

    Value() : pObjectInterface(nullptr), type(VT_Undefined) {}
    ~Value() { ChangeType(VT_Undefined); }

    // Bit 6 of the type says that the movie still holds the object and must release it.
    void ChangeType(ValueType auiType)
    {
        if ((bool)((type >> 6) & 1))
        {
            pObjectInterface->ObjectRelease(this, value.pObj);
            pObjectInterface = nullptr;
        }
        type = auiType;
    }

    void SetInt(int aiValue)
    {
        ChangeType(VT_Int);
        value.i = aiValue;
    }

    void SetNumber(double afValue)
    {
        ChangeType(VT_Number);
        value.f = afValue;
    }

    void SetString(const char* apchValue)
    {
        ChangeType(VT_String);
        value.pch = apchValue;
    }

    bool IsDisplayObject() const { return (type & 0x8F) == VT_DisplayObject; }

    ObjectInterface* pObjectInterface;   // 0x00
    unsigned int type;                   // 0x08
    unsigned int unk0C;                  // 0x0C
    union
    {
        double f;
        int i;
        const char* pch;
        void* pObj;
    } value;                             // 0x10
    void* unk18;                         // 0x18
};
}}

// The empty string a string without a buffer stands for.
extern const char str_empty;


template <class CharType, int aiBufferSize, class Allocator>
class BSStringT
{
public:
    BSStringT(const CharType* apchValue) : data(nullptr), length(0), capacity(0) { Set(apchValue); }
    ~BSStringT() {}

    bool Set(const CharType* apchValue, unsigned __int64 auiLength = 0);     // 0x140044040

    __forceinline unsigned int size() const { return length == 0xFFFF ? (unsigned int)strlen(data) : length; }

    __forceinline const CharType& operator[](unsigned __int64 auiIndex) const { return (data ? data : &str_empty)[auiIndex]; }

    __forceinline const CharType* c_str() const { return data ? data : &str_empty; }

    CharType* data;            // 0x00
    unsigned short length;     // 0x08
    unsigned short capacity;   // 0x0A
};

// The base of every menu: the movie it is drawn in and its input receiver.
class GameMenuBase
{
public:
    virtual ~GameMenuBase();

    void* unk08;                          // 0x08
    void* unk10;                          // 0x10
    void* unk18;                          // 0x18
    Scaleform::GFx::Value movie;          // 0x20
    void* pUIMovie_pObject;                          // 0x40
    void* CustomRendererName_pData;                          // 0x48
    void* MenuName_pData;                          // 0x50
    void* unk58;                          // 0x58
    void* unk60;                          // 0x60
    void* unk68;                          // 0x68
    void* ShaderFXObjectsA_pBuffer;                          // 0x70
    void* unk78;                          // 0x78
    void* unk80;                          // 0x80
    BSGFxShaderFXTarget* pFilterHolder__Myptr;                          // 0x88
    ButtonHintBar* pButtonHintBar_mc__Myptr;                          // 0x90
    void* CachedColorFXInfosA_pBuffer;                          // 0x98
    void* unkA0;                          // 0xA0
    void* unkA8;                          // 0xA8
    void* CachedBackgroundFXInfosA_pBuffer;                          // 0xB0
    void* unkB8;                          // 0xB8
    void* unkC0;                          // 0xC0
    void* unkC8;                          // 0xC8
    void* MenuHUDMode_AlignedBuffer;                          // 0xD0
    void* unkD8;                          // 0xD8
};


class ProcessObjectsLocal;
class LoadingMenu : public GameMenuBase
{
public:
protected:
    void SendLoadingText();

    BGSLocation* pLoadLocation;           // 0xE0
    TESLoadScreen* pArtScreen;            // 0xE8
    ProcessObjectsLocal* Upgrader;                       // 0xF0
    void* unkF8;                          // 0xF8
    BSTArray<TESLoadScreen*, BSTArrayHeapAllocator> ValidScreensA;   // 0x100
    void* hForegroundModel;               // 0x118
    NiAVObject* pZoomTarget;                    // 0x120
    void* unk128;                         // 0x128
    void* unk130;                         // 0x130
    void* unk138;                         // 0x138
    void* unk140;                         // 0x140
    void* unk148;                         // 0x148
    void* unk150;                         // 0x150
    void* unk158;                         // 0x158
    void* unk160;                         // 0x160
    void* unk168;                         // 0x168
    void* unk170;                         // 0x170
    void* unk178;                         // 0x178
    void* unk180;                         // 0x180
    void* unk188;                         // 0x188
    void* unk190;                         // 0x190
    unsigned int uiNumNonDefaultScreens;  // 0x198
    float fModelAggregateRotation;        // 0x19C
    float fModelMinAggregateRotation;     // 0x1A0
    float fModelMaxAggregateRotation;     // 0x1A4
    float fFrameTimeDelta;                // 0x1A8
    float CurrentZoom;                    // 0x1AC
    float MinZoom;                        // 0x1B0
    float MaxZoom;                        // 0x1B4
    float HorizontalBound;                // 0x1B8
    float VerticalBound;                  // 0x1BC
    float VerticalBoundOffset;            // 0x1C0
    float unk1C4;                         // 0x1C4
    float unk1C8;                         // 0x1C8
    float unk1CC;                         // 0x1CC
    float InitialRotation00;              // 0x1D0
    float InitialRotation01;              // 0x1D4
    float InitialRotation02;              // 0x1D8
    float InitialRotation10;              // 0x1DC
    float InitialRotation11;              // 0x1E0
    float InitialRotation12;              // 0x1E4
    float InitialRotation20;              // 0x1E8
    float InitialRotation21;              // 0x1EC
    float InitialRotation22;              // 0x1F0
    float unk1F4;                         // 0x1F4
    float unk1F8;                         // 0x1F8
    float unk1FC;                         // 0x1FC
    float CalcedPanMaximaX;               // 0x200
    float CalcedPanMaximaY;               // 0x204
    float CalcedPanMinimaX;               // 0x208
    float CalcedPanMinimaY;               // 0x20C
    unsigned __int64 LastAdvanceMovieTime;   // 0x210
    unsigned __int64 LastUserInteractTime;   // 0x218
    unsigned __int64 LastPanTime;            // 0x220
    unsigned __int64 LastRotationTime;       // 0x228
    unsigned __int64 LastZoomTime;           // 0x230
    void* hRotationSoundLoop;             // 0x238
    void* hZoomSoundLoop;                 // 0x240
    BGSModelMaterialSwap* pModelMaterialSwap;             // 0x248
    float ModelInitialRotationX;          // 0x250
    float ModelInitialRotationY;          // 0x254
    float ModelInitialRotationZ;          // 0x258
    float ModelTranslationOffsetX;        // 0x25C
    float ModelTranslationOffsetY;        // 0x260
    float ModelTranslationOffsetZ;        // 0x264
    float ModelScale;                     // 0x268
    unsigned int NumFrames;               // 0x26C
    bool bLoadingIntoInterior;            // 0x270
};

extern bool bUseAllNonDefaultLoadScreensFirst_uValue_str;
extern void* pPlayer_2;                 // the player
extern unsigned int LoadingMenu_uiLoadGameLevel;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;
extern const float real_3f800000;           // 1.0f

// src: PC_PDB_2019 0x1412985d0
void LoadingMenu::SendLoadingText()
{
    TESLoadScreen* pScreen = nullptr;
    Scaleform::GFx::Value params[3];
    Scaleform::GFx::Value LvlParams[2];
    if (pArtScreen)
    {
        if (!bLoadingIntoInterior)
            pScreen = pArtScreen;
        uiNumNonDefaultScreens = 0;
    }
    else if (ValidScreensA.size)
    {
        const unsigned int uiIndex = BSRandom::UnsignedInt(uiNumNonDefaultScreens ? uiNumNonDefaultScreens : ValidScreensA.size);
        if (!bLoadingIntoInterior)
            pScreen = ValidScreensA[uiIndex];
        ValidScreensA.Remove(uiIndex, 1);
        if (uiNumNonDefaultScreens)
        {
            if (bUseAllNonDefaultLoadScreensFirst_uValue_str)
                --uiNumNonDefaultScreens;
            else
                uiNumNonDefaultScreens = 0;
        }
    }

    if (pScreen)
    {
        const unsigned int uiFormID = pScreen->iFormID;
        params[0].SetInt(uiFormID % 10000u);
        params[1].SetString(pScreen->GetFormEditorID());
        BSStringT<char, -1, DynamicMemoryManagementPol> loadText(pScreen->GetLoadingText());
        for (unsigned int i = 0; i < loadText.size(); ++i)
        {
            if (loadText[i] == '\r')
            {
                char* __restrict pBuf = loadText.data;
                const unsigned __int64 uiPos = i;
                if (pBuf && uiPos < loadText.size())
                    pBuf[uiPos] = ' ';
            }
        }
        // The buffer's address is kept until the movie has read it.
        char* __restrict pData = loadText.data;

        params[2].SetString(loadText.c_str());
        movie.pObjectInterface->Invoke(movie.value.pObj, nullptr, "SetLoadingText", params, 3, movie.IsDisplayObject());
        if (pData)
            MemoryManager::Instance().Deallocate(pData, false);
    }

    if (pPlayer_2)
    {
        LvlParams[0].SetInt(LoadingMenu_uiLoadGameLevel);
        float fRatio = LoadingMenu_fLoadGameLevelProgress / LoadingMenu_fLoadGameLevelThreshold;
        if (fRatio > 1.0f)
            fRatio = 1.0f;
        else if (fRatio < 0.0f)
            fRatio = 0.0f;
        const double dRatio = fRatio;
        LvlParams[1].SetNumber(dRatio);
        movie.pObjectInterface->Invoke(movie.value.pObj, nullptr, "SetLevel", LvlParams, 2, movie.IsDisplayObject());
    }
}
}   // namespace ns_LoadingMenu_SendLoadingText

// @f4 0x1412993a0  game/interface/menus/LoadingMenu.cpp:1169
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_LoadingMenu_InitModel {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class NiAVObject;
class NiMatrix3;

namespace BSTextureDB {
class QueuedHandles;
}
namespace Interface3D {
class Renderer;
}

class NiPoint4 {
public:
  float x, y, z, w;
  void SetPoint(float afX, float afY, float afZ, float afW) {
    x = afX;
    y = afY;
    z = afZ;
    w = afW;
  }
  NiPoint4 &operator=(const NiPoint4 &arRhs) {
    SetPoint(arRhs.x, arRhs.y, arRhs.z, arRhs.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
  NiMatrix3() {}
  void FromEulerAnglesXYZ(float afX, float afY, float afZ);
};
struct NiTransform {
  NiMatrix3 Rotate;
  NiPoint3 Translate;
  float fScale;
};
struct NiBound {
  NiPoint3 Center;
  float fRadius;
};

class NiAVObject : public NiRefObject {
public:
  virtual void GetRTTI(); virtual void v03(); virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
  virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
  virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
  virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
  virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
  virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate();
  virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled();
  virtual NiAVObject *GetObjectByName(const BSFixedString &arName);
  unsigned char pad10[0x20];
  NiTransform Local;
  NiTransform World;
  NiBound WorldBound;
};
class NiNode : public NiAVObject {};


struct ModelEntry {
  unsigned char pad00[0xc];
  unsigned int uiFlags;
  unsigned char pad10[0x10];
  NiPointer<NiNode> data;
};
struct ModelHandle {
  ModelEntry *pEntry;
  enum STATE { STATE_LOADED = 0x30000000, STATE_PROCESSED = 0x40000000 };
  STATE QState() const { return static_cast<STATE>(pEntry->uiFlags & 0x70000000); }
  bool IsLoaded() const {
    if (!pEntry)
      return false;
    STATE eState = QState();
    return eState == STATE_LOADED || eState == STATE_PROCESSED;
  }
};

struct BGSModelMaterialSwap {
  unsigned char pad00[0x30];
  BGSMaterialSwap *pSwap;
  float fColorRemappingIndex;
  static void Apply(NiAVObject *apObject, const BGSMaterialSwap *apSwap, float afColorIndex, float afDefault,
                    BSTextureDB::QueuedHandles *apHandles);
};
class ProcessObjectsCheck {
public:
  unsigned char pad00[8];
  bool bStarted;
  unsigned char pad09[7];
  bool CheckFinished();
};
class Main {
public:
  static bool UpgradeTexturesAndCheck(ProcessObjectsCheck &arCheck);
};
class BackgroundScreenModel {
public:
  void SetAttachedArtObject(NiAVObject *apObject);
  Interface3D::Renderer *GetRenderer();
};
class bhkNPCollisionObject {
public:
  static void ResetSim(NiAVObject *apObject, bool abRecurse);
};

class LoadingMenu {
public:
  unsigned char pad000[0xf0];
  ProcessObjectsCheck Upgrader;
  unsigned char pad100[0x18];
  ModelHandle hForegroundModel;
  NiAVObject *pZoomTarget;
  unsigned char pad128[0x8c];
  float MaxZoom;
  float HorizontalBound;
  float VerticalBound;
  float VerticalBoundOffset;
  unsigned char pad1c4[0xc];
  NiMatrix3 InitialRotation;
  float CalcedPanMaximaX;
  float CalcedPanMaximaY;
  float CalcedPanMinimaX;
  float CalcedPanMinimaY;
  unsigned char pad210[0x38];
  const BGSModelMaterialSwap *pModelMaterialSwap;
  NiPoint3 ModelInitialRotation;
  NiPoint3 ModelTranslationOffset;
  float ModelScale;
  unsigned char pad26c[0x11];
  bool ModelRequested;

protected:
  void InitModel();
};

inline float NiMax(float afA, float afB) { return afA > afB ? afA : afB; }
inline float NiMin(float afA, float afB) { return afA < afB ? afA : afB; }
struct GeometryBounds {
  float &HorizontalBoundX;
  float &HorizontalBoundY;
  float &minZ;
  float &maxZ;
};
struct ScreenEdgeTest {
  NiPoint3 &testPt;
  LoadingMenu *pThis;
  Interface3D::Renderer *&plmr;
  ScreenEdgeTest(NiPoint3 &arPt, LoadingMenu *apThis, Interface3D::Renderer *&arpRenderer)
      : testPt(arPt), pThis(apThis), plmr(arpRenderer) {}
};

extern void BSVisit_TraverseScenegraphGeometries_lambda_b09249c7(NiAVObject *apObject, GeometryBounds &arFunc);
extern float BinarySearch_lambda_73a52c3e(float afMin, float afMax, float afTolerance, const ScreenEdgeTest &arTest);
extern float BinarySearch_lambda_bb8dd456(float afMin, float afMax, float afTolerance, const ScreenEdgeTest &arTest);
extern float BinarySearch_lambda_b87e4430(float afMin, float afMax, float afTolerance, const ScreenEdgeTest &arTest);
extern float BinarySearch_lambda_2158f985(float afMin, float afMax, float afTolerance, const ScreenEdgeTest &arTest);
extern void ProcessObjectsCheck_Set(ProcessObjectsCheck *self, void *apObject);
extern void LoadingMenu_InitLighting(LoadingMenu *self);

extern NiPointer<NiNode> LoadingMenu_spModel;
extern BackgroundScreenModel *BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern BSFixedString LoadingMenuZoomTargetName;

// src: PC_PDB_2019 0x1412993a0
void LoadingMenu::InitModel() {
  LoadingMenu_spModel = hForegroundModel.IsLoaded() ? hForegroundModel.pEntry->data : NiPointer<NiNode>();
  if (ModelRequested && LoadingMenu_spModel) {
    if (!Upgrader.bStarted) {
      if (pModelMaterialSwap)
        BGSModelMaterialSwap::Apply(LoadingMenu_spModel, pModelMaterialSwap->pSwap, pModelMaterialSwap->fColorRemappingIndex,
                                    FLT_MAX, 0);
      ProcessObjectsCheck_Set(&Upgrader, LoadingMenu_spModel);
      Main::UpgradeTexturesAndCheck(Upgrader);
    }
    if (Upgrader.CheckFinished()) {
      NiMatrix3 mrot;
      mrot.FromEulerAnglesXYZ(ModelInitialRotation.x, ModelInitialRotation.y, ModelInitialRotation.z);
      InitialRotation = mrot;
      LoadingMenu_spModel->Local.Rotate = mrot;
      LoadingMenu_spModel->Local.fScale = fabsf(ModelScale);
      VerticalBound = 0.0f;
      VerticalBoundOffset = 0.0f;
      float HorizontalBoundX = 0.0f;
      float HorizontalBoundY = 0.0f;
      float minZ = FLT_MAX;
      float maxZ = -FLT_MAX;
      GeometryBounds bounds = {HorizontalBoundX, HorizontalBoundY, minZ, maxZ};
      BSVisit_TraverseScenegraphGeometries_lambda_b09249c7(LoadingMenu_spModel, bounds);
      HorizontalBound = HorizontalBoundX < HorizontalBoundY ? HorizontalBoundX : HorizontalBoundY;
      hForegroundModel.pEntry->data->Local.Translate = ModelTranslationOffset;
      BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel->SetAttachedArtObject(LoadingMenu_spModel);
      bhkNPCollisionObject::ResetSim(LoadingMenu_spModel, true);
      HorizontalBound = sqrtf(HorizontalBound);
      VerticalBound = (maxZ - minZ) * 0.5f;
      VerticalBoundOffset = (maxZ + minZ) * 0.5f;
      pZoomTarget = hForegroundModel.pEntry->data->GetObjectByName(LoadingMenuZoomTargetName);
      NiPoint3 direction(0.0f, 1.0f, 0.0f);
      if (pZoomTarget) {
        direction = pZoomTarget->World.Translate;
        direction.Unitize();
      }
      NiPoint3 testPt = LoadingMenu_spModel->Local.Translate - direction * (LoadingMenu_spModel->WorldBound.fRadius * MaxZoom);
      Interface3D::Renderer *plmr = BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel->GetRenderer();
      CalcedPanMaximaX = testPt.x + BinarySearch_lambda_73a52c3e(0.0f, 2048.0f, 1.0f, ScreenEdgeTest(testPt, this, plmr));
      CalcedPanMinimaX = testPt.x + BinarySearch_lambda_bb8dd456(-2048.0f, 0.0f, 1.0f, ScreenEdgeTest(testPt, this, plmr));
      CalcedPanMaximaY = testPt.z + BinarySearch_lambda_b87e4430(0.0f, 2048.0f, 1.0f, ScreenEdgeTest(testPt, this, plmr));
      CalcedPanMinimaY = testPt.z + BinarySearch_lambda_2158f985(-2048.0f, 0.0f, 1.0f, ScreenEdgeTest(testPt, this, plmr));
      CalcedPanMaximaX = NiMax(CalcedPanMaximaX, LoadingMenu_spModel->Local.Translate.x);
      CalcedPanMinimaX = NiMin(CalcedPanMinimaX, LoadingMenu_spModel->Local.Translate.x);
      LoadingMenu_InitLighting(this);
      ModelRequested = false;
    }
  }
}
}   // namespace ns_LoadingMenu_InitModel
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
