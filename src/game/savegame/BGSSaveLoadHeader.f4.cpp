// Functions of game/savegame/BGSSaveLoadHeader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "Actor.h"
#include <string.h>
#include "Setting.h"
#include "types/BGSSaveLoadFile.h"

// @f4 0x140ce8d40  game/savegame/BGSSaveLoadHeader.cpp:170
class PlayerCharacter : public Actor {};
// Only slot 58 (+0x1d0) is called; the other slots stand in so it lands at that offset.
class TESRace {
public:
  virtual void Slot00();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Slot05();
  virtual void Slot06();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Slot50();
  virtual void Slot51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual const char *GetName();
};
// Only the race pointer at +0x1b8 is read (the listing loads it from the player's base object).
class TESNPC {
public:
  char pad[0x1b8];
  TESRace *pRace;
};
// The save number is read at +0x28 of the manager.
class BGSSaveLoadManager {
public:
  char pad[0x28];
  int iSaveGameNumber;
};
// Height and width are read at +0x28 and +0x2a of the renderer texture hanging off the NiTexture at +0x38.
class ScreenTexture {
public:
  char pad[0x28];
  unsigned short usHeight, usWidth;
};
class NiTexture : public NiRefObject {
public:
  char pad[0x28];
  ScreenTexture *pRendererTexture;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  // The temporary passed to SaveScreenShot is stored twice in the listing (before and after the
  // reference increment), so the pointer is held in a local and stored again after the increment.
  NiPointer(const NiPointer &arOther) {
    T *p = arOther.m_pObject;
    m_pObject = p;
    if (p)
      p->IncRefCount();
    m_pObject = p;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

struct SYSTEMTIME {
  unsigned short wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
};
struct FILETIME {
  unsigned long dwLowDateTime, dwHighDateTime;
};
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME *);
extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const SYSTEMTIME *, FILETIME *);
extern "C" __declspec(dllimport) int __stdcall LocalFileTimeToFileTime(const FILETIME *, FILETIME *);

class BGSSaveGameBuffer {
public:
  BGSSaveGameBuffer();
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveString(const char *apString, unsigned aiUnusuedMetaDataArg);
  void Save(BGSSaveLoadFile *apFile);
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize, unsigned flags);
  template <class T> void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
protected:
  void ExpandBuffer(unsigned auiMinSize);
};

extern const char *pSaveGameHeaderString;
extern BGSSaveLoadManager *pSaveLoadManager;
extern PlayerCharacter *pPlayer_2;
extern unsigned BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO, BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO_y;
extern unsigned __int64 BGSSaveLoadFile_Write(BGSSaveLoadFile *self, void const *apBuffer, unsigned __int64 aiBytes);
extern int BGSSaveLoadManager_GetMajorVersion(BGSSaveLoadManager *self);
extern char const *TESObjectREFR_GetBaseFullName(TESObjectREFR const *self);
extern unsigned short Actor_GetLevel(Actor const *self);
extern void BGSSaveLoadManager_GetPlayerLocationName(BGSSaveLoadManager const *self, char *apLocationName);
extern void BGSSaveLoadManager_GetPlayTimeString(BGSSaveLoadManager *self, char *apPlayTimeString, bool __formal);
// The listing calls the TESNPC spelling of GetSex (same code as TESActorBase::GetSex), so the receiver is a TESNPC.
extern int TESActorBase_GetSex(TESNPC const *self);
extern float PlayerCharacter_GetLevelProgress(PlayerCharacter const *self);
extern float PlayerCharacter_GetLevelThreshold(PlayerCharacter const *self);
namespace ScreenShot {
void SaveScreenShot(BGSSaveLoadFile *apFile, NiPointer<NiTexture> aspScreenshot);
}

class BGSSaveLoadHeader {
public:
  static void SaveHeader(BGSSaveLoadFile *apFile, NiPointer<NiTexture> aspScreenshot);
};

// src: PC_PDB_2019 0x140ce8d40
void BGSSaveLoadHeader::SaveHeader(BGSSaveLoadFile *apFile, NiPointer<NiTexture> aspScreenshot) {
  unsigned int uiLength = static_cast<unsigned int>(strlen(pSaveGameHeaderString));
  BGSSaveLoadFile_Write(apFile, pSaveGameHeaderString, uiLength);
  BGSSaveGameBuffer saveBuffer;
  int iversion = BGSSaveLoadManager_GetMajorVersion(pSaveLoadManager);
  saveBuffer.SaveData(&iversion, sizeof(iversion));
  int isaveGameNumber = pSaveLoadManager->iSaveGameNumber;
  saveBuffer.SaveData(&isaveGameNumber, sizeof(isaveGameNumber));
  saveBuffer.SaveString(TESObjectREFR_GetBaseFullName(pPlayer_2), 0);
  unsigned iplayerLevel = Actor_GetLevel(pPlayer_2);
  saveBuffer.SaveData(&iplayerLevel, sizeof(iplayerLevel));
  char pplayTime[260];
  char plocation[260];
  BGSSaveLoadManager_GetPlayerLocationName(pSaveLoadManager, plocation);
  saveBuffer.SaveString(plocation, 0);
  BGSSaveLoadManager_GetPlayTimeString(pSaveLoadManager, pplayTime, true);
  saveBuffer.SaveString(pplayTime, 0);
  TESNPC *pNPC = reinterpret_cast<TESNPC *>(pPlayer_2->data.pObjectReference);
  saveBuffer.SaveString(pNPC->pRace->GetName(), 0);
  unsigned short isex = static_cast<unsigned short>(TESActorBase_GetSex(pNPC));
  saveBuffer.SaveData(&isex, sizeof(isex));
  float fprogress = PlayerCharacter_GetLevelProgress(pPlayer_2);
  float fthreshold = PlayerCharacter_GetLevelThreshold(pPlayer_2);
  saveBuffer.SaveData(&fprogress, sizeof(fprogress));
  saveBuffer.SaveData(&fthreshold, sizeof(fthreshold));
  SYSTEMTIME localTime;
  FILETIME localFileTime, UTCFileTime;
  GetLocalTime(&localTime);
  SystemTimeToFileTime(&localTime, &localFileTime);
  LocalFileTimeToFileTime(&localFileTime, &UTCFileTime);
  unsigned uiHighTime = UTCFileTime.dwHighDateTime;
  unsigned uilowTime = UTCFileTime.dwLowDateTime;
  saveBuffer.SaveData(&uilowTime, sizeof(uilowTime));
  saveBuffer.SaveData(&uiHighTime, sizeof(uiHighTime));
  unsigned screenShotDims[2] = {BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO, BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO_y};
  {
    // A reference-counted copy that lives only while the dimensions are read (the listing increments
    // and decrements around the reads).
    NiPointer<NiTexture> spScreenshot(aspScreenshot);
    if (spScreenshot.m_pObject && spScreenshot.m_pObject->pRendererTexture) {
      screenShotDims[0] = spScreenshot.m_pObject->pRendererTexture->usWidth;
      screenShotDims[1] = spScreenshot.m_pObject->pRendererTexture->usHeight;
    }
  }
  saveBuffer.SaveData(&screenShotDims[0], sizeof(unsigned));
  saveBuffer.SaveData(&screenShotDims[1], sizeof(unsigned));
  saveBuffer.Save(apFile);
  if (screenShotDims[0] != BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO || screenShotDims[1] != BSTPoint2_unsigned_int_BSTPointDefaultOps_unsigned_int_ZERO_y)
    ScreenShot::SaveScreenShot(apFile, aspScreenshot);
}

// @f4 0x142a9cb20  game/savegame/BGSSaveLoadHeader.cpp:123
namespace ns_init_sSaveGameFaceScreenshotName {
// src: PC_PDB_2019 0x142a9cb20: sSaveGameFaceScreenshotName. One definition, two functions: its dynamic initializer 0x142a9cb20 and its atexit
// destructor 0x142bd8260.
SettingT<INISettingCollection> sSaveGameFaceScreenshotName("sSaveGameFaceScreenshotName", "BGSSaveLoadHeader_FaceScreenshot");
}   // namespace ns_init_sSaveGameFaceScreenshotName

// @f4 0x142a9cb80  game/savegame/BGSSaveLoadHeader.cpp:122
namespace ns_init_sSaveGameScreenshotName {
// src: PC_PDB_2019 0x142a9cb80: sSaveGameScreenshotName. One definition, two functions: its dynamic initializer 0x142a9cb80 and its atexit
// destructor 0x142bd82a0.
SettingT<INISettingCollection> sSaveGameScreenshotName("sSaveGameScreenshotName", "BGSSaveLoadHeader_Screenshot");
}   // namespace ns_init_sSaveGameScreenshotName

// @f4 0x142bd8260
namespace ns_atexit_sSaveGameFaceScreenshotName {
// src: PC_PDB_2019 0x142a9cb20: sSaveGameFaceScreenshotName. One definition, two functions: its dynamic initializer 0x142a9cb20 and its atexit
// destructor 0x142bd8260.
SettingT<INISettingCollection> sSaveGameFaceScreenshotName("sSaveGameFaceScreenshotName", "BGSSaveLoadHeader_FaceScreenshot");
}   // namespace ns_atexit_sSaveGameFaceScreenshotName

// @f4 0x142bd82a0
// src: PC_PDB_2019 0x142a9cb80: sSaveGameScreenshotName. One definition, two functions: its dynamic initializer 0x142a9cb80 and its atexit
// destructor 0x142bd82a0.
SettingT<INISettingCollection> sSaveGameScreenshotName("sSaveGameScreenshotName", "BGSSaveLoadHeader_Screenshot");
