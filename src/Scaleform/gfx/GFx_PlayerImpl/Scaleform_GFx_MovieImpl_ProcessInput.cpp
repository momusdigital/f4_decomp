// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp:1906 (MovieImpl::ProcessInput),
//      Src/GFx/GFx_PlayerImpl.cpp:1993 (MovieImpl::ProcessGamePadAnalog, inlined),
//      Src/GFx/GFx_PlayerImpl.cpp:2107 (MovieImpl::ProcessMouse, second body),
//      Src/GFx/GFx_PlayerImpl.h:269 (ProcessFocusKeyInfo), Src/GFx/GFx_Input.h:34
//      (InputEventsQueueEntry), :233 (InputEventsQueue), :335 (MouseState), :466 (EventId),
//      :656 (ButtonEventId), :669 (GamePadAnalogEventId), Src/Kernel/SF_RefCount.h:364 (Ptr),
//      Src/Kernel/SF_Memory.h:222 (NewOverrideBase), Src/Kernel/SF_KeyCodes.h:172
//      (KeyModifiers), Src/Render/Render_Types2D.h:186 (Point), :830 (RectData<float>,
//      SF_SIMD_ALIGN), Src/Kernel/SF_SIMD_SSE.h:27 (SF_SIMD_ALIGN)
// src: PC_PDB_2019 0x142105c50
#include "f4_common.h"

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char    UByte;
typedef unsigned char    UInt8;
typedef signed char      SInt8;
typedef unsigned short   UInt16;
typedef unsigned long    UInt32;

// Src/Kernel/SF_RefCount.h:166 (RefCountNTSImpl)
class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount; }
    void AddRef() const { RefCount++; }
    void Release() const;
};

// Src/Kernel/SF_RefCount.h:79 (RefCountVImpl)
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
};

// Src/Kernel/SF_Memory.h:222 (NewOverrideBase)
enum { StatMV_Other_Mem = 1 };
template<int Stat>
class NewOverrideBase
{
public:
    enum { StatType = Stat };
};

// Src/GFx/GFx_Types.h:120 (G_SetFlag / G_IsFlagSet / G_Get3WayFlag / G_Is3WayFlagTrue)
template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state)
{
    (state) ? (pvalue |= mask) : (pvalue &= (~mask));
}
template <UInt32 mask>
inline bool G_IsFlagSet(UInt32 value)
{
    return (value & mask) != 0;
}
template <UInt32 shift>
inline int G_Get3WayFlag(UInt32 value)
{
    UInt32 v = ((value >> shift) & 3);
    return (v == 3) ? -1 : int(v);
}
template <UInt32 shift>
inline bool G_Is3WayFlagTrue(UInt32 value)
{
    return G_Get3WayFlag<shift>(value) == 1;
}

// Src/Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    C* GetPtr() const { return pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
    void Clear() { if (pObject) pObject->Release(); pObject = 0; }
    Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
};

// Src/Kernel/SF_RefCount.h:472 (WeakPtrProxy / WeakPtr)
class WeakPtrProxy
{
public:
    void AddRef() { RefCount++; }
    void Release();
    bool IsAlive() const { return (pObject != 0); }
    RefCountNTSImpl* GetObject() const { return pObject; }
    int              RefCount;
    RefCountNTSImpl* pObject;
};

template<class C>
class WeakPtr
{
public:
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
    {
        C* pobject = 0;
        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObject();
                if (pobject->GetRefCount() == 0)
                    pobject = 0;
            }
            else
            {
                pProxy.Clear();
            }
        }
        return pobject;
    }
    mutable Ptr<WeakPtrProxy> pProxy;
};

namespace Render {

template<class T>
class Point
{
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
    Point(const Point<T>& pt) : x(pt.x), y(pt.y) { }
    void Clear() { x=y=0; }
};
typedef Point<float> PointF;

// Src/Render/Render_Types2D.h:336, :830 (RectData<float>, SF_SIMD_ALIGN)
template <typename T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { SetRect(0, 0, 0, 0); }
    void SetRect(T l, T t, T r, T b) { this->x1=l; this->y1=t; this->x2=r; this->y2=b; }
    void SetRect(const Rect<T> &rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    void Clear() { SetRect(0, 0, 0, 0); }
};
typedef Rect<float>  RectF;

} // namespace Render

namespace GFx {

using Render::PointF;
using Render::RectF;

// Src/GFx/GFx_Types.h:112 (FocusMovedType)
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};

// Src/Kernel/SF_KeyCodes.h:172 (KeyModifiers)
class KeyModifiers
{
public:
    enum
    {
        Key_ShiftPressed    = 0x01,
        Initialized_Bit     = 0x80
    };
    UInt8   States;
    KeyModifiers() : States(0) { }
    KeyModifiers(UInt8 st) : States(UInt8(st | Initialized_Bit)) { }
};

class MovieDefImpl;
class MovieDefRootNode;
class ASString;
class InputEventsQueueEntry;
class MouseState;
struct ProcessFocusKeyInfo;
class Movie;
class MovieImpl;
class ASMovieRootBase;
class EventId;

// Src/GFx/GFx_DisplayObject.h:523 (InteractiveObject)
class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void i01(); virtual void i02(); virtual void i03(); virtual void i04(); virtual void i05(); virtual void i06(); virtual void i07(); virtual void i08(); virtual void i09(); virtual void i10(); virtual void i11(); virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15(); virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19(); virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23(); virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27(); virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31(); virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35(); virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39(); virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43(); virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47(); virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51(); virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55(); virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59(); virtual void i60(); virtual void i61(); virtual void i62(); virtual void i63(); virtual void i64(); virtual void i65(); virtual void i66(); virtual void i67(); virtual void i68(); virtual void i69(); virtual void i70(); virtual void i71(); virtual void i72(); virtual void i73(); virtual void i74(); virtual void i75(); virtual void i76(); virtual void i77(); virtual void i78(); virtual void i79(); virtual void i80(); virtual void i81(); virtual void i82(); virtual void i83(); virtual void i84(); virtual void i85(); virtual void i86(); virtual void i87(); virtual void i88(); virtual void i89(); virtual void i90(); virtual void i91(); virtual void i92(); virtual void i93(); virtual void i94(); virtual void i95(); virtual void i96(); virtual void i97();
    virtual void OnMouseWheelEvent(int delta);
    virtual void PropagateMouseEvent(const EventId& id);
    void DoMouseDrag(unsigned mouseIndex);
};

// Src/GFx/GFx_Loader.h (State, ASSupport, IMEManagerBase, StateBag)
class State : public RefCountVImpl
{
};

class ASSupport : public State
{
};

class IMEManagerBase : public RefCountVImpl
{
public:
    virtual void m01(); virtual void m02(); virtual void m03(); virtual void m04(); virtual void m05(); virtual void m06(); virtual void m07(); virtual void m08(); virtual void m09(); virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19(); virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23(); virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27(); virtual void m28(); virtual void m29();
    virtual bool IsMovieActive(Movie* pmovie) const;
    void OnMouseDown(Movie* pmovie, int buttonsState, InteractiveObject* ptopmost);
    void OnMouseUp(Movie* pmovie, int buttonsState, InteractiveObject* ptopmost);
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, State* pstate);
    virtual State* GetStateAddRef(int state) const;
    Ptr<IMEManagerBase> GetIMEManager() const
    {
        return *(IMEManagerBase*)GetStateAddRef(0x1b);
    }
};

// Src/GFx/GFx_Player.h:1712 (Movie)
class Movie : public RefCountNTSImpl, public StateBag
{
public:
    ASMovieRootBase* pASMovieRoot;
};

// Src/GFx/GFx_ASMovieRootBase.h:41 (ASMovieRootBase)
class ASMovieRootBase : public RefCountNTSImpl
{
protected:
    MovieImpl*      pMovieImpl;
    Ptr<ASSupport>  pASSupport;
    UByte           AVMVersion;
public:
    int GetAVMVersion() const { return AVMVersion; }
    virtual void SetMovie(MovieImpl* pmovie);
    virtual void        AdvanceFrame(bool nextFrame) =0;
    virtual void        ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) =0;
    virtual bool        CheckAvm() =0;
    virtual void        ClearDisplayList() =0;
    virtual MovieDefRootNode* CreateMovieDefRootNode(void* pheap, MovieDefImpl *pdefImpl, bool importFlag = false) =0;
    virtual void        DoActions() =0;
    virtual InteractiveObject* FindTarget(const ASString& path) const =0;
    virtual void        ForceCollect(unsigned gcFlags) =0;
    virtual void        ForceEmergencyCollect() =0;
    virtual void        SuspendGC(bool suspend) = 0;
    virtual void        ScheduleGC(unsigned gcFlags) = 0;
    virtual void        GenerateMouseEvents(unsigned mouseIndex) =0;
    virtual void        GenerateTouchEvents(unsigned ) ;
    virtual void        GenerateGestureEvents(InteractiveObject* ,
                                              unsigned ,
                                              const PointF& ,
                                              const PointF& ,
                                              const PointF& ,
                                              float ,
                                              unsigned ) ;
    virtual void*       GetRootMovie(void* dobj = 0) const =0;
    virtual bool        Init(MovieDefImpl* pmovieDef) =0;
    virtual void        NotifyMouseEvent(const InputEventsQueueEntry* qe,
                                         const MouseState& ms, int mi) =0;
    virtual void        NotifyOnResize() =0;
    virtual void        NotifyQueueSetFocus(InteractiveObject* ch, unsigned controllerIdx, int fmt) =0;
    virtual void        NotifyTransferFocus(InteractiveObject* curFocused,
                                            InteractiveObject* pNewFocus,
                                            unsigned controllerIdx) =0;
    virtual bool        NotifyOnFocusChange(InteractiveObject* curFocused,
                                            InteractiveObject* toBeFocused,
                                            unsigned controllerIdx,
                                            int fmt,
                                            ProcessFocusKeyInfo* pfocusKeyInfo = 0) =0;
    virtual void        NotifyGamePadAnalogEvent(const EventId* id) ;
};

// Src/GFx/GFx_Input.h:466 (EventId)
class EventId
{
public:
    enum IdCode
    {
        Event_Invalid,
        Event_Load              = 0x000001,
        Event_EnterFrame        = 0x000002,
        Event_Unload            = 0x000004,
        Event_MouseMove         = 0x000008,
        Event_MouseDown         = 0x000010,
        Event_MouseUp           = 0x000020,
        Event_KeyDown           = 0x000040,
        Event_KeyUp             = 0x000080,
        Event_Data              = 0x000100,
        Event_Initialize        = 0x000200,
        Event_Press             = 0x000400,
        Event_Release           = 0x000800,
        Event_ReleaseOutside    = 0x001000,
        Event_RollOver          = 0x002000,
        Event_RollOut           = 0x004000,
        Event_DragOver          = 0x008000,
        Event_DragOut           = 0x010000,
        Event_KeyPress          = 0x020000,
        Event_Construct         = 0x040000,
        Event_PressAux          = 0x080000,
        Event_ReleaseAux        = 0x100000,
        Event_ReleaseOutsideAux = 0x200000,
        Event_DragOverAux       = 0x400000,
        Event_DragOutAux        = 0x800000,
        Event_AuxEventMask      = 0xF80000,
        Event_ButtonEventsMask  = 0xFBFC00,
        Event_LastCombined      = Event_DragOutAux,
        Event_NextAfterCombined = (Event_LastCombined << 1),
        Event_LoadStart         = Event_NextAfterCombined,
        Event_LoadError,
        Event_LoadProgress,
        Event_LoadInit,
        Event_SockClose,
        Event_SockConnect,
        Event_SockData,
        Event_SockXML,
        Event_XMLLoad,
        Event_XMLData,
        Event_MouseOver,
        Event_MouseOut,
        Event_Click,
        Event_DoubleClick,
        Event_MouseWheel,
        Event_Added,
        Event_Removed,
        Event_Activate,
        Event_Deactivate,
        Event_Render,
        Event_Resize,
        Event_FrameConstructed,
        Event_ExitFrame,
        Event_TouchBegin,
        Event_TouchEnd,
        Event_TouchMove,
        Event_TouchTap,
        Event_TouchOver,
        Event_TouchOut,
        Event_TouchRollOver,
        Event_TouchRollOut,
        Event_GestureBegin,
        Event_GestureEnd,
        Event_GestureUpdate,
        Event_GestureAll,
        Event_GamePadAnalogChange,
        Event_AccelerometerUpdate,
        Event_GeolocationUpdate,
        Event_Status,
        Event_End,
        Event_COUNT = 20 + (Event_End - Event_NextAfterCombined) + 5
    };
    UInt32              Id;
    UInt32              WcharCode;
    UInt32              KeyCode;
    union
    {
        UByte           AsciiCode;
        UInt8           ButtonId;
        unsigned        TouchID;
    };
    UInt8               RollOverCnt;
    union
    {
        SInt8           ControllerIndex;
        SInt8           MouseIndex;
        SInt8           KeyboardIndex;
    };
    KeyModifiers        KeysState;
    SInt8               MouseWheelDelta;
    EventId(UInt32 id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0),
        RollOverCnt(0), MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }
};

// Src/GFx/GFx_Input.h:656 (ButtonEventId)
class ButtonEventId : public EventId
{
public:
    ButtonEventId(UInt32 id, int mouseIndex = -1, unsigned rollOverCnt = 0, UInt8 buttonId = 0)
        : EventId(id)
    {
        ButtonId    = buttonId;
        MouseIndex  = (SInt8)mouseIndex;
        RollOverCnt = (UInt8)rollOverCnt;
    }
};

// Src/GFx/GFx_Input.h:669 (GamePadAnalogEventId)
class GamePadAnalogEventId : public EventId
{
public:
    float   AnalogX;
    float   AnalogY;

    GamePadAnalogEventId(UInt32 padKeyCode, int controllerIdx, float xvalue, float yvalue)
        : EventId(EventId::Event_GamePadAnalogChange), AnalogX(xvalue), AnalogY(yvalue)
    {
        KeyCode = padKeyCode;
        ControllerIndex = (SInt8)controllerIdx;
    }
};

// Src/GFx/GFx_Input.h:34 (InputEventsQueueEntry)
class InputEventsQueueEntry
{
public:
    typedef UInt16 ButtonsStateType;
    enum MouseButtonMask
    {
        MouseButton_Left   = 1,
        MouseButton_Right  = 2,
        MouseButton_Middle = 4
    };
    enum MouseButtonFlags
    {
        MouseButton_Released = 0x80,
        MouseButton_Move     = 0x40,
        MouseButton_Wheel    = 0x20
    };
    enum QueueEntryType
    {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
        QE_Accelerometer,
        QE_Geolocation,
        QE_Status
    } t;
    struct MouseEntry
    {
        float               PosX, PosY;
        ButtonsStateType    ButtonsState;
        SInt8               WheelScrollDelta;
        UInt8               Flags;
        UInt8               MouseIndex;

        PointF GetPosition() const   { return PointF(PosX, PosY); }
        bool IsButtonsStateChanged() const  { return ButtonsState != 0; }
        bool IsAnyButtonPressed() const
        {
            return !(Flags & (MouseButton_Move | MouseButton_Released)) &&
                ButtonsState != 0;
        }
        bool IsLeftButton() const     { return (ButtonsState & MouseButton_Left) != 0; }
        bool IsMouseWheel() const     { return (Flags & MouseButton_Wheel) != 0; }
    };
    struct GamePadAnalogEntry
    {
        UInt32  Code;
        float   AnalogX, AnalogY;
        UInt8   ControllerIndex;
    };
    union Entry
    {
        MouseEntry          mouseEntry;
        GamePadAnalogEntry  gamepadAnalogEntry;
        double              pad[9];
    } u;
    bool IsMouseEntry() const { return t == QE_Mouse; }
    bool IsKeyEntry() const { return t == QE_Key; }
    bool IsAnalogGampadEntry() const { return t == QE_AnalogGamePad; }
    bool IsAccelerometerEntry() const { return t == QE_Accelerometer; }
    bool IsGeolocationEntry() const { return t == QE_Geolocation; }
    bool IsStatusEntry() const { return t == QE_Status; }
    const MouseEntry& GetMouseEntry() const { return u.mouseEntry; }
    const GamePadAnalogEntry& GetGamePadAnalogEntry() const { return u.gamepadAnalogEntry; }
};

// Src/GFx/GFx_Input.h:233 (InputEventsQueue)
class InputEventsQueue
{
    enum
    {
        Queue_Length = 100,
        GFX_MAX_MICE_SUPPORTED = 1
    };
    InputEventsQueueEntry Queue[Queue_Length];
    UPInt       StartPos;
    UPInt       UsedEntries;
    PointF      LastMousePos[GFX_MAX_MICE_SUPPORTED];
    UInt32      LastMousePosMask;
public:
    typedef InputEventsQueueEntry QueueEntry;
    bool IsQueueEmpty() const { return UsedEntries == 0 && LastMousePosMask == 0; }
    const QueueEntry* GetEntry();
};

// Src/GFx/GFx_Input.h:335 (MouseState)
class MouseState
{
    void*       MS_pad0[6];
    unsigned    CurButtonsState;  // 0x30
    unsigned    PrevButtonsState; // 0x34
    PointF      LastPosition;     // 0x38
    unsigned    mPresetCursorType;// 0x40
    unsigned    CursorType;       // 0x44
    int         WheelDelta;       // 0x48
    bool        TopmostEntityIsNull                :1;
    bool        PrevTopmostEntityWasNull           :1;
    bool        MouseInsideEntityLast              :1;
    bool        MouseMoved                         :1;
    bool        Activated                          :1;
public:
    void UpdateState(const InputEventsQueueEntry&);
    bool IsMouseMoved() const { return MouseMoved; }
    unsigned GetButtonsState() const { return CurButtonsState; }
    bool IsActivated() const { return Activated; }
    void ResetPrevButtonsState() { PrevButtonsState = CurButtonsState; }
    PointF GetLastPosition() const
    {
        return LastPosition;
    }
    void SetTopmostEntity(InteractiveObject* pch);
};

// Src/GFx/GFx_PlayerImpl.h (DragState, FocusGroupDescr, LevelInfo)
struct DragState
{
    InteractiveObject* pCharacter;
    InteractiveObject* pTopmostEntity;
    char               pad[0x30 - 0x10];
};

struct FocusGroupDescr
{
    mutable WeakPtr<InteractiveObject> LastFocused;
    char                               pad[0x60 - 8];
};

struct LevelInfo
{
    UPInt              Id;
    InteractiveObject* pSprite;
};

// Src/GFx/GFx_PlayerImpl.h:269 (ProcessFocusKeyInfo)
struct ProcessFocusKeyInfo : public NewOverrideBase<StatMV_Other_Mem>
{
    ProcessFocusKeyInfo():pFocusGroup(0),CurFocusIdx(-1),PrevKeyCode(0),KeyCode(0),
        KeyboardIndex(0), KeysState(0), ManualFocus(false),InclFocusEnabled(false),
        Initialized(false) {}
    FocusGroupDescr*        pFocusGroup;
    Ptr<InteractiveObject>  CurFocused;
    int                     CurFocusIdx;
    RectF                   Prev_aRect;
    UInt32                  PrevKeyCode;
    UInt32                  KeyCode;
    UInt8                   KeyboardIndex;
    UInt8                   KeysState;
    bool                    ManualFocus;
    bool                    InclFocusEnabled;
    bool                    Initialized;
};

class MovieImpl : public Movie
{
public:
    enum
    {
        Flag_NeedMouseUpdate            = 0x0080,
        Flag_DisableFocusAutoRelByClick = 0x010000,
        Shift_DisableFocusAutoRelease   = 22
    };

    void ProcessInput();
    void ProcessKeyboard(const InputEventsQueue::QueueEntry* qe,
                         ProcessFocusKeyInfo* focusKeyInfo);
    void ProcessMouse(const InputEventsQueue::QueueEntry* qe,
                      UInt32* miceProceededMask, bool avm2);
    void ProcessStatus(const InputEventsQueue::QueueEntry* qe);
    void ProcessAccelerometer(const InputEventsQueue::QueueEntry* qe);
    void ProcessGeolocation(const InputEventsQueue::QueueEntry* qe);
    void ProcessGamePadAnalog(const InputEventsQueue::QueueEntry* qe);
    InteractiveObject*  GetTopMostEntity(const PointF& mousePos, unsigned controllerIdx,
                                         bool testAll, const InteractiveObject* ignoreMC = 0);
    void FinalizeProcessFocusKey(ProcessFocusKeyInfo* pfocusInfo);
    void HideFocusRect(unsigned controllerIdx);
    bool QueueSetFocusTo(InteractiveObject* pNewFocus, InteractiveObject* pNewFocusCh,
                         unsigned controllerIdx, FocusMovedType fmt,
                         ProcessFocusKeyInfo* focusKeyInfo = 0);

    bool IsDisableFocusAutoRelease() const { return G_Is3WayFlagTrue<Shift_DisableFocusAutoRelease>(Flags); }
    bool IsDisableFocusAutoReleaseByMouseClick() const { return G_IsFlagSet<Flag_DisableFocusAutoRelByClick>(Flags); }
    InteractiveObject* GetDraggingCharacter(unsigned mouseIndex) { return CurrentDragStates[mouseIndex].pCharacter; }
    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }

private:
    void CheckMouseCursorType(unsigned mouseIdx, InteractiveObject* ptopMouseCharacter);

public:
    char pad_20_50[0x30];
    InteractiveObject*  pMainMovie;            // 0x50
    LevelInfo*          MovieLevelsData;       // 0x58
    UPInt               MovieLevelsSize;       // 0x60
    char pad_68_268[0x200];
    InputEventsQueue    InputEventsQueue;      // 0x268
    UInt32              BackgroundColor;       // 0x21c8
    char                pad_21cc[4];           // MouseState is 8-aligned
    MouseState          mMouseState[1];        // 0x21d0
    unsigned            MouseCursorCount;      // 0x2220
    char pad_2224_28c8[0x6a4];
    DragState           CurrentDragStates[1];  // 0x28c8
    char pad_28f8_2978[0x80];
    FocusGroupDescr     FocusGroups[1];        // 0x2978
    char pad_29d8_2f54[0x57c];
    UInt8               FocusGroupIndexes[1];  // 0x2f54
    char pad_2f55_2f80[0x2b];
    UInt32              Flags;                 // 0x2f80
};

void MovieImpl::ProcessInput()
{
    // *** Handle keyboard / mice
    if (pMainMovie)
    {
        // mouse event handling is different between AVM 1 and 2: for AS3 (avm2)
        // we need to call GetTopMostEntity with the parameter "testAll" set to true, thus,
        // it will test all objects, not only ones having button events.
        bool avm2 = (pASMovieRoot->GetAVMVersion() == 2);
        (void)avm2;

        ProcessFocusKeyInfo focusKeyInfo;
        UInt32              miceProceededMask = 0;
        UInt32              miceSupportedMask = ((1U << MouseCursorCount) - 1);

        while (!InputEventsQueue.IsQueueEmpty())
        {
            const InputEventsQueue::QueueEntry* qe = InputEventsQueue.GetEntry();
            if (qe->IsKeyEntry())
            {
                ProcessKeyboard(qe, &focusKeyInfo);
            }
            else if (qe->IsMouseEntry())
            {
                ProcessMouse(qe, &miceProceededMask, avm2);
            }
            else if (qe->IsAnalogGampadEntry())
            {
                ProcessGamePadAnalog(qe);
            }
            else if (qe->IsStatusEntry())
            {
                ProcessStatus(qe);
            }
            else if (qe->IsAccelerometerEntry())
            {
                ProcessAccelerometer(qe);
            }
            else if (qe->IsGeolocationEntry())
            {
                ProcessGeolocation(qe);
            }
        }

        if (G_IsFlagSet<Flag_NeedMouseUpdate>(Flags) && (miceProceededMask & miceSupportedMask) != miceSupportedMask)
        {
            for (unsigned mi = 0, mask = 1; mi < MouseCursorCount; ++mi, mask <<= 1)
            {
                if (!(miceProceededMask & mask))
                {
                    if (!mMouseState[mi].IsActivated())
                        continue; // this mouse is not activated yet
                    mMouseState[mi].ResetPrevButtonsState();
                    Ptr<InteractiveObject> ptopMouseCharacter =
                        GetTopMostEntity(mMouseState[mi].GetLastPosition(), mi, avm2);
                    mMouseState[mi].SetTopmostEntity(ptopMouseCharacter);

                    // check for necessity of changing cursor
                    CheckMouseCursorType(mi, ptopMouseCharacter);

                    pASMovieRoot->GenerateMouseEvents(mi);
                }
            }
        }

        FinalizeProcessFocusKey(&focusKeyInfo);
        G_SetFlag<Flag_NeedMouseUpdate>(Flags, false);
    }
}

// Src/GFx/GFx_PlayerImpl.cpp:1993 (MovieImpl::ProcessGamePadAnalog, inlined into ProcessInput)
void MovieImpl::ProcessGamePadAnalog(const InputEventsQueue::QueueEntry* qe)
{
    const InputEventsQueue::QueueEntry::GamePadAnalogEntry& gpEntry = qe->GetGamePadAnalogEntry();
    // analog gamepad controls
    GamePadAnalogEventId eventId(gpEntry.Code, gpEntry.ControllerIndex, gpEntry.AnalogX, gpEntry.AnalogY);

    pASMovieRoot->NotifyGamePadAnalogEvent(&eventId);
}

// Src/GFx/GFx_PlayerImpl.cpp:2107 (MovieImpl::ProcessMouse)
// @f4-second-body 0x142106250
void MovieImpl::ProcessMouse(const InputEventsQueue::QueueEntry* qe, UInt32* miceProceededMask, bool avm2)
{
    // Proceed mouse
    *miceProceededMask |= (1 << qe->GetMouseEntry().MouseIndex);

    unsigned mi = qe->GetMouseEntry().MouseIndex;
    mMouseState[mi].UpdateState(*qe);

    Ptr<InteractiveObject> ptopMouseCharacter =
        GetTopMostEntity(qe->GetMouseEntry().GetPosition(), mi, avm2);
    mMouseState[mi].SetTopmostEntity(ptopMouseCharacter);

    if (GetDraggingCharacter(mi))
    {
        GetDraggingCharacter(mi)->DoMouseDrag(mi);
    }

    unsigned buttonsState = mMouseState[mi].GetButtonsState();
    // notify IME about mouse down/up
    if (qe->GetMouseEntry().IsButtonsStateChanged())
    {
        Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
        if (pIMEManager && pIMEManager->IsMovieActive(this))
        {
            if (qe->GetMouseEntry().IsAnyButtonPressed())
                pIMEManager->OnMouseDown(this, buttonsState, ptopMouseCharacter);
            else
                pIMEManager->OnMouseUp(this, buttonsState, ptopMouseCharacter);
        }
    }

    // Send mouse events.
    EventId::IdCode buttonEvent = EventId::Event_Invalid;
    if (qe->GetMouseEntry().IsButtonsStateChanged() && qe->GetMouseEntry().IsLeftButton())
    {
        buttonEvent = (qe->GetMouseEntry().IsAnyButtonPressed()) ?
            EventId::Event_MouseDown : EventId::Event_MouseUp;
    }

    for (unsigned movieIndex = (unsigned)MovieLevelsSize; movieIndex > 0; movieIndex--)
    {
        InteractiveObject* pmovie = MovieLevelsData[movieIndex-1].pSprite;
        ButtonEventId evt(buttonEvent, mi);
        evt.MouseWheelDelta = qe->GetMouseEntry().WheelScrollDelta;

        // Send mouse up/down events.
        if (buttonEvent != EventId::Event_Invalid)
            pmovie->PropagateMouseEvent(ButtonEventId(buttonEvent, mi));
        // Send move.
        if (mMouseState[mi].IsMouseMoved())
        {
            pmovie->PropagateMouseEvent(ButtonEventId(EventId::Event_MouseMove, mi));
        }
    }
    if ((!IsDisableFocusAutoReleaseByMouseClick() && qe->GetMouseEntry().IsButtonsStateChanged()) ||
        (!IsDisableFocusAutoRelease() && mMouseState[mi].IsMouseMoved()))
    {
        HideFocusRect(mi);
    }

    if (qe->GetMouseEntry().IsMouseWheel())
    {
        // no need to propagate the mouse wheel, just sent
        if (ptopMouseCharacter)
            ptopMouseCharacter->OnMouseWheelEvent(qe->GetMouseEntry().WheelScrollDelta);
    }

    pASMovieRoot->NotifyMouseEvent(qe, mMouseState[mi], mi);

    // check for necessity of changing cursor
    CheckMouseCursorType(mi, ptopMouseCharacter);

    // Send onKillFocus, if necessary
    if (qe->GetMouseEntry().IsAnyButtonPressed() && qe->GetMouseEntry().IsLeftButton())
    {
        Ptr<InteractiveObject> curFocused = GetFocusGroup(mi).LastFocused;
        if (ptopMouseCharacter != curFocused)
        {
            QueueSetFocusTo(ptopMouseCharacter, ptopMouseCharacter, mi, GFx::GFx_FocusMovedByMouse);
        }
    }

    pASMovieRoot->GenerateMouseEvents(mi);
}

}} // namespace Scaleform::GFx
