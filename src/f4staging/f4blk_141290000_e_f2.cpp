// src/f4staging/f4blk_141290000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include "Setting.h"

// @f4 0x14129e2c0
namespace f4m_14129e2c0 {
class BSGFxShaderFXTarget;
class NiControllerManager;

extern bool FUN_1420b1d20(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj) throw();
extern void FUN_1420b9c80(void *self, void *val, void *pobj) throw();

class NiControllerSequence {
public:
  void SetPhase(float afPhase, bool abUpdateControllers) throw();
  char pad00[0x48];
  float m_fEndKeyTime;
  float m_fBeginKeyTime;
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax) throw();
}
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA) throw();
}

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  union {
    void *object;
    double number;
  };
  unsigned __int64 dataAux;
  Value(double v) : pObjectInterface(0), Type(5) { number = v; }
  bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
  ~Value() {
    if (IsManagedValue()) {
      FUN_1420b9c80(pObjectInterface, this, object);
      pObjectInterface = 0;
    }
    Type = 0;
  }
  bool Invoke(const char *name, const Value *args = 0, size_t n = 0) {
    return FUN_1420b1d20(pObjectInterface, object, 0, name,
                         const_cast<Value *>(args), n, (Type & 0x8f) == 10);
  }
};
class SWFToCodeFunctionHandler {
  unsigned refCount;

public:
  virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
  bool enabled;

public:
  virtual ~BSInputEventUser();
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
  Value menuObj;
  void *uiMovie;
  BSFixedString menuName;
  BSFixedString menuPath;
  unsigned menuFlags;
  unsigned inputState, platform;
  unsigned char depthPriority;
  int inputContext;
};
class ShaderTargets : public BSTArrayHeapAllocator, public BSTArrayBase {};
class GameMenuBase : public IMenu {
protected:
  ShaderTargets shaderTargets;
  BSGFxShaderFXTarget *shaderTarget;
  char effects[80];
};
struct NiPoint4 {
  __declspec(align(16)) float q[4];
};
struct NiMatrix3 {
  NiPoint4 row[3];
};
class BSSoundHandle {
public:
  unsigned id, state;
};

extern float DAT_1438087a8, DAT_143808724;
extern float DAT_145adbf8c;

class LockpickingMenu : public GameMenuBase {
public:
  NiMatrix3 OrigPickRotate;
  NiPoint3 OrigPickTranslate;
  NiControllerManager *pLockAnimManager;
  NiControllerSequence *pLockIntroAnim, *pLockRotateAnim;
  NiControllerManager *pPickAnimManager;
  NiControllerSequence *pPickIntroAnim, *pPickBendAnim, *pPickBreakAnim,
      *pCurrPickAnim, *pCurrLockAnim;
  void *hLockModel, *hPickModel;
  void *spLockRoot;
  float fCurrPickAnimElapsedSecs, fCurrLockAnimElapsedSecs, fPickAngle,
      fLockAngle, fLockDamagePickAngle, fPickBreakSecs;
  BSSoundHandle hPickTensionSound;
  float fSweetSpotCenter, fSweetSpotLength, fPartialPickLength;
  unsigned uiPicksBroken;
  bool bModelsInit, bAnimating, bTurningLock, bMenuCleanedUp,
      bTutorialMenuOpening, bCrimeDetected, VATSWasEnabled, VATSDepthTestMask;

protected:
  void RotateLockpick(float afAngleDelta);
  void RotateLockpickModel(float afAngle) throw();
};

// src: PC_PDB_2019 0x14129e2c0
void LockpickingMenu::RotateLockpick(float afAngleDelta) {
  float fStep = DAT_1438087a8 * 0.2f;
  float fOldStep = fmodf(fPickAngle, fStep);
  fPickAngle -= afAngleDelta;
  float fMax = DAT_1438087a8;
  float fMin = -fMax;
  if (fPickAngle > fMax)
    fPickAngle = fMax;
  else if (fPickAngle < fMin)
    fPickAngle = fMin;
  if (pPickBendAnim)
    pPickBendAnim->SetPhase(
        (pPickBendAnim->m_fEndKeyTime - pPickBendAnim->m_fBeginKeyTime) *
                (DAT_143808724 * 0.01f) +
            pPickBendAnim->m_fBeginKeyTime,
        false);
  RotateLockpickModel(fPickAngle);
  float fNewStep = fmodf(fPickAngle, fStep);
  if ((((afAngleDelta > 0.0f && fOldStep > fNewStep) ||
        (afAngleDelta < 0.0f && fNewStep > fOldStep)) &&
       BSRandom::UnsignedInt(10) == 0) ||
      (afAngleDelta != 0.0f && DAT_145adbf8c == 0.0f))
    UIUtils::PlayMenuSound("UILockpickingPickMovement");
  Value param(fPickAngle);
  menuObj.Invoke("UpdatePickAngle", &param, 1);
  DAT_145adbf8c = afAngleDelta;
}
}   // namespace f4m_14129e2c0

// @f4 0x14129eae0
namespace f4m_14129eae0 {
// src: PC_PDB_2019 0x14129eae0
// LockpickingMenu::RotateLockInputHelper: while the turn input is held, turns the lock (playing the cylinder sound on
// the first frame); on release, stops the pick tension sound and the rumble.

extern SettingT<INISettingCollection> fLockRotationSpeed;   // "fLockRotationSpeed:Interface"
extern float DAT_145b5b6d4;          // frame time in seconds
extern unsigned int DAT_14380872c;   // the lockpicking rumble handle

// src: PC_PDB_2019 (BSSoundHandle)
class BSSoundHandle
{
public:
    unsigned int uiID;          // 00
    bool         bAssumeSuccess;  // 04
};

// BSSoundHandle::Stop
bool FUN_141ac8110(BSSoundHandle* apHandle);

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

namespace Rumble
{
    void ModifyContinuous(unsigned int auiHandle, float afIntensity);
}

// src: PC_PDB_2019 (LockpickingMenu, reduced to the members this function uses)
class LockpickingMenu
{
protected:
    void CalculateDamagePickAngle();
    void RotateLock(float afAngle);
    void RotateLockInputHelper(float afInputVal);

    char          unk000[0x198];
    BSSoundHandle hPickTensionSound;   // 198
    float         fSweetSpotCenter;    // 1A0
    float         fSweetSpotLength;    // 1A4
    float         fPartialPickLength;  // 1A8
    unsigned int  uiPicksBroken;       // 1AC
    bool          bModelsInit;         // 1B0
    bool          bAnimating;          // 1B1
    bool          bTurningLock;        // 1B2
};

void LockpickingMenu::RotateLockInputHelper(float afInputVal)
{
    if (afInputVal != 0.0f)
    {
        if (!bTurningLock)
        {
            CalculateDamagePickAngle();
            UIUtils::PlayMenuSound("UILockpickingCylinderTurn");
        }
        RotateLock(fabsf(afInputVal) * fLockRotationSpeed.uValue.f * DAT_145b5b6d4);
        bTurningLock = true;
    }
    else
    {
        FUN_141ac8110(&hPickTensionSound);
        Rumble::ModifyContinuous(DAT_14380872c, 0.0f);
        bTurningLock = false;
    }
}
}   // namespace f4m_14129eae0
