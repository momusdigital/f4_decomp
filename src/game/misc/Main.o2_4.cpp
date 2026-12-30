// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <emmintrin.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiObjectNET.h"
#include "types/NiCamera.h"
#include "types/NiTimeController.h"

// @f4 0x140d3ab00  game/misc/Main.cpp:5483
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_Main_RunCameraPath {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern "C" {
__declspec(dllimport) short __stdcall GetAsyncKeyState(int vKey);
__declspec(dllimport) int __stdcall CreateDirectoryA(const char *lpPathName, void *lpSecurityAttributes);
__declspec(dllimport) int __stdcall SetWindowTextA(void *hWnd, const char *lpString);
}
int FormatTextBuffer(char *apBuffer, unsigned __int64 auiBufferSize, const char *apFormat, ...);

class NiNode;


class NiUpdateData {
public:
    NiUpdateData(float afTime, unsigned int auiFlags)
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                    // 0x0
    NiCamera *pCamera;              // 0x8
    unsigned int uiFlags;           // 0x10
    unsigned int uiRenderObjects;   // 0x14
    unsigned int uiFadeNodeDepth;   // 0x18
};

class NiAVObject : public NiObjectNET {
public:
    void Update(NiUpdateData &arData);   // 0x141ba3be0
    NiNode *m_pkParent;      // 0x28
    NiTransform m_kLocal;    // 0x30
    NiTransform m_kWorld;    // 0x70
};

template <class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    unsigned int GetSize() const { return m_usSize; }
    T &GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T *m_pBase;                  // 0x8
    unsigned short m_usMaxSize;  // 0x10
    unsigned short m_usSize;     // 0x12
    unsigned short m_usESize;    // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

class NiNode : public NiAVObject {
public:
    NiAVObject *GetAt(unsigned int i) const {
        if (m_kChildren.GetSize() <= i)
            return 0;
        return m_kChildren.GetAt(i);
    }
    unsigned char m_kAVObjectState[0x120 - 0xb0];      // 0xb0: m_kWorldBound .. fadeFields, not used here
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class BSSceneGraph : public NiNode {};


class PlayerCamera {
public:
    unsigned char cameraState[0x168];
    float worldFOV;   // 0x168
};

class HWND__;
class Main {
public:
    void RunCameraPath();
    unsigned char mainState[0x30];
    HWND__* hWnd;   // 0x30
};

namespace BSResource {
enum ErrorCode {};
}
namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        unsigned eLODFadeMult, uiLoadLevel;
        bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1, bPerformProcess : 1,
            bCreateFadeNode : 1, bLoadTextures : 1;
        ArgsType()
            : eLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false),
              bUseErrorMarker(true), bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true) {}
    };
};
BSResource::ErrorCode Demand(const char *apName, NiPointer<NiNode> &aspNode, const DBTraits::ArgsType &arArgs);
}
namespace SettingHandlerMap {
void SettingUpdated(const Setting &arSetting);
}
class BSShaderUtil {
public:
    static void SetCameraFOV(BSSceneGraph *apSceneGraph, float afFOV, bool abFirstPerson, NiCamera *apCamera, bool abForce);
};
class ImageSpaceManager {
public:
    static void Copy(int aiSource, int aiTarget);
};
namespace ScreenShot {
void TakeScreenShot(const char *apFileName, unsigned int auiFormat, unsigned int auiTarget);
}
NiTimeController *FindFirstNiTimeControllerRecurse(NiAVObject *apObject);
NiCamera *FindFirstNiCameraRecurse(NiAVObject *apObject);
TESForm *TESForm_GetFormByEditorID_char(const char *apEditorID);   // TESForm::GetFormByEditorID (unbound in the map)
TESForm *TESForm_GetFormByNumericID(unsigned int auiFormID);   // TESForm::GetFormByNumericID (TESForm.h does not declare it)
// TESObjectREFR::GetOrientation(NiMatrix3&) const; TESObjectREFR.h does not declare it, so it is called as a free function
// taking the object.
NiMatrix3 &TESObjectREFR_GetOrientation(const TESObjectREFR *apRef, NiMatrix3 &arMatrix);

extern SettingT<INISettingCollection> bCameraPathStart;
extern SettingT<INISettingCollection> bCameraPathRecord;
extern SettingT<INISettingCollection> sCameraOffsetID;
extern SettingT<INISettingCollection> sCameraPathNif;
extern SettingT<INISettingCollection> iCameraPathFPS;
extern SettingT<INISettingCollection> sCameraPathDir;
extern SettingT<INISettingCollection> iCameraPathTake;

extern NiPointer<NiNode> spcameraPath;   // the camera path scene
// PC_PDB_2019: Main::spWorldRoot is NiPointer<SceneGraph>.
extern NiPointer<BSSceneGraph> Main_spWorldRoot;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Main *appMain;
extern bool bTakeScreenShots;                // recording
extern int iFrameNumber;                 // frame number
extern float fcameraTime;               // path time
extern float fstartTime;               // recording start time
extern float appTimer_fClamp;
extern float appTimer_fDelta;
extern unsigned __int64 appTimer_uiLastTime;
extern NiTimeController *pcameraController;

// The function-local static NiPointer<TESObjectREFR> and its guard, written out on the game's addresses: the map has no
// names for a local static's object, guard and exit-time destructor.
extern NiPointer<TESObjectREFR> spcameraOffsetRef;
extern unsigned int S47_Main;
void __cdecl atexit_Main_RunCameraPath_spcameraOffsetRef();

// NiMatrix3::operator*(const NiMatrix3&) as the game inlines it here (BS_USE_DIRECTX_MATH; kept copy 0x14013e380);
// NiMatrix3.h declares it out of line. MatrixRows3 and MulRows3 are our names.
// Q14: returning the three SIMD rows in a struct keeps row 0 live in xmm6 across row 1/2 (matching XMMATRIX return
// lifetime and shifting kTranslate/m_Rotate to xmm7..xmm12 with frame 0x3d0); storing directly gives 145 rows.
struct MatrixRows3 {
    __m128 r[3];
};
static __forceinline MatrixRows3 MulRows3(const NiMatrix3 &kLeft, const NiMatrix3 &kRight) {
    const __m128 kRow0 = _mm_load_ps(kRight.m_pEntry[0].m_pt);
    const __m128 kRow1 = _mm_load_ps(kRight.m_pEntry[1].m_pt);
    const __m128 kRow2 = _mm_load_ps(kRight.m_pEntry[2].m_pt);
    MatrixRows3 out;
    // Q14: loading kLeft1 before kLeft0/kLeft2 keeps kLeft2 in xmm5 and row 0 in xmm6 (other order swaps xmm5/xmm6).
    const __m128 kLeft1 = _mm_load_ps(kLeft.m_pEntry[1].m_pt);
    const __m128 kLeft0 = _mm_load_ps(kLeft.m_pEntry[0].m_pt);
    const __m128 kLeft2 = _mm_load_ps(kLeft.m_pEntry[2].m_pt);
    out.r[0] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0x55), kLeft1),
                                     _mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0x00), kLeft0)),
                          _mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0xaa), kLeft2));
    out.r[1] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kRow1, kRow1, 0x55), kLeft1),
                                     _mm_mul_ps(_mm_shuffle_ps(kRow1, kRow1, 0x00), kLeft0)),
                          _mm_mul_ps(_mm_shuffle_ps(kRow1, kRow1, 0xaa), kLeft2));
    out.r[2] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kRow2, kRow2, 0x55), kLeft1),
                                     _mm_mul_ps(_mm_shuffle_ps(kRow2, kRow2, 0x00), kLeft0)),
                          _mm_mul_ps(_mm_shuffle_ps(kRow2, kRow2, 0xaa), kLeft2));
    return out;
}
static __forceinline NiMatrix3 MultiplyRotation(const NiMatrix3 &kLeft, const NiMatrix3 &kRight) {
    MatrixRows3 m = MulRows3(kLeft, kRight);
    NiMatrix3 kResult;
    _mm_store_ps(kResult.m_pEntry[0].m_pt, m.r[0]);
    _mm_store_ps(kResult.m_pEntry[1].m_pt, m.r[1]);
    _mm_store_ps(kResult.m_pEntry[2].m_pt, m.r[2]);
    return kResult;
}

// The camera offset reference: sCameraOffsetID as an editor ID, else as a hexadecimal form ID.
static __forceinline void FindCameraOffset(NiPointer<TESObjectREFR> &spOffsetRef) {
    TESForm *pForm = TESForm_GetFormByEditorID_char(sCameraOffsetID.uValue.str);
    if (pForm)
        spOffsetRef = pForm->IsReference();
    if (!spOffsetRef) {
        pForm = TESForm_GetFormByNumericID(strtoul(sCameraOffsetID.uValue.str, 0, 16));
        if (pForm)
            spOffsetRef = pForm->IsReference();
    }
}

// Kit gap stand-in (Q5 flag): the game's NiTransform has an inline default constructor (m_fScale = 1.0f) and a copy
// assignment that moves each 16-byte row and the translation with its scale as packed vectors; NiTransform.h has neither.
class CameraTransform : public NiTransform {
public:
    CameraTransform() { m_fScale = 1.0f; }
    CameraTransform &operator=(const NiTransform &src) {
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
        return *this;
    }
};

static __forceinline void StopCameraPath(NiPointer<TESObjectREFR> &spOffsetRef) {
    spcameraPath = 0;
    spOffsetRef = 0;
    BSShaderUtil::SetCameraFOV(Main_spWorldRoot, BSTSingletonSDMBase_pinstanceS_PlayerCamera->worldFOV, true, 0, false);
    if (bTakeScreenShots)
        appTimer_fClamp = 0.0f;
    bTakeScreenShots = false;
}

// src: PC_PDB_2019 0x140d3ab00
void Main::RunCameraPath() {
    if (!(S47_Main & 1)) {
        S47_Main |= 1;
        ::new (&spcameraOffsetRef) NiPointer<TESObjectREFR>();
        atexit(atexit_Main_RunCameraPath_spcameraOffsetRef);
    }
    NiPointer<TESObjectREFR> &spOffsetRef = spcameraOffsetRef;
    bool bLeftAlt = (GetAsyncKeyState(0xa4) >> 15) & 1;
    bool bRightAlt = (GetAsyncKeyState(0xa5) >> 15) & 1;
    if (bCameraPathStart.uValue.b) {
        bCameraPathStart.uValue.b = false;
        SettingHandlerMap::SettingUpdated(bCameraPathStart);
        if (bCameraPathRecord.uValue.b) {
            bLeftAlt = true;
            bCameraPathRecord.uValue.b = false;
            SettingHandlerMap::SettingUpdated(bCameraPathRecord);
        }
        if (spcameraPath) {
            StopCameraPath(spOffsetRef);
        } else {
            bTakeScreenShots = bLeftAlt || bRightAlt;
            BSModelDB::DBTraits::ArgsType kArgs;
            BSModelDB::Demand(sCameraPathNif.uValue.str, spcameraPath, kArgs);
            if (spcameraPath) {
                pcameraController = FindFirstNiTimeControllerRecurse(spcameraPath);
                if (!pcameraController) {
                    spcameraPath = 0;
                    bTakeScreenShots = false;
                } else {
                    fcameraTime = 0.0f;
                    iFrameNumber = 0;
                    fstartTime = float(appTimer_uiLastTime);
                    if (*sCameraOffsetID.uValue.str)
                        FindCameraOffset(spOffsetRef);
                    if (bTakeScreenShots) {
                        char message[260];
                        ++iCameraPathTake.uValue.i;
                        SettingHandlerMap::SettingUpdated(iCameraPathTake);
                        FormatTextBuffer(message, sizeof(message), "%s%03d", sCameraPathDir.uValue.str,
                                         iCameraPathTake.uValue.i);
                        CreateDirectoryA(message, 0);
                        unsigned int uiFPS = iCameraPathFPS.uValue.u;
                        appTimer_fClamp = uiFPS ? 1000.0f / float(uiFPS) : 0.0f;
                    }
                }
            }
        }
    }
    if (spcameraPath || bTakeScreenShots) {
        if (bTakeScreenShots && fcameraTime > 0.0f) {
            char message[260];
            FormatTextBuffer(message, sizeof(message), "%s%03d\\%06d.png", sCameraPathDir.uValue.str,
                             iCameraPathTake.uValue.i, iFrameNumber);
            ImageSpaceManager::Copy(0, 63);
            ScreenShot::TakeScreenShot(message, 3, 63);
            if (iFrameNumber && pcameraController && spcameraPath) {
                int iTotal = int(pcameraController->m_fHiKeyTime * iCameraPathFPS.uValue.i);
                int iSeconds = int((float(appTimer_uiLastTime) - fstartTime) * 0.001f / float(iFrameNumber) *
                                   float(iTotal - iFrameNumber));
                FormatTextBuffer(message, sizeof(message), "%s%03d (%d/%d) Time Remaining: %d:%02d",
                                 sCameraPathDir.uValue.str, iCameraPathTake.uValue.i, iFrameNumber, iTotal,
                                 iSeconds / 60, iSeconds % 60);
                SetWindowTextA(appMain->hWnd, message);
            }
            ++iFrameNumber;
        }
        if (bTakeScreenShots)
            fcameraTime += 1.0f / float(iCameraPathFPS.uValue.i);
        else
            fcameraTime += appTimer_fDelta;
        if (spcameraPath) {
            NiUpdateData UpdateData1(fcameraTime, 1);
            spcameraPath->Update(UpdateData1);
            NiCamera *pCamera = FindFirstNiCameraRecurse(spcameraPath);
            if (pCamera) {
                CameraTransform kcamTransform;
                kcamTransform = pCamera->m_kWorld;
                // Q14: explicit 3-float construction (kTranslate is our name) creates the float field views of
                // kcamTransform.m_Translate before rot's inside operator*, matching the game's mulss operand order;
                // plain copy-initialization gives 85 rows.
                NiPoint3 kTranslate(kcamTransform.m_Translate.x, kcamTransform.m_Translate.y,
                                    kcamTransform.m_Translate.z);
                if (spOffsetRef) {
                    NiMatrix3 rot;
                    TESObjectREFR_GetOrientation(spOffsetRef, rot);
                    kTranslate = rot * kTranslate + spOffsetRef->data.Location;
                    Main_spWorldRoot->GetAt(0)->m_kLocal.m_Rotate = MultiplyRotation(rot, kcamTransform.m_Rotate);
                } else {
                    Main_spWorldRoot->GetAt(0)->m_kLocal.m_Rotate = kcamTransform.m_Rotate;
                }
                Main_spWorldRoot->GetAt(0)->m_kLocal.m_Translate = kTranslate;
                NiUpdateData UpdateData2(0.0f, 0);
                Main_spWorldRoot->GetAt(0)->Update(UpdateData2);
            }
            if (fcameraTime > pcameraController->m_fHiKeyTime)
                StopCameraPath(spOffsetRef);
        }
    }
}
}   // namespace ns_Main_RunCameraPath
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
