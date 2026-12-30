// Functions of game/interface/menus/BookMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiTransform.h"
#include "NiExtraData.h"
#include "NiPointer.h"
#include "shared/BSInputEventUser.h"
#include "BSScaleformExternalTexture.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "NiObject.h"
#include "types/IUIMessageData.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/ButtonHintBar.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSGeometry.h"

// @f4 0x141257b90  game/interface/menus/BookMenu.cpp:336
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BookMenu_ProcessMessage {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// ---------------------------------------------------------------------------------------------------------------
// Gamebryo math and scene graph (layouts from PC_PDB_2019)

class NiPoint2 {
public:
    NiPoint2() {}
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}

    float x;
    float y;
};


// src: reasoned (NiMatrix3::IDENTITY, not bound by name in the symbol map)
extern const NiMatrix3 NiMatrix3_IDENTITY;

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& arRotation);
    void ToRotation(NiMatrix3& arRotation) const;
    NiQuaternion operator-() const;
    void Slerp(float fT, const NiQuaternion& arP, const NiQuaternion& arQ);

    static float Dot(const NiQuaternion& arP, const NiQuaternion& arQ)
    {
        return arP.m_fW * arQ.m_fW + arP.m_fX * arQ.m_fX + arP.m_fY * arQ.m_fY + arP.m_fZ * arQ.m_fZ;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};



class NiCamera;
class NiNode;

class NiUpdateData {
public:
    NiUpdateData(float afTime = 0.0f, unsigned int auiFlags = 0)
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0)
    {
    }

    float fTime;                    // 0x0
    NiCamera* pCamera;              // 0x8
    unsigned int uiFlags;           // 0x10
    unsigned int uiRenderObjects;   // 0x14
    unsigned int uiFadeNodeDepth;   // 0x18
};


class NiAVObject : public NiObject {
public:
    void Update(NiUpdateData& arData);

    BSFixedString m_kName;               // 0x10
    NiTimeController* m_spControllers;   // 0x18
    NiExtraData** m_ppkExtra;            // 0x20
    NiNode* m_pkParent;                  // 0x28
    NiTransform m_kLocal;                // 0x30
    NiTransform m_kWorld;                // 0x70
    NiBound m_kWorldBound;               // 0xb0
    NiBound m_kPreviousWorldBound;       // 0xc0
    void* m_spCollisionObject;           // 0xd0
    void* m_pkUnk0D8;                    // 0xd8
    void* m_pkUnk0E0;                    // 0xe0
    void* m_pkUnk0E8;                    // 0xe8
    void* m_pkUnk0F0;                    // 0xf0
    void* m_pkUnk0F8;                    // 0xf8
    unsigned long long m_uFlags;         // 0x100
    void* m_pkUnk108;                    // 0x108
    float m_fFadeAmount;                 // 0x110
    unsigned int m_uiUnk114;             // 0x114
    unsigned int m_uiUnk118;             // 0x118
    unsigned int m_uiUnk11C;             // 0x11c
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                 // 0x8
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};


class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class NiCamera : public NiAVObject {
};

// src: reasoned (NiCamera::ms_RTTI, not bound by name in the symbol map)
extern const NiRTTI NiCamera_ms_RTTI;

template <class T>
inline T NiLerp(float fT, const T& kA, const T& kB)
{
    return kA + (kB - kA) * fT;
}

inline bool NiIsExactKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
{
    if (!pkObject)
        return false;
    return pkObject->GetRTTI() == pkRTTI;
}

// ---------------------------------------------------------------------------------------------------------------
// Scaleform

namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0a,
        VT_Closure = 0x0b,

        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0f
    };

    class ObjectInterface {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool IsManagedValue() const
    {
        bool ok = ((Type & VTC_ManagedBit) != 0);
        return ok;
    }

    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }

protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const wchar_t* pStringW;
        void* pData;
    };

    ObjectInterface* pObjectInterface;   // 0x0
    ValueType Type;                      // 0x8
    ValueUnion mValue;                   // 0x10
    size_t DataAux;                      // 0x18
};

class Movie;

class Event {
public:
    enum EventType {
        None,
        MouseMove,
        MouseDown,
        MouseUp,
        MouseWheel,
        KeyDown,
        KeyUp
    };

    EventType Type;   // 0x0
};

} // namespace GFx

namespace Key {
enum Code {
    Shift = 16,
    Left = 37,
    Up = 38,
    Right = 39,
    Down = 40
};
}

namespace GFx {

class KeyEvent : public Event {
public:
    unsigned int uiUnk04;   // 0x4
    Key::Code KeyCode;      // 0x8
};

} // namespace GFx
} // namespace Scaleform

// ---------------------------------------------------------------------------------------------------------------
// Interface

enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4,
    kScaleformEvent = 5,
    kUserEvent = 6
};

enum UI_MESSAGE_RESULTS {
    kHandled = 0,
    kIgnore = 1,
    kPassOn = 2
};


class UIMessage {
public:
    virtual ~UIMessage();
    virtual IUIMessageData* QData();
    virtual const IUIMessageData* QData() const;

    BSFixedString Menu;      // 0x8
    UI_MESSAGE_TYPE eType;   // 0x10
};


class BSUIScaleformData : public IUIMessageData {
public:
    Scaleform::GFx::Event* pScaleformEvent;   // 0x18
};



class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    Scaleform::GFx::Value menuObj;     // 0x20
    Scaleform::GFx::Movie* uiMovie;    // 0x40
    BSFixedString CustomRendererName;  // 0x48
    BSFixedString MenuName;            // 0x50
    unsigned int uiMenuFlags;          // 0x58
    unsigned int uiAdvanceWithoutRenderCount;   // 0x5c
    bool bPassesTopMenuTest;           // 0x60
    bool bMenuCanBeVisible;            // 0x61
    bool bHasQuadsForCumulativeMode;   // 0x62
    bool bHasDoneFirstAdvanceMovie;    // 0x63
    unsigned int eDepthPriority;       // 0x64
    unsigned int eInputContext;        // 0x68
};

// src: RTTI; only the size (0xe0) is used here
class GameMenuBase : public IMenu {
public:
    BSTArrayHeapAllocator ShaderFXObjectsAllocator;   // 0x70
    BSTArrayBase ShaderFXObjectsBase;                 // 0x80
    BSGFxShaderFXTarget* pFilterHolder;                              // 0x88
    ButtonHintBar* pShaderFXObject;                            // 0x90
    void* pMenuSoundHandle;                           // 0x98
    unsigned long long uiUnkA0;                       // 0xa0
    unsigned long long uiUnkA8;                       // 0xa8
    unsigned long long uiUnkB0;                       // 0xb0
    unsigned long long uiUnkB8;                       // 0xb8
    unsigned long long uiUnkC0;                       // 0xc0
    unsigned long long uiUnkC8;                       // 0xc8
    unsigned long long uiUnkD0;                       // 0xd0
    unsigned long long uiUnkD8;                       // 0xd8
};

class SimpleAnimationGraphManagerLoadingTask;
class SimpleAnimationGraphManagerHolder {
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    // src: PC_PDB_2019 IAnimationGraphManagerHolder::UpdateAnimationGraphManager (inherited)
    bool IAnimationGraphManagerHolder_UpdateAnimationGraphManager_float(float afTimeDelta);

    BSAnimationGraphManager* spAnimationGraphManager;
    SimpleAnimationGraphManagerLoadingTask* spAnimationLoadingTask;
};


namespace JobListManager {
enum RUNNING_STATE {
    RS_NOT_RUNNING = 0,
    RS_RUNNING = 1
};
bool CheckState(RUNNING_STATE aeState);
}

namespace InterfaceStrings {
const BSFixedString& QTopMenu();
const BSFixedString& QBookMenu();
}

class UIMessageQueue {
public:
    static UIMessageQueue* GetSingleton();

    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& arName);
    void GetWorldPointFromScreenPoint(NiPoint3& arWorldPt, NiPoint2& arScreenPt, float afDepth, bool abUseCamera);
};
}

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void SetCameraRoot(NiNode* apRoot);
    virtual void SetEnabled(bool abEnabled);
    virtual void Update();

    bool GetCameraRoot(NiPointer<NiNode>& arspRoot);
};

class PlayerCamera : public TESCamera {
public:
    static PlayerCamera* GetSingleton();
};

class PlayerCharacter;

// src: PC_PDB_2019 0x141257b90
class BookMenu : public GameMenuBase, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    void SetButtonVisibility(int aiPrevNext, int aiTake, int aiExit);

protected:
    void LoadBook();
    void SetBookText();
    void AnimatePageFlip(bool abNextPage);

    BSTArrayHeapAllocator BookTexturesAllocator;   // 0x100
    BSTArrayBase BookTexturesBase;                 // 0x110
    NiPointer<NiAVObject> spBookModel;             // 0x118
    NiPointer<BSGeometry> spTextSpecifierGeom;     // 0x120
    unsigned short uiStartAnimating;               // 0x128
    bool bCloseMenu;                               // 0x12a
    bool bNote;                                    // 0x12b
    bool bBookInitialized;                         // 0x12c
    unsigned int uiOffsetX;                        // 0x130
    unsigned int uiOffsetY;                        // 0x134
};

// src: RTTI; UpdateAnimation is slot 159, Get3D(bool) slot 139
class PlayerCharacter {
public:
    virtual void UnmappedSlot000();
    virtual void UnmappedSlot001();
    virtual void UnmappedSlot002();
    virtual void UnmappedSlot003();
    virtual void UnmappedSlot004();
    virtual void UnmappedSlot005();
    virtual void UnmappedSlot006();
    virtual void UnmappedSlot007();
    virtual void UnmappedSlot008();
    virtual void UnmappedSlot009();
    virtual void UnmappedSlot010();
    virtual void UnmappedSlot011();
    virtual void UnmappedSlot012();
    virtual void UnmappedSlot013();
    virtual void UnmappedSlot014();
    virtual void UnmappedSlot015();
    virtual void UnmappedSlot016();
    virtual void UnmappedSlot017();
    virtual void UnmappedSlot018();
    virtual void UnmappedSlot019();
    virtual void UnmappedSlot020();
    virtual void UnmappedSlot021();
    virtual void UnmappedSlot022();
    virtual void UnmappedSlot023();
    virtual void UnmappedSlot024();
    virtual void UnmappedSlot025();
    virtual void UnmappedSlot026();
    virtual void UnmappedSlot027();
    virtual void UnmappedSlot028();
    virtual void UnmappedSlot029();
    virtual void UnmappedSlot030();
    virtual void UnmappedSlot031();
    virtual void UnmappedSlot032();
    virtual void UnmappedSlot033();
    virtual void UnmappedSlot034();
    virtual void UnmappedSlot035();
    virtual void UnmappedSlot036();
    virtual void UnmappedSlot037();
    virtual void UnmappedSlot038();
    virtual void UnmappedSlot039();
    virtual void UnmappedSlot040();
    virtual void UnmappedSlot041();
    virtual void UnmappedSlot042();
    virtual void UnmappedSlot043();
    virtual void UnmappedSlot044();
    virtual void UnmappedSlot045();
    virtual void UnmappedSlot046();
    virtual void UnmappedSlot047();
    virtual void UnmappedSlot048();
    virtual void UnmappedSlot049();
    virtual void UnmappedSlot050();
    virtual void UnmappedSlot051();
    virtual void UnmappedSlot052();
    virtual void UnmappedSlot053();
    virtual void UnmappedSlot054();
    virtual void UnmappedSlot055();
    virtual void UnmappedSlot056();
    virtual void UnmappedSlot057();
    virtual void UnmappedSlot058();
    virtual void UnmappedSlot059();
    virtual void UnmappedSlot060();
    virtual void UnmappedSlot061();
    virtual void UnmappedSlot062();
    virtual void UnmappedSlot063();
    virtual void UnmappedSlot064();
    virtual void UnmappedSlot065();
    virtual void UnmappedSlot066();
    virtual void UnmappedSlot067();
    virtual void UnmappedSlot068();
    virtual void UnmappedSlot069();
    virtual void UnmappedSlot070();
    virtual void UnmappedSlot071();
    virtual void UnmappedSlot072();
    virtual void UnmappedSlot073();
    virtual void UnmappedSlot074();
    virtual void UnmappedSlot075();
    virtual void UnmappedSlot076();
    virtual void UnmappedSlot077();
    virtual void UnmappedSlot078();
    virtual void UnmappedSlot079();
    virtual void UnmappedSlot080();
    virtual void UnmappedSlot081();
    virtual void UnmappedSlot082();
    virtual void UnmappedSlot083();
    virtual void UnmappedSlot084();
    virtual void UnmappedSlot085();
    virtual void UnmappedSlot086();
    virtual void UnmappedSlot087();
    virtual void UnmappedSlot088();
    virtual void UnmappedSlot089();
    virtual void UnmappedSlot090();
    virtual void UnmappedSlot091();
    virtual void UnmappedSlot092();
    virtual void UnmappedSlot093();
    virtual void UnmappedSlot094();
    virtual void UnmappedSlot095();
    virtual void UnmappedSlot096();
    virtual void UnmappedSlot097();
    virtual void UnmappedSlot098();
    virtual void UnmappedSlot099();
    virtual void UnmappedSlot100();
    virtual void UnmappedSlot101();
    virtual void UnmappedSlot102();
    virtual void UnmappedSlot103();
    virtual void UnmappedSlot104();
    virtual void UnmappedSlot105();
    virtual void UnmappedSlot106();
    virtual void UnmappedSlot107();
    virtual void UnmappedSlot108();
    virtual void UnmappedSlot109();
    virtual void UnmappedSlot110();
    virtual void UnmappedSlot111();
    virtual void UnmappedSlot112();
    virtual void UnmappedSlot113();
    virtual void UnmappedSlot114();
    virtual void UnmappedSlot115();
    virtual void UnmappedSlot116();
    virtual void UnmappedSlot117();
    virtual void UnmappedSlot118();
    virtual void UnmappedSlot119();
    virtual void UnmappedSlot120();
    virtual void UnmappedSlot121();
    virtual void UnmappedSlot122();
    virtual void UnmappedSlot123();
    virtual void UnmappedSlot124();
    virtual void UnmappedSlot125();
    virtual void UnmappedSlot126();
    virtual void UnmappedSlot127();
    virtual void UnmappedSlot128();
    virtual void UnmappedSlot129();
    virtual void UnmappedSlot130();
    virtual void UnmappedSlot131();
    virtual void UnmappedSlot132();
    virtual void UnmappedSlot133();
    virtual void UnmappedSlot134();
    virtual void UnmappedSlot135();
    virtual void UnmappedSlot136();
    virtual void UnmappedSlot137();
    virtual void UnmappedSlot138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139
    virtual void UnmappedSlot140();
    virtual void UnmappedSlot141();
    virtual void UnmappedSlot142();
    virtual void UnmappedSlot143();
    virtual void UnmappedSlot144();
    virtual void UnmappedSlot145();
    virtual void UnmappedSlot146();
    virtual void UnmappedSlot147();
    virtual void UnmappedSlot148();
    virtual void UnmappedSlot149();
    virtual void UnmappedSlot150();
    virtual void UnmappedSlot151();
    virtual void UnmappedSlot152();
    virtual void UnmappedSlot153();
    virtual void UnmappedSlot154();
    virtual void UnmappedSlot155();
    virtual void UnmappedSlot156();
    virtual void UnmappedSlot157();
    virtual void UnmappedSlot158();
    virtual void UpdateAnimation(float afDelta);   // slot 159
};

// ---------------------------------------------------------------------------------------------------------------
// BookMenu.cpp statics and engine globals

extern unsigned long long appTimer_uiLastTime;   // src: reasoned, the timer's current time
extern float appTimer_fDelta;                // src: reasoned, the frame's time delta
extern float appTimer_fRealTimeDelta;                // src: reasoned, the frame's real time delta
extern float fCellAppTime;                // src: reasoned, the global update time
extern unsigned int BSGraphics_gState_uiBackBufferWidth;         // src: reasoned, the screen width
extern unsigned int BSGraphics_gState_uiBackBufferHeight;         // src: reasoned, the screen height
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;        // PlayerCamera singleton
extern PlayerCharacter* pPlayer_2;     // player singleton
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;      // UIMessageQueue singleton

// BSTSingletonSDM<T>::pinstanceS (not bound by name in the symbol map)
inline PlayerCamera* PlayerCamera::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_PlayerCamera; }
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }

extern SettingT<INISettingCollection> sLanguage;
extern SettingT<INISettingCollection> fBookPosHeightPercentage;
extern SettingT<INISettingCollection> fBookPosWidthPercentage;
extern SettingT<INISettingCollection> fBookDistance;
extern SettingT<INISettingCollection> fNoteDistance;
extern SettingT<INISettingCollection> fBookOpenTime;

extern bool BookMenu_bFromInventory;        // src: reasoned, BookMenu.cpp static
extern NiPoint3 BookMenu_BookLoc;    // src: reasoned, BookMenu.cpp static: the book's start location
extern NiMatrix3 BookMenu_BookRot;   // src: reasoned, BookMenu.cpp static: the book's start rotation
extern float BookMenu_fScale;       // src: reasoned, BookMenu.cpp static: the book's start scale

namespace {

class LocationRotationInterpolator {
public:
    // src: reasoned from GetPercent 0x14125a1c0 (1: sine ease-out, otherwise cosine ease-in-out)
    enum LOCATION_INTERPOLATOR_TYPE {
        LIT_EASE_IN_OUT = 0,
        LIT_EASE_OUT = 1
    };

    // src: PC_PDB_2019 0x14125a4e0
    void StartInterpolation(const NiPoint3& arStartLoc, const NiMatrix3& arStartRot, NiPoint3 aEndLoc, const NiMatrix3& arEndRot,
                            float afStartOffset, float afEndOffset, float afStartScale, float afEndScale,
                            LOCATION_INTERPOLATOR_TYPE aeType, float afDuration)
    {
        StartLoc = arStartLoc;
        StartRot.FromRotation(arStartRot);
        EndLoc = aEndLoc;
        EndRot.FromRotation(arEndRot);
        if (NiQuaternion::Dot(StartRot, EndRot) < 0.0f)
            EndRot = -EndRot;
        fStartOffset = afStartOffset;
        fEndOffset = afEndOffset;
        fStartScale = afStartScale;
        fEndScale = afEndScale;
        eType = aeType;
        fDuration = afDuration;
        bFinished = false;
        fStartTime = (float)appTimer_uiLastTime;
    }

    // src: PC_PDB_2019 0x14125a1c0
    float GetPercent();

    // src: PC_PDB_2019 0x14125a100
    void GetLocation(NiPoint3& arLoc) { arLoc = StartLoc + (EndLoc - StartLoc) * GetPercent(); }

    // src: PC_PDB_2019 0x14125a2b0
    void GetRotation(NiQuaternion& arRot) { arRot.Slerp(GetPercent(), StartRot, EndRot); }

    // src: PC_PDB_2019 0x14125a2f0
    float GetScale() { return NiLerp(GetPercent(), fStartScale, fEndScale); }

    // src: PC_PDB_2019 0x14125a190
    float GetOffsetMult() { return NiLerp(GetPercent(), fStartOffset, fEndOffset); }

    bool IsFinished() const { return bFinished; }

    NiPoint3 StartLoc;                  // 0x0
    NiPoint3 EndLoc;                    // 0xc
    NiQuaternion StartRot;              // 0x18
    NiQuaternion EndRot;                // 0x28
    float fStartOffset;                 // 0x38
    float fEndOffset;                   // 0x3c
    float fStartScale;                  // 0x40
    float fEndScale;                    // 0x44
    LOCATION_INTERPOLATOR_TYPE eType;   // 0x48
    float fDuration;                    // 0x4c
    float fStartTime;                   // 0x50
    bool bFinished;                     // 0x54
};

} // namespace

extern LocationRotationInterpolator BookMovement;   // `anonymous namespace'::BookMovement

// src: PC_PDB_2019 0x141257b90
UI_MESSAGE_RESULTS BookMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS eresult = kHandled;

    if (!spBookModel && !JobListManager::CheckState(JobListManager::RS_RUNNING))
        LoadBook();

    if (spBookModel && arMessage.eType == kUpdate && !bBookInitialized) {
        menuObj.SetMember("language", sLanguage.uValue.str);
        SetButtonVisibility(-1, !BookMenu_bFromInventory, -1);
        SetBookText();
    }

    if (spBookModel) {
        if (arMessage.eType != kUpdate) {
            bool bhandled = false;
            if (arMessage.eType == kScaleformEvent) {
                const Scaleform::GFx::Event* pevent = static_cast<BSUIScaleformData*>(arMessage.QData())->pScaleformEvent;
                if (pevent->Type == Scaleform::GFx::Event::KeyDown) {
                    const Scaleform::Key::Code ekey = static_cast<const Scaleform::GFx::KeyEvent*>(pevent)->KeyCode;
                    if (ekey == Scaleform::Key::Left || ekey == Scaleform::Key::Right) {
                        AnimatePageFlip(ekey == Scaleform::Key::Right);
                        bhandled = true;
                    } else if (bNote && (ekey == Scaleform::Key::Up || ekey == Scaleform::Key::Down)) {
                        AnimatePageFlip(ekey == Scaleform::Key::Down);
                        bhandled = true;
                    }
                } else if (pevent->Type == Scaleform::GFx::Event::KeyUp &&
                           static_cast<const Scaleform::GFx::KeyEvent*>(pevent)->KeyCode == Scaleform::Key::Shift) {
                    eresult = kPassOn;
                    bhandled = true;
                }
                if (!bhandled)
                    eresult = IMenu::ProcessMessage(arMessage);
            } else {
                eresult = IMenu::ProcessMessage(arMessage);
            }
        } else {
            if (arMessage.Menu.pData == InterfaceStrings::QTopMenu().pData) {
                PlayerCamera::GetSingleton()->Update();
                pPlayer_2->UpdateAnimation(appTimer_fRealTimeDelta);
                NiUpdateData update(fCellAppTime, 1);
                NiPointer<NiNode> pcamroot;
                PlayerCamera::GetSingleton()->GetCameraRoot(pcamroot);
                if (pcamroot) {
                    NiAVObject* pcamera = pcamroot->GetAt(0);
                    if (NiIsExactKindOf(&NiCamera_ms_RTTI, pcamera))
                        update.pCamera = static_cast<NiCamera*>(pcamera);
                }
                pPlayer_2->Get3D(true)->Update(update);
            }

            if (bCloseMenu && BookMovement.IsFinished()) {
                UIMessageQueue* pqueue = UIMessageQueue::GetSingleton();
                pqueue->AddMessage(InterfaceStrings::QBookMenu(), kHide);
            } else {
                if (uiStartAnimating == 5) {
                    NiPoint3 newLoc;
                    NiPoint2 loc((float)BSGraphics_gState_uiBackBufferWidth * fBookPosWidthPercentage.uValue.f, (float)BSGraphics_gState_uiBackBufferHeight * fBookPosHeightPercentage.uValue.f);
                    const float fdistance = bNote ? fNoteDistance.uValue.f : fBookDistance.uValue.f;
                    Interface3D::Renderer* prenderer = Interface3D::Renderer::GetByName(CustomRendererName);
                    if (prenderer)
                        prenderer->GetWorldPointFromScreenPoint(newLoc, loc, fdistance, true);
                    NiMatrix3 rotMat = NiMatrix3_IDENTITY;
                    rotMat.FromEulerAnglesXYZ(1.5707964f, 3.1415927f, 0.0f);
                    const float fopenTime = fBookOpenTime.uValue.f;
                    BookMovement.StartInterpolation(BookMenu_BookLoc, BookMenu_BookRot, newLoc, rotMat, 0.0f, 1.0f, BookMenu_fScale, 1.0f,
                                                     LocationRotationInterpolator::LIT_EASE_IN_OUT, fopenTime);
                }

                if (uiStartAnimating <= 5) {
                    ++uiStartAnimating;
                } else {
                    BookMovement.GetPercent();
                    if (!BookMovement.IsFinished()) {
                        spBookModel->m_kLocal.m_fScale = fabsf(BookMovement.GetScale());
                        NiQuaternion rot;
                        BookMovement.GetRotation(rot);
                        rot.ToRotation(spBookModel->m_kLocal.m_Rotate);
                        NiPoint3 kloc;
                        BookMovement.GetLocation(kloc);
                        if (!bNote)
                            spBookModel->m_kLocal.m_Translate = kloc - BookMovement.GetOffsetMult() *
                                                                           (spBookModel->m_kWorldBound.m_kCenter - spBookModel->m_kLocal.m_Translate);
                        else
                            spBookModel->m_kLocal.m_Translate = kloc;
                    }
                }

                IAnimationGraphManagerHolder_UpdateAnimationGraphManager_float(appTimer_fDelta);
                spBookModel->Update(NiUpdateData());
            }
        }
    }
    return eresult;
}
}   // namespace ns_BookMenu_ProcessMessage
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
